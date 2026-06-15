/** 
 * @file:   ALARM_mng.c
 * @brief:  Collettore di tutti gli allarmi presenti. 
 *          Crea anche i byte seriali che vengono usati dalla UART
 * @author: Matteo Stecca
 *
 * Created on January the 13th 2017
 */


#include "mcc_generated_files/mcc.h"
#include "ALARM_mng.h"
#include "thermoblock_mng.h"
#include "steamer_mng.h"
#include "Descale_fnct.h"
#include "flowmeter_mng.h"
#include "ZERO_crossing.h"
#include "system_tic.h"
#include "communication.h"

bit alarm_mng_enable;
/*
 * Primo byte di collezione allarmi.
 */
union
{
    uint8_t all_alm;
    struct 
    {
        uint8_t cof_ntc_out_overheat :1;
        uint8_t cof_ntc_out_fault:1;
        uint8_t cof_ntc_in_overheat:1;
        uint8_t cof_ntc_in_fault:1;
        uint8_t cof_ntc_pcb_overheat:1;
        uint8_t cof_ntc_pcb_fault:1;
        uint8_t stm_ntc_out_overheat:1;
        uint8_t stm_ntc_out_fault:1;
    }single_alm;
}alm_byte0;

/*
 * Secondo byte di collezione allarmi.
 */
union
{
    uint8_t all_alm;
    struct 
    {
        uint8_t stm_ntc_pcb_overheat:1;
        uint8_t stm_ntc_pcb_fault: 1;
        uint8_t pump_block:1;
        uint8_t descale_rq:1;
        uint8_t descale_bad_desc:1;
        uint8_t descale_bad_rinse:1;
        uint8_t supply_freq_error:1;
        uint8_t safety_valve_alm:1;
    }single_alm;
}alm_byte1;

union
{
    uint8_t all_alm;
    struct 
    {
        uint8_t stm_tco_fault:1;
        uint8_t cof_tco_fault:1; 
        uint8_t spi_link_fail:1; 
        uint8_t sensor_pcb_fault:1; 
        uint8_t spare_5:1; 
        uint8_t spare_6:1; 
        uint8_t spare_7:1; 
        uint8_t spare_8:1; 
    }single_alm;
}alm_byte2;

//-----------------------------------------------------------------------------

/*
 * Funzione di inizializzazione
 */
void ALARM_mng_ini ()
{
    alm_byte0.all_alm = 0;
    alm_byte1.all_alm = 0;
    alm_byte2.all_alm = 0;
}

/*
 * Permette di abilitare e disabilitare l'attività del gestore degli allarmi
 * Se disabilitata nessun allarme verrà preso in considerazione
 */
void ALARM_mgn_enable (uint8_t enable_cmd)
{
    if (enable_cmd == ALM_DISABLE)    alarm_mng_enable = ALM_DISABLE;
    else                              alarm_mng_enable = ALM_ENABLE;
}
/*
 * This is the main routine, have to be on the main loop. Spacchetta tutti gli allarmi e li mette in chiaro
 */
