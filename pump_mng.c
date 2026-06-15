
#include "mcc_generated_files/mcc.h"
#include "model_config.h"
#include "pump_mng.h"
#include "flowmeter_mng.h"
#include "system_tic.h"
#include "triac_mng.h"
#include "ZERO_crossing.h"
#include "Input_filtering.h"
#include "eeprom_mng.h"
#include "Debug.h"

#define LOAD_ALIVE_TIMER 2

//----------------------------------------------------------------------------
//Local variables definitions
struct {
  uint8_t reinit_recovery:1;  
  uint8_t reinit_dispensing:1;
}fl_pump;


uint8_t timer_keep_recovry_fnct_alive;
uint8_t pump_status;
uint16_t rq_water_qty;

//----------------------------------------------------------------------------
/*
 * non fa mai male inizializzare una funzione, no ?
 */
void PUMP_ini()
{
    fl_pump.reinit_recovery = 1;
    fl_pump.reinit_dispensing = 1;
    TRIAC_water_pump_config(PUMP_OFF, NULL, NULL, NULL);
    FLOWMETER_ini();
}


/*
 * To be put on the main loop
 */
void PUMP_run ()
{
    if (GET_Sw100msTIC())
    {
        if (timer_keep_recovry_fnct_alive != 0)
            timer_keep_recovry_fnct_alive --;
    }
    
    if (timer_keep_recovry_fnct_alive == 0)
    {
        fl_pump.reinit_recovery = 1;
        pump_status = NO_MSG;
    }
}

/*
 * Usare questa funzione per ripristinare il circuito dopo allarme bollicine..
 * Necessita di sapere quanti impulsi sono da fare per il recovery
 */
void PUMP_recovery_empty_circuit (uint8_t pulse_for_recovery)
{
    #define INIT            0
    #define PHASE_PUMP_ON   1
    #define PHASE_PUMP_OFF  2
    #define RELOAD          3
    #define END             4
    
    #define LOAD_TIME_PUMP_ON       10 //@100ms
    #define LOAD_TIME_PUMP_OFF      20 //@100ms
    #define LOAD_MAX_RECOVERY_TIME  260//@100ms
    
    #define LOAD_TIME_PUMP_ON_SOFT  70
    
    static uint8_t recovery_sequence;
    static uint8_t time_pump_phase;
    static uint16_t recovery_max_time;
    
    rq_water_qty = pulse_for_recovery;
    
    //timer che tiene viva la funzione ed evita il reinit 
    timer_keep_recovry_fnct_alive = LOAD_ALIVE_TIMER;
    
    //check se necessario reinit della funzione
    if (fl_pump.reinit_recovery)
    {
        fl_pump.reinit_recovery = 0;
        recovery_sequence = INIT;
    }
    
    if (GET_Sw100msTIC())
    {
        if (time_pump_phase != 0)
            time_pump_phase --;
        
        if(recovery_max_time != 0)
            recovery_max_time --;
    }
    
    //questa funzione monitora il flussimetro e resetta l'allarme circuito bloccato
    FLOWMETER_block_recovery(pulse_for_recovery);

    if (FLOWMETER_alarm_status() == FLUX_BLOCKED_HARD)
    {
        switch (recovery_sequence)
        {
            case INIT:
                time_pump_phase = LOAD_TIME_PUMP_ON;
                recovery_sequence = PHASE_PUMP_ON;
                recovery_max_time = LOAD_MAX_RECOVERY_TIME;
            break;

            case PHASE_PUMP_ON:
                if (time_pump_phase !=0)
                {
                    TRIAC_water_pump_config(PUMP_ON, PUMP_FULL_MODE, 0,0);
                    //innesco verso zero contropressione perchè presente accessorio
                    if (GET_ext_sw_combo() == IFD_CARAFE || GET_ext_sw_combo() == DESC_WATER_PIPE)
                        TRIAC_ev_water_mode(0);
                    //innesco verso TMBU, nessun accessorio presente
                    else
                        TRIAC_ev_water_mode(1);
                }
                else
                {
                    recovery_sequence = PHASE_PUMP_OFF;
                    time_pump_phase =  LOAD_TIME_PUMP_OFF;
                }
            break;

            case PHASE_PUMP_OFF:
                if (time_pump_phase !=0)
                {
                    TRIAC_ev_water_mode(0);
                    TRIAC_water_pump_config(PUMP_OFF, PUMP_FULL_MODE, 0,0);
                }
                else
                {
                    if (recovery_max_time != 0)
                    {
                        recovery_sequence = PHASE_PUMP_ON;
                        time_pump_phase =  LOAD_TIME_PUMP_ON;
                    }
                    else
                    {
                        PUMP_ini();
                        TRIAC_ev_combo_mode(EV_COMBO_NONE);
                        recovery_sequence = END;
                    }
                }
            break;

            case END:
            break;
        }
    }
    else if (FLOWMETER_alarm_status() == FLUX_BLOCKED_SOFT)
    {
        switch (recovery_sequence)
        {
            case INIT:
                time_pump_phase = LOAD_TIME_PUMP_ON_SOFT;
                recovery_max_time = LOAD_TIME_PUMP_ON_SOFT;
                recovery_sequence = PHASE_PUMP_ON;
            break;

            case PHASE_PUMP_ON:
                if (time_pump_phase !=0)
                {
                    TRIAC_water_pump_config(PUMP_ON, PUMP_FULL_MODE, 0,0);
                    if (GET_ext_sw_combo() == IFD_CARAFE || GET_ext_sw_combo() == DESC_WATER_PIPE)
                        TRIAC_ev_water_mode(0);
                    else
                        TRIAC_ev_water_mode(1);
                }
                else
                {
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    recovery_sequence = END;
                }

            break;

            case END:
            break;
        }
    }

    if (recovery_max_time != 0 && FLOWMETER_alarm_status() != FLUX_NO_ERROR)
    {
        pump_status = RECOVERY_UNDERWAY;
    }
    else if (recovery_max_time == 0 && FLOWMETER_alarm_status() != FLUX_NO_ERROR)
    {
        if (FLOWMETER_alarm_status() == FLUX_BLOCKED_SOFT)
            DATAEE_update_param(IDX_PAR_ALARM_PUMP,2);
            
        pump_status = RECOVERY_END_WITH_ERROR;
    }
    else  
        pump_status = RECOVERY_COMPLETE;
}

/*
 * Questa funzione prende in carico la richiesta di erogazione acqua e 
 * ne getisce lo svolgimento 
 */
void PUMP_dispense(uint8_t mode, uint16_t pulse_to_go)
{
    static uint16_t flux_pulse_counter;
 
//timer che tiene viva la funzione ed evita il reinit 
    timer_keep_recovry_fnct_alive = LOAD_ALIVE_TIMER;
    
    rq_water_qty = pulse_to_go;
    
    switch (mode)
    {
        case MODE_COFFEE:
            if (FLOWMETER_alarm_status() == FLUX_NO_ERROR)
            {
                flux_pulse_counter = FLOWMETER_get_wat_qty();
            
                if (pulse_to_go >= flux_pulse_counter)
                {
                    pump_status = DISPENSING_UNDERWAY;
                    TRIAC_water_pump_config (PUMP_ON, PUMP_FULL_MODE, 0,0);
                    FLOWMETER_block_check(MODE_COFFEE, FLUX_CONT_MODE);
                }
                else
                {
                    TRIAC_water_pump_config(PUMP_OFF, NULL, NULL, NULL);
                    pump_status = DISPENSING_COMPLETE;
                    TRIAC_ev_water_mode(0);
                }

                //check for max pulse 
                if (flux_pulse_counter > PUMP_MAX_WATER_PULSES)
                {
                    pump_status = DISPENSING_COMPLETE;
                    TRIAC_ev_water_mode(0);
                }
            }
            else
            {
                pump_status = DISPENSE_ERROR;
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
        break;

        case MODE_IFD_PRIMING:

            flux_pulse_counter = FLOWMETER_get_wat_qty();
            
            if(ZEROX_get_system_freq() == HZ_50)
                TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, IFD_PRIMING_ON_PULSES_50HZ,IFD_PRIMING_OFF_PULSES_50HZ);
            else if (ZEROX_get_system_freq() == HZ_60)
                TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, IFD_PRIMING_ON_PULSES_60HZ,IFD_PRIMING_OFF_PULSES_60HZ);

            pump_status = DISPENSING_UNDERWAY;

        break;

        case MODE_IFD_DISPENSING:
            if (FLOWMETER_alarm_status() == FLUX_NO_ERROR)
            {
                flux_pulse_counter = FLOWMETER_get_wat_qty();
                pump_status = DISPENSING_UNDERWAY;

                if(ZEROX_get_system_freq() == HZ_50)
                    TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, IFD_DISP_ON_PULSES_50HZ,IFD_DISP_OFF_PULSES_50HZ);
                else if (ZEROX_get_system_freq() == HZ_60)
                    TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, IFD_DISP_ON_PULSES_60HZ,IFD_DISP_OFF_PULSES_60HZ);                    

                FLOWMETER_block_check(FLUX_MODE_DISP_IFD, FLUX_PULSE_MODE);
            }
            else
            {
                pump_status = DISPENSE_ERROR;
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
            
        break;

        case MODE_DESCALE_ACID:
            if (FLOWMETER_alarm_status() == FLUX_NO_ERROR)
            {
                flux_pulse_counter = FLOWMETER_get_wat_qty();
                
                if (pulse_to_go >= flux_pulse_counter)
                {
                    pump_status = DISPENSING_UNDERWAY;

                    if(ZEROX_get_system_freq() == HZ_50)
                        TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, 12,18);
                    else if (ZEROX_get_system_freq() == HZ_60)
                        TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, 16,23);

                    FLOWMETER_block_check(FLUX_MODE_DESCALE, FLUX_PULSE_MODE);
                }
                else
                {
                    pump_status = DISPENSING_COMPLETE;
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                }
            }
            else
            {
                pump_status = DISPENSE_ERROR;
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
        break;

        case MODE_FULL_ONLY_PUMP_NO_EV:
            if (FLOWMETER_alarm_status() == FLUX_NO_ERROR)
            {            
                flux_pulse_counter = FLOWMETER_get_wat_qty();
                pump_status = DISPENSING_UNDERWAY;
                TRIAC_water_pump_config (PUMP_ON, PUMP_FULL_MODE, 0,0);
                FLOWMETER_block_check(MODE_COFFEE, FLUX_CONT_MODE);
            }
            else
            {
                pump_status = DISPENSE_ERROR;
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
        
        break;
        
        case MODE_CLEAN:
            if (FLOWMETER_alarm_status() == FLUX_NO_ERROR)
            {
                flux_pulse_counter = FLOWMETER_get_wat_qty();
                pump_status = DISPENSING_UNDERWAY;

                if(ZEROX_get_system_freq() == HZ_50)
                    TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, 2,4); //6su50
                else if (ZEROX_get_system_freq() == HZ_60)
                    TRIAC_water_pump_config (PUMP_ON, FLUX_PULSE_MODE, 2,5);

                FLOWMETER_block_check(FLUX_MODE_DISP_IFD, FLUX_PULSE_MODE);
            }
            else
            {
                pump_status = DISPENSE_ERROR;
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }                
        break;
            
        case MODE_EMPTYING:
            flux_pulse_counter = FLOWMETER_get_wat_qty();
            TRIAC_water_pump_config (PUMP_ON, PUMP_FULL_MODE, 0,0);
            
            //NON QUA! rompe i collioni alla linea di produzione.
            //FLOWMETER_block_check(MODE_COFFEE, FLUX_CONT_MODE);
        break;
    }
}
    
/*
 * Questa funzione rende noto all'esterno cosa sta facendo la pompa
 */
uint8_t PUMP_get_status()
{
    return (pump_status);
}

uint16_t PUMP_get_req_wat_qty()
{
    return (rq_water_qty);
}
        
       
        