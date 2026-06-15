
#include "system_power_ranking.h"
#include "mcc_generated_files/mcc.h"
#include "model_config.h"
#include "eeprom_mng.h"
#include "system_tic.h"
#include "ZERO_crossing.h"
#include "Debug.h"
#include "machine_status.h"



//Local variables
uint8_t system_power_rank;
uint16_t mains_filterd_value;

/******************************************************************************
 * Funzione di inizializzazione
 *****************************************************************************/
void SYS_POW_RANK_init ()
{
    system_power_rank = SYSTEM_NORMAL_POWER;
}

/******************************************************************************
 * Restituisce la classe di potenza del sistema filtrata
 *****************************************************************************/
uint8_t SYS_POW_RANK_get_class ()
{
    return (system_power_rank);
}

/******************************************************************************
 *  Restituisce il valore della tensione di alimentazione rilevato 
 *****************************************************************************/
uint16_t SYS_POW_RANK_get_peak_value()
{
//    if (mains_filterd_value <= VOLT_200)
//        return (mains_filterd_value >> 1)+2;
//    else
//        return (mains_filterd_value >> 1);
    
    return (mains_filterd_value >> 1);    
}

/******************************************************************************
 * To be put on the main loop
 *****************************************************************************/
void SYS_POW_RANK_run ()
{
    uint16_t low_power_limit;
    uint16_t high_power_limit;
    uint16_t monster_power_limit;
       
    low_power_limit = (NOMINAL_SUPPLY_VOLTAGE - ((NOMINAL_SUPPLY_VOLTAGE * 5)/100) ); //< limite -5% rispetto al valore nominale di tensione
    high_power_limit = (NOMINAL_SUPPLY_VOLTAGE + ((NOMINAL_SUPPLY_VOLTAGE * 5)/100) ); //< limite +5% rispetto al valore nominale di tensione
    monster_power_limit = (NOMINAL_SUPPLY_VOLTAGE + ((NOMINAL_SUPPLY_VOLTAGE * 10)/100) ); //< sopra il 10% rispetto al valore nominale di tensione
    
    mains_filterd_value = ADC_GetFilteredValue(SUPPLY_VOLTAGE);
    
    //---------------------------------------------------------------------------
    //Detection condizione Brasile 220V/60Hz oppure Korea 220V/60Hz
    if(NOMINAL_SUPPLY_VOLTAGE == VOLT_230 && ZEROX_get_system_freq() == HZ_60 && mains_filterd_value <= VOLT_225)
    {
        if (mains_filterd_value < low_power_limit)
        {
            system_power_rank = SYSTEM_LOW_POWER;
        }
        else if (mains_filterd_value >= low_power_limit && mains_filterd_value < high_power_limit)
        {
            system_power_rank = SYSTEM_LOW_POWER;
        }
        else if (mains_filterd_value >= high_power_limit && mains_filterd_value < monster_power_limit)
        {
            system_power_rank = SYSTEM_NORMAL_POWER;
        }
        else if (mains_filterd_value >= monster_power_limit)
        {
            system_power_rank = SYSTEM_NORMAL_POWER;
        }
        else
            system_power_rank = SYSTEM_NORMAL_POWER;
    }
    else
    {
        if (mains_filterd_value < low_power_limit)
        {
            system_power_rank = SYSTEM_LOW_POWER;
        }
        else if (mains_filterd_value >= low_power_limit && mains_filterd_value < high_power_limit)
        {
            system_power_rank = SYSTEM_NORMAL_POWER;
        }
        else if (mains_filterd_value >= high_power_limit && mains_filterd_value < monster_power_limit)
        {
            system_power_rank = SYSTEM_HIGH_POWER;
        }
        else if (mains_filterd_value >= monster_power_limit)
        {
            system_power_rank = SYSTEM_AB_NORMAL_POWER;
        }
        else
            system_power_rank = SYSTEM_NORMAL_POWER;
    }
}

//gestione del salvataggio dell'indice di potenza del sistema e del valore grezzo di tensione in ingresso
void SYS_POW_RANK_ee ()
{
    //Aggiornamento in eeprom dei valori di potenza del sistema. 
    if (SYS_POW_RANK_get_peak_value() > 200) 
    {
        //aggiornamento effettuato solo se il valore attuale differisce da quello già presente in eeprom
        if (SYS_POW_RANK != SYS_POW_RANK_get_class())
        {
            DATAEE_update_param(IDX_SYS_POW_RANK, SYS_POW_RANK_get_class()); //< salvataggio classe potenza sistema
            DATAEE_update_param(IDX_SYS_MAINS_VALUE, SYS_POW_RANK_get_peak_value()); //< salvataggio valore grezzo di tensione
        }
    }
}

