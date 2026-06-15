/* 
 * File:   eusart_param_list.h
 * Author: LELMS403
 *
 * Created on 12 aprile 2016, 17.17
 */

#ifndef EUSART_PARAM_LIST_H
#define	EUSART_PARAM_LIST_H

#ifdef	__cplusplus
extern "C"
{
#endif

uint32_t get_sds_par(uint8_t address);
uint8_t store_sds_par(uint8_t address, uint32_t data);    

#define FACT_PARAMS_NUM         24
#define FUNC_PARAMS_NUM         6
#define STAT_REL_PARAMS_NUM 	5
#define STAT_ABS_PARAMS_NUM     13
#define BUILD_PARAMS_NUM        3
#define DISP_PARAMS_NUM         26
#define USER_PARAMS_NUM         4
#define MLS_PARAM_NUM           1
#define EE_ALM_PARAM_NUM        1

#define NOK 0xff//0x00
#define OK  0x00//0xFF

#define START_IDX_FACT      0
#define STOP_IDX_FACT       START_IDX_FACT + FACT_PARAMS_NUM - 1

#define START_IDX_FUNC      50
#define STOP_IDX_FUNC       START_IDX_FUNC + FUNC_PARAMS_NUM - 1

#define START_IDX_USER      80
#define STOP_IDX_USER       START_IDX_USER + USER_PARAMS_NUM - 1

#define START_IDX_STAT_REL  100
#define STOP_IDX_STAT_REL   START_IDX_STAT_REL + STAT_REL_PARAMS_NUM - 1

#define START_IDX_STAT_ABS  110
#define STOP_IDX_STAT_ABS   START_IDX_STAT_ABS + STAT_ABS_PARAMS_NUM - 1

#define START_IDX_BUILD     150
#define STOP_IDX_BUILD      START_IDX_BUILD + BUILD_PARAMS_NUM - 1

#define START_IDX_DISP      200
#define STOP_IDX_DISP       START_IDX_DISP + DISP_PARAMS_NUM - 1

#define START_IDX_MLS       252
#define STOP_IDX_MLS        START_IDX_MLS + MLS_PARAM_NUM - 1

#define START_IDX_EE_ALM    253
#define STOP_IDX_EE_ALM     START_IDX_EE_ALM + EE_ALM_PARAM_NUM - 1


#define MAX_IDX             STOP_IDX_EE_ALM //STOP_IDX_MLS

#define EEPROM_NOT_READY    0
#define EEPROM_OK           1
#define EEPROM_KO           2

/********************** FACTORY PARAMETERS ************************/

#define PAR_FACTORY0        	START_IDX_FACT

#define PAR_WQTY_SMALL1     	START_IDX_FACT + 1
#define PAR_WQTY_LARGE1     	START_IDX_FACT + 2
#define PAR_WQTY_MID1       	START_IDX_FACT + 3

#define PAR_WQTY_CAPP       	START_IDX_FACT + 4
#define PAR_WQTY_MACC       	START_IDX_FACT + 5
#define PAR_DTIME_CAPP      	START_IDX_FACT + 6
#define PAR_DTIME_MACC      	START_IDX_FACT + 7
#define PAR_DTIME_MILK          START_IDX_FACT + 8

#define PAR_COF_WAT_QTY_MIN     START_IDX_FACT + 9 //uint8
#define PAR_COF_WAT_QTY_MAX     START_IDX_FACT + 10 //uint16

#define PAR_MILK_TIME_MIN       START_IDX_FACT + 11 //uint8
#define PAR_MILK_TIME_MAX       START_IDX_FACT + 12 //uint16

#define PAR_SHORT_COF_QTY_DEF	START_IDX_FACT + 13 //uint8
#define PAR_NORMAL_COF_QTY_DEF	START_IDX_FACT + 14 //uint8
#define PAR_LONG_COF_QTY_DEF	START_IDX_FACT + 15 //uint8

#define PAR_CAP_COF_QTY_DEF     START_IDX_FACT + 16 //uint8
#define PAR_MACCH_COF_QTY_DEF	START_IDX_FACT + 17 //uint8

#define PAR_CAP_IFD_QTY_DEF     START_IDX_FACT + 18 //uint8
#define PAR_MACCH_IFD_QTY_DEF	START_IDX_FACT + 19 //uint16
#define PAR_HOTMILK_QTY_DEF     START_IDX_FACT + 20 //uint8

// EEprom health monitor
#define MAIN_EE_FACT_PAR_STATUS	START_IDX_FACT + 22
#define MAIN_EE_ALM_OK_DATA     START_IDX_FACT + 23

/********************** DISPLAY PARAMETERS ************************/
#define PAR_DISP_SW_VER     	START_IDX_DISP
#define PAR_DISP_BUILD_YY_MM_DD	START_IDX_DISP + 25

/********************** FUNCTIONAL PARAMETERS ************************/

#define PAR_NNSA_ID_1		START_IDX_FUNC
#define PAR_NNSA_ID_2		START_IDX_FUNC + 1
#define PAR_NNSA_ID_3		START_IDX_FUNC + 2
#define PAR_NNSA_ID_4		START_IDX_FUNC + 3
#define PAR_NNSA_ID_5		START_IDX_FUNC + 4

#define PAR_EE_FUNCT_STATUS	START_IDX_FUNC + 5

/********************** USER PARAMETERS ************************/

#define PAR_CONFIG_MODE		START_IDX_USER
#define PAR_WATER_HARDNESS_IDX	START_IDX_USER + 1
#define PAR_AUTO_OFF_TIME_IDX	START_IDX_USER + 2
#define PAR_SYSTEM_POWER	START_IDX_USER + 3
#define PAR_SYSTEM_MAINS_VOLT   START_IDX_USER + 4

/********************** STATISTICS PARAMETERS RELATIVE ************************/

#define REL_WATER_COF		START_IDX_STAT_REL + 0
#define REL_WATER_IFD      	START_IDX_STAT_REL + 1
#define REL_WATER_CLEAN		START_IDX_STAT_REL + 2
#define REL_SKIPPED_DESCALE	START_IDX_STAT_REL + 3

// EEprom health monitor
#define MAIN_EE_STAT_REL_STATUS	START_IDX_STAT_REL + 4

/********************** STATISTICS PARAMETERS ABSOLUTE ************************/

#define PAR_WQTY_TOT_COF    	START_IDX_STAT_ABS  	// quantitÃ  d'acqua totale coffee
#define PAR_WQTY_TOT_CAP    	START_IDX_STAT_ABS + 1 	// quantitÃ  d'acqua totale bevande latte

#define PAR_CNT_SHORT_COF       START_IDX_STAT_ABS + 2	// numero totale coffee
#define PAR_CNT_LONG_COF        START_IDX_STAT_ABS + 3	// numero totale caffè lunghi
#define PAR_CNT_MID_COF        	START_IDX_STAT_ABS + 4	// numero totale caffè medi

#define PAR_CNT_MILK            START_IDX_STAT_ABS + 5	// numero totale milk
#define PAR_CNT_CAPP            START_IDX_STAT_ABS + 6	// numero totale cappuccino
#define PAR_CNT_MACCHIATO       START_IDX_STAT_ABS + 7	// numero totale macchiati

#define PAR_CNT_DESCALE_OK      START_IDX_STAT_ABS + 8	// numero totale decalcifiche ok
#define PAR_CNT_DESCALE_KO      START_IDX_STAT_ABS + 9	// numero totale decalcifiche ko
#define PAR_CNT_CLEAN           START_IDX_STAT_ABS + 10	// numero totale clean

#define MAIN_EE_STAT_ABS_STATUS START_IDX_STAT_ABS + 11
#define MAIN_EE_LCD_STATUS      START_IDX_STAT_ABS + 12

/********************** BUILD PARAMETERS ************************/

#define PAR_SWVER		START_IDX_BUILD + 0
#define PAR_BUILD_YY_MM_DD  	START_IDX_BUILD + 1
#define PAR_MACHINE_MODEL   	START_IDX_BUILD + 2
    
//********************* MLS_EXTA_TIME_VALUE **********************/
#define PAR_MLS_EXTRA_TIME_VALUE    START_IDX_MLS

// *************** SET EEPROM EMPTY CIRCUIT ALARM ****************/
#define PAR_SET_EEPROM_EMPTY_ALM    START_IDX_EE_ALM


#ifdef	__cplusplus
}
#endif

#endif	/* EUSART_PARAM_LIST_H */

