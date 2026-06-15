/* 
 * File:   ALARM_mng.h
 * Author: LELMS403
 * 
 * Created on 21 settembre 2016, 12.36
 */

#ifndef ALARM_MNG_H
#define	ALARM_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h> 
    
    void ALARM_mng_ini();
    void ALARM_mng_run();
    
    //ALARM manager enable / disable command
    void ALARM_mgn_enable(uint8_t enable_cmd);
    typedef enum
    {
        ALM_DISABLE = 0,
        ALM_ENABLE,

        ALM_LAST_ITEM
    }e_alm_mng_enable;
    
    uint8_t ALARM_not_recoverable(); //Questi spediscono la macchina diretta al service
    typedef enum
    {
        NO_ALM = 0,
        REPAIR_NEEDED,
                
        LAST_ALM_NOT_REC
    }e_alm_not_recov;
    
    uint8_t ALARM_get_mid_priority();
    typedef enum
    {
        NO_OVERHEAT_ALM = 0,
        OVERHEAT_ALM,
                
        LAST_MID_PRTY_ALM
    };
        
    //Collezione di allarmi per tool seriale
    uint8_t ALARM_pubblic_byte0();
    uint8_t ALARM_pubblic_byte1();
    uint8_t ALARM_pubblic_byte2();
    

#ifdef	__cplusplus
}
#endif

#endif	/* ALARM_MNG_H */

