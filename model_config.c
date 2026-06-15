/**
 * @file model_config.c
 * @brief particular set up based on the
 * destination market.
 * @author Matteo Stecca
 * Created on May 28th 2014
 */

///include list file
#include "model_config.h"
#include "ZERO_crossing.h"
#include "external_ntc_table.h"
#include "system_power_ranking.h"

t_s_model_cfg model_cfg;

void MODEL_CFG_run()
{
    //acquisizione frequenza di rete completata con successo molto benissimo bene insomma
    if(ZEROX_get_frq_acq_status() == DONE2)
    {
        switch (SYS_POW_RANK_get_class())
        {
            case SYSTEM_LOW_POWER: //-5% rispetto tensione nominale
                model_cfg.thrblk_heatup_cold_sp = SYS_LP_THRBLK_HEATUP_COLD_SP;
                model_cfg.thrblk_heatup_warm_sp = SYS_LP_THRBLK_HEATUP_WARM_SP;
                model_cfg.thrblk_rtu_sp = SYS_LP_THRBLK_RTU_SP;
                
                model_cfg.thrblk_short_disp_sp = SYS_LP_THRBLK_SHRT_DISP_SP;
                model_cfg.thrblk_norm_disp_sp = SYS_LP_THRBLK_NORM_DISP_SP;
                model_cfg.thrblk_long_disp_sp = SYS_LP_THRBLK_LONG_DISP_SP;
                
                model_cfg.thrblk_disp_sp_trim = SYS_LP_THRBLK_DISP_TRIM_SP;
                model_cfg.thrblk_disp_sp_trim_60Hz = SYS_LP_THRBLK_DISP_TRIM_60_SP;
                
                model_cfg.thrblk_boost_short = SYS_LP_THRBLK_BOOST_SHRT_SP;
                model_cfg.thrblk_boost_normal = SYS_LP_THRBLK_BOOST_NORM_SP;
                model_cfg.thrblk_boost_long = SYS_LP_THRBLK_BOOST_LONG_SP;
                
                model_cfg.thrblk_sustain_40pulses_esp = SYS_LP_THRBLK_SUSTAIN_SP_ESP;
                model_cfg.thrblk_sustain_40pulses_shrt = SYS_LP_THRBLK_SUSTAIN_SP_SHRT;
                
                model_cfg.thrblk_bst_1st_long_cold = SYS_LP_THRBLK_BST_1ST_LONG_SP;
                model_cfg.thrblk_bst_1st_cold = SYS_LP_THRBLK_BST_1ST_SP;
            break;

            case SYSTEM_NORMAL_POWER: //compreso fra -5% e +5% rispetto tensione nominale
                model_cfg.thrblk_heatup_cold_sp = SYS_NP_THRBLK_HEATUP_COLD_SP;
                model_cfg.thrblk_heatup_warm_sp = SYS_NP_THRBLK_HEATUP_WARM_SP;
                model_cfg.thrblk_rtu_sp = SYS_NP_THRBLK_RTU_SP;
                
                model_cfg.thrblk_short_disp_sp = SYS_NP_THRBLK_SHRT_DISP_SP;
                model_cfg.thrblk_norm_disp_sp = SYS_NP_THRBLK_NORM_DISP_SP;
                model_cfg.thrblk_long_disp_sp = SYS_NP_THRBLK_LONG_DISP_SP;
                        
                model_cfg.thrblk_disp_sp_trim = SYS_NP_THRBLK_DISP_TRIM_SP;
                model_cfg.thrblk_disp_sp_trim_60Hz = SYS_NP_THRBLK_DISP_TRIM_60_SP;
                
                model_cfg.thrblk_boost_short = SYS_NP_THRBLK_BOOST_SHRT_SP;
                model_cfg.thrblk_boost_normal = SYS_NP_THRBLK_BOOST_NORM_SP;
                model_cfg.thrblk_boost_long = SYS_NP_THRBLK_BOOST_LONG_SP;
                
                model_cfg.thrblk_sustain_40pulses_esp = SYS_NP_THRBLK_SUSTAIN_SP_ESP;
                model_cfg.thrblk_sustain_40pulses_shrt = SYS_NP_THRBLK_SUSTAIN_SP_SHRT;
                
                model_cfg.thrblk_bst_1st_long_cold = SYS_NP_THRBLK_BST_1ST_LONG_SP;
                model_cfg.thrblk_bst_1st_cold = SYS_NP_THRBLK_BST_1ST_SP;
            break;

            case SYSTEM_HIGH_POWER: //+5% ma inferiore a +10% rispetto tensione nominale
                model_cfg.thrblk_heatup_cold_sp = SYS_HP_THRBLK_HEATUP_COLD_SP;
                model_cfg.thrblk_heatup_warm_sp = SYS_HP_THRBLK_HEATUP_WARM_SP;
                model_cfg.thrblk_rtu_sp = SYS_HP_THRBLK_RTU_SP;
                
                model_cfg.thrblk_short_disp_sp = SYS_HP_THRBLK_SHRT_DISP_SP;
                model_cfg.thrblk_norm_disp_sp = SYS_HP_THRBLK_NORM_DISP_SP;
                model_cfg.thrblk_long_disp_sp = SYS_HP_THRBLK_LONG_DISP_SP;
                
                model_cfg.thrblk_disp_sp_trim = SYS_HP_THRBLK_DISP_TRIM_SP;
                model_cfg.thrblk_disp_sp_trim_60Hz = SYS_HP_THRBLK_DISP_TRIM_60_SP;
                
                model_cfg.thrblk_boost_short = SYS_HP_THRBLK_BOOST_SHRT_SP;
                model_cfg.thrblk_boost_normal = SYS_HP_THRBLK_BOOST_NORM_SP;
                model_cfg.thrblk_boost_long = SYS_HP_THRBLK_BOOST_LONG_SP;
                
                model_cfg.thrblk_sustain_40pulses_esp = SYS_HP_THRBLK_SUSTAIN_SP_ESP;
                model_cfg.thrblk_sustain_40pulses_shrt = SYS_HP_THRBLK_SUSTAIN_SP_SHRT;
                
                model_cfg.thrblk_bst_1st_long_cold = SYS_HP_THRBLK_BST_1ST_LONG_SP;
                model_cfg.thrblk_bst_1st_cold = SYS_HP_THRBLK_BST_1ST_SP;
            break;

            case SYSTEM_AB_NORMAL_POWER: //+10% rispetto tensione nominale
                model_cfg.thrblk_heatup_cold_sp = SYS_VHP_THRBLK_HEATUP_COLD_SP;
                model_cfg.thrblk_heatup_warm_sp = SYS_VHP_THRBLK_HEATUP_WARM_SP;
                model_cfg.thrblk_rtu_sp = SYS_VHP_THRBLK_RTU_SP;
                
                model_cfg.thrblk_short_disp_sp = SYS_VHP_THRBLK_SHRT_DISP_SP;
                model_cfg.thrblk_norm_disp_sp = SYS_VHP_THRBLK_NORM_DISP_SP;
                model_cfg.thrblk_long_disp_sp = SYS_VHP_THRBLK_LONG_DISP_SP;
                
                model_cfg.thrblk_disp_sp_trim = SYS_VHP_THRBLK_DISP_TRIM_SP;
                model_cfg.thrblk_disp_sp_trim_60Hz = SYS_VHP_THRBLK_DISP_TRIM_60_SP;
                
                model_cfg.thrblk_boost_short = SYS_VHP_THRBLK_BOOST_SHRT_SP;
                model_cfg.thrblk_boost_normal = SYS_VHP_THRBLK_BOOST_NORM_SP;
                model_cfg.thrblk_boost_long = SYS_VHP_THRBLK_BOOST_LONG_SP;
                
                model_cfg.thrblk_sustain_40pulses_esp = SYS_VHP_THRBLK_SUSTAIN_SP_ESP;
                model_cfg.thrblk_sustain_40pulses_shrt = SYS_VHP_THRBLK_SUSTAIN_SP_SHRT;                
                
                model_cfg.thrblk_bst_1st_long_cold = SYS_VHP_THRBLK_BST_1ST_LONG_SP;
                model_cfg.thrblk_bst_1st_cold = SYS_VHP_THRBLK_BST_1ST_SP;
            break;

            default:
                model_cfg.thrblk_heatup_cold_sp = SYS_HP_THRBLK_HEATUP_COLD_SP;
                model_cfg.thrblk_heatup_warm_sp = SYS_HP_THRBLK_HEATUP_WARM_SP;
                model_cfg.thrblk_rtu_sp = SYS_HP_THRBLK_RTU_SP;
                
                model_cfg.thrblk_short_disp_sp = SYS_NP_THRBLK_SHRT_DISP_SP;
                model_cfg.thrblk_norm_disp_sp = SYS_NP_THRBLK_NORM_DISP_SP;
                model_cfg.thrblk_long_disp_sp = SYS_NP_THRBLK_LONG_DISP_SP;
                
                model_cfg.thrblk_disp_sp_trim = SYS_HP_THRBLK_DISP_TRIM_SP;
                model_cfg.thrblk_disp_sp_trim_60Hz = SYS_NP_THRBLK_DISP_TRIM_60_SP;
                
                model_cfg.thrblk_boost_short = SYS_NP_THRBLK_BOOST_SHRT_SP;
                model_cfg.thrblk_boost_normal = SYS_NP_THRBLK_BOOST_NORM_SP;
                model_cfg.thrblk_boost_long = SYS_NP_THRBLK_BOOST_LONG_SP;
                
                model_cfg.thrblk_sustain_40pulses_esp = SYS_NP_THRBLK_SUSTAIN_SP_ESP;
                model_cfg.thrblk_sustain_40pulses_shrt = SYS_NP_THRBLK_SUSTAIN_SP_SHRT;                
                
                model_cfg.thrblk_bst_1st_long_cold = SYS_NP_THRBLK_BST_1ST_LONG_SP;
                model_cfg.thrblk_bst_1st_cold = SYS_NP_THRBLK_BST_1ST_SP;
            break;
        }
    }
}
