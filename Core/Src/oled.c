/*
 * oled.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */


#include "oled.h"
#include "app_config.h"
#include "font5x7.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern I2C_HandleTypeDef hi2c1;          /* created by CubeMX in main.c */

static uint8_t s_fb[OLED_WIDTH * OLED_PAGES];   /* 1024 bytes: page-major, bit0 = top row of page */
static uint8_t s_ok;

/* SSD1306 start-up sequence (128x64, internal charge pump, horizontal addressing) */
static const uint8_t k_init[] = {
    0xAE,             /* display OFF                               */
    0xD5, 0x80,       /* clock divide / oscillator                 */
    0xA8, 0x3F,       /* multiplex ratio = 64                      */
    0xD3, 0x00,       /* display offset = 0                        */
    0x40,             /* start line = 0                            */
    0x8D, 0x14,       /* charge pump ON                            */
    0x20, 0x00,       /* horizontal addressing mode                */
    0xA1,             /* segment remap (column 127 -> SEG0)        */
    0xC8,             /* COM scan direction remapped               */
    0xDA, 0x12,       /* COM pins: alternative config              */
    0x81, 0xCF,       /* contrast                                  */
    0xD9, 0xF1,       /* pre-charge                                */
    0xDB, 0x40,       /* VCOMH deselect level                      */
    0xA4,             /* resume from RAM                           */
    0xA6,             /* normal (non-inverted) display             */
    0x2E,             /* scrolling off                             */
    0xAF              /* display ON                                */
};

/* control byte 0x00 -> following bytes are COMMANDS, 0x40 -> following bytes are GRAM DATA */
static HAL_StatusTypeDef oled_write(uint8_t ctrl, const uint8_t *d, uint16_t n)
{
    return HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, ctrl, I2C_MEMADD_SIZE_8BIT,
                             (uint8_t *)d, n, OLED_I2C_TIMEOUT_MS);
}

static void i2c_recover(void)
{
    (void)HAL_I2C_DeInit(&hi2c1);
    (void)HAL_I2C_Init(&hi2c1);
}

uint8_t oled_init(void)
{
    HAL_Delay(100);                                  /* panel power-up time */
    s_ok = (uint8_t)(oled_write(0x00, k_init, sizeof k_init) == HAL_OK);
    if (!s_ok) i2c_recover();
    oled_clear();
    if (s_ok) oled_update();
    return s_ok;
}

void oled_clear(void) { memset(s_fb, 0, sizeof s_fb); }

void oled_update(void)
{
    static const uint8_t k_window[] = { 0x21, 0x00, 0x7F,    /* columns 0..127 */
                                        0x22, 0x00, 0x07 };  /* pages   0..7   */
    if (!s_ok) {                                     /* display missing/lost: try to bring it back */
        if (oled_write(0x00, k_init, sizeof k_init) != HAL_OK) { i2c_recover(); return; }
        s_ok = 1;
    }
    if (oled_write(0x00, k_window, sizeof k_window) != HAL_OK ||
        oled_write(0x40, s_fb, sizeof s_fb)         != HAL_OK) {
        s_ok = 0;
        i2c_recover();
    }
}

void oled_pixel(uint8_t x, uint8_t y, uint8_t on)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT) return;
    uint16_t i = (uint16_t)((y >> 3) * OLED_WIDTH + x);
    if (on) s_fb[i] |=  (uint8_t)(1u << (y & 7u));
    else    s_fb[i] &= (uint8_t)~(1u << (y & 7u));
}

void oled_text(uint8_t x, uint8_t page, const char *s, uint8_t inverted)
{
    if (page >= OLED_PAGES) return;
    while (*s && (uint16_t)x + 6u <= OLED_WIDTH) {
        uint8_t c = (uint8_t)*s++;
        if (c < 32u || c > 127u) c = '?';
        const uint8_t *g = font5x7[c - 32u];
        uint8_t *dst = &s_fb[page * OLED_WIDTH + x];
        for (uint8_t i = 0; i < 5u; i++) dst[i] = inverted ? (uint8_t)~g[i] : g[i];
        dst[5] = inverted ? 0xFFu : 0x00u;           /* 1 px gap between characters */
        x += 6u;
    }
}

void oled_line(uint8_t page, uint8_t inverted, const char *fmt, ...)
{
    char buf[OLED_COLS + 1u];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    for (size_t n = strlen(buf); n < OLED_COLS; n++) { buf[n] = ' '; buf[n + 1] = 0; }  /* pad */
    oled_text(0, page, buf, inverted);
}

void oled_bar(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t pct)
{
    if (pct > 100u) pct = 100u;
    for (uint8_t i = 0; i < w; i++) { oled_pixel((uint8_t)(x + i), y, 1); oled_pixel((uint8_t)(x + i), (uint8_t)(y + h - 1u), 1); }
    for (uint8_t j = 0; j < h; j++) { oled_pixel(x, (uint8_t)(y + j), 1); oled_pixel((uint8_t)(x + w - 1u), (uint8_t)(y + j), 1); }
    uint16_t fill = (uint16_t)(((uint16_t)(w - 2u) * pct) / 100u);
    for (uint16_t i = 0; i < fill; i++)
        for (uint8_t j = 1; j + 1u < h; j++)
            oled_pixel((uint8_t)(x + 1u + i), (uint8_t)(y + j), 1);
}
