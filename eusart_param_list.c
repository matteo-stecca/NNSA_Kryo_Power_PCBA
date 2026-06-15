/*
 * Elenco di tutti i parametri leggibili e scrivibili tramite interfaccia
 * seriale UART
 */

#include "mcc_generated_files/eusart1.h"
#include "eusart_param_list.h"
#include "byte_converter.h"
#include "eeprom_mng.h"
#include "statistical_mng.h"
#include "model_config.h"
#include "byte_converter.h"
#include "communication.h"
#include "Debug.h"

//------------------------------------------------------------------------------
///
/// Read param request received via uart
/// @param address
/// @return unsigned long
//------------------------------------------------------------------------------
uint32_t get_sds_par(uint8_t address)
{
    uint32_t water_liters = 0;
    uint32_t tmp_long;
    
    switch (address)
    {
        case PAR_FACTORY0:
            return((uint32_t) EeFactPar.factory0_conf);
        break;

        case PAR_WQTY_SMALL1:
            return((uint32_t) EeFactPar.espresso_water_qty);
        break;

        case PAR_WQTY_LARGE1:
            return((uint32_t) EeFactPar.largecof_water_qty);
        break;

        case PAR_WQTY_CAPP:
            return((uint32_t) EeFactPar.cap_wat_qty);
        break;
        
        case PAR_COF_WAT_QTY_MIN:
            return((uint32_t) INC_COFFEE_LOW_LIMIT);
        break;

        case PAR_COF_WAT_QTY_MAX:
            return((uint32_t) PUMP_MAX_WATER_PULSES);
        break;

        case PAR_SHORT_COF_QTY_DEF:
            return((uint32_t) ESPRESSO_WAT_DEF);
        break;

        case PAR_LONG_COF_QTY_DEF:
            return((uint32_t) LARGECOF_WAT_DEF);
        break;
        
        case PAR_WATER_HARDNESS_IDX:
            return((uint32_t) EeUserPar.water_hardness_idx);
        break;

        case PAR_AUTO_OFF_TIME_IDX:
            return((uint32_t) EeUserPar.auto_off_timer_idx);
        break;

        case PAR_SYSTEM_POWER:
            return((uint32_t) EeUserPar.system_power);
        break;
        
        case PAR_SYSTEM_MAINS_VOLT:
            return((uint32_t) EeUserPar.system_mains_voltage);
        break;
        
        case REL_WATER_COF:
            return((uint32_t) EeStatRelPar.rel_water_cof_qty);
        break;

        case REL_WATER_IFD:
            return((uint32_t) EeStatRelPar.rel_water_ifd_qty);
        break;
        
        case REL_WATER_CLEAN:
            return((uint32_t) EeStatRelPar.rel_water_clean_qty);
        break;

        case REL_SKIPPED_DESCALE:
            return((uint32_t) EeStatAbsPar.abs_cnt_descale_skip_tot);
        break;

        case PAR_WQTY_TOT_COF:
            if (EeStatAbsPar.abs_water_cof_qty > 0)
                water_liters = (EeStatAbsPar.abs_water_cof_qty / PULSE_per_LITER_COFFEE);

            return((uint32_t) water_liters);
        break;

        case PAR_WQTY_TOT_CAP:
            if (EeStatAbsPar.abs_water_cap_qty > 0)
                water_liters = ((EeStatAbsPar.abs_water_cap_qty + EeStatAbsPar.abs_water_clean_qty)/ PULSE_per_LITER_IFD);

            return((uint32_t) water_liters);
        break;

        case PAR_CNT_SHORT_COF:
            return((uint32_t) EeStatAbsPar.abs_cnt_short_cof_tot);
        break;

        case PAR_CNT_LONG_COF:
            return((uint32_t) EeStatAbsPar.abs_cnt_long_cof_tot);
        break;

        case PAR_CNT_MILK:
            return((uint32_t) EeStatAbsPar.abs_cnt_milk_tot);
        break;

        case PAR_CNT_CLEAN:
            return((uint32_t) EeStatAbsPar.abs_cnt_clean_tot);
        break;
        
        case PAR_CNT_DESCALE_OK:
            return((uint32_t) EeStatAbsPar.abs_cnt_descale_tot);
        break;

        case PAR_CNT_DESCALE_KO:
            return((uint32_t) EeStatAbsPar.abs_cnt_descale_ko_tot);
        break;

        case PAR_SWVER:
            tmp_long = char_to_long (0x00, 0x00, BUILD_STEP, (PUBLIC_SW_VER * 10) + PUBLIC_SW_REL);
            return((uint32_t) tmp_long);
        break;

        case PAR_MACHINE_MODEL:
            tmp_long = char_to_long(0x00, 0x00, MACHINE_SET_UP_CODE, MACHINE_FAMILY_CODE);
            return((uint32_t) tmp_long);
        break;

        case PAR_BUILD_YY_MM_DD:
            tmp_long = ( (uint32_t) (((uint32_t)SW_REV_YEAR*10000)+((uint32_t)SW_REV_MONTH*100)+((uint32_t) SW_REV_DAY)));
            return((uint32_t) tmp_long);
        break;

        case PAR_DISP_SW_VER:
            tmp_long = char_to_long (0x00, 0x00, SpiRxBuff.dy_sw_build, SpiRxBuff.dy_sw_version);
            return((uint32_t) tmp_long);
        break;
        
        case PAR_MLS_EXTRA_TIME_VALUE:
            return((uint32_t)EeMlsExtraTime.mls_extra_time_ms);
        break;
        
        default:
            return((uint32_t) 0);
        break;
    }
}

