
#include "mcc_generated_files/mcc.h"
#include "triac_mng.h"
#include "thermoblock_mng.h"
#include "thermoblock_table.h"
#include "pcb_ntc_table_3320ohm.h"
#include "system_power_ranking.h"
#include "external_ntc_table.h"
#include "flowmeter_mng.h"
#include "heater_power_table.h"
#include "system_tic.h"
#include "Debug.h"
#include "model_config.h"
#include "eeprom_mng.h"
#include "auto_off_fnct.h"

#define LIMIT_DER_VALUE_FOR_RTU 2

/**======================================================================== *
 *  first release   : 07oct2011                                             *
 *  description     : regulation table for coffee heater on STAND-BY	    *
 * ======================================================================== */
#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_94C-TEMP_94C)  //0       576 - 576 = 0
#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_94C-TEMP_93C)  //2       576 - 561 = 15
#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_94C-TEMP_91C)  //4       576 - 546 = 30 
#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_94C-TEMP_85C)  //10      576 - 498 = 78
#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_94C-TEMP_83C)  //12      576 - 482 = 94 
#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_94C-TEMP_82C)  //13      576 - 473 = 103
#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_94C-TEMP_77C)  //18      576 - 432 = 144
#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_94C-TEMP_77C)  //18      576 - 432 = 144
#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_94C-TEMP_75C)  //20      576 - 416 = 160
#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_94C-TEMP_72C)  //23      576 - 391 = 185

//#define HEATER_TEMP_COFFEE_reg_disp_0    (TEMP_94C-TEMP_94C)  //0       576 - 576 = 0
//#define HEATER_TEMP_COFFEE_reg_disp_1    (TEMP_94C-TEMP_90C)  //2       576 - 561 = 15
//#define HEATER_TEMP_COFFEE_reg_disp_2    (TEMP_94C-TEMP_85C)  //4       576 - 546 = 30 
//#define HEATER_TEMP_COFFEE_reg_disp_3    (TEMP_94C-TEMP_83C)  //10      576 - 498 = 78
//#define HEATER_TEMP_COFFEE_reg_disp_4    (TEMP_94C-TEMP_82C)  //12      576 - 482 = 94 
//#define HEATER_TEMP_COFFEE_reg_disp_5    (TEMP_94C-TEMP_80C)  //13      576 - 473 = 103
//#define HEATER_TEMP_COFFEE_reg_disp_6    (TEMP_94C-TEMP_77C)  //18      576 - 432 = 144
//#define HEATER_TEMP_COFFEE_reg_disp_7    (TEMP_94C-TEMP_77C)  //18      576 - 432 = 144
//#define HEATER_TEMP_COFFEE_reg_disp_8    (TEMP_94C-TEMP_75C)  //20      576 - 416 = 160
//#define HEATER_TEMP_COFFEE_reg_disp_9    (TEMP_94C-TEMP_72C)  //23      576 - 391 = 185

const uint16_t  TABLE_PAR_COFFEE_reg_disp[10] =
{
  HEATER_TEMP_COFFEE_reg_disp_0,
  HEATER_TEMP_COFFEE_reg_disp_1,
  HEATER_TEMP_COFFEE_reg_disp_2,
  HEATER_TEMP_COFFEE_reg_disp_3,
  HEATER_TEMP_COFFEE_reg_disp_4,
  HEATER_TEMP_COFFEE_reg_disp_5,
  HEATER_TEMP_COFFEE_reg_disp_6,
  HEATER_TEMP_COFFEE_reg_disp_7,
  HEATER_TEMP_COFFEE_reg_disp_8,
  HEATER_TEMP_COFFEE_reg_disp_9,
};

static uint16_t rq_heater_temp_set;
static uint16_t lock_heater_temp_adc;
static uint16_t heater_tco_fault_timer;
static uint16_t thrmblk_alm_temp_value;
static uint8_t heat_up_sequence;
static uint8_t heater_der_error_counter;
static uint8_t new_status;
static uint8_t keep_rtu_switch_reset;
static uint8_t fl_stop_heater;

bit fl_rise_tco_fault_alm;
bit fl_check_der_once;
//bit fl_enable_pulse;

#define HEATER_TCO_FAUL_TIMER_LOAD  PR_dTIME_1MIN

