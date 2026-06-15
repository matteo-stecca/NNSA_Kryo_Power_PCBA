/** 
 * @file  Descale_fnct.c
 * @brief Descaling function. 
 * Circuit descaling funtion. Depending by the machine's usage, descale ratio can 
 * be 70% through IFD 30% coffee or 50% - 50%.
 * @author Matteo Stecca
 */     

///Include file list
#include "mcc_generated_files/mcc.h"
#include "Input_filtering.h"
#include "Descale_fnct.h"
#include "external_ntc_table.h"
#include "thermoblock_mng.h"
#include "steamer_mng.h"
#include "pump_mng.h"
#include "system_tic.h"
#include "triac_mng.h"
#include "flowmeter_mng.h"
#include "eeprom_mng.h"
#include "statistical_mng.h"
#include "led_cfg.h"
#include "Debug.h"
#include "CLEAN_led_mng.h"

 ///local define 
#define DESCALE_KO_LIMIT			0//260
#define RINSE_KO_LIMIT				0//200	// 90%

#define DESCALE_TOT_WAT_1_qty		100 //1300
#define RINSE_TOT_WAT_qty			1700

#define DESCALE_TMBU_1_qty 			60// circa 25ml con pompa parzializzata a 12 su 18
#define MAX_DIP_TRAY_DESC_COUNTER	6

//Tabella relazione durezza acqua VS impulsi per chiamata Deca.
const uint32_t DESCALE_alm_table [5] =
{
  DESCALE0_ALM_qty, //  Descale Water Alm set 1 (350 l)
  DESCALE1_ALM_qty, //  Descale Water Alm set 2 (250 l)
  DESCALE2_ALM_qty, //  Descale Water Alm set 3 (130 l)
  DESCALE3_ALM_qty,	//  Descale Water Alm set 4 (x l)
  DESCALE4_ALM_qty,	//  Descale Water Alm set 5 (x l)    
};

//limite primo lampeggio avvivinamento deca
const uint32_t DESCALE_FAR_alm_table[5]=
{
    DESCALE0_FAR_ALM_qty,            	
    DESCALE1_FAR_ALM_qty,            	
    DESCALE2_FAR_ALM_qty,            	
    DESCALE3_FAR_ALM_qty,				
    DESCALE4_FAR_ALM_qty,		
};

//limite secondo lampeggio avvicinamento deca
const uint32_t DESCALE_NEAR_alm_table[5]=
{
    DESCALE0_NEAR_ALM_qty,            	
    DESCALE1_NEAR_ALM_qty,            	
    DESCALE2_NEAR_ALM_qty,            	
    DESCALE3_NEAR_ALM_qty,				
    DESCALE4_NEAR_ALM_qty,		    
};

//limite sblocco deca per extra eroazioni 
const uint32_t DESCALE_UNLOCK_alm_table[5] =
{
    DESCALE0_UNLOCK_ALM_qty,            	
    DESCALE1_UNLOCK_ALM_qty,            	
    DESCALE2_UNLOCK_ALM_qty,            	
    DESCALE3_UNLOCK_ALM_qty,				
    DESCALE4_UNLOCK_ALM_qty,	    
};

//direttamente collegati a ev_cfg_descale
//numerazione step usati durante i cicli ripeturi 16 volte
typedef enum
{
	DESC_TMBU_LONG = 0,
	DESC_PIPE_LONG_1,
	DESC_WAIT_LONG,
	DESC_PIPE_LONG_2,
	DESC_RESTART_LONG,

	MAX_ITEM_70_30 //this must be the last

}step70_30; ///< enum for the steps used on long repeting phase (16 times)

//numerazione step usati durante i cicli ripeturi 4 volte
typedef enum
{
	DESC_PIPE_SHORT = 0,
	DESC_UNLOAD_SHORT,
	DESC_RESTART_SHORT,

	DESC_SHRT_MAX_STEP_NUM //this must be the last

}stepDefDescaleShort; ///< enum for the step used on short repeting phase till end of water

//numerazione step usati durante il risciacquo
typedef enum
{
	RINSE_TMBU_SHORT = 0,
	RINSE_UNLOAD_SHORT,
	RINSE_PIPE_SHORT,

	RINSE_TMBU_LONG,
	RINSE_PIPE_LONG,

	RINSE_MAX_STEP_NUM //this must be the last

}stepdefrinse; ///< enum for the rinse phase

void descale_phase(void);
void rinse_phase(void);
void DESCALE_visual_mng ();

uint8_t DESCALE_led_mng_for_ifd();
    typedef enum
    {
        DESC_LED_IFD_OFF = 0,
        DESC_LED_IFD_ON,
        DESC_LED_IFD_BLINK_025_HZ,
        DESC_LED_IFD_BLINK_05_HZ,
        DESC_LED_IFD_BLINK_SLOW,
                
        DESC_LED_IFD_LAST
    }e_desc_led_ifd;


uint8_t DESCALE_led_mng_for_coffee();
    typedef enum
    {
        DESC_LED_COFFEE_OFF = 0,
        DESC_LED_COFFEE_ON,
        DESC_LED_COFFEE_BLINK_025_HZ,
        DESC_LED_COFFEE_BLINK_05_HZ,
        DESC_LED_COFFEE_BLINK_SLOW,
        
    }e_desc_led_coffee;

void LED_DESCALE_blink_generator(uint8_t frequency_HZ);
typedef enum
{
    HZ_025 = 1,
    HZ_05,
    HZ_1,
    HZ_0,        
            
    HZ_LAST_ITEM,
}e_hz_led_desc;


