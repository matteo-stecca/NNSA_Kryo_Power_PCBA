
/*
 * Esecuzione della funzione caffè
 */

#include "mcc_generated_files/mcc.h"
#include "model_config.h"
#include "coffee_fnct.h"
#include "pump_mng.h"
#include "flowmeter_mng.h"
#include "thermoblock_mng.h"
#include "thermoblock_table.h"
#include "external_ntc_table.h"
#include "Input_filtering.h"
#include "statistical_mng.h"
#include "triac_mng.h"
#include "system_tic.h"
#include "Debug.h"
#include "eeprom_mng.h"
#include "system_power_ranking.h"
#include "ZERO_crossing.h"
#include "flowmeter_mng.h"
#include "led_cfg.h"
#include "freeze_heaters_fnct.h"
#include "click_clack_sound_mng.h"


//---------------------------------------------------------------------------
//                              VARIABILI LOCALI

uint8_t coffee_sequence;
uint16_t coffee_pulse_to_go;
uint8_t local_coffee_type;
uint8_t ev_open_timer;
uint8_t heater_freeze_timer;
uint16_t local_boost_sp;
uint16_t local_disp_set_point;

static uint8_t coffee_top_up_timer;

bit coffee_boost_enable;
bit coffee_prog_mode;

void coffee_visual();
//----------------------------------------------------------------------------

/*
 * Diciamo lo sta fun del caffè per capirci....
 */
uint8_t COFFEE_get_status ()
{
    return (coffee_sequence);
}

/*
 * Sono dell'idea che una funzione di ini ci stia sempre bene...
 */
void COFFEE_function_ini()
{
    coffee_sequence = 0;
}

/*
 * Carica i parametri necessari per l'esecuzione della bevanda.
 */
void COFFEE_load_param (uint16_t pulses_number, uint8_t coffee_type, uint16_t boost_sp, uint16_t disp_set_point)
{
    coffee_pulse_to_go = pulses_number;
    local_coffee_type = coffee_type;
    local_boost_sp = boost_sp;
    local_disp_set_point = disp_set_point;
}

/*
 * abilizaione gestione particolare del primo caffè
 */
void COFFEE_enable_first_coffee (void)
{
    coffee_boost_enable = 1;
}

/*
 * Disabilitazione gestione particolare del primo caffè
 */
void COFFEE_disable_first_coffee (void)
{
    coffee_boost_enable = 0;
}

/*
 * Visto che è una macchina del caffè, vediamo di fare del caffè
 */
