
#include "mcc_generated_files/mcc.h"
#include "visual_mng.h"
#include "system_tic.h"
#include "led_cfg.h"

uint8_t animation_phase;
uint8_t sequence_timer;
uint8_t sequence;
uint8_t phase;

/*
 * Mha, qualcosa gli faremo fare.
 */
void VISUAL_ini()
{
    animation_phase = 0;
    sequence = 0;
}

/*
 * Chiamare questa funzione per richiedere una animazione
 */
void VISUAL_rq_animation (uint8_t event_type)
{
    #define SEQUENCE_TIMER_LOAD 8;//10; 

    static uint8_t sequence_repeat;
    static uint8_t actual_type;
    
    if (GET_Sw10msTIC() && sequence_timer != 0)
        sequence_timer --;

    if (event_type != actual_type)
    {
        actual_type = event_type;
        VISUAL_ini();
    }
    
    switch (event_type)
    {
        case EVENT_IDLE:
            LED_ini();
        break;
    
        case EVENT_POWER_UP_SELF_TEST:

            switch (animation_phase)
            {
                case ANIMATION_ONGOING:

                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                    LedCfg.status[LED_LONG_COFFEE]  = SET_OFF;
                    LedCfg.status[LED_MILK]         = SET_OFF;
                    LedCfg.status[LED_DESCALE]      = SET_OFF;
                    LedCfg.status[LED_CLEAN]        = SET_OFF;

                    switch (sequence)
                    {
                        case 0:
                            sequence_timer = SEQUENCE_TIMER_LOAD;
                            sequence ++;
                        break;

                        case 1:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 2:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                            LedCfg.status[LED_LONG_COFFEE] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 3:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                            LedCfg.status[LED_MILK] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 4:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                            LedCfg.status[LED_MILK] = SET_ON;
                            LedCfg.status[LED_DESCALE] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 5:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                            LedCfg.status[LED_MILK] = SET_ON;
                            LedCfg.status[LED_DESCALE] = SET_ON;
                            LedCfg.status[LED_CLEAN] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 6:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                            LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                            LedCfg.status[LED_MILK] = SET_ON;
                            LedCfg.status[LED_DESCALE] = SET_ON;
                            LedCfg.status[LED_CLEAN] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 7:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                            LedCfg.status[LED_MILK] = SET_ON;
                            LedCfg.status[LED_DESCALE] = SET_ON;
                            LedCfg.status[LED_CLEAN] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 8:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                            LedCfg.status[LED_MILK] = SET_OFF;
                            LedCfg.status[LED_DESCALE] = SET_ON;
                            LedCfg.status[LED_CLEAN] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 9:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                            LedCfg.status[LED_MILK] = SET_OFF;
                            LedCfg.status[LED_DESCALE] = SET_OFF;
                            LedCfg.status[LED_CLEAN] = SET_ON;

                            if (sequence_timer == 0)
                            {
                                sequence_timer = SEQUENCE_TIMER_LOAD;
                                sequence ++;
                            }
                        break;

                        case 10:
                            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
                            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
                            LedCfg.status[LED_MILK] = SET_OFF;
                            LedCfg.status[LED_DESCALE] = SET_OFF;
                            LedCfg.status[LED_CLEAN] = SET_OFF;

                            if (sequence_timer == 0)
                                sequence ++;
                        break;                

                        case 11:    
                            sequence = 0;
                            animation_phase = ANIMATION_END;
                        break;
                    }

                break;

                case ANIMATION_END:
                    VISUAL_ini();
                break;
            }
        break;
        
        case EVENT_NOT_RECOVERABLE_ALM:
            
        #define INIT                    0
        #define ALL_BLINK_FAST          1
        #define ALL_OFF_PAUSE           2
        
        #define NRA_BLINK_FAST_TIMER    150
        #define NRA_PAUSE_TIMER         100
            
            actual_type = event_type;
            
            //per questo allarme non è previsto ripristino.
            //bisogna solo staccare la spina
            animation_phase = ANIMATION_ONGOING;
            switch (sequence)
            {
                case INIT:
                    sequence_timer = NRA_BLINK_FAST_TIMER;
                    sequence = ALL_BLINK_FAST;
                break;
                
                case ALL_BLINK_FAST:
                    if (sequence_timer != 0)
                    {
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
                        LedCfg.status[LED_MILK] = SET_BLINK_FAST;
                        LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
                        LedCfg.status[LED_CLEAN] = SET_BLINK_FAST;
                    }
                    else
                    {
                        LED_ini();

                        sequence_timer = NRA_PAUSE_TIMER;
                        sequence = ALL_OFF_PAUSE;
                    }
                    break;

                case ALL_OFF_PAUSE:
                    if (sequence_timer == 0)
                        sequence = INIT;
                break;
            }
        
        #undef INIT            
        #undef ALL_BLINK_FAST  
        #undef ALL_OFF_PAUSE   
        
        #undef NRA_BLINK_FAST_TIMER    
        #undef NRA_PAUSE_TIMER         
            
        break;
        
        case EVENT_OVERHEAT_ALM:
            
        #define LOAD_SEQUENCE_TIMER 0
        #define EXEC_BLINK_3TIMES   1
        #define LONG_PAUSE          2
        
            actual_type = event_type;
            
            LED_ini();
            
            switch (sequence)
            {
                case LOAD_SEQUENCE_TIMER:
                    sequence_timer = 100;
                    sequence_repeat = 2;
                    sequence = EXEC_BLINK_3TIMES;
                break;

                case EXEC_BLINK_3TIMES :

                    if (sequence_timer >= 75)
                    {
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                        LedCfg.status[LED_LONG_COFFEE]  = SET_ON;
                    }
                    else if (sequence_timer < 75 && sequence_timer >= 50)
                    {
                        NOP();
                    }
                    else if (sequence_timer < 50 && sequence_timer >= 25)
                    {
                        LedCfg.status[LED_MILK] = SET_ON;
                    }
                    else if (sequence_timer < 25 && sequence_timer > 0)
                    {
                        NOP();
                    }
                    else if (sequence_timer == 0)
                    {
                        if (sequence_repeat != 0)
                        {
                            sequence_repeat --;
                            sequence_timer = 100;
                        }
                        else
                        {
                            sequence = LONG_PAUSE;
                            sequence_timer = 100;
                        }
                    }

                break;

                case LONG_PAUSE:
                    if (sequence_timer == 0)
                        sequence = LOAD_SEQUENCE_TIMER;
                break;
            }
            
        #undef LOAD_SEQUENCE_TIMER 
        #undef EXEC_BLINK_3TIMES   
        #undef LONG_PAUSE          
            
        break;
    }
}


/*
 * Interrogami e ti dirò che cazzo sto facendo.
 */
uint8_t VISUAL_get_animation_phase ()
{
    return (animation_phase);
}
