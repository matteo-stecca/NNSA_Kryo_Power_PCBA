/* 
 * File:   fnct_heat_up.h
 * Author: LELMS403
 *
 * Created on 18 maggio 2016, 15.00
 */

#ifndef FNCT_HEAT_UP_H
#define	FNCT_HEAT_UP_H

#ifdef	__cplusplus
extern "C"
{
#endif

#include <stdint.h>

    void HEATER_heat_up();
    
    uint8_t GET_heater_heatup_sts();

    typedef enum
    {
        WAIT_FOR_VALID_DATA = 0,
        CHECK_CONDITIONS,
        COLD_START,
        WARM_START,          
        START_SPEC_HEAT_CRTL,
        COMPLETE,
                
        LAST_THRMBLK_HEATUP_STATUS
    }e_heater_heatup_sts;
    
    
    
#ifdef	__cplusplus
}
#endif

#endif	/* FNCT_HEAT_UP_H */

