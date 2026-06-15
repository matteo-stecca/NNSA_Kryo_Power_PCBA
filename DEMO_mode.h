/* 
 * File:   DEMO_mode.h
 * Author: LELMS403
 *
 * Created on 19 dicembre 2016, 14.16
 */

#ifndef DEMO_MODE_H
#define	DEMO_MODE_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>
    
    uint8_t DEMO_MODE_get_status();
    typedef enum
    {
        DEMO_MODE_ON = 0,
        DEMO_MODE_EXPIRED,
                
        DEMO_MODE_LAST
    }e_demo_mode_sts;
    
    void DEMO_MODE_run();
    void DEMO_MODE_vis_block();

/*
 * litri erogabili prima del blocco per fine periodo demo
 * DEVE ESSERE MINORE DI 255!
 */
#define TRIGGER_LITERS_VALUE 20



#ifdef	__cplusplus
}
#endif

#endif	/* DEMO_MODE_H */

