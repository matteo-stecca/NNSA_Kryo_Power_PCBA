/* 
 * File:   steamer_sustainer.h
 * Author: LELMS403
 *
 * Created on 7 marzo 2017, 17.35
 */

#ifndef STEAMER_SUSTAINER_H
#define	STEAMER_SUSTAINER_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>

    void STAMER_sustainer_ini(void);//< init function
    void STEAMER_sustain_run(void); //< to be put on the main loop
    
    //permette di impostare i parametri funzionali della funzione sustainer
    //i valori delle variabili in ingresso sono espressi in centinaia di ms. 1 = 0.1s
    void STEAMER_sustain_cfg(uint16_t freeze_time_ms, uint16_t sustain_time_ms);
    
    //restituisce stato avanzamento funzione sustainer
    uint8_t STEAMER_sustain_get_status (void);
    typedef enum
    {
        SUSTAIN_IDLE = 0,
        SUSTAIN_EXEC_FREEZE,
        SUSTAIN_EXEC_KEEP_RTU,

        SUSTAIN_LAST,
    }e_sustain_status;
    
    
    

#ifdef	__cplusplus
}
#endif

#endif	/* STEAMER_SUSTAINER_H */

