/* 
 * File:   fnct_steamer_heat_up.h
 * Author: LELMS403
 *
 * Created on 23 maggio 2016, 12.02
 */

#ifndef FNCT_STEAMER_HEAT_UP_H
#define	FNCT_STEAMER_HEAT_UP_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>
    
    void STEAMER_to_rtu_ini(); //resetta la funzione alle condizioni iniziali
    void STEAMER_to_rtu();
    
    uint8_t GET_steamer_heatup_sts();

    typedef enum
    {
        STEAMER_HEATUP_PROGRESS = 1,
        STEAMER_HEATUP_COMPLETE,
                
        LAST_STEAMER_HEATUP_STATUS
    }e_steamer_heatup_sts;



#ifdef	__cplusplus
}
#endif

#endif	/* FNCT_STEAMER_HEAT_UP_H */

