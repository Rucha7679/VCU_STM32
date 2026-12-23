/*
 * app.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "app.h"
#include "app_config.h"
#include "bms_sim.h"
#include "buttons.h"
#include "can_bus.h"
#include "can_db.h"
#include "inverter_sim.h"
#include "oled.h"
#include "ui.h"
#include "vcu.h"

extern CAN_HandleTypeDef hcan1;

static uint32_t t_btn, t_sim, t_bms, t_inv, t_vcu, t_oled, t_hb;

/* returns 1 when 'period' ms elapsed; keeps a steady grid unless we fell far behind */
static uint8_t due(uint32_t *t, uint32_t period, uint32_t now)
{
    if ((now - *t) < period) return 0;
    *t += period;
    if ((now - *t) >= period) *t = now;
    return 1;
}

static void led(GPIO_TypeDef *port, uint16_t pin, uint8_t on)
{
    HAL_GPIO_WritePin(port, pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void leds_update(void)
{
    led(APP_LED_ORANGE_PORT, APP_LED_ORANGE_PIN, (uint8_t)(g_vcu.state == VCU_DRIVE || g_vcu.state == VCU_DERATE));
    led(APP_LED_RED_PORT,    APP_LED_RED_PIN,    (uint8_t)(g_vcu.state == VCU_FAULT));
}

/* Emulates the receive side of the three "ECUs" that share the one CAN1 peripheral:
 *   0x100 -> VCU ,  0x300 -> VCU ,  0x200 -> Inverter                              */
static void dispatch_can(void)
{
    can_msg_t m;

    while (can_bus_rx_pop(&m)) {
        if (m.dlc != 8u) continue;
        switch (m.id) {
        case CAN_ID_BMS_PACK: {
            bms_msg_t b; bms_decode(m.data, &b);
            vcu_on_bms(&b);
            g_can_stats.rx_bms++;
            HAL_GPIO_TogglePin(APP_LED_BLUE_PORT, APP_LED_BLUE_PIN);   /* blinks at BMS rate (10 Hz) */
            break; }
        case CAN_ID_INV_STATUS: {
            inv_msg_t i; inv_decode(m.data, &i);
            vcu_on_inv(&i);
            g_can_stats.rx_inv++;
            break; }
        case CAN_ID_VCU_CMD: {
            vcu_cmd_t c; vcu_cmd_decode(m.data, &c);
            inverter_sim_on_vcu_cmd(&c);
            g_can_stats.rx_vcu++;
            break; }
        default:
            break;
        }
    }
}

void app_init(void)
{
    uint8_t oled_ok;

    buttons_init();
    ui_init();
    bms_sim_init();
    inverter_sim_init();
    vcu_init();

    /* splash */
    oled_ok = oled_init();
    oled_clear();
    oled_line(0, 1, "  CAN VCU SIMULATOR");
    oled_line(2, 0, "STM32F407 DISCOVERY");
    oled_line(3, 0, "BMS + VCU + INVERTER");
    oled_line(5, 0, "OLED : %s", oled_ok ? "OK" : "NOT FOUND");
    oled_line(6, 0, "CAN  : %s", (hcan1.Init.Mode == CAN_MODE_LOOPBACK) ? "LOOPBACK" : "NOT LOOPBACK!");
    oled_update();

    if (can_bus_start() != HAL_OK) {
        oled_line(7, 1, "CAN START FAILED");
        oled_update();
        led(APP_LED_RED_PORT, APP_LED_RED_PIN, 1);
        while (1) { }
    }
    oled_line(7, 0, "CAN started");
    oled_update();
    HAL_Delay(1500);
}

void app_run(void)
{
    uint32_t now;

    dispatch_can();                       /* every pass: drain frames received by the ISR */
    now = HAL_GetTick();

    if (due(&t_btn, PERIOD_BTN_MS, now)) { buttons_poll(); ui_handle_buttons(); }

    if (due(&t_sim, PERIOD_SIM_MS, now)) { inverter_sim_step(); vcu_step(); leds_update(); }

    if (due(&t_bms, PERIOD_BMS_TX_MS, now)) bms_sim_tx();
    if (due(&t_inv, PERIOD_INV_TX_MS, now)) inverter_sim_tx();
    if (due(&t_vcu, PERIOD_VCU_TX_MS, now)) vcu_tx();

    if (due(&t_oled, PERIOD_OLED_MS, now))  ui_render();

    if (due(&t_hb, PERIOD_HEARTBEAT_MS, now)) HAL_GPIO_TogglePin(APP_LED_GREEN_PORT, APP_LED_GREEN_PIN);
}
