/* 
 * File:   coffee_fnct.h
 * Author: LELMS403
 *
 * Created on 10 giugno 2016, 15.33
 */

#ifndef COFFEE_FNCT_H
#define	COFFEE_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>

    void COFFEE_function_ini();
    void COFFEE_function ();
    void COFFEE_enable_first_coffee (); ///< Abilita gestione particolare 1mo caffè
    void COFFEE_disable_first_coffee(); //< Disabilita gestione particolare 1mo caffè - uso esterno
    
    void COFFEE_load_ev_wat_delay (); //<carica il tempo di apertura EV caffè al termine erogazione.
    void COFFEE_load_heater_freeze(); //stop caldaia caffè dopo erogazione.
    
    void COFFEE_keep_ev_wat_open (); //< Funzione per sfogo sovrapressione caldaia caffè. Da mettere in RTU;
    
    uint8_t COFFEE_keep_heater_freeze();
    typedef enum
    {
        HEATER_UNLOCK = 0,
        HEATER_LOCK,
                
        LATST_LOCK_STATUS,
    }e_keep_heater_freeze;
    
    void COFFEE_load_param (uint16_t pulses_number, uint8_t coffee_type, uint16_t boost_sp, uint16_t disp_set_point);
    typedef enum
    {
        COFFEE_TYPE_SHORT = 1,
        COFFEE_TYPE_LONG,
        COFFEE_TYPE_ESPRESSO,

        COFFEE_TYPE_LOST,
    }e_coffee_type;
    
    
    uint8_t COFFEE_get_status ();
    typedef enum
    {
        COFFEE_CHECK_FOR_ALM = 0,
        COFFEE_RECOVERY_ALM,
        COFFEE_TEMP_BOOST,
        COFFEE_DISPENSE,
        COFFEE_PROG_QTY,
        COFFEE_COOL_DOWN,
        COFFEE_WAIT_FOR_PROG_OK,
        COFFEE_SHOW_PROG_OK,
        COFFEE_SHOW_ALARM,
        COFFEE_PRESSURE_DOWN,
        COFFEE_EXIT_PREP,
        COFFEE_COMPLETE,

        COFFEE_LAST_STATUS
    }e_coffee_status;
    
    void COFFEE_top_up_run(); //> deve essere messo nel giro di main
    void COFFEE_top_up_rqst(uint8_t load_coffee_top_up); //da chiamare e da caricare ogni volta che vogliamo bloccare il boost
    
    uint8_t COFFEE_get_top_up_status(); //so se devo fare oppure no il boost
    typedef enum
    {
        COFFEE_TOP_UP_IS_OFF = 0,
        COFFEE_TOP_UP_IS_ON,
        
        COFFEE_TOP_UP_LAST,
    }e_get_top_up_sts;

#ifdef	__cplusplus
}
#endif

#endif	/* COFFEE_FNCT_H */