uint8_t DESCALE_check_for_alm ();
#define DESCALE_ALM_IFD_SIDE    ((DESCALE_check_for_alm() & 0b00000001) >> 0)
#define DESCALE_ALM_COFFEE_SIDE ((DESCALE_check_for_alm() & 0b00000010) >> 1)
#define DESCALE_NO_ALM          (DESCALE_ALM_IFD_SIDE && DESCALE_ALM_COFFEE_SIDE == 0)

uint32_t DESCALE_calc_water (uint8_t circuit);

#define COFFEE 1
#define IFD    2

//------------ Local variables --------------------------
bit fl_enc_ko_counter;
bit FlStopWaterRqst;
bit fl_desc_reinit;
bit check_for_pipe_disconnection;

uint16_t step_time = 0;
uint16_t general_desc_flux_pulses;

uint8_t circuit;
uint8_t phase;
uint8_t deca_phase;
uint8_t phase_progress;
uint8_t machine_usage;
uint8_t rinse_progress;
uint8_t descale_progress;

static uint16_t descale_pulse_acc_memory;

//**************** Code starts here *******************************************

/*
 * Funzione di inizializzazione della funzione deca.
 */
void DESCALE_ini()
{
    deca_phase = 0;
    phase_progress = 0;
    rinse_progress = 0;
    descale_progress = 0;
    check_for_pipe_disconnection = 1;
}

/*
 * Definisce se la presenza della pippa deca 
 * spedisca la macchina dello stato di deca.
 */
uint8_t DESCALE_get_engage_sts()
{
    return (check_for_pipe_disconnection);
}

/*
 * Resetta il blocco alla funzione deca. 
 * Dopo deca è necessario rimuovere e rimettere la pippa per riabilitare
 * la funzione.
 */
void DESCALE_clear_engage ()
{
    check_for_pipe_disconnection = 0;
}

/*
 * Resistuisce lo stato di avanzamento della funzione deca
 */
uint8_t DESCALE_get_phase ()
{
    return (phase_progress);
}

/*
 * Conteggio globale degli impulsi restituiti dal flux durante tutta la deca.
 */
void DESCALE_get_flowmeter_inc_pulses ()
{
    if (general_desc_flux_pulses < 65535)
        general_desc_flux_pulses += 1;
}

/**
 * Definisce se una deca deve essere ripetuta all'acensione della macchina
 * @return 
 */
uint8_t DESCALE_get_resume_sts()
{
    if(EeUserPar.alm_ee.single_alm.descale_bad_descale || EeUserPar.alm_ee.single_alm.descale_bad_rinse)
        return (DESCALE_RESUME);
    else
        return (DESCALE_NOT_RESUME);
}
//------------------------------------------------------------------------------
///
/// Descale main function
/// @param none
/// @return none
/// @see descale_phase()
/// @see rinse_phase()
//------------------------------------------------------------------------------

#define WAIT_FOR_START          0
#define PHASE_ACID              1
#define PHASE_WAIT_FOR_TANK     2
#define PHASE_RINSE             3
#define PHASE_RELOOP_DECISION   4    
#define PHASE_SET_EEPROM        5
#define PHASE_END               6
#define PHASE_ABORT             7

