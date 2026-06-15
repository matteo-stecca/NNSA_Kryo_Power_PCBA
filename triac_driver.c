/**
 * @file  triac_driver.c
 * @brief middle level triac driving. process high level request and dispatch to the lower.
 * @author Matteo Stecca
 * @date   April 2015
 */

#include <xc.h>
#include "mcc_generated_files/pin_manager.h"
#include "triac_driver.h"
#include "triac_timer.h"
#include "ZERO_crossing.h"
#include "freeze_heaters_fnct.h"
#include "triac_mng.h"

#define POWER_IX	10
#define TRIAC_ON	1
#define TRIAC_OFF	0

///Local variables ---------------------------------------
//uint8_t zero_x_event;
uint8_t triac_latch_status;

union
{
	uint8_t all;
	struct
	{
		uint8_t heater		:1;
		uint8_t steamer		:1;
		uint8_t water_pump	:1;
		uint8_t ev_steam	:1;
		uint8_t ev_water	:1;
	}single;
}reinit;


//external variables
bit coffee_triac_bullet;
bit steamer_triac_bullet;
bit water_pump_triac_bullet;
bit ev_water_triac_bullet;
bit ev_steam_triac_bullet;
        

//Local variables
bit heater_pattern_ongoing;
bit steamer_pattern_ongoing;
bit heaters_revolver_reload;
bit release_loads_latch_timer;


///Global variables -------------------------------------
volatile T_load Load;

///Local functions prototype ----------------------------
void wr_triac_latch_status_isr();
uint8_t rq_triac_latch_off_isr();
void clr_triac_latch_status_isr();
//void latching_off_triac_isr (uint8_t triac_latch_time_us);

//Qua sotto tabella con controllo temperatura con introduzione indice potenza 80%
uint8_t const TABLE_HEATERS_PATTERN[7][POWER_IX]= // OK! dentro con i flicker con un caffè erogato ogni 30s @1400W
{
    {0,0,0,0,0,0,0,0,0,0}, //  0% su 100ms di periodo
    {1,0,0,0,0,1,0,0,0,0}, // 20% su 100ms di periodo
    {1,0,1,0,0,1,0,1,0,0}, // 40% su 100ms di periodo
    {1,0,1,0,1,0,1,0,1,0}, // 50% su 100ms di periodo
    {1,0,1,0,1,1,0,1,0,1}, // 60% su 100ms di periodo
    {1,1,1,0,1,1,1,1,0,1}, // 80% su 100ms di periodo 
    {1,1,1,1,1,1,1,1,1,1}, //100% su 100ms di periodo    
};


//ma anche no, siamo fuori per fuori con i flicker 1.5PST
//uint8_t const TABLE_HEATERS_PATTERN[11][POWER_IX]= /
//{
//    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},  //  0% su 200ms di periodo
//    {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},  // 10% su 200ms di periodo
//    {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0,0},  // 20% su 200ms di periodo
//    {1,0,0,0,0,1,0,0,0,0,1,0,1,0,0,1,0,1,0,0},  // 30% su 200ms di periodo
//    {1,0,1,0,0,1,0,1,0,0,1,0,1,0,0,1,0,1,0,0},  // 40% su 200ms di periodo
//    {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0},  // 50% su 200ms di periodo flicker OK 
//    {1,1,1,1,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0},  // 60% su 200ms di periodo flicker KO 1.45PST
//    {1,1,1,1,1,1,1,1,1,0,1,0,1,0,1,0,1,0,1,0},  // 70% su 200ms di periodo flicker KO 1.45PST
//    {1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,0,1,0,1,0},  // 80% su 200ms di periodo flicker KO 1.45PST
//    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1,0},  // 90% su 200ms di periodo flicker KO 1.45PST
//    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},  //100% su 200ms di periodo    
//};


void TRIAC_heaters_revolver_reload ()
{
    heaters_revolver_reload = 1;
}

//------------------------------------------------------------------------------
/// Rise info : next zero_x event will clear triac latching time
/// @param none
/// @return none
//------------------------------------------------------------------------------
void wr_triac_latch_status_isr()
{
	triac_latch_status = 1;
}

//------------------------------------------------------------------------------
/// Check if this zero_x event has been request for clear triac latch
/// @param none
/// @return request status
//------------------------------------------------------------------------------
uint8_t rq_triac_latch_off_isr()
{
	return(triac_latch_status);
}

//------------------------------------------------------------------------------
/// Clear info for triac latch time run out event
/// @param none
/// @return none
//------------------------------------------------------------------------------
void clr_triac_latch_status_isr()
{
	triac_latch_status = 0;
}

//------------------------------------------------------------------------------
/// Triac driver core function. This function has to be call by zero_x ISR event.
/// This function can also be called by triac latch timer end ISR.
/// @param none
/// @return none
//------------------------------------------------------------------------------
inline void TRIAC_off_driver (void) //questa diventa funzione solo di spegnimento chiamato da tmr2 800us
{
	TRIAC_timer_disable_isr(); ///< disable further ISR event while still serving this one

	if (rq_triac_latch_off_isr()) ///< Check for ISR event type : Zero_x or latch time ?
	{
        ///Only this load con be driven in pulse mode
        Heater_cmd_LAT  = 0;
        Steamer_cmd_LAT = 0;
        
        //pump has to be switch off only if on pulse mode. Otherwise has to be free to run
        if (TRIAC_pump_get_mode() == PUMP_PULSE_MODE) 
            Pump_cmd_LAT    = 0;

        clr_triac_latch_status_isr(); ///< clear info about ISR event type.
	}
}

/*
 * This is the triac gate latching routine. Call by zero_x isr
 */