//vedere se serve
void THRMBLK_ini ()
{
    heater_tco_fault_timer = HEATER_TCO_FAUL_TIMER_LOAD;
    fl_rise_tco_fault_alm = 0;
    fl_check_der_once = 1;
    THRMBLK_set_alm_temp_value(TEMP_105C);
    heat_up_sequence = 0;
    heater_der_error_counter = 0;
    new_status = 0;
    fl_stop_heater = 0; 
}

/* void THRMBLK_keep_rtu_rst()
 * Funzione necessaria a resettare macchina a stati per controllo caldaia in RTU
 * da chiamare al termine di ogni funzione diversa da RTU
 */
void THRMBLK_keep_rtu_rst()
{
    keep_rtu_switch_reset = 1;
}


uint16_t THRMBLK_rq_temp_set()
{
    return (rq_heater_temp_set);
}

void THRMBLK_set_alm_temp_value (uint16_t temp_value)
{
    thrmblk_alm_temp_value = temp_value;
}

/**
 *  uint8_t THRMBLK_heat_up_new (uint16_t heater_act_temp, uint16_t heat_up_set_point)
 *  
 * Questa funzione gestisce la fase di heat up della caldia usando un controllo che tiene
 * conto del calore specifico dell'assieme caldaia e setta un tempo di full power
 * 
 * @param heater_act_temp
 * @param heat_up_set_point
 * @param cheat
 * @return status
 */
