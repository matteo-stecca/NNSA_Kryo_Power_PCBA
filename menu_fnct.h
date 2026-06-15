/* 
 * File:   menu_fnct.h
 * Author: LELMS403
 *
 * Created on 23 settembre 2016, 16.30
 */

#ifndef MENU_FNCT_H
#define	MENU_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>
    
    void COMBOKEY_ini();    //< funzione di ini
    void COMBOKEY_mng();    //< the core - da chiamare per eseguire il modo menù
    
    //questa funzione prende in ingresso il byte di tasti in arrivo via spi dalla dy.
    void COMBOKEY_get_data(uint8_t act_keys, uint8_t trn_keys);
    
    bit COMBOKEY_check_for_menu_rq (); //Da inserire in RTU. Triggera la richiesta di ingresso menù
    typedef enum
    {
        RQ_NULL = 0,
        RQ_MENU_MODE,
                
        LAST_MENU_RQ,
    }e_menu_rq;
    
    bit COMBOKEY_get_emptying_rq ();
    typedef enum
    {
        NO_REQUEST = 0,
        RQ_FOR_EMPTYING,
                
        LAST_EMPTYING_RQ,
    }e_emptying_rq;
    
    void COMBOKEY_clean_emptying_rq();
    
    //definizione dello stato di avanzamento della funzione COMBOKEY_mng()
    uint8_t COMBOKEY_get_status ();
    typedef enum
    {
        COMBOKEY_IDLE = 0,
        COMBOKEY_WAIT_FOR_NO_KEY,
        COMBOKEY_DEFINE_OPTION,
        COMBOKEY_CHANGE_AUTOFF,
        COMBOKEY_RQ_EMPTYING,
        COMBOKEY_CHANGE_WAT_HARDNESS,
        COMBOKEY_DEFAULT_RESET,
        COMBOKEY_STAT_MODE,
        COMBOKEY_SHOW_OK,
        COMBOKEY_SHOW_STAT_COUNT,
        COMBOKEY_UNLOCK_DECA,
        COMBOKEY_COMPLETE,
                
        COMBOKEY_LAST_LEVEL,
    }e_combokey_status;
    

#define LOAD_MENU_MODE_TIMER    PR_dTIME_3SEC  // Tempo pressione prolungata per accesso a menu
#define LOAD_MENU_EXIT_TIMER    PR_dTIME_30SEC // Max tempo attesa selezione modalità prima di auto exit
#define LOAD_MENU_OK_BLINK      PR_dTIME_1_5SEC  // Tempo di lampeggio veloce per conferma nuovo setting     
    
//TUTTE LE COMBINAZIONI PER IL MENù
#define COMBO_IDLE              0x18 //se la caraffa non è inserita i due ingressi sono alti (1)
#define COMBO_FOR_MENU_ENTER    0x1c
#define COMBO_SET_AUTO_OFF      0x1a
#define COMBO_SET_EMPTYING      0x1e
#define COMBO_SET_WAT_HARDNESS  0x19
#define COMBO_SET_FACT_RST      0x1c
#define COMBO_SET_STAT_MODE     0x1b
#define COMBO_SET_DESC_BLOCK    0x1F

//Combo tasti per setting tempo di auto off dal livello 1 del menù
#define COMBO_AUTO_OFF_9MIN     0x1c
#define COMBO_AUTO_OFF_8HOURS   0x19
#define COMBO_AUTO_OFF_30MIN    0x1a
    
//Combo tasti per setting durezza acqua dal livello 1 del menù    
#define COMBO_WAT_HARD_L0       0x1c
#define COMBO_WAT_HARD_L1       0x1a
#define COMBO_WAT_HARD_L2       0x19
#define COMBO_WAT_HARD_L3       0x1e
#define COMBO_WAT_HARD_L4       0x1b
    
//Combo tasti per la selezione della voce statistica da visualizzare
//                                           MLS
#define COMBO_STAT_TOT_COFFEE   0x1a    //11 010
#define COMBO_STAT_TOT_MILK     0x1c    //11 100
#define COMBO_STAT_COF_LIT      0x1e    //11 110
#define COMBO_STAT_IFD_LIT      0x19    //11 001
#define COMBO_STAT_TOT_DESC_OK  0x1d    //11 101
#define COMBO_STAT_TOT_DESC_KO  0x1b    //11 011
        
#ifdef	__cplusplus
}
#endif

#endif	/* MENU_FNCT_H */

