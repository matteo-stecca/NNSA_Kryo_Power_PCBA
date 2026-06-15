#include "mcc_generated_files/mcc.h"
#include "model_config.h"
#include "triac_mng.h"
#include "steamer_mng.h"
#include "external_ntc_table.h"
#include "pcb_ntc_table_3320ohm.h"
#include "system_power_ranking.h"
#include "steamer_table.h"
#include "system_tic.h"
#include "eeprom_mng.h"
#include "Debug.h"

bit wait_for_low_der;

uint16_t rq_ifd_temp_set;

/* TABELLA REGOLAZIONE TEMPERATURA IFD  SOFT*/
#define MAX_TABLE_IFD_REG_RTU  7
const uint16_t TABLE_PAR_IFD_reg_rtu[MAX_TABLE_IFD_REG_RTU] =
{
  IFD_TEMP_reg_soft_0,
  IFD_TEMP_reg_soft_1,
  IFD_TEMP_reg_soft_2,
  IFD_TEMP_reg_soft_3,
  IFD_TEMP_reg_soft_4,
  IFD_TEMP_reg_soft_5,
  IFD_TEMP_reg_soft_6,
};

/* TABELLA REGOLAZIONE TEMPERATURA IFD  SOFT*/

#define MAX_TABLE_IFD_DISP  7
const uint16_t TABLE_PAR_IFD_reg_disp[MAX_TABLE_IFD_DISP] =
{
    IFD_TEMP_reg_disp_0,
    IFD_TEMP_reg_disp_1,
    IFD_TEMP_reg_disp_2,
    IFD_TEMP_reg_disp_3,
    IFD_TEMP_reg_disp_4,
    IFD_TEMP_reg_disp_5,
    IFD_TEMP_reg_disp_6,
};

#define MAX_TABLE_IFD_DISP_HP  7
const uint16_t TABLE_PAR_IFD_reg_disp_HP[MAX_TABLE_IFD_DISP_HP] =
{
    IFD_TEMP_reg_disp_HP_0,
    IFD_TEMP_reg_disp_HP_1,
    IFD_TEMP_reg_disp_HP_2,
    IFD_TEMP_reg_disp_HP_3,
    IFD_TEMP_reg_disp_HP_4,
    IFD_TEMP_reg_disp_HP_5,
    IFD_TEMP_reg_disp_HP_6,
};


#define STEAMER_TCO_FAUL_TIMER_LOAD  PR_dTIME_1MIN

uint8_t steamer_heat_up_status;
uint16_t steamer_tco_fault_timer;
bit fl_rise_stm_tco_fault_alm;
static uint8_t stm_der_max;

//vedere se serve
void STEAMER_ini ()
{
    steamer_tco_fault_timer = STEAMER_TCO_FAUL_TIMER_LOAD;
    fl_rise_stm_tco_fault_alm = 0;
    steamer_heat_up_status = 0;
    stm_der_max = 0;
}

/* Funzione di ritorno della massima derivata in heat up dello steamer
* 
*/
uint8_t STEAMER_heat_up_der_max(void)
{
    return (stm_der_max);
}

void STEAMER_heat_up_rst_der_max()
{
    stm_der_max = 0;
}

/*
 * Dall'esterno è possibile solo resettare l'allamere,i criteri per lo scatto
 * sono definiti dal controllo dello steamer.
 */
void STEAMER_rst_safety_valve_alm()
{
    if (EeUserPar.alm_ee.single_alm.steamer_sty_valve == 1)
        DATAEE_update_param(IDX_PAR_STM_SFTY_VALVE,0);
}

bit STEAMER_get_safety_valve_alm()
{
    return (EeUserPar.alm_ee.single_alm.steamer_sty_valve);
}

uint16_t STEAMER_rq_temp_set()
{
    return (rq_ifd_temp_set);
}

#define KP_STEAMER  12//10//7

