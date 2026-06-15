/*******************************************************************************
 * IFD Hygiene Maintenance
 * Blocks use of IFD system after a defined period of time from the last
 * beverage dispensed. 
 * 
 * Author: Matteo Stecca 
 * Date : July, 7th 2020
 * All right reserved
 ******************************************************************************/

#include "ifd_hygiene_maintenance.h"
#include "system_tic.h"
#include "Input_filtering.h"
#include "led_cfg.h"
#include "Debug.h"
#include "CLEAN_led_mng.h"

static uint8_t enable_hygiene_maintenance;
static uint8_t hygiene_sequence;
static uint8_t hygiene_block_sts;
static uint8_t maintenance_msg_sts;
static uint8_t force_sudden_block;
static uint8_t max_ifd_disp_counter;

/**
 * void START_hygiene_maintenance ()
 * This function kicks the timer in. No effect after first time called.
 *
 */
void START_hygiene_maintenance ()
{
    enable_hygiene_maintenance = 1;
}

/**
 * void CLEAR_hygiene_maintenance ()
 * Clear and reset timer. Start from beginning
 *
 */
void CLEAR_hygiene_maintenance ()
{
    hygiene_sequence = 0;
}


/**
 * void FORCE_hygiene_maintenance()
 * Request of sudden stop ifd for maintenance
 * 
 */
void FORCE_hygiene_maintenance()
{
    force_sudden_block = 1;
}

/*
 * void INCREASE_hygiene_counter ()
 * incrementa il contatore delle bevande IFD erogatate sequenzialmente
 * (quindi senza sconnettere la caraffa dalla macchina)
 * 
 */
void INCREASE_hygiene_counter ()
{
    if (max_ifd_disp_counter < MAX_IFD_IN_A_ROW)
        max_ifd_disp_counter ++;
}


/**
 * uint8_t GET_hygiene_maintenance_sts()
 * return status of Hygiene maintenance fnct.
 * if return 1 = IFD block. Dismantle.
 * if retunr 0 = IFD free to run
 */
uint8_t GET_hygiene_maintenance_sts()
{
    return(hygiene_block_sts);
}

/**
 * void IFD_hygiene_maintenance_run()
 * Core function. To be put on the main loop
 *
 */
void IFD_hygiene_maintenance_run()
{
    #define LOAD_IFD_BLOCK_TIMER 18000 //30min @Tic 100ms
    
    #define HYG_START       0
    #define HYG_COUNTDOWN   1
    #define HYG_STOP        2
    
    static uint16_t hygiene_ifd_block_timer;
    static uint16_t ifd_reset_block_timer;
    
   //carafe is in?
    if (IFD_CARAFE == GET_ext_sw_combo()) 
    {
        //a reqeust for start the function has been rise 
        if (enable_hygiene_maintenance)
        {
            switch (hygiene_sequence)
            {
                case HYG_START:
                    hygiene_block_sts = IFD_HYGIENE_GO;
                    hygiene_ifd_block_timer = LOAD_IFD_BLOCK_TIMER;
                    hygiene_sequence = HYG_COUNTDOWN;
                break;
                    
                case HYG_COUNTDOWN:
                    if (hygiene_ifd_block_timer != 0 && GET_Sw100msTIC())
                        hygiene_ifd_block_timer --;
                    
                    if (hygiene_ifd_block_timer == 0 || force_sudden_block || max_ifd_disp_counter == MAX_IFD_IN_A_ROW)
                        hygiene_sequence = HYG_STOP;
                break;
                
                case HYG_STOP:
                    hygiene_block_sts = IFD_HYGIENE_NOGO;
                    ifd_reset_block_timer = IFD_RST_BLOCK_TIMER_LOAD;
                break;
                    
                default:
                    hygiene_sequence = HYG_START;
                break;
            }
        }
        else
        {
            hygiene_sequence = HYG_START;
            hygiene_block_sts = IFD_HYGIENE_GO;
            force_sudden_block = 0;
            max_ifd_disp_counter = 0;
        }
    }
    //carafe is unplugged
    else
    {
        if (ifd_reset_block_timer != 0 && GET_Sw100msTIC())
            ifd_reset_block_timer --;
            
        if (ifd_reset_block_timer == 0)
        {        
            hygiene_sequence = HYG_START;
            hygiene_block_sts = IFD_HYGIENE_GO;
            force_sudden_block = 0;
            enable_hygiene_maintenance = 0;
            max_ifd_disp_counter = 0;
        }
    }
}

/******************************************************************************
 * Gestione della routine per la visualizazzione del messaggio 
 * scaduto tempo massimo inattività caraffa in macchina
 * 
 * 
 *******************************************************************************/

/*
 * uint8_t MANTENANCE_msg_get_phase()
 * @return : stato avanzamento funzione
 * 
 */
uint8_t MANTENANCE_msg_get_phase()
{
    return (maintenance_msg_sts);
}

/*
 * void MAINTENANCE_msg_run();
 * esegue la visualizzazione del messaggio "eseguire pulizia caraffa"
 * 
 */
void MAINTENANCE_msg_run()
{
    #define CLEAN_BLINK_ARRAY_MAX_IDX 20
    #define LOAD_BLINK_PHASE_TIMER   12//25 //@10ms TIC

    static uint8_t clean_blink_array[CLEAN_BLINK_ARRAY_MAX_IDX]= {1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0};
    static uint8_t clean_blink_phase_timer = LOAD_BLINK_PHASE_TIMER;
    static uint8_t array_idx = 0;
    
    LED_cler_cfg();
    
    if (clean_blink_phase_timer != 0 && GET_Sw10msTIC())
        clean_blink_phase_timer --;
    
    LedCfg.status[LED_CLEAN] = clean_blink_array[array_idx];
    
    maintenance_msg_sts = MANTENANCE_MSG_NOT_COMPLETE;
    
    if (clean_blink_phase_timer == 0)
    {
        if (array_idx < CLEAN_BLINK_ARRAY_MAX_IDX)
        {
            array_idx ++;
            clean_blink_phase_timer = LOAD_BLINK_PHASE_TIMER;
        }
        
        if (array_idx == CLEAN_BLINK_ARRAY_MAX_IDX)
        {
            maintenance_msg_sts = MANTENANCE_MSG_COMPLETE;
            array_idx = 0;
            clean_blink_phase_timer = LOAD_BLINK_PHASE_TIMER;
        }
    }
}
