/*
 * inverter_sim.h
 *
 *  Created on: Nov 12, 2026
 *      Author: rucha
 */

#ifndef INVERTER_SIM_H
#define INVERTER_SIM_H
#include "can_db.h"
void inverter_sim_init(void);
void inverter_sim_on_vcu_cmd(const vcu_cmd_t *c);  /* called when 0x200 arrives */
void inverter_sim_step(void);                      /* motor model, every 10 ms  */
void inverter_sim_tx(void);                        /* sends 0x300               */
#endif
