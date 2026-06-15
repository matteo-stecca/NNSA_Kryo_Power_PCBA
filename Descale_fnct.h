/* 
 * File:   Descale_fnct.h
 * Author: LELMS403
 *
 * Created on 15 settembre 2016, 16.35
 */

#ifndef DESCALE_FNCT_H
#define	DESCALE_FNCT_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>

    void DESCALE_ini();
    void DESCALE_led_mng(); //< gestisce lo stato del led. Mettere nel loopone
    void DESCALE_run();
    
    void DESCALE_clear_engage (); //< è possibile eseguire una nuova decas solo dopo aver sconnesso la pippa
    
    uint8_t DESCALE_get_engage_sts(); //< stabilisce se l'inserzione della pippa mandi ma macchina nello stato deca
    typedef enum
    {
        DESC_ENGAGE_OK = 0,
        DESC_ENGAGE_KO,
                
        DESC_ENGAGE_LAST
    }e_desc_engage_sts;
    
    void DESCALE_get_flowmeter_inc_pulses (); //< da inserire nella routine del flussimetro che genera l'incremento degli impulsi 
                                              // acqua erogata.
    uint8_t DESCALE_get_phase ();
    typedef enum
    {
        ACID_PHASE_WAIT_FOR_START = 0,  //0
        ACID_PHASE_FILL_CIRCUIT,        //1
        ACID_PHASE_SHORT_PULSE,         //2
        ACID_PHASE_LONG_FULL,           //3
        ACID_PHASE_SHORT_FULL,          //4
        ACID_PHASE_COMPLETE,            //5
        RINSE_PHASE_WAIT_FOR_START,     //6
        RINSE_PHASE_FILL_CIRCUIT,       //7
        RINSE_PHASE_RINSING,            //8
        RINSE_PHASE_COMPLETE,           //9
        RINSE_PHASE_END,                //10
        DESCALE_END,                    //11
        DESCALE_ABORT,                  //12
        
        DESC_LAST_ITEM,
    }e_desc_phases;

        /**
     * Definisce se la deca deve essere ripresa da capo a causa di una sequenza
     * eseguita non correttamente
     * @return 
     */
    uint8_t DESCALE_get_resume_sts();
    typedef enum
    {
        DESCALE_NOT_RESUME = 0,
        DESCALE_RESUME,
                
        DESCALE_RESUME_LAST,
    }e_descale_get_res_sts;
    
    
    uint8_t DESCALE_get_alm();
    //Maschere per l'estrapolazione dei singoli allarmi 
    //da mettere in & con il byte ritornato da DESCALE_get_alm()
    #define MASK_DESCALE_RQ_ALM     0b00000001
    #define MASK_DESCALE_BAD_DESC   0b00000010
    #define MASK_DESCALE_BAD_RINSE  0b00000100
    #define MASK_DESCALE_BLOCK_IFD  0b00001000
    
    #define WATER_FILL_qty  20
        
/*******************************************************************
 * Valori di soglia per chiamata deca - blocco erogazioni lato IFD *
 *******************************************************************/
#define DESCALE0_ALM_qty    840000 //primo elemento della tabella durezza acqua - IDX 0
#define DESCALE1_ALM_qty    1800000 //600000
#define DESCALE2_ALM_qty    312000
#define DESCALE3_ALM_qty    168000
#define DESCALE4_ALM_qty    96000 //ogni impulso sono 0.5ml

/********************************************************************************
 * Valori di soglia per primo blink led deca lento - avvicinamento a blocco ifd *
 ********************************************************************************/
#define DESCALE0_FAR_ALM_qty        825750            	
#define DESCALE1_FAR_ALM_qty        1757250 //585750    
#define DESCALE2_FAR_ALM_qty        297750     	
#define DESCALE3_FAR_ALM_qty		153750	
#define DESCALE4_FAR_ALM_qty        81750    
        
/**********************************************************************************
 * Valori di soglia per secondo blink led deca veloce- avvicinamento a blocco ifd *
 **********************************************************************************/    
#define DESCALE0_NEAR_ALM_qty       835440    	
#define DESCALE1_NEAR_ALM_qty       1786320 //595440
#define DESCALE2_NEAR_ALM_qty       307440
#define DESCALE3_NEAR_ALM_qty		163440
#define DESCALE4_NEAR_ALM_qty       91440

/********************************************************************************
 * Valori di soglia per blocco totale macchina - abilitazione extra erogazioni  *
 ********************************************************************************/
#define DESCALE0_UNLOCK_ALM_qty     848550      	
#define DESCALE1_UNLOCK_ALM_qty     1825650 //608550
#define DESCALE2_UNLOCK_ALM_qty     320550
#define DESCALE3_UNLOCK_ALM_qty		176550
#define DESCALE4_UNLOCK_ALM_qty     104550

#define DESC_TABLE_ALM0_IDX 0
#define DESC_TABLE_ALM1_IDX 1
#define DESC_TABLE_ALM2_IDX 2
#define DESC_TABLE_ALM3_IDX 3
#define DESC_TABLE_ALM4_IDX 4
    
//Fattori moltiplicativi indicativi di quanto deposito di calcare le singole funzioni apportino
#define IFD_CALC_FACTOR		6
#define COFFEE_CALC_FACTOR	1
#define CLEAN_CACL_FACTOR   3    
      
#ifdef	__cplusplus
}
#endif

#endif	/* DESCALE_FNCT_H */

