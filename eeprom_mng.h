/* 
 * File:   eeprom_mng.h
 * Author: LELMS403
 *
 * Created on 28 aprile 2016, 12.30
 */

#ifndef EEPROM_MNG_H
#define	EEPROM_MNG_H

#ifdef	__cplusplus
extern "C"
{
#endif
    
    #include <stdint.h>  

    void DATAEE_ini(void);  //eeprom init function
    void DATAEE_run ();     //main eeprom routine. To be put on the main loop
           
    #define PASS	0
    #define FAIL	1

    //primo blocco in eeprom
    #define ADD_INI_EE_PAR_FACT         0
    #define SIZE_EE_PAR_FACT        	(NUM_PAR_FACT+2)
    #define ADD_FIN_EE_PAR_FACT     	(ADD_INI_EE_PAR_FACT + (2*SIZE_EE_PAR_FACT) - 1)

    //secondo blocco in eeprom
    #define ADD_INI_EE_PAR_STAT_REL     ADD_FIN_EE_PAR_FACT+1
    #define SIZE_EE_PAR_STAT_REL        ((NUM_PAR_STAT_REL+2))
    #define ADD_FIN_EE_PAR_STAT_REL     ( ADD_INI_EE_PAR_STAT_REL + (2*SIZE_EE_PAR_STAT_REL) - 1)

    //terzo blocco in eeprom
    #define ADD_INI_EE_PAR_FUN      	ADD_FIN_EE_PAR_STAT_REL+1
    #define SIZE_EE_PAR_FUN         	((NUM_PAR_FUN+2))
    #define ADD_FIN_EE_PAR_FUN      	(ADD_INI_EE_PAR_FUN + (2*SIZE_EE_PAR_FUN) - 1)

    //quarto blocco in eeprom
    #define ADD_INI_EE_PAR_STAT_ABS    	ADD_FIN_EE_PAR_FUN+1 
    #define SIZE_EE_PAR_STAT_ABS        ((NUM_PAR_STAT_ABS+2))
    #define ADD_FIN_EE_PAR_STAT_ABS     (ADD_INI_EE_PAR_STAT_ABS + (2*SIZE_EE_PAR_STAT_ABS) - 1)

    //quinto blocco in eeprom
    #define ADD_INI_EE_PAR_MLS          ADD_FIN_EE_PAR_STAT_ABS+1
    #define SIZE_EE_PAR_MLS             ((NUM_PAR_MLS_EXTRA_TIME+2))
    #define ADD_FIN_EE_PAR_MLS          (ADD_INI_EE_PAR_MLS + (2*SIZE_EE_PAR_MLS)-1)
    
    
    //Funzione per la richiesta di aggiornamento parametri da salvare in eeprom
    void DATAEE_update_param(uint8_t param_idx, uint16_t param_value);
    typedef enum 
    {
        IDX_INVALID = 0,
        IDX_PAR_ESPRESSO_COFFEE,
        IDX_PAR_LONG_COFFEE,
        IDX_PAR_MILK,
        IDX_PAR_CAP_WAT_QTY,
        IDX_ABS_CNT_CAPPUCCINO_TOT,
        IDX_PAR_WATER_HARDNESS,
        IDX_PAR_AUTO_OFF_TIME,
        IDX_PAR_ALARM_ALL,
        IDX_PAR_ALARM_PUMP,
        IDX_PAR_ALARM_TCO_FAULT,
        IDX_PAR_ALARM_BAD_DESCALE,
        IDX_PAR_ALARM_BAD_RINSE,
        IDX_PAR_STM_SFTY_VALVE,
        IDX_SYS_POW_RANK,
        IDX_SYS_MAINS_VALUE,
        IDX_MLS_EXTRA_TIME_VALUE,
        IDX_SYS_DECA_RQST_EXTRA_PULSE,
        IDX_SYS_DECA_EXRA_PULSE_ENABLE,

        IDX_LAST_PAR
    }e_idx_par;
    
    //Funzione per la richiesta di aggiornamento valori statistici da salvare in eeprom
    void DATAEE_update_stat(uint8_t statistics_idx, uint32_t stat_inc_value);
    typedef enum
    {
        IDX_STAT_INVALID = 0,
        IDX_REL_WATER_COF_QTY,
        IDX_REL_WATER_IFD_QTY,
        IDX_REL_DESC_RINSE_WAT_QTY,
        IDX_ABS_WATER_IFD_QTY,
        IDX_ABS_WATER_COF_QTY,
        IDX_ABS_CNT_ESPRESSO_COF_TOT,
        IDX_ABS_CNT_LONG_COF_TOT,
        IDX_ABS_CNT_MILK_TOT,
        IDX_ABS_CNT_DESCALE_TOT,
        IDX_ABS_CNT_DESCALE_KO_TOT,
        IDX_ABS_WATER_CLEAN_QTY,
        IDX_REL_WATER_CLEAN_QTY,
        IDX_ABS_CNT_CLEAN,
        
        IDX_STAT_LAST_PAR
    }e_idx_stat;
    
    //setta a valori di fabbrica un blocco e lancia la scrittura in eeprom
    void EEPROM_set_block_to_default(uint8_t block);
    typedef enum
    {
        BLOCK_FACTORY_PARAM = 0,
        BLOCK_USER_PARAM,
        BLOCK_STAT_REL_PARAM,
        BLOCK_STAT_ABS_PARAM,
                
        BLOCK_LAST                
                
    }e_ee_block;
    
    /************* EEprom factory paramter *********************/    
    typedef struct
    {
        uint8_t  factory0_conf;        
        uint16_t espresso_water_qty; 
        uint16_t largecof_water_qty; 
        uint16_t cap_wat_qty;
        
    } t_ee_fact_par;
    #define NUM_PAR_FACT sizeof (t_ee_fact_par)

    #define FACTORY_CONF_DEF    0

    /************* EEprom functional paramter ******************/    
    typedef struct
    {
        uint8_t water_hardness_idx;
        uint8_t auto_off_timer_idx;
        uint8_t system_power;
        uint16_t system_mains_voltage;
        
        union 
        {
            uint8_t all;
            struct 
            {
                uint8_t water_pump          :2;
                uint8_t tco_overheat        :1;
                uint8_t descale_bad_descale :1;
                uint8_t descale_bad_rinse   :1;
                uint8_t steamer_sty_valve   :1;
                uint8_t desc_extra_pulses   :1;
                uint8_t desc_rqst_ext_pls   :1;
            }single_alm;
        }alm_ee;
    
    }t_ee_user_par;
    #define NUM_PAR_FUN sizeof (t_ee_user_par)

    #define ALM_EE_BYTE_DEF     0
    #define AUTO_OFF_TIMER_DEF  0

    #define SYS_POW_RANK        EeUserPar.system_power
    #define SYS_MAINS_VOLTAGE   EeUserPar.system_mains_voltage

    /******* EEprom  statistical relative parameters ***********/    
    typedef struct
    {
        uint32_t rel_water_cof_qty;
        uint32_t rel_water_ifd_qty;
        uint32_t rel_water_clean_qty;        
		uint16_t rel_desc_rinse_wat_qty;
    }t_ee_stat_rel;
    #define NUM_PAR_STAT_REL sizeof (t_ee_stat_rel)
    
    /******* EEprom  statistical absolute parameters ***********/    
    typedef struct 
    {
        uint32_t abs_water_cof_qty;
        uint32_t abs_water_cap_qty;
        uint32_t abs_water_clean_qty;
        uint16_t abs_cnt_short_cof_tot;
        uint16_t abs_cnt_long_cof_tot;
        uint16_t abs_cnt_milk_tot;     
        uint8_t  abs_cnt_descale_tot;  
    	uint16_t abs_cnt_descale_ko_tot;
        uint16_t abs_cnt_descale_skip_tot;
        uint16_t abs_cnt_clean_tot;
    }t_ee_stat_abs;
    #define NUM_PAR_STAT_ABS sizeof (t_ee_stat_abs)
    
    /******* EEprom  milk level sensor extra time set ***********/    
    typedef struct
    {
        uint8_t mls_extra_time_ms;
    }t_ee_mls_extra_time;
    #define NUM_PAR_MLS_EXTRA_TIME  sizeof (t_ee_mls_extra_time)

    #define MLS_EXTA_TIME_DEF   7
    #define MLS_EXTA_TIME_VALUE EeMlsExtraTime.mls_extra_time_ms
    
    
extern t_ee_fact_par        EeFactPar;
extern t_ee_user_par        EeUserPar;
extern t_ee_stat_rel        EeStatRelPar;
extern t_ee_stat_abs        EeStatAbsPar;
extern t_ee_mls_extra_time  EeMlsExtraTime;
    
#ifdef	__cplusplus
}
#endif

#endif	/* EEPROM_MNG_H */

