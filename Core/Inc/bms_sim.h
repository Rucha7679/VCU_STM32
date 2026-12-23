/*
 * bms_sim.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#ifndef BMS_SIM_H
#define BMS_SIM_H
void bms_sim_init(void);
void bms_sim_tx(void);      /* builds 0x100 from g_sim and sends it on CAN */
#endif