//------------------------------------------------------------------------------
///
/// Write param request received via uart
/// @param address , data
/// @return unsigned char
//------------------------------------------------------------------------------
uint8_t store_sds_par(uint8_t address, uint32_t data)
{
	uint8_t SDS_WR_PAR_RES = NOK;

	if ((address >= START_IDX_STAT_REL) && (address <= STOP_IDX_STAT_REL))
	{
		SDS_WR_PAR_RES   = OK;

		switch (address)
		{
			case REL_WATER_COF:
				//EeStatRelPar.rel_water_cof_qty = ((uint32_t) data);
                DATAEE_update_stat(IDX_REL_WATER_COF_QTY, (uint32_t)data);
			break;
			
			case REL_WATER_IFD:
                //EeStatRelPar.rel_water_ifd_qty = ((uint32_t) data);
                DATAEE_update_stat(IDX_REL_WATER_IFD_QTY, (uint32_t)data);
			break;
            
            case REL_WATER_CLEAN:
                DATAEE_update_stat(IDX_REL_WATER_CLEAN_QTY, (uint32_t)data);
			break;
				
			default:
				break;
		}
	}

	else if ((address >= START_IDX_STAT_ABS) && (address <= STOP_IDX_STAT_ABS))
	{
		SDS_WR_PAR_RES   = OK;

		switch (address)
		{
			case PAR_WQTY_TOT_COF:
				//EeStatAbsPar.abs_water_cof_qty = ((uint32_t) data);
                DATAEE_update_stat(IDX_ABS_WATER_COF_QTY, (uint32_t)data);
			break;

			case PAR_WQTY_TOT_CAP:
				//EeStatAbsPar.abs_water_cap_qty = ((uint32_t) data);
                DATAEE_update_stat(IDX_ABS_WATER_IFD_QTY, (uint32_t)data);
			break;

			case PAR_CNT_SHORT_COF:
				//EeStatAbsPar.abs_cnt_short_cof_tot = ((uint16_t) data);
                DATAEE_update_stat(IDX_ABS_CNT_ESPRESSO_COF_TOT, (uint32_t)data);
			break;

			case PAR_CNT_LONG_COF:
				//EeStatAbsPar.abs_cnt_long_cof_tot = ((uint16_t) data);
                DATAEE_update_stat(IDX_ABS_CNT_LONG_COF_TOT, (uint32_t)data);
			break;

			case PAR_CNT_MILK:
				//EeStatAbsPar.abs_cnt_milk_tot = ((uint16_t) data);
                DATAEE_update_stat(IDX_ABS_CNT_MILK_TOT, (uint32_t)data);
			break;

            case PAR_CNT_CLEAN:
                DATAEE_update_stat(IDX_ABS_CNT_CLEAN, (uint32_t)data);
            break;
            
			case PAR_CNT_DESCALE_OK:
				//EeStatAbsPar.abs_cnt_descale_tot = ((uint8_t) data);
                DATAEE_update_stat(IDX_ABS_CNT_DESCALE_TOT, (uint32_t)data);
			break;

			case PAR_CNT_DESCALE_KO:
                //EeStatAbsPar.abs_cnt_descale_ko_tot = ((uint16_t) data);
                DATAEE_update_stat(IDX_ABS_CNT_DESCALE_KO_TOT, (uint32_t)data);
			break;

			default:
				break;
		}
	}
	else if ((address >= START_IDX_USER) && (address <= STOP_IDX_USER))
	{
		SDS_WR_PAR_RES = OK;

		switch (address)
		{
			case PAR_WATER_HARDNESS_IDX:
				 //EeUserPar.water_hardness_idx = ((uint8_t) data);
                 DATAEE_update_param(IDX_PAR_WATER_HARDNESS, (uint16_t)data);
			break;

			case PAR_AUTO_OFF_TIME_IDX:
				//EeUserPar.auto_off_timer_idx = ((uint8_t) data);
                DATAEE_update_param(IDX_PAR_AUTO_OFF_TIME, (uint16_t)data);
			break;

			default:
				break;
		}
	}
    
    else if ((address >= START_IDX_MLS) && (address <= STOP_IDX_MLS))
    {
        SDS_WR_PAR_RES = OK;
        DATAEE_update_param(IDX_MLS_EXTRA_TIME_VALUE, (uint16_t)data);
    }
    
    else if ((address >= START_IDX_FACT) && (address <= STOP_IDX_FACT))
    {
        switch (address)
        {
            case PAR_WQTY_SMALL1:
                DATAEE_update_param(IDX_PAR_ESPRESSO_COFFEE, (uint16_t)data);
            break;
            
            case PAR_WQTY_LARGE1:
                DATAEE_update_param(IDX_PAR_LONG_COFFEE, (uint16_t)data);
                break;
                
            case PAR_WQTY_CAPP:
                DATAEE_update_param(IDX_PAR_CAP_WAT_QTY, (uint16_t)data);
                break;
                
            default:
                break;        
        }
    }
    else if ((address >= START_IDX_EE_ALM) && (address <= STOP_IDX_EE_ALM))
    {
        switch (address)
        {
            case PAR_SET_EEPROM_EMPTY_ALM :
                DATAEE_update_param(IDX_PAR_ALARM_PUMP,2);
            break;
            
            default:
                break;
        }
    }
    else;
    
    return(SDS_WR_PAR_RES);
}