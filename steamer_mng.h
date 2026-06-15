/* 
 * File:   steamer_mng.h
 * Author: LELMS403
 *
 * Created on 23 maggio 2016, 11.52
 */

#ifndef STEAMER_MNG_H
#define	STEAMER_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>

    void STEAMER_ini();
    
    uint8_t STEAMER_heat_up(uint8_t heat_up_mode, uint16_t heat_up_set_point);
    
    //possibili valori di ritoro dalla funzione STEAMER_heat_up
    typedef enum
    {
        STEAMER_HEATING_PROGRESS = 0,
        STEAMER_HEATING_COMPLETE,
        STEAMER_HEATING_ERROR,

        LAST_STEAMER_HEATING_STATUS
    }e_steamer_heating_status;
    
    typedef enum
    {
        HEATUP_COLD_START = 1,
        HEATUP_WARM_START,
        HEATUP_HOT_START,

        LAST_HEATUP_MODE
    }steamer_heat_up_mode;

    //max steamer der duting heat up status
    uint8_t STEAMER_heat_up_der_max(void);
    
    //resetta il valore di derivata max in riscaldamento
    void STEAMER_heat_up_rst_der_max();
    
    void STEAMER_run (uint8_t mode, uint16_t temp_set_point);
    
    typedef enum
    {
        STEAMER_DISABLE = 0,
        STEAMER_DISP_CRTL,
        STEAMER_HARD_CRTL,
        STEAMER_KEEP_RTU_CRTL,

        LAST_STEAMER_MODE
    }e_steamer_mode_list;    

    uint8_t STEAMER_get_alm ();
    
    //resistuisce il valore a cui punta il vaporizzatore
    uint16_t STEAMER_rq_temp_set();

    //Resetta l'allarme valvola di sicurezza IFD
    void STEAMER_rst_safety_valve_alm();
    
    //ritorna lo stato dell'allarme valvola di sicurezza.
    bit STEAMER_get_safety_valve_alm();
    typedef enum
    {
        SFTY_VALVE_NO_ALM = 0,
        SFTY_VALVE_ALM,
                
        SFTY_VALVE_LAST,
    }e_sfty_valve_alm;
    
    #define MASK_STEAMER_NO_ALM         0b00000000
    #define MASK_STEAMER_OVERHEAT       0b00000001 
    #define MASK_STEAMER_FAULT          0b00000010 
    #define MASK_STEAMER_PCB_OVERHEAT   0b00000100 
    #define MASK_STEAMER_PCB_FAULT      0b00001000 
    #define MASK_STEAMER_SFTY_VALVE_ALM 0b00010000
    #define MASK_STEAMER_TCO_FAULT_ALM  0b00100000

#ifdef	__cplusplus
}
#endif

#endif	/* STEAMER_MNG_H */

