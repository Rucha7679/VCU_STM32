/*
 * can_bus.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

/* can_bus.h - thin wrapper around HAL CAN1 (loopback). ISR -> ring buffer -> main loop */
#ifndef CAN_BUS_H
#define CAN_BUS_H
#include "main.h"
#include <stdint.h>

typedef struct {
    uint32_t id;
    uint8_t  dlc;
    uint8_t  data[8];
} can_msg_t;

typedef struct {
    uint32_t tx_ok;
    uint32_t tx_fail;
    uint32_t rx_bms;
    uint32_t rx_vcu;
    uint32_t rx_inv;
    uint32_t rx_overflow;
} can_stats_t;

extern can_stats_t g_can_stats;

HAL_StatusTypeDef can_bus_start(void);
HAL_StatusTypeDef can_bus_send(uint32_t id, const uint8_t *data, uint8_t dlc);
uint8_t           can_bus_rx_pop(can_msg_t *m);   /* 1 = got a frame */

#endif