void DESCALE_run(void)
{
    #define MORE_COFFEE 1
    #define MORE_IFD    0
    
    static uint16_t descale_prev_rinse_pulses;
    static uint16_t eeprom_write_timer;
    #define EEPROM_WRITE_TIMER_LOAD 30 //una scrittura eeprom ogni 5secondi
    
    DESCALE_visual_mng();
    
    ///set up machine usage for descale balancing (70% - 30% or 50% - 50%)
	if      (DESCALE_calc_water(COFFEE) >= (DESCALE_calc_water(IFD) + (DESCALE_calc_water(IFD)>>1) )) machine_usage = MORE_COFFEE;
    else if (DESCALE_calc_water(IFD) >= DESCALE_alm_table[EeUserPar.water_hardness_idx] )             machine_usage = MORE_IFD;
    else                                                                                              machine_usage = MORE_IFD;
    
    STEAMER_run(STEAMER_KEEP_RTU_CRTL,TEMP_70C);
    THRMBLK_run(KEEP_RTU, TEMP_70C);

    switch (deca_phase)
    {
        case WAIT_FOR_START:
            PUMP_ini();            
            CLEAN_set_led_phase(CLEAN_LED_IDLE);
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
            phase_progress = 0;
            general_desc_flux_pulses = 0;
            descale_pulse_acc_memory = 0;
            
            if(EeUserPar.alm_ee.single_alm.descale_bad_descale)
            {
                if (GET_ext_sw_combo() == DESC_WATER_PIPE)
                {
                    if (TRN_SHORT_COFFEE_KEY)
                    {
                        DATAEE_update_param(IDX_PAR_ALARM_BAD_DESCALE, 1);
                        DATAEE_update_param(IDX_PAR_ALARM_BAD_RINSE, 1);

                        deca_phase = PHASE_ACID;
                    }
                }
            }            
            else if (EeUserPar.alm_ee.single_alm.descale_bad_rinse)
            {
                if (GET_ext_sw_combo() == DESC_WATER_PIPE)
                {
                    if (TRN_LONG_COFFEE_KEY)
                    {
                        DATAEE_update_param(IDX_PAR_ALARM_BAD_DESCALE, 0);
                        DATAEE_update_param(IDX_PAR_ALARM_BAD_RINSE, 1);

                        deca_phase = PHASE_RINSE;
                    }
                }
            }
            else
            {
                if (TRN_SHORT_COFFEE_KEY)
                {
                    DATAEE_update_param(IDX_PAR_ALARM_BAD_DESCALE, 1);
                    DATAEE_update_param(IDX_PAR_ALARM_BAD_RINSE, 1);

                    deca_phase = PHASE_ACID;
                }

                if (GET_ext_sw_combo() != DESC_WATER_PIPE)
                    deca_phase = PHASE_ABORT;                
            }
        break;
       
        case PHASE_ACID:
            
            if (GET_ext_sw_combo() != DESC_WATER_PIPE)
                deca_phase = PHASE_WAIT_FOR_TANK;
            
            descale_phase();
            
            if (descale_progress == ACID_PHASE_COMPLETE)
                deca_phase = PHASE_WAIT_FOR_TANK;
        break;

        case PHASE_WAIT_FOR_TANK:
            PUMP_ini();
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
            phase_progress = RINSE_PHASE_WAIT_FOR_START;
            
            //carico dalle eemprom quanti impulsi di rinse erano stati fatti dalla precedente deca, se ce ne sono vuol dire che 
            //la deca precedente non era stata portata a termine con successo
            descale_prev_rinse_pulses = EeStatRelPar.rel_desc_rinse_wat_qty;
            general_desc_flux_pulses = 0;
            
            if (TRN_LONG_COFFEE_KEY && GET_ext_sw_combo() == DESC_WATER_PIPE)
            	deca_phase = PHASE_RINSE;
        break;

        case PHASE_RINSE:
            descale_pulse_acc_memory = descale_prev_rinse_pulses + general_desc_flux_pulses;
                        
            rinse_phase();

            if (eeprom_write_timer != 0 && GET_Sw100msTIC())
                eeprom_write_timer --;
            
            if(eeprom_write_timer == 0)
            {
                DATAEE_update_stat(IDX_REL_DESC_RINSE_WAT_QTY, descale_pulse_acc_memory);
                eeprom_write_timer = EEPROM_WRITE_TIMER_LOAD;
            }
            
            if (rinse_progress == RINSE_PHASE_END)
                deca_phase = PHASE_RELOOP_DECISION; 
            
            if (GET_ext_sw_combo() != DESC_WATER_PIPE)
				deca_phase = PHASE_RELOOP_DECISION; 
        break;

        case PHASE_RELOOP_DECISION:
            if (descale_pulse_acc_memory < RINSE_TOT_WAT_qty)
                deca_phase = PHASE_WAIT_FOR_TANK;
            else
                deca_phase = PHASE_SET_EEPROM;
        break;
            
        case PHASE_SET_EEPROM:
			///Acid and rinse phase completed with success - next step is machines shut off
			if (!EeUserPar.alm_ee.single_alm.descale_bad_descale && !EeUserPar.alm_ee.single_alm.descale_bad_rinse)
			{
				///reset relatives counter for descaling trigger alarm
                EEPROM_set_block_to_default(BLOCK_STAT_REL_PARAM);
				STATISTICS_rq_update (UPDATE_ABS_CNT_DESCALE);
			}
			///If one of the two descale phases has gone wrong, user is forced to repeat from the very beginning the descale process.
			///Only way to get out of this stuck is made a descale in a proper way
			else
            {
                STATISTICS_rq_update(UPDATE_ABS_CNT_DESCALE_KO);
            }
           
            deca_phase = PHASE_END;
        break;

        case PHASE_END:
            PUMP_ini();
            check_for_pipe_disconnection = DESC_ENGAGE_KO;
            phase_progress = DESCALE_END;
        break;
        
        case PHASE_ABORT:
            PUMP_ini();
            check_for_pipe_disconnection = DESC_ENGAGE_KO;
            phase_progress = DESCALE_ABORT;
        break;
            
        default:
            deca_phase = WAIT_FOR_START;
        break;
    }
    
	if (step_time != 0 && GET_Sw100msTIC())
        step_time --;
}

