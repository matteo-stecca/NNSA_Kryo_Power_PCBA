/*
 * Gestione ed attuzione della seganalzione acustica tramite elettrovalvole
 */

#include "click_clack_sound_mng.h"
#include "system_tic.h"
#include "Input_filtering.h"
#include "triac_mng.h"

bit do_a_click_clack;
uint8_t click_clack_sequence;

/******************************************************************************
 * Init function
 ******************************************************************************/
void CLICK_CLACK_SOUND_ini()
{
    click_clack_sequence = 0;
}

/*******************************************************************************
 * Richiesta di esecuzione allegro tichettio
 ******************************************************************************/
void CLICK_CLACK_SOUND_rq_exec()
{
    do_a_click_clack = 1;
}

/*******************************************************************************
 * Restituisce lo stato di avanzamento click clack.
 ******************************************************************************/
bit CLICK_CLACK_SOUND_get_status()
{
    if (do_a_click_clack == 1)  return (CLICK_CLACK_ONGOING);
    else                        return (CLICK_CLACK_COMPLETE);  
}

/*******************************************************************************
 * Gestione dell'esecuzione acustica "click-clack" eseguita con le due EV
 * per segnalare accensione e spenimento della macchina - RICHIESTA IMQ
 ******************************************************************************/
void CLICK_CLACK_SOUND_run()
{
    #define WAIT_FOR_CMD    0
    #define EXEC_SOUND      1
    #define RELOAD          2
    
    static uint8_t ev_click_clack_timer;
    
    switch (click_clack_sequence)
    {
        case WAIT_FOR_CMD:
            if (do_a_click_clack == 1)
            {
                click_clack_sequence = EXEC_SOUND;
                ev_click_clack_timer =  2;
            }
        break;

        case EXEC_SOUND:
            if (ev_click_clack_timer != 0 && GET_Sw100msTIC())
                ev_click_clack_timer --;
                
            if (ev_click_clack_timer != 0)
                TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
            else
            {
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
                click_clack_sequence = WAIT_FOR_CMD;
                do_a_click_clack = 0;
            }
        break;

        default:
            click_clack_sequence = WAIT_FOR_CMD;
        break;
    }
}


