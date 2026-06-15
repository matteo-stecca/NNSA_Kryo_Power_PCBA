/**
 * @file eeprom.c
 * @brief all eeprom routine 
 * @author Matteo Stecca
 */

#include "mcc_generated_files/mcc.h"
#include "mcc_generated_files/memory.h"
#include "system_tic.h"
#include "eeprom_mng.h"
#include "byte_converter.h"
#include "model_config.h"
#include "Debug.h"
#include <string.h>

// J variable idx identification
#define FACT_BLOCK_IDX			0
#define	STAT_REL_BLOCK_IDX		1
#define	PAR_USER_BLOCK_IDX		2
#define STAT_ABS_BLOCK_IDX		3
#define MLS_BLOCK_IDX           4

#define EE_BLOCK_NUM_TOT    	5//4
#define EE_BLOCK_MAX_IDX		EE_BLOCK_NUM_TOT
#define EE_BUFF_LENGTH          40
#define EE_MAX_BANK_NUM         2             

#define OK    0
#define NOK   0xFF

#define CHAR_OVERFLOW_VALUE 0xFF
#define INT_OVERFLOW_VALUE  0xFFFF
#define LONG_OVERFLOW_VALUE 0xFFFFFF

uint8_t FunParOldValue;
uint8_t system_power_old_value;

t_ee_fact_par       EeFactPar;
t_ee_user_par       EeUserPar;
t_ee_stat_rel       EeStatRelPar;
t_ee_stat_abs       EeStatAbsPar;
t_ee_mls_extra_time EeMlsExtraTime;

typedef union
{
    uint8_t all_blocks;
    
    struct
    {
        uint8_t factory_block :1;
        uint8_t user_block:1;
        uint8_t stat_rel_block:1;
        uint8_t stat_abs_block:1;
        uint8_t mls_block:1;
    }block;
    
}u_ee_ext_wr_rq;

u_ee_ext_wr_rq ee_ext_wr_rq;

const uint8_t size_par_block [EE_BLOCK_NUM_TOT]  ={SIZE_EE_PAR_FACT,    SIZE_EE_PAR_STAT_REL,    SIZE_EE_PAR_FUN,     SIZE_EE_PAR_STAT_ABS,     SIZE_EE_PAR_MLS};
const uint8_t ini_block_address[EE_BLOCK_NUM_TOT]={ADD_INI_EE_PAR_FACT, ADD_INI_EE_PAR_STAT_REL, ADD_INI_EE_PAR_FUN,  ADD_INI_EE_PAR_STAT_ABS,  ADD_INI_EE_PAR_MLS};

uint8_t buff_ee[EE_BUFF_LENGTH];

//- Local functions prototype
void set_par_fact_def();
void set_par_user_def();
void set_par_stat_rel_def();
void set_par_stat_abs_def();
void set_par_mls_extra_time_def();

void store_par_fact();
void store_par_stat_rel();
void store_par_user();
void store_par_stat_abs();
void store_par_mls_extra_time();

void load_par_fact();
void load_par_stat_rel();
void load_par_user();
void load_par_stat_abs();
void load_par_mls_extra_time();

uint16_t DATAEE_crc(uint8_t *ptr_buff, uint8_t num_par);

