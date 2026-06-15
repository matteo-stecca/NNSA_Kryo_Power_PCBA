/* 
 * File:   emptying_fluid_fnct.h
 * Author: LELMS403
 *
 * Created on 23 settembre 2016, 14.53
 */

#ifndef EMPTYING_FLUID_FNCT_H
#define	EMPTYING_FLUID_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include "external_ntc_table.h"

    void EMPTYING_FLUID_ini();
    void EMPTYING_FLUID_fnct();
    
    uint8_t EMPTYING_FLUID_get_status();
    typedef enum
    {
        EMPTYING_START = 0,
        EMPTYING_WAIT_FOR_KEY,
        EMPTYING_TILL_ALM,
        EMPTYING_FULL_PUMP,
        EMPTYING_IFD_SIDE,
        EMPTYING_COFFEE_SIDE,
        EMPTYING_FULL_PUMP_2,
        EMPTYING_COMPLETE,
        EMPTYING_WAIT_EXPIRED,

        EMPTYING_LAST
    }e_emptying_status;
    
#define EMPTYING_THERMOBLOCK_SP TEMP_115C
#define EMPTYING_STEAMER_SP     TEMP_120C

#ifdef	__cplusplus
}
#endif

#endif	/* EMPTYING_FLUID_FNCT_H */

