/*
 * vcu.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#ifndef VCU_H
#define VCU_H
#include <stdint.h>
#include "can_db.h"

typedef enum { VCU_INIT = 0, VCU_READY, VCU_DRIVE, VCU_DERATE, VCU_FAULT } vcu_state_t;

/* derate reason bits */
#define VCU_RSN_TEMP    (1u << 0)
#define VCU_RSN_SOC     (1u << 1)
#define VCU_RSN_VOLT    (1u << 2)
#define VCU_RSN_CURR    (1u << 3)
#define VCU_RSN_DIR     (1u << 4)   /* direction interlock */

/* fault bits */
#define VCU_F_BMS_COMM  (1u << 0)
#define VCU_F_INV_COMM  (1u << 1)
#define VCU_F_BMS       (1u << 2)
#define VCU_F_INV       (1u << 3)

typedef struct {
    vcu_state_t state;
    bms_msg_t   bms;            /* last frame RECEIVED over CAN */
    inv_msg_t   inv;            /* last frame RECEIVED over CAN */
    uint8_t     bms_seen, inv_seen, bms_ok, inv_ok;
    uint32_t    bms_ts, inv_ts;
    uint8_t     throttle_pct, gear;
    uint8_t     derate_pct, reason, enable;
    uint8_t     fault_latched;
    int16_t     torque_req_dNm;
} vcu_status_t;

extern vcu_status_t g_vcu;

void vcu_init(void);
void vcu_on_bms(const bms_msg_t *m);
void vcu_on_inv(const inv_msg_t *m);
void vcu_step(void);
void vcu_tx(void);
void vcu_clear_fault(void);
#endif