//------------------------------------------------------------------------------
/// eeprom_ini - eeprom block integrity check at power up
/// 
/// @param none
/// @return none
/// @see read_eebyte()
/// @see calc_crc()
/// @see store_par_fact()
/// @see store_par_stat_rel()
/// @see store_par_fun()
/// @see store_par_nnsa_id()
/// @see store_par_stat_abs()
//------------------------------------------------------------------------------
void DATAEE_ini(void)
{
    uint8_t i;
    uint8_t res_chk_eeprom;
    uint8_t j = 0;
   
	static uint8_t ix_ee_bank;
    static uint16_t temp_status_ee_main;
    static uint16_t ee_crc_result;

	//set variabili iniziali
	ix_ee_bank = 0;

	while (j < EE_BLOCK_MAX_IDX)
	{
		do
		{
			CLRWDT();
			res_chk_eeprom = NOK;

			for (i=0; i<size_par_block[j]; i++)
			{
				buff_ee[i] = DATAEE_ReadByte(ini_block_address[j] + ix_ee_bank*size_par_block[j] + i);
			}

			ee_crc_result = DATAEE_crc(((uint8_t*) &buff_ee[0]), (size_par_block[j]-2) );

			if ((buff_ee[size_par_block[j]-2] == int_to_char(ee_crc_result, MSB)) && (buff_ee[size_par_block[j]-1] == int_to_char(ee_crc_result, LSB)))
				res_chk_eeprom = OK;

			ix_ee_bank++;

		} while ((res_chk_eeprom == NOK) && (ix_ee_bank < EE_MAX_BANK_NUM));

		//ripopolamento dei blocchi con valori recuperati da eeprom in caso di esito positivo o recupero dei valori di default
		switch (j)
        {
            case FACT_BLOCK_IDX:
                if (res_chk_eeprom == OK)
                    store_par_fact();
                else
                    set_par_fact_def();
            break;

            case STAT_REL_BLOCK_IDX:
                if (res_chk_eeprom == OK)
                    store_par_stat_rel();
                else
                    set_par_stat_rel_def();   
            break;

            case PAR_USER_BLOCK_IDX:
                if (res_chk_eeprom == OK)
                    store_par_user();
                else
                    set_par_user_def();   
            break;

            case STAT_ABS_BLOCK_IDX:
                if (res_chk_eeprom == OK)
                    store_par_stat_abs();
                else
                    set_par_stat_abs_def();
            break;
            
            case MLS_BLOCK_IDX:
                if (res_chk_eeprom == OK)
                    store_par_mls_extra_time();
                else
                    set_par_mls_extra_time_def();
            break;
            
            default:
                break;
        }

		ix_ee_bank = 0;
		j ++;
	}
}

//- Eeprom block restore with defatul values

/* ************************************************************************ */
/* set_par_fact_def                                                         */
/* Description:                                                             */
/*    Default Fact Parameters initialization                                */
/* ************************************************************************ */
void set_par_fact_def()
{
    EeFactPar.factory0_conf       = FACTORY_CONF_DEF;
    EeFactPar.espresso_water_qty  = ESPRESSO_WAT_DEF;
    EeFactPar.largecof_water_qty  = LARGECOF_WAT_DEF;
    EeFactPar.cap_wat_qty         = CAPPUCCINO_WAT_DEF;
}

/* ************************************************************************ */
/* store_par_fact(void)                                                     */
/* Description:                                                             */
/*    Store par. Factory from Buffer                                        */
/* ************************************************************************ */
void store_par_fact(void)
{
   static uint8_t *data_structure;

   data_structure = &EeFactPar;
   memcpy(data_structure , buff_ee , sizeof(EeFactPar));
}

/* ************************************************************************ */
/* load_par_fact(void)                                                      */
/* Description:                                                             */
/*    Load par. Factory into Buffer                                         */
/* ************************************************************************ */
void load_par_fact(void)
{
   static uint8_t *data_structure;

   data_structure = &EeFactPar;

   memcpy(buff_ee, data_structure, sizeof(EeFactPar));
}

/* ************************************************************************ */
/* set_par_user_def                                                         */
/* Description:                                                             */
/*    Resetting of user quantityes                                          */
/* ************************************************************************ */
void set_par_user_def ()
{
    EeUserPar.auto_off_timer_idx    = AUTO_OFF_TIMER_DEF;
    EeUserPar.water_hardness_idx    = H2O_HARDNESS_IDX_def;

    //EeUserPar.alm_ee.all            = ALM_EE_BYTE_DEF;
    //EeUserPar.system_power          = 0;
    //EeUserPar.system_mains_voltage  = 0;
}

/* ************************************************************************ */
/* store_par_user(void)                                                     */
/* Description:                                                             */
/*    Store par. Factory from Buffer                                        */
/* ************************************************************************ */
void store_par_user ()
{
    static uint8_t *data_structure;

    data_structure = &EeUserPar;
    memcpy(data_structure , buff_ee , sizeof(EeUserPar));
}

/* ************************************************************************ */
/* store_par_user(void)                                                     */
/* Description:                                                             */
/*    Store par. Funct. from Buffer                                         */
/* ************************************************************************ */
void load_par_user(void)
{
    static uint8_t *data_structure;

    data_structure = &EeUserPar;

    memcpy(buff_ee,data_structure, sizeof(EeUserPar));
}

