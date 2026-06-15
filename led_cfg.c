/*
 * Layer di intefaccia per il set up dei led, passa richieste da alto livello a
 * quello intermedio.
 */


#include <xc.h>
#include "led_cfg.h"
#include "communication.h"
#include "model_config.h"
#include "Debug.h"

//Inner variables
e_led_list LedList;
s_led_property LedCfg;


#define MASK_LED_OFF        00
#define MASK_LED_ON         01
#define MASK_LED_BLINK_FST  11
#define MASK_LED_BLINK_SLW  10

//to ini the led status
void LED_ini ()
{
    for (uint8_t i=0; i<LED_NUMBER; i++)
        LedCfg.status[i] = SET_OFF;
}

void LED_cler_cfg()
{
    for (uint8_t i=0; i<LED_NUMBER; i++)
        LedCfg.status[i] = SET_OFF;
}

void LED_run()
{
    #define LED_SHORT_COFFEE_CFG    0
    #define LED_LONG_COFFEE_CFG     1
    #define LED_MILK_CFG            2
    #define LED_DESCALE_CFG         3
    #define LED_CLEAN_CFG           4
    
#ifdef RINSE_&_CLEAN
    
    static union 
    {
        uint16_t full_config;
        struct
        {
            uint8_t short_coffee :2;
            uint8_t long_coffee  :2;
            uint8_t milk         :2;
            uint8_t descale      :2;
            uint8_t clean        :2;
            uint8_t cold_milk    :2;
        }select_led;
    }local_led_cfg;        
    
#else
    
    static union 
    {
        uint16_t full_config;
        struct
        {
            uint8_t short_coffee :2;
            uint8_t long_coffee  :2;
            uint8_t milk         :2;
            uint8_t descale      :2;
            uint8_t clean        :2;
        }select_led;
    }local_led_cfg;        
    
#endif
       
    
    if      (LedCfg.status[LED_SHORT_COFFEE] == SET_OFF)        local_led_cfg.select_led.short_coffee = MASK_LED_OFF;
    else if (LedCfg.status[LED_SHORT_COFFEE] == SET_ON)         local_led_cfg.select_led.short_coffee = MASK_LED_ON;
    else if (LedCfg.status[LED_SHORT_COFFEE] == SET_BLINK_SLOW) local_led_cfg.select_led.short_coffee = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_SHORT_COFFEE] == SET_BLINK_FAST) local_led_cfg.select_led.short_coffee = MASK_LED_BLINK_FST;
    else                                                        local_led_cfg.select_led.short_coffee = MASK_LED_OFF;

    if      (LedCfg.status[LED_ESPRESSO_COFFEE] == SET_OFF)         local_led_cfg.select_led.short_coffee = MASK_LED_OFF;
    else if (LedCfg.status[LED_ESPRESSO_COFFEE] == SET_ON)          local_led_cfg.select_led.short_coffee = MASK_LED_ON;
    else if (LedCfg.status[LED_ESPRESSO_COFFEE] == SET_BLINK_SLOW)  local_led_cfg.select_led.short_coffee = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_ESPRESSO_COFFEE] == SET_BLINK_FAST)  local_led_cfg.select_led.short_coffee = MASK_LED_BLINK_FST;
    else                                                            local_led_cfg.select_led.short_coffee = MASK_LED_OFF;
    
    if      (LedCfg.status[LED_LONG_COFFEE] == SET_OFF)         local_led_cfg.select_led.long_coffee = MASK_LED_OFF;
    else if (LedCfg.status[LED_LONG_COFFEE] == SET_ON)          local_led_cfg.select_led.long_coffee = MASK_LED_ON;
    else if (LedCfg.status[LED_LONG_COFFEE] == SET_BLINK_SLOW)  local_led_cfg.select_led.long_coffee = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_LONG_COFFEE] == SET_BLINK_FAST)  local_led_cfg.select_led.long_coffee = MASK_LED_BLINK_FST;
    else                                                        local_led_cfg.select_led.long_coffee = MASK_LED_OFF;

    if      (LedCfg.status[LED_MILK] == SET_OFF)                local_led_cfg.select_led.milk = MASK_LED_OFF;
    else if (LedCfg.status[LED_MILK] == SET_ON)                 local_led_cfg.select_led.milk = MASK_LED_ON;
    else if (LedCfg.status[LED_MILK] == SET_BLINK_SLOW)         local_led_cfg.select_led.milk = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_MILK] == SET_BLINK_FAST)         local_led_cfg.select_led.milk = MASK_LED_BLINK_FST;        
    else                                                        local_led_cfg.select_led.milk = MASK_LED_OFF;    
    
    if      (LedCfg.status[LED_DESCALE] == SET_OFF)             local_led_cfg.select_led.descale = MASK_LED_OFF;
    else if (LedCfg.status[LED_DESCALE] == SET_ON)              local_led_cfg.select_led.descale = MASK_LED_ON;
    else if (LedCfg.status[LED_DESCALE] == SET_BLINK_SLOW)      local_led_cfg.select_led.descale = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_DESCALE] == SET_BLINK_FAST)      local_led_cfg.select_led.descale = MASK_LED_BLINK_FST;         
    else                                                        local_led_cfg.select_led.descale = MASK_LED_OFF;

    if      (LedCfg.status[LED_CLEAN] == SET_OFF)               local_led_cfg.select_led.clean = MASK_LED_OFF;
    else if (LedCfg.status[LED_CLEAN] == SET_ON)                local_led_cfg.select_led.clean = MASK_LED_ON;
    else if (LedCfg.status[LED_CLEAN] == SET_BLINK_SLOW)        local_led_cfg.select_led.clean = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_CLEAN] == SET_BLINK_FAST)        local_led_cfg.select_led.clean = MASK_LED_BLINK_FST;   
    else                                                        local_led_cfg.select_led.clean = MASK_LED_OFF;

    if      (LedCfg.status[LED_COLD_MILK] == SET_OFF)           local_led_cfg.select_led.cold_milk = MASK_LED_OFF;
    else if (LedCfg.status[LED_COLD_MILK] == SET_ON)            local_led_cfg.select_led.cold_milk = MASK_LED_ON;
    else if (LedCfg.status[LED_COLD_MILK] == SET_BLINK_SLOW)    local_led_cfg.select_led.cold_milk = MASK_LED_BLINK_SLW;
    else if (LedCfg.status[LED_COLD_MILK] == SET_BLINK_FAST)    local_led_cfg.select_led.cold_milk = MASK_LED_BLINK_FST;   
    else    
        
    GIE = 0;
    SpiTxBuff.rq_dy_led_cfg = local_led_cfg.full_config;
    GIE = 1;
    
    int_var_dbg1 = SpiTxBuff.rq_dy_led_cfg;
}