//------------------------------------------------------------------------------
///
/// Descale acid phase function 
/// @param none
/// @return none
//------------------------------------------------------------------------------
void descale_phase(void)
{
	#define RESTART		0

	#define SET_UP		0
	#define EXECUTE		1

	static uint8_t repeat_phase_counter;

	///first 3 steps of acid phase. Each element of the array define the electrovalve set up for the hydraulic circuit definition
	const uint8_t ev_cfg_descale_ini [3]= { EV_COMBO_ONLY_WATER , EV_COMBO_NONE , EV_COMBO_ONLY_STEAM };

	///Long acid phase repeating routine ( 16 times ). -> This array define electrovalve set up - balancing 70% IFD 30% Coffee
	const uint8_t repeat_phase_70_30[MAX_ITEM_70_30]   = { EV_COMBO_ONLY_WATER , EV_COMBO_ONLY_STEAM , EV_COMBO_NONE   , EV_COMBO_ONLY_STEAM , RESTART };
	///Long acid phase repeating routine ( 16 times ). -> This array define how much water have to be dispensed for each step. Linked to 
	///repeat_phase_70_30 array. 
	const uint8_t water_phase_70_30 [MAX_ITEM_70_30-1] = {20,20,0,20};

	///Long acid phase repeating routine ( 16 times ). -> This array define electrovalve set up - balancing 50% IFD 50% Coffee
	const uint8_t repeat_phase_50_50[MAX_ITEM_70_30]   = { EV_COMBO_ONLY_WATER , EV_COMBO_ONLY_STEAM , EV_COMBO_NONE , EV_COMBO_ONLY_WATER , RESTART };
	///Long acid phase repeating routine ( 16 times ). -> This array define how much water have to be dispensed for each step. Linked to 
	///repeat_phase_50_50 array. 
	const uint8_t water_phase_50_50 [MAX_ITEM_70_30-1] = {20,23,0,17};

	///final acid phase repeating routine ( till bubble alarm event ). -> This array define electrovalve set up
	const uint8_t ev_cfg_descale_short[DESC_SHRT_MAX_STEP_NUM] = { EV_COMBO_ONLY_STEAM , EV_COMBO_NONE , RESTART };

	///Trigger rst event for the bad descale alarm : dispensed more than 80% of water pulse on the acid phase
    if (general_desc_flux_pulses > (DESCALE_TOT_WAT_1_qty - DESCALE_KO_LIMIT))
		DATAEE_update_param(IDX_PAR_ALARM_BAD_DESCALE, 0);
    
    if(PUMP_get_status() == DISPENSE_ERROR && descale_progress > ACID_PHASE_FILL_CIRCUIT)
    {
        descale_progress = ACID_PHASE_COMPLETE;
    }
            
    ///state machines for descale function
	switch (descale_progress)
	{
        case ACID_PHASE_WAIT_FOR_START:
            descale_progress = ACID_PHASE_FILL_CIRCUIT;
        break;
        
		case ACID_PHASE_FILL_CIRCUIT: 
            
            if(FLOWMETER_alarm_status() != FLUX_NO_ERROR)
            {
                PUMP_recovery_empty_circuit(WATER_FILL_qty);
            
                if (PUMP_get_status() == RECOVERY_COMPLETE)
                {
                    circuit 				= 0;
        			repeat_phase_counter	= 15;
                    descale_progress = ACID_PHASE_SHORT_PULSE;  
                }
                else if (PUMP_get_status() == RECOVERY_END_WITH_ERROR)
                {
                    descale_progress = ACID_PHASE_COMPLETE;
                }
            }
            else
            {
                PUMP_dispense(MODE_COFFEE,WATER_FILL_qty);
                TRIAC_ev_combo_mode(EV_COMBO_NONE);
            
                if (PUMP_get_status() == DISPENSING_COMPLETE)
                {
        			circuit 				= 0;
        			repeat_phase_counter	= 15;
                    descale_progress        = ACID_PHASE_SHORT_PULSE;  
                }
                
                if (PUMP_get_status() == DISPENSE_ERROR)
                    descale_progress = ACID_PHASE_COMPLETE;
            }
		break;

		case ACID_PHASE_SHORT_PULSE: ///< descale phase 1: water pump driven pulsed mode, 1 time for each electrovalve cfg
            switch (phase)
			{
				case SET_UP: ///< this status define the condition for the execution of the step
					if (circuit > 2)
					{
						descale_progress = ACID_PHASE_LONG_FULL;
						phase = SET_UP;
						circuit = 0;
					}
					else
					{
						//PUMP_ini();
						phase = EXECUTE;
					}
				break;

				case EXECUTE: ///< this status execute the instruction given by the SET_UP.
					TRIAC_ev_combo_mode(ev_cfg_descale_ini[circuit]);
                    PUMP_dispense(MODE_DESCALE_ACID, DESCALE_TMBU_1_qty);

                    if(PUMP_get_status() == DISPENSING_COMPLETE)
                    {
                      phase = SET_UP;
						circuit ++;
                    }
				break;
			}
		break;

		case ACID_PHASE_LONG_FULL: ///< this is the core of the decaling process. 16 times repeating phase.
			switch (phase)
			{
				case SET_UP: ///< this status define the condition for the execution of the step
					if (repeat_phase_counter > 0) 
					{
						if	 	(circuit != DESC_WAIT_LONG && circuit != DESC_RESTART_LONG)	step_time = PR_dTIME_20SEC;
						else if (circuit == DESC_WAIT_LONG)									step_time = PR_dTIME_15SEC;

						PUMP_ini();
                        TRIAC_ev_combo_mode(EV_COMBO_NONE);
                        phase = EXECUTE;
					}
					else
					{
                        descale_progress = ACID_PHASE_SHORT_FULL;
						repeat_phase_counter = 4;
						circuit = 0;
						phase = 0;
					}

				break;

				case EXECUTE: ///< this status execute the instruction given by the SET_UP.
					if (circuit != DESC_WAIT_LONG && circuit != DESC_RESTART_LONG)
					{
						/// circuit set up defined by the way the machines has been used. More coffee or more ifd ?
						if (machine_usage == MORE_IFD)
						{
							TRIAC_ev_combo_mode(repeat_phase_70_30[circuit]);
                            PUMP_dispense(MODE_COFFEE, water_phase_70_30[circuit]);
						}
						else
						{
							TRIAC_ev_combo_mode(repeat_phase_50_50[circuit]);
                            PUMP_dispense(MODE_COFFEE, water_phase_50_50[circuit]);
						}
					}

					if (step_time == 0)
					{
						if (circuit == DESC_RESTART_LONG)
						{
							repeat_phase_counter --;
							circuit = DESC_TMBU_LONG;
						}
						else
							circuit ++;

						phase = SET_UP;
					}
				break;
			}
            
            if (ADC_GetFilteredValue(STEAMER) < TEMP_90C && TRIAC_get_pump_status() == 1 && TRIAC_get_ev_steam_status() == 1)
                STEAMER_run(STEAMER_HARD_CRTL, TEMP_100C);

		break;

		case ACID_PHASE_SHORT_FULL: ///< last descale acid phase step. Goes till bubble alarm (empty tank)

			switch (phase)
			{
				case SET_UP: ///< this status define the condition for the execution of the step

                    if (circuit != DESC_RESTART_SHORT)
						step_time = PR_dTIME_20SEC;

                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
					phase = EXECUTE;

				break;

				case EXECUTE: ///< this status execute the instruction given by the SET_UP.

    				TRIAC_ev_combo_mode(ev_cfg_descale_short[circuit]);
                    
                    if (circuit != DESC_RESTART_SHORT)
                    {
                        PUMP_dispense(MODE_COFFEE, 20);
                    }
                    
					if (step_time == 0)
					{
						if (repeat_phase_counter > 0) ///< to avoid water to came out from dip tray.
						{
							if (circuit == DESC_RESTART_SHORT)
							{
								repeat_phase_counter --;
								circuit = DESC_PIPE_SHORT;
							}
							else
								circuit ++;

							phase = SET_UP;
						}

						else
						{
							circuit = DESC_PIPE_SHORT;
							phase = SET_UP;
						}
					}
				break;
			} 

            if (ADC_GetFilteredValue(STEAMER) < TEMP_90C && TRIAC_get_pump_status() == 1 && TRIAC_get_ev_steam_status() == 1)
                STEAMER_run(STEAMER_HARD_CRTL, TEMP_100C);

		break;

		case ACID_PHASE_COMPLETE: ///< here we came if function has been stopped or if water has run out
			PUMP_ini();
            TRIAC_ev_combo_mode(EV_COMBO_NONE);
            circuit = 0;
			phase = 0;
		break;
	}
      
    phase_progress = descale_progress;
    
}
	


