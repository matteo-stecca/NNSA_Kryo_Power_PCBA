/*
 * Funzione svuotamente idraulico
 */

#include "mcc_generated_files/mcc.h"
#include "emptying_fluid_fnct.h"
#include "pump_mng.h"
#include "flowmeter_mng.h"
#include "thermoblock_mng.h"
#include "steamer_mng.h"
#include "external_ntc_table.h"
#include "Input_filtering.h"
#include "led_cfg.h"
#include "system_tic.h"
#include "triac_mng.h"

uint8_t emptying_sequence;
uint8_t vis_sequence;

void EMPTYING_FLUID_visual();

/*
 * INIT function
 */
void EMPTYING_FLUID_ini()
{
    emptying_sequence = EMPTYING_START; 
    TRIAC_ev_combo_mode(EV_COMBO_NONE);
    vis_sequence = 0;
}

/*
 * Restituisce lo stato di avanzamento della funzione
 */
uint8_t EMPTYING_FLUID_get_status ()
{
    return (emptying_sequence);
}

/*
 * The core : questa è la funzione
 */
void EMPTYING_FLUID_fnct()
{
    #define LOAD_EXIT_TIMER 300 //30secondi @ 0.1s TIC
    
    static uint16_t wait_time;
    
    if (wait_time != 0 && GET_Sw100msTIC())
        wait_time --;
    
    EMPTYING_FLUID_visual();
    
    switch (emptying_sequence)
	{
        case EMPTYING_START:
            THRMBLK_run(DISABLE,0);
            STEAMER_run(STEAMER_DISABLE,0);
            
            wait_time = LOAD_EXIT_TIMER;
            
            if (!ACT_WARM_MILK_KEY && !ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY)
            emptying_sequence = EMPTYING_WAIT_FOR_KEY;
        break;
        
        case EMPTYING_WAIT_FOR_KEY:
            //if (GET_milk_menu_sts() == MILK_KEY_SHORT_PRESS && !ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY)
            if (TRN_HOT_FOAM_KEY)
                emptying_sequence = EMPTYING_TILL_ALM;
            
            if(wait_time == 0 || PRG_HOT_FOAM_KEY)
                emptying_sequence = EMPTYING_WAIT_EXPIRED;
        break;
        
		case (EMPTYING_TILL_ALM):
			// Wait untill Water Pump allarm
            THRMBLK_run(DISABLE,0);
            STEAMER_run(STEAMER_DISABLE,0);
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            PUMP_dispense(MODE_FULL_ONLY_PUMP_NO_EV, PUMP_FOREVER_PULSES);
            
            if (PUMP_get_status() == DISPENSE_ERROR)
            {
                emptying_sequence = EMPTYING_FULL_PUMP;
                wait_time = PR_dTIME_9SEC;
            }

        break;

		case (EMPTYING_FULL_PUMP):
			//per svuotare il circuito pompo per altri 9s in piena.
			TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            PUMP_dispense(MODE_EMPTYING,0); //< questo modo pompa se ne sbatte le balle dell'allarme bolla
            
            if (wait_time == 0)
            {
                PUMP_ini();
                emptying_sequence = EMPTYING_IFD_SIDE;
            }
            
		break;

		case (EMPTYING_IFD_SIDE):
			// attesa svuotamento caldaia IFD
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
            STEAMER_run(STEAMER_KEEP_RTU_CRTL, EMPTYING_STEAMER_SP);
            
            if (ADC_GetFilteredValue(STEAMER) >= EMPTYING_STEAMER_SP)
            {
                STEAMER_run(STEAMER_DISABLE,0);
                emptying_sequence = EMPTYING_COFFEE_SIDE;
            }
		break;

		case (EMPTYING_COFFEE_SIDE):
			// attesa svuotamento caldaia CAFFE'
			TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            THRMBLK_run(EMPTY_SYSTEM,EMPTYING_THERMOBLOCK_SP);

            if(ADC_GetFilteredValue(HEATER_OUT) >= EMPTYING_THERMOBLOCK_SP)
            {
                THRMBLK_run(DISABLE,0);
                emptying_sequence = EMPTYING_FULL_PUMP_2;
                wait_time = PR_dTIME_25SEC;
            }

        break;

		case (EMPTYING_FULL_PUMP_2):
            
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            
            if (wait_time < PR_dTIME_15SEC && wait_time != 0)
                PUMP_dispense(MODE_EMPTYING,0); //< questo modo pompa se ne sbatte le balle dell'allarme bolla
            else if (wait_time == 0)
            {
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
                emptying_sequence = EMPTYING_COMPLETE;
            }

        break;

		case EMPTYING_COMPLETE:
        case EMPTYING_WAIT_EXPIRED:
			// end funzione e spegnimento macchina.
            EMPTYING_FLUID_ini();
		break;

		default:
            emptying_sequence = EMPTYING_START;
        break;
	}
    
}

/*
 * Gestione del led U.I durante la fase di svuotamento.
 */
void EMPTYING_FLUID_visual()
{
    #define START               0
    #define ONLY_LONG           1
    #define ONLY_MILK_AND_SHORT 2
    
    static uint8_t empty_seq_timer;
    
    LED_ini();
    
    if (empty_seq_timer != 0 && GET_Sw100msTIC())
        empty_seq_timer --;
    
    if (emptying_sequence > EMPTYING_WAIT_FOR_KEY)
    {
        switch (vis_sequence)
        {
            case START:
                empty_seq_timer = PR_dTIME_1SEC;
                vis_sequence = ONLY_LONG;
            break;

            case ONLY_LONG:
                LedCfg.status[LED_LONG_COFFEE] = SET_ON;

                if (empty_seq_timer == 0)
                {
                    empty_seq_timer = PR_dTIME_1SEC;
                    vis_sequence = ONLY_MILK_AND_SHORT;
                }
            break;

            case ONLY_MILK_AND_SHORT:
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                LedCfg.status[LED_MILK] = SET_ON;

                if (empty_seq_timer == 0)
                {
                    vis_sequence = START;
                }            
            break;

            default :
                vis_sequence = START;
            break;
        }        
    }
    else
    {
        LedCfg.status[LED_MILK] = SET_BLINK_FAST;
    }
}

        