/* ************************************************************************ */
/* set_par_stat_def                                                         */
/* Description:                                                             */
/*    set statistical data if not initialized                               */
/* ************************************************************************ */
void set_par_stat_rel_def ()
{
    EeStatRelPar.rel_water_cof_qty = 0;
    EeStatRelPar.rel_water_ifd_qty = 0;
    EeStatRelPar.rel_water_clean_qty = 0;
	EeStatRelPar.rel_desc_rinse_wat_qty = 0;
}

/* ************************************************************************ */
/* store_par_stat_rel (void   )                                             */
/* Description:                                                             */
/*    Store par. Factory from Buffer                                        */
/* ************************************************************************ */
void store_par_stat_rel ()
{
    static uint8_t *data_structure;

    data_structure = &EeStatRelPar;
    memcpy(data_structure , buff_ee , sizeof(EeStatRelPar));
}

/* ************************************************************************ */
/* load_par_stat(void)                                                      */
/* Description:                                                             */
/*    Load par. Statist relative into Buffer                                */
/* ************************************************************************ */
void load_par_stat_rel(void)
{
	static uint8_t *data_structure;

   data_structure = &EeStatRelPar;

   memcpy(buff_ee, data_structure, sizeof(EeStatRelPar));
}

/* ************************************************************************ */
/* set_par_stat_abs_def                                                     */
/* Description:                                                             */
/*    set statistical data if not initialized                               */
/* ************************************************************************ */
void set_par_stat_abs_def ()
{
    EeStatAbsPar.abs_cnt_descale_skip_tot = 0;
    EeStatAbsPar.abs_cnt_descale_ko_tot = 0;
    EeStatAbsPar.abs_cnt_descale_tot = 0;
    EeStatAbsPar.abs_cnt_long_cof_tot = 0;
    EeStatAbsPar.abs_cnt_milk_tot = 0;
    EeStatAbsPar.abs_cnt_short_cof_tot = 0;
    EeStatAbsPar.abs_water_cap_qty = 0;
    EeStatAbsPar.abs_water_cof_qty = 0;
    EeStatAbsPar.abs_water_clean_qty = 0;
}

/* ************************************************************************ */
/* store_par_stat_abs (void)                                                */
/* Description:                                                             */
/*    Store par. Factory from Buffer                                        */
/* ************************************************************************ */
void store_par_stat_abs ()
{
    static uint8_t *data_structure;

    data_structure = &EeStatAbsPar;
    memcpy(data_structure , buff_ee , sizeof(EeStatAbsPar));
}

/* ************************************************************************ */
/* load_par_stat_abs(void)                                                  */
/* Description:                                                             */
/*    Load par. Statist absolute into Buffer                                */
/* ************************************************************************ */
void load_par_stat_abs(void)
{
    static uint8_t *data_structure;

    data_structure = &EeStatAbsPar;
    memcpy(buff_ee, data_structure, sizeof(EeStatAbsPar));
}

/* ************************************************************************ */
/* set_par_mls_extra_time_def                                               */
/* Description:                                                             */
/*    set mls extra time data if not initialized                            */
/* ************************************************************************ */
void set_par_mls_extra_time_def ()
{
    EeMlsExtraTime.mls_extra_time_ms = MLS_EXTA_TIME_DEF;
}

/* ************************************************************************ */
/* store_par_mls_extra_time(void)                                           */
/* Description:                                                             */
/*    Store par. milk level sensor extra time into Buffer                   */
/* ************************************************************************ */
void store_par_mls_extra_time()
{
    static uint8_t *data_structure;

    data_structure = &EeMlsExtraTime;
    memcpy(data_structure , buff_ee , sizeof(EeMlsExtraTime));
}

/* ************************************************************************ */
/* load_par_mls_extra_time(void)                                            */
/* Description:                                                             */
/*    Load par. milk level sensor extra time into Buffer                    */
/* ************************************************************************ */
void load_par_mls_extra_time()
{
    static uint8_t *data_structure;

    data_structure = &EeMlsExtraTime;
    memcpy(buff_ee, data_structure, sizeof(EeMlsExtraTime));
}

/* ************************************************************************ */
/* calc_crc()                                                               */
/* Description:                                                             */
/*    EEprom checksum calculation                                           */
/* ************************************************************************ */

