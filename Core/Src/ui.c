/*
 * ui.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "ui.h"
#include "app_config.h"
#include "buttons.h"
#include "can_bus.h"
#include "oled.h"
#include "sim_params.h"
#include "vcu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern CAN_HandleTypeDef hcan1;

#define UI_PAGES 5u

typedef enum { P_SOC = 0, P_PACKV, P_CURR, P_BTEMP, P_THR, P_GEAR, P_ITEMP, P_COUNT } param_t;

static const char *const k_pname[P_COUNT] = {
    "SOC", "PACK V", "CURRENT", "BATT TEMP", "THROTTLE", "GEAR", "INV TEMP"
};
static const char *const k_state[] = { "INIT", "READY", "DRIVE", "DERATE", "FAULT" };
static const char *const k_dir[]   = { "STOP", "FWD", "REV" };

static uint8_t s_page;
static uint8_t s_sel;

/* ---------------------------------------------------------------- helpers */
static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return (v < lo) ? lo : (v > hi) ? hi : v; }

/* value in 0.1 units -> "-12.3" (no float printf needed) */
static void fmt1(char *b, size_t n, int32_t v)
{
    uint32_t a = (uint32_t)((v < 0) ? -v : v);
    snprintf(b, n, "%s%lu.%lu", (v < 0) ? "-" : "", (unsigned long)(a / 10u), (unsigned long)(a % 10u));
}

static void append(char *o, size_t n, const char *s)
{
    if (strlen(o) + strlen(s) < n) strcat(o, s);
}

static void param_text(uint8_t p, char *out, size_t n)
{
    char t[12];
    switch (p) {
    case P_SOC:   snprintf(out, n, "%u %%", g_sim.soc_pct); break;
    case P_PACKV: fmt1(t, sizeof t, g_sim.pack_dV);    snprintf(out, n, "%s V", t); break;
    case P_CURR:  fmt1(t, sizeof t, g_sim.current_dA); snprintf(out, n, "%s A", t); break;
    case P_BTEMP: snprintf(out, n, "%d " DEG_C, (int)g_sim.batt_temp_C); break;
    case P_THR:   snprintf(out, n, "%u %%", g_sim.throttle_pct); break;
    case P_GEAR:  snprintf(out, n, "%s", (g_sim.gear == 1u) ? "D (FWD)" : (g_sim.gear == 2u) ? "R (REV)" : "N"); break;
    case P_ITEMP: snprintf(out, n, "%d " DEG_C, (int)g_sim.inv_temp_C); break;
    default:      out[0] = 0; break;
    }
}

static void param_adjust(uint8_t p, int dir)
{
    switch (p) {
    case P_SOC:   g_sim.soc_pct      = (uint8_t)clampi((int32_t)g_sim.soc_pct + dir, 0, 100); break;
    case P_PACKV: g_sim.pack_dV      = (uint16_t)clampi((int32_t)g_sim.pack_dV + dir * 5, 0, 1300); break;
    case P_CURR:  g_sim.current_dA   = (int16_t)clampi((int32_t)g_sim.current_dA + dir * 10, -3000, 3000); break;
    case P_BTEMP: g_sim.batt_temp_C  = (int8_t)clampi((int32_t)g_sim.batt_temp_C + dir, -40, 120); break;
    case P_THR:   g_sim.throttle_pct = (uint8_t)clampi((int32_t)g_sim.throttle_pct + dir * 5, 0, 100); break;
    case P_GEAR:  g_sim.gear         = (uint8_t)((g_sim.gear + 3 + dir) % 3); break;
    case P_ITEMP: g_sim.inv_temp_C   = (int8_t)clampi((int32_t)g_sim.inv_temp_C + dir, -40, 120); break;
    default: break;
    }
}

static void title(const char *name)
{
    oled_line(0, 1, "%-17s%u/%u", name, (unsigned)(s_page + 1u), (unsigned)UI_PAGES);
}

static void footer(void)
{
    char v[16];
    param_text(s_sel, v, sizeof v);
    oled_line(7, 0, "> %s: %s", k_pname[s_sel], v);
}

/* ---------------------------------------------------------------- pages */
static void page_inputs(void)
{
    char v[16];
    title("SIM INPUTS");
    for (uint8_t p = 0; p < P_COUNT; p++) {
        param_text(p, v, sizeof v);
        oled_line((uint8_t)(1u + p), (uint8_t)(p == s_sel), "%-10s%10s", k_pname[p], v);
    }
}

static void page_bms(void)
{
    const bms_msg_t *b = &g_vcu.bms;
    char a[12], c[12], f[24] = "";

    title("BMS 0x100");
    if (!g_vcu.bms_ok) {
        oled_line(3, 0, "  ** NO BMS DATA **");
    } else {
        fmt1(a, sizeof a, b->pack_dV);
        fmt1(c, sizeof c, b->current_dA);
        oled_line(1, 0, "SOC  : %u %%", b->soc_pct);
        oled_line(2, 0, "PACK : %s V", a);
        oled_line(3, 0, "CURR : %s A", c);
        oled_line(4, 0, "TEMP : %d " DEG_C, (int)b->temp_C);
        if (b->flags & BMS_FLG_OV) append(f, sizeof f, "OV ");
        if (b->flags & BMS_FLG_UV) append(f, sizeof f, "UV ");
        if (b->flags & BMS_FLG_OT) append(f, sizeof f, "OT ");
        if (b->flags & BMS_FLG_OC) append(f, sizeof f, "OC ");
        if (b->flags & BMS_FLG_UT) append(f, sizeof f, "UT ");
        if (f[0] == 0)             append(f, sizeof f, "OK");
        oled_line(5, 0, "FLAG : %s", f);
        oled_bar(0, 49, 128, 7, b->soc_pct);
    }
    footer();
}

