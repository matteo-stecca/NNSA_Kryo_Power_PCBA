#include "mcc_generated_files/mcc.h"
#include "model_config.h"
#include "machine_status.h"
#include "external_ntc_table.h"
#include "milk_fnct_V2.h"
#include "flowmeter_mng.h"
#include "steamer_mng.h"
#include "pump_mng.h"
#include "system_tic.h"
#include "thermoblock_table.h"
#include "steamer_table.h"
#include "Input_filtering.h"
#include "triac_mng.h"
#include "thermoblock_mng.h"
#include "coffee_fnct.h"
#include "Debug.h"
#include "statistical_mng.h"
#include "CLEAN_led_mng.h"
#include "steamer_sustainer.h"
#include "eeprom_mng.h"
#include "led_cfg.h"
#include "Descale_fnct.h"
#include "freeze_heaters_fnct.h"
#include "mls_manager.h"
#include "click_clack_sound_mng.h"
#include "ifd_hygiene_maintenance.h"

//Private variables - ONLY FOR THIS FUNCTION ------------------------------
static uint8_t milk_sequence;
static uint8_t milk_preheat_sequence;
static uint8_t milk_dispense_sequence;
static uint8_t milk_switch_sequence;
static uint8_t milk_cooling_sequence;
static uint8_t cool_down;
static uint8_t error_phase;
static uint8_t prg_exit_status;
static uint8_t milk_prg_phase;
static uint8_t milk_beverage_prg_enable;
static uint8_t wait_phase_sequence;
static uint8_t priming_sequence;
static uint8_t clean_before_ok;
static uint8_t coffee_for_milk_seq;
static uint8_t unload_sequence;

bit set_clean_led_on;

//Global Variables -------------------------------------------------------------
s_milk_parameters MilkParamters;
//-----------------------------------------------------------------------------

#define MAX_NEGATIVE_DER_ALLOWED -8

void milk_visual();

/*
 * Reset paraemtri funzione
 */
void MILK_fnct_ini()
{
    milk_sequence = 0;
    milk_preheat_sequence = 0;
    milk_dispense_sequence = 0;
    milk_switch_sequence = 0;
    milk_cooling_sequence = 0;
    cool_down = 0;
    error_phase = 0;
    milk_prg_phase = 0;
    milk_beverage_prg_enable = 0;
    priming_sequence = 0;
    prg_exit_status = PRG_EXIT_STATUS_OK;
    coffee_for_milk_seq = 0;
    unload_sequence = 0;
}

/*
 * Stato avanzamento funzione
 */
uint8_t MILK_get_status()
{
    return (milk_sequence);
}

/**
 * uint8_t recovery_alm ();
 * @return recovery done or not
 */
uint8_t recovery_alm ();
typedef enum
{
    RECOVERY_DONE = 1,
    RECOVERY_ONGOING,
    RECOVERY_ERROR,

    RECOVERY_LAST,
}e_recovery_alm;

/**
 *  uint8_t fnct_milk_preheat_steamer ()
 * @return
 */
uint8_t fnct_milk_preheat_steamer ();
typedef enum
{
    MILK_PREHEAT_DONE = 1,
    MILK_PREHEAT_ONGOING,

    MILK_PREHEAT_LAST,
}e_fnct_milk_preheat;

/**
 *  uint8_t fnct_milk_priming(uint8_t priming_time);
 * @param priming_time
 * @return
 */
uint8_t fnct_milk_priming(uint8_t priming_time);
typedef enum
{
    MILK_PRIMING_DONE = 1,
    MILK_PRIMING_ONGOING,

    MILK_PRIMING_LAST,
}e_fnct_milk_priming;

/**
 * uint8_t fnct_milk_dispense_milk(uint16_t milk_time);
 * @param milk_time
 * @return
 */
uint8_t fnct_milk_dispense(uint16_t milk_time, bool rqst_hot_milk, uint16_t ifd_prg_time);
typedef enum
{
    MILK_DISP_MILK_DONE = 1,
    MILK_DISP_MILK_ONGOING,
    MILK_DISP_MILK_END_PRG,
    MILK_DISP_MILK_ERROR,

    MILK_DISP_MILK_LAST,
}e_fnct_milk_disp_milk;

/**
 *
 * @param switch_time
 * @return
 */
uint8_t fnct_milk_switch(uint8_t switch_time);
typedef enum
{
    MILK_SWITCH_DONE = 1,
    MILK_SWITCH_ONGOING,

    MILK_SWITCH_LAST,
}e_fnct_milk_swtich;


/**
 * uint8_t fnct_milk_cooling ();
 * @return
 */
uint8_t fnct_milk_cooling ();
typedef enum
{
    MILK_COOLING_DONE = 1,
    MILK_COOLING_ONGOING,
    MILK_COOLING_ERROR,

    MILK_COOLING_LAST,
}e_fnct_milk_cooling;

/**
 *  uint8_t fnct_milk_coffee_disp(uint16_t wat_for_coffee);
 * @param wat_for_coffee
 * @return
 */
uint8_t fnct_milk_coffee_disp(uint16_t wat_for_coffee);
typedef enum
{
    WAT_FOR_COFFEE_DONE = 1,
    WAT_FOR_COFFEE_ONGOING,
    WAT_FOR_COFFEE_PRG_DONE,
    WAT_FOR_COFFEE_ERROR,

    WAT_FOR_COFFEE_LAST,
}e_fnct_wat_for_coffee;

/**
 * uint8_t fnct_forced_cooling ();
 * @return
 */
uint8_t fnct_forced_cooling ();
typedef enum
{
    COOLING_DONE = 1,
    COOLING_ONGOING,

    COOLING_LAST,
}e_fnct_forced_cooling;


/**
 * uint8_t fnct_show_error();
 * @return
 */
uint8_t fnct_show_error();
typedef enum
{
    SHOW_ERROR_DONE = 1,
    SHOW_ERROR_ONGOING,

    SHOW_ERROR_LAST,
}e_fnct_show_error;


/**
 * uint8_t fnct_wait_phase_check(uint16_t max_wait_time, uint8_t bev_id);
 * @param max_wait_time
 * @param bev_id
 * @return
 */
uint8_t fnct_wait_phase_check(uint16_t max_wait_time, uint8_t bev_id);
typedef enum
{
    WAIT_TIME_WAIT = 0,
    WAIT_TIME_EXPIRED,
    WAIT_TIME_GO_NEXT_STEP,

    WAIT_TIME_LAST,
}e_fnct_wait_phase;

/**
 * uint8_t fnct_milk_show_ok ();
 * @return
 */
uint8_t fnct_milk_show_ok ();
typedef enum
{
    SHOW_OK_ONGOING = 0,
    SHOW_OK_CLEAN_VIS,
    SHOW_OK_DONE,

    SHOW_OK_LAST,

}e_fnct_show_ok;

/**
 * In caso di blocco erogazioni lato ifd per sopraggiunta deca, la macchina
 * esegue viualizzazione NO GO
 * @return
 */
uint8_t fnct_milk_show_desc_block();
typedef enum
{
    SHOW_DESC_BLOCK_ONGOING = 0,
    SHOW_DESC_BLOCK_DONE,

    SHOW_DESC_BLOCK_LAST,
}e_show_desc_block;

/*******************************************************************************
  *                          THIS IS THE CORE
  ******************************************************************************/