uint16_t DATAEE_crc(uint8_t *ptr_buff, uint8_t num_par)
{
    #define POLYNOM         0x8005  // CRC polynomial
    #define CRC_OFFSET      0xAA    // CRC offset
    #define END_EE_ADD      255     // Final EEprom address
    
    uint8_t crc_buff;
    uint8_t i, j;
    uint8_t crc_h, crc_l;
    uint8_t fl_crc_ovf;
    
    static uint16_t crc_ee;
        
    crc_ee = char_to_int (CRC_OFFSET , *(ptr_buff+0));
         
    CLRWDT();
    
    for (i=1; i<(num_par+2); i++)
    {
        if (i < num_par)    crc_buff = *(ptr_buff+i);
        else                crc_buff = 0;

        for (j = 0; j < 8; j++)
        {
            fl_crc_ovf = 0;

            if (crc_ee & 0x8000)
                fl_crc_ovf = 1;

            crc_ee <<= 1;

            if (crc_buff & 0x80)
                crc_ee |= 0x01;

            crc_buff <<= 1;
            
            if (fl_crc_ovf)
                crc_ee ^= POLYNOM;
        }
    }
    
    return (crc_ee);
}

//------------------------------------------------------------------------------
/// eeprom_run - manage eeprom write request from outside
/// 
/// @param none
/// @return none
/// @see load_par_fun()
/// @see load_par_fact()
/// @see load_par_stat_rel()
/// @see load_par_stat_abs()
/// @see load_par_nnsa_id()
/// @see calc_crc()
//------------------------------------------------------------------------------
void DATAEE_run(void)
{
    #define CHECK_FOR_RQ    0
    #define WRITE_BLOCK     1
    
    #define WAIT_BEFORE_WRITE_TIME  5
    
    static uint8_t fact_block_secur_time_load, user_block_secur_time_laod, stat_rel_block_secur_time_load, stat_abs_block_secur_time_load,mls_block_secur_time_load;
    static uint8_t ee_wr_rq_mng;
    static uint8_t j, ix_add_wr_ee, ix_ee_bank;
    static uint8_t crc_h, crc_l;
    
    typedef union
    {
        uint8_t all;
        struct
        {
            uint8_t factory_block :1;
            uint8_t user_block :1;
            uint8_t stat_rel_block:1;
            uint8_t stat_abs_block:1;
            uint8_t mls_block:1;
        }block;
    } u_ee_wr_rq;
    
    static u_ee_wr_rq ee_wr_rq;
       
    //check for the outside write rq
    if (ee_ext_wr_rq.block.factory_block)   fact_block_secur_time_load      = WAIT_BEFORE_WRITE_TIME;
    if (ee_ext_wr_rq.block.user_block)      user_block_secur_time_laod      = WAIT_BEFORE_WRITE_TIME;
    if (ee_ext_wr_rq.block.stat_rel_block)  stat_rel_block_secur_time_load  = WAIT_BEFORE_WRITE_TIME;
    if (ee_ext_wr_rq.block.stat_abs_block)  stat_abs_block_secur_time_load  = WAIT_BEFORE_WRITE_TIME;
    if (ee_ext_wr_rq.block.mls_block)       mls_block_secur_time_load       = WAIT_BEFORE_WRITE_TIME;
    
    ee_ext_wr_rq.all_blocks = 0;
    
    //come funziona : dall'esterno, attraverso le funzione di interfaccia può essere richiesta la scrittura di qualsiasi
    //blocco eeprom. La richeista di scrittura viene realmente eseguita allo scadere del rispettivo timer di sicurezza.
    if (GET_Sw100msTIC())
    {
        if  (fact_block_secur_time_load != 0) 
        {
            //aspetto l'ultimo giro prima di lanciare la richiesta di scrittura ee
            if(fact_block_secur_time_load == 1)
                ee_wr_rq.block.factory_block = 1;
            
            fact_block_secur_time_load --;
        }
        
        if  (user_block_secur_time_laod != 0)
        {
            if (user_block_secur_time_laod == 1)
                ee_wr_rq.block.user_block = 1;
            
            user_block_secur_time_laod --;
        }
        
        if  (stat_rel_block_secur_time_load != 0) 
        {
            if(stat_rel_block_secur_time_load == 1)
                ee_wr_rq.block.stat_rel_block = 1;
            
            stat_rel_block_secur_time_load --;
        }
        
        if  (stat_abs_block_secur_time_load != 0) 
        {
            if (stat_abs_block_secur_time_load == 1)
                ee_wr_rq.block.stat_abs_block = 1;
            
            stat_abs_block_secur_time_load --;
        }
        
        if  (mls_block_secur_time_load != 0)
        {
            if(mls_block_secur_time_load == 1)
                ee_wr_rq.block.mls_block = 1;
            
            mls_block_secur_time_load --;
        }
    }

    //questo motore deve controllare la coda di richeiste di scrittura e svuotarla. Una volta iniziata la scrittura di un blocco
    //non verifica la coda di richeiste se non a scrtitura completata. 
    
    switch (ee_wr_rq_mng)
    {
        case CHECK_FOR_RQ:
            if (ee_wr_rq.all != 0) //qualcuno vuole scrivere
            {
                if (ee_wr_rq.block.factory_block)
                {
                    load_par_fact();
                    ee_wr_rq.block.factory_block = 0;

                    ix_add_wr_ee = 0;
                    ix_ee_bank 	 = 0;
                    j = FACT_BLOCK_IDX;
                    
                    ee_wr_rq_mng = WRITE_BLOCK;
                }

                else if (ee_wr_rq.block.user_block)
                {
                    load_par_user();
                    ee_wr_rq.block.user_block = 0;

                    ix_add_wr_ee = 0;
                    ix_ee_bank 	 = 0;
                    j = PAR_USER_BLOCK_IDX;
                    
                    ee_wr_rq_mng = WRITE_BLOCK;
                }

                else if (ee_wr_rq.block.stat_rel_block)
                {
                    load_par_stat_rel();
                    ee_wr_rq.block.stat_rel_block = 0;

                    ix_add_wr_ee = 0;
                    ix_ee_bank 	 = 0;
                    j = STAT_REL_BLOCK_IDX;
                    
                    ee_wr_rq_mng = WRITE_BLOCK;
                }

                else if (ee_wr_rq.block.stat_abs_block)
                {
                    load_par_stat_abs();
                    ee_wr_rq.block.stat_abs_block = 0;

                    ix_add_wr_ee = 0;
                    ix_ee_bank 	 = 0;
                    j = STAT_ABS_BLOCK_IDX;

                    ee_wr_rq_mng = WRITE_BLOCK;
                }   
                
                else if (ee_wr_rq.block.mls_block)
                {
                    load_par_mls_extra_time();
                    ee_wr_rq.block.mls_block = 0;
                    
                    ix_add_wr_ee = 0;
                    ix_ee_bank 	 = 0;
                    j = MLS_BLOCK_IDX;

                    ee_wr_rq_mng = WRITE_BLOCK;
                }
                
                crc_h = int_to_char( (DATAEE_crc(((uint8_t*) &buff_ee[0]), (size_par_block[j]-2))), MSB);
                crc_l = int_to_char( (DATAEE_crc(((uint8_t*) &buff_ee[0]), (size_par_block[j]-2))), LSB);

                buff_ee[size_par_block[j]-2] = crc_h;
                buff_ee[size_par_block[j]-1] = crc_l;
            }
        break;
        
        case WRITE_BLOCK:
                
            //posso scrivere? EEPROM libera?
            if (NVMCON1bits.WR == 0) 
            {
                DATAEE_WriteByte((ix_add_wr_ee + ini_block_address[j] + ix_ee_bank*size_par_block[j]), buff_ee[ix_add_wr_ee]);
                ix_add_wr_ee ++;
            }
            
            if (ix_add_wr_ee >= size_par_block[j])
            {
                ix_ee_bank++;
                
                if (ix_ee_bank < 2)
                {
                    ix_add_wr_ee = 0;
                }
                else
                {
                    DATAEE_lock_ee();
                    ee_wr_rq_mng = CHECK_FOR_RQ;
                    j = 0;
                }
            }
        break;
    }
}


