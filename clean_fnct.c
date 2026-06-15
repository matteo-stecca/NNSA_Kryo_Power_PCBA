/********************************************************
 * FUNZIONE RINSE : 
 * Esegue risciacquo caraffa latte fra una erogazione
 * e l'altra. Non è un clean, serve solo per mercato USA
 ********************************************************/


#include "clean_fnct.h"
#include "external_ntc_table.h"
#include "Input_filtering.h"
#include "system_tic.h"
#include "pump_mng.h"
#include "steamer_mng.h"
#include "led_cfg.h"
#include "triac_mng.h"
#include "statistical_mng.h"
#include "mls_manager.h"
#include "CLEAN_led_mng.h"
#include "steamer_sustainer.h"
#include "flowmeter_mng.h"
#include "mcc_generated_files/adcc.h"
#include "Descale_fnct.h"

bit clean_exec_rq;
uint8_t clean_rqst;
uint8_t clean_progress;
uint8_t clean_run_time;
uint8_t clean_phase;
uint8_t clean_ev_open_timer;
uint8_t clean_empty_carafe_timer;

uint8_t fl_wait_after_clean;

void clean_visual();

/*
 * Routine di inizializzazoine per la funzione clean
 */
void CLEAN_ini()
{
    clean_progress = 0;
    clean_rqst = 0;
    clean_exec_rq = 0;
    //  fl_wait_after_clean = 0;
}

/*
 * Restituisce lo stato di avanzamento della funzione clean. 
 */
uint8_t CLEAN_get_phase()
{
    return (clean_progress);
}

/*
 * Gestisce la richeista di attivazione della funzione clean. Da mettere in RTU
 * controlla lo stato dei tasti e genera il trigger per lo start della funzione clean
 */
bit CLEAN_rq()
{
    #define IDLE                0
    #define WAIT_PRESSED_TIME   1
    #define LAUNCH_CLEAN        2

    #define LOAD_LONG_PRESSURE_TIMER        PR_dTIME_1SEC
    #define LOAD_CLEAN_DURATION_TIME        150 //@100ms
    #define LOAD_CLEAN_EMPTY_CARAFE_TIME    PR_dTIME_5SEC

    #define FREEZE_TIME     50//50//300  //30s
    #define SUSTAIN_TIME    30//1200 //120s

    #define LOAD_TIMER_DESC_BLOCK 25

    static uint8_t long_pressure_timer;
    
    //gestisce la visualizzazione di questa funzione
    clean_visual();
    
    switch (clean_rqst)  
    {
        case IDLE:
            clean_exec_rq = CLEAN_NO_RQST;
            
            if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY && GET_ext_sw_combo() == IFD_CARAFE)
                clean_rqst = WAIT_PRESSED_TIME;
        break;

        case WAIT_PRESSED_TIME:
            
            clean_exec_rq = CLEAN_NO_RQST;
            if (TRN_HOT_FOAM_KEY && GET_ext_sw_combo() == IFD_CARAFE)
                clean_rqst = LAUNCH_CLEAN;
        break;

        case LAUNCH_CLEAN:
            if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
            {
                clean_exec_rq = CLEAN_EXEC_RQST;
                clean_empty_carafe_timer = LOAD_CLEAN_EMPTY_CARAFE_TIME;
                clean_run_time = LOAD_CLEAN_DURATION_TIME;
                clean_rqst = IDLE;
                clean_phase = 0;
            }
        break;
      
        default:
            clean_rqst = IDLE;
        break;
    }
    return (clean_exec_rq);
}

/*
 * Core function. Esecuzione della funzione clean.
 */