void MILK_fnct(void)
{
    #define RQST_FOAM       0
    #define RQST_HOT_MILK   1

    #define FREEZE_TIME     300  //30s
    #define SUSTAIN_TIME    1200 //120s

    uint8_t milk_dispense_get_status;
    uint8_t fnct_return;
    uint8_t get_alm_status;
    
    
    static uint16_t tmp_ifd_water_pulse_cnt;
    static uint16_t tmp_coffee_water_pulse_cnt;
    static uint16_t tmp_ifd_foam_pulse_cnt;
    static uint16_t tmp_ifd_milk_pulse_cnt;
    static uint16_t max_prg_milk_time;
    static uint16_t ifd_remaining_time;
    
    static uint8_t fl_enable_increase_hygiene_cnt;
    

/******************************************************************************
 * Contatori relativi all'uso delle EV venturi FOAM/HOT MILK
 *****************************************************************************/

    static uint8_t bev_prg_step;
    static bool fl_clean_rqst;

    THRMBLK_run(DISABLE,0);
    STEAMER_run (STEAMER_DISABLE,0);
    
    //check per richiesta progammazione bevanda - la programmazione delle bevande IFD non è consentita
    if(0)//(PRG_HOT_FOAM_KEY)
    {
        STATISTICS_rq_prog_bev_qty();
        milk_beverage_prg_enable = 1;
        prg_exit_status = PRG_EXIT_STATUS_OK;
    }

    /**
    *Definizioni degli step di programmazione disponibili per ogni bevanda IFD
    **/
    if      (MilkParamters.bev_id == BEV_CAPPUCCINO)  bev_prg_step = 2;
    else if (MilkParamters.bev_id == BEV_HOT_FOAM)    bev_prg_step = 1;
    else;

    //è stato aspirato latte dalla caraffa, richiedo il clean a fine erogazione
    if (milk_sequence >= MILK_PRIMING && milk_sequence < MILK_SHOW_DESCALE_BLOCK)
        fl_clean_rqst = 1;

    if((MilkParamters.ifd_mode == IFD_MODE_STRAIGHT && milk_sequence <= MILK_PRIMING) || (MilkParamters.ifd_mode == IFD_MODE_REVERSE && milk_sequence <= MILK_PRIMING_2))
        MLS_adc_force_update();

    switch (MilkParamters.ifd_mode)
    {
        case IFD_MODE_STRAIGHT: //milk first ingredient
            switch (milk_sequence)
            {
                case MILK_CHECK_FOR_ALM:

                    #ifdef DESCALE_BLOCK_MODE_ON
                        //check for DESCALE IFD BLOCK alarm
                        if((DESCALE_get_alm() & MASK_DESCALE_BLOCK_IFD) >> 3)
                        {
                            milk_sequence = MILK_SHOW_DESCALE_BLOCK;
                        }
                        else
                        {
                            //premuto un qualsiasi tasto
                            if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                                milk_sequence = MILK_PREPARE_TO_EXIT;

                            tmp_ifd_water_pulse_cnt = 0;
                            tmp_ifd_foam_pulse_cnt = 0;
                            tmp_ifd_milk_pulse_cnt = 0;
                            tmp_coffee_water_pulse_cnt = 0;

                            //massima durata bevande IFD, in qualsiasi caso
                            ifd_remaining_time = PR_dTIME_1MIN;

                            if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR || STEAMER_get_safety_valve_alm() == SFTY_VALVE_ALM)
                                milk_sequence = MILK_RECOVERY_ALM;
                            else
                            {
                                if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                                    CLICK_CLACK_SOUND_rq_exec();                            

                                milk_sequence = MILK_PREHEAT_STEAMER;
                            }
                        }
                    #else
                        //premuto un qualsiasi tasto
                        if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                            milk_sequence = MILK_PREPARE_TO_EXIT;

                        tmp_ifd_water_pulse_cnt = 0;
                        tmp_ifd_foam_pulse_cnt = 0;
                        tmp_ifd_milk_pulse_cnt = 0;
                        tmp_coffee_water_pulse_cnt = 0;

                        //massima durata bevande IFD, in qualsiasi caso
                        ifd_remaining_time = PR_dTIME_1MIN;

                        if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR || STEAMER_get_safety_valve_alm() == SFTY_VALVE_ALM)
                            milk_sequence = MILK_RECOVERY_ALM;
                        else
                        {
                            if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                                CLICK_CLACK_SOUND_rq_exec();                            
                            
                            milk_sequence = MILK_PREHEAT_STEAMER;
                        }
                    #endif
                break;

                case MILK_RECOVERY_ALM:
                    //premuto un qualsiasi tasto
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;

                    get_alm_status = recovery_alm();

                    if (get_alm_status == RECOVERY_DONE)
                    {
                        if (MilkParamters.bev_id == BEV_CAPPUCCINO)
                            milk_sequence = MILK_PREHEAT_STEAMER_2;
                        else
                        {
                            milk_sequence = MILK_PREHEAT_STEAMER;
                        }
                    }
                    else
                    {
                        if(get_alm_status == RECOVERY_ERROR)
                            milk_sequence = MILK_SHOW_ERROR;
                    }

                break;

                case MILK_PREHEAT_STEAMER:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_preheat_steamer() == MILK_PREHEAT_DONE)
                        milk_sequence = MILK_PRIMING;
                break;

                case MILK_PRIMING:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if(fnct_milk_priming(PR_dTIME_1_5SEC) == MILK_PRIMING_DONE)
                    {
                        //devo erogare parte solo latte caldo?
                        if (MilkParamters.ifd_milk_time != 0)
                            milk_sequence = MILK_DISPENSE_MILK;
                        //non devo erogare parte solo latte caldo - niente switch
                        else
                            milk_sequence = MILK_DISPENSE_FOAM;
                    }
                break;

                case MILK_DISPENSE_MILK:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    set_clean_led_on = 1;
                    fl_enable_increase_hygiene_cnt = 1;
                    
                    if (FLOWMETER_get_pulse() == 1)
                    {
                        tmp_ifd_milk_pulse_cnt += 1;
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    //ci sono due parti latte da programmare
                    if (bev_prg_step == 3)
                        max_prg_milk_time = IFD_MAX_PRG_TIME_SHORT; 
                    else
                        max_prg_milk_time = IFD_MAX_PRG_TIME;

                    if (GET_Sw100msTIC() && ifd_remaining_time != 0)
                        ifd_remaining_time --;

                    milk_dispense_get_status = fnct_milk_dispense(MilkParamters.ifd_milk_time,RQST_HOT_MILK,max_prg_milk_time);

                    if (milk_dispense_get_status == MILK_DISP_MILK_DONE)
                        milk_sequence = MILK_SWITCH;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_END_PRG)
                        milk_sequence = MILK_PROG_WAIT_PHASE1;
                    else;
                break;

                //fase di attesa dopo la programmazione del primo ingrediente
                case MILK_PROG_WAIT_PHASE1:
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    //STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C);
                    STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C);
                    PUMP_ini();

                    if (GET_ext_sw_combo() != IFD_CARAFE)
                    {
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                        prg_exit_status = PRG_EXIT_STATUS_KO;
                    }

                    //la bevanda è composta da un solo ingrediente?
                    if (bev_prg_step == 1)
                    {
                        milk_sequence = MILK_SHOW_PROG_OK;
                    }
                    else
                    {
                        fnct_return = fnct_wait_phase_check(300,MilkParamters.bev_id);

                        if (fnct_return == WAIT_TIME_EXPIRED)
                        {
                            milk_sequence = MILK_PREPARE_TO_EXIT;
                            prg_exit_status = PRG_EXIT_STATUS_KO;
                        }
                        else if (fnct_return == WAIT_TIME_GO_NEXT_STEP)
                        {
                            if(bev_prg_step == 3)
                                milk_sequence = MILK_PREHEAT_STEAMER_2;
                            else
                                milk_sequence = MILK_COFFEE_DISP;
                        }
                        else;
                    }
                break;

                case MILK_SWITCH:
                    if (MilkParamters.switch_enable == IFD_SWITCH_ENABLE)
                    {
                        if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                            milk_sequence = MILK_FORCE_COOLING;

                        if (FLOWMETER_get_pulse() == 1)
                        {
                            tmp_ifd_water_pulse_cnt += 1;
                        }

                        if (fnct_milk_switch(15) == MILK_SWITCH_DONE)
                            milk_sequence = MILK_DISPENSE_FOAM;
                    }
                    else
                        milk_sequence = MILK_DISPENSE_FOAM;
                break;

                case MILK_PREHEAT_STEAMER_2:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_preheat_steamer() == MILK_PREHEAT_DONE)
                        milk_sequence = MILK_PRIMING_2;
                break;

                case MILK_PRIMING_2:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_priming(PR_dTIME_1_5SEC) == MILK_PRIMING_DONE)
                        milk_sequence = MILK_DISPENSE_FOAM;
                break;

                case MILK_DISPENSE_FOAM:
                                        
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    set_clean_led_on = 1;
                    fl_enable_increase_hygiene_cnt = 1;
                    
                    if(FLOWMETER_get_pulse()== 1)
                    {
                        tmp_ifd_foam_pulse_cnt += 1;
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    //ci sono due parti latte da programmare - questa è la seconda
                    if (bev_prg_step == 3)
                        max_prg_milk_time = ifd_remaining_time;
                    else
                        max_prg_milk_time = IFD_MAX_PRG_TIME; 

                    milk_dispense_get_status = fnct_milk_dispense(MilkParamters.ifd_foam_time,RQST_FOAM,max_prg_milk_time);

                    if (milk_dispense_get_status == MILK_DISP_MILK_DONE)
                        milk_sequence = MILK_COOLING;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_END_PRG)
                        milk_sequence = MILK_PROG_WAIT_PHASE2;
                    else;
                break;

                //fase di attesa dopo la programmazione del secondo ingrediente
                case MILK_PROG_WAIT_PHASE2:
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    THRMBLK_run(KEEP_RTU, model_cfg.thrblk_rtu_sp);
                    PUMP_ini();

                    if (GET_ext_sw_combo() != IFD_CARAFE)
                    {
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                        prg_exit_status = PRG_EXIT_STATUS_KO;
                    }

                    //3 step, ultimo prevede programmazione caffè
                    if(bev_prg_step == 3 || bev_prg_step == 2)
                    {
                        fnct_return = fnct_wait_phase_check(300,MilkParamters.bev_id);

                        if (fnct_return == WAIT_TIME_EXPIRED)
                        {
                            milk_sequence = MILK_PREPARE_TO_EXIT;
                            prg_exit_status = PRG_EXIT_STATUS_KO;
                        }
                        else if (fnct_return == WAIT_TIME_GO_NEXT_STEP)
                            milk_sequence = MILK_COFFEE_DISP;
                        else;
                    }
                    else
                    {
                        milk_sequence = MILK_SHOW_PROG_OK;
                    }
                break;

                case MILK_COOLING:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if(FLOWMETER_get_pulse()== 1)
                    {
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    if (fnct_milk_cooling()== MILK_COOLING_DONE)
                        milk_sequence = MILK_COFFEE_DISP;
                    break;

                case MILK_COFFEE_DISP:
                    if (TRN_ALL_KEYS != 0)
                        milk_sequence = MILK_COFFEE_STOP;

                    tmp_coffee_water_pulse_cnt = FLOWMETER_get_last_bev_pulses();
                    fnct_return = fnct_milk_coffee_disp(MilkParamters.ifd_wat_qty);

                    if(fnct_return == WAT_FOR_COFFEE_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    else if (fnct_return == WAT_FOR_COFFEE_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (fnct_return == WAT_FOR_COFFEE_PRG_DONE)
                        milk_sequence = MILK_SHOW_PROG_OK;
                    else;
                break;

                case MILK_FORCE_COOLING:
                    prg_exit_status = PRG_EXIT_STATUS_KO;
                    
                    if (ADC_GetFilteredValue(STEAMER) >= TEMP_105C)
                    {
                    if (fnct_forced_cooling() == COOLING_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    }
                    else
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                //qua ci arrivi se qualcuno ha stoppato la funzione mentra stavo erogando caffè
                case MILK_COFFEE_STOP:
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_SHOW_ERROR:
                    PUMP_ini();
                    prg_exit_status = PRG_EXIT_STATUS_KO;

                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);

                    if(fnct_show_error() == SHOW_ERROR_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_SHOW_PROG_OK:
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);

                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);

                    fnct_return = fnct_milk_show_ok();

                    if (fnct_return == SHOW_OK_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_SHOW_DESCALE_BLOCK:
                    fnct_return = fnct_milk_show_desc_block();

                    if (fnct_return == SHOW_DESC_BLOCK_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    break;

                case MILK_PREPARE_TO_EXIT:
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);
                    STEAMER_sustain_cfg(FREEZE_TIME,SUSTAIN_TIME);
                    FREEZE_heater_fnct_set_time(25);//(30);
                    
                    if (set_clean_led_on == 1)
                    {
                        set_clean_led_on = 0;
                        CLEAN_led_on_rqst();
                        CLEAN_set_led_phase(CLEAN_LED_RQST_EXEC_RINSE);
                    }    

                    STATISTICS_ifd_wat_pulses_buff(tmp_ifd_water_pulse_cnt);
                    STATISTICS_cof_wat_pulses_buff(tmp_coffee_water_pulse_cnt);
                    
                    if (fl_enable_increase_hygiene_cnt == 1)
                    {
                        fl_enable_increase_hygiene_cnt = 0;
                        INCREASE_hygiene_counter();
                    }
                    
                    milk_sequence = MILK_COMPLETE;
                break;

                case MILK_COMPLETE:
                    MILK_fnct_ini();
                break;

                default:
                    milk_sequence = MILK_PREPARE_TO_EXIT;
                break;
            }
        break;
//------------------------------------------------------------------------------
//********************* MONDO DELLE BEVANDE ROVESCE ****************************
//------------------------------------------------------------------------------
        case IFD_MODE_REVERSE: //coffee first ingredient
            switch (milk_sequence)
            {
                case MILK_CHECK_FOR_ALM:

                    #ifdef DESCALE_BLOCK_MODE_ON
                        //check for DESCALE IFD BLOCK alarm
                        if((DESCALE_get_alm() & MASK_DESCALE_BLOCK_IFD) >> 3)
                        {
                            milk_sequence = MILK_SHOW_DESCALE_BLOCK;
                        }
                        else
                        {
                            //premuto un qualsiasi tasto
                            if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                                milk_sequence = MILK_PREPARE_TO_EXIT;

                            tmp_ifd_water_pulse_cnt = 0;
                            tmp_coffee_water_pulse_cnt = 0;
                            tmp_ifd_foam_pulse_cnt = 0;
                            tmp_ifd_milk_pulse_cnt = 0;

                            //massima durata bevande IFD, in qualsiasi caso
                            ifd_remaining_time = PR_dTIME_1MIN;

                            if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR || STEAMER_get_safety_valve_alm() == SFTY_VALVE_ALM)
                                milk_sequence = MILK_RECOVERY_ALM;
                            else
                            {
                                if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                                    CLICK_CLACK_SOUND_rq_exec();
                                
                                milk_sequence = MILK_COFFEE_DISP;
                            }
                        }
                    #else
                        //premuto un qualsiasi tasto
                        if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                            milk_sequence = MILK_PREPARE_TO_EXIT;

                        tmp_ifd_water_pulse_cnt = 0;
                        tmp_ifd_foam_pulse_cnt = 0;
                        tmp_ifd_milk_pulse_cnt = 0;
                        tmp_coffee_water_pulse_cnt = 0;

                        //massima durata bevande IFD, in qualsiasi caso
                        ifd_remaining_time = PR_dTIME_1MIN;

                        if ( FLOWMETER_alarm_status() != FLUX_NO_ERROR || STEAMER_get_safety_valve_alm() == SFTY_VALVE_ALM)
                            milk_sequence = MILK_RECOVERY_ALM;
                        else
                        {
                            if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                                CLICK_CLACK_SOUND_rq_exec();
                            
                            milk_sequence = MILK_COFFEE_DISP;
                        }
                    #endif
                break;

                case MILK_RECOVERY_ALM:
                    //premuto un qualsiasi tasto
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;

                    get_alm_status = recovery_alm();

                    if (get_alm_status == RECOVERY_DONE)
                        milk_sequence = MILK_COFFEE_DISP; //MILK_PREHEAT_STEAMER;
                    else
                    {
                        if(get_alm_status == RECOVERY_ERROR)
                            milk_sequence = MILK_SHOW_ERROR;
                    }
                break;

                case MILK_COFFEE_DISP:
                    if (TRN_ALL_KEYS != 0)
                    {
                        milk_sequence = MILK_COFFEE_STOP;
                    
                        //check se pompa on o off. Click di conferma deselezione solo se pompa è OFF
                        if ( ((TRIAC_get_current_status() & 00000100) >> 2) == 0)
                        {
                            if (CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                                CLICK_CLACK_SOUND_rq_exec();
                        }
                    }

                    tmp_coffee_water_pulse_cnt = FLOWMETER_get_last_bev_pulses();

                    fnct_return = fnct_milk_coffee_disp(MilkParamters.ifd_wat_qty);

                    if(fnct_return == WAT_FOR_COFFEE_DONE)
                        milk_sequence = MILK_PREHEAT_STEAMER;
                    else if (fnct_return == WAT_FOR_COFFEE_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (fnct_return == WAT_FOR_COFFEE_PRG_DONE)
                        milk_sequence = MILK_PROG_WAIT_PHASE1;
                    else;
                break;

                //fase di attesa dopo la programmazione del primo ingrediente
                case MILK_PROG_WAIT_PHASE1:
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    //STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C);
                    STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C);

                    PUMP_ini();

                    if (GET_ext_sw_combo() != IFD_CARAFE)
                    {
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                        prg_exit_status = PRG_EXIT_STATUS_KO;
                    }
                    
                    fnct_return = fnct_wait_phase_check(300,MilkParamters.bev_id);

                    if (fnct_return == WAIT_TIME_EXPIRED)
                    {
                        prg_exit_status = PRG_EXIT_STATUS_KO;
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    }
                    else if (fnct_return == WAIT_TIME_GO_NEXT_STEP)
                    {
                        if( (bev_prg_step == 3) || (bev_prg_step == 2 && MilkParamters.bev_id == BEV_FLAT_WHITE))
                            milk_sequence = MILK_PREHEAT_STEAMER;
                        else
                            milk_sequence = MILK_PREHEAT_STEAMER_2;
                    }
                    else;
                break;
                
                case MILK_PREHEAT_STEAMER:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_preheat_steamer() == MILK_PREHEAT_DONE)
                        milk_sequence = MILK_PRIMING;
                break;

                case MILK_PRIMING:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_priming(PR_dTIME_1_5SEC) == MILK_PRIMING_DONE)
                    {
                        //devo erogare parte solo latte caldo?
                        if (MilkParamters.ifd_milk_time != 0)
                            milk_sequence = MILK_DISPENSE_MILK;
                        //non devo erogare parte solo latte caldo - niente switch
                        else
                            milk_sequence = MILK_DISPENSE_FOAM;
                    }
                break;

                case MILK_DISPENSE_MILK:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    set_clean_led_on = 1;
                    
                    if(FLOWMETER_get_pulse() == 1)
                    {
                        tmp_ifd_milk_pulse_cnt +=1 ;
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    //ci sono due parti latte da programmare
                    if (bev_prg_step == 3)
                        max_prg_milk_time = IFD_MAX_PRG_TIME_SHORT; //40s
                    else
                        max_prg_milk_time = IFD_MAX_PRG_TIME; //55s

                    if (GET_Sw100msTIC() && ifd_remaining_time != 0)
                        ifd_remaining_time --;

                    milk_dispense_get_status = fnct_milk_dispense(MilkParamters.ifd_milk_time,RQST_HOT_MILK,max_prg_milk_time);

                    if (milk_dispense_get_status == MILK_DISP_MILK_DONE)
                        milk_sequence = MILK_SWITCH;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_END_PRG)
                        milk_sequence = MILK_PROG_WAIT_PHASE2;
                    else;
                break;

                //fase di attesa dopo la programmazione del secondo ingrediente
                case MILK_PROG_WAIT_PHASE2:
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    //STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C);
                    STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C);
                    PUMP_ini();

                    if (GET_ext_sw_combo() != IFD_CARAFE)
                    {
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                        prg_exit_status = PRG_EXIT_STATUS_KO;
                    }

                    fnct_return = fnct_wait_phase_check(300,MilkParamters.bev_id);

                    //3 step, ultimo prevede programmazione caffè
                    if(bev_prg_step == 3)
                    {
                        fnct_return = fnct_wait_phase_check(300,MilkParamters.bev_id);

                        if (fnct_return == WAIT_TIME_EXPIRED)
                        {
                            milk_sequence = MILK_PREPARE_TO_EXIT;
                            prg_exit_status = PRG_EXIT_STATUS_KO;
                        }
                        else if (fnct_return == WAIT_TIME_GO_NEXT_STEP)
                            milk_sequence = MILK_PREHEAT_STEAMER_2;
                        else;
                    }
                    else
                    {
                        milk_sequence = MILK_SHOW_PROG_OK;
                    }
                break;

                case MILK_SWITCH:
                    if (MilkParamters.switch_enable == IFD_SWITCH_ENABLE)
                    {
                        if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                            milk_sequence = MILK_FORCE_COOLING;

                        if (FLOWMETER_get_pulse() == 1)
                        {
                            tmp_ifd_water_pulse_cnt += 1;
                        }

                        if (fnct_milk_switch(15) == MILK_SWITCH_DONE)
                            milk_sequence = MILK_DISPENSE_FOAM;
                    }
                    else
                        milk_sequence = MILK_DISPENSE_FOAM;
                break;

                case MILK_PREHEAT_STEAMER_2:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_preheat_steamer() == MILK_PREHEAT_DONE)
                        milk_sequence = MILK_PRIMING_2;
                break;

                case MILK_PRIMING_2:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if (fnct_milk_priming(PR_dTIME_1_5SEC) == MILK_PRIMING_DONE)
                        milk_sequence = MILK_DISPENSE_FOAM;
                break;

                case MILK_DISPENSE_FOAM:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    set_clean_led_on = 1;
                    
                    if(FLOWMETER_get_pulse() == 1)
                    {
                        tmp_ifd_foam_pulse_cnt += 1;
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    //ci sono due parti latte da programmare
                    if (bev_prg_step == 3)
                        max_prg_milk_time = ifd_remaining_time;
                    else
                        max_prg_milk_time = IFD_MAX_PRG_TIME; //55s

                    milk_dispense_get_status = fnct_milk_dispense(MilkParamters.ifd_foam_time,RQST_FOAM,max_prg_milk_time);

                    if (milk_dispense_get_status == MILK_DISP_MILK_DONE)
                        milk_sequence = MILK_COOLING;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_ERROR)
                        milk_sequence = MILK_SHOW_ERROR;
                    else if (milk_dispense_get_status == MILK_DISP_MILK_END_PRG)
                        milk_sequence = MILK_SHOW_PROG_OK;
                    else;
                break;

                case MILK_COOLING:
                    if (TRN_ALL_KEYS != 0 || GET_ext_sw_combo() != IFD_CARAFE)
                        milk_sequence = MILK_FORCE_COOLING;

                    if(FLOWMETER_get_pulse() == 1)
                    {
                        tmp_ifd_water_pulse_cnt += 1;
                    }

                    if (fnct_milk_cooling()== MILK_COOLING_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_FORCE_COOLING:
                    prg_exit_status = PRG_EXIT_STATUS_KO;
                    
                    if (ADC_GetFilteredValue(STEAMER) >= TEMP_105C)
                    {
                    if (fnct_forced_cooling() == COOLING_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    }
                    else
                        milk_sequence = MILK_PREPARE_TO_EXIT;                    
                break;

                case MILK_COFFEE_STOP:
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_SHOW_ERROR:
                    PUMP_ini();
                    prg_exit_status = PRG_EXIT_STATUS_KO;

                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);

                    if(fnct_show_error() == SHOW_ERROR_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                break;

                case MILK_SHOW_PROG_OK:
                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);

                    fnct_return = fnct_milk_show_ok();

                    if (fnct_return == SHOW_OK_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    break;

                case MILK_SHOW_DESCALE_BLOCK:
                    fnct_return = fnct_milk_show_desc_block();

                    if (fnct_return == SHOW_DESC_BLOCK_DONE)
                        milk_sequence = MILK_PREPARE_TO_EXIT;
                    break;

                case MILK_PREPARE_TO_EXIT:
                    PUMP_ini();
                    STEAMER_run(STEAMER_DISABLE,0);
                    THRMBLK_run(DISABLE,0);
                    STEAMER_sustain_cfg(FREEZE_TIME,SUSTAIN_TIME);
                    
                    if (set_clean_led_on == 1)
                    {
                        set_clean_led_on = 0;
                        CLEAN_led_on_rqst();
                        CLEAN_set_led_phase(CLEAN_LED_RQST_EXEC_RINSE);
                    }  
                    
                    FREEZE_heater_fnct_set_time(25);//(30);
                    STATISTICS_ifd_wat_pulses_buff(tmp_ifd_water_pulse_cnt);
                    STATISTICS_cof_wat_pulses_buff(tmp_coffee_water_pulse_cnt);

                    milk_sequence = MILK_COMPLETE;
                break;

                case MILK_COMPLETE:
                    MILK_fnct_ini();
                break;

                default:
                    milk_sequence = MILK_PREPARE_TO_EXIT;
                    break;
            }
        break;

        default:
            break;
    }
    milk_visual();
}


