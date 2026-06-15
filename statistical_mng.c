/**
 * @file:   statistical_mng.c
 * @brief:  high level statistics manager. Increase ram counter and lunch eeprom write
 * @author: Matteo Stecca
 *
 */

///Include files list
#include "statistical_mng.h"
#include "flowmeter_mng.h"
#include "mcc_generated_files/mcc.h"
#include "eeprom_mng.h"

bit rq_update_stat;
bit rq_update_bev_qty;
uint8_t param_to_update;

uint16_t coffee_pulses_to_be_saved;
uint16_t ifd_pulses_to_be_saved;
uint16_t clean_pulses_to_be_saved;

/*
 * Prende in carico la richiesta di aggiornamento parametri / dati statistici
 */
void STATISTICS_rq_update (uint8_t param)
{
    rq_update_stat = 1;
    param_to_update = param;
}

/*
 * collezione richiesta di programmazione lunghezza bevanda
 */
void STATISTICS_rq_prog_bev_qty ()
{
    rq_update_bev_qty = 1;
}

void STATISTICS_cof_wat_pulses_buff(uint16_t tmp_cof_wat_pulses)
{
    coffee_pulses_to_be_saved = tmp_cof_wat_pulses;
}

void STATISTICS_ifd_wat_pulses_buff(uint16_t tmp_ifd_wat_pulses)
{
    ifd_pulses_to_be_saved = tmp_ifd_wat_pulses;
}

void STATISTICS_clean_wat_pulses_buff(uint16_t tmp_clean_wat_pulses)
{
    clean_pulses_to_be_saved = tmp_clean_wat_pulses;
}

