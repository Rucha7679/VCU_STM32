/*
 * can_db.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "can_db.h"

static void put_u16(uint8_t *d, uint16_t v) { d[0] = (uint8_t)(v & 0xFFu); d[1] = (uint8_t)(v >> 8); }
static uint16_t get_u16(const uint8_t *d)   { return (uint16_t)((uint16_t)d[0] | ((uint16_t)d[1] << 8)); }

void bms_encode(const bms_msg_t *m, uint8_t d[8])
{
    put_u16(&d[0], m->pack_dV);
    put_u16(&d[2], (uint16_t)m->current_dA);
    d[4] = m->soc_pct;
    d[5] = (uint8_t)(m->temp_C + 40);
    d[6] = m->flags;
    d[7] = m->counter;
}

void bms_decode(const uint8_t d[8], bms_msg_t *m)
{
    m->pack_dV    = get_u16(&d[0]);
    m->current_dA = (int16_t)get_u16(&d[2]);
    m->soc_pct    = d[4];
    m->temp_C     = (int8_t)((int)d[5] - 40);
    m->flags      = d[6];
    m->counter    = d[7];
}

void vcu_cmd_encode(const vcu_cmd_t *m, uint8_t d[8])
{
    put_u16(&d[0], (uint16_t)m->torque_req_dNm);
    d[2] = m->direction;
    d[3] = m->enable;
    d[4] = m->state;
    d[5] = m->derate_pct;
    d[6] = m->reason;
    d[7] = m->counter;
}

void vcu_cmd_decode(const uint8_t d[8], vcu_cmd_t *m)
{
    m->torque_req_dNm = (int16_t)get_u16(&d[0]);
    m->direction      = d[2];
    m->enable         = d[3];
    m->state          = d[4];
    m->derate_pct     = d[5];
    m->reason         = d[6];
    m->counter        = d[7];
}

void inv_encode(const inv_msg_t *m, uint8_t d[8])
{
    put_u16(&d[0], (uint16_t)m->speed_rpm);
    put_u16(&d[2], (uint16_t)m->torque_dNm);
    d[4] = m->direction;
    d[5] = (uint8_t)(m->temp_C + 40);
    d[6] = m->faults;
    d[7] = m->counter;
}

void inv_decode(const uint8_t d[8], inv_msg_t *m)
{
    m->speed_rpm  = (int16_t)get_u16(&d[0]);
    m->torque_dNm = (int16_t)get_u16(&d[2]);
    m->direction  = d[4];
    m->temp_C     = (int8_t)((int)d[5] - 40);
    m->faults     = d[6];
    m->counter    = d[7];
}