//********************************************* Rinse phase *************************************************************

//------------------------------------------------------------------------------
///
// Descale rinse phase function 
// @param none
// @return none
//------------------------------------------------------------------------------
void rinse_phase (void)
{
	#define SET_UP		0
	#define EXECUTE		1

	///Rinse phase repeating routine -> This array define electrovalve set up
	const uint8_t ev_cfg_rinse [RINSE_MAX_STEP_NUM] = {EV_COMBO_ONLY_WATER , EV_COMBO_NONE , EV_COMBO_ONLY_STEAM , EV_COMBO_ONLY_WATER , EV_COMBO_ONLY_STEAM};

    if (PUMP_get_status() == DISPENSE_ERROR && rinse_progress > RINSE_PHASE_FILL_CIRCUIT)
        rinse_progress = RINSE_PHASE_COMPLETE;
    
    //se ho erogato almeno la metà degli impulsi che dovevo fare considero il risciacquo buono
//    if (general_desc_flux_pulses > (RINSE_TOT_WAT_qty - RINSE_KO_LIMIT)) ///< Trigger rst event for the bad rinse alarm : dispensed more than 90% of water pulse on the acid phase
//		DATAEE_update_param(IDX_PAR_ALARM_BAD_RINSE, 0);

    if (descale_pulse_acc_memory > (RINSE_TOT_WAT_qty - RINSE_KO_LIMIT)) ///< Trigger rst event for the bad rinse alarm : dispensed more than 90% of water pulse on the acid phase
		DATAEE_update_param(IDX_PAR_ALARM_BAD_RINSE, 0);

	///state machines for rinse function
	switch (rinse_progress)
	{
        // barbatrucco : ho un solo enum per tutta la funzione di descale, ma rinse progress all'inizio parte da zero.    
        // quindi devo reindirizzarlo al valore dell'enum RINSE_PHASE_FILL_CIRCUIT
        case 0: 
            rinse_progress = RINSE_PHASE_FILL_CIRCUIT;
        break;
        
		case RINSE_PHASE_FILL_CIRCUIT :	///< Hydraulic circuit refill 
			//pipe filling
            if(FLOWMETER_alarm_status() != FLUX_NO_ERROR)
            {
                PUMP_recovery_empty_circuit(WATER_FILL_qty);
            
                if (PUMP_get_status() == RECOVERY_COMPLETE)
                {
                    rinse_progress 	= RINSE_PHASE_RINSING;  
                }
                else if (PUMP_get_status() == RECOVERY_END_WITH_ERROR)
                {
                    rinse_progress = RINSE_PHASE_COMPLETE;
                }
            }
            else
            {
                PUMP_dispense(MODE_COFFEE,WATER_FILL_qty);
                TRIAC_ev_combo_mode(EV_COMBO_NONE);

                if (PUMP_get_status() == DISPENSING_COMPLETE)            
                {
                    circuit	= 0;
                    rinse_progress 	= RINSE_PHASE_RINSING;    
                    phase = SET_UP;
                }

                if (PUMP_get_status() == DISPENSE_ERROR)
                    rinse_progress = RINSE_PHASE_COMPLETE;                
            }
		break;

		case RINSE_PHASE_RINSING: ///< rinse function's core

			switch (phase)
			{
				case SET_UP: ///< this status define the condition for the execution of the step

					if (circuit == RINSE_TMBU_SHORT || circuit == RINSE_UNLOAD_SHORT || circuit == RINSE_PIPE_SHORT)
						step_time = PR_dTIME_10SEC;//PR_dTIME_20SEC;
					else
						step_time = PR_dTIME_10SEC;//PR_dTIME_40SEC;

                    PUMP_ini();
                    TRIAC_ev_combo_mode(EV_COMBO_NONE);
					phase = EXECUTE;

				break;

				case EXECUTE: ///< execution block
				
					TRIAC_ev_combo_mode (ev_cfg_rinse[circuit]);
                    PUMP_dispense(MODE_FULL_ONLY_PUMP_NO_EV,0);
                    
					if (step_time == 0) // && circuit != RINSE_PIPE_LONG)
					{
						circuit ++;
                        
                        if (circuit == 5)
                            circuit = 3;
                        
						phase = SET_UP;
					}

                    if (ADC_GetFilteredValue(STEAMER) < TEMP_90C && TRIAC_get_pump_status() == 1 && TRIAC_get_ev_steam_status() == 1)
                        STEAMER_run(STEAMER_HARD_CRTL, TEMP_100C);                    
				break;
			}

		break;

        case RINSE_PHASE_COMPLETE: ///< end of the function
            rinse_progress = RINSE_PHASE_END;
            
//			///Acid and rinse phase completed with success - next step is machines shut off
//			if (!EeUserPar.alm_ee.single_alm.descale_bad_descale && !EeUserPar.alm_ee.single_alm.descale_bad_rinse)
//			{
//				///reset relatives counter for descaling trigger alarm
//                EEPROM_set_block_to_default(BLOCK_STAT_REL_PARAM);
//				STATISTICS_rq_update (UPDATE_ABS_CNT_DESCALE);
//                rinse_progress = RINSE_PHASE_END;
//			}
//			
//			///If one of the two descale phases has gone wrong, user is forced to repeat from the very beginning the descale process.
//			///Only way to get out of this stuck is made a descale in a proper way
//			else
//			{
//				if (fl_enc_ko_counter == 0)
//				{
//					fl_enc_ko_counter = 1;
//					STATISTICS_rq_update(UPDATE_ABS_CNT_DESCALE_KO);
//				}
//				
//				///just before switching off the machine EEprom bubble alarm is arise.
//				//RqstSetResidentBubbleAlm = 1;	
//				rinse_progress = RINSE_PHASE_END;
//			}

		break;

        case RINSE_PHASE_END:
            rinse_progress = 0;
		break;
	}
    
    //il primo stato della fase rinse è l'elemento n.7 dell'enum e_desc_phases
    phase_progress = rinse_progress;
}