void CLEAN_run()
{
    #define EMPTY_CARAFE        0    
    #define FLUSH_PUMP_FULL     1
    #define CLEAN_PUMP_PULSE    2    

    #define CLEAN_EV_OPEN_TIME_LOAD 20
    #define WAT_QTY_FOR_RECOVERY    30//10
    
    static uint8_t error_timer, clean_pump_full_phase;
    static uint8_t timer_show_desc_block;
    
    if (GET_Sw100msTIC())
    {
        if (clean_run_time != 0)            clean_run_time --;
        if (clean_pump_full_phase != 0)     clean_pump_full_phase --;
        if (clean_empty_carafe_timer != 0)  clean_empty_carafe_timer --;
    }

    if (GET_Sw10msTIC())
        if (timer_show_desc_block != 0) timer_show_desc_block --;
    
    switch (clean_progress)
    {
        case CLEAN_CHECK_FOR_ALM:
            #ifdef DESCALE_BLOCK_MODE_ON
                //verifico se presento allarme deca blocco lato IFD
                if((DESCALE_get_alm() & MASK_DESCALE_BLOCK_IFD) >> 3)
                {
                    clean_progress = CLEAN_SHOW_DESC_BLOCK;
                    timer_show_desc_block = LOAD_TIMER_DESC_BLOCK;
                }
                else
                {
                    error_timer = 25; //PR_dTIME_3SEC;

                    if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                        clean_progress = CLEAN_RECOVERY_ALM; 
                    else
                        clean_progress = CLEAN_ONGOING;
                }
            #else            
                error_timer = PR_dTIME_3SEC;
                
                if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                    clean_progress = CLEAN_RECOVERY_ALM;
                else
                    clean_progress = CLEAN_ONGOING;
            #endif
        break;
            
        case CLEAN_RECOVERY_ALM:
            STEAMER_run(STEAMER_DISABLE,0);
            PUMP_recovery_empty_circuit(WAT_QTY_FOR_RECOVERY);    
            
            if (PUMP_get_status() == RECOVERY_COMPLETE)
            {
                clean_progress = CLEAN_ONGOING;
                PUMP_ini();
            }
            else if (PUMP_get_status() == RECOVERY_END_WITH_ERROR)
            {
                PUMP_ini();
                clean_progress = CLEAN_SHOW_ERROR;
            }            
        break;

        case CLEAN_ONGOING:
            
            STATISTICS_clean_wat_pulses_buff(FLOWMETER_get_last_bev_pulses());
            
            if (clean_run_time !=0 && GET_ext_sw_combo() == IFD_CARAFE && !ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
            {
                switch (clean_phase)
                {
                    //succhia tutto il latte residuo in caraffa, che nel caso peggiore potrebbe essere 10gr
                    case EMPTY_CARAFE:
                        if((ADC_GetFilteredDer(STEAMER_DER) <= -8 ) && ADC_GetFilteredValue(STEAMER) < TEMP_145C)
                            STEAMER_run(STEAMER_HARD_CRTL,TEMP_170C);
                        else
                            STEAMER_run(STEAMER_DISP_CRTL,TEMP_170C);
                        
                        clean_run_time = LOAD_CLEAN_DURATION_TIME;
                        
                        PUMP_dispense(MODE_IFD_DISPENSING, PUMP_FOREVER_PULSES);
                        TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);
                        
                        if (clean_empty_carafe_timer == 0)
                        {
                            clean_phase = CLEAN_PUMP_PULSE; //FLUSH_PUMP_FULL;
                            clean_pump_full_phase = 30;
                        }
                    break;
                        
                    case FLUSH_PUMP_FULL:
                        STEAMER_run(STEAMER_DISP_CRTL,TEMP_130C);
                        
                        PUMP_dispense(MODE_FULL_ONLY_PUMP_NO_EV,0);
                        TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);
                        
                        if (clean_pump_full_phase == 0)
                        {
                            clean_phase = CLEAN_PUMP_PULSE;
                        }
                    break;
                        
                    case CLEAN_PUMP_PULSE:
                        STEAMER_run(STEAMER_KEEP_RTU_CRTL,TEMP_100C);

                        TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);                            
                        PUMP_dispense(MODE_CLEAN,PUMP_FOREVER_PULSES);
                    break;
                        
                    default:
                        clean_phase = FLUSH_PUMP_FULL;
                    break;
                }
                
                CLEAN_set_led_phase(CLEAN_LED_RINSE_ONGOING);
                clean_progress = CLEAN_ONGOING;                
            }
            else
            {
                //verfico se c'è ancora la caraffa
                if ( GET_ext_sw_combo() == IFD_CARAFE)
                {
                    //verifico percentuale avanzamento
                    if (clean_run_time < 37) //rimangono meno di 3.7s ?
                        CLEAN_set_led_phase(CLEAN_LED_RQST_DISMANTLE);
                    else
                        CLEAN_set_led_phase(CLEAN_LED_RQST_EXEC_RINSE);
                }
                else
                    CLEAN_set_led_phase(CLEAN_LED_RQST_DISMANTLE);
                
                clean_progress = CLEAN_PREPARE_TO_EXIT;
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
            
            if (PUMP_get_status() == DISPENSE_ERROR)
            {
                clean_progress = CLEAN_SHOW_ERROR;
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
        break;
        
        case CLEAN_SHOW_ERROR:
            STEAMER_run(STEAMER_DISABLE,0);

            if (clean_run_time < 37) //rimangono meno di 3.7s ?
                CLEAN_set_led_phase(CLEAN_LED_RQST_DISMANTLE);
            else
                CLEAN_set_led_phase(CLEAN_LED_RQST_EXEC_RINSE);
            
            if (error_timer != 0 && GET_Sw100msTIC())
                error_timer --;
            
            if (error_timer == 0)
                clean_progress = CLEAN_PREPARE_TO_EXIT;
        break;
        
        case CLEAN_SHOW_DESC_BLOCK:
            if (timer_show_desc_block == 0)
            {
                clean_progress = CLEAN_PREPARE_TO_EXIT;
                CLEAN_set_led_phase(CLEAN_LED_IDLE);
            }
            else 
            {
                CLEAN_set_led_phase(CLEAN_LED_RINSE_ONGOING);
            }
        break;        
        
        case CLEAN_PREPARE_TO_EXIT:
            STATISTICS_rq_update(UPDATE_ABS_CNT_CLEAN);
            clean_progress = CLEAN_COMPLETE;
            
            clean_ev_open_timer = CLEAN_EV_OPEN_TIME_LOAD;
            STAMER_sustainer_ini();
            STEAMER_sustain_cfg(FREEZE_TIME,SUSTAIN_TIME);
            PUMP_ini();
        break;
            
        case CLEAN_COMPLETE:
            clean_progress = CLEAN_CHECK_FOR_ALM; //CLEAN_ONGOING;
        break;
              
        default:
            clean_progress = CLEAN_CHECK_FOR_ALM; //CLEAN_COMPLETE;
        break;
    }
}

/*
 * Gestione della visualizzazione per la funzione milk
 */
void clean_visual ()
{
    //visualizzazione sono in caso di errore durante clean
    if (clean_progress == CLEAN_SHOW_ERROR)
    {
        LedCfg.status[LED_SHORT_COFFEE] = SET_BLINK_FAST;
        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
        LedCfg.status[LED_MILK] = SET_BLINK_FAST;      
    }
}

void CLEAN_keep_ev_open ()
{
    if(GET_Sw100msTIC() && clean_ev_open_timer != 0)
        clean_ev_open_timer --;
    
    if (clean_ev_open_timer != 0 && GET_ext_sw_combo() == IFD_CARAFE)
        TRIAC_ev_steam_mode(1);
    else
        TRIAC_ev_steam_mode(0);
}
