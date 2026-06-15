/**
 * @file:   triac_mng.c
 * @brief:  High level load manager. Collect request from upper layer.
 * @author: Matteo Stecca
 * @date:   April 2015
 */

#include <pic18f26q10.h>

#include "triac_mng.h"
#include "triac_driver.h"
#include "Debug.h"

///Local variables -----------------------------------

uint8_t heater_pwr_idx;
uint8_t steamer_pwr_idx;
uint8_t ev_water_cmd;
uint8_t ev_steam_cmd;

uint8_t pump_on_wave;
uint8_t pump_off_wave;
uint8_t pump_enable_cmd;
uint8_t pump_pulse_mode;

uint8_t act_all_loads_off;
uint8_t power_shrinked_value;

//------------------------------------------------------------------------------
/// Load init - All loads off
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_mng_ini ()
{
	Load.Heater.Enable = 0;
	Load.Steamer.Enable = 0;
	Load.Water_pump.Enable = 0;
//	Load.Ev_water.Enable = 0;
//	Load.Ev_steam.Enable = 0;
}

//------------------------------------------------------------------------------
/// Request to switch off all loads
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_rq_all_off ()
{
	act_all_loads_off = 1;
}

//------------------------------------------------------------------------------
/// Incoming power index (0 - 10) for the heater
/// @param power index value 0 (0%) to 10 (100%)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_heater_power_idx (uint8_t h_idx)
{
	heater_pwr_idx = h_idx;
}

//------------------------------------------------------------------------------
/// Incoming power index (0 - 10) for the steamer
/// @param power index value 0 (0%) to 10 (100%)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_steamer_power_idx (uint8_t s_idx)
{
	steamer_pwr_idx = s_idx;
}

//------------------------------------------------------------------------------
/// Ev Water command
/// @param 1 (on) / 0 (off)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_ev_water_mode (uint8_t rq_status)
{
	ev_water_cmd = rq_status;
}

//------------------------------------------------------------------------------
/// Ev Steam command
/// @param 1 (on) / 0 (off)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_ev_steam_mode (uint8_t rq_status)
{
	ev_steam_cmd = rq_status;
}

/******************************************************************************
 * uint8_t TRIAC_pump_get_mode()
 * Is the pump driven pulse or full mode?
 ******************************************************************************/
uint8_t TRIAC_pump_get_mode()
{
    return (pump_pulse_mode);
}

void TRIAC_ev_combo_mode (uint8_t rq_ev_combo)
{
    if (rq_ev_combo == EV_COMBO_NONE)
    {
        ev_water_cmd = 0;
        ev_steam_cmd = 0;
    }
    else if (rq_ev_combo == EV_COMBO_ONLY_WATER)
    {
        ev_water_cmd = 1;
        ev_steam_cmd = 0;      
    }
    else if (rq_ev_combo == EV_COMBO_ONLY_STEAM)
    {
        ev_water_cmd = 0;
        ev_steam_cmd = 1;        
    }
    else if (rq_ev_combo == EV_COMBO_WATER_AND_STEAM)
    {
        ev_water_cmd = 1;
        ev_steam_cmd = 1;      
    }
    else
    {
        ev_water_cmd = 0;
        ev_steam_cmd = 0;        
    }
}

//------------------------------------------------------------------------------
/// Water pump set up
/// @param enable_cmd (1/0) - pulse_mode (1 on / 0 off)
///        on_wave (ON number of positive edge sine wave pump)
///        off_wave (OFF number of positive edge sine wave pump)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_water_pump_config (uint8_t enable_cmd, uint8_t pulse_mode, uint8_t on_wave, uint8_t off_wave)
{
	pump_pulse_mode = pulse_mode;
	pump_on_wave = on_wave;
	pump_off_wave = off_wave;
	pump_enable_cmd = enable_cmd;
}