/*
 * Gestione della parte LED per la funzione DECA
 */
void DESCALE_visual_mng ()
{
    LED_cler_cfg();
    
    switch (deca_phase)
    {
        case WAIT_FOR_START:
            if(GET_ext_sw_combo() == DESC_WATER_PIPE)
            {
                LedCfg.status[LED_DESCALE] = SET_ON;
            
                if(EeUserPar.alm_ee.single_alm.descale_bad_descale)
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                else if (EeUserPar.alm_ee.single_alm.descale_bad_rinse)
                    LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                else
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
            }
            else
                LedCfg.status[LED_DESCALE] = SET_BLINK_SLOW;
                
        break;
            
        case PHASE_ACID:
            LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
        break;
            
        case PHASE_WAIT_FOR_TANK:
            LedCfg.status[LED_DESCALE] = SET_ON;
            
            if (GET_ext_sw_combo() == DESC_WATER_PIPE)
                LedCfg.status[LED_LONG_COFFEE] = SET_ON;
        break;
            
        case PHASE_RINSE:
            LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
            LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
        break;
            
        case PHASE_RELOOP_DECISION:
        case PHASE_SET_EEPROM:
        case PHASE_END:
        case PHASE_ABORT:
            LedCfg.status[LED_DESCALE] = SET_ON;
        break;
            
        default:
            LED_cler_cfg();
        break;
    }
}

/*
 * Resituisce gli impulsi pesati per ogni ramo partendo dagli impulsi grezzi
 */
uint32_t DESCALE_calc_water (uint8_t circuit)
{
    //per durezza acqua 0 la decalcifica non è necessaria. Quindi per i due rami viene restituito valore impulsi accumulato pari a zero
    if( EeUserPar.water_hardness_idx != 0)
    {
        if (circuit == COFFEE)
            return (EeStatRelPar.rel_water_cof_qty * COFFEE_CALC_FACTOR);
        else if (circuit == IFD)
    		return ((EeStatRelPar.rel_water_ifd_qty * IFD_CALC_FACTOR)+(EeStatRelPar.rel_water_clean_qty*CLEAN_CACL_FACTOR));
    }
    else
    {
        if (circuit == COFFEE)
            return (0);
        else if (circuit == IFD)
            return (0);        
    }
}

/*
 * Restitisce lo stato di allarme deca - LOCALE
 */
uint8_t DESCALE_check_for_alm ()
{
    union
    {
        uint8_t desc_return_alm;
        struct
        {
            uint8_t alm_ifd_side :1;
            uint8_t alm_coffee_side :1;
        }s_single_alm;
    }u_desc_alm;

    uint32_t water_on_steam_circuit, water_on_coffee_circuit;

    ///count of the water passed through both IFD and coffee hydraulic circuit for descale alarm
	water_on_steam_circuit	= DESCALE_calc_water(IFD);
	water_on_coffee_circuit = DESCALE_calc_water(COFFEE);

     #ifdef DESCALE_BLOCK_MODE_ON
        //ho richiesto l'extra corsa per le bevande IFD? Sono proprio alla canna del gas...
        if(EeUserPar.alm_ee.single_alm.desc_extra_pulses)
        {
            if(water_on_steam_circuit >= DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])    
                u_desc_alm.s_single_alm.alm_ifd_side = 1;
            else
                u_desc_alm.s_single_alm.alm_ifd_side = 0;
        }
        else
        {
            if(water_on_steam_circuit >= DESCALE_alm_table[EeUserPar.water_hardness_idx])   
                u_desc_alm.s_single_alm.alm_ifd_side = 1;
            else
                u_desc_alm.s_single_alm.alm_ifd_side = 0;
        }

        if(EeUserPar.alm_ee.single_alm.desc_extra_pulses)    
        {
            if(water_on_coffee_circuit >= DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])    
                u_desc_alm.s_single_alm.alm_coffee_side = 1;
            else
                u_desc_alm.s_single_alm.alm_coffee_side = 0;            
        }
        else
        {
            if(water_on_coffee_circuit >= DESCALE_alm_table[EeUserPar.water_hardness_idx]) 
                u_desc_alm.s_single_alm.alm_coffee_side = 1;
            else
                u_desc_alm.s_single_alm.alm_coffee_side = 0;
        }
    
        return (u_desc_alm.desc_return_alm);        

    #else
        //check per il ramo IFD
        if(water_on_steam_circuit >= DESCALE_alm_table[EeUserPar.water_hardness_idx])   
            u_desc_alm.s_single_alm.alm_ifd_side = 1;
        else
            u_desc_alm.s_single_alm.alm_ifd_side = 0;

        //check per il solo ramo caffè
        if(water_on_coffee_circuit >= DESCALE_alm_table[EeUserPar.water_hardness_idx]) 
            u_desc_alm.s_single_alm.alm_coffee_side = 1;
        else
            u_desc_alm.s_single_alm.alm_coffee_side = 0;

        return (u_desc_alm.desc_return_alm);        
    #endif   
}


