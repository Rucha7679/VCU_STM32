/*
 * bms_sim.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "bms_sim.h"
#include "app_config.h"
#include "can_bus.h"
#include "can_db.h"
#include "sim_params.h"

static uint8_t s_cnt;

void bms_sim_init(void) { s_cnt = 0; }

/* BMS node: reads its "sensor" values (g_sim), decides protection flags, sends 0x100 */
void bms_sim_tx(void)
{
    bms_msg_t m;
    uint8_t d[8];
    uint8_t f = 0;

    m.pack_dV    = g_sim.pack_dV;
    m.current_dA = g_sim.current_dA;
    m.soc_pct    = g_sim.soc_pct;
    m.temp_C     = g_sim.batt_temp_C;

    if (m.pack_dV > PACK_OV_dV)            f |= BMS_FLG_OV;
    if (m.pack_dV < PACK_UV_dV)            f |= BMS_FLG_UV;
    if (m.temp_C  > BATT_OT_C)             f |= BMS_FLG_OT;
    if (m.temp_C  < BATT_UT_C)             f |= BMS_FLG_UT;
    if (m.current_dA > BATT_OC_DISCHG_dA)  f |= BMS_FLG_OC;
    if (m.current_dA < BATT_OC_CHG_dA)     f |= BMS_FLG_OC;
    if ((f & BMS_FLG_CRIT_MASK) == 0u)     f |= BMS_FLG_CONTACTOR;   /* contactors close only if healthy */

    m.flags   = f;
    m.counter = s_cnt++;

    bms_encode(&m, d);
    (void)can_bus_send(CAN_ID_BMS_PACK, d, 8);
}
