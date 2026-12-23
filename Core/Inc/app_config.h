/*
 * app_config.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

/* app_config.h - every tunable number / pin / CAN ID of the project lives here */
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include "main.h"
#include <stdint.h>

/* ------------------------------------------------------------------ */
/* CAN message IDs (11-bit standard frames)                            */
/* ------------------------------------------------------------------ */
#define CAN_ID_BMS_PACK     0x100U   /* BMS      -> VCU       */
#define CAN_ID_VCU_CMD      0x200U   /* VCU      -> Inverter  */
#define CAN_ID_INV_STATUS   0x300U   /* Inverter -> VCU       */

/* ------------------------------------------------------------------ */
/* Task periods [ms]                                                   */
/* ------------------------------------------------------------------ */
#define PERIOD_BTN_MS        10U
#define PERIOD_SIM_MS        10U     /* inverter model + VCU control loop */
#define PERIOD_BMS_TX_MS     100U
#define PERIOD_INV_TX_MS     20U
#define PERIOD_VCU_TX_MS     20U
#define PERIOD_OLED_MS       100U
#define PERIOD_HEARTBEAT_MS  500U
#define RX_TIMEOUT_MS        500U    /* node considered lost after this    */
#define VCU_INIT_TIMEOUT_MS  2000U   /* max wait for BMS+INV after reset   */

/* ------------------------------------------------------------------ */
/* Button timing [ms]                                                  */
/* ------------------------------------------------------------------ */
#define BTN_DEBOUNCE_MS      30U
#define BTN_LONG_PRESS_MS    1000U
#define BTN_REPEAT_DELAY_MS  500U
#define BTN_REPEAT_PERIOD_MS 100U

/* ------------------------------------------------------------------ */
/* Battery (24S Li-ion example: 3.0 V .. 4.2 V per cell)               */
/* Units: voltage 0.1 V, current 0.1 A (+ = discharge), temp degC      */
/* ------------------------------------------------------------------ */
#define PACK_OV_dV              1008   /* 100.8 V  -> BMS over-voltage fault   */
#define PACK_UV_dV              720    /*  72.0 V  -> BMS under-voltage fault  */
#define BATT_OT_C               60     /* over-temperature fault               */
#define BATT_UT_C               (-20)  /* under-temperature fault              */
#define BATT_OC_DISCHG_dA       1500   /* 150.0 A discharge fault              */
#define BATT_OC_CHG_dA          (-1000)/* 100.0 A charge (regen) fault         */

/* VCU torque derating thresholds */
#define DERATE_TEMP_START_C     45     /* 100 % at 45 degC .. 0 % at BATT_OT_C */
#define DERATE_SOC_START        20     /* 100 % at 20 %    .. DERATE_MIN at 5 %*/
#define DERATE_SOC_END          5
#define DERATE_VOLT_START_dV    780    /* 100 % at 78.0 V  .. DERATE_MIN at 73 V*/
#define DERATE_VOLT_END_dV      730
#define DERATE_CURR_START_dA    1200   /* 100 % at 120 A   .. 0 % at 150 A     */
#define DERATE_MIN_PCT          20

/* ------------------------------------------------------------------ */
/* Motor / inverter model                                              */
/* ------------------------------------------------------------------ */
#define TORQUE_MAX_dNm          2000   /* 200.0 Nm                             */
#define MOTOR_MAX_RPM           6000
#define INV_OT_C                105    /* inverter over-temperature fault      */
#define PEDAL_ZERO_PCT          5      /* throttle must be <= this to enter DRIVE */
#define DIR_CHANGE_MAX_RPM      50     /* direction interlock threshold        */
#define INV_ACCEL_MIN_STEP      5      /* rpm per 10 ms at zero torque         */
#define INV_ACCEL_GAIN_STEP     25     /* extra rpm per 10 ms at full torque   */
#define INV_DECEL_STEP          20     /* rpm per 10 ms when slowing down      */
#define INV_DIR_REPORT_RPM      20     /* |speed| below this => direction STOP */

/* ------------------------------------------------------------------ */
/* OLED (SSD1306 128x64, I2C1)                                         */
/* ------------------------------------------------------------------ */
#define OLED_I2C_ADDR           (0x3CU << 1)  /* HAL wants the 8-bit address */
#define OLED_I2C_TIMEOUT_MS     100U

/* ------------------------------------------------------------------ */
/* Pins (independent of the user-labels typed in CubeMX)               */
/* ------------------------------------------------------------------ */
#define APP_BTN_PAGE_PORT       GPIOA   /* blue USER button on the board */
#define APP_BTN_PAGE_PIN        GPIO_PIN_0
#define APP_BTN_SEL_PORT        GPIOE
#define APP_BTN_SEL_PIN         GPIO_PIN_7
#define APP_BTN_UP_PORT         GPIOE
#define APP_BTN_UP_PIN          GPIO_PIN_8
#define APP_BTN_DOWN_PORT       GPIOE
#define APP_BTN_DOWN_PIN        GPIO_PIN_9

#define APP_LED_GREEN_PORT      GPIOD
#define APP_LED_GREEN_PIN       GPIO_PIN_12
#define APP_LED_ORANGE_PORT     GPIOD
#define APP_LED_ORANGE_PIN      GPIO_PIN_13
#define APP_LED_RED_PORT        GPIOD
#define APP_LED_RED_PIN         GPIO_PIN_14
#define APP_LED_BLUE_PORT       GPIOD
#define APP_LED_BLUE_PIN        GPIO_PIN_15

#endif
