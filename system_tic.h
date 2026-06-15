/* 
 * File:   system_tic.h
 * Author: LELMS403
 *
 * Created on 19 giugno 2015, 14.47
 */

#ifndef SYSTEM_TIC_H
#define	SYSTEM_TIC_H

#ifdef	__cplusplus
extern "C" {
#endif

     #include "stdint.h"

    #define PR_dTIME_0SEC2                2
    #define PR_dTIME_0SEC5                5   /* Preload value for 0,5 sec Pause */
    #define PR_dTIME_0SEC8                8   /* Preload value for 0,5 sec Pause */
    #define PR_dTIME_1SEC                10   /* Preload value for 1   sec Pause */
    #define PR_dTIME_1_5SEC              15   /* Preload value for 1,5 sec Pause */
    #define PR_dTIME_2SEC                20   /* Preload value for 2   sec Pause */
    #define PR_dTIME_2_3SEC              23   /* Preload value for 2   sec Pause */
    #define PR_dTIME_2_5SEC              25   /* Preload value for 2,5 sec Pause */
    #define PR_dTIME_3SEC                30   /* Preload value for 3   sec Pause */
    #define PR_dTIME_3SEC5               35   /* Preload value for 3   sec Pause */
    #define PR_dTIME_4SEC                40   /* Preload value for 4   sec Pause */
    #define PR_dTIME_5SEC                50   /* Preload value for 5   sec Pause */
    #define PR_dTIME_5SEC5               55   /* Preload value for 5   sec Pause */
    #define PR_dTIME_6SEC                60   /* Preload value for 6   sec Pause */
    #define PR_dTIME_6SEC5               65   /* Preload value for 6   sec Pause */
    #define PR_dTIME_7SEC                70   /* Preload value for 7   sec Pause */
    #define PR_dTIME_8SEC                80   /* Preload value for 8   sec Pause*/
    #define PR_dTIME_9SEC                90   /* Preload value for 8   sec Pause*/
    #define PR_dTIME_10SEC               100  /* Preload value for 10  sec Pause */
    #define PR_dTIME_12SEC               120  /* Preload value for 12  sec Pause */
    #define PR_dTIME_12SEC5              125  /* Preload value for 12.5sec Pause */
    #define PR_dTIME_14SEC               140
    #define PR_dTIME_15SEC               150  /* Preload value for 15  sec delay */
    #define PR_dTIME_16SEC               160  /* Preload value for 16  sec delay */
    #define PR_dTIME_18SEC               180  /* Preload value for 16  sec delay */
    #define PR_dTIME_30SEC               300  /* Preload value for 30  sec delay */
    #define PR_dTIME_20SEC               200  /* Preload value for 30  sec delay */
    #define PR_dTIME_25SEC               250  /* Preload value for 25  sec delay */
    #define PR_dTIME_40SEC               400
    #define PR_dTIME_45SEC               450
    #define PR_dTIME_1MIN                600
        
    void SYSTEM_TIC_ini();
    void SYSTEM_TIC_run();

    void SET_master10msTic();

    uint8_t GET_Sw10msTIC();
    uint8_t GET_Sw100msTIC();
    uint8_t GET_Sw200msTIC();
    uint8_t GET_Sw500msTIC();
    uint8_t GET_Sw1sTIC();

    uint8_t GET_system_init_done(); //< if return 1 the system has been init, all values are good.

#ifdef	__cplusplus
}
#endif

#endif	/* SYSTEM_TIC_H */