/*
 * questa funzione processa le richieste di aggiornamento parametri in eeprom
 */
void DATAEE_update_param(uint8_t param_idx, uint16_t param_value)
{
    switch (param_idx)
    {
        case IDX_INVALID:
            NOP();
        break;
    
        case IDX_PAR_ESPRESSO_COFFEE:
            EeFactPar.espresso_water_qty = (uint16_t)param_value;
            ee_ext_wr_rq.block.factory_block = 1;
        break;

        case IDX_PAR_LONG_COFFEE:
            EeFactPar.largecof_water_qty = (uint16_t)param_value;
            ee_ext_wr_rq.block.factory_block = 1;
        break;
        
        case IDX_PAR_CAP_WAT_QTY:
            ee_ext_wr_rq.block.factory_block = 1;
            EeFactPar.cap_wat_qty = (uint16_t)param_value;
        break;

        case IDX_PAR_MILK:
            NOP();
        break;
        
        case IDX_PAR_WATER_HARDNESS:
            EeUserPar.water_hardness_idx = (uint8_t)param_value;
            ee_ext_wr_rq.block.user_block = 1;
        break;

        case IDX_PAR_AUTO_OFF_TIME:
            EeUserPar.auto_off_timer_idx = (uint8_t)param_value;
            ee_ext_wr_rq.block.user_block = 1;
        break;

        case IDX_PAR_ALARM_ALL:
            EeUserPar.alm_ee.all = (uint8_t)param_value;
            ee_ext_wr_rq.block.user_block = 1;
        break;

        case IDX_PAR_ALARM_PUMP:
            if (param_value == 1)
                EeUserPar.alm_ee.single_alm.water_pump = 1;
            else if (param_value == 2)
                EeUserPar.alm_ee.single_alm.water_pump = 2;
            else
                EeUserPar.alm_ee.single_alm.water_pump = 0;
            
            ee_ext_wr_rq.block.user_block = 1;
        break;        
        
        case IDX_PAR_ALARM_TCO_FAULT:
            if (param_value == 1)
                EeUserPar.alm_ee.single_alm.tco_overheat = 1;
            else
                EeUserPar.alm_ee.single_alm.tco_overheat = 0;
            
            ee_ext_wr_rq.block.user_block = 1;
        break;        
        
        case IDX_PAR_ALARM_BAD_DESCALE:
            if (param_value == 1)
                EeUserPar.alm_ee.single_alm.descale_bad_descale = 1;
            else
                EeUserPar.alm_ee.single_alm.descale_bad_descale = 0;
            
            ee_ext_wr_rq.block.user_block = 1;
        break;        

        case IDX_PAR_ALARM_BAD_RINSE:
            if (param_value == 1)
                EeUserPar.alm_ee.single_alm.descale_bad_rinse = 1;
            else
                EeUserPar.alm_ee.single_alm.descale_bad_rinse = 0;
                    
            ee_ext_wr_rq.block.user_block = 1;
        break;                
        
        case IDX_PAR_STM_SFTY_VALVE:
            if(param_value == 1)
                EeUserPar.alm_ee.single_alm.steamer_sty_valve = 1;
            else
                EeUserPar.alm_ee.single_alm.steamer_sty_valve = 0;
            
            ee_ext_wr_rq.block.user_block = 1;
        break;
        
        case IDX_SYS_POW_RANK:
            EeUserPar.system_power = (uint8_t) param_value;
            ee_ext_wr_rq.block.user_block = 1;
        break;
        
        case IDX_SYS_MAINS_VALUE:
            EeUserPar.system_mains_voltage = (uint16_t)param_value;
            ee_ext_wr_rq.block.user_block = 1;
        break;
        
        case IDX_SYS_DECA_RQST_EXTRA_PULSE:
            if(param_value == 1)
                EeUserPar.alm_ee.single_alm.desc_rqst_ext_pls = 1;
            else
                EeUserPar.alm_ee.single_alm.desc_rqst_ext_pls = 0;
                
            ee_ext_wr_rq.block.user_block = 1;
        break;        

        case IDX_SYS_DECA_EXRA_PULSE_ENABLE:
            if(param_value == 1)
                EeUserPar.alm_ee.single_alm.desc_extra_pulses = 1;
            else
                EeUserPar.alm_ee.single_alm.desc_extra_pulses = 0;
                
            ee_ext_wr_rq.block.user_block = 1;
        break;        
        
        case IDX_MLS_EXTRA_TIME_VALUE:
            EeMlsExtraTime.mls_extra_time_ms = (uint8_t) param_value;
            ee_ext_wr_rq.block.mls_block = 1;
        break;
                
        default:
            param_idx = IDX_INVALID;
        break;
    }
}

