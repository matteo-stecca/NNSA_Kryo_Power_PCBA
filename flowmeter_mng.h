/* 
 * File:   flowmeter_mng.h
 * Author: LELMS403
 *
 * Created on 26 maggio 2016, 10.45
 */

#ifndef FLOWMETER_MNG_H
#define	FLOWMETER_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>

    void FLOWMETER_ini(); //< init function. 
    void FLOWMETER_run(); //< to be put on the main loop
    inline void FLOWMETER_isr_routine(); //< need to be put on a isr timer 100ms based.
        
    uint8_t GET_flowmeter_pps(); //< resisituisce gli impulsi per secondo della bevanda in corso
    uint16_t FLOWMETER_get_wat_qty();   //< resistuisce gli impulsi generati dalla bevanda in corso. Torna a zero al termine
    uint16_t FLOWMETER_get_last_bev_pulses (); //< restituisce gli impulsi generati dall'ultima bevanda erogata. Torna a zero all'inizio 
                                                // dell'erogazione successiva.
    
    uint8_t FLOWMETER_get_pulse(); //< restituisce lo stato del flussimetro, e ad ogni lettura viene azzerato.
    
    void FLOWMETER_block_recovery (uint8_t pulse_for_reset);
    
    void FLOWMETER_block_check(uint8_t function_mode, uint8_t flux_mode);
    typedef enum
    {
        FLUX_MODE_COFFEE = 0,
        FLUX_MODE_IFD,
        FLUX_MODE_DISP_IFD,
        FLUX_MODE_DESCALE,
        FLUX_MODE_EMPTY,

        LAST_FLUX_FNCT_MODE
    }e_flux_funct_mode;
    
    typedef enum
    {
        FLUX_CONT_MODE = 0,
        FLUX_PULSE_MODE,

        LAST_PULSE_MODE
    }e_flux_mode;
    
    uint8_t FLOWMETER_alarm_status ();
    typedef enum
    {
        FLUX_NO_ERROR = 0,
        FLUX_BLOCKED_SOFT,
        FLUX_BLOCKED_HARD,

        LAST_FLUX_BLOCK_MODE
    }e_flux_alm_status;
    
#ifdef	__cplusplus
}
#endif

#endif	/* FLOWMETER_MNG_H */