/*
 * Questa routine restituisce lo stato degli allarmi relativi al mondo deca.
 */
uint8_t DESCALE_get_alm()
{
    union
    {
        uint8_t all_alm;
        struct
        {
            uint8_t descale_rq:1;
            uint8_t descale_bad_descale:1;
            uint8_t descale_bad_rinse:1;
            uint8_t descale_block_ifd:1;
        }single_alm;
    }desc_status;
    
    desc_status.all_alm = 0;

    if (DESCALE_ALM_IFD_SIDE || DESCALE_ALM_COFFEE_SIDE)
        desc_status.single_alm.descale_rq = 1;
    
    if(DESCALE_ALM_IFD_SIDE == 1 || DESCALE_ALM_COFFEE_SIDE == 1)
        desc_status.single_alm.descale_block_ifd = 1;
    
    if (EeUserPar.alm_ee.single_alm.descale_bad_descale == 1)
        desc_status.single_alm.descale_bad_descale = 1;
           
    if (EeUserPar.alm_ee.single_alm.descale_bad_rinse == 1)
        desc_status.single_alm.descale_bad_rinse = 1;

    return(desc_status.all_alm);
}

/*
 * Questa funzione gestisce lo stato del led di segnalazione decalcifica
 */
void DESCALE_led_mng()
{
    #ifdef DESCALE_BLOCK_MODE_ON

        #define BLINK_025HZ 1
        #define BLINK_05HZ  2
        #define BLINK_1HZ   3
        #define BLINK_STILL 4

        uint8_t descale_led_rqst_ifd;
        uint8_t descale_led_rqst_coffee;
        uint8_t special_blink;

        special_blink = 0;

        descale_led_rqst_ifd = DESCALE_led_mng_for_ifd();
        descale_led_rqst_coffee = DESCALE_led_mng_for_coffee();

        if (descale_led_rqst_ifd == DESC_LED_IFD_OFF && descale_led_rqst_coffee == DESC_LED_COFFEE_OFF)
            LedCfg.status[LED_DESCALE] = SET_OFF;
        else
        {
            if (descale_led_rqst_ifd == DESC_LED_IFD_BLINK_025_HZ || descale_led_rqst_coffee == DESC_LED_COFFEE_BLINK_025_HZ)
                special_blink = BLINK_025HZ;

            if (descale_led_rqst_ifd == DESC_LED_IFD_BLINK_05_HZ || descale_led_rqst_coffee == DESC_LED_COFFEE_BLINK_05_HZ)
                special_blink = BLINK_05HZ;

            if (descale_led_rqst_ifd == DESC_LED_IFD_BLINK_SLOW || descale_led_rqst_coffee == DESC_LED_COFFEE_BLINK_SLOW)
                special_blink = BLINK_1HZ;
                //LedCfg.status[LED_DESCALE] = SET_BLINK_SLOW;         

            if (descale_led_rqst_ifd == DESC_LED_IFD_ON || descale_led_rqst_coffee == DESC_LED_COFFEE_ON)
                special_blink = BLINK_STILL;
                //LedCfg.status[LED_DESCALE] = SET_ON;                             

            if (special_blink == BLINK_025HZ)
                LED_DESCALE_blink_generator (HZ_025);
            else if(special_blink == BLINK_05HZ)
                LED_DESCALE_blink_generator (HZ_05);
            else if (special_blink == BLINK_1HZ)
                LED_DESCALE_blink_generator (HZ_1);
            else
                LED_DESCALE_blink_generator (HZ_0);
        }
        
        #undef BLINK_025HZ 
        #undef BLINK_05HZ  
        #undef BLINK_1HZ   
        #undef BLINK_STILL         
        
    #else 
        if( DESCALE_calc_water(COFFEE) >= DESCALE_alm_table[EeUserPar.water_hardness_idx] || DESCALE_calc_water(IFD) >= DESCALE_alm_table[EeUserPar.water_hardness_idx])
            LedCfg.status[LED_DESCALE] = SET_ON;
        else
            LedCfg.status[LED_DESCALE] = SET_OFF;
    #endif
}

/**
 * void LED_DESCALE_blink_generator()
 * serve per far blinkare il led descale con frequenze non previeste in origine dal codice
 */