void COFFEE_function ()
{
    #define WAT_QTY_FOR_RECOVERY        30//10
    #define LOAD_BLINK_ALM_TIMER        20//15
 
    #define COFFEE_HEATER_OFF_PULSES    20
    #define LOAD_TIMER_PRESSURE_DOWN    30
    
    uint16_t heater_temp_stima;
    uint16_t local_1st_bst_set_point;
    static uint8_t blink_alm_timer;
    static uint8_t blink_prog_ok_timer;
    static uint8_t wait_boost_timer;
    static uint8_t timer_pressure_down;
    
    static uint16_t delta_t, boost_timer;
    static bit fl_just_one_time;
  
    if (TRN_SHORT_COFFEE_KEY || TRN_LONG_COFFEE_KEY || TRN_HOT_FOAM_KEY)
    {
        if(CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
            CLICK_CLACK_SOUND_rq_exec();
        
        coffee_sequence = COFFEE_EXIT_PREP;
    }

    if (FLOWMETER_alarm_status() == FLUX_NO_ERROR && coffee_sequence >= COFFEE_DISPENSE && coffee_sequence <= COFFEE_COOL_DOWN)
        STATISTICS_cof_wat_pulses_buff(FLOWMETER_get_last_bev_pulses());
    
    switch (coffee_sequence)
    {
        case COFFEE_CHECK_FOR_ALM:
            timer_pressure_down = LOAD_TIMER_PRESSURE_DOWN;
            wait_boost_timer = 30;
            coffee_prog_mode = 0;
            fl_just_one_time = 0;
            STATISTICS_cof_wat_pulses_buff(0);
            
            if (FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                coffee_sequence = COFFEE_RECOVERY_ALM;
            else
            {
                if (COFFEE_get_top_up_status() == COFFEE_TOP_UP_IS_OFF)
                {
                    if (!PRG_SHORT_COFFEE_KEY && !PRG_LONG_COFFEE_KEY)
                    {
                        coffee_sequence = COFFEE_TEMP_BOOST;
                        
                        if (!coffee_boost_enable)
                            CLICK_CLACK_SOUND_rq_exec();
                    }
                    else
                        coffee_sequence = COFFEE_DISPENSE;
                }
                else
                   coffee_sequence = COFFEE_DISPENSE;
            }
        break;

        case COFFEE_RECOVERY_ALM:
        
            PUMP_recovery_empty_circuit(WAT_QTY_FOR_RECOVERY);
            
            if (PUMP_get_status() == RECOVERY_COMPLETE)
            {
                if (COFFEE_get_top_up_status() == COFFEE_TOP_UP_IS_OFF)
                {
                    if (!PRG_SHORT_COFFEE_KEY && !PRG_LONG_COFFEE_KEY)
                        coffee_sequence = COFFEE_TEMP_BOOST;
                    else
                        coffee_sequence = COFFEE_DISPENSE;
                }
                else
                   coffee_sequence = COFFEE_DISPENSE;
            }
            else if (PUMP_get_status() == RECOVERY_END_WITH_ERROR)
            {
                blink_alm_timer = LOAD_BLINK_ALM_TIMER;
                coffee_sequence = COFFEE_SHOW_ALARM;
            }
            
        break;

        case COFFEE_TEMP_BOOST:
            if (ADC_GetFilteredDer(HEATER_OUT_DER) >= 0)
                heater_temp_stima = ADC_GetFilteredValue(HEATER_OUT) + (ADC_GetFilteredDer(HEATER_OUT_DER)*HEATER_K_FACTOR);
            else
                heater_temp_stima = ADC_GetFilteredValue(HEATER_OUT);
            
            if (local_coffee_type == COFFEE_TYPE_LONG)
                local_1st_bst_set_point = model_cfg.thrblk_bst_1st_long_cold;
            else
                local_1st_bst_set_point = model_cfg.thrblk_bst_1st_cold;
            
            
            //just for the very first coffee starting from cold condition
            if (coffee_boost_enable)
            {
                if (heater_temp_stima >= local_1st_bst_set_point || ADC_GetFilteredValue(HEATER_OUT) >= TEMP_100C)
                {
                    THRMBLK_run(DISABLE,NULL);
                        coffee_sequence = COFFEE_DISPENSE;
                }
                    else
                        THRMBLK_run(FORCED_HEATING, NULL);
            }
            else
            {
                if (fl_just_one_time == 0)
                {
                    fl_just_one_time = 1;
                    
                    if (local_boost_sp > ADC_GetFilteredValue(HEATER_OUT))
                        delta_t = (local_boost_sp - ADC_GetFilteredValue(HEATER_OUT))/8; //1°C sono 8 punti ADC in questo intervallo di valori
                    else
                        delta_t = 0;
                    
                    if (delta_t > 0)
                        boost_timer = (delta_t / 4)*10; //la caldia a full power fa circa 4°C/s
                    else
                        boost_timer = 0;
                }
                
                if (GET_Sw100msTIC())
                {
                    if (wait_boost_timer != 0)
                        wait_boost_timer --;
                    
                    if (boost_timer != 0)
                        boost_timer --;
                }
            
                if (boost_timer != 0)
                    THRMBLK_run(FORCED_HEATING,NULL);
                else
                    THRMBLK_run(DISABLE,NULL);
                    
                
                if (wait_boost_timer == 0)
                    coffee_sequence = COFFEE_DISPENSE;
            }
        break;

        case COFFEE_DISPENSE:
            //come mi comporto da 0 a 25ml
            if(FLOWMETER_get_last_bev_pulses() < 40 && local_coffee_type != COFFEE_TYPE_LONG) //COFFEE_WATER_TRIM_PULSE = 110pulse circa 40ml
            {
                if (local_coffee_type == COFFEE_TYPE_ESPRESSO)
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_sustain_40pulses_esp);
                else if (local_coffee_type == COFFEE_TYPE_SHORT)
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_sustain_40pulses_shrt);
                else;
            }
            //come mi comporto dopo i 25ml fino ai 40ml
            else if(FLOWMETER_get_last_bev_pulses() >= 40 && FLOWMETER_get_last_bev_pulses() < COFFEE_WATER_TRIM_PULSE)
            {
                THRMBLK_run(DISPENSING, local_disp_set_point);
            }
            else
            {
                if ( ZEROX_get_system_freq() == HZ_50)
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_disp_sp_trim);
                else
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_disp_sp_trim_60Hz);
            }
            
            if (PRG_SHORT_COFFEE_KEY || PRG_LONG_COFFEE_KEY)
                coffee_sequence = COFFEE_PROG_QTY;

            PUMP_dispense(MODE_COFFEE, coffee_pulse_to_go);
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            
            if (FLOWMETER_get_last_bev_pulses() >= (coffee_pulse_to_go - COFFEE_HEATER_OFF_PULSES))
                coffee_sequence = COFFEE_COOL_DOWN;
            
            //reset condizione primo caffè
            if(FLOWMETER_get_last_bev_pulses() >= 20)
                COFFEE_disable_first_coffee();
                
            if (PUMP_get_status() == DISPENSE_ERROR)
            {
                blink_alm_timer = LOAD_BLINK_ALM_TIMER;
                coffee_sequence = COFFEE_SHOW_ALARM;
            }

        break;
        
        case COFFEE_PROG_QTY:
            STATISTICS_rq_prog_bev_qty();
            THRMBLK_run(DISPENSING, local_disp_set_point);
            
            switch (local_coffee_type)
            {
                case COFFEE_TYPE_SHORT:
                    PUMP_dispense (MODE_COFFEE, INC_COF_SHORT_MAX_LIMIT);
                break;
                
                case COFFEE_TYPE_LONG:
                    PUMP_dispense (MODE_COFFEE, INC_COF_LONG_MAX_LIMIT);
                break;
                
                case COFFEE_TYPE_ESPRESSO:
                    PUMP_dispense (MODE_COFFEE, INC_COF_NORM_MAX_LIMIT);
                break;
                
                default:
                    PUMP_dispense (MODE_COFFEE, 65535);
                break;
            }
            
            if ((!PRG_SHORT_COFFEE_KEY && !PRG_LONG_COFFEE_KEY) || PUMP_get_status() == DISPENSING_COMPLETE)
            {
                blink_prog_ok_timer = PR_dTIME_1SEC;
                coffee_sequence = COFFEE_WAIT_FOR_PROG_OK;
            }
                
            if (PUMP_get_status() == DISPENSE_ERROR)
            {
                blink_alm_timer = LOAD_BLINK_ALM_TIMER;
                coffee_sequence = COFFEE_SHOW_ALARM;
            }
        break;
            
        case COFFEE_COOL_DOWN:
            THRMBLK_run(DISABLE,0);
            
            //finisco di erogare gli impulsi che mancano al raggiungimento della quantità impostata 
            //ma con la caldaia caffè spenta per evitare picchi di temperatura
            PUMP_dispense(MODE_COFFEE, coffee_pulse_to_go);
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER); 
            
            if (PUMP_get_status() == DISPENSING_COMPLETE)  
                coffee_sequence = COFFEE_PRESSURE_DOWN; 
            
            if (PUMP_get_status() == DISPENSE_ERROR)
            {
                blink_alm_timer = LOAD_BLINK_ALM_TIMER;
                coffee_sequence = COFFEE_SHOW_ALARM;
            }
        break;
            
        //spengo tutti i led per differenziare la fase di programmazione da quella di OK conferma prg
        case COFFEE_WAIT_FOR_PROG_OK:
            PUMP_ini();
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            
            if(blink_prog_ok_timer != 0 && GET_Sw100msTIC())
                blink_prog_ok_timer --;

            if (blink_prog_ok_timer == 0)
            {
                coffee_sequence = COFFEE_SHOW_PROG_OK;
                blink_prog_ok_timer = PR_dTIME_1_5SEC;
            }
        break;
        
        //visualizza i blink per definire l'ok alla programmazione
        case COFFEE_SHOW_PROG_OK:
            if(blink_prog_ok_timer != 0 && GET_Sw100msTIC())
                blink_prog_ok_timer --;
            
            if (blink_prog_ok_timer == 0)
                coffee_sequence = COFFEE_EXIT_PREP;
        break;
        
        //Qua visualizziamo i blink di errore per allarme bolla    
        case COFFEE_SHOW_ALARM:
            if(blink_alm_timer != 0 && GET_Sw100msTIC())
                blink_alm_timer --;
            
            if (blink_alm_timer == 0)
                coffee_sequence = COFFEE_EXIT_PREP;
        break;
            
        case COFFEE_PRESSURE_DOWN:
            if (timer_pressure_down != 0 && GET_Sw100msTIC())
                timer_pressure_down --;
            
            PUMP_ini();
            THRMBLK_run(DISABLE,0);
            TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            
            if (timer_pressure_down == 0)
                coffee_sequence = COFFEE_EXIT_PREP;
        break;        
        
    case COFFEE_EXIT_PREP:    
        PUMP_ini();
        THRMBLK_run(DISABLE,0);
        COFFEE_load_ev_wat_delay(); 
        TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
        FREEZE_heater_fnct_set_time(20);//2s
        COFFEE_top_up_rqst(80); //8s

        if (!PRG_SHORT_COFFEE_KEY && !PRG_LONG_COFFEE_KEY)
            coffee_sequence = COFFEE_COMPLETE;
        
    break;
    
    case COFFEE_COMPLETE:
        break;
    }

    coffee_visual(); //< gestione dei led per questa funzione
}