void ALARM_mng_run()
{
    uint8_t tmp_thrmblk_get_alm, tmp_steamer_get_alm, tmp_descale_get_alm, tmp_comm_get_alm;
    
    ALARM_mng_ini();
    
    //utilizzo variabili di appoggio per non chiamare continuamente le 
    //funzioni e rendere l'esecuzione del codice più rapida
    tmp_thrmblk_get_alm = THRMBLK_get_alm();
    tmp_steamer_get_alm = STEAMER_get_alm();
    tmp_descale_get_alm = DESCALE_get_alm();
    tmp_comm_get_alm = COMMUNICATION_get_alm();

    if ( (tmp_thrmblk_get_alm & MASK_THRMBLK_OUT_OVERHEAT) == 1)
        alm_byte0.single_alm.cof_ntc_out_overheat = 1;

    if( ((tmp_thrmblk_get_alm & MASK_THRMBLK_OUT_FAULT) >> 1) == 1)
        alm_byte0.single_alm.cof_ntc_out_fault = 1;

    if( ((tmp_thrmblk_get_alm & MASK_THRMBLK_PCB_OVERHEAT) >> 4) == 1)
        alm_byte0.single_alm.cof_ntc_pcb_overheat = 1;

    if( ((tmp_thrmblk_get_alm & MASK_THRMBLK_PCB_FAULT) >> 5) == 1)
        alm_byte0.single_alm.cof_ntc_pcb_fault = 1;
    
    if( ((tmp_thrmblk_get_alm & MASK_THRMBLK_TCO_FAULT) >> 6) == 1)
        alm_byte2.single_alm.cof_tco_fault = 1;
    
    if( ((tmp_steamer_get_alm & MASK_STEAMER_OVERHEAT) >> 0) == 1)
        alm_byte0.single_alm.stm_ntc_out_overheat = 1;
    
    if( ((tmp_steamer_get_alm & MASK_STEAMER_FAULT) >> 1) == 1)
        alm_byte0.single_alm.stm_ntc_out_fault = 1;
    
    if( ((tmp_steamer_get_alm & MASK_STEAMER_PCB_OVERHEAT) >> 2) == 1)
        alm_byte1.single_alm.stm_ntc_pcb_overheat = 1;
        
    if( ((tmp_steamer_get_alm & MASK_STEAMER_PCB_FAULT) >> 3) == 1)
        alm_byte1.single_alm.stm_ntc_pcb_fault = 1;

    if( ((tmp_steamer_get_alm & MASK_STEAMER_SFTY_VALVE_ALM) >> 4) == 1)
        alm_byte1.single_alm.safety_valve_alm = 1;
    
    if( ((tmp_steamer_get_alm & MASK_STEAMER_TCO_FAULT_ALM) >> 5) == 1)
        alm_byte2.single_alm.stm_tco_fault = 1;
    
    if (FLOWMETER_alarm_status() != 0)
        alm_byte1.single_alm.pump_block = 1;
    
    if( ((tmp_descale_get_alm & MASK_DESCALE_RQ_ALM) >> 0) == 1)
        alm_byte1.single_alm.descale_rq = 1;
    
    if( ((tmp_descale_get_alm & MASK_DESCALE_BAD_DESC) >> 1) == 1)
        alm_byte1.single_alm.descale_bad_desc = 1;
        
    if( ((tmp_descale_get_alm & MASK_DESCALE_BAD_RINSE) >> 2) == 1)
        alm_byte1.single_alm.descale_bad_rinse = 1;

    if (ZEROX_get_frq_acq_status() == FREQ_ERROR)
        alm_byte1.single_alm.supply_freq_error = 1;
    
    if ((tmp_comm_get_alm & MASK_COMM_LINK_LOST_ALM) == 1 )
        alm_byte2.single_alm.spi_link_fail = 1;
}

/*
 * Allarmi bloccanti e non rispristinabili
 */
uint8_t ALARM_not_recoverable()
{
    if (alarm_mng_enable == ALM_ENABLE)
    {
        if (alm_byte1.single_alm.stm_ntc_pcb_fault == 1 || alm_byte0.single_alm.cof_ntc_in_fault  == 1  ||
            alm_byte0.single_alm.cof_ntc_out_fault == 1 || alm_byte0.single_alm.cof_ntc_pcb_fault == 1  ||
            alm_byte0.single_alm.stm_ntc_out_fault == 1 || alm_byte1.single_alm.supply_freq_error == 1  || 
            alm_byte2.single_alm.cof_tco_fault == 1     || alm_byte2.single_alm.stm_tco_fault           ||
            alm_byte2.single_alm.spi_link_fail == 1                                                     )
        {
            return (REPAIR_NEEDED);
        }
        else
        {
            return (NO_ALM);
        }
    }
    else
    {
        return (NO_ALM);
    }        
}

/*
 * Allrami bloccanti ad auto ripristino
 */
uint8_t ALARM_get_mid_priority ()
{
    if (alarm_mng_enable == ALM_ENABLE)
    {
        if (alm_byte0.single_alm.cof_ntc_in_overheat == 1 || alm_byte0.single_alm.cof_ntc_out_overheat == 1    || 
            alm_byte0.single_alm.cof_ntc_pcb_overheat == 1 || alm_byte0.single_alm.stm_ntc_out_overheat == 1   ||
            alm_byte1.single_alm.stm_ntc_pcb_overheat == 1)
        {
            return (OVERHEAT_ALM);
        }
        else
        {
            return (NO_OVERHEAT_ALM);    
        }
    }
    else
    {
        return (NO_OVERHEAT_ALM);    
    }
}

/*
 * Questi li giro in seriale
 */
uint8_t ALARM_pubblic_byte0()
{
    return (alm_byte0.all_alm);
}

/*
 * Questi li giro in seriale
 */
uint8_t ALARM_pubblic_byte1()
{
    return (alm_byte1.all_alm);
}

/*
 * Questi li giro in seriale
 */
uint8_t ALARM_pubblic_byte2()
{
    return (alm_byte2.all_alm);
}
        
        