static void page_inv(void)
{
    const inv_msg_t *m = &g_vcu.inv;
    char t[12], f[24] = "";
    int32_t apct;

    title("INVERTER 0x300");
    if (!g_vcu.inv_ok) {
        oled_line(3, 0, "  ** NO INV DATA **");
    } else {
        fmt1(t, sizeof t, m->torque_dNm);
        oled_line(1, 0, "SPEED: %d rpm", (int)m->speed_rpm);
        oled_line(2, 0, "DIR  : %s", k_dir[(m->direction <= 2u) ? m->direction : 0u]);
        oled_line(3, 0, "TORQ : %s Nm", t);
        oled_line(4, 0, "TEMP : %d " DEG_C, (int)m->temp_C);
        if (m->faults & INV_FLT_OVERTEMP)    append(f, sizeof f, "OVT ");
        if (m->faults & INV_FLT_CMD_TIMEOUT) append(f, sizeof f, "TMO ");
        if (f[0] == 0)                       append(f, sizeof f, "NONE");
        oled_line(5, 0, "FAULT: %s", f);
        apct = (abs((int)m->speed_rpm) * 100) / MOTOR_MAX_RPM;
        oled_bar(0, 49, 128, 7, (uint8_t)clampi(apct, 0, 100));
    }
    footer();
}

static void page_vcu(void)
{
    char t[12], r[8], f[24] = "";
    static const char gch[3] = { 'N', 'D', 'R' };

    title("VCU DECISION");
    fmt1(t, sizeof t, g_vcu.torque_req_dNm);
    r[0] = (g_vcu.reason & VCU_RSN_TEMP) ? 'T' : '-';
    r[1] = (g_vcu.reason & VCU_RSN_SOC)  ? 'S' : '-';
    r[2] = (g_vcu.reason & VCU_RSN_VOLT) ? 'V' : '-';
    r[3] = (g_vcu.reason & VCU_RSN_CURR) ? 'C' : '-';
    r[4] = (g_vcu.reason & VCU_RSN_DIR)  ? 'D' : '-';
    r[5] = 0;
    if (g_vcu.fault_latched & VCU_F_BMS_COMM) append(f, sizeof f, "BC ");
    if (g_vcu.fault_latched & VCU_F_INV_COMM) append(f, sizeof f, "IC ");
    if (g_vcu.fault_latched & VCU_F_BMS)      append(f, sizeof f, "BF ");
    if (g_vcu.fault_latched & VCU_F_INV)      append(f, sizeof f, "IF ");
    if (f[0] == 0)                            append(f, sizeof f, "NONE");

    oled_line(1, 0, "STATE: %s", k_state[(unsigned)g_vcu.state]);
    oled_line(2, 0, "GEAR : %c THR:%u%%", gch[g_vcu.gear % 3u], g_vcu.throttle_pct);
    oled_line(3, 0, "TREQ : %s Nm", t);
    oled_line(4, 0, "LIMIT: %u%% [%s]", g_vcu.derate_pct, r);
    oled_line(5, 0, "FAULT: %s", f);
    oled_line(6, 0, "EN:%u  PAGE-HOLD=CLR", g_vcu.enable);
    footer();
}

static void page_can(void)
{
    title("CAN STATS");
    oled_line(1, 0, "MODE : %s 500k", (hcan1.Init.Mode == CAN_MODE_LOOPBACK) ? "LOOPBACK" : "NORMAL!");
    oled_line(2, 0, "TX ok: %lu", (unsigned long)g_can_stats.tx_ok);
    oled_line(3, 0, "TX bad: %lu", (unsigned long)g_can_stats.tx_fail);
    oled_line(4, 0, "RX BMS: %lu", (unsigned long)g_can_stats.rx_bms);
    oled_line(5, 0, "RX VCU: %lu", (unsigned long)g_can_stats.rx_vcu);
    oled_line(6, 0, "RX INV: %lu", (unsigned long)g_can_stats.rx_inv);
    oled_line(7, 0, "DROP:%lu ERR:%lX", (unsigned long)g_can_stats.rx_overflow, (unsigned long)hcan1.ErrorCode);
}

/* ---------------------------------------------------------------- public */
void ui_init(void) { s_page = 0; s_sel = 0; }

void ui_handle_buttons(void)
{
    uint8_t e;

    e = buttons_take(BTN_PAGE);
    if (e & BTN_EV_SHORT) s_page = (uint8_t)((s_page + 1u) % UI_PAGES);   /* release before 1 s */
    if (e & BTN_EV_LONG)  vcu_clear_fault();                              /* hold 1 s           */

    e = buttons_take(BTN_SEL);
    if (e & BTN_EV_PRESS) s_sel = (uint8_t)((s_sel + 1u) % P_COUNT);

    e = buttons_take(BTN_UP);
    if (e & (BTN_EV_PRESS | BTN_EV_REPEAT)) param_adjust(s_sel, +1);

    e = buttons_take(BTN_DOWN);
    if (e & (BTN_EV_PRESS | BTN_EV_REPEAT)) param_adjust(s_sel, -1);
}

void ui_render(void)
{
    oled_clear();
    switch (s_page) {
    case 0:  page_inputs(); break;
    case 1:  page_bms();    break;
    case 2:  page_inv();    break;
    case 3:  page_vcu();    break;
    default: page_can();    break;
    }
    oled_update();
}
