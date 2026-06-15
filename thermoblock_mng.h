/* 
 * File:   thermoblock_mng.h
 * Author: LELMS403
 *
 * Created on 18 maggio 2016, 11.20
 */

#ifndef THERMOBLOCK_MNG_H
#define	THERMOBLOCK_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif


#include <stdint.h>
    
    void THRMBLK_ini();
    
    void THRMBLK_run(uint8_t mode, uint16_t temp_set_point);
    typedef enum
    {
        DISABLE,
        DISPENSING,
        KEEP_RTU,
        EMPTY_SYSTEM,
        FORCED_HEATING, //< do not need a set point

        LAST_MODE,
    }e_thrmblk_drive_mode;
    
    //Heat un control functions and parameters
//    uint8_t THRMBLK_heat_up(uint8_t heat_up_mode, uint16_t heat_up_set_point);
    
    //parametro "mode" accettato in ingresso
    typedef enum
    {
        HU_COLD_START = 0,
        HU_WARM_START,

        LAST_START_MODE
    }e_heat_up_mode;
    
    //valori restituiti dalla funzione "THRMBLK_heat_up"
    typedef enum
    {
        FULL_POWER_HEATING = 1,
        SLOW_POWER_HEATING,
        HEATING_COMPLETE,
        HEATING_ERROR,
                        
        LAST_HU_STATUS
    }e_thrmblk_return;
    
    
    /**
     * Funzione di heat up con definizione del tempo di riscaldamento in base al calore specifico del sistema e della potenza
     * della caldaia
     * @param 
     *      heater_act_temp = temperatura attuale della caldaia
     *      heat_up_set_point = set point finale del riscaldamento
     *      cheat = vuoi barare? Attiva ritardo fine riscaldamento. 
     *
     * @return : e_thrmblk_return_new
     */
    uint8_t THRMBLK_heat_up_new (uint16_t heater_act_temp, uint16_t heat_up_set_point, uint8_t cheat);
    
    typedef enum
    {
        WAIT_FOR_DER_ZERO = 0,
        CALC_TEMP_RISE,
        CALC_HEATER_POWER,
        DEFINE_ON_TIME,
        EXEC_ON_TIME,
        NEW_HEATING_COMPLETE,
                
        LAST_NEW_HU_STATUS
    }e_thrmblk_return_new;
    
    typedef enum
    {
        CHEAT_SURE_NO = 0,
        CHEAT_OF_COURSE_YES,
                
        CHAT_LAST_CHEAT
    };
    
    
    /* void THRMBLK_keep_rtu_rst()
    * Funzione necessaria a resettare macchina a stati per controllo caldaia in RTU
    * da chiamare al termine di ogni funzione diversa da RTU
    */
    void THRMBLK_keep_rtu_rst();
    
    //Interrogato restituisce gli allami relativi agli ntc caffè
    uint8_t THRMBLK_get_alm ();
    
    //restituisce il valore a cui punta la caldaia caffè
    uint16_t THRMBLK_rq_temp_set();
    
    //setta il limite massimo di temperatura ammesso per la caldaia caffè prima di settare 
    //allarme macchina troppo calda
    void THRMBLK_set_alm_temp_value (uint16_t temp_value);
    
    //maschere per estrapolare il singolo allarme, da usare in & con il byte resituito da THRMBLK_get_alm()
    #define MASK_THRMBLK_NO_ALM         0b00000000
    #define MASK_THRMBLK_OUT_OVERHEAT   0b00000001 
    #define MASK_THRMBLK_OUT_FAULT      0b00000010 
    #define MASK_THRMBLK_IN_OVERHEAT    0b00000100 
    #define MASK_THRMBLK_IN_FAULT       0b00001000 
    #define MASK_THRMBLK_PCB_OVERHEAT   0b00010000 
    #define MASK_THRMBLK_PCB_FAULT      0b00100000 
    #define MASK_THRMBLK_TCO_FAULT      0b01000000 
    
    #define HEATER_K_FACTOR 9
    
    
#ifdef	__cplusplus
}
#endif

#endif	/* THERMOBLOCK_MNG_H */

