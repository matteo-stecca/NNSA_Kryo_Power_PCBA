/*
 * Si occupa della gestione del led di richiesta pulizia sistema IFD
 */

#include "model_config.h"

#ifdef RINSE_&_CLEAN

    #include "mcc_generated_files/mcc.h"
    #include "CLEAN_led_mng.h"
    #include "Input_filtering.h"
    #include "led_cfg.h"
    #include "Debug.h"
    #include "system_tic.h"
    #include "mls_manager.h"
    #include "ifd_hygiene_maintenance.h"

    uint8_t local_led_phase;
    /*
     * INI function
     */
    void CLEAN_led_ini()
    {
        NOP(); //local_led_phase = CLEAN_LED_IDLE;
    }

    /************************************************************************
     * Definisce il comportamento del solo led clean. Cosa deve visualizzare
     ************************************************************************/
    void CLEAN_set_led_phase (uint8_t led_phase)
    {
        local_led_phase = led_phase;
    }

    /************************************************************************
     * Restituisce lo stato del led clean, cosa sta facendo vedere.
     ************************************************************************/
    uint8_t CLEAN_get_led_phase ()
    {
        return (local_led_phase);
    }
    

    /************************************************************************
     * Con la chiave di compilazine USA questa funzione non serve a niente.
     * ma per evitare di spargere in giro per il codice dei fastidiosi #ifdef
     * ho preferito fare così. Se non ti va bene fatti un FW tutto tuo
     ************************************************************************/
    void CLEAN_led_on_rqst()
    {
      NOP();  
    }

    /****************************************************************************
     * Gestione del funzionamento del led di memo clean
     ****************************************************************************/
    void CLEAN_led_run()
    {
        #define INIT                0
        #define LED_CLEAN_PHASE     1
        #define LED_MILK_PHASE      2

        #define LED_PHASE_FLASH_ON  1
        #define LED_PHASE_FLASH_OFF 2

        #define LED_TOGGLE_TIMER_SLOW 100   
        #define LED_TOGGLE_TIMER_FAST 50

        #define LED_FLASH_ON_TIME               50 //@10ms
        #define LED_FLASH_OFF_TIME              250 //@10ms
        #define LOAD_DISMANTLE_ALARM_ON_TIMER   15000 //@10ms 2.5min   //12000 //2min @10ms //54000//9min @10ms

        static uint8_t clean_blink_seq;
        static uint8_t clean_toggle_timer;
        static uint8_t clean_led_flash_timer;
        static uint16_t dismantle_alarm_on_time;
        static uint16_t wait_after_rinse_timer;
        static uint8_t fl_ifd_sconnection;
 
        //gestione decremento dei timer di questa funzione
        if (GET_Sw10msTIC())
        {
            if (clean_toggle_timer != 0)        clean_toggle_timer --;
            if (clean_led_flash_timer != 0)     clean_led_flash_timer --;
            if (dismantle_alarm_on_time !=0 )   dismantle_alarm_on_time --;
        }

        switch (local_led_phase)
        {
            case CLEAN_LED_IDLE:
                
                if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_GO)
                    LedCfg.status[LED_CLEAN] = SET_OFF;
                else
                    LedCfg.status[LED_CLEAN] = SET_ON;
                    
                clean_blink_seq = INIT;
                wait_after_rinse_timer = LOAD_DISMANTLE_ALARM_ON_TIMER;
                fl_ifd_sconnection = 0;
            break;

            case CLEAN_LED_RQST_EXEC_RINSE: //vuol dire che ho fatto una erogazione e ho sporcato la cafarnao

                if (GET_ext_sw_combo() != IFD_CARAFE)
                {
                    local_led_phase = CLEAN_LED_RQST_DISMANTLE;
                    dismantle_alarm_on_time = LOAD_DISMANTLE_ALARM_ON_TIMER;
                    clean_blink_seq = INIT;
                }
                
                if (MLS_get_status() == MILK_FULL)
                    clean_blink_seq = INIT;

                switch(clean_blink_seq)
                {
                    case INIT:
                        if (MLS_get_status() == MILK_EMPTY)
                        {
                            clean_toggle_timer = LED_TOGGLE_TIMER_SLOW;
                            clean_blink_seq = LED_CLEAN_PHASE;
                        }
                        else
                        {
                            if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_GO)
                                LedCfg.status[LED_CLEAN] = SET_BLINK_SLOW;
                            else
                                LedCfg.status[LED_CLEAN] = SET_ON;
                        }
                    break;

                    case LED_CLEAN_PHASE:
                        if (clean_toggle_timer != 0)
                            LedCfg.status[LED_CLEAN] = SET_ON;
                        else
                        {
                            clean_toggle_timer = LED_TOGGLE_TIMER_SLOW;
                            clean_blink_seq = LED_MILK_PHASE;
                        }
                    break;

                    case LED_MILK_PHASE:
                        if (clean_toggle_timer != 0)
                            LedCfg.status[LED_MILK] = SET_ON;
                        else
                        {
                            clean_toggle_timer = LED_TOGGLE_TIMER_SLOW;
                            clean_blink_seq = LED_CLEAN_PHASE;
                        }
                    break;

                    default:
                        clean_blink_seq = INIT;
                    break;
                }
            break;

            case CLEAN_LED_RINSE_ONGOING:
                dismantle_alarm_on_time = LOAD_DISMANTLE_ALARM_ON_TIMER;

                switch (clean_blink_seq)
                {
                    case INIT:
                        clean_toggle_timer = LED_TOGGLE_TIMER_FAST;
                        clean_blink_seq = LED_CLEAN_PHASE;
                        LedCfg.status[LED_CLEAN] = SET_OFF;
                    break;

                    case LED_CLEAN_PHASE:
                        if (clean_toggle_timer != 0)
                            LedCfg.status[LED_CLEAN] = SET_ON;
                        else
                        {
                            clean_toggle_timer = LED_TOGGLE_TIMER_FAST;
                            clean_blink_seq = LED_MILK_PHASE;
                        }
                    break;

                    case LED_MILK_PHASE:
                        if (clean_toggle_timer != 0)
                            LedCfg.status[LED_MILK] = SET_ON;
                        else
                        {
                            clean_toggle_timer = LED_TOGGLE_TIMER_FAST;
                            clean_blink_seq = LED_CLEAN_PHASE;
                        }
                    break;

                    default:
                        clean_blink_seq = INIT;
                    break;                    
                }
            break;

            case CLEAN_LED_RQST_DISMANTLE:
                //richiesta eseguita solo a caraffa sconnessa
                if (GET_ext_sw_combo() == NO_ACCESSORIES)
                {
                    fl_ifd_sconnection = 1;

                    switch (clean_blink_seq)
                    {
                        case INIT:
                            clean_led_flash_timer = LED_FLASH_ON_TIME;
                            clean_blink_seq = LED_PHASE_FLASH_ON;
                            dismantle_alarm_on_time = LOAD_DISMANTLE_ALARM_ON_TIMER;
                        break;

                        case LED_PHASE_FLASH_ON:
                            if (clean_led_flash_timer != 0)
                                LedCfg.status[LED_CLEAN] = SET_ON;
                            else
                            {
                                clean_led_flash_timer = LED_FLASH_OFF_TIME;
                                clean_blink_seq = LED_PHASE_FLASH_OFF;
                            }
                        break;

                        case LED_PHASE_FLASH_OFF:
                            if (clean_led_flash_timer != 0)
                                LedCfg.status[LED_CLEAN] = SET_OFF;
                            else
                            {
                                clean_led_flash_timer = LED_FLASH_ON_TIME;
                                clean_blink_seq = LED_PHASE_FLASH_ON;
                            }
                        break;

                        default:
                            clean_blink_seq = INIT;
                        break;                    
                    }                            

                    //tempo massimo di flash messaggio dismantle. Passato il tempo torna in OFF
                    if (dismantle_alarm_on_time == 0)
                    {
                        local_led_phase = CLEAN_LED_IDLE;
                    }
                }
                else
                {
                    if (wait_after_rinse_timer != 0 && GET_Sw10msTIC())
                        wait_after_rinse_timer --;
                    
                    //SE :
                    //sono passati 9min
                    //ho connesso le pippa deca
                    //allora resetto tutto e parto da zero
                    if(wait_after_rinse_timer == 0 || GET_ext_sw_combo() == DESC_WATER_PIPE )
                    {
                        local_led_phase = CLEAN_LED_IDLE;
                        LedCfg.status[LED_CLEAN] = SET_OFF;
                        clean_blink_seq = INIT;
                        dismantle_alarm_on_time = 0;
                    }

                    //ho rivisto la caraffa dopo che l'ho sconnessa dalla macchina
                    if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_GO)
                    {
                        if (GET_ext_sw_combo() == IFD_CARAFE && fl_ifd_sconnection != 0)
                        {
                            local_led_phase = CLEAN_LED_IDLE;
                            LedCfg.status[LED_CLEAN] = SET_OFF;
                            clean_blink_seq = INIT;
                            dismantle_alarm_on_time = 0;
                        }
                        else
                            LedCfg.status[LED_CLEAN] = SET_BLINK_SLOW;
                    }
                    else
                        LedCfg.status[LED_CLEAN] = SET_ON;
                }
            break;

            case CLEAN_LED_IFD_BLOCKED:
                LedCfg.status[LED_MILK] = SET_ON;
            break;
            
            default:
                break;
        }
    }