//questa funzione genera un evento trigger per la definizione di RTU vaporizzatore
uint8_t STEAMER_heat_up(uint8_t heat_up_mode, uint16_t heat_up_set_point)
{
    static uint8_t error_amplifier_hot, error_amplifier_norm_power , error_amplifier_high_power;
	static uint8_t error_amplifier_very_hot;
    static uint16_t der_steamer_filtered;
    //static uint8_t status;
    
    rq_ifd_temp_set = heat_up_set_point;
    
    ADC_set_der_time(DER_CALC_TIME_960MS);
    
    //derivata non può mai essere negativa o sputtata tutti i conti.
    if (ADC_GetFilteredDer(STEAMER_DER) < 0 || DER_OK != ADC_GetFilteredDer(DER_STATUS))
    {
        der_steamer_filtered = 0;
    }
    else
    {
        der_steamer_filtered = ADC_GetFilteredDer(STEAMER_DER);
        
        if (der_steamer_filtered > stm_der_max)
            stm_der_max = der_steamer_filtered;
    }
    
    //condizione di sicurezza
    if (ADC_GetFilteredValue(STEAMER) > TEMP_160C)
    {
        heat_up_mode = STEAMER_HEATING_COMPLETE;
        wait_for_low_der = 1;
    }
    
    switch (heat_up_mode)
    {
        //cotrollo di sicurezza sulla temperatura dello steamer.
        case HEATUP_COLD_START:
            
            //controllo a stima della zona TCO dello steamer. Costante Kp verificata sperimentalmente
            if (heat_up_set_point > (ADC_GetFilteredValue(STEAMER) + (der_steamer_filtered*KP_STEAMER)) )
            {
                steamer_heat_up_status = STEAMER_HEATING_PROGRESS;
                
                //tappo derivativo. Lo steamer con tensioni fino a 240V raggiunge al max 48pt di derivata.
                if (der_steamer_filtered < 48)
                    TRIAC_steamer_power_idx (POW_100PC);
                else
                    TRIAC_steamer_power_idx (POW_60PC);
            }
            else
            {
                steamer_heat_up_status = STEAMER_HEATING_COMPLETE;
                wait_for_low_der = 1;
                TRIAC_steamer_power_idx (POW_0PC);
            }
        break;

        case HEATUP_WARM_START:
            
            //controllo a stima della zona TCO dello steamer. Costante Kp verificata sperimentalmente
            if (heat_up_set_point > (ADC_GetFilteredValue(STEAMER) + (der_steamer_filtered*KP_STEAMER)) )
            {
                steamer_heat_up_status = STEAMER_HEATING_PROGRESS;
                
                //tappo derivativo. Lo steamer con tensioni fino a 240V raggiunge al max 48pt di derivata.
                if (SYS_POW_RANK_get_class() < SYSTEM_HIGH_POWER)
                    TRIAC_steamer_power_idx (POW_60PC);
                else
                    TRIAC_steamer_power_idx (POW_40PC);
            }
            else
            {
                steamer_heat_up_status = STEAMER_HEATING_COMPLETE;
                wait_for_low_der = 1;
                TRIAC_steamer_power_idx (POW_0PC);
            }
            
        break;

        case HEATUP_HOT_START: 
                        
            //controllo a stima della zona TCO dello steamer. Costante Kp verificata sperimentalmente
            if (heat_up_set_point > (ADC_GetFilteredValue(STEAMER) + (der_steamer_filtered*KP_STEAMER)) )
            {
                steamer_heat_up_status = STEAMER_HEATING_PROGRESS;
                
                //tappo derivativo. Lo steamer con tensioni fino a 240V raggiunge al max 48pt di derivata.
                if (SYS_POW_RANK_get_class() < SYSTEM_HIGH_POWER)
                    TRIAC_steamer_power_idx (POW_60PC);//(POW_40PC);
                else
                    TRIAC_steamer_power_idx (POW_40PC);//(POW_20PC);
            }
            else
            {
                steamer_heat_up_status = STEAMER_HEATING_COMPLETE;
                wait_for_low_der = 1;
                TRIAC_steamer_power_idx (POW_0PC);
            }

        break;
    
        default:
            heat_up_mode = HEATUP_COLD_START;
        break;
    }
    
//-------------- Gestione timer TCO steamer FAULT -----------------------------    
    
    if (steamer_tco_fault_timer != 0 && GET_Sw100msTIC())
        steamer_tco_fault_timer --;
    
    //check del tempo max di riscaldamento caldaia IFD prima di generare TCO fault
    if (steamer_tco_fault_timer == 0)
    {
        steamer_heat_up_status = STEAMER_HEATING_ERROR;
        fl_rise_stm_tco_fault_alm = 1;
    }
    else
        fl_rise_stm_tco_fault_alm = 0;
    
    //a completamento della fase di riscaldamento provvedo a rigenerare il timer di TCO fault
    if (steamer_heat_up_status == STEAMER_HEATING_COMPLETE)
         steamer_tco_fault_timer = STEAMER_TCO_FAUL_TIMER_LOAD;
    
//-----------------------------------------------------------------------------
    
    return (steamer_heat_up_status);
}
    
    
//Funzionamento normale della caldaia, selezionare modo e temperatura a cui puntare
void STEAMER_run (uint8_t mode, uint16_t temp_set_point)
{
    #define RELOAD_FULL_POW_TIMER   PR_dTIME_2SEC
    #define MAX_DER_AFTER_HEAT_UP   7
    #define LOAD_SAFETY_VALVE_TIMER PR_dTIME_3SEC
    
    uint16_t tmp_err_adc;
    uint8_t i;
    
    static uint16_t stima_tco_temp;
    static uint16_t der_steamer_filtered;
    static uint8_t max_full_pow_timer;
    static uint8_t safety_valve_timer;
    
    ADC_set_der_time(DER_CALC_TIME_960MS);
    
    rq_ifd_temp_set = temp_set_point;
    
    //derivata non può mai essere negativa o sputtata tutti i conti.
    if (ADC_GetFilteredDer(STEAMER_DER) < 0 || DER_OK != ADC_GetFilteredDer(DER_STATUS))
    {
        der_steamer_filtered = 0;
    }
    else
        der_steamer_filtered = ADC_GetFilteredDer(STEAMER_DER);
    
    
    tmp_err_adc = temp_set_point - ADC_GetFilteredValue(STEAMER);
            
    //tappo per riscaldamento. Mai scaldare se Tset point è minore di Tact steamer
    if (ADC_GetFilteredValue(STEAMER) >= temp_set_point)
        mode = STEAMER_DISABLE;

    switch (mode)
    {
        case STEAMER_DISABLE:
            TRIAC_steamer_power_idx (POW_0PC);
        break;

        case STEAMER_KEEP_RTU_CRTL:

            if (wait_for_low_der == 1)
            {
                if (der_steamer_filtered < MAX_DER_AFTER_HEAT_UP)
                    wait_for_low_der = 0;
                else
                    TRIAC_steamer_power_idx(POW_0PC);
            }
            else
            {
                if (tmp_err_adc >= TABLE_PAR_IFD_reg_rtu[MAX_TABLE_IFD_REG_RTU-1] )
                {   
                    TRIAC_steamer_power_idx (POW_100PC);
                }
                else
                {
                    for (i=0; tmp_err_adc >= TABLE_PAR_IFD_reg_rtu[i]; i++);

                    if (i > (MAX_TABLE_IFD_REG_RTU-1))
                        i = 0;
                    
                    TRIAC_steamer_power_idx(i);
                }
            }
        break;
            
        case STEAMER_DISP_CRTL:
            
            //Check for safety valve issues ------------------------------------
            if (ADC_GetFilteredValue(STEAMER) > TEMP_165C)
            {
                if (safety_valve_timer != 0 && GET_Sw100msTIC())
                    safety_valve_timer --;
                
                if(safety_valve_timer == 0)
                {
                    if (EeUserPar.alm_ee.single_alm.steamer_sty_valve == 0)
                        DATAEE_update_param(IDX_PAR_STM_SFTY_VALVE,1);
                }
            }
            else
            {
                safety_valve_timer = LOAD_SAFETY_VALVE_TIMER;
            }
            //------------------------------------------------------------------
            if (SYS_POW_RANK_get_class() < SYSTEM_HIGH_POWER)
            {
                if (tmp_err_adc >= TABLE_PAR_IFD_reg_disp[MAX_TABLE_IFD_DISP-1] )
                {   
                    TRIAC_steamer_power_idx (POW_100PC);
                }
                else
                {
                    for (i=0; tmp_err_adc >= TABLE_PAR_IFD_reg_disp[i]; i++);

                    if (i == POW_100PC && der_steamer_filtered > 0)
                        i = POW_80PC;

                    if (temp_set_point < (ADC_GetFilteredValue(STEAMER) + (der_steamer_filtered*KP_STEAMER )) )
                    {
                        if (i != 0)
                            i -= 1;
                    }
                    TRIAC_steamer_power_idx (i);
                }                
            }
            else
            {
                if (tmp_err_adc >= TABLE_PAR_IFD_reg_disp_HP[MAX_TABLE_IFD_DISP_HP-1] )
                {   
                    TRIAC_steamer_power_idx (POW_80PC);
                }
                else
                {
                    for (i=0; tmp_err_adc >= TABLE_PAR_IFD_reg_disp[i]; i++);

                    if ( i == POW_100PC)
                        i = POW_80PC;

                    if (temp_set_point < (ADC_GetFilteredValue(STEAMER) + (der_steamer_filtered*KP_STEAMER )) )
                    {
                        if (i != 0)
                            i -= 1;
                    }
                    TRIAC_steamer_power_idx (i);
                }                
            }
        break;
        
        case STEAMER_HARD_CRTL:
            
            if (ADC_GetFilteredValue(STEAMER) < temp_set_point) 
            {
                if (SYS_POW_RANK_get_class() < SYSTEM_HIGH_POWER)
                    TRIAC_steamer_power_idx (POW_100PC);
                else
                    TRIAC_steamer_power_idx (POW_80PC);
            }
            else
                TRIAC_steamer_power_idx (POW_0PC);
            
        break;

        default :
            mode = STEAMER_DISABLE;
            break;
    }
}

