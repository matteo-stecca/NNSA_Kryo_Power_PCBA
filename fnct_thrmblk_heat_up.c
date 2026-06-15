
//funzione per la gestione della fase di heat up del thermoblock fino a rtu

#include "fnct_thrmblk_heat_up.h"
#include "mcc_generated_files/mcc.h"
#include "external_ntc_table.h"
#include "thermoblock_mng.h"
#include "model_config.h"
#include "coffee_fnct.h"
#include "triac_mng.h"
#include "system_tic.h"

uint8_t heat_up_phase;

void HEATER_heat_up()
{
    #define WAIT_FOR_VALID_DATA  0    
    #define CHECK_CONDITIONS     1
    #define START_COLD           2
    #define START_WARM           3
    #define START_SPEC_HEAT_CRTL 4   

    static uint16_t rq_heat_up_sp;
    
    switch (heat_up_phase)
    {
        case WAIT_FOR_VALID_DATA:
            if (model_cfg.thrblk_heatup_warm_sp != 0 && model_cfg.thrblk_heatup_cold_sp != 0)
                heat_up_phase = CHECK_CONDITIONS;
        break;
        
        case CHECK_CONDITIONS: 
            //check per derivata bassa, quasi nulla per abilitare controllo heat up a calore specifico.
            //attendo la condizione 
            if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_87C)
            {
                if (ADC_GetFilteredDer(HEATER_OUT_DER) <= 2 && ADC_GetFilteredDer(HEATER_OUT_DER) >= -2)
                {
                    if (ADC_GetFilteredValue(HEATER_OUT) < TEMP_50C)
                        rq_heat_up_sp = model_cfg.thrblk_heatup_cold_sp;
                    else
                        rq_heat_up_sp = model_cfg.thrblk_heatup_warm_sp;
                        
                    heat_up_phase = START_SPEC_HEAT_CRTL;
                }                
            }
            else
            {
                heat_up_phase = COMPLETE;
            }
            
        break;

        //qua viene eseguito il controllo di heat up utilizzando un controllo che tiene condo del 
        //calore specifico dell'assieme caldaia e determine ed esegue il tempo di FULL POWER
        //per innalzare di TOT gradi (differenziale Tstop - Tstart) la caldaia
        case START_SPEC_HEAT_CRTL:
            //if(NEW_HEATING_COMPLETE == THRMBLK_heat_up_new(ADC_GetFilteredValue(HEATER_OUT),rq_heat_up_sp, CHEAT_OF_COURSE_YES))
            if(NEW_HEATING_COMPLETE == THRMBLK_heat_up_new(ADC_GetFilteredValue(HEATER_OUT),rq_heat_up_sp, CHEAT_SURE_NO))
                heat_up_phase = COMPLETE;
        break;
        
        case COMPLETE:
            heat_up_phase = WAIT_FOR_VALID_DATA;
            break;

        default:
            heat_up_phase = WAIT_FOR_VALID_DATA;
            break;
    }
    
    #undef WAIT_FOR_VALID_DATA      
    #undef CHECK_CONDITIONS    
    #undef START_COLD           
    #undef START_WARM           
    #undef START_SPEC_HEAT_CRTL    
    #undef COMPLETE             
}

uint8_t GET_heater_heatup_sts()
{
    return (heat_up_phase);   
}