//------------- LOCAL FUNCTION -------------------------------------------------
/**
 * Function for the empty circuit recovery
 * @return
 */
uint8_t recovery_alm ()
{
    #define WAT_QTY_FOR_RECOVERY 30//10

    uint8_t status;

    STEAMER_run(DISABLE,0);
    PUMP_recovery_empty_circuit(WAT_QTY_FOR_RECOVERY);

    if (PUMP_get_status() == RECOVERY_COMPLETE)
    {
        STEAMER_rst_safety_valve_alm();
        status = RECOVERY_DONE;
        PUMP_ini();
    }
    else if (PUMP_get_status() == RECOVERY_END_WITH_ERROR)
    {
        PUMP_ini();
        status = RECOVERY_ERROR;
    }
    else
        status = RECOVERY_ONGOING;

    return (status);
}

/**
 * uint8_t fnct_milk_preheat_steamer ()
 * @return
 */
uint8_t fnct_milk_preheat_steamer ()
{
    #define MILK_PREHEAT_INIT       0
    #define MILK_PREHEAT_SET_TIME   1
    #define MILK_PREHEAT_EXEC_TIME  2
    #define MILK_PREHEAT_COMPLETE   3
    #define MILK_PREHEAT_END        4

    static uint8_t steamer_preheat_time;
    static uint8_t trigger_ifd_der_value;
    static uint8_t wait_timer;

    uint8_t preheat_status;

    uint16_t ifd_tco_temp_stima;

    switch (milk_preheat_sequence)
    {
        case MILK_PREHEAT_INIT:
            preheat_status = MILK_PREHEAT_ONGOING;

            if(STEAMER_heat_up_der_max() > 30)
                steamer_preheat_time = 0;//PR_dTIME_1SEC; //PR_dTIME_3SEC;
            else
                steamer_preheat_time = 0;//PR_dTIME_2SEC; //PR_dTIME_4SEC;

            trigger_ifd_der_value = 0;
            wait_timer = 0;
            milk_preheat_sequence = MILK_PREHEAT_SET_TIME;
        break;

        case MILK_PREHEAT_SET_TIME:
            preheat_status = MILK_PREHEAT_ONGOING;

            ///Steamer temperature below set point - predictive control ongoing
            //if (ADC_GetFilteredValue(STEAMER) < TEMP_140C)
            if (ADC_GetFilteredValue(STEAMER) < TEMP_120C)
            {
                if (ADC_GetFilteredDer(STEAMER_DER) >= 0)
                    ifd_tco_temp_stima = (ADC_GetFilteredValue(STEAMER) + (ADC_GetFilteredDer(STEAMER_DER)* 7));
                else
                    ifd_tco_temp_stima = ADC_GetFilteredValue(STEAMER);

                //condizione che identifica l'uscia da una fase di riscaldamento con molta energia accumulata sulla staamer
                //if (STEAMER_heat_up_der_max() > 30)
                if (STEAMER_heat_up_der_max() > 25)
                {
                    //if(ADC_GetFilteredValue(STEAMER) < TEMP_105C || (ifd_tco_temp_stima > TEMP_140C))
                    if(ADC_GetFilteredValue(STEAMER) < TEMP_105C || (ifd_tco_temp_stima > TEMP_120C))
                    {
                        //verifica tempo minimo di full power caldaia
                        if (GET_Sw100msTIC() && steamer_preheat_time != 0)
                            steamer_preheat_time --;

                        STEAMER_run(STEAMER_HARD_CRTL, TEMP_170C);
                    }
                    else
                    {
                        trigger_ifd_der_value = 5; //8; //10;
                        wait_timer = steamer_preheat_time;
                        milk_preheat_sequence = MILK_PREHEAT_EXEC_TIME;
                    }
                }
                //condizione che identifica l'uscia da una fase di riscaldamento con poca energia accumulata sulla staamer
                else
                {
                    //if(ADC_GetFilteredValue(STEAMER) < TEMP_110C || (ifd_tco_temp_stima > TEMP_140C))
                    if(ADC_GetFilteredValue(STEAMER) < TEMP_110C || (ifd_tco_temp_stima > TEMP_120C))
                    {
                        //verifica tempo minimo di full power caldaia
                        if (GET_Sw100msTIC() && steamer_preheat_time != 0)
                            steamer_preheat_time --;

                        STEAMER_run(STEAMER_HARD_CRTL, TEMP_170C);
                    }
                    else
                    {
                        trigger_ifd_der_value = 5; //10;//12;//8;
                        wait_timer = steamer_preheat_time;
                        milk_preheat_sequence = MILK_PREHEAT_EXEC_TIME;
                    }
                }
            }
            ///Steamer steady condition - time control
            else
            {
                //if (ADC_GetFilteredValue(STEAMER) < TEMP_150C)
                if (ADC_GetFilteredValue(STEAMER) < TEMP_130C)
                {
                    milk_preheat_sequence = MILK_PREHEAT_EXEC_TIME;
                    wait_timer  = PR_dTIME_1_5SEC; //PR_dTIME_3SEC;
                    trigger_ifd_der_value = 3; //5;
                }
                //else if (ADC_GetFilteredValue(STEAMER) >= TEMP_150C)
                else if (ADC_GetFilteredValue(STEAMER) >= TEMP_130C)
                {
                    milk_preheat_sequence = MILK_PREHEAT_EXEC_TIME;
                    wait_timer  = PR_dTIME_1_5SEC;
                    trigger_ifd_der_value = 3; //5;
                }
                ///safety condition
                else
                {
                    milk_preheat_sequence = MILK_PREHEAT_EXEC_TIME;
                    wait_timer  = PR_dTIME_1_5SEC;
                    trigger_ifd_der_value = 0;
                }
            }
        break;

        case MILK_PREHEAT_EXEC_TIME:
            preheat_status = MILK_PREHEAT_ONGOING;

            STEAMER_run(STEAMER_HARD_CRTL, TEMP_170C);

            if (wait_timer != 0 && GET_Sw100msTIC())
                wait_timer --;

            if ( ((wait_timer == 0) && (ADC_GetFilteredDer(STEAMER_DER) >= trigger_ifd_der_value) ) || ADC_GetFilteredValue(STEAMER) >= TEMP_170C )
            {
               milk_preheat_sequence = MILK_PREHEAT_COMPLETE;
               TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
        break;

        case MILK_PREHEAT_COMPLETE:
            preheat_status = MILK_PREHEAT_DONE;
            milk_preheat_sequence = MILK_PREHEAT_END;
            break;

        case MILK_PREHEAT_END:
            preheat_status = MILK_PREHEAT_ONGOING;
            milk_preheat_sequence = MILK_PREHEAT_INIT;
        break;

        default:
            milk_preheat_sequence = MILK_PREHEAT_INIT;
            preheat_status = MILK_PREHEAT_ONGOING;
        break;
    }

    return (preheat_status);

    #undef MILK_PREHEAT_INIT
    #undef MILK_PREHEAT_SET_TIME
    #undef MILK_PREHEAT_EXEC_TIME
    #undef MILK_PREHEAT_COMPLETE
    #undef MILK_PREHEAT_END
}

/*****************************************************************************
 *  uint8_t fnct_milk_priming()
 * @return
 *****************************************************************************/
uint8_t fnct_milk_priming(uint8_t priming_time)
{
    #define INIT     0
    #define EXEC     1
    #define COMPLETE 2
    #define END      3

    static uint8_t local_priming_time;
    uint8_t fnct_return;

    STEAMER_run(STEAMER_HARD_CRTL,TEMP_170C);
    PUMP_dispense(MODE_IFD_PRIMING, PUMP_FOREVER_PULSES);
    TRIAC_ev_combo_mode(EV_COMBO_NONE);

    switch (priming_sequence)
    {
        case INIT:
            local_priming_time = priming_time;
            priming_sequence = EXEC;
            fnct_return = MILK_PRIMING_ONGOING;
        break;

        case EXEC:
            if (local_priming_time != 0 && GET_Sw100msTIC())
                local_priming_time --;

            if (local_priming_time == 0)
                priming_sequence = COMPLETE;

            fnct_return = MILK_PRIMING_ONGOING;
        break;

        case COMPLETE:
            fnct_return = MILK_PRIMING_DONE;
            priming_sequence = END;
        break;

        case END:
            priming_sequence = INIT;
            fnct_return = MILK_PRIMING_ONGOING;
        break;

        default:
            priming_sequence = INIT;
            fnct_return = MILK_PRIMING_ONGOING;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef EXEC
    #undef COMPLETE
    #undef END
}

/******************************************************************************
 *  uint8_t fnct_milk_dispense(uint16_t milk_time, bool rqst_hot_milk, uint16_t ifd_prg_time)
 * @param milk_time
 * @return
 ******************************************************************************/
uint8_t fnct_milk_dispense(uint16_t milk_time, bool rqst_hot_milk, uint16_t ifd_prg_time)
{
    #define INIT            0
    #define EXEC            1
    #define END             2
    #define END_PRG         3
    #define END_WITH_ERROR  4
    #define RELOAD          5

    #define LOAD_HOT_MILK_PRESSURE_TIMER 0//15

    static uint16_t milk_disp_timer;
    static uint16_t milk_max_prg_time;
    static uint16_t timer_update_ifd_time_par;
    static uint8_t wait_for_pressure_time;

    uint8_t fnct_return;

    if (GET_Sw100msTIC())
    {
        if (milk_disp_timer != 0)        milk_disp_timer --;
        if (milk_max_prg_time != 0)      milk_max_prg_time --;
        if (wait_for_pressure_time != 0) wait_for_pressure_time --;
    }

    switch (milk_dispense_sequence)
    {
        case INIT:
            milk_disp_timer = ifd_prg_time; //milk_time;
            fnct_return = MILK_DISP_MILK_ONGOING;
            milk_dispense_sequence = EXEC;

            //max tempo programmazione latte per bevanda
            milk_max_prg_time = ifd_prg_time;

            wait_for_pressure_time = LOAD_HOT_MILK_PRESSURE_TIMER;
            timer_update_ifd_time_par = 0;
        break;

        case EXEC:
            fnct_return = MILK_DISP_MILK_ONGOING;

            //if (milk_disp_timer != 0 && MLS_get_status() != MILK_EMPTY)
            //if (milk_disp_timer != 0 && MLS_get_status() == MILK_FULL)
            if (MLS_get_status() == MILK_FULL)
            {
                PUMP_dispense(MODE_IFD_DISPENSING, PUMP_FOREVER_PULSES);
                TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);
            }
            else
            {
                milk_dispense_sequence = END;
            }

            //se è stato erogato latte per un tempo uguale al massimo tempo possibile per la funzione,
            //scatta immediatamente la funzione che blocca successice erogazioni IFD in attesa che 
            //la caraffa venga sconnessa dalla macchina
            if (milk_disp_timer == 0)
            {
                FORCE_hygiene_maintenance();
                milk_dispense_sequence = END_WITH_ERROR;
            }
            
            //if((ADC_GetFilteredDer(STEAMER_DER) <= MAX_NEGATIVE_DER_ALLOWED) && ADC_GetFilteredValue(STEAMER) < TEMP_145C) // IFD_BOOST
            if((ADC_GetFilteredDer(STEAMER_DER) <= MAX_NEGATIVE_DER_ALLOWED) && ADC_GetFilteredValue(STEAMER) < TEMP_135C) // IFD_BOOST
                STEAMER_run(STEAMER_HARD_CRTL,TEMP_170C);
            else
                STEAMER_run(STEAMER_DISP_CRTL,TEMP_170C);

            if (PUMP_get_status() == DISPENSE_ERROR || STEAMER_get_safety_valve_alm() == SFTY_VALVE_ALM)
                milk_dispense_sequence = END_WITH_ERROR;
        break;

        case END:
            fnct_return = MILK_DISP_MILK_DONE;
            milk_dispense_sequence = RELOAD;
        break;

        case END_PRG:
            fnct_return = MILK_DISP_MILK_END_PRG;
            milk_dispense_sequence = RELOAD;
        break;

        case END_WITH_ERROR:
            fnct_return = MILK_DISP_MILK_ERROR;
            milk_dispense_sequence = RELOAD;
        break;

        case RELOAD:
            fnct_return = MILK_DISP_MILK_ONGOING;
            milk_dispense_sequence = INIT;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef EXEC
    #undef END
    #undef END_WITH_ERROR
    #undef RELOAD
}

/**
 *  uint8_t fnct_milk_switch(uint8_t switch_time)
 * @param switch_time
 * @return
 */
uint8_t fnct_milk_switch(uint8_t switch_time)
{
    #define INIT     0
    #define EXEC     1
    #define COMPLETE 2
    #define RELOAD   3

    static uint8_t switch_timer;
    uint8_t fnct_return;

    switch(milk_switch_sequence)
    {
        case INIT:
            switch_timer = switch_time;
            milk_switch_sequence = EXEC;
            fnct_return = MILK_SWITCH_ONGOING;
        break;

        case EXEC:
            fnct_return = MILK_SWITCH_ONGOING;

            if (switch_timer != 0 && GET_Sw100msTIC())
                switch_timer --;

            if (switch_timer != 0)
            {
                if((ADC_GetFilteredDer(STEAMER_DER) <= MAX_NEGATIVE_DER_ALLOWED) && ADC_GetFilteredValue(STEAMER) < TEMP_145C)
                    STEAMER_run(STEAMER_HARD_CRTL,TEMP_180C);
                else
                    STEAMER_run(STEAMER_DISP_CRTL,TEMP_180C);
            }
            else
                milk_switch_sequence = COMPLETE;
        break;

        case COMPLETE:
            fnct_return = MILK_SWITCH_DONE;
            milk_switch_sequence = RELOAD;
        break;

        case RELOAD:
            fnct_return = MILK_SWITCH_DONE;
            milk_switch_sequence = INIT;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef EXEC
    #undef COMPLETE
    #undef RELOAD
}

/**
 *  uint8_t fnct_milk_cooling ()
 * @return
 */
uint8_t fnct_milk_cooling ()
{
    #define INIT                    0
    #define PUMP_ON_STEAMER_OFF     1
    #define PUMP_OFF_STEAMER_OFF    2
    #define WAIT_TIME               3
    #define COMPLETE                4
    #define RELOAD                  5

    static uint8_t phase_timer;
    uint8_t return_value;

    if (phase_timer != 0 && GET_Sw100msTIC())
        phase_timer --;

    STEAMER_run(STEAMER_DISABLE,0);

    switch (milk_cooling_sequence)
    {
        case INIT:
            return_value = MILK_COOLING_ONGOING;
            //phase_timer = PR_dTIME_1SEC;
            milk_cooling_sequence = PUMP_ON_STEAMER_OFF;
            break;

        case PUMP_ON_STEAMER_OFF:
            return_value = MILK_COOLING_ONGOING;

            //if (phase_timer != 0 && MLS_get_status() != MILK_EMPTY)
            if (MLS_get_status() != MILK_EMPTY)
            {
                PUMP_dispense(MODE_IFD_DISPENSING, PUMP_FOREVER_PULSES);
                TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);
            }
            else
            {
                //phase_timer = PR_dTIME_1SEC;
                milk_cooling_sequence = PUMP_OFF_STEAMER_OFF;
            }
            break;

        case PUMP_OFF_STEAMER_OFF:
            return_value = MILK_COOLING_ONGOING;

            //if(phase_timer != 0)
            //if(phase_timer != 0 &&  MLS_get_status() != MILK_EMPTY) 
            if(MLS_get_status() != MILK_EMPTY) 
            {
                PUMP_ini();
                TRIAC_ev_combo_mode(EV_COMBO_ONLY_STEAM);
            }
            else
            {
                phase_timer = PR_dTIME_2SEC;
                milk_cooling_sequence = WAIT_TIME;
            }
            break;

        case WAIT_TIME:
            return_value = MILK_COOLING_ONGOING;
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
            PUMP_ini();

            if(phase_timer == 0)
                milk_cooling_sequence = COMPLETE;
        break;

        case COMPLETE:
            return_value = MILK_COOLING_DONE;
            milk_cooling_sequence = RELOAD;
            break;

        case RELOAD:
            return_value = MILK_COOLING_ONGOING;
            milk_cooling_sequence = INIT;
            break;

        default:
            return_value = MILK_COOLING_ONGOING;
            milk_cooling_sequence = INIT;
            break;
    }
    return(return_value);

    #undef INIT
    #undef PUMP_ON_STEAMER_OFF
    #undef PUMP_OFF_STEAMER_OFF
    #undef WAIT_TIME
    #undef COMPLETE
    #undef RELOAD
}

/******************************************************************************
 *  uint8_t fnct_milk_coffee_disp(uint16_t wat_for_coffee)
 * @param wat_for_coffee
 * @return
 ******************************************************************************/
uint8_t fnct_milk_coffee_disp(uint16_t wat_for_coffee)
{
    static uint8_t fnct_return;
    static uint8_t wait_boost_timer;
    static uint8_t wait_for_pump_off_timer;
    static uint8_t fl_just_one_time;
    static uint16_t delta_t, boost_timer;
    
    //uint16_t heater_temp_stima;
    
    
    #define COF_FOR_MILK_PRESET 0     
    #define COF_FOR_MILK_BOOST  1
    #define COF_FOR_MILK_DISP   2
    #define COF_FOR_MILK_END    3

    if (wat_for_coffee != 0)
    {
        switch (coffee_for_milk_seq)
        {
            case COF_FOR_MILK_PRESET:
                fl_just_one_time = 0;
                wait_boost_timer = 30;
                wait_for_pump_off_timer = 10; //500ms @100ms
                coffee_for_milk_seq = COF_FOR_MILK_BOOST;
            break;
                   
            case COF_FOR_MILK_BOOST:
                if (fl_just_one_time == 0)
                {
                    fl_just_one_time = 1;
                    
                    if (model_cfg.thrblk_boost_normal > ADC_GetFilteredValue(HEATER_OUT))
                        delta_t = (model_cfg.thrblk_boost_normal - ADC_GetFilteredValue(HEATER_OUT))/8; //1°C sono 8 punti ADC in questo intervallo di valori
                    else
                        delta_t = 0;
                    
                    if (delta_t > 0)
                        boost_timer = (delta_t / 4)*10; //la caldia a full power fa circa 4°C/s
                    else
                        boost_timer = 0;
                }                
                
                if (GET_Sw100msTIC())
                {
                    //definisce il tempo fisso in cui la macchina rimane in questo stato 
                    if (wait_boost_timer != 0)
                        wait_boost_timer --;
                    
                    //definisce il tempo variabile in cui viene eseguito il preriscaldamento della caldaia caffè se serve.
                    if (boost_timer != 0)
                        boost_timer --;
                }
                
                if (boost_timer != 0)
                    THRMBLK_run(FORCED_HEATING,NULL);
                else
                    THRMBLK_run(DISABLE,NULL);
                
                //il passaggio di stato non viene eseguito dalla variabile boost_timer ma dalla variabile wait_boost_timer
                if (wait_boost_timer == 0)
                    coffee_for_milk_seq = COF_FOR_MILK_DISP;
                
                //sto programmando la quantità di un caffè, non faccio il boost per non svaporare
                if(milk_beverage_prg_enable == 1)
                    THRMBLK_run(DISABLE,NULL);

            break;

            case COF_FOR_MILK_DISP:

                if(FLOWMETER_get_last_bev_pulses() < 40 && wat_for_coffee < LARGECOF_WAT_DEF)
                {
                    //THRMBLK_run(DISPENSING, TEMP_100C); //creare un parametro paramettrizabile
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_sustain_40pulses_esp); 
                }
                //come mi comporto dopo i 25ml fino ai 40ml
                else if(FLOWMETER_get_last_bev_pulses() >= 40 && FLOWMETER_get_last_bev_pulses() < COFFEE_WATER_TRIM_PULSE)
                {
                    //set per caffè lungo
                    if (wat_for_coffee < LARGECOF_WAT_DEF)
                        THRMBLK_run(DISPENSING, model_cfg.thrblk_norm_disp_sp);
                    else
                        THRMBLK_run(DISPENSING, model_cfg.thrblk_long_disp_sp);
                }
                else
                {
                    THRMBLK_run(DISPENSING, model_cfg.thrblk_disp_sp_trim);
                }
            break;

            default:
                coffee_for_milk_seq = COF_FOR_MILK_PRESET;
            break;
        }
        //reset condizione primo caffè
        if(FLOWMETER_get_last_bev_pulses() >= 20)
            COFFEE_disable_first_coffee();

        //prgrammazione della parte caffè bevanda composta latte
        if(milk_beverage_prg_enable == 1)
        {
            if (coffee_for_milk_seq == COF_FOR_MILK_DISP)
            {
                TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
                
                if (MilkParamters.bev_id == BEV_CAPPUCCINO)
                    PUMP_dispense(MODE_COFFEE, INC_COF_NORM_MAX_LIMIT);
                else
                    PUMP_dispense(MODE_COFFEE, INC_COF_LONG_MAX_LIMIT);

                if (PUMP_get_status() == DISPENSING_COMPLETE || ACT_ALL_KEYS == 0)
                {
                    STATISTICS_cof_wat_pulses_buff(FLOWMETER_get_last_bev_pulses());
                    fnct_return = WAT_FOR_COFFEE_PRG_DONE;
                }
                else
                    fnct_return = WAT_FOR_COFFEE_ONGOING;
            }
            else
                fnct_return = WAT_FOR_COFFEE_ONGOING;
        }
        else
        {
            if (coffee_for_milk_seq == COF_FOR_MILK_DISP)
            {
//                TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
                PUMP_dispense(MODE_COFFEE, wat_for_coffee);

                if(wait_for_pump_off_timer != 0 && GET_Sw100msTIC())
                    wait_for_pump_off_timer --;
                
                if (PUMP_get_status() == DISPENSING_COMPLETE && wait_for_pump_off_timer == 0)
                    fnct_return = WAT_FOR_COFFEE_DONE;
                else
                {
                    TRIAC_ev_combo_mode(EV_COMBO_ONLY_WATER);
                    fnct_return = WAT_FOR_COFFEE_ONGOING;                                    
                }
            }
            else
                fnct_return = WAT_FOR_COFFEE_ONGOING;
        }

        if (PUMP_get_status() == DISPENSE_ERROR)
            fnct_return = WAT_FOR_COFFEE_ERROR;
    }
    else
    {
        fnct_return = WAT_FOR_COFFEE_DONE;
    }

    return (fnct_return);

    #undef COF_FOR_MILK_PRESET
    #undef COF_FOR_MILK_BOOST
    #undef COF_FOR_MILK_DISP
    #undef COF_FOR_MILK_END
}

/*******************************************************************************
 *  uint8_t fnct_forced_cooling ()
 * @return
 ******************************************************************************/
uint8_t fnct_forced_cooling ()
{
    #define INIT     0
    #define EXEC     1
    #define WAIT     2
    #define COMPLETE 3
    #define END      4

    static uint8_t cooling_timer;
    static uint8_t wait_timer;
    
    uint8_t cooling_return;

    if (GET_Sw100msTIC())
    {
        if (cooling_timer != 0) cooling_timer --;
        if (wait_timer != 0) wait_timer --;
    }
    
    STEAMER_run(STEAMER_DISABLE,0);

    switch (cool_down)
    {
        case INIT:
            cooling_return = COOLING_ONGOING;
            cooling_timer = 4;
            cool_down = EXEC;
        break;

        case EXEC:
            cooling_return = COOLING_ONGOING;
            //VENTURI_ev_rq(VENTURI_DOUBLE);

            if (cooling_timer != 0 && GET_ext_sw_combo() == IFD_CARAFE)
            {
                PUMP_dispense(MODE_FULL_ONLY_PUMP_NO_EV,PUMP_FOREVER_PULSES);
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            }
            else
            {
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
                cool_down = WAIT; //COMPLETE;
                wait_timer = 5;
            }
        break;

        case WAIT:
            if (wait_timer == 0)
                cool_down = COMPLETE;
        break;
        
        case COMPLETE:
            cooling_return = COOLING_DONE;
            PUMP_ini();
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
        break;

        case END:
            cooling_return = COOLING_DONE;
            cool_down = INIT;
        break;
    }
    return (cooling_return);

    #undef INIT
    #undef EXEC
    #undef WAIT    
    #undef COMPLETE
    #undef END
}

/**
 * uint8_t fnct_show_error ()
 * @return
 */
uint8_t fnct_show_error ()
{
    #define INIT     0
    #define EXEC     1
    #define COMPLETE 2
    #define END      3

    static uint8_t error_timer;

    uint8_t error_return;

    if (error_timer != 0 && GET_Sw100msTIC())
        error_timer --;

    STEAMER_run(STEAMER_DISABLE,0);
    THRMBLK_run(DISABLE,0);
    TRIAC_ev_combo_mode(EV_COMBO_NONE);

    switch (error_phase)
    {
        case INIT:
            error_return = SHOW_ERROR_ONGOING;
            error_timer = 30;
            error_phase = EXEC;
        break;

        case EXEC:
            error_return = SHOW_ERROR_ONGOING;
            if (error_timer != 0)
            {
                NOP();
            }
            else
                error_phase = COMPLETE;
        break;

        case COMPLETE:
            error_return = SHOW_ERROR_DONE;
            error_phase = END;
        break;

        case END:
            error_return = SHOW_ERROR_DONE;
            error_phase = INIT;
        break;

        default:
            error_phase = INIT;
            break;
    }

    return (error_return);

    #undef INIT
    #undef EXEC
    #undef COMPLETE
    #undef END
}

/**
 * Controllo della fase di attesa fra le varie fasi di programmazione bevande
 * @return
 */
uint8_t fnct_wait_phase_check(uint16_t max_wait_time, uint8_t bev_id)
{
    #define INIT        0
    #define WAIT        1
    #define TIME_OUT    2
    #define NEXT_STEP   3
    #define END         4

    static uint16_t wait_time;
    uint8_t fnct_return;

    switch (wait_phase_sequence)
    {
        case INIT:
            wait_time = max_wait_time;
            wait_phase_sequence = WAIT;
            fnct_return = WAIT_TIME_WAIT;
        break;

        case WAIT:
            fnct_return = WAIT_TIME_WAIT;

            if (wait_time != 0 && GET_Sw100msTIC())
                wait_time --;

            if (wait_time != 0)
            {
                //controllo coerenza tasto premuvo VS funzione attiva
                if(bev_id == BEV_HOT_FOAM && TRN_ONLY_CAPPUCCINO_KEY)
                    wait_phase_sequence = NEXT_STEP;
            }
            else
                wait_phase_sequence = TIME_OUT;
        break;

        case TIME_OUT:
            fnct_return = WAIT_TIME_EXPIRED;
            wait_phase_sequence = END;
        break;

        case NEXT_STEP:
            fnct_return = WAIT_TIME_GO_NEXT_STEP;
            wait_phase_sequence = END;
        break;

        case END:
            wait_phase_sequence = INIT;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef WAIT
    #undef TIME_OUT
    #undef NEXT_STEP
    #undef END
}

/**
 * uint8_t fnct_milk_show_ok ()
 * @return
 */
uint8_t fnct_milk_show_ok ()
{
    #define INIT        0
    #define CLEAR_VIS   1
    #define SHOW_OK     2
    #define END         3

    uint8_t fnct_return;
    static uint8_t fnct_show_ok_seq;
    static uint8_t show_ok_timer;

    switch (fnct_show_ok_seq)
    {
        case INIT:
            show_ok_timer = 10;
            fnct_show_ok_seq = CLEAR_VIS;
            fnct_return = SHOW_OK_CLEAN_VIS;
            clean_before_ok = 1;
        break;

        case CLEAR_VIS: //spegne tutti i led prima di visualizzare ok prog
            fnct_return = SHOW_OK_CLEAN_VIS;
            clean_before_ok = 1;

            if (show_ok_timer != 0 && GET_Sw100msTIC())
                show_ok_timer --;

            if (show_ok_timer == 0)
            {
                show_ok_timer = 25;
                fnct_show_ok_seq = SHOW_OK;
            }
        break;

        case SHOW_OK:
            fnct_return = SHOW_OK_ONGOING;
            clean_before_ok = 0;

            if (show_ok_timer != 0 && GET_Sw100msTIC())
                show_ok_timer --;

            if (show_ok_timer == 0)
            {
                fnct_show_ok_seq = END;
                fnct_return = SHOW_OK_DONE;
            }
        break;

        case END:
            clean_before_ok = 0;
            fnct_return = SHOW_OK_CLEAN_VIS;
            fnct_show_ok_seq = INIT;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef CLEAR_VIS
    #undef SHOW_OK
    #undef END
}

/**
 * uint8_t fnct_milk_show_desc_block()
 * @return
 */
uint8_t fnct_milk_show_desc_block()
{
    #define INIT        0
    #define SHOW_NO_GO  1
    #define END         2

    uint8_t fnct_return;
    static uint8_t fnct_show_no_go_seq;
    static uint8_t show_no_go_timer;

    switch (fnct_show_no_go_seq)
    {
        case INIT:
            show_no_go_timer = 25;
            fnct_show_no_go_seq = SHOW_NO_GO;
            fnct_return = SHOW_DESC_BLOCK_ONGOING;
        break;

        case SHOW_NO_GO:
            fnct_return = SHOW_DESC_BLOCK_ONGOING;
            if (show_no_go_timer != 0 && GET_Sw100msTIC())
                show_no_go_timer --;

            if (show_no_go_timer == 0)
            {
                fnct_show_no_go_seq = END;
                fnct_return = SHOW_DESC_BLOCK_DONE;
            }
        break;

        case END:
            fnct_return = SHOW_DESC_BLOCK_ONGOING;
            fnct_show_no_go_seq = INIT;
        break;
    }

    return (fnct_return);

    #undef INIT
    #undef SHOW_NO_GO
    #undef END
}



/******************************************************************************
 * Gestione della visualizzazione per la funzione milk
 ******************************************************************************/
void milk_visual ()
{
    LED_cler_cfg();

    switch (milk_sequence)
    {
        case MILK_CHECK_FOR_ALM:
        case MILK_RECOVERY_ALM:
        case MILK_PREHEAT_STEAMER:
        case MILK_PREHEAT_STEAMER_2:
        case MILK_PRIMING:
        case MILK_PRIMING_2:
        case MILK_DISPENSE_MILK:
        case MILK_SWITCH:
        case MILK_DISPENSE_FOAM:
        case MILK_COOLING:
        case MILK_COFFEE_DISP:
        case MILK_COFFEE_STOP:
        case MILK_COMPLETE:
                if(!milk_beverage_prg_enable)
                LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                else
                LedCfg.status[LED_MILK] = SET_BLINK_FAST;
        break;

        case MILK_PROG_WAIT_PHASE1:
        case MILK_PROG_WAIT_PHASE2:
            LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
        break;

        case MILK_FORCE_COOLING:
            LedCfg.status[LED_MILK] = SET_BLINK_FAST;
        break;

        case MILK_SHOW_PROG_OK:
            if (!clean_before_ok)
            {
                LedCfg.status[LED_MILK] = SET_BLINK_FAST;
            }
        break;

        case MILK_SHOW_DESCALE_BLOCK:
            LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
        break;

        case MILK_SHOW_ERROR:
            LedCfg.status[LED_MILK] = SET_BLINK_FAST;
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
            LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
        break;
    }
}


/*******************************************************************************
 * Definisce l'esito di una programmazione bevanda IFD.
 * Se ok salvare i dati, se NOK scartare.
 * @return PRG_EXIT_STATUS_OK
 *         PRG_EXIT_STATUS_KO
 *
 ******************************************************************************/
uint8_t MILK_get_prg_exit_status()
{
    return(prg_exit_status);
}