/*
 * Processo richeiste di incremento valori statistici da salvare in EEprom
 */
void DATAEE_update_stat(uint8_t statistics_idx, uint32_t stat_inc_value)
{
    //TODO : ricordati di castare i valori di origine sulla base della variabile di destinazione
    switch (statistics_idx)
    {
        case IDX_STAT_INVALID:
            NOP();
        break;
        
        case IDX_REL_WATER_COF_QTY:
            if ((EeStatRelPar.rel_water_cof_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatRelPar.rel_water_cof_qty + = (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_rel_block = 1;
        break;

        case IDX_REL_WATER_IFD_QTY:
            if ((EeStatRelPar.rel_water_ifd_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatRelPar.rel_water_ifd_qty += (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_rel_block = 1;            
        break;

        case IDX_ABS_WATER_IFD_QTY:
            if ((EeStatAbsPar.abs_water_cap_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatAbsPar.abs_water_cap_qty += (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;
        break;

        case IDX_ABS_WATER_COF_QTY:
            if ((EeStatAbsPar.abs_water_cof_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatAbsPar.abs_water_cof_qty += (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;
        break;

        case IDX_ABS_CNT_ESPRESSO_COF_TOT:
            if ((EeStatAbsPar.abs_cnt_short_cof_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_short_cof_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;
        break;

        case IDX_ABS_CNT_LONG_COF_TOT:
            if ((EeStatAbsPar.abs_cnt_long_cof_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_long_cof_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;
        break;

        case IDX_ABS_CNT_MILK_TOT:
            if ((EeStatAbsPar.abs_cnt_milk_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_milk_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;        
        break;

        case IDX_ABS_CNT_DESCALE_TOT:
            if ((EeStatAbsPar.abs_cnt_descale_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_descale_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;                
        break;

        case IDX_ABS_CNT_DESCALE_KO_TOT:
            if ((EeStatAbsPar.abs_cnt_descale_ko_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_descale_ko_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;                
        break;
        
        case IDX_REL_WATER_CLEAN_QTY:
            if ((EeStatRelPar.rel_water_clean_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatRelPar.rel_water_clean_qty += (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_rel_block = 1;                           
        break;
        
        case IDX_ABS_WATER_CLEAN_QTY:
            if ((EeStatAbsPar.abs_water_clean_qty + (uint32_t)stat_inc_value) < LONG_OVERFLOW_VALUE)
                EeStatAbsPar.abs_water_clean_qty += (uint32_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;                            
        break;
        
        case IDX_ABS_CNT_CLEAN:
            if ((EeStatAbsPar.abs_cnt_clean_tot + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatAbsPar.abs_cnt_clean_tot += (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_abs_block = 1;
        break;
        
        case IDX_REL_DESC_RINSE_WAT_QTY:
            if ((EeStatRelPar.rel_desc_rinse_wat_qty + (uint16_t)stat_inc_value) < INT_OVERFLOW_VALUE)
                EeStatRelPar.rel_desc_rinse_wat_qty = (uint16_t)stat_inc_value;
            
            ee_ext_wr_rq.block.stat_rel_block = 1;    
        break;
        default:
            statistics_idx = IDX_STAT_INVALID;
        break;
       
    }
}

void EEPROM_set_block_to_default(uint8_t block)
{
    switch (block)
    {
        case BLOCK_FACTORY_PARAM:
            set_par_fact_def();
            ee_ext_wr_rq.block.factory_block = 1;
            break;
            
        case BLOCK_USER_PARAM :
            set_par_user_def();
            ee_ext_wr_rq.block.user_block = 1;
            break;
            
        case BLOCK_STAT_REL_PARAM:
            set_par_stat_rel_def();
            ee_ext_wr_rq.block.stat_rel_block = 1;
            break;
                    
        case BLOCK_STAT_ABS_PARAM:
            set_par_stat_abs_def();
            ee_ext_wr_rq.block.stat_abs_block = 1;
            break;
            
        default:
            ee_ext_wr_rq.block.factory_block = 0;
            ee_ext_wr_rq.block.user_block = 0;
            ee_ext_wr_rq.block.stat_rel_block = 0;
            ee_ext_wr_rq.block.stat_abs_block = 0;
        break;
                   
    }
}

/**
 *  Use this routine to avoid eeprom to be write
 */
void DATAEE_lock_ee ()
{
    if (NVMCON0bits.NVMEN)
        NVMCON0bits.NVMEN = 0;
}



