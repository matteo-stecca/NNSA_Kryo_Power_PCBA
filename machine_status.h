/* 
 * File:   machine_status.h
 * Author: LELMS403
 *
 * Created on 17 maggio 2016, 14.32
 */

#ifndef MACHINE_STATUS_H
#define	MACHINE_STATUS_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>
    
    void MACHINE_OP_ini();
    void MACHINE_OP_run();
    
    typedef enum
    {
        STATUS_INIT,                //0
        STATUS_IDLE,                //1
        STATUS_COFFEE_HEAT_UP,      //2
        STATUS_READY,               //3
        STATUS_COFFEE,              //4
        STATUS_MILK,                //5
        STATUS_DESCALE,             //6
        STATUS_EMPTYING,            //7
        STATUS_MENU,                //8
        STATUS_TEST_MODE,           //9
        STATUS_CLEAN,
        STATUS_PARKING,
        STATUS_IFD_HYGIENE_MSG,

        LAST_STATUS,
    }e_machine_status;
    
    //per sapere in quale stato la macchina è, e gli stati sono quelli di e_machine_status
    uint8_t GET_machine_op ();
    
    //per sapere della funzione in corso, in quale fase si trova la macchina.
    uint8_t GET_machine_phase();
    
    //per sapere che bevanda la macchina sta erogando.
    uint8_t GET_machine_bev_type();
    typedef enum
    {
        BEV_NONE = 0,
        BEV_RISTRETTO_COFFEE,   //1
        BEV_ESPRESSO_COFFEE,    //2
        BEV_LUNGO_COFFEE,       //3
        BEV_CAPPUCCINO,         //4
        BEV_LATTE_MAC,          //5
        BEV_HOT_FOAM,           //6
        BEV_FLAT_WHITE,         //7
        BEV_CAFFE_LATTE,        //8
        BEV_HOT_MILK,           //9
        BEV_GHOST_MILK,         //10
                
        BEV_LAST_ID
    }e_machine_bev_type;
    

#ifdef	__cplusplus
}
#endif

#endif	/* MACHINE_STATUS_H */