//------------------------------------------------------------------------------
/// This is the core function. Need to be put on the main loop
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_mng ()
{
	#define TRIAC_LATCH_TIME	50 ///800us @ 16us per tic

	//Heater & Steamer ---------------------------------------------
    if (heater_pwr_idx != 0 && !Load.Steamer.Enable)
	{
		Load.Heater.Enable = 1;
		Load.Heater.Latch_time_us = TRIAC_LATCH_TIME;
		Load.Heater.Power_Idx = heater_pwr_idx;
	}
	else
	{
		Load.Heater.Enable = 0;
	}

	if (steamer_pwr_idx != 0 && !Load.Heater.Enable)
	{
		Load.Steamer.Enable = 1;
		Load.Steamer.Latch_time_us = TRIAC_LATCH_TIME;
		Load.Steamer.Power_Idx = steamer_pwr_idx;
	}
	else
	{
		Load.Steamer.Enable = 0;
	}

	//Elettrovongole ----------------------------------------

	if (ev_water_cmd)
		Load.Ev_water.Enable = 1;
	else
		Load.Ev_water.Enable = 0;

	if (ev_steam_cmd)
		Load.Ev_steam.Enable = 1;
	else
		Load.Ev_steam.Enable = 0;

	//Water pump -------------------------------------------

	if (pump_enable_cmd)
	{
		Load.Water_pump.Enable = 1;

		if (pump_pulse_mode == 1)
		{
			Load.Water_pump.Pulse_mode_enable = 1;
            Load.Water_pump.On_wave_number = pump_on_wave;
			Load.Water_pump.Off_wave_number = pump_off_wave;
			Load.Water_pump.Latch_time_us = TRIAC_LATCH_TIME;
		}
        else
        {
            Load.Water_pump.Pulse_mode_enable = 0;
            Load.Water_pump.On_wave_number = 0;
			Load.Water_pump.Off_wave_number = 0;
        }
	}
	else
    {
		Load.Water_pump.Enable = 0;
    }

	//richieste di accensione / spegnimento collettive
	if (act_all_loads_off)
	{
		act_all_loads_off = 0;

		Load.Ev_steam.Enable = 0;
		Load.Ev_water.Enable = 0;
		Load.Heater.Enable = 0;
		Load.Steamer.Enable = 0;
		Load.Water_pump.Enable = 0;
	}

    TRIAC_loads_magazine();
}


/*
 * Mappa dei carichi attivi - solo visualizzazione
 */
uint8_t TRIAC_get_current_status()
{
    union
    {
        uint8_t whole_byte;
        struct
        {
            uint8_t heater      :1;
            uint8_t steamer     :1;
            uint8_t water_pump  :1;
            uint8_t ev_steam    :1;
            uint8_t ev_water    :1;
        }single_bit;
    }u_triac_map;
        
    u_triac_map.whole_byte = 0;
    
    if (Load.Heater.Enable == 1)    u_triac_map.single_bit.heater = 1;
    if (Load.Steamer.Enable == 1)   u_triac_map.single_bit.steamer = 1;
    if (Load.Water_pump.Enable == 1)u_triac_map.single_bit.water_pump = 1;
    if (Load.Ev_steam.Enable == 1)  u_triac_map.single_bit.ev_steam = 1;
    if (Load.Ev_water.Enable == 1)  u_triac_map.single_bit.ev_water = 1;
    
    return (u_triac_map.whole_byte);
}


/*
 * Interrogazione stato dei singoli triac senza estrapolazione. Te si anca deicato però...
 */
bit TRIAC_get_heater_status()
{
    return (Load.Heater.Enable);
}

bit TRIAC_get_steamer_status()
{
    return(Load.Steamer.Enable);
}

bit TRIAC_get_pump_status()
{
    return (Load.Water_pump.Enable);
}

bit TRIAC_get_ev_steam_status()
{
    return (Load.Ev_steam.Enable);
}

bit TRIAC_get_ev_water_status()
{
    return (Load.Ev_water.Enable);
}