uint8_t THRMBLK_heat_up_new (uint16_t heater_act_temp, uint16_t heat_up_set_point, uint8_t cheat)
{
    #define AL_SPECIFIC_HEAT    1
    #define H2O_SPECIFIC_HEAT   4
    #define HEATER_AL_WEIGHT    350
    #define HEATER_H2O_WEIGHT   14 //12
    
    #define HEATER_TOT_SPEC_HEAT        (HEATER_AL_WEIGHT*AL_SPECIFIC_HEAT)+(HEATER_H2O_WEIGHT*H2O_SPECIFIC_HEAT)
    #define HEATER_EMPTY_TOT_SPEC_HEAT  (HEATER_AL_WEIGHT*AL_SPECIFIC_HEAT)

    #define HEAT_UP_WAIT_FOR_DER_ZERO   0    
    #define HEAT_UP_DEF_TEMP_DIFF       1
    #define HEAT_UP_DEFINE_HEATER_POWER 2
    #define HEAT_UP_DERATING_POWER      3
    #define HEAT_UP_DEF_ON_TIME         4
    #define HEAT_UP_EXEC                5  
    #define HEAT_UP_END                 7

    #define ADC_TEMP_ARRAY_IDX              101
    #define HEATER_CHECK_DER_TIMER_LOAD     40
    #define HEATER_RISE_TRIGGER_DER         4//8
    #define HEATER_DER_ERROR_CNT_LIMIT      4

//---------- CHEATING PARAMETERS ---------------------
    #define CHEAT_INEFFICIENCY  25
//----------------------------------------------------    
    
    rq_heater_temp_set = heat_up_set_point;
    lock_heater_temp_adc = heater_act_temp;
    
    static uint8_t heater_start_temp,heater_end_temp, heater_temp_rise;
    static uint16_t heater_on_time,trimmed_power;
    static uint32_t heater_power;
    static uint8_t heater_check_der_timer = HEATER_CHECK_DER_TIMER_LOAD;
    static uint8_t max_power;
    static uint8_t heater_cheat_time;
    
    uint16_t heater_temp_stima;
    uint32_t heater_rms_voltge;
    
    const uint16_t adc_temp_array [ADC_TEMP_ARRAY_IDX] = 
    {30, 32, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 54, 56, 59, 61, 64, 67, 70, 73, 76, 79, 83, 86, 90, 93, 97, 101, 105, 109, 114, 118, 123, 127, 132, 
    137, 142, 147, 152, 157, 163, 169, 174, 180, 186, 192, 198, 205, 211, 218, 224, 231, 238, 245, 252, 259, 266, 273, 281, 288, 296, 303, 311,
    319, 327, 335, 343, 351, 359, 367, 375, 383, 391, 399, 408, 416, 424, 432, 440, 449, 457, 465, 473, 482, 490, 498, 506, 514, 522, 530, 538, 
    546, 553, 561, 569, 576, 584, 591, 599, 606, 614};
    
    switch (heat_up_sequence)
    {
        uint8_t i;
        
        //qua dentro in attesa che la derivata si annulli e la caldaia si stabilizzi prima di capire quanto 
        //scaldarla
        case HEAT_UP_WAIT_FOR_DER_ZERO:
            heat_up_sequence = HEAT_UP_DEF_TEMP_DIFF;
            heater_start_temp = 0;
            heater_end_temp = 0;
            new_status = WAIT_FOR_DER_ZERO;
        break;
        
        //definizione di quanti gradi è il differenziale START - END
        case HEAT_UP_DEF_TEMP_DIFF:
            new_status = CALC_TEMP_RISE;
            
            if (lock_heater_temp_adc <= adc_temp_array[ADC_TEMP_ARRAY_IDX-1] && rq_heater_temp_set <= adc_temp_array[ADC_TEMP_ARRAY_IDX-1])
            {
                for (i=0; lock_heater_temp_adc >= adc_temp_array[i]; i++)
                    heater_start_temp ++;
                
                for (i=0; rq_heater_temp_set >= adc_temp_array[i]; i++)
                    heater_end_temp ++;                              
            }
            else
            {
                heat_up_sequence = HEAT_UP_END;
            }
            
            if (heater_end_temp > heater_start_temp)
                heater_temp_rise = heater_end_temp - heater_start_temp;
            else
                heater_temp_rise = 0;
            
            heat_up_sequence = HEAT_UP_DEFINE_HEATER_POWER;
        break;
            
        //definizione della potenza della caldaia sulla base della tensione di alimentazione
        case HEAT_UP_DEFINE_HEATER_POWER:
            new_status = CALC_HEATER_POWER;
            heater_rms_voltge = (SYS_POW_RANK_get_peak_value() * 10) /14;
            heater_power = (heater_rms_voltge * heater_rms_voltge) / COFFEE_HEATER_OHM_VALUE;
            
            heat_up_sequence = HEAT_UP_DERATING_POWER; //HEAT_UP_DEF_ON_TIME;
        break;
        
        //l'obiettivo è quello di mantenere il tempo di heat up costante, bloccando di fatto la potenza della caldaia a 1400W
        //e andando a modulare la potenza massima conferita alla caldaia. - non si riesce!
        case HEAT_UP_DERATING_POWER :
            new_status = CALC_HEATER_POWER;
            
            trimmed_power = (uint16_t)heater_power;
            max_power = POW_100PC;
            
            heat_up_sequence = HEAT_UP_DEF_ON_TIME;
        break;
        
        case HEAT_UP_DEF_ON_TIME:
            new_status = DEFINE_ON_TIME;
            //se nessun allarme bolla presente la caldaia è piena e nel conto del calore specifico considero anche l'acqua
            if(FLOWMETER_alarm_status() == 0)
                heater_on_time = ((heater_temp_rise * HEATER_TOT_SPEC_HEAT) / trimmed_power)*10; //così posso usare il timer 0.1s
            else
                heater_on_time = ((heater_temp_rise * HEATER_EMPTY_TOT_SPEC_HEAT) / trimmed_power)*10; //così posso usare il timer 0.1s
            
            //calcolo del tempo extra di caldaia spenta per simulare extra tempo inefficienza caldaia
            if (cheat == CHEAT_OF_COURSE_YES)
                heater_cheat_time = (heater_on_time * CHEAT_INEFFICIENCY) / 100;
            else
                heater_cheat_time = 0;
                
            heat_up_sequence = HEAT_UP_EXEC;
        break;
        
        case HEAT_UP_EXEC:     
            if (heater_on_time != 0 && GET_Sw100msTIC())
                heater_on_time --;
            
            if (heater_on_time == 0)
            {
                TRIAC_heater_power_idx(POW_0PC);

                if (heater_cheat_time != 0 && GET_Sw100msTIC())
                    heater_cheat_time --;
                
                if (heater_cheat_time == 0)
                    heat_up_sequence = HEAT_UP_END;
            }
            else
            {
                new_status = EXEC_ON_TIME;
                TRIAC_heater_power_idx(max_power);
            }
            
            if (DER_OK == ADC_GetFilteredDer(DER_STATUS))
                heater_temp_stima = ADC_GetFilteredValue(HEATER_OUT) + (ADC_GetFilteredDer(HEATER_OUT_DER)*HEATER_K_FACTOR);
            else
                heater_temp_stima = 0x00;            
            
            //controllo anti distruzione caldaia
            if (heater_temp_stima > TEMP_100C)
                heat_up_sequence = HEAT_UP_END;
            
        break;
        
        case HEAT_UP_END:
            new_status = NEW_HEATING_COMPLETE;
            TRIAC_heater_power_idx(POW_0PC);
        break;
    }
    
/**
 * Gestione controllo TCO caldaia caffè. Se dimanica NTC = 0 per tempo stabilito 
 * faccio scattare allarme
 */      
    if (heater_check_der_timer != 0 && GET_Sw100msTIC())
        heater_check_der_timer --;
    
    if (heater_check_der_timer == 0)
    {
        heater_check_der_timer = HEATER_CHECK_DER_TIMER_LOAD;
        
        if (ADC_GetFilteredDer(HEATER_OUT_DER) < HEATER_RISE_TRIGGER_DER)
        {
            if (heater_der_error_counter < 255)
                heater_der_error_counter ++;
        }
        else
        {
            if (heater_der_error_counter != 0)
                heater_der_error_counter --;
        }
    }
    
    if (heater_der_error_counter >= HEATER_DER_ERROR_CNT_LIMIT)
    {
        new_status = HEATING_ERROR;
        fl_rise_tco_fault_alm = 1;
    }
    else
        fl_rise_tco_fault_alm = 0;
       
    return (new_status);
    
    
    #undef AL_SPECIFIC_HEAT    
    #undef H2O_SPECIFIC_HEAT   
    #undef HEATER_AL_WEIGHT    
    #undef HEATER_H2O_WEIGHT   
    
    #undef HEATER_TOT_SPEC_HEAT        
    #undef HEATER_EMPTY_TOT_SPEC_HEAT  

    #undef HEAT_UP_WAIT_FOR_DER_ZERO       
    #undef HEAT_UP_DEF_TEMP_DIFF      
    #undef HEAT_UP_DEFINE_HEATER_POWER 
    #undef HEAT_UP_DEF_ON_TIME         
    #undef HEAT_UP_EXEC           
    #undef HEAT_UP_CHEAT
    #undef HEAT_UP_END                 

    #undef ADC_TEMP_ARRAY_IDX          
}
    
