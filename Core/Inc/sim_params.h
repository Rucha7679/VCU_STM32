/*
 * sim_params.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

/* sim_params.h - the "knobs" of the simulation.
 * Change them (1) in sim_params.c defaults, (2) with the 4 buttons on the board,
 * or (3) live in the debugger: add g_sim.xxx to "Live Expressions" and edit. */
#ifndef SIM_PARAMS_H
#define SIM_PARAMS_H
#include <stdint.h>

typedef struct {
    uint8_t soc_pct;        /* BMS : state of charge          0..100 %          */
    uint16_t pack_dV;       /* BMS : pack voltage             0.1 V units       */
    int16_t current_dA;     /* BMS : pack current (+discharge) 0.1 A units      */
    int8_t  batt_temp_C;    /* BMS : hottest cell             degC              */
    uint8_t throttle_pct;   /* VCU : pedal                    0..100 %          */
    uint8_t gear;           /* VCU : 0 = N, 1 = D (forward), 2 = R (reverse)    */
    int8_t  inv_temp_C;     /* INV : inverter temperature     degC              */
} sim_inputs_t;

extern volatile sim_inputs_t g_sim;

#endif