void TRIAC_loads_magazine (void)
{
    #define ON_PHASE	0
    #define OFF_PHASE	1
    
    static uint8_t heater_firing_counter;
    static uint8_t steamer_firing_counter;
    static uint8_t pump_sequence;
    static uint8_t on_phase,off_phase;
    
    static uint8_t local_heater_power_idx , local_steamer_power_idx; 
    
    //questo deve essere abilitato da ISR - ricariva la variabile da sparare al prossimo ISR zero_x
    if (heaters_revolver_reload)
    {
        heaters_revolver_reload = 0;
        
        /***********************************************************************
        * Gestione caldaia caffè
        ***********************************************************************/    
        if((Load.Heater.Enable || heater_pattern_ongoing) && FREEZE_heater_get_status() == NOT_LOCKED)
        {
            if (reinit.single.heater)
            {
                reinit.single.heater = 0;
                heater_firing_counter = 0;
            }

            if (heater_firing_counter == 0)
            {
                local_heater_power_idx = Load.Heater.Power_Idx;
            }
            
            if (heater_firing_counter < POWER_IX)
            {
                heater_pattern_ongoing = 1;
                //compilo il campo relativo al carico in questione.
                coffee_triac_bullet = (TABLE_HEATERS_PATTERN[local_heater_power_idx][heater_firing_counter]);
            
                heater_firing_counter ++;
                release_loads_latch_timer = 1;
            }

            if (heater_firing_counter >= POWER_IX)
            {
                heater_pattern_ongoing = 0;
                heater_firing_counter = 0;
            }
        }
        else
        {
            coffee_triac_bullet = 0;
            reinit.single.heater = 1;
        }
    
        /***********************************************************************
        * Gestione caldaia Vapore
        ***********************************************************************/
        if((Load.Steamer.Enable || steamer_pattern_ongoing) && FREEZE_heater_get_status() == NOT_LOCKED)
        {
            if (reinit.single.steamer)
            {
                reinit.single.steamer = 0;
                steamer_firing_counter = 0;
            }

            if (steamer_firing_counter == 0)
            {
                local_steamer_power_idx = Load.Steamer.Power_Idx;
            }
            
            if (steamer_firing_counter < POWER_IX)
            {   
                steamer_pattern_ongoing = 1;
                //compilo il campo relativo al carico in questione.
                steamer_triac_bullet = (TABLE_HEATERS_PATTERN[local_steamer_power_idx][steamer_firing_counter]);

                steamer_firing_counter ++;
                release_loads_latch_timer = 1;
            }

            if (steamer_firing_counter >= POWER_IX)
            {   
                steamer_pattern_ongoing = 0;
                steamer_firing_counter = 0;
            }        
        }
        else
        {
            steamer_triac_bullet = 0;
            reinit.single.steamer = 1;
        }

        /***********************************************************************
        * Gestione pompa
        ***********************************************************************/
        if(Load.Water_pump.Enable)
        {
            if (reinit.single.water_pump)
            {
                reinit.single.water_pump = 0;
                on_phase = Load.Water_pump.On_wave_number;
                off_phase = Load.Water_pump.Off_wave_number;
                pump_sequence = ON_PHASE;
            }

            //Richiesto modo pulsato della pompa
            if (Load.Water_pump.Pulse_mode_enable)
            {
                switch (pump_sequence)
                {
                    case ON_PHASE :
                        if (on_phase != 0)
                        {
                            if (ZEROX_get_slope() == SLOPE_RISE)
                            {
                                water_pump_triac_bullet = TRIAC_ON;
                                on_phase --;
                                release_loads_latch_timer = 1;
                            }
                        }
                        else
                            pump_sequence = OFF_PHASE;
                    break;

                    case OFF_PHASE :
                        if (off_phase != 0)
                        {
                            if (ZEROX_get_slope() == SLOPE_RISE)
                            {
                                water_pump_triac_bullet = TRIAC_OFF;
                                off_phase --;
                            }
                        }

                        if (off_phase == 0)
                        {
                            reinit.single.water_pump = 1;
                        }
                    break;
                }
            }
            //pompa in modo continuo
            else    
            {
                water_pump_triac_bullet = TRIAC_ON;
            }
        }
        else
        {
            water_pump_triac_bullet = TRIAC_OFF;
            reinit.single.water_pump = 1;
        }

        /***********************************************************************
        * Gestione elettrovalvola acqua
        ***********************************************************************/    
        if(Load.Ev_water.Enable)
        {
            ev_water_triac_bullet = 1;
        }
        else
        {
            ev_water_triac_bullet = 0;
            reinit.single.ev_water = 1;
        }

        /***********************************************************************
        * Gestione elettrovalvola vapore
        ***********************************************************************/        
        if(Load.Ev_steam.Enable)
        {
            ev_steam_triac_bullet = 1;
        }
        else    
        {
            ev_steam_triac_bullet = 0;
            reinit.single.ev_steam = 1;
        }
    }
}

//------------------------------------------------------------------------------
/// Set up next isr for clear triac latch status - 800us
/// @param triac gate latch time
/// @return none
//------------------------------------------------------------------------------
void TRIAC_latching_off_isr (uint8_t triac_latch_time_us)
{
    if (release_loads_latch_timer == 1)
    {
        release_loads_latch_timer = 0;
        
        wr_triac_latch_status_isr(); ///< set info for the next ISR event. Will be alatch type one

        if (triac_latch_time_us != 0) ///< check is the gate latch time request is not zero
        {
            TRIAC_timer_load(triac_latch_time_us); ///< Load HW timer for next ISR
            TRIAC_timer_enable_latch_isr(); ///< Enable timer
        }
    }
}
 