//Funzionamento normale della caldaia, selezionare modo e temperatura a cui puntare
void THRMBLK_run (uint8_t mode, uint16_t temp_set_point)
{
    #define LOAD_TIME   0
    #define EXEC_PULSE  1
    
    //valori per set up impulso di mantenimento caldaia caffè in RTU dentro +/-2°c su set point. Tic a 100ms
    #define LOAD_PULSE_IDLE_TIME    300//300
    #define LOAD_PULSE_FIRE_TIME    5
    
    int16_t tmp_err_adc;
    
    static bit fl_enable_heater_pulse;
    
    static uint16_t heater_temp_stima, idle_time, freeze_current_heater_temp;
    static uint8_t ix_flow_corr;
    static uint8_t pulse_sequence;
    static uint8_t pulse_width_time;
    static uint8_t i;
    static uint8_t rtu_sequence;

    uint8_t heating_status;
    
    rq_heater_temp_set = temp_set_point;
    tmp_err_adc = (temp_set_point - ADC_GetFilteredValue(HEATER_OUT));
    
    switch (mode)
    {
        case DISABLE:
            TRIAC_heater_power_idx(POW_0PC);
        break;

        case DISPENSING:
            //mettere a capello cut off temperatura caldaia per funzionamento
            ///banda di contrllo temperatura
            ADC_set_der_time(DER_CALC_TIME_500MS);
            ix_flow_corr = GET_flowmeter_pps();
            
            fl_stop_heater = 0;
            
            if(ADC_GetFilteredValue(HEATER_OUT) <= TEMP_110C)
            {
                 //sotto il set point di 2°C
                if (tmp_err_adc > TEMP_2C_hyst)
                {
                    TRIAC_heater_power_idx (HEATER_get_max_power(SYS_POW_RANK_get_class(), ix_flow_corr));
                }
                //sopra il set point di 2°C
                else if (tmp_err_adc < -TEMP_2C_hyst && tmp_err_adc >= -TEMP_8C_hyst)
                {
                    TRIAC_heater_power_idx (HEATER_get_min_power (SYS_POW_RANK_get_class(), ix_flow_corr));
                    
                    //dove cazzo credi di andare?? 
                    if (ADC_GetFilteredValue(HEATER_OUT) > TEMP_105C /*TEMP_99C*/ && ADC_GetFilteredDer(HEATER_OUT_DER) > 0)
                        TRIAC_heater_power_idx(POW_0PC);
                }
                //temperatura superiore di +6°C rispetto al set point
                else if (tmp_err_adc < -TEMP_8C_hyst)
                {
                    TRIAC_heater_power_idx(POW_0PC);
                }
                //dentro la banda di regolazione
                else
                {
                    TRIAC_heater_power_idx(HEATER_trim_power (SYS_POW_RANK_get_class(), ix_flow_corr));
                    
                    if (ix_flow_corr != 9)
                    {
                        //if (ADC_GetFilteredDer(HEATER_OUT_DER) > 0)
                        if (ADC_GetFilteredDer(HEATER_OUT_DER) > 4)
                        {
                            TRIAC_heater_power_idx(HEATER_get_min_power (SYS_POW_RANK_get_class(), ix_flow_corr));
                        }
                    }
                }
            }
            else
            {
                TRIAC_heater_power_idx(POW_0PC);
            }
        break;

        case KEEP_RTU:
            
            #define WAIT_FOR_ZERO_DER       0
            #define EXEC_HEATING            1
            #define WAIT_FOR_STABILIZATION  2
            #define SMALL_CORRECTION        3
            
            #define RTU_KEEP_TEMP_TIME      1143-254 //signica 120s (perchè il timer è a 500ms + 6% di errore)
            
            ADC_set_der_time(DER_CALC_TIME_500MS);

            //Banda di impulso periodico di mantenimento
            if( (ADC_GetFilteredValue(HEATER_OUT) > temp_set_point - TEMP_3C_hyst) && (ADC_GetFilteredValue(HEATER_OUT) <= temp_set_point)&& fl_enable_heater_pulse == 1)
            {
                fl_stop_heater = 1;
                
                switch (pulse_sequence)
                {
                    case LOAD_TIME:
                        idle_time = LOAD_PULSE_IDLE_TIME;
                        pulse_width_time = LOAD_PULSE_FIRE_TIME;
                        pulse_sequence = EXEC_PULSE;
                    break;
                        
                    case EXEC_PULSE:
                        
                        if (idle_time != 0 && GET_Sw100msTIC())
                            idle_time --;
                        
                        if(idle_time == 0)
                        {
                            if (pulse_width_time != 0 && GET_Sw100msTIC())
                                pulse_width_time --;
                               
                            if (pulse_width_time != 0)
                                TRIAC_heater_power_idx (POW_100PC);
                            else
                            {
                                TRIAC_heater_power_idx (POW_0PC);
                                pulse_sequence = LOAD_TIME;
                            }
                        }
                        else
                            TRIAC_heater_power_idx (POW_0PC);
                    break;
                }
            }
            else
            {
                pulse_sequence = LOAD_TIME;
                
                if(keep_rtu_switch_reset == 1)
                {
                    keep_rtu_switch_reset = 0;
                    rtu_sequence = WAIT_FOR_ZERO_DER;
                }
                
                if (ADC_GetFilteredValue(HEATER_OUT) < temp_set_point)
                {
                    fl_enable_heater_pulse = 0;
                    
                    char_var_dbg3 = rtu_sequence;
                    
                    switch (rtu_sequence)
                    {
                        case WAIT_FOR_ZERO_DER:
                            if (ADC_GetFilteredDer(HEATER_OUT_DER) > 4 || ADC_GetFilteredDer(HEATER_OUT_DER) < -4 )
                                TRIAC_heater_power_idx(POW_0PC);
                            else
                            {
                                rtu_sequence = SMALL_CORRECTION; 
                                freeze_current_heater_temp = ADC_GetFilteredValue(HEATER_OUT);
                            }
                        break;
                            
                        case SMALL_CORRECTION:
                            if (tmp_err_adc < TABLE_PAR_COFFEE_reg_disp[9])
                                for (i=0; tmp_err_adc >= TABLE_PAR_COFFEE_reg_disp[i]; i++);
                            else
                                i = 9;
                        
                            if      (i == 0) i = 0;
                            else if (i == 1) i = 1;
                            else if (i == 2) i = 1;
                            else if (i == 3) i = 1;
                            else if (i == 4) i = 2;
                            else if (i == 5) i = 3;
                            else if (i == 6) i = 4;
                            else if (i == 7) i = 5;
                            else if (i == 8) i = 5;
                            else if (i == 9) i = 6;
                            else             i = 0;
                            
                            TRIAC_heater_power_idx(i);
                            
                            //if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_85C) 
                            if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_80C) 
                            {
                                //proviamo con 2, vediamo se funziona o se svapora
                                //if (ADC_GetFilteredDer(HEATER_OUT_DER) > 2/*1*/)
                                if (ADC_GetFilteredDer(HEATER_OUT_DER) > 1/*1*/)
                                    TRIAC_heater_power_idx(POW_0PC);
                            }
                            else
                            {
                                if (ADC_GetFilteredDer(HEATER_OUT_DER) > 0)
                                    TRIAC_heater_power_idx(POW_0PC);   
                            }
                        break;
                            
                        default:
                            rtu_sequence = WAIT_FOR_ZERO_DER; 
                        break;
                    }
                }
                else
                {
                    fl_enable_heater_pulse = 1;
                    TRIAC_heater_power_idx(POW_0PC);     
                    rtu_sequence = 0;
                }
            }
//------------------------- SOLUZIONE A ----------------------------------------           
//            if (EeUserPar.auto_off_timer_idx == AUTO_OFF_TIMER_DEF)
//            {
//                if (fl_stop_heater)
//                {
//                    //in ogni caso la temp della caldaia non può finire troppo sotto il set point.
//                    if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_90C)
//                        fl_stop_heater = 0;
//                        
//                    TRIAC_heater_power_idx(POW_0PC);
//                }
//            }
//            else
//                fl_stop_heater = 0;

//------------------------ SOLUZIONE B -----------------------------------------            
            if (EeUserPar.auto_off_timer_idx == AUTO_OFF_TIMER_DEF)            
            {
                if(ONOFF_run_timer() <= (AUTO_OFF_LEVEL_1 / 2))
                    TRIAC_heater_power_idx(POW_0PC);
            }
                
            #undef WAIT_FOR_ZERO_DER       
            #undef EXEC_HEATING            
            #undef WAIT_FOR_STABILIZATION  
            #undef SMALL_CORRECTION                    
            
        break;

        case FORCED_HEATING:
            ADC_set_der_time(DER_CALC_TIME_960MS);
            //sicurezza massima temperatura caladaia caffè ammessa in questo stato
            if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_100C)
            {
                TRIAC_heater_power_idx(POW_100PC);
            }
        break;
        
        case EMPTY_SYSTEM:
            ADC_set_der_time(DER_CALC_TIME_960MS);
            
            if (DER_OK == ADC_GetFilteredDer(DER_STATUS))
                heater_temp_stima = ADC_GetFilteredValue(HEATER_OUT) + (ADC_GetFilteredDer(HEATER_OUT_DER)*HEATER_K_FACTOR);
            else
                heater_temp_stima = 0x00;

            if(heater_temp_stima < temp_set_point)
                TRIAC_heater_power_idx(POW_100PC);
            else
                TRIAC_heater_power_idx(0);

        break;

        default :
            mode = DISABLE;
        break;
    }
}


