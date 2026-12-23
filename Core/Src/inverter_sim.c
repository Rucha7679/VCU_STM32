/*
 * inverter_sim.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "inverter_sim.h"
#include "app_config.h"
#include "can_bus.h"
#include "sim_params.h"
#include <stdlib.h>

static vcu_cmd_t s_cmd;
static uint8_t   s_cmd_valid;
static uint32_t  s_cmd_ts;
static int32_t   s_speed_rpm;
static int32_t   s_torque_dNm;
static uint8_t   s_faults;
static uint8_t   s_cnt;

void inverter_sim_init(void)
{
    s_cmd_valid = 0; s_cmd_ts = 0; s_speed_rpm = 0; s_torque_dNm = 0; s_faults = 0; s_cnt = 0;
}

void inverter_sim_on_vcu_cmd(const vcu_cmd_t *c)
{
    s_cmd       = *c;
    s_cmd_ts    = HAL_GetTick();
    s_cmd_valid = 1;
}

/* Simple motor model, called every 10 ms.
 * torque request -> target speed (linear), speed slews towards target. */
void inverter_sim_step(void)
{
    uint32_t now = HAL_GetTick();
    uint8_t cmd_lost = (uint8_t)(s_cmd_valid && ((now - s_cmd_ts) > RX_TIMEOUT_MS));
    uint8_t faults = 0;
    int32_t tq = 0, target = 0, rate, diff;

    if (g_sim.inv_temp_C > INV_OT_C) faults |= INV_FLT_OVERTEMP;
    if (cmd_lost)                    faults |= INV_FLT_CMD_TIMEOUT;
    s_faults = faults;

    if (s_cmd_valid && !cmd_lost && s_cmd.enable && faults == 0u && s_cmd.direction != DIR_NEUTRAL) {
        tq = s_cmd.torque_req_dNm;
        if (tq < 0) tq = 0;
        if (tq > TORQUE_MAX_dNm) tq = TORQUE_MAX_dNm;
        target = (tq * MOTOR_MAX_RPM) / TORQUE_MAX_dNm;
        if (s_cmd.direction == DIR_REV) target = -target;
    }

    if (abs(target) > abs(s_speed_rpm))
        rate = INV_ACCEL_MIN_STEP + (tq * INV_ACCEL_GAIN_STEP) / TORQUE_MAX_dNm;
    else
        rate = INV_DECEL_STEP;

    diff = target - s_speed_rpm;
    if (diff > 0)      s_speed_rpm += (diff  < rate) ? diff  : rate;
    else if (diff < 0) s_speed_rpm -= (-diff < rate) ? -diff : rate;

    s_torque_dNm = tq;
}

void inverter_sim_tx(void)
{
    inv_msg_t m;
    uint8_t d[8];

    m.speed_rpm  = (int16_t)s_speed_rpm;
    m.torque_dNm = (int16_t)s_torque_dNm;
    if (s_speed_rpm >  INV_DIR_REPORT_RPM)      m.direction = DIR_FWD;
    else if (s_speed_rpm < -INV_DIR_REPORT_RPM) m.direction = DIR_REV;
    else                                        m.direction = DIR_NEUTRAL;
    m.temp_C  = g_sim.inv_temp_C;
    m.faults  = s_faults;
    m.counter = s_cnt++;

    inv_encode(&m, d);
    (void)can_bus_send(CAN_ID_INV_STATUS, d, 8);
}
