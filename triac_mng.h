/**
 * @file:   triac_mng.h
 * @brief:  High level load manager. Collect request from upper layer.
 * @author: Matteo Stecca
 * @date:   April 2015
 */

#include <stdint.h>

//------------------------------------------------------------------------------
/// Load init - All loads off
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_mng_ini ();

//------------------------------------------------------------------------------
/// Request to switch off all loads
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_rq_all_off ();
//------------------------------------------------------------------------------
/// Incoming power index (0 - 10) for the heater
/// @param power index value 0 (0%) to 10 (100%)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_heater_power_idx (uint8_t h_idx);

//------------------------------------------------------------------------------
/// Incoming power index (0 - 10) for the steamer
/// @param power index value 0 (0%) to 10 (100%)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_steamer_power_idx (uint8_t s_idx);

//------------------------------------------------------------------------------
/// Ev Water command
/// @param 1 (on) / 0 (off)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_ev_water_mode (uint8_t rq_status);

//------------------------------------------------------------------------------
/// Ev Steam command
/// @param 1 (on) / 0 (off)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_ev_steam_mode (uint8_t rq_status);

//------------------------------------------------------------------------------
/// Ev combo mode: set up a config for both ev 
/// @param 1 (on) / 0 (off)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_ev_combo_mode (uint8_t rq_ev_combo);
    typedef enum
    {
        EV_COMBO_NONE  = 0,
        EV_COMBO_ONLY_WATER,
        EV_COMBO_ONLY_STEAM,
        EV_COMBO_WATER_AND_STEAM,

        EV_COMBO_LAST_ITEM
    }ev_combo;
//------------------------------------------------------------------------------
/// Water pump set up
/// @param enable_cmd (1/0) - pulse_mode (1 on / 0 off)
///        on_wave (ON number of positive edge sine wave pump)
///        off_wave (OFF number of positive edge sine wave pump)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_water_pump_config (uint8_t enable_cmd, uint8_t pulse_mode, uint8_t on_wave, uint8_t off_wave);

typedef enum
{
    PUMP_OFF = 0,
    PUMP_ON,
    
    PUMP_ENABLE_LAST_ITEM,
}e_pump_enable;

/******************************************************************************
 * uint8_t TRIAC_pump_get_mode()
 * Is the pump driven pulse or full mode?
 ******************************************************************************/
uint8_t TRIAC_pump_get_mode();

typedef enum
{
    PUMP_FULL_MODE = 0,
    PUMP_PULSE_MODE,
    
    PUMP_LAST_ITEM,
}e_pump_pulse_mode;


typedef enum
{
    POW_0PC  = 0,
    POW_20PC,
    POW_40PC,
    POW_50PC,
    POW_60PC,
    POW_80PC,
    POW_100PC,
            
    LAST_POW_ITEM
}e_power_percent_value;


//------------------------------------------------------------------------------
/// This is the core function. Need to be put on the main loop
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_mng ();

/*
 * Immagine dei carichi attualmente attivi. 
 */
uint8_t TRIAC_get_current_status();

/*
 * Test stato attuale di ogni signolo carico
 */
bit TRIAC_get_heater_status();
bit TRIAC_get_steamer_status();
bit TRIAC_get_pump_status();
bit TRIAC_get_ev_steam_status();
bit TRIAC_get_ev_water_status();
