/* 
 * File:   milk_fnct_V2.h
 * Author: LELMS403
 *
 * Created on 3 aprile 2018, 13.37
 */

#ifndef MILK_FNCT_V2_H
#define	MILK_FNCT_V2_H

#ifdef	__cplusplus
extern "C" {
#endif
    #include <stdint.h>
    
    void MILK_fnct_ini();
    
    //parametri in ingresso per la funzione milk - popolare questa struttura 
    //prima di chiamare la funzione MILK_fnct();
    typedef struct
    {
        uint8_t bev_id;
        uint8_t ifd_mode;    
        uint8_t switch_enable;
        uint16_t ifd_wat_qty;
        uint16_t ifd_foam_time;
        uint16_t ifd_milk_time;
    }s_milk_parameters;

    extern s_milk_parameters MilkParamters;
    
    typedef enum
    {
        IFD_MODE_STRAIGHT = 0,
        IFD_MODE_REVERSE,
                
        IFD_MODE_LAST,
    }e_ifd_mode;
    
    typedef enum
    {
        IFD_SWITCH_NOT_ENABLE =0,
        IFD_SWITCH_ENABLE,
                
        IFD_SWITCH_LAST,
    }e_switch_enable;

    //funzione di configurazione ed esecuzione bevande latte 
    void MILK_fnct(void);
       
    
    uint8_t MILK_get_status();
    typedef enum
    {
        MILK_CHECK_FOR_ALM = 0, //0
        MILK_RECOVERY_ALM,      //1
        MILK_UNLOAD_PRESSURE,   //2
        MILK_PREHEAT_STEAMER,   //3
        MILK_PRIMING,           //4
        MILK_DISPENSE_MILK,     //5
        MILK_PROG_WAIT_PHASE1,  //6
        MILK_SWITCH,            //7
        MILK_PREHEAT_STEAMER_2, //8
        MILK_PRIMING_2,         //9
        MILK_DISPENSE_FOAM,     //10
        MILK_PROG_WAIT_PHASE2,  //11
        MILK_COOLING,           //12
        MILK_COFFEE_DISP,       //13
        MILK_COFFEE_PROG_QTY,   //14
        MILK_FORCE_COOLING,     //15
        MILK_COFFEE_STOP,       //16
        MILK_SHOW_ERROR,        //17
        MILK_WAIT_BEFORE_OK,    //18
        MILK_SHOW_PROG_OK,      //19
        MILK_SHOW_DESCALE_BLOCK,//20    
        MILK_PREPARE_TO_EXIT,   //21
        MILK_COMPLETE,          //22
                
        LAST_MILK_STATUS,
    }e_milk_status;
    
    
    /**
     * Funzione che restituisce se la programmazione della bevanda è andata a buon
     * fine e quindi è possibile salvare i valori, opppure no.
     */
    uint8_t MILK_get_prg_exit_status();
    typedef enum
    {
        PRG_EXIT_STATUS_OK = 0,
        PRG_EXIT_STATUS_KO,
    
        PRG_EXTI_STATSU_LAST,
    }e_prg_exit_status;
    
    
    
    
    #define COFFEE_FOR_MILK_PULSES 110

#ifdef	__cplusplus
}
#endif

#endif	/* MILK_FNCT_V2_H */

