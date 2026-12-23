/*
 * oled.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#ifndef OLED_DRIVER_H
#define OLED_DRIVER_H
#include <stdint.h>

#define OLED_WIDTH      128u
#define OLED_HEIGHT      64u
#define OLED_PAGES  8u
#define OLED_COLS   21u        /* characters per text line (6 px each) */
#define DEG_C       "\177""C"  /* char 127 in our font = degree sign   */

uint8_t oled_init(void);                       /* 1 = display answered on I2C */
void    oled_clear(void);
void    oled_update(void);                     /* push framebuffer to the panel */
void    oled_pixel(uint8_t x, uint8_t y, uint8_t on);
void    oled_text(uint8_t x, uint8_t page, const char *s, uint8_t inverted);
void    oled_line(uint8_t page, uint8_t inverted, const char *fmt, ...); /* full-width, padded */
void    oled_bar(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t pct);
#endif
