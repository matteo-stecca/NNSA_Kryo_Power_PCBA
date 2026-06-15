/*
 * Gestore della preselezione delle bevande durante la fase di heat up.
 * Restituisce quale bevanda è stata preselezionata.
 */

#include "beverage_preselection.h"
#include "Input_filtering.h"
#include "click_clack_sound_mng.h"
#include "mls_manager.h"
#include "milk_fnct_V2.h"

union
{
    uint8_t all_beverages;
    
    struct
    {
        uint8_t short_cof:1;
        uint8_t long_cof:1;
        uint8_t milk:1;
    }s_presel;
}u_presel;

uint8_t preselection_mode;

void PRESELECTION_beverage_ini ()
{
    preselection_mode = 0;
    u_presel.all_beverages = 0;
}

/*
 * Definizione di quali bevande posso essere selezionate in base al modo di funzionamento 
 * della macchina.
 */
void PRESELECTION_beverage_enable (uint8_t mode)
{
    preselection_mode = mode;
}

/*
 * Manager delle preselezioni bevande in riscaldamento
 * ammessa una sola preselezione per volta
 */
void PRESELECTION_beverage_run ()
{
    if (preselection_mode == MODE_ALL_BEVERAGE)
    {
        if (TRN_SHORT_COFFEE_KEY)
        {
            if (!u_presel.s_presel.short_cof)
            {
                CLICK_CLACK_SOUND_rq_exec();
                
                u_presel.s_presel.short_cof = 1;
                u_presel.s_presel.long_cof = 0;
                u_presel.s_presel.milk = 0;
            }
            else
            {
                if(CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                    CLICK_CLACK_SOUND_rq_exec();
                
                u_presel.s_presel.short_cof = 0;
        }
                
        }
        else if (TRN_LONG_COFFEE_KEY)
        {
            if (!u_presel.s_presel.long_cof)
            {
                CLICK_CLACK_SOUND_rq_exec();
                
                u_presel.s_presel.long_cof = 1;
                u_presel.s_presel.short_cof = 0;
                u_presel.s_presel.milk = 0;
            }
            else
            {
                if(CLICK_CLACK_SOUND_get_status() == CLICK_CLACK_COMPLETE)
                    CLICK_CLACK_SOUND_rq_exec();                
                
                u_presel.s_presel.long_cof = 0;
            }
        }
//        else if (TRN_WARM_MILK_KEY)
//        {
//            if (!u_presel.s_presel.milk)
//            {
//                if(GET_ext_sw_combo() == IFD_CARAFE && MLS_get_status() == MILK_FULL)
//                    CLICK_CLACK_SOUND_rq_exec();
//                
//                MILK_presel_rq(PRESEL_ENGAGE);
//                
//                u_presel.s_presel.long_cof = 0;
//                u_presel.s_presel.short_cof = 0;
//                u_presel.s_presel.milk = 1;
//            }
//            else
//            {
//                u_presel.s_presel.milk = 0;
//                MILK_presel_rq(PRESEL_DISENGAGE);
//            }
//        }
    }
//    else if (preselection_mode == MODE_ONLY_MILK)
//    {
//        u_presel.s_presel.short_cof = 0;
//        u_presel.s_presel.long_cof = 0;
//        
//        if (TRN_WARM_MILK_KEY)
//        {           
//            if (!u_presel.s_presel.milk)
//            {
//                if(GET_ext_sw_combo() == IFD_CARAFE && MLS_get_status() == MILK_FULL)
//                    CLICK_CLACK_SOUND_rq_exec();
//    
//                MILK_presel_rq(PRESEL_ENGAGE);
//                u_presel.s_presel.milk = 1;
//            }
//            else
//            {
//                u_presel.s_presel.milk = 0;
//                MILK_presel_rq(PRESEL_DISENGAGE);
//            }
//        }
//    }
    else
    {
        u_presel.s_presel.short_cof = 0;
        u_presel.s_presel.long_cof = 0;
        u_presel.s_presel.milk = 0;
    }
}

/*
 * Ritorna la bevanda preselezionata. Se ne esiste una
 */
uint8_t PRESELECTION_beverage_get_rq()
{
    return (u_presel.all_beverages);
}