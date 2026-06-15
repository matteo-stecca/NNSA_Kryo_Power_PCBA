/* 
 * File:   clean_fnct.h
 * Author: LELMS403
 *
 * Created on 2 novembre 2016, 12.12
 */

#ifndef CLEAN_FNCT_H
#define	CLEAN_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>
    
    void CLEAN_ini(); //< init function
    void CLEAN_run(); //< main clean function
    
    
    bit CLEAN_rq(); //< gestisce la richiesta di attivazione funzione clean
    typedef enum
    {
        CLEAN_NO_RQST = 0,
        CLEAN_EXEC_RQST,
        
        CLEAN_LAST_ITEM,
    }e_get_clean_rqst;
    
    uint8_t CLEAN_get_phase(); //< resituisce lo stato di avanzamento della funzione clean.
    typedef enum
    {
        CLEAN_CHECK_FOR_ALM = 0,
        CLEAN_RECOVERY_ALM,
        CLEAN_ONGOING,
        CLEAN_SHOW_ERROR,
        CLEAN_SHOW_DESC_BLOCK,
        CLEAN_PREPARE_TO_EXIT,
        CLEAN_COMPLETE,
        
        CLEAN_EXEC_LAST_ITEM,
    }e_clean_get_status;

    
    //al termine della funzione clean, per 2s in RTU viene tenuta aperta la EV steam
    void CLEAN_keep_ev_open();
    
    extern uint8_t fl_wait_after_clean;
    
#ifdef	__cplusplus
}
#endif

#endif	/* CLEAN_FNCT_H */
