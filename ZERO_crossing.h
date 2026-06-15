/* 
 * File:   ZERO_crossing.h
 * Author: LELMS403
 *
 * Created on April 21, 2016, 4:52 PM
 */

#ifndef ZERO_CROSSING_H
#define	ZERO_CROSSING_H

#ifdef	__cplusplus
extern "C"
{
#endif

    ///include files list
    #include <stdint.h>

    //la sorgente timer che conta il tempo fra due zero_x è timer_1 con aggiornamento a 1us.
    //la tolleranza sul detection della frequenza prevede un +/- 5% rispetto al nominale.
    //nel caso si voglia allargare o stringere le finestre agire su questi define.
    
    #define HZ50_LOWER_LIMIT_TIME 9500//8000  
    #define HZ50_UPPER_LIMIT_TIME 10500//12000     
    
    #define HZ60_LOWER_LIMIT_TIME 7900 //6600  
    #define HZ60_UPPER_LIMIT_TIME 8715//10000 
    
    inline void ZEROX_get_freq_time(uint16_t event_time);
    inline void ZEROX_set_slope (uint8_t slope_polarity);
    
    uint8_t ZEROX_get_frq_acq_status();
    uint8_t ZEROX_get_slope ();
    uint8_t ZEROX_get_system_freq();

    typedef enum
    {
        SLOPE_RISE = 1,
        SLOPE_FALL,
        SLOPE_ERROR,

        SLOPE_LAST_ITEM,
    }e_slope;

   typedef enum
   {
        IN_PROGRESS = 0,
        DONE2, // by Simon: DONE was original
        FREQ_ERROR,
                
        FR_ACQ_LAST_ITEM,
    }e_fq_acq;
    
    typedef enum
    {
        HZ_50 = 1,
        HZ_60,

        HZ_LAST_ITEM,
                
    }e_system_fq;
    

#ifdef	__cplusplus
}
#endif

#endif	/* ZERO_CROSSING_H */

