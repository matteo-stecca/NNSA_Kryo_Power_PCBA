/*
 * Gestore di tutti i modi di funzionamento della macchina. 
 * 
 */

#include <xc.h>
#include "mcc_generated_files/pin_manager.h"
#include "model_config.h"
#include "machine_status.h"
#include "system_tic.h"
#include "led_cfg.h"
#include "Input_filtering.h"
#include "fnct_thrmblk_heat_up.h"
#include "fnct_steamer_heat_up.h"
#include "external_ntc_table.h"
#include "thermoblock_mng.h"
#include "steamer_mng.h"
#include "coffee_fnct.h"
#include "eeprom_mng.h"
#include "thermoblock_table.h"
#include "statistical_mng.h"
#include "Descale_fnct.h"
#include "visual_mng.h"
#include "ALARM_mng.h"
#include "triac_mng.h"
#include "auto_off_fnct.h"
#include "milk_fnct_V2.h"
#include "emptying_fluid_fnct.h"
#include "menu_fnct.h"
#include "uart_test_mode.h"
#include "mls_manager.h"
#include "machine_ini.h"
#include "beverage_preselection.h"
#include "CLEAN_led_mng.h"
#include "clean_fnct.h"
#include "click_clack_sound_mng.h"
#include "steamer_sustainer.h"
#include "ui_control_mng.h"
#include "Debug.h"
#include "parking_fnct.h"
#include "ifd_hygiene_maintenance.h"

uint8_t machine_status;
uint8_t machine_phase;
uint8_t machine_bev_id;

//Ini della macchina a stati, setta il primo stato alla partenza
void MACHINE_OP_ini()
{
    machine_status = STATUS_INIT; 
    machine_phase = 0;
    machine_bev_id = 0;
}

/*
 * Permette di sapere lo stato macchina
 */
uint8_t GET_machine_op ()
{
    return (machine_status);
}

/*
 * Permette di sapere il sub stato relativo ad una funzione
 */
uint8_t GET_machine_phase()
{
    return (machine_phase);
}

/*
 * Permette di sapere la bevanda attualmente in corso di erogazione
 */
uint8_t GET_machine_bev_type()
{
    return (machine_bev_id);
}

/*
 *mega switchone con dentro tutti gli stati possibili immaginabili della macchina
 */
