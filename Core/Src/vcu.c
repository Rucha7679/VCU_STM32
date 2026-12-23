/*
 * vcu.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "vcu.h"
#include "app_config.h"
#include "can_bus.h"
#include "sim_params.h"
#include <string.h>
#include <stdlib.h>

vcu_status_t g_vcu;

static uint8_t  s_tx_cnt;
static uint8_t  s_clear_req;
static uint32_t s_boot_ms;

static uint8_t min_u8(uint8_t a, uint8_t b) { return (a < b) ? a : b; }

/* linear interpolation: returns 100 at x>=hi, lo_pct at x<=lo */
static uint8_t ramp_up(int32_t x, int32_t lo, int32_t hi, int32_t lo_pct)
{
    if (x >= hi) return 100;
    if (x <= lo) return (uint8_t)lo_pct;
    return (uint8_t)(lo_pct + ((x - lo) * (100 - lo_pct)) / (hi - lo));
}

void vcu_init(void)
{
    memset(&g_vcu, 0, sizeof g_vcu);
    g_vcu.state = VCU_INIT;
    g_vcu.derate_pct = 100;
    s_tx_cnt = 0;
    s_clear_req = 0;
    s_boot_ms = HAL_GetTick();
}

void vcu_on_bms(const bms_msg_t *m) { g_vcu.bms = *m; g_vcu.bms_ts = HAL_GetTick(); g_vcu.bms_seen = 1; }
void vcu_on_inv(const inv_msg_t *m) { g_vcu.inv = *m; g_vcu.inv_ts = HAL_GetTick(); g_vcu.inv_seen = 1; }
void vcu_clear_fault(void)          { s_clear_req = 1; }

/* VCU decision making - called every 10 ms, uses ONLY data received over CAN */
void vcu_step(void)
{
    uint32_t now = HAL_GetTick();
    uint8_t active = 0, derate = 100, reason = 0, locked = 0;

    g_vcu.bms_ok = (uint8_t)(g_vcu.bms_seen && ((now - g_vcu.bms_ts) <= RX_TIMEOUT_MS));
    g_vcu.inv_ok = (uint8_t)(g_vcu.inv_seen && ((now - g_vcu.inv_ts) <= RX_TIMEOUT_MS));

    /* driver inputs (would be ADC pedal + gear switch on a real car) */
    uint8_t thr  = g_sim.throttle_pct; if (thr > 100u) thr = 100u;
    uint8_t gear = g_sim.gear;         if (gear > 2u)  gear = 0u;
    g_vcu.throttle_pct = thr;
    g_vcu.gear         = gear;

    /* 1) fault detection */
    if (g_vcu.state != VCU_INIT || (now - s_boot_ms) > VCU_INIT_TIMEOUT_MS) {
        if (!g_vcu.bms_ok) active |= VCU_F_BMS_COMM;
        if (!g_vcu.inv_ok) active |= VCU_F_INV_COMM;
    }
    if (g_vcu.bms_ok && (g_vcu.bms.flags & BMS_FLG_CRIT_MASK)) active |= VCU_F_BMS;
    if (g_vcu.inv_ok && g_vcu.inv.faults)                      active |= VCU_F_INV;

    /* 2) operator fault-clear (long press of PAGE button) */
    if (s_clear_req) {
        s_clear_req = 0;
        if (g_vcu.state == VCU_FAULT && active == 0u) {
            g_vcu.fault_latched = 0;
            g_vcu.state = VCU_INIT;
            s_boot_ms = now;
        }
    }
    if (active) {
        g_vcu.fault_latched |= active;
        g_vcu.state = VCU_FAULT;
    }

    /* 3) torque derating from battery data */
    if (g_vcu.bms_ok) {
        int32_t t = g_vcu.bms.temp_C;
        int32_t v = g_vcu.bms.pack_dV;
        int32_t i = g_vcu.bms.current_dA;
        uint8_t d;

        if (t > DERATE_TEMP_START_C) {
            d = (t >= BATT_OT_C) ? 0u
                                 : (uint8_t)(100 * (BATT_OT_C - t) / (BATT_OT_C - DERATE_TEMP_START_C));
            derate = min_u8(derate, d); reason |= VCU_RSN_TEMP;
        }
        if (g_vcu.bms.soc_pct < DERATE_SOC_START) {
            d = ramp_up(g_vcu.bms.soc_pct, DERATE_SOC_END, DERATE_SOC_START, DERATE_MIN_PCT);
            derate = min_u8(derate, d); reason |= VCU_RSN_SOC;
        }
        if (v < DERATE_VOLT_START_dV) {
            d = ramp_up(v, DERATE_VOLT_END_dV, DERATE_VOLT_START_dV, DERATE_MIN_PCT);
            derate = min_u8(derate, d); reason |= VCU_RSN_VOLT;
        }
        if (i > DERATE_CURR_START_dA) {
            d = (i >= BATT_OC_DISCHG_dA) ? 0u
                                         : (uint8_t)(100 * (BATT_OC_DISCHG_dA - i) / (BATT_OC_DISCHG_dA - DERATE_CURR_START_dA));
            derate = min_u8(derate, d); reason |= VCU_RSN_CURR;
        }
    }

    /* 4) state machine */
    switch (g_vcu.state) {
    case VCU_INIT:
        if (g_vcu.bms_ok && g_vcu.inv_ok) g_vcu.state = VCU_READY;
        break;
    case VCU_READY:
        /* entering drive needs: gear selected AND pedal released */
        if (gear != 0u && thr <= PEDAL_ZERO_PCT) g_vcu.state = VCU_DRIVE;
        break;
    case VCU_DRIVE:
    case VCU_DERATE:
        g_vcu.state = (gear == 0u) ? VCU_READY : ((derate < 100u) ? VCU_DERATE : VCU_DRIVE);
        break;
    case VCU_FAULT:
    default:
        break;
    }

    /* 5) direction interlock: do not push torque against a spinning motor */
    if (g_vcu.inv_ok) {
        int16_t spd = g_vcu.inv.speed_rpm;
        if ((gear == 1u && spd < -DIR_CHANGE_MAX_RPM) || (gear == 2u && spd > DIR_CHANGE_MAX_RPM)) locked = 1;
    }

    /* 6) outputs */
    g_vcu.enable = 0;
    g_vcu.torque_req_dNm = 0;
    if (g_vcu.state == VCU_DRIVE || g_vcu.state == VCU_DERATE) {
        if (locked) {
            reason |= VCU_RSN_DIR;
        } else {
            g_vcu.enable = 1;
            g_vcu.torque_req_dNm =
                (int16_t)(((int32_t)thr * TORQUE_MAX_dNm / 100) * derate / 100);
        }
    }
    g_vcu.derate_pct = derate;
    g_vcu.reason     = reason;
}

void vcu_tx(void)
{
    vcu_cmd_t c;
    uint8_t d[8];

    c.torque_req_dNm = g_vcu.torque_req_dNm;
    c.direction      = g_vcu.gear;          /* 0 N, 1 FWD, 2 REV share the same numbers */
    c.enable         = g_vcu.enable;
    c.state          = (uint8_t)g_vcu.state;
    c.derate_pct     = g_vcu.derate_pct;
    c.reason         = g_vcu.reason;
    c.counter        = s_tx_cnt++;

    vcu_cmd_encode(&c, d);
    (void)can_bus_send(CAN_ID_VCU_CMD, d, 8);
}