/*
 * Questa routine gestisce la parte visual legata alla funzione 
 */
void coffee_visual(void)
{
    switch (coffee_sequence)
    {
        case COFFEE_CHECK_FOR_ALM:
        case COFFEE_RECOVERY_ALM:
        case COFFEE_TEMP_BOOST:
        case COFFEE_DISPENSE:
        case COFFEE_COOL_DOWN:    
        case COFFEE_PROG_QTY:
        case COFFEE_PRESSURE_DOWN:
            //Richiesta di programmazione lunghezza bevanda
            //if(GET_key_prg_rq() != 0)
            if(PRG_SHORT_COFFEE_KEY || PRG_LONG_COFFEE_KEY)
            {
                if (local_coffee_type == COFFEE_TYPE_ESPRESSO)
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
                else if (local_coffee_type == COFFEE_TYPE_LONG)
                    LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
            }
            else
            {
                if (local_coffee_type == COFFEE_TYPE_ESPRESSO)
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                else if (local_coffee_type == COFFEE_TYPE_LONG)
                    LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
            }

        break;
    
        case COFFEE_SHOW_ALARM:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
            LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
        break;
        
        case COFFEE_WAIT_FOR_PROG_OK:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
        break;
        
        case COFFEE_SHOW_PROG_OK:
            if (local_coffee_type == COFFEE_TYPE_ESPRESSO)
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
            else if (local_coffee_type == COFFEE_TYPE_LONG)
                LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
        break;
        
        case COFFEE_COMPLETE:
        case COFFEE_EXIT_PREP:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
        break;
        
        default:
            break;
    }
}

