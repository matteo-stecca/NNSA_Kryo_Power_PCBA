/* 
 * File:   pump_mng.h
 * Author: LELMS403
 *
 * Created on 8 giugno 2016, 14.54
 */

#ifndef PUMP_MNG_H
#define	PUMP_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>

    void PUMP_ini(); // non ha effetto sulle elettrovalvole
    void PUMP_run ();
    
    void PUMP_recovery_empty_circuit (uint8_t pulse_for_recovery);

    void PUMP_dispense(uint8_t mode, uint16_t pulse_to_go);
    typedef enum
    {
        MODE_COFFEE = 0,
        MODE_IFD_PRIMING,
        MODE_IFD_DISPENSING,
        MODE_DESCALE_ACID,
        MODE_EMPTYING,
        MODE_CLEAN,
        MODE_FULL_ONLY_PUMP_NO_EV,

        LAST_DISPENSE_MODE
    }e_dispense_mode;
    
    
    uint8_t PUMP_get_status();
    typedef enum
    {
        NO_MSG = 0,
        RECOVERY_UNDERWAY,
        RECOVERY_END_WITH_ERROR,
        RECOVERY_COMPLETE,
        DISPENSING_UNDERWAY,
        DISPENSING_COMPLETE,
        DISPENSE_ERROR,

        LAST_PUMP_STATUS
    }e_pump_get_status;
    
    //resistuisce la quantità di acqua da erogare richiesta.
    uint16_t PUMP_get_req_wat_qty();
    
    #define PUMP_FOREVER_PULSES     65535 
    
    
#ifdef	__cplusplus
}
#endif

#endif	/* PUMP_MNG_H */

