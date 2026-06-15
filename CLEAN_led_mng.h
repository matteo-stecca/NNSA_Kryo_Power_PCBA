/* 
 * File:   CLEAN_led_mng.h
 * Author: LELMS403
 *
 * Created on 12 dicembre 2016, 15.39
 */

#ifndef CLEAN_LED_MNG_H
#define	CLEAN_LED_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    void CLEAN_led_ini(); //< inizializza la funzione e lo stato del led
    
    //definisce la fase di visualizzazione del clean a seconda dello stadio di
    //completazione. Prima devo fare il rinse, poi devo segnalare che la caraffa 
    //deve essere sconnessa e smantellata.
    void CLEAN_set_led_phase (uint8_t led_phase);
    typedef enum
    {
        CLEAN_LED_IDLE = 0,         //<richiesta spegnimento led, inattività messaggi
        CLEAN_LED_RQST_EXEC_RINSE,  //<richiesta esecuzione clean
        CLEAN_LED_RINSE_ONGOING,    //<visualizzazione clean running
        CLEAN_LED_RQST_DISMANTLE,   //<richiesta smantellamento caraffa per pulizia avanzata
        CLEAN_LED_IFD_BLOCKED,      //<visualizzazione sistema IFD in blocco, erogazioni latte non eseguibili
                
        CLEAN_LED_PHASE_LAST,
    }e_clean_led_phase;   
    
     // serve per capire in che fase del processo clean siamo - utilizza lo stesso typedef
    //della funzione CLEAN_set_led_phase()
    uint8_t CLEAN_get_led_phase();    
    
    void CLEAN_led_run(); //< da mettere nel giro di main
   
    void CLEAN_led_on_rqst(); //< richiede l'accensione del led di clean

#ifdef	__cplusplus
}
#endif

#endif	/* CLEAN_LED_MNG_H */

