

#include "uart_test_mode.h"
#include "mcc_generated_files/mcc.h"
#include "led_cfg.h"
#include "triac_mng.h"
#include "thermoblock_mng.h"
#include "steamer_mng.h"
#include "visual_mng.h"
#include "pump_mng.h"
#include "system_tic.h"
#include "flowmeter_mng.h"
#include "ALARM_mng.h"
#include "ui_control_mng.h"
#include "mls_manager.h"

uint8_t test_mode_status;

void display_test_mode ();
void load_test_mode ();

/*
 * Restituisce lo stato di avanzamento della funzione di test mode.
 */
uint8_t UART_TEST_MODE_get_status ()
{
    return (test_mode_status);
}

/*
 * Notifica la richiesta di esecuzione di un test mode inoltrata da UART
 */
bit UART_TEST_MODE_rqst ()
{
    if (UartTestParam.type == FUNCTIONAL_TEST || UartTestParam.type == DISPLAY_TEST)
        return (GO_TO_TEST_MODE);
    else
        return (NO_TEST_MODE);
}

/*
 * modo macchina di test. Gestisce tutti i modi di test qua dentro.
 */
void UART_TEST_MODE_mng ()
{
    if (UartTestParam.expire_time_s != 0 && GET_Sw100msTIC())
        UartTestParam.expire_time_s --;
    
    if (UartTestParam.expire_time_s != 0)
    {
        test_mode_status = TEST_MODE_ON_GOING;
        
        if (UartTestParam.type == FUNCTIONAL_TEST)
            load_test_mode();
        else if (UartTestParam.type == DISPLAY_TEST)
            display_test_mode();
    }
    else
        test_mode_status = TEST_MODE_STOP;
}


/*
 * Funzione locale : gestisce lo svolgimento del test display
 */
void display_test_mode ()
{
    LED_ini();
    PUMP_ini();
    TRIAC_ev_combo_mode(EV_COMBO_NONE);               
    
    switch (UartTestParam.command)
    {
        case DY_TEST_MODE_ALL_OFF:
            LED_ini();
            break;
        
        case DY_TEST_MODE_ALL_ON:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
            LedCfg.status[LED_MILK] = SET_ON;
            LedCfg.status[LED_DESCALE] = SET_ON;
            LedCfg.status[LED_CLEAN] = SET_ON;
        break;
        
        case DY_TEST_MODE_SHORT_COFFEE:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
            break;
        
        case DY_TEST_MODE_LONG_COFFEE:  
            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
            break;
        
        case DY_TEST_MODE_MILK:   
            LedCfg.status[LED_MILK] = SET_ON;
            break;
        
        case DY_TEST_MODE_DESCALE:
            LedCfg.status[LED_DESCALE] = SET_ON;
            break;
    
        case DY_TEST_MODE_CLEAN:
            LedCfg.status[LED_CLEAN] = SET_ON;
            break;
        
        default:
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
            LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
            LedCfg.status[LED_MILK] = SET_BLINK_FAST;
            LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
            LedCfg.status[LED_CLEAN] = SET_BLINK_FAST;           
            break;
    }
}

/*
 * Funziona locale : gestisce lo svolgimento del load test mode
 */
void load_test_mode ()
{
    static uint16_t heater_converted_sp;
    static uint16_t steamer_converted_sp;
    
    STEAMER_run(STEAMER_DISABLE,0);
    THRMBLK_run(DISABLE,0);
    TRIAC_ev_combo_mode(EV_COMBO_NONE);
    ALARM_mgn_enable(ALM_DISABLE);
        
    VISUAL_rq_animation(EVENT_POWER_UP_SELF_TEST);
    
    if (MASK_TEST_STOP_CMD)
    {
        TRIAC_rq_all_off();
        PUMP_ini();
    }
    
    if (MASK_TEST_PUMP_CMD)
    {
        PUMP_dispense(MODE_EMPTYING,0);
    }
    
    if (MASK_TEST_HEATER_CMD)
    {
        //line di comando che usa il fornitore per FCT
        if (UartTestParam.set_point_3 == 0x00 && UartTestParam.set_point_0 == 0xFF)
        {
            THRMBLK_run(FORCED_HEATING,0x00);    
        }
        //linea di comanda che usa mignagola per collaudare le macchine in baia
        else
        {
            heater_converted_sp = (uint8_t)UartTestParam.set_point_3;
            THRMBLK_run(EMPTY_SYSTEM, (heater_converted_sp << 2));
        }
    }
    
    if (MASK_TEST_IFD_CMD)
    {
        steamer_converted_sp = (uint8_t)UartTestParam.set_point_0;
        
        STEAMER_run(STEAMER_KEEP_RTU_CRTL, (steamer_converted_sp << 2));
    }
       
    if (MASK_TEST_EV_CAFFE_CMD)
    {
        TRIAC_ev_water_mode(1);
    }
    
    if (MASK_TEST_EV_VAP_CMD)
    {
        TRIAC_ev_steam_mode(1);
    }
    
    if (MASK_TEST_UI_CMD)
    {
        if (UartTestParam.set_point_0 == 0x00)  
            UI_control_set(UI_RQ_POWER_OFF);
        else if(UartTestParam.set_point_0 == 0xFF)
            UI_control_set(UI_RQ_POWER_ON);
    }
    else
        UI_control_set(UI_RQ_POWER_ON);
            
    
    if (MASK_TEST_MLS_CMD)
        MLS_uart_force_enable(MLS_UART_FORCE_ON);
    else
        MLS_uart_force_enable(MLS_UART_FORCE_OFF);

}