/*
 * Monitor di stato relativo agli NTC esterni e su pcb facenti capo alla caldaia caffè
 */
uint8_t THRMBLK_get_alm ()
{
    #define THRMBLK_SHORT_NTC_VALUE 1000
    #define THRMBLK_OPEN_NTC_VALUE  30
    
    #define THRMBLK_RST_TEMP        TEMP_100C //TEMP_97C 
    
    #define THRMBLK_TRIAC_MAX_TEMP  TEMP_TRIAC_110C //deve essere verificare con i valori dell en550
    #define THRMBLK_TRIAC_RST_TEMP  TEMP_TRIAC_90C //deve essere verificare con i valori dell en550
        
    union 
    {
        uint8_t all_alm;
        struct
        {
            uint8_t ntc_out_overheat:1;
            uint8_t ntc_out_fault:1;
            uint8_t ntc_in_overheat:1;
            uint8_t ntc_in_fault:1;
            uint8_t ntc_pcb_overheat:1;
            uint8_t ntc_pcb_fault:1;
            uint8_t tco_faul:1;
        }single_alm;
    }thrmblk_alm_type;

    static union
    {
        uint8_t all_memory;
        struct
        {
            uint8_t heater_ntc_out:1;
            uint8_t heater_ntc_in:1;
            uint8_t heater_ntc_pcb:1;
        }single_mem;
    }event_mem;
    
    thrmblk_alm_type.all_alm = 0;
    //event_mem.all_memory = 0;
    
    
//Check NTC heater out --------------------------------------------------------
    if (ADC_GetFilteredValue(HEATER_OUT) < THRMBLK_SHORT_NTC_VALUE && ADC_GetFilteredValue(HEATER_OUT) > THRMBLK_OPEN_NTC_VALUE)
    {
        if (ADC_GetFilteredValue(HEATER_OUT) > thrmblk_alm_temp_value && ADC_GetFilteredDer(HEATER_OUT_DER) > 0)
        {
            event_mem.single_mem.heater_ntc_out = 1;
            thrmblk_alm_type.single_alm.ntc_out_overheat = 1;
        }
        else
        {
            if (event_mem.single_mem.heater_ntc_out == 1)
            {
                if (ADC_GetFilteredValue(HEATER_OUT) > THRMBLK_RST_TEMP)
                    thrmblk_alm_type.single_alm.ntc_out_overheat = 1;
                else
                    event_mem.single_mem.heater_ntc_out = 0;
            }
            else
                thrmblk_alm_type.single_alm.ntc_out_overheat = 0;
        }
    }
    //short/open circuit
    else
    {
        thrmblk_alm_type.single_alm.ntc_out_fault = 1;
    }

//Check NTC heater in ---------------------------------------------------------    
//    if (ADC_GetFilteredValue(HEATER_IN) < THRMBLK_SHORT_NTC_VALUE && ADC_GetFilteredValue(HEATER_IN) > THRMBLK_OPEN_NTC_VALUE)
//    {
//        if (ADC_GetFilteredValue(HEATER_IN) > thrmblk_alm_temp_value)
//        {
//            event_mem.single_mem.heater_ntc_in = 1;
//            thrmblk_alm_type.single_alm.ntc_in_overheat = 1;
//        }
//        else
//        {
//            if (event_mem.single_mem.heater_ntc_in)
//            {
//                if (ADC_GetFilteredValue(HEATER_OUT) > THRMBLK_RST_TEMP)
//                    thrmblk_alm_type.single_alm.ntc_in_overheat = 1;
//                else
//                    event_mem.single_mem.heater_ntc_in = 0;
//            }
//            else
//                thrmblk_alm_type.single_alm.ntc_in_overheat = 0;
//        }
//    }
//    //short/open circuit
//    else
//    {
//        thrmblk_alm_type.single_alm.ntc_in_fault = 1;
//    }

//Check NTC su pcb triac caldaia caffè ----------------------------------------
    if (ADC_GetFilteredValue(PCB_NTC_HEATER) < THRMBLK_SHORT_NTC_VALUE && ADC_GetFilteredValue(PCB_NTC_HEATER) > THRMBLK_OPEN_NTC_VALUE)
    {
        if (ADC_GetFilteredValue(PCB_NTC_HEATER) > THRMBLK_TRIAC_MAX_TEMP)
        {
            event_mem.single_mem.heater_ntc_pcb = 1;
            thrmblk_alm_type.single_alm.ntc_pcb_overheat = 1;
        }
        else
        {
            if (event_mem.single_mem.heater_ntc_pcb == 1)
            {
                if (ADC_GetFilteredValue(PCB_NTC_HEATER) > THRMBLK_TRIAC_RST_TEMP)
                    thrmblk_alm_type.single_alm.ntc_pcb_overheat = 1;
                else
                    event_mem.single_mem.heater_ntc_pcb = 0;
            }
            else
                thrmblk_alm_type.single_alm.ntc_pcb_overheat = 0;
        }
        
    }
    //short/open circuit
    else
    {
        thrmblk_alm_type.single_alm.ntc_pcb_fault = 1;
    }

    //check for tco fault
    if (fl_rise_tco_fault_alm)
        thrmblk_alm_type.single_alm.tco_faul = 1;
    else
        thrmblk_alm_type.single_alm.tco_faul = 0;
        
    return(thrmblk_alm_type.all_alm);
}
        