/*
 * Monitor di stato relativo agli NTC esterni e su pcb facenti capo al vaporizzatore
 */
uint8_t STEAMER_get_alm ()
{
    #define STEAMER_SHORT_NTC_VALUE 1000
    #define STEAMER_OPEN_NTC_VALUE  30

    #define STEAMER_MAX_TEMP        TEMP_200C//TEMP_170C
    #define STEAMER_RST_TEMP        TEMP_160C
    
    #define STEAMER_TRIAC_MAX_TEMP  STEAMER_TRIAC_SET_ALM
    #define STEAMER_TRIAC_RST_TEMP  STEAMER_TRIAC_RST_ALM
        
    union 
    {
        uint8_t all_alm;
        struct
        {
            uint8_t ntc_overheat:1;
            uint8_t ntc_fault:1;
            uint8_t ntc_pcb_overheat:1;
            uint8_t ntc_pcb_fault:1;
            uint8_t safety_valve_issue:1;
            uint8_t tco_fault:1;
        }single_alm;
    }steamer_alm_type;

    static union
    {
        uint8_t all_memory;
        struct
        {
            uint8_t steamer_ntc:1;
            uint8_t steamer_ntc_pcb:1;
        }single_mem;
    }event_mem;
    
    steamer_alm_type.all_alm = 0;
    //event_mem.all_memory = 0;
    
//Check NTC heater out --------------------------------------------------------
    if (ADC_GetFilteredValue(STEAMER) < STEAMER_SHORT_NTC_VALUE && ADC_GetFilteredValue(STEAMER) > STEAMER_OPEN_NTC_VALUE)
    {
        if (ADC_GetFilteredValue(STEAMER) > STEAMER_MAX_TEMP)
        {
            event_mem.single_mem.steamer_ntc = 1;
            steamer_alm_type.single_alm.ntc_overheat = 1;
        }
        else
        {
            if (event_mem.single_mem.steamer_ntc)
            {
                if (ADC_GetFilteredValue(STEAMER) > STEAMER_RST_TEMP)
                    steamer_alm_type.single_alm.ntc_overheat = 1;
                else
                    event_mem.single_mem.steamer_ntc = 0;
            }
            else
                steamer_alm_type.single_alm.ntc_overheat = 0;
        }
    }
    //short/open circuit
    else
    {
        steamer_alm_type.single_alm.ntc_fault = 1;
    }

//Check NTC su pcb triac caldaia IFD ----------------------------------------
    if (ADC_GetFilteredValue(PCB_NTC_STEAMER) < STEAMER_SHORT_NTC_VALUE && ADC_GetFilteredValue(PCB_NTC_STEAMER) > STEAMER_OPEN_NTC_VALUE)
    {
        if (ADC_GetFilteredValue(PCB_NTC_STEAMER) > STEAMER_TRIAC_MAX_TEMP)
        {
            event_mem.single_mem.steamer_ntc_pcb = 1;
            steamer_alm_type.single_alm.ntc_pcb_overheat = 1;
        }
        else
        {
            if (event_mem.single_mem.steamer_ntc_pcb == 1)
            {
                if (ADC_GetFilteredValue(PCB_NTC_STEAMER) > STEAMER_TRIAC_RST_TEMP)
                    steamer_alm_type.single_alm.ntc_pcb_overheat = 1;
                else
                    event_mem.single_mem.steamer_ntc_pcb = 0;
            }
            else
                steamer_alm_type.single_alm.ntc_pcb_overheat = 0;
        }
    }
    //short/open circuit
    else
    {
        //steamer_alm_type.single_alm.ntc_fault = 1;
        steamer_alm_type.single_alm.ntc_pcb_fault = 1;
    }
    
    if (EeUserPar.alm_ee.single_alm.steamer_sty_valve)
        steamer_alm_type.single_alm.safety_valve_issue = 1;
    else
        steamer_alm_type.single_alm.safety_valve_issue = 0;

    //check for tco fault
    if (fl_rise_stm_tco_fault_alm)
        steamer_alm_type.single_alm.tco_fault = 1;
    else
        steamer_alm_type.single_alm.tco_fault = 0;
    
    return(steamer_alm_type.all_alm);
}




