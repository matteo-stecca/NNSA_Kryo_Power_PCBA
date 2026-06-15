/* 
 * File:   auto_off_fnct.h
 * Author: LELMS403
 * Brief:  Gestione dello spegnimento macchina sia a tempo che per 
 *         combinazione di tasti. 
 * Created on 22 settembre 2016, 12.13
 */

#include "mcc_generated_files/mcc.h"
#include "auto_off_fnct.h"
#include "click_clack_sound_mng.h"
#include "system_tic.h"
#include "eeprom_mng.h"
#include "Input_filtering.h"
#include "triac_mng.h"
#include "Debug.h"
#include "system_power_ranking.h"

uint8_t wake_or_die;
uint16_t auto_off_timer;
uint8_t  go_to_sleep;

bit fl_rq_switch_off;
bit on_off_enable;

#define PLUG_TO_MAINS                   0
#define FROM_OFF_TO_ON                  1
#define WAIT_FOR_NO_KEY_1               2
#define FROM_ON_TO_OFF                  3
#define WAIT_FOR_NO_KEY_2               4

const uint16_t TABLE_AUTO_OFF_TIME [3] = ///< shut off time table
{
 	AUTO_OFF_LEVEL_1,
  	AUTO_OFF_LEVEL_2,
  	AUTO_OFF_LEVEL_3,
};

/*
 * Sempre la solita funzione di inizializzazione
 */
void ONOFF_ini()
{
    auto_off_timer = TABLE_AUTO_OFF_TIME [EeUserPar.auto_off_timer_idx];
}

/*
 * Abiltia il funzionamento della macchine ON_OFF_mng
 * Se questa funzione non viene chiamata non sarà possibile accendere la macchina in nessun modo
 */
void ON_OFF_mng_enable()
{
    on_off_enable = 1;
}

/*
 * Disabilita il funzionamento della macchine ON_OFF_mng
 * Rende impossibile accendere la macchina 
 */
void ON_OFF_mng_disable()
{
    on_off_enable = 0;
}
/*
 * Main loop code. Gestione dell'avanzamento dello stato accensione / spegnimento
 */
void ONOFF_mng()
{
    static uint8_t auto_off_combo_key_timer;

    if (on_off_enable)
    {
        switch (wake_or_die)
        {
            case PLUG_TO_MAINS:
                wake_or_die = FROM_OFF_TO_ON;
                go_to_sleep = AUTO_OFF_NOT_RQST;
            break;

            case FROM_OFF_TO_ON:
                //if (ACT_LONG_COFFEE_KEY || ACT_WARM_MILK_KEY || ACT_SHORT_COFFEE_KEY)
                if (TRN_LONG_COFFEE_KEY || TRN_HOT_FOAM_KEY || TRN_SHORT_COFFEE_KEY)
                {
                    CLICK_CLACK_SOUND_rq_exec();

                    wake_or_die = WAIT_FOR_NO_KEY_1;
                    go_to_sleep = AUTO_OFF_WAKE_UP;
                }
            break;

            case WAIT_FOR_NO_KEY_1:
                if (!ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY && !ACT_SHORT_COFFEE_KEY)
                {
                    wake_or_die = FROM_ON_TO_OFF;
                    go_to_sleep = AUTO_OFF_NOT_RQST;
                }
            break;

            case FROM_ON_TO_OFF:
                //spegnimento richiesto con pressione tasti fisici
                if (ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY && ACT_SHORT_COFFEE_KEY)
                {
                    if (auto_off_combo_key_timer != 0 && GET_Sw100msTIC())
                        auto_off_combo_key_timer --;

                    if (auto_off_combo_key_timer == 0)
                    {
                        CLICK_CLACK_SOUND_rq_exec();

                        go_to_sleep = AUTO_OFF_RQST;
                        wake_or_die = WAIT_FOR_NO_KEY_2;
                    }
                }
                
//                if (PRG_LONG_COFFEE_KEY && !PRG_HOT_FOAM_KEY && PRG_SHORT_COFFEE_KEY)
//                {
//                    CLICK_CLACK_SOUND_rq_exec();
//
//                    go_to_sleep = AUTO_OFF_RQST;
//                    wake_or_die = WAIT_FOR_NO_KEY_2;                    
//                }
                //spegnimento avvenuto per scadenza timer auto off
                else
                {
                    //do_a_click_clack = 0;
                    auto_off_combo_key_timer = 2;//PR_dTIME_1SEC;

                    if (auto_off_timer != 0 && GET_Sw500msTIC())
                        auto_off_timer --;

                    if (auto_off_timer == 0 || fl_rq_switch_off)
                    {
                        fl_rq_switch_off = 0;
                        go_to_sleep = AUTO_OFF_RQST;
                        wake_or_die = WAIT_FOR_NO_KEY_2;
                    }
                }
            break;

            case WAIT_FOR_NO_KEY_2:
                if (!ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY && !ACT_SHORT_COFFEE_KEY)
                {
                    wake_or_die = FROM_OFF_TO_ON;
                    //salvataggio in ee dei valori di system power rank e system mains volt
                    SYS_POW_RANK_ee();
                }
            break;

            default:
                wake_or_die = PLUG_TO_MAINS;
            break;
        }        
    }
}

/*
 * Questo lo chiamano tutte le funzioni che resettano il tempo di auto off
 */
void ONOFF_reload()
{
    auto_off_timer = TABLE_AUTO_OFF_TIME [EeUserPar.auto_off_timer_idx];
}

/*
 * Controllare questa funzione per sapere se è ora di andare a dormire
 */
uint8_t ONOFF_check_for_off()
{
    return (go_to_sleep);
}

/*
 * Richiesta di spegnimento da sw. (tipo con lo svuotamento)
 */
void ONOFF_rq_sudden_off()
{
    fl_rq_switch_off = 1;
}

/*
 Info pubblica del tempo di attività della macchina
 */
uint16_t ONOFF_run_timer (void)
{
    return (auto_off_timer);
}