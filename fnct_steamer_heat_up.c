/*
* funzione per la gestione della fase di heat up del thermoblock fino a rtu
*/

#include "fnct_steamer_heat_up.h"
#include "mcc_generated_files/mcc.h"
#include "external_ntc_table.h"
#include "steamer_mng.h"
#include "system_tic.h"

uint8_t return_steamer_status;
uint8_t steamer_heat_up_phase;

void STEAMER_to_rtu_ini()
{
    steamer_heat_up_phase = 0;
}

/*
 * Porta lo steamer da qualsiasi temperatura iniziale a RTU
 */
void STEAMER_to_rtu()
{
    #define CHECK_CONDITIONS    0    
    #define COLD                1
    #define WARM                2
    #define HOT                 3
    #define WAIT_FOR_GO_TEMP    4
    #define COMPLETE            5

    #define LOAD_MAX_HEATUP_TIMER 150

    static uint16_t rq_heat_up_sp;
    static uint16_t rq_heat_up_not_cold;
    static uint8_t max_heatup_time;
    
    
    if (GET_Sw100msTIC() && max_heatup_time != 0)
        max_heatup_time --;
    
    switch (steamer_heat_up_phase)
    {
        case CHECK_CONDITIONS: 
            
            rq_heat_up_sp = TEMP_115C; //TEMP_125C; 
            rq_heat_up_not_cold = TEMP_120C; //TEMP_145C;
            max_heatup_time = LOAD_MAX_HEATUP_TIMER;
            STEAMER_heat_up_rst_der_max();
            
            //partenza da freddi
            if (ADC_GetFilteredValue(STEAMER) < TEMP_50C)
            {
                steamer_heat_up_phase = COLD;
            }
            //partenza da tiepidi o caldi
            else
            {   
//                if      (ADC_GetFilteredValue(STEAMER) >= TEMP_50C && ADC_GetFilteredValue(STEAMER) < TEMP_110C) steamer_heat_up_phase = WARM;
//                else if (ADC_GetFilteredValue(STEAMER) >= TEMP_110C && ADC_GetFilteredValue(STEAMER) < TEMP_135C) steamer_heat_up_phase = HOT;
//                else if (ADC_GetFilteredValue(STEAMER) >= TEMP_135C/*TEMP_120C*/) steamer_heat_up_phase = WAIT_FOR_GO_TEMP;
                
                if      (ADC_GetFilteredValue(STEAMER) >= TEMP_50C && ADC_GetFilteredValue(STEAMER) < TEMP_100C) steamer_heat_up_phase = WARM;
                else if (ADC_GetFilteredValue(STEAMER) >= TEMP_100C && ADC_GetFilteredValue(STEAMER) < TEMP_110C) steamer_heat_up_phase = HOT;
                else if (ADC_GetFilteredValue(STEAMER) >= TEMP_110C/*TEMP_120C*/) steamer_heat_up_phase = WAIT_FOR_GO_TEMP;                
            }

        break;

        case COLD: 
            if (STEAMER_HEATING_COMPLETE == STEAMER_heat_up(HEATUP_COLD_START, rq_heat_up_sp))
                steamer_heat_up_phase = WAIT_FOR_GO_TEMP;
        break;

        case WARM:
            if (STEAMER_HEATING_COMPLETE == STEAMER_heat_up(HEATUP_WARM_START, rq_heat_up_not_cold))
                steamer_heat_up_phase = WAIT_FOR_GO_TEMP;
        break;
        
        case HOT:
            if (STEAMER_HEATING_COMPLETE == STEAMER_heat_up(HEATUP_HOT_START, rq_heat_up_not_cold))
                steamer_heat_up_phase = WAIT_FOR_GO_TEMP;
        break;

        //aspettiamo di vedere una temperatura almeno superiori a 100°C
        case WAIT_FOR_GO_TEMP:
            if (ADC_GetFilteredValue(STEAMER) < TEMP_95C && max_heatup_time != 0)
                //STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C); 
                STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C); 
            else
                steamer_heat_up_phase = COMPLETE;
        break;

        case COMPLETE:
        break;

        default:
            steamer_heat_up_phase = CHECK_CONDITIONS;
        break;
    }
    
    if (steamer_heat_up_phase != COMPLETE) return_steamer_status = STEAMER_HEATUP_PROGRESS;
    else if (steamer_heat_up_phase == COMPLETE) return_steamer_status = STEAMER_HEATUP_COMPLETE;
}

/*
 * Restituisce lo stato di avanzamento del riscaldamento steamer
 */
uint8_t GET_steamer_heatup_sts()
{
    return (return_steamer_status);   
}
