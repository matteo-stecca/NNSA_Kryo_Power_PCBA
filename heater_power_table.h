/* 
 * File:   heater_power_table.h
 * Author: LELMS403
 *
 * Created on 20 luglio 2016, 16.59
 */

#ifndef HEATER_POWER_TABLE_H
#define	HEATER_POWER_TABLE_H

#ifdef	__cplusplus
extern "C"
{
#endif

#include <stdint.h>
    
//in base all'indice di flusso e alla potenza del sistema restituisce il min val di potenza tale per cui la temperatura della caldaaia
//si stabilizza sopra il set point
uint8_t HEATER_get_max_power (uint8_t system_class_power , uint8_t current_ix_flow);

//in base all'indice di flusso e alla potenza del sistema restituisce il min val di potenza tale per cui la temperatura della caldaaia
//si stabilizza sotto il set point
uint8_t HEATER_get_min_power (uint8_t system_class_power , uint8_t current_ix_flow);

uint8_t HEATER_trim_power ( uint8_t system_class_power, uint8_t current_ix_flow);

#ifdef	__cplusplus
}
#endif

#endif	/* HEATER_POWER_TABLE_H */

