/* 
 * File:   click_clack_sound_mng.h
 * Author: LELMS403
 *
 * Created on 17 gennaio 2017, 15.46
 */

#ifndef CLICK_CLACK_SOUND_MNG_H
#define	CLICK_CLACK_SOUND_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    //Ini function
    void CLICK_CLACK_SOUND_ini();
    
    //Richiesta di esecuzione suono click clack
    void CLICK_CLACK_SOUND_rq_exec();
    
    //da mettere nel giro di main, esegue fisicamente il suono CLICK CLACK con le EV
    void CLICK_CLACK_SOUND_run();
    
    //restituisce lo stato di avanzamento della funzione CLICK_CLACK_SOUND_run()
    bit CLICK_CLACK_SOUND_get_status();
    typedef enum
    {
        CLICK_CLACK_COMPLETE = 0,
        CLICK_CLACK_ONGOING,
                
        CLICK_CLACK_LAST,
    };


#ifdef	__cplusplus
}
#endif

#endif	/* CLICK_CLACK_SOUND_MNG_H */

