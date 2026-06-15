/**
* Funzione di parcheggio. Se all'accensione viene rilevata una deca attivata e non completata
 * il sistema ne forza la riesecuzione fino a completamento avvenuto con successo
* 
**/

#include "parking_fnct.h"
#include "Descale_fnct.h"
#include "Input_filtering.h"
#include "led_cfg.h"

static uint8_t parking_sts;

/**
 * ritorna lo stato della funzione di parking
 * @return 
 */
uint8_t PARKING_get_sts()
{
    return(parking_sts);
}

/**
 * Core function.
 */
void PARKING_run()
{
    if (DESCALE_get_resume_sts() == DESCALE_RESUME)
    {
        if (GET_ext_sw_combo() == DESC_WATER_PIPE)
        {
            parking_sts = PARKING_TO_DESCALE;
            DESCALE_clear_engage();
            
        }
        else
        {
            parking_sts = PARKING_STOP;
            LedCfg.status[LED_DESCALE] = SET_BLINK_SLOW;
        }
    }
    else
        parking_sts = PARKING_NO_PARKING;
}


