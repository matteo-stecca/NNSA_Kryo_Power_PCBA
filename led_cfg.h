/* 
 * File:   led_cfg.h
 * Author: LELMS403
 *
 * Created on 3 marzo 2016, 12.03
 */

#include <stdint.h>

#ifndef LED_CFG_H
#define	LED_CFG_H

#ifdef	__cplusplus
extern "C"
{
#endif

#define STEP_DURATION   56
#define ON_TIME         56
#define OFF_TIME        56

    void LED_ini();
    void LED_run();
    
    void LED_cler_cfg();//cancella la configurazione di tutti i led

    typedef enum
    {
        SET_OFF = 0,
        SET_ON,
        SET_BLINK_SLOW,
        SET_BLINK_FAST,
        SET_FADE,
        SET_HALF_LIGHT,
        SET_BLINK_05HZ,
        SET_BLINK_025HZ,

        STATUS_LAST_ITEM
    }e_status;
    
    //List of all leds on the board
    typedef enum 
    {
        LED_SHORT_COFFEE = 0,
        LED_ESPRESSO_COFFEE,
        LED_LONG_COFFEE,
        LED_MILK,
        LED_DESCALE,
        LED_CLEAN,
        LED_CAPPUCCINO,
        LED_COLD_MILK,        
       
        LED_NUMBER
    }e_led_list;
    
     
    //struttura esterna di configurazione
    typedef struct 
    {
        uint8_t status[LED_NUMBER];
    }s_led_property;
    
    extern s_led_property LedCfg;
    
    //funzione da spedire via spi con tutte le info per la cfg dei led 
    uint16_t get_led_cfg ();

#ifdef	__cplusplus
}
#endif

#endif	/* LED_CFG_H */