void LED_DESCALE_blink_generator(uint8_t frequency_HZ)
{
    #define HZ_LED_START        0
    #define HZ_LED_ON_PHASE     1
    #define HZ_LED_OFF_PHASE    2
    #define HZ_REINIT           3

    static uint8_t hz_time_on_phase;
    static uint8_t hz_time_off_phase;
    static uint8_t hz_led_phase;
  
    switch (hz_led_phase)
    {
        case HZ_LED_START:
            if (frequency_HZ == HZ_025)
            {
                hz_time_on_phase =  20;
                hz_time_off_phase = 20;
            }
            else if (frequency_HZ == HZ_05)
            {
                hz_time_on_phase = 10;
                hz_time_off_phase = 10;    
            }
            else if (frequency_HZ == HZ_1)
            {
                hz_time_on_phase = 5;
                hz_time_off_phase = 5;    
            }
            else
            {
                hz_time_on_phase = 255;
                hz_time_off_phase = 0;                    
            }
            
            hz_led_phase = HZ_LED_ON_PHASE;
        break;
        
        case HZ_LED_ON_PHASE:
            if (hz_time_on_phase != 0 && GET_Sw100msTIC())
                hz_time_on_phase --;
            
            if (hz_time_on_phase == 0)
                hz_led_phase = HZ_LED_OFF_PHASE;
            
            LedCfg.status[LED_DESCALE] = SET_ON;
        break;
            
        case HZ_LED_OFF_PHASE:
            if (hz_time_off_phase != 0 && GET_Sw100msTIC())
                hz_time_off_phase --;
            
            if (hz_time_off_phase == 0)
                hz_led_phase = HZ_REINIT;
            
            LedCfg.status[LED_DESCALE] = SET_OFF;
        break;
            
        case HZ_REINIT:
            hz_led_phase = HZ_LED_START;
        break;
                   
        default:
            hz_led_phase = HZ_LED_START;
        break;
    }
    
    #undef HZ_LED_START
    #undef HZ_LED_ON_PHASE
    #undef HZ_LED_OFF_PHASE   
    #undef HZ_REINIT
}

uint8_t DESCALE_led_mng_for_ifd()
{
    uint8_t ifd_led_sts;
    
    //qua vuol dire che il led deca per lato IFD non lampeggia e non è fisso. Nessun allert, posso controllare condizione ramo caffè
    if (DESCALE_calc_water(IFD) < DESCALE_FAR_alm_table[EeUserPar.water_hardness_idx])
    {
        //il contatore ramo caffè sta chiamando per la deca? se si posso accenderlo, tanto il lato IFD non sta ancora generando warning
        ifd_led_sts = DESC_LED_IFD_OFF;
    }                                         
    else if (DESCALE_calc_water(IFD) >= DESCALE_FAR_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(IFD) < DESCALE_NEAR_alm_table[EeUserPar.water_hardness_idx])
    {
        ifd_led_sts = DESC_LED_IFD_BLINK_025_HZ;         
    }                                         
    else if (DESCALE_calc_water(IFD) >= DESCALE_NEAR_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(IFD) < DESCALE_alm_table[EeUserPar.water_hardness_idx])
    {
        ifd_led_sts = DESC_LED_IFD_BLINK_05_HZ;
    }
    else if (DESCALE_calc_water(IFD) >= DESCALE_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(IFD) < DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])
    {
        //ho richiesto extra corsa impulsi ifd?
        if (EeUserPar.alm_ee.single_alm.desc_extra_pulses)
        {
            ifd_led_sts = DESC_LED_IFD_BLINK_SLOW;
        }
        else
        {
            ifd_led_sts = DESC_LED_IFD_ON;
        }
    }
    else if (DESCALE_calc_water(IFD) >= DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])
    {
        ifd_led_sts = DESC_LED_IFD_ON;
    }
    else //sicurezza
    {
        ifd_led_sts = DESC_LED_IFD_OFF;
    }        
    
    return (ifd_led_sts);
}

uint8_t DESCALE_led_mng_for_coffee()
{
    uint8_t cof_led_sts;
    
    //qua vuol dire che il led deca per lato IFD non lampeggia e non è fisso. Nessun allert, posso controllare condizione ramo caffè
    if (DESCALE_calc_water(COFFEE) < DESCALE_FAR_alm_table[EeUserPar.water_hardness_idx])
    {
        cof_led_sts = DESC_LED_COFFEE_OFF;
    }                                         
    else if (DESCALE_calc_water(COFFEE) >= DESCALE_FAR_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(COFFEE) < DESCALE_NEAR_alm_table[EeUserPar.water_hardness_idx])
    {
        cof_led_sts = DESC_LED_COFFEE_BLINK_025_HZ;
    }                                         
    else if (DESCALE_calc_water(COFFEE) >= DESCALE_NEAR_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(COFFEE) < DESCALE_alm_table[EeUserPar.water_hardness_idx])
    {
        cof_led_sts = DESC_LED_COFFEE_BLINK_05_HZ;
    }
    else if (DESCALE_calc_water(COFFEE) >= DESCALE_alm_table[EeUserPar.water_hardness_idx] && DESCALE_calc_water(COFFEE) < DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])
    {
        //ho richiesto extra corsa impulsi ifd?
        if (EeUserPar.alm_ee.single_alm.desc_extra_pulses)
        {
            cof_led_sts = DESC_LED_COFFEE_BLINK_SLOW;
        }
        else
        {
            cof_led_sts = DESC_LED_COFFEE_ON;
        }
    }
    else if (DESCALE_calc_water(COFFEE) >= DESCALE_UNLOCK_alm_table[EeUserPar.water_hardness_idx])
    {
        cof_led_sts = DESC_LED_COFFEE_ON;
    }
    else //sicurezza
    {
        cof_led_sts = DESC_LED_COFFEE_OFF;
    }    
    
    return (cof_led_sts);
}