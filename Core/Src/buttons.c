/*
 * buttons.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "buttons.h"
#include "app_config.h"

typedef struct {
    GPIO_TypeDef  *port;
    uint16_t       pin;
    GPIO_PinState  active;      /* pin level when pressed */
    uint8_t        repeat_en;
    /* runtime */
    uint8_t        last_raw, stable, long_done;
    uint32_t       t_change, t_press, t_rep;
    uint8_t        ev;
} btn_t;

static btn_t s_btn[BTN_COUNT] = {
    [BTN_PAGE] = { APP_BTN_PAGE_PORT, APP_BTN_PAGE_PIN, GPIO_PIN_SET,   0 },  /* on-board, pull-down => active HIGH */
    [BTN_SEL]  = { APP_BTN_SEL_PORT,  APP_BTN_SEL_PIN,  GPIO_PIN_RESET, 0 },  /* external, to GND, internal pull-up */
    [BTN_UP]   = { APP_BTN_UP_PORT,   APP_BTN_UP_PIN,   GPIO_PIN_RESET, 1 },
    [BTN_DOWN] = { APP_BTN_DOWN_PORT, APP_BTN_DOWN_PIN, GPIO_PIN_RESET, 1 },
};

void buttons_init(void)
{
    uint32_t now = HAL_GetTick();
    for (int i = 0; i < BTN_COUNT; i++) {
        btn_t *b = &s_btn[i];
        b->last_raw = b->stable = b->long_done = 0;
        b->t_change = b->t_press = b->t_rep = now;
        b->ev = 0;
    }
}

void buttons_poll(void)
{
    uint32_t now = HAL_GetTick();

    for (int i = 0; i < BTN_COUNT; i++) {
        btn_t *b = &s_btn[i];
        uint8_t raw = (uint8_t)(HAL_GPIO_ReadPin(b->port, b->pin) == b->active);

        if (raw != b->last_raw) { b->last_raw = raw; b->t_change = now; }

        /* accept a new level only after it was stable for BTN_DEBOUNCE_MS */
        if (raw != b->stable && (now - b->t_change) >= BTN_DEBOUNCE_MS) {
            b->stable = raw;
            if (raw) {
                b->ev |= BTN_EV_PRESS;
                b->t_press = now;
                b->t_rep   = now + BTN_REPEAT_DELAY_MS;
                b->long_done = 0;
            } else if (!b->long_done) {
                b->ev |= BTN_EV_SHORT;
            }
        }

        if (b->stable) {
            if (!b->long_done && (now - b->t_press) >= BTN_LONG_PRESS_MS) {
                b->long_done = 1;
                b->ev |= BTN_EV_LONG;
            }
            if (b->repeat_en && (int32_t)(now - b->t_rep) >= 0) {
                b->ev |= BTN_EV_REPEAT;
                b->t_rep = now + BTN_REPEAT_PERIOD_MS;
            }
        }
    }
}

uint8_t buttons_take(btn_id_t id)
{
    uint8_t e = s_btn[id].ev;
    s_btn[id].ev = 0;
    return e;
}
