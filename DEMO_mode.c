
#include "mcc_generated_files/mcc.h"
#include "DEMO_mode.h"
#include "eusart_param_list.h"
#include "led_cfg.h"
#include "system_tic.h"
#include "triac_mng.h"
#include "model_config.h"

/*
 * Demo mode : Una volta erogati i litri definiti dall'etichetta "TRIGGER_LITERS_VALUE"
 * la macchina si blocca. Viene visualizzato l'effetto "supercar" ma fatto male
 */

bit machine_block;

/*
 * Restituisce lo stato relativo alla richiesta di blocco macchina.
 */
uint8_t DEMO_MODE_get_status()
{
    return (machine_block);
}

/*
 * Core funzione. Da mettere nel giro di main.
 */
void DEMO_MODE_run()
{
    static uint8_t liters_for_coffee;
    static uint8_t liters_for_ifd;
    static uint8_t tot_liters;

    liters_for_coffee = (uint8_t)get_sds_par(PAR_WQTY_TOT_COF);
    liters_for_ifd = (uint8_t)get_sds_par(PAR_WQTY_TOT_CAP);
    
    tot_liters = liters_for_coffee + liters_for_ifd;
    
    if (tot_liters >= TRIGGER_LITERS_VALUE && PUBLIC_SW_VER != 1)
    {
        machine_block = DEMO_MODE_EXPIRED;
        
        TRIAC_water_pump_config(0,0,0,0);
        TRIAC_ev_combo_mode(EV_COMBO_NONE);
        TRIAC_heater_power_idx(0);
        TRIAC_steamer_power_idx(0);
    }
    else
        machine_block = DEMO_MODE_ON;
}

/*
 * Visualizzazione dell'avvenuto blocco macchina per raggiungimento 
 * litri massimi in demo mode.
 */
void DEMO_MODE_vis_block()
{
    #define INI 0
    #define L1  1
    #define L2  2
    #define L3  3
    #define L4  4
    #define L5  5
    #define L6  6    
    #define L7  7
    #define L8  8
    
    #define SUPER_CAR_TIME  15  
    
    static uint8_t vis_step;
    static uint8_t show_timer;
    
    LED_ini();
    
    if (show_timer != 0 && GET_Sw10msTIC())
        show_timer --;
    
    switch (vis_step)
    {
        case INI:
            show_timer = SUPER_CAR_TIME;
            vis_step = L1;
        break;
        
        case L1:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L2;
            }
        break;
    
        case L2:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L3;
            }
        break;
        
        case L3:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_ON;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L4;
            }
        break;
        
        case L4:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_ON;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L5;
            }        
        break;
        
        case L5:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_ON;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L6;
            }        
        break;
        
        case L6:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_ON;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L7;
            }        
        break;
        
        case L7:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_ON;
                LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = L8;
            }        
        break;
        
        case L8:
            if (show_timer != 0)
            {
                LedCfg.status[LED_CLEAN] = SET_OFF;
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_MILK] = SET_OFF;
                LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;                
            }
            else
            {
                show_timer = SUPER_CAR_TIME;
                vis_step = INI;
            }        
        break;
        
        default:
            vis_step = INI;
        break;
    }

    #undef INI 
    #undef L1  
    #undef L2  
    #undef L3  
    #undef L4  
    #undef L5  
    #undef L6      
    #undef L7  
    #undef L8  
}
