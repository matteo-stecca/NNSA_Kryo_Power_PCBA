/* 
 * File:   ui_control_mng.h
 * Author: LELMS403
 *
 * Created on 13 marzo 2017, 15.47
 */

#ifndef UI_CONTROL_MNG_H
#define	UI_CONTROL_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>

    //Init funciont - The default status is ON
    void UI_control_ini(void);
    
    //Core function. Is to be on the main loop
    void UI_control_run(void);
    
    //UI control request collector.
    void UI_control_set (uint8_t command);
    typedef enum
    {
        UI_RQ_POWER_ON = 0,
        UI_RQ_POWER_OFF,
        
        UI_RQ_LAST,        
    }e_ui_control_set;

    //Get current UI status. On or Off
    uint8_t UI_control_get_sts(void);
    typedef enum
    {
        UI_IS_OFF = 0,
        UI_IS_ON,
        
        UI_LAST,
    }e_ui_control_get_sts;
    
#ifdef	__cplusplus
}
#endif

#endif	/* UI_CONTROL_MNG_H */