void MACHINE_OP_run()
{
    static bit fl_rst_auto_off_timer;
       
    //Ad ogni giro spegnimento delle caldaia, se serve qualcuno le accede.
    STEAMER_run(STEAMER_DISABLE,0);
    THRMBLK_run(DISABLE,0);
        
    LED_cler_cfg();
    
    //definizione soglie allarme sovra temperatura caldaia caffè
    if (machine_status == STATUS_COFFEE)
        THRMBLK_set_alm_temp_value(TEMP_110C);
    else if (machine_status == STATUS_EMPTYING)
        THRMBLK_set_alm_temp_value(TEMP_130C);
    else
        THRMBLK_set_alm_temp_value(TEMP_110C);
    
    //scaduto timer auto spegnimento o richiesta off mode da tasti
    if (ONOFF_check_for_off() == AUTO_OFF_RQST)
    {
        ALARM_mgn_enable(ALM_DISABLE);
        machine_status = STATUS_IDLE;
    }
    
    //Funzione per la gestione del mantenimento a set point dello steamer dopo erogazione IFD
    STEAMER_sustain_run();
    
    //verifica che non ci siano allarmi gravi non ripristinabili 
    if(ALARM_not_recoverable() == NO_ALM && ALARM_get_mid_priority() == NO_OVERHEAT_ALM)
    {
        if (COMBOKEY_get_emptying_rq () == RQ_FOR_EMPTYING && machine_status != STATUS_EMPTYING)
        {
            COMBOKEY_clean_emptying_rq();
            machine_status = STATUS_EMPTYING;
        }
        
        //Richiesta di esecuzione test mode display / load test da UART
        if (UART_TEST_MODE_rqst() == GO_TO_TEST_MODE && machine_status != STATUS_TEST_MODE)
            machine_status = STATUS_TEST_MODE;
        
        //gestisce solo lo stato acceso/spento del led deca.
        if (machine_status != STATUS_DESCALE)
            DESCALE_led_mng();
        
        //Attivazione sensore latte solo con macchina accesa. Salvaguarda la vita del led.
        if(machine_status == STATUS_INIT || machine_status == STATUS_IDLE)
            MSL_disable();
        else
            MLS_enable();
        
        //Gestione LED CLEAN
        CLEAN_led_run();
        
        //a cappello di tutto deve eserci il supervisore degli allarmi che controlla cosa fare
        switch (machine_status)
        {
//------------------------------------------------------------------------------                        
            //facciamo vedere che ci siamo accesi...   
            case STATUS_INIT:
                ON_OFF_mng_disable(); //< non voglio che nessuno rompa il cazzo. 
                ALARM_mgn_enable(ALM_DISABLE);
                
               VISUAL_rq_animation(EVENT_POWER_UP_SELF_TEST);
               
                if (VISUAL_get_animation_phase() == ANIMATION_END)
                    machine_status = STATUS_IDLE;                    
            break;
//------------------------------------------------------------------------------                        
            
            case STATUS_IDLE:
                ON_OFF_mng_enable();
                ALARM_mgn_enable(ALM_DISABLE);
                machine_phase = 0;
                machine_bev_id = BEV_NONE;
                
                PRESELECTION_beverage_enable(MODE_NONE);  
                
                if (ONOFF_check_for_off() == AUTO_OFF_WAKE_UP)
                {
                    ALARM_mgn_enable(ALM_ENABLE);
                    machine_ini();
                    
                    if (DESCALE_get_resume_sts() == DESCALE_RESUME)    
                        machine_status = STATUS_PARKING;
                    else
                    machine_status = STATUS_COFFEE_HEAT_UP;
                }
                else
                {
                    LED_cler_cfg();
                    TRIAC_heater_power_idx(0);
                    TRIAC_steamer_power_idx(0);
                    UI_control_set(UI_RQ_POWER_OFF);
                    
                    if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                        TRIAC_rq_all_off();
                }
            break;

//------------------------------------------------------------------------------                        
            
            case STATUS_COFFEE_HEAT_UP:
                ALARM_mgn_enable(ALM_ENABLE);          
                
                ONOFF_reload();
                machine_bev_id = BEV_NONE;
                
                PRESELECTION_beverage_enable(MODE_ALL_BEVERAGE);
                            
                //gestione della richiesta di preselezione di una bevanda
                if (PRESELECTION_beverage_get_rq() != PRESEL_BEV_NONE)
                {
                    if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_SHORT_COF)
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                        
                    else if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_LONG_COF)
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                            
                    else if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_WARM_MILK)
                    {
                        if (GET_ext_sw_combo() == IFD_CARAFE && MLS_get_status() == MILK_FULL)
                            LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                        else
                            PRESELECTION_beverage_ini();
                    }
                    
                }
                //la macchina fa solo caffè, scaldo solo la caldaia caffè
                else
                {
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                    LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                    
                    if (GET_ext_sw_combo() == IFD_CARAFE && MLS_get_status() == MILK_FULL)
                        LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                }

                HEATER_heat_up();
                
                machine_phase = GET_heater_heatup_sts();
                
                if (COMPLETE == GET_heater_heatup_sts())
                    machine_status = STATUS_READY;
            break;

//------------------------------------------------------------------------------            
            case STATUS_READY:
                ALARM_mgn_enable(ALM_ENABLE);
                
                machine_phase = 0;
                machine_bev_id = BEV_NONE;
                
                //Sfogo sovrapressione caldaia caffè al termine erogazione
                COFFEE_keep_ev_wat_open();
                //gestore dati statistici
                STATISTICS_exec_update();    

                if (COMBOKEY_check_for_menu_rq() == RQ_MENU_MODE)
                    machine_status = STATUS_MENU;

                //accessorio deca inserito
                if (GET_ext_sw_combo() == DESC_WATER_PIPE)
                {
                    if (DESCALE_get_engage_sts() == DESC_ENGAGE_OK)
                    {
                        DESCALE_ini();
                        machine_status = STATUS_DESCALE;
                    }
                }
                else
                {
                    DESCALE_clear_engage();
                }
                        
                THRMBLK_run(KEEP_RTU, model_cfg.thrblk_rtu_sp);

//----------------------- presenza caraffa latte piena rilevata -------------------------
                if (GET_ext_sw_combo() == IFD_CARAFE && MLS_get_status() == MILK_FULL)
                {
                    START_hygiene_maintenance();
                    
                    STEAMER_to_rtu();
                    //in caso di inserimento caraffa ricarico il timer di auto off.
                    if (fl_rst_auto_off_timer == 1)
                    {
                        fl_rst_auto_off_timer = 0;
                        ONOFF_reload();
                    }
                    
                    if(GET_steamer_heatup_sts() != STEAMER_HEATUP_COMPLETE)
                    {
                        LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                        THRMBLK_run(DISABLE,0);
                    }
                    else
                    {
                        //qua ho finito di scaldare caldaia ifd e ho caraffa piene a collegata
                        LedCfg.status[LED_MILK] = SET_ON;
    
                        if(STEAMER_sustain_get_status() != SUSTAIN_EXEC_FREEZE)
                            //STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C);  // IFD_BOOST
                            STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C);  // IFD_BOOST
                            

                        //gestione preselezione erogazione bevanda latte
                        if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_WARM_MILK || TRN_HOT_FOAM_KEY)
                        {
                            if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_GO)
                            {
                                CLEAR_hygiene_maintenance();
                                PRESELECTION_beverage_ini();
                                machine_status = STATUS_MILK;
                                machine_bev_id = BEV_CAPPUCCINO;
                                STATISTICS_rq_update(UPDATE_ABS_CNT_CAPPUCCINO);
                            }
                            else
                            {
                                machine_status = STATUS_IFD_HYGIENE_MSG;   
                            }
                        }                         
                        else
                        {
                            PRESELECTION_beverage_enable(MODE_NONE);    
                        }
                    }
                }
