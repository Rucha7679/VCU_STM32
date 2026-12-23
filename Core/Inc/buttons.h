/*
 * buttons.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#ifndef BUTTONS_H
#define BUTTONS_H
#include <stdint.h>

typedef enum { BTN_PAGE = 0, BTN_SEL, BTN_UP, BTN_DOWN, BTN_COUNT } btn_id_t;

#define BTN_EV_PRESS    0x01u   /* debounced press edge                    */
#define BTN_EV_SHORT    0x02u   /* released before the long-press time     */
#define BTN_EV_LONG     0x04u   /* held for BTN_LONG_PRESS_MS (fires once) */
#define BTN_EV_REPEAT   0x08u   /* auto-repeat while held (UP / DOWN only) */

void    buttons_init(void);
void    buttons_poll(void);                 /* call every ~10 ms */
uint8_t buttons_take(btn_id_t id);          /* returns and clears pending events */
#endif
