/* 
 * File:   visual_mng.h
 * Author: LELMS403
 *
 * Created on 21 settembre 2016, 17.28
 */

#ifndef VISUAL_MNG_H
#define	VISUAL_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif

    void VISUAL_ini();

    //Funzione di richiesta animazione grafica.
    void VISUAL_rq_animation (uint8_t event_type);
    typedef enum
    {
        EVENT_IDLE = 0,
        EVENT_POWER_UP_SELF_TEST,
        EVENT_NOT_RECOVERABLE_ALM,
        EVENT_OVERHEAT_ALM,

        LAST_EVENT_TYPE
    }e_event_type;

    //Resituisce lo stato di avenzamento della funzione in corso
    uint8_t VISUAL_get_animation_phase ();
    typedef enum
    {
        ANIMATION_ONGOING = 0,
        ANIMATION_END,
                
        LAST_ANIMATION
    }e_anim_phase;



#ifdef	__cplusplus
}
#endif

#endif	/* VISUAL_MNG_H */