//----------------------------------------------------------------------------------------                
                else //no presenza caraffa, o presenza caraffa senza latte
                {
                    //CLEAR_hygiene_maintenance();
                    
                    fl_rst_auto_off_timer = 1;
                    PRESELECTION_beverage_enable(MODE_NONE);
                    
                    if (SUSTAIN_IDLE == STEAMER_sustain_get_status())
                    {
                        STEAMER_run(STEAMER_DISABLE, 0);
                        STEAMER_to_rtu_ini();
                    }
                }            
                    
                //no milk preselection
                if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_NONE)
                    {   
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                    LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                    COFFEE_disable_first_coffee();
                    }
                //milk preselection
                else if (PRESELECTION_beverage_get_rq() == PRESEL_BEV_WARM_MILK)
                    {
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                    LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                    COFFEE_disable_first_coffee();
                }

                if( (TRN_SHORT_COFFEE_KEY || PRG_SHORT_COFFEE_KEY ||PRESELECTION_beverage_get_rq() == PRESEL_BEV_SHORT_COF) && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY) 
                {
                    STATISTICS_rq_update(UPDATE_ABS_CNT_ESPRESSO_COF);

                    PRESELECTION_beverage_ini();
                    COFFEE_load_param(EeFactPar.espresso_water_qty, COFFEE_TYPE_ESPRESSO, model_cfg.thrblk_boost_normal, model_cfg.thrblk_norm_disp_sp);
                    machine_status = STATUS_COFFEE;
                    machine_bev_id = BEV_ESPRESSO_COFFEE;
                }                      
                else if( (TRN_LONG_COFFEE_KEY || PRG_LONG_COFFEE_KEY || PRESELECTION_beverage_get_rq() == PRESEL_BEV_LONG_COF) && !ACT_SHORT_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                {
                    STATISTICS_rq_update(UPDATE_ABS_CNT_LONG_COF);

                    PRESELECTION_beverage_ini();
                    COFFEE_load_param(EeFactPar.largecof_water_qty, COFFEE_TYPE_LONG, model_cfg.thrblk_boost_long, model_cfg.thrblk_long_disp_sp);
                    machine_status = STATUS_COFFEE;
                    machine_bev_id = BEV_LUNGO_COFFEE;
                }

                //condizione di check per richiesta CLEAN
                if (CLEAN_get_led_phase() == CLEAN_LED_RQST_EXEC_RINSE && MLS_get_status() == MILK_EMPTY)
                {
                    if (CLEAN_EXEC_RQST == CLEAN_rq())
                        machine_status = STATUS_CLEAN;
                }                
                
            break;

//------------------------------------------------------------------------------            
            case STATUS_COFFEE:
                ALARM_mgn_enable(ALM_ENABLE);
                
                ONOFF_reload();
                COFFEE_function();

                machine_phase = COFFEE_get_status();
                
                if (COFFEE_get_status() == COFFEE_COMPLETE)
                {
                    COFFEE_function_ini();
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;
//------------------------------------------------------------------------------                        
            
            case STATUS_MILK:
                ALARM_mgn_enable(ALM_ENABLE);
                
                ONOFF_reload();

                MilkParamters.bev_id = machine_bev_id;
                
                if (machine_bev_id == BEV_CAPPUCCINO)
                {
                    STATISTICS_rq_update(UPDATE_ABS_CNT_CAPPUCCINO);
                            
                    MilkParamters.ifd_mode  = IFD_MODE_STRAIGHT;
                    MilkParamters.switch_enable = IFD_SWITCH_NOT_ENABLE;
                    MilkParamters.ifd_wat_qty = EeFactPar.cap_wat_qty;
                    MilkParamters.ifd_foam_time = 0;
                    MilkParamters.ifd_milk_time = 0;
                }
                else if (machine_bev_id == BEV_HOT_FOAM)
                {
                    STATISTICS_rq_update(UPDATE_ABS_CNT_HOT_FOAM);
                
                    MilkParamters.ifd_mode = IFD_MODE_STRAIGHT;
                    MilkParamters.switch_enable = IFD_SWITCH_NOT_ENABLE;
                    MilkParamters.ifd_wat_qty = 0;
                    MilkParamters.ifd_foam_time = IFD_MAX_PRG_TIME;
                    MilkParamters.ifd_milk_time = 0;
                }
                else;

                MILK_fnct();
                
                machine_phase = MILK_get_status();
                
                if (MILK_get_status() == MILK_COMPLETE)
                {
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;

//------------------------------------------------------------------------------                        
            case STATUS_PARKING:
                UI_control_set(UI_RQ_POWER_ON);
                ALARM_mgn_enable(ALM_ENABLE);                
                ONOFF_reload();
                
                PARKING_run();
                machine_phase = PARKING_get_sts();
                
                if( PARKING_get_sts() == PARKING_TO_DESCALE)
                {
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;
//------------------------------------------------------------------------------                        
            
            case STATUS_DESCALE:
                ALARM_mgn_enable(ALM_ENABLE);                
                
                ONOFF_reload();
                DESCALE_run();

                machine_phase = DESCALE_get_phase();
                
                if (DESCALE_get_phase() == DESCALE_END) 
                    ONOFF_rq_sudden_off();
                //se stacco la pipetta prima ancora di cominciare torno in RTU
                else if (DESCALE_get_phase() == DESCALE_ABORT) 
                {
                    machine_status = STATUS_COFFEE_HEAT_UP;
                    THRMBLK_keep_rtu_rst();
                }
            break;

//------------------------------------------------------------------------------            
            
            case STATUS_EMPTYING :
                ALARM_mgn_enable(ALM_DISABLE);                
                
                ONOFF_reload();
                EMPTYING_FLUID_fnct();
                
                machine_phase = EMPTYING_FLUID_get_status();
                
                if (EMPTYING_FLUID_get_status() == EMPTYING_COMPLETE)
                    ONOFF_rq_sudden_off();
                else if (EMPTYING_FLUID_get_status() == EMPTYING_WAIT_EXPIRED)
                {
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;
            
//------------------------------------------------------------------------------                            
            
            case STATUS_MENU:
                ALARM_mgn_enable(ALM_ENABLE);                
                
                ON_OFF_mng_disable();
                ONOFF_reload();
                COMBOKEY_mng();
                
                machine_phase = COMBOKEY_get_status();
                
                if (COMBOKEY_get_status() == COMBOKEY_COMPLETE)
                {
                    ON_OFF_mng_enable();
                    COMBOKEY_ini();
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;
            
//------------------------------------------------------------------------------                        
            case STATUS_CLEAN:
                ALARM_mgn_enable(ALM_ENABLE);
                ONOFF_reload();
                CLEAN_run();
                
                 machine_phase = CLEAN_get_phase();
                
                if (CLEAN_get_phase() == CLEAN_COMPLETE)
                {
                    machine_status = STATUS_READY;
                    THRMBLK_keep_rtu_rst();
                }
            break;
//------------------------------------------------------------------------------                

            case STATUS_IFD_HYGIENE_MSG:
                ALARM_mgn_enable(ALM_ENABLE);
                ONOFF_reload();
            
                MAINTENANCE_msg_run();
                
                machine_phase = MANTENANCE_msg_get_phase();
                
                if (MANTENANCE_msg_get_phase() == MANTENANCE_MSG_COMPLETE)
                    machine_status = STATUS_READY;
            break;
            
//------------------------------------------------------------------------------                
            
            case STATUS_TEST_MODE:
                ALARM_mgn_enable(ALM_ENABLE);                
            
                UART_TEST_MODE_mng();
                
                if (UART_TEST_MODE_get_status() == TEST_MODE_STOP)
                    machine_status = STATUS_IDLE;
            break;
        }
    }   
    //gestione allarmi non ripristinabili
    else if (ALARM_not_recoverable() == REPAIR_NEEDED)
    {
        TRIAC_water_pump_config(0,0,0,0);
        TRIAC_ev_combo_mode(EV_COMBO_NONE);
        
        machine_status = STATUS_READY; 
        VISUAL_rq_animation(EVENT_NOT_RECOVERABLE_ALM);
        FUNCTIONS_reset();
    }
    //gestione allarmi da overheat
    else
    {
        TRIAC_water_pump_config(0,0,0,0);
        TRIAC_ev_combo_mode(EV_COMBO_NONE);

        machine_status = STATUS_READY;
        VISUAL_rq_animation(EVENT_OVERHEAT_ALM);
        FUNCTIONS_reset();
    }
}
    
 


