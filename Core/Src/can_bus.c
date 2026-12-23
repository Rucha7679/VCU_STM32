/*
 * can_bus.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "can_bus.h"
#include "app_config.h"

extern CAN_HandleTypeDef hcan1;          /* created by CubeMX in main.c */

#define RXQ_SIZE 16u                     /* must be a power of two */
#define RXQ_MASK (RXQ_SIZE - 1u)

can_stats_t g_can_stats;

static can_msg_t        s_rxq[RXQ_SIZE];
static volatile uint8_t s_head;          /* written only by the ISR       */
static volatile uint8_t s_tail;          /* written only by the main loop */

/* Hardware acceptance filter: 16-bit ID-LIST mode, 4 IDs in one bank.
 * Only 0x100 / 0x200 / 0x300 are let into FIFO0 (4th slot repeats 0x300). */
static HAL_StatusTypeDef can_filter_init(void)
{
    CAN_FilterTypeDef f;

    f.FilterBank           = 0;
    f.FilterMode           = CAN_FILTERMODE_IDLIST;
    f.FilterScale          = CAN_FILTERSCALE_16BIT;
    f.FilterIdHigh         = (uint32_t)(CAN_ID_BMS_PACK   << 5);   /* STDID sits in bits 15..5 */
    f.FilterIdLow          = (uint32_t)(CAN_ID_VCU_CMD    << 5);
    f.FilterMaskIdHigh     = (uint32_t)(CAN_ID_INV_STATUS << 5);   /* in LIST mode = 3rd ID    */
    f.FilterMaskIdLow      = (uint32_t)(CAN_ID_INV_STATUS << 5);   /* in LIST mode = 4th ID    */
    f.FilterFIFOAssignment = CAN_RX_FIFO0;
    f.FilterActivation     = CAN_FILTER_ENABLE;
    f.SlaveStartFilterBank = 14;         /* irrelevant on F407 with only CAN1 used */

    return HAL_CAN_ConfigFilter(&hcan1, &f);
}

HAL_StatusTypeDef can_bus_start(void)
{
    if (can_filter_init() != HAL_OK)                 return HAL_ERROR;
    if (HAL_CAN_Start(&hcan1) != HAL_OK)             return HAL_ERROR;
    return HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
}

HAL_StatusTypeDef can_bus_send(uint32_t id, const uint8_t *data, uint8_t dlc)
{
    CAN_TxHeaderTypeDef h;
    uint32_t mailbox;

    h.StdId              = id;
    h.ExtId              = 0;
    h.IDE                = CAN_ID_STD;
    h.RTR                = CAN_RTR_DATA;
    h.DLC                = dlc;
    h.TransmitGlobalTime = DISABLE;

    if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) == 0u) {
        g_can_stats.tx_fail++;
        return HAL_BUSY;
    }
    if (HAL_CAN_AddTxMessage(&hcan1, &h, (uint8_t *)data, &mailbox) != HAL_OK) {
        g_can_stats.tx_fail++;
        return HAL_ERROR;
    }
    g_can_stats.tx_ok++;
    return HAL_OK;
}

uint8_t can_bus_rx_pop(can_msg_t *m)
{
    if (s_head == s_tail) return 0;
    *m = s_rxq[s_tail];
    s_tail = (uint8_t)((s_tail + 1u) & RXQ_MASK);
    return 1;
}

/* Runs in interrupt context (CAN1_RX0_IRQn) - keep it short */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rh;
    can_msg_t m;

    while (HAL_CAN_GetRxFifoFillLevel(hcan, CAN_RX_FIFO0) > 0u) {
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rh, m.data) != HAL_OK) break;
        if (rh.IDE != CAN_ID_STD) continue;
        m.id  = rh.StdId;
        m.dlc = (uint8_t)rh.DLC;

        uint8_t next = (uint8_t)((s_head + 1u) & RXQ_MASK);
        if (next == s_tail) { g_can_stats.rx_overflow++; continue; }
        s_rxq[s_head] = m;
        s_head = next;
    }
}
