/*
 * can_db.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

/* can_db.h - "DBC in C": frame layouts, scaling and encode/decode functions.
 *
 * 0x100 BMS_PACK  (BMS -> VCU)  DLC 8, little endian
 *   B0-1 pack voltage  u16 0.1 V      B2-3 pack current s16 0.1 A (+ = discharge)
 *   B4   SOC           u8  1 %        B5   temperature   u8  degC + 40
 *   B6   flags         u8  bit0 OV bit1 UV bit2 OT bit3 OC bit4 UT bit5 CONTACTOR_CLOSED
 *   B7   rolling counter
 * 0x200 VCU_CMD   (VCU -> Inverter)
 *   B0-1 torque request s16 0.1 Nm    B2 direction (0 N,1 FWD,2 REV)  B3 enable
 *   B4   VCU state      B5 derate %   B6 derate reason bits           B7 counter
 * 0x300 INV_STATUS (Inverter -> VCU)
 *   B0-1 motor speed s16 rpm (neg = reverse)   B2-3 torque s16 0.1 Nm
 *   B4   direction (0 stop,1 FWD,2 REV)        B5 inverter temp u8 degC + 40
 *   B6   fault bits  bit0 OVERTEMP bit1 CMD_TIMEOUT                B7 counter
 */
#ifndef CAN_DB_H
#define CAN_DB_H
#include <stdint.h>

#define BMS_FLG_OV              (1u << 0)
#define BMS_FLG_UV              (1u << 1)
#define BMS_FLG_OT              (1u << 2)
#define BMS_FLG_OC              (1u << 3)
#define BMS_FLG_UT              (1u << 4)
#define BMS_FLG_CONTACTOR       (1u << 5)
#define BMS_FLG_CRIT_MASK       (BMS_FLG_OV | BMS_FLG_UV | BMS_FLG_OT | BMS_FLG_OC | BMS_FLG_UT)

#define INV_FLT_OVERTEMP        (1u << 0)
#define INV_FLT_CMD_TIMEOUT     (1u << 1)

#define DIR_NEUTRAL             0u
#define DIR_FWD                 1u
#define DIR_REV                 2u

typedef struct {
    uint16_t pack_dV;
    int16_t  current_dA;
    uint8_t  soc_pct;
    int8_t   temp_C;
    uint8_t  flags;
    uint8_t  counter;
} bms_msg_t;

typedef struct {
    int16_t  torque_req_dNm;
    uint8_t  direction;
    uint8_t  enable;
    uint8_t  state;
    uint8_t  derate_pct;
    uint8_t  reason;
    uint8_t  counter;
} vcu_cmd_t;

typedef struct {
    int16_t  speed_rpm;
    int16_t  torque_dNm;
    uint8_t  direction;
    int8_t   temp_C;
    uint8_t  faults;
    uint8_t  counter;
} inv_msg_t;

void bms_encode(const bms_msg_t *m, uint8_t d[8]);
void bms_decode(const uint8_t d[8], bms_msg_t *m);
void vcu_cmd_encode(const vcu_cmd_t *m, uint8_t d[8]);
void vcu_cmd_decode(const uint8_t d[8], vcu_cmd_t *m);
void inv_encode(const inv_msg_t *m, uint8_t d[8]);
void inv_decode(const uint8_t d[8], inv_msg_t *m);

#endif
