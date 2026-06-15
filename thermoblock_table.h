/**
 * @file heater_table.h
 * @brief heater and steamer power regulation tables
 * adapted for market of destination
 * @author Matteo Stecca
 */

#include "external_ntc_table.h"

/****************************************** MODELLO INTERNAZIONALE **************************************************************************/

//#ifdef INT_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 		    *
// * ======================================================================== */
//#define INI_FLOW_COFFEE		    9
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 		    *
// * ======================================================================== */
//#define MAX_HEATER_temp			TEMP_100C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_94C
//#define FLOW_COFFEE_temp_set  		TEMP_92C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C


///****************************************** MODELLO AUSTRALIA **************************************************************************/
//
//#elif defined AU_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : index of power								        *
// * ======================================================================== */
//
//#define HEATER_TRIAC_10pc_duty_cycle     1  // 10%  Heating Power duty cycle
//#define HEATER_TRIAC_20pc_duty_cycle     2  // 20%  Heating Power duty cycle
//#define HEATER_TRIAC_30pc_duty_cycle     3  // 30%  Heating Power duty cycle
//#define HEATER_TRIAC_40pc_duty_cycle     4  // 40%  Heating Power duty cycle
//#define HEATER_TRIAC_50pc_duty_cycle     5  // 50%  Heating Power duty cycle
//#define HEATER_TRIAC_60pc_duty_cycle     6  // 60%  Heating Power duty cycle
//#define HEATER_TRIAC_70pc_duty_cycle     7  // 70%  Heating Power duty cycle
//#define HEATER_TRIAC_80pc_duty_cycle     8  // 80%  Heating Power duty cycle
//#define HEATER_TRIAC_90pc_duty_cycle     9  // 90%  Heating Power duty cycle
//#define HEATER_TRIAC_100pc_duty_cycle    10 // 100% Heating Power duty cycle
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on STAND-BY	    *
// * ======================================================================== */
//
//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_89C-TEMP_89C)  //0     /* Water Temp. Regulation 0 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_89C-TEMP_87C)  //2     /* Water Temp. Regulation 1 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_89C-TEMP_79C)  //4     /* Water Temp. Regulation 2 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_89C-TEMP_78C)  //10    /* Water Temp. Regulation 3 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_89C-TEMP_77C)  //12    /* Water Temp. Regulation 4 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_89C-TEMP_77C)  //13    /* Water Temp. Regulation 5 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 6 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 7 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_89C-TEMP_72C)  //20    /* Water Temp. Regulation 8 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_89C-TEMP_69C)  //23    /* Water Temp. Regulation 9 for Coffee stand-by */
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 					        *
// * ======================================================================== */
//
//#define INI_FLOW_COFFEE		    9
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 					        *
// * ======================================================================== */
//
//#define MAX_HEATER_temp			TEMP_97C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_88C //TEMP_90C//TEMP_89C//TEMP_93C
//#define FLOW_COFFEE_temp_set  		TEMP_88C //TEMP_90C//TEMP_89C//TEMP_95C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C//TEMP_92C
//
//
//
///******************************************* MODELLO BRASILE 220V **************************************************************************/
//
//#elif defined BRZ_220V_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : index of power       									*
// * ======================================================================== */
//#define HEATER_TRIAC_10pc_duty_cycle     1  // 10%  Heating Power duty cycle
//#define HEATER_TRIAC_20pc_duty_cycle     2  // 20%  Heating Power duty cycle
//#define HEATER_TRIAC_30pc_duty_cycle     3  // 30%  Heating Power duty cycle
//#define HEATER_TRIAC_40pc_duty_cycle     4  // 40%  Heating Power duty cycle
//#define HEATER_TRIAC_50pc_duty_cycle     5  // 50%  Heating Power duty cycle
//#define HEATER_TRIAC_60pc_duty_cycle     6  // 60%  Heating Power duty cycle
//#define HEATER_TRIAC_70pc_duty_cycle     7  // 70%  Heating Power duty cycle
//#define HEATER_TRIAC_80pc_duty_cycle     8  // 80%  Heating Power duty cycle
//#define HEATER_TRIAC_90pc_duty_cycle     9  // 90%  Heating Power duty cycle
//#define HEATER_TRIAC_100pc_duty_cycle    10 // 100% Heating Power duty cycle
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on STAND-BY	    *
// * ======================================================================== */
//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_89C-TEMP_89C)  //0     /* Water Temp. Regulation 0 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_89C-TEMP_87C)  //2     /* Water Temp. Regulation 1 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_89C-TEMP_79C)  //4     /* Water Temp. Regulation 2 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_89C-TEMP_78C)  //10    /* Water Temp. Regulation 3 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_89C-TEMP_77C)  //12    /* Water Temp. Regulation 4 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_89C-TEMP_77C)  //13    /* Water Temp. Regulation 5 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 6 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 7 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_89C-TEMP_72C)  //20    /* Water Temp. Regulation 8 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_89C-TEMP_69C)  //23    /* Water Temp. Regulation 9 for Coffee stand-by */
//
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 					        *
// * ======================================================================== */
//
//#define INI_FLOW_COFFEE		    9
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 					        *
// * ======================================================================== */
//
//#define MAX_HEATER_temp				TEMP_97C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_88C
//#define FLOW_COFFEE_temp_set  		TEMP_88C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C
//
///************************************************** MODELLO BRASILE *************************************************************************/
//
//#elif defined BRZ_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : index of power								        *
// * ======================================================================== */
//
//#define HEATER_TRIAC_10pc_duty_cycle     1  // 10%  Heating Power duty cycle
//#define HEATER_TRIAC_20pc_duty_cycle     2  // 20%  Heating Power duty cycle
//#define HEATER_TRIAC_30pc_duty_cycle     3  // 30%  Heating Power duty cycle
//#define HEATER_TRIAC_40pc_duty_cycle     4  // 40%  Heating Power duty cycle
//#define HEATER_TRIAC_50pc_duty_cycle     5  // 50%  Heating Power duty cycle
//#define HEATER_TRIAC_60pc_duty_cycle     6  // 60%  Heating Power duty cycle
//#define HEATER_TRIAC_70pc_duty_cycle     7  // 70%  Heating Power duty cycle
//#define HEATER_TRIAC_80pc_duty_cycle     8  // 80%  Heating Power duty cycle
//#define HEATER_TRIAC_90pc_duty_cycle     9  // 90%  Heating Power duty cycle
//#define HEATER_TRIAC_100pc_duty_cycle    10 // 100% Heating Power duty cycle
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on STAND-BY	    *
// * ======================================================================== */
//
//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_89C-TEMP_89C)  //0     /* Water Temp. Regulation 0 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_89C-TEMP_87C)  //2     /* Water Temp. Regulation 1 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_89C-TEMP_79C)  //4     /* Water Temp. Regulation 2 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_89C-TEMP_78C)  //10    /* Water Temp. Regulation 3 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_89C-TEMP_77C)  //12    /* Water Temp. Regulation 4 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_89C-TEMP_77C)  //13    /* Water Temp. Regulation 5 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 6 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 7 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_89C-TEMP_72C)  //20    /* Water Temp. Regulation 8 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_89C-TEMP_69C)  //23    /* Water Temp. Regulation 9 for Coffee stand-by */
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 					        *
// * ======================================================================== */
//
//#define INI_FLOW_COFFEE		    9
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 					        *
// * ======================================================================== */
//
//#define MAX_HEATER_temp				TEMP_97C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_90C
//#define FLOW_COFFEE_temp_set  		TEMP_88C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C
//
///************************************************** MODELLO AMERICA *************************************************************************/
//
//#elif defined USA_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on stand by        *
// * ======================================================================== */
//
//#define HEATER_TRIAC_10pc_duty_cycle     1  // 10%  Heating Power duty cycle
//#define HEATER_TRIAC_20pc_duty_cycle     2  // 20%  Heating Power duty cycle
//#define HEATER_TRIAC_30pc_duty_cycle     3  // 30%  Heating Power duty cycle
//#define HEATER_TRIAC_40pc_duty_cycle     4  // 40%  Heating Power duty cycle
//#define HEATER_TRIAC_50pc_duty_cycle     5  // 50%  Heating Power duty cycle
//#define HEATER_TRIAC_60pc_duty_cycle     6  // 60%  Heating Power duty cycle
//#define HEATER_TRIAC_70pc_duty_cycle     7  // 70%  Heating Power duty cycle
//#define HEATER_TRIAC_80pc_duty_cycle     8  // 80%  Heating Power duty cycle
//#define HEATER_TRIAC_90pc_duty_cycle     9  // 90%  Heating Power duty cycle
//#define HEATER_TRIAC_100pc_duty_cycle    10 // 100% Heating Power duty cycle
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on STAND-BY	    *
// * ======================================================================== */
//
//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_89C-TEMP_89C)  //0     /* Water Temp. Regulation 0 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_89C-TEMP_87C)  //2     /* Water Temp. Regulation 1 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_89C-TEMP_79C)  //4     /* Water Temp. Regulation 2 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_89C-TEMP_78C)  //10    /* Water Temp. Regulation 3 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_89C-TEMP_77C)  //12    /* Water Temp. Regulation 4 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_89C-TEMP_77C)  //13    /* Water Temp. Regulation 5 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 6 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 7 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_89C-TEMP_72C)  //20    /* Water Temp. Regulation 8 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_89C-TEMP_69C)  //23    /* Water Temp. Regulation 9 for Coffee stand-by */
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 					        *
// * ======================================================================== */
//
//#define INI_FLOW_COFFEE		9
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 					        *
// * ======================================================================== */
//
//#define MAX_HEATER_temp				TEMP_97C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_88C //TEMP_90C //TEMP_91C //TEMP_93C
//#define FLOW_COFFEE_temp_set  		TEMP_88C //TEMP_90C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C //TEMP_92C //TEMP_93C
//
///********************************************** MODELLO GIAPPONE ***************************************************************************/
//
//#elif defined JPN_mod
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on stand by        *
// * ======================================================================== */
//
//#define HEATER_TRIAC_10pc_duty_cycle     1  // 10%  Heating Power duty cycle
//#define HEATER_TRIAC_20pc_duty_cycle     2  // 20%  Heating Power duty cycle
//#define HEATER_TRIAC_30pc_duty_cycle     3  // 30%  Heating Power duty cycle
//#define HEATER_TRIAC_40pc_duty_cycle     4  // 40%  Heating Power duty cycle
//#define HEATER_TRIAC_50pc_duty_cycle     5  // 50%  Heating Power duty cycle
//#define HEATER_TRIAC_60pc_duty_cycle     6  // 60%  Heating Power duty cycle
//#define HEATER_TRIAC_70pc_duty_cycle     7  // 70%  Heating Power duty cycle
//#define HEATER_TRIAC_80pc_duty_cycle     8  // 80%  Heating Power duty cycle
//#define HEATER_TRIAC_90pc_duty_cycle     9  // 90%  Heating Power duty cycle
//#define HEATER_TRIAC_100pc_duty_cycle    10 // 100% Heating Power duty cycle
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : regulation table for coffee heater on STAND-BY	    *
// * ======================================================================== */
//
//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_89C-TEMP_89C)  //0     /* Water Temp. Regulation 0 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_89C-TEMP_87C)  //2     /* Water Temp. Regulation 1 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_89C-TEMP_79C)  //4     /* Water Temp. Regulation 2 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_89C-TEMP_78C)  //10    /* Water Temp. Regulation 3 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_89C-TEMP_77C)  //12    /* Water Temp. Regulation 4 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_89C-TEMP_77C)  //13    /* Water Temp. Regulation 5 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 6 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_89C-TEMP_74C)  //18    /* Water Temp. Regulation 7 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_89C-TEMP_72C)  //20    /* Water Temp. Regulation 8 for Coffee stand-by */
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_89C-TEMP_69C)  //23    /* Water Temp. Regulation 9 for Coffee stand-by */
//
///**======================================================================== *
// *  first release   : 07oct2011                                             *
// *  description     : initial flow index		 					        *
// * ======================================================================== */
//
//#define INI_FLOW_COFFEE		9
//
////ATTENZIONE !!! : in caso di modello JPN e frequenza di rete 50HZ, questo indice viene ridotto di 2 punti nella funzione  " Dynamic_heater_setpoint_mng.c"
////in quanto l'efficienza della pompa è molto diversa fra 50 e 60 Hz.
//
///**======================================================================== *
// *  first release   : 14oct2011                                             *
// *  description     : COFFEE SET POINT 			 					        *
// * ======================================================================== */
//
//#define MAX_HEATER_temp				TEMP_97C
//
//#define STANDBY_COFFEE_temp_set 	TEMP_88C
//#define FLOW_COFFEE_temp_set  		TEMP_88C
//
//#define FLOW_FIRST_COFFEE_temp_set	TEMP_94C
//
//#endif
//