#else

    #include "mcc_generated_files/mcc.h"
    #include "CLEAN_led_mng.h"
    #include "Input_filtering.h"
    #include "led_cfg.h"
    #include "Debug.h"
    #include "system_tic.h"
    #include "mls_manager.h"
    #include "ifd_hygiene_maintenance.h"

    bit clean_advise_led;

    /*
     * INI function
     */
    void CLEAN_led_ini()
    {
        NOP(); //clean_advise_led = 0;
    }

    /************************************************************************
     * Se la funzione RINSE_&_CLEAN non è abilitata questa funzione non serve a niente.
     * ma per evitare di spargere in giro per il codice dei fastidiosi #ifdef
     * ho preferito fare così. Se non ti va bene fatti un FW tutto tuo
     ************************************************************************/
    uint8_t CLEAN_get_led_phase ()
    {
        return (0);
    }
    
    /************************************************************************
     * Se la funzione RINSE_&_CLEAN non è abilitata questa funzione non serve a niente.
     * ma per evitare di spargere in giro per il codice dei fastidiosi #ifdef
     * ho preferito fare così. Se non ti va bene fatti un FW tutto tuo
     ************************************************************************/
    void CLEAN_set_led_phase (uint8_t led_phase)
    {
        NOP();
    }
        
    /*************************************************************************
     * Gestione del funzionamento del led di memo clean
    **************************************************************************/
    void CLEAN_led_run()
    {
        if (GET_ext_sw_combo() == IFD_CARAFE)        
        {
            if (clean_advise_led == 1)
            {
                if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_GO)
                    LedCfg.status[LED_CLEAN] = SET_BLINK_SLOW;
                else
                    LedCfg.status[LED_CLEAN] = SET_ON;
            }
            else
                LedCfg.status[LED_CLEAN] = SET_OFF;
            
            if (GET_hygiene_maintenance_sts() == IFD_HYGIENE_NOGO)
                LedCfg.status[LED_CLEAN] = SET_ON;
        }
        else
            clean_advise_led = 0;
    }                            

    /*
     * Richiesta di attivazione led clean
     */
    void CLEAN_led_on_rqst()
    {
        clean_advise_led = 1;
    }

#endif