//------------------------------------------------------------------------------
///
/// lancia l'aggiornamento dei paraemtri richiesti in eeprom. Da eseguire in RTU
/// @param ParamName
/// @return none
//------------------------------------------------------------------------------
void STATISTICS_exec_update ()
{
    if (rq_update_stat == 1) //devo aggiornare qualche parametro, vediamo quale
    {
        rq_update_stat = 0;
            
        switch (param_to_update)
        {
            case UPDATE_ABS_CNT_ESPRESSO_COF:
                //nel caso di allarme bolla intervenuto, viene cancellata la richista di programmazione bevanda.
                if(FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                    rq_update_bev_qty = 0;
                
                DATAEE_update_stat(IDX_ABS_WATER_COF_QTY, coffee_pulses_to_be_saved);
                DATAEE_update_stat(IDX_REL_WATER_COF_QTY, coffee_pulses_to_be_saved);        
                
                if (coffee_pulses_to_be_saved >= (INC_COFFEE_LOW_LIMIT-10))
                    DATAEE_update_stat(IDX_ABS_CNT_ESPRESSO_COF_TOT, 1);
                
                if (coffee_pulses_to_be_saved >= INC_COF_NORM_MIN_LIMIT && coffee_pulses_to_be_saved <= INC_COF_NORM_MAX_LIMIT)
                {
                    if (rq_update_bev_qty == 1) //gestione richiesta programmazione bevanda
                    {
                        rq_update_bev_qty = 0;
                        DATAEE_update_param(IDX_PAR_ESPRESSO_COFFEE, coffee_pulses_to_be_saved);
                    }
                }
                else
                {
                    //Richiesta programmazione bevanda ma siamo fuori dai limiti max e min
                    if (rq_update_bev_qty == 1)
                    {
                        rq_update_bev_qty = 0;
                        
                        if (coffee_pulses_to_be_saved < INC_COF_NORM_MIN_LIMIT)
                            DATAEE_update_param(IDX_PAR_ESPRESSO_COFFEE,INC_COF_NORM_MIN_LIMIT);
                        else
                            DATAEE_update_param(IDX_PAR_ESPRESSO_COFFEE,INC_COF_NORM_MAX_LIMIT);
                    }
                }
                coffee_pulses_to_be_saved = 0;
            break;
            
            case UPDATE_ABS_CNT_LONG_COF:
                //nel caso di allarme bolla intervenuto, viene cancellata la richista di programmazione bevanda.
                if(FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                    rq_update_bev_qty = 0;
                
                DATAEE_update_stat(IDX_ABS_WATER_COF_QTY, coffee_pulses_to_be_saved);
                DATAEE_update_stat(IDX_REL_WATER_COF_QTY, coffee_pulses_to_be_saved);        
                
                if (coffee_pulses_to_be_saved >= (INC_COFFEE_LOW_LIMIT-10))
                    DATAEE_update_stat(IDX_ABS_CNT_LONG_COF_TOT, 1);
                
                if (coffee_pulses_to_be_saved >= INC_COF_LONG_MIN_LIMIT && coffee_pulses_to_be_saved <= INC_COF_LONG_MAX_LIMIT)
                {
                    if (rq_update_bev_qty == 1) //gestione richiesta programmazione bevanda
                    {
                        rq_update_bev_qty = 0;
                        DATAEE_update_param(IDX_PAR_LONG_COFFEE, coffee_pulses_to_be_saved);
                    }
                }
                else
                {
                    //Richiesta programmazione bevanda ma siamo fuori dai limiti max e min
                    if (rq_update_bev_qty == 1)
                    {
                        rq_update_bev_qty = 0;
                        
                        if (coffee_pulses_to_be_saved < INC_COF_LONG_MIN_LIMIT)
                            DATAEE_update_param(IDX_PAR_LONG_COFFEE,INC_COF_LONG_MIN_LIMIT);
                        else
                            DATAEE_update_param(IDX_PAR_LONG_COFFEE,INC_COF_LONG_MAX_LIMIT);
                    }
                }
                coffee_pulses_to_be_saved = 0;
            break;
            
//            case UPDATE_ABS_CNT_HOT_FOAM:
//                DATAEE_update_stat(IDX_REL_WATER_IFD_QTY, ifd_pulses_to_be_saved);
//                DATAEE_update_stat(IDX_ABS_WATER_IFD_QTY, ifd_pulses_to_be_saved);
//                
//                if (ifd_pulses_to_be_saved > INC_IFD_LOW_LIMIT)
//                {
//                    DATAEE_update_stat(IDX_ABS_CNT_MILK_TOT, 1);
//                    }                    
//                ifd_pulses_to_be_saved = 0;
//            break;
            
            case UPDATE_ABS_CNT_CAPPUCCINO:
                //nel caso di allarme bolla intervenuto, viene cancellata la richista di programmazione bevanda.
                if(FLOWMETER_alarm_status() != FLUX_NO_ERROR)
                    rq_update_bev_qty = 0;
                
                DATAEE_update_stat(IDX_REL_WATER_IFD_QTY, ifd_pulses_to_be_saved);
                DATAEE_update_stat(IDX_ABS_WATER_IFD_QTY, ifd_pulses_to_be_saved);
                DATAEE_update_stat(IDX_ABS_WATER_COF_QTY, coffee_pulses_to_be_saved);
                DATAEE_update_stat(IDX_REL_WATER_COF_QTY, coffee_pulses_to_be_saved); 
                                
                if (ifd_pulses_to_be_saved >= INC_IFD_LOW_LIMIT)
                {
                    //DATAEE_update_stat(IDX_ABS_CNT_CAPPUCCINO_TOT, 1);
                    DATAEE_update_stat(IDX_ABS_CNT_MILK_TOT, 1);
                }
                
                if(rq_update_bev_qty != 0)
                {
                    rq_update_bev_qty = 0;
                    
                    //dentro range programmazione parte caffè
                    if (coffee_pulses_to_be_saved > INC_COF_NORM_MIN_LIMIT && coffee_pulses_to_be_saved <= INC_COF_NORM_MAX_LIMIT)
                    {
                        DATAEE_update_param(IDX_PAR_CAP_WAT_QTY, coffee_pulses_to_be_saved);
                    }
                    //fuori range programmaziona parte caffè
                    else
                    {
                        if (coffee_pulses_to_be_saved < INC_COF_NORM_MIN_LIMIT)
                            DATAEE_update_param(IDX_PAR_CAP_WAT_QTY, INC_COF_NORM_MIN_LIMIT);
                        else
                            DATAEE_update_param(IDX_PAR_CAP_WAT_QTY, INC_COF_NORM_MAX_LIMIT);
                    }
                }
                
                coffee_pulses_to_be_saved = 0;
                ifd_pulses_to_be_saved = 0;    
            break;            
            
            case UPDATE_ABS_CNT_CLEAN:
                DATAEE_update_stat(IDX_ABS_WATER_CLEAN_QTY, clean_pulses_to_be_saved);
                DATAEE_update_stat(IDX_REL_WATER_CLEAN_QTY, clean_pulses_to_be_saved);
                
                DATAEE_update_stat(IDX_ABS_CNT_CLEAN, 1);
                clean_pulses_to_be_saved = 0;
            break;
            
            case UPDATE_ABS_CNT_DESCALE:
                DATAEE_update_stat(IDX_ABS_CNT_DESCALE_TOT, 1);
            break;
            
            case UPDATE_ABS_CNT_DESCALE_KO:
                DATAEE_update_stat(IDX_ABS_CNT_DESCALE_KO_TOT, 1);
            break;
            
        default:
            break;
        }
    }
}