/*
 * Tempo necessario per sfogo sovrapressione caldaia caffè al termine erogazione
 */
void COFFEE_keep_ev_wat_open ()
{
    if(GET_Sw100msTIC() && ev_open_timer != 0)
        ev_open_timer --;
    
    if (ev_open_timer != 0)
        TRIAC_ev_water_mode(1);
    else
        TRIAC_ev_water_mode(0);
}

/*
 * Tempo necessario al termine di una erogazione caffè affinchè non vengano 
 * generati spike su disturbi condotti EMC a bassa frequenza
 */
uint8_t COFFEE_keep_heater_freeze()
{
    if(GET_Sw100msTIC() && heater_freeze_timer != 0)
        heater_freeze_timer --;

    if (heater_freeze_timer == 0)
        return (HEATER_UNLOCK);
    else
        return (HEATER_LOCK);
}

/*
 * Ricarica il timer che tiene aperta EV caffè al termine dell'erogazione
 */
void COFFEE_load_ev_wat_delay (void)
{
    ev_open_timer = PR_dTIME_2SEC;
}

/*
 * Ricarica il timer che inibisce il controllo caldaia caffè al termine erogazione
 */
void COFFEE_load_heater_freeze (void)
{
    heater_freeze_timer = 30; //15;
}


/*
 * Da mettere nel giro di main, questa funzione definisce se il top up è da fare 
 * oppure no. 
 */
void COFFEE_top_up_run()
{
    if (coffee_top_up_timer != 0 && GET_Sw100msTIC())
        coffee_top_up_timer --;
}

/*
 * Genera la richiesta di top up. In sostanza non fa il boost quando viene
 * erogato il caffè succesivo  
 */
void COFFEE_top_up_rqst(uint8_t load_coffee_top_up)
{
    coffee_top_up_timer = load_coffee_top_up;
}

/**
 * Ritorna lo stato della funzione top up enable / disable
 * @return
 * COFFEE_TOP_UP_OFF,
 * COFFEE_TOP_UP_ON, 
 */
uint8_t COFFEE_get_top_up_status()
{
    uint8_t top_up_status;
    
    if (coffee_top_up_timer != 0)
        top_up_status = 1;
    else
        top_up_status = 0;
    
    return (top_up_status);
        
}