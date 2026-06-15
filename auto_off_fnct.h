/* 
 * File:   auto_off_fnct.h
 * Author: LELMS403
 *
 * Created on 22 settembre 2016, 12.13
 */

#ifndef AUTO_OFF_FNCT_H
#define	AUTO_OFF_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif

    //Attenzione! massimo valore accettabile in ingresso 65535
    #define AUTO_OFF_LEVEL_1    253     /* 2 minuti base tempo  0.5s + compensazione del 6% per errore del timer  */  
    #define AUTO_OFF_LEVEL_2    1143    /* 9 minuti base tempo  0.5s + compensazione del 6% per errore del timer  */
    #define AUTO_OFF_LEVEL_3    3816    /* 30 minuti base tempo 0.5s + compensazione del 6% per errore del timer  */

//    #define AUTO_OFF_LEVEL_1    1143 //1080   /* 9 minuti base tempo  0.5s + compensazione del 6% per errore del timer  */
//    #define AUTO_OFF_LEVEL_2    3816//3600    /* 30 minuti base tempo 0.5s + compensazione del 6% per errore del timer  */
//    #define AUTO_OFF_LEVEL_3    61056//57600  /* 8 ore base tempo 0.5s  + compensazione del 6% per errore del timer */

    //indice delle posizioni dei valori nella tabella
    #define AUTO_OFF_TABLE_POS_MAX_IDX  2   
    #define AUTO_OFF_TABLE_POS_MED_IDX  1
    #define AUTO_OFF_TABLE_POS_MIN_IDX  0

    void ONOFF_ini();
    void ONOFF_mng();      //< gestisce il decremento del timer off. Da mettere nel giro di main
    void ONOFF_reload();   //< Tiene vivo il timer. Da inserire nelle funzioni che devono bloccare auto off
    
    void ON_OFF_mng_enable(); //< enable machines to switch on and off
    void ON_OFF_mng_disable(); //< disable on off control
    
    //Ordine di spegnimento istantaneto. Resetta tutta la macchina a stati.
    void ONOFF_rq_sudden_off();
        
    uint8_t ONOFF_check_for_off(); //< restituisce lo stato della funzione.
    typedef enum
    {
        AUTO_OFF_NOT_RQST = 0,
        AUTO_OFF_RQST,
        AUTO_OFF_WAKE_UP,

        LAST_AUTO_OFF,
    }e_check_for_off;
    
    
    /*
     * Info pubblica del tempo di attività della macchina
     */
    uint16_t ONOFF_run_timer (void);

    
#ifdef	__cplusplus
}
#endif

#endif	/* AUTO_OFF_FNCT_H */

