/*
 * sim_params.c
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#include "sim_params.h"

/* Power-on defaults of the simulation - edit these to change the start-up scenario */
volatile sim_inputs_t g_sim = {
    .soc_pct      = 80,
    .pack_dV      = 888,    /* 88.8 V  */
    .current_dA   = 200,    /* +20.0 A */
    .batt_temp_C  = 30,
    .throttle_pct = 0,
    .gear         = 0,      /* Neutral */
    .inv_temp_C   = 40
};
