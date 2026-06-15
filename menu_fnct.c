
#include "mcc_generated_files/mcc.h"
#include "menu_fnct.h"
#include "system_tic.h"
#include "led_cfg.h"
#include "auto_off_fnct.h"
#include "eeprom_mng.h"
#include "Descale_fnct.h"
#include "Input_filtering.h"
#include "statistical_mng.h"
#include "Debug.h"

bit exec_emptying;
bit fl_wait_for_no_milk_key;

uint8_t  menu_level;
uint8_t filtered_key_status;
uint8_t filtered_key_trn;
uint8_t menu_enter_timer;
uint16_t menu_timer;

typedef struct
{
    uint8_t unit;
    uint8_t dozen;
    uint8_t hundres;
    uint8_t thousand;
    uint8_t tens_of_thoudsand;
}s_numb_elem;

s_numb_elem pt_numb_elem;

union{
    uint8_t all_key_memory;
    struct{
        uint8_t mem_warm_milk:1;
        uint8_t mem_cof_long:1;
        uint8_t mem_cof_short:1;
    }s_single_key;
}u_keys_mem;


bit combokey_timer_expired ();
void split_number (uint32_t value_to_process, s_numb_elem *pt_struct);

uint8_t blink_led_exec (uint8_t led_idx, uint8_t blinks_number);
typedef enum
{
    BLINK_IN_PROGRESS = 0,
    BLINK_COMPLETE,
            
    BLINK_LAST
            
}e_blinkblink_sts;


bit vis_count_stat (s_numb_elem *pt_struct);

/*
 * Funzione di inizializzazione
 */
void COMBOKEY_ini()
{
    menu_level = 0;
    menu_enter_timer = LOAD_MENU_MODE_TIMER;
    fl_wait_for_no_milk_key = 1;
    u_keys_mem.all_key_memory = 0;
}

//byte di tasti proveiente della spi e da processare
void COMBOKEY_get_data(uint8_t act_keys, uint8_t trn_keys)
{
    filtered_key_status = act_keys;
    filtered_key_trn = (trn_keys | 0x18);
}

/*
 * Ritorna lo stato di avanzamento della funzione menù
 */
uint8_t COMBOKEY_get_status ()
{
    return (menu_level);
}

/*
 * Verifica la richiesta di esecuzione della funzione clean, l'unica che può essere 
 * avviata da combo tasti
 */
bit COMBOKEY_get_emptying_rq ()
{
    return (exec_emptying);
}

/*
 * Resetta la richiesta esecuzione svuoatamento.
 */
void COMBOKEY_clean_emptying_rq()
{
    exec_emptying = 0;   
}

/*
 * Funzione da inserire in RTU. Monitora la richiesta di ingresso nel modo menù
 */
bit COMBOKEY_check_for_menu_rq ()
{
    static bit menu_rq;
    
    if (menu_enter_timer != 0 && GET_Sw100msTIC())
        menu_enter_timer --;
    
    if (filtered_key_status == COMBO_IDLE)
        fl_wait_for_no_milk_key = 0;

    if (filtered_key_status == COMBO_IDLE || fl_wait_for_no_milk_key == 1)
    {
        menu_enter_timer = LOAD_MENU_MODE_TIMER;
        menu_rq = 0;
    }
    else
    {
        if (filtered_key_status == COMBO_FOR_MENU_ENTER)
        {
            if (menu_enter_timer == 0)
            {
                //tempo di skip per inattività
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_WAIT_FOR_NO_KEY; //COMBOKEY_DEFINE_OPTION;
                menu_rq = 1;
            }
            else
                menu_rq = 0;
        }
        //particolare voce nascosta per sblocco deca - richiesta extra erogazioni IFD
        #ifdef DESCALE_BLOCK_MODE_ON
            else if (filtered_key_status == COMBO_SET_DESC_BLOCK && EeUserPar.alm_ee.single_alm.desc_rqst_ext_pls == 0)
            {
                if (menu_enter_timer == 0)
                {
                    //tempo di skip per inattività
                    menu_timer = LOAD_MENU_EXIT_TIMER;
                    menu_level = COMBOKEY_UNLOCK_DECA;
                    menu_rq = 1;
                }
                else
                    menu_rq = 0;            
            }
        #endif        
        else
        {
            menu_rq = 0;
            menu_enter_timer = LOAD_MENU_MODE_TIMER;
        }
    }

    return (menu_rq);
}

/*
 * Modo di funzionamento MENU. E' per cazzi suoi.
 */
void COMBOKEY_mng()
{
    uint32_t tot_coffee;
    
    fl_wait_for_no_milk_key = 1;
    
    static uint8_t unlock_seqeunce;
    static uint8_t hold_button_timer;
    static uint8_t fl_led_toggle;
    
    switch (menu_level)
    {
        case COMBOKEY_WAIT_FOR_NO_KEY:
            if (!ACT_WARM_MILK_KEY)
                menu_level = COMBOKEY_DEFINE_OPTION;
            
            menu_timer = LOAD_MENU_EXIT_TIMER;
            
            LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
            LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
            LedCfg.status[LED_MILK] = SET_OFF;
            LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
            LedCfg.status[LED_CLEAN] = SET_BLINK_FAST;
        break;
        
        case COMBOKEY_DEFINE_OPTION:
            //Time is expired. Auto exit
            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;

            u_keys_mem.all_key_memory = 0;
            
             LedCfg.status[LED_ESPRESSO_COFFEE] = SET_OFF;
             LedCfg.status[LED_LONG_COFFEE] = SET_OFF;
             LedCfg.status[LED_MILK] = SET_OFF;
             LedCfg.status[LED_DESCALE] = SET_BLINK_FAST;
             LedCfg.status[LED_CLEAN] = SET_BLINK_FAST;
            
            if (filtered_key_trn == COMBO_SET_AUTO_OFF)
            {
                LED_ini();
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_CHANGE_AUTOFF;
            }
            else if (filtered_key_trn == COMBO_SET_EMPTYING)
            {
                LED_ini();
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_RQ_EMPTYING;
            }
            else if (filtered_key_trn == COMBO_SET_WAT_HARDNESS)
            {
                LED_ini();
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_CHANGE_WAT_HARDNESS;
            }
            else if (filtered_key_trn == COMBO_SET_STAT_MODE)
            {
                LED_ini();
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_STAT_MODE;
            }
             
            //if (TRN_HOT_FOAM_KEY) -- Condizione originaria, e SBALLLIATA
            else if (filtered_key_trn == COMBO_SET_FACT_RST)
            {
                LED_ini();
                menu_timer = LOAD_MENU_EXIT_TIMER;
                menu_level = COMBOKEY_DEFAULT_RESET;
            }
            else;
        break;

        case COMBOKEY_CHANGE_AUTOFF:
            
            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;

            //nessun tasto premuto, mostro il livello attuale di setting
            if (filtered_key_trn == COMBO_IDLE)
            {
                switch (EeUserPar.auto_off_timer_idx)
                {
                    case AUTO_OFF_TABLE_POS_MIN_IDX:
                        LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                        break;

                    case AUTO_OFF_TABLE_POS_MED_IDX:
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                        break;

                    case AUTO_OFF_TABLE_POS_MAX_IDX:
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                        break;
                }
            }
            else if (filtered_key_trn == COMBO_AUTO_OFF_8HOURS) 
            {
                DATAEE_update_param(IDX_PAR_AUTO_OFF_TIME, AUTO_OFF_TABLE_POS_MAX_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                ONOFF_reload();
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_short = 1;
            }
            else if (filtered_key_trn == COMBO_AUTO_OFF_30MIN) 
            {
                DATAEE_update_param(IDX_PAR_AUTO_OFF_TIME, AUTO_OFF_TABLE_POS_MED_IDX);

                menu_timer = LOAD_MENU_OK_BLINK;
                LED_ini();
                ONOFF_reload();
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_long = 1;
            }
            
            //if (GET_ext_sw_combo() == NO_ACCESSORIES && GET_milk_menu_sts() == MILK_KEY_SHORT_PRESS && !ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY)
            if (GET_ext_sw_combo() == NO_ACCESSORIES && TRN_HOT_FOAM_KEY)
            {
                DATAEE_update_param(IDX_PAR_AUTO_OFF_TIME, AUTO_OFF_TABLE_POS_MIN_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                ONOFF_reload();
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_warm_milk = 1;
            }
        break;
            
        case COMBOKEY_RQ_EMPTYING:
            exec_emptying = 1;
            menu_level = COMBOKEY_COMPLETE;
        break;

        case COMBOKEY_CHANGE_WAT_HARDNESS:

            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;
            
            LED_ini();
            
            //nessun tasto premuto, mostro il setting attuale
            if (filtered_key_trn == COMBO_IDLE)
            {
                switch (EeUserPar.water_hardness_idx)
                {
                    case DESC_TABLE_ALM0_IDX:
                      LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                    break;

                    case DESC_TABLE_ALM1_IDX:
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                    break;

                    case DESC_TABLE_ALM2_IDX:
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                    break;

                    case DESC_TABLE_ALM3_IDX:
                        LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                    break;

                    case DESC_TABLE_ALM4_IDX:
                        LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_SLOW;
                        LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_SLOW;
                    break;
                }
            }
            else if (filtered_key_trn == COMBO_WAT_HARD_L1)
            {
                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM1_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_long = 1;
            }            
            else if (filtered_key_trn == COMBO_WAT_HARD_L2)
            {
                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM2_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_short = 1;
            }            
            else if (filtered_key_trn == COMBO_WAT_HARD_L3)
            {
                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM3_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_warm_milk = 1;
                u_keys_mem.s_single_key.mem_cof_long = 1;
            }            
            else if (filtered_key_trn == COMBO_WAT_HARD_L4)
            {
                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM4_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_long = 1;
                u_keys_mem.s_single_key.mem_cof_short = 1;
            }            
            else if (filtered_key_trn == COMBO_WAT_HARD_L0)
            {
                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM0_IDX);
                LED_ini();
                menu_timer = LOAD_MENU_OK_BLINK;
                
                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_warm_milk = 1;
            }
            else;
            
//            if (GET_ext_sw_combo() == NO_ACCESSORIES && TRN_HOT_FOAM_KEY)
//            {
//                DATAEE_update_param(IDX_PAR_WATER_HARDNESS, DESC_TABLE_ALM0_IDX);
//                LED_ini();
//                menu_timer = LOAD_MENU_OK_BLINK;
//                
//                menu_level = COMBOKEY_SHOW_OK;
//                u_keys_mem.all_key_memory = 0;
//                u_keys_mem.s_single_key.mem_warm_milk = 1;
//            }
        break;

        case COMBOKEY_DEFAULT_RESET:

            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;
            
            //avvenuta pressione tasto latte a conferma dell'azione
            //if (GET_milk_menu_sts() == MILK_KEY_SHORT_PRESS)
            if(TRN_HOT_FOAM_KEY)
            {
                EEPROM_set_block_to_default(BLOCK_FACTORY_PARAM);
                EEPROM_set_block_to_default(BLOCK_USER_PARAM);
                menu_timer = LOAD_MENU_OK_BLINK;

                menu_level = COMBOKEY_SHOW_OK;
                u_keys_mem.all_key_memory = 0;
                u_keys_mem.s_single_key.mem_cof_long = 1;
                u_keys_mem.s_single_key.mem_cof_short = 1;
                u_keys_mem.s_single_key.mem_warm_milk = 1;
            }
            else
            {
                LedCfg.status[LED_MILK] = SET_BLINK_SLOW;
            }
        break;

        case COMBOKEY_STAT_MODE:
            
            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;
            
            switch (filtered_key_trn)
            {
                case COMBO_STAT_TOT_COFFEE:
                    tot_coffee = EeStatAbsPar.abs_cnt_long_cof_tot + EeStatAbsPar.abs_cnt_short_cof_tot;
                    split_number(tot_coffee, &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;

                case COMBO_STAT_TOT_MILK:
                    split_number(EeStatAbsPar.abs_cnt_milk_tot, &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;

                case COMBO_STAT_COF_LIT:
                    split_number((EeStatAbsPar.abs_water_cof_qty / PULSE_per_LITER_COFFEE), &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;

                case COMBO_STAT_IFD_LIT:
                    split_number((EeStatAbsPar.abs_water_cap_qty / PULSE_per_LITER_IFD), &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;

                case COMBO_STAT_TOT_DESC_OK:
                    split_number(EeStatAbsPar.abs_cnt_descale_tot, &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;

                case COMBO_STAT_TOT_DESC_KO:
                    split_number(EeStatAbsPar.abs_cnt_descale_ko_tot, &pt_numb_elem);
                    menu_level = COMBOKEY_SHOW_STAT_COUNT;
                break;
            }
        break;
            
        case COMBOKEY_SHOW_OK:
            //if (combokey_timer_expired() == 1 || GET_milk_menu_sts() == MILK_KEY_LONG_PRESS)
            if (combokey_timer_expired() == 1 || PRG_HOT_FOAM_KEY)
                menu_level = COMBOKEY_COMPLETE;
            
            if(u_keys_mem.all_key_memory != 0)
            {
                if(u_keys_mem.s_single_key.mem_cof_long) LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;
                if(u_keys_mem.s_single_key.mem_cof_short)LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
                if(u_keys_mem.s_single_key.mem_warm_milk)LedCfg.status[LED_MILK] = SET_BLINK_FAST;
            }
        break;
            
        case COMBOKEY_SHOW_STAT_COUNT:
            if (vis_count_stat(&pt_numb_elem) == 1)
                menu_level = COMBOKEY_COMPLETE;
        break;
        
        //richiesta extra erogazioni IFD - tempo che vado a comperare il decalcificante e torno...
        case COMBOKEY_UNLOCK_DECA:
            
            if (hold_button_timer!= 0 && GET_Sw100msTIC())
                hold_button_timer --;
            
            if (GET_Sw500msTIC())
                fl_led_toggle = !fl_led_toggle;
            
            if (fl_led_toggle)
            {
                LedCfg.status[LED_DESCALE] = SET_ON;
                LedCfg.status[LED_CLEAN] = SET_OFF;
            }
            else
            {
                LedCfg.status[LED_DESCALE] = SET_OFF;
                LedCfg.status[LED_CLEAN] = SET_ON;
            }
            
            switch(unlock_seqeunce)
            {
                //attesa per nessun tasto premuto
                case 0:
                    if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                        unlock_seqeunce = 1;
                break;
                
                //attesa per il tasto giusto
                case 1:
                    if (ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                    {
                        hold_button_timer = 10;
                        unlock_seqeunce = 2;
                    }
                    break;
                    
                case 2:
                    //se lascio il tasto esco
                    if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                    {
                        menu_level = COMBOKEY_COMPLETE;
                        unlock_seqeunce = 0;
                    }
                    
                    if (hold_button_timer == 0)
                    {
                        unlock_seqeunce = 3;
                        hold_button_timer = 10;
                    }
                    
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                break;
                    
                case 3:
                    //se lascio il tasto esco
                    if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                    {
                        menu_level = COMBOKEY_COMPLETE;
                        unlock_seqeunce = 0;
                    }
                
                    if (hold_button_timer == 0)
                    {
                        unlock_seqeunce = 4;
                        hold_button_timer = 10;
                    }
                    
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                    LedCfg.status[LED_LONG_COFFEE] = SET_ON;
                break;
                    
                case 4:
                    //se lascio il tasto esco
                    if (!ACT_SHORT_COFFEE_KEY && !ACT_LONG_COFFEE_KEY && !ACT_WARM_MILK_KEY)
                    {
                        menu_level = COMBOKEY_COMPLETE;
                        unlock_seqeunce = 0;
                    }
                    
                    if (hold_button_timer == 0)
                    {
                        unlock_seqeunce = 5;
                        hold_button_timer = 25;
                    }
                    
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_ON;
                    LedCfg.status[LED_LONG_COFFEE] = SET_ON;       
                    LedCfg.status[LED_MILK] = SET_ON;
                break;
                    
                case 5:
                    
                    if (hold_button_timer == 0)
                    {
                        menu_level = COMBOKEY_COMPLETE;
                        unlock_seqeunce = 0;
                    }
                    
                    LedCfg.status[LED_ESPRESSO_COFFEE] = SET_BLINK_FAST;
                    LedCfg.status[LED_LONG_COFFEE] = SET_BLINK_FAST;       
                    LedCfg.status[LED_MILK] = SET_BLINK_FAST;
                    
                    //mai resettare! solo una volta in tutta la vita della macchina
                    DATAEE_update_param(IDX_SYS_DECA_RQST_EXTRA_PULSE,1);
                    DATAEE_update_param(IDX_SYS_DECA_EXRA_PULSE_ENABLE,1);
                break;
                
                default:
                    break;
            }
        break;        
    
        case COMBOKEY_COMPLETE:
        break;
    }
}
        
/*
 * Semplicemente gestice il timer e genera un ritorno alto allo scadere. 
 * Fatto per risparmiare qualcosa di flash
 */
bit combokey_timer_expired ()
{
    if (menu_timer != 0 && GET_Sw100msTIC())
        menu_timer --;
    
    if (menu_timer == 0)
        return (1);
    else
        return (0);
}

/*
 * Restituisce la componente richieta del numero dato in ingresso.
 */
void split_number (uint32_t value_to_process, s_numb_elem *pt_struct)
{
    pt_struct->unit = value_to_process % 10; //<unità
    pt_struct->dozen =(value_to_process % 100) / 10; //<decine
    pt_struct->hundres =(value_to_process % 1000) / 100; //<centinaia
    pt_struct->thousand =(value_to_process % 10000) / 1000; //<migliaia
    pt_struct->tens_of_thoudsand =(value_to_process / 10000); //<decine di migliaia
}

/*
 * si occupa di visualizzare il conteggio di ogni variabile in ingresso.  Resituisce lo stato di avanzamento
 */
bit vis_count_stat (s_numb_elem *pt_struct)
{
    #define START           0
    #define UNIT            1
    #define DOZEN           2
    #define HUNDRES         3
    #define THOUSAND        4
    #define T_O_THOUNSAD    5
    #define FINIO           6

    static uint8_t show_item;
    uint8_t blink_progress;
    
    LED_ini();
    
    switch (show_item)
    {
        case START:
                show_item = UNIT;                
        break;
            
        case UNIT:

            blink_progress = blink_led_exec(LED_ESPRESSO_COFFEE,pt_struct ->unit);

            if (blink_progress == BLINK_COMPLETE)
                show_item = DOZEN;
            
        break;
            
        case DOZEN:

            blink_progress = blink_led_exec(LED_LONG_COFFEE,pt_struct ->dozen);

            if (blink_progress == BLINK_COMPLETE)
                show_item = HUNDRES;

        break;
        
        case HUNDRES:

            blink_progress = blink_led_exec(LED_MILK,pt_struct ->hundres);

            if (blink_progress == BLINK_COMPLETE)
                show_item = THOUSAND;
            
        break;            
            
        case THOUSAND:

            blink_progress = blink_led_exec(LED_DESCALE,pt_struct ->thousand);

            if (blink_progress == BLINK_COMPLETE)
                show_item = T_O_THOUNSAD;
            
        break;            
            
        case T_O_THOUNSAD:

            blink_progress = blink_led_exec(LED_CLEAN,pt_struct ->tens_of_thoudsand);
            
            if (blink_progress == BLINK_COMPLETE)
                show_item = FINIO;
            break;

        case FINIO:
            show_item = START;
            break;
    }
    
    if (show_item != FINIO)
        return (0);
    else
        return (1);
}


/*******************************************************************************
 * uint8_t blink_led_exec (uint8_t led_idx, uint8_t blinks_number)
 * @param led_idx
 * @param blinks_number
 * @return 
 ******************************************************************************/
uint8_t blink_led_exec (uint8_t led_idx, uint8_t blinks_number)
{
    #define LOAD_BLINK_TIMER    50 //0.5s @10ms TIC

    #define BLINK_BLINK_START           0
    #define BLINK_BLINK_ON              1
    #define BLINK_BLINK_OFF             2
    #define BLINK_BLINK_CHECK_POINT     3
    #define BLINK_BLINK_END_PAUSE       4
    #define BLINK_BLINK_COMPLETE        5
    
    static uint8_t blink_blink,blink_time = 20;
    static uint8_t local_blink_counter;
    
    static uint8_t return_blink_phase;
    
    if (blink_time != 0 && GET_Sw10msTIC())
        blink_time --;
    
    switch (blink_blink)
    {
        case BLINK_BLINK_START:
            
            return_blink_phase = BLINK_IN_PROGRESS;
            
            if (blinks_number != 0)
            {
                if (blink_time == 0)
                {
                    local_blink_counter = blinks_number;
                    blink_blink = BLINK_BLINK_ON;
                    blink_time = LOAD_BLINK_TIMER;
                }
            }
            else
                blink_blink = BLINK_BLINK_COMPLETE;
        break;
            
        case BLINK_BLINK_ON:
            
            return_blink_phase = BLINK_IN_PROGRESS;
            
            if (blink_time != 0)
                LedCfg.status[led_idx] = SET_ON;
            else
            {
                blink_blink = BLINK_BLINK_OFF;
                blink_time = LOAD_BLINK_TIMER;
            }
        break;
            
        case BLINK_BLINK_OFF:
            
            return_blink_phase = BLINK_IN_PROGRESS;
            
            if (blink_time != 0)
                LedCfg.status[led_idx] = SET_OFF;
            else
                blink_blink = BLINK_BLINK_CHECK_POINT;
        break;
            
        case BLINK_BLINK_CHECK_POINT:
            return_blink_phase = BLINK_IN_PROGRESS;
            
            if (local_blink_counter != 0 )
                local_blink_counter --;
            
            if (local_blink_counter == 0)
            {
                blink_blink = BLINK_BLINK_END_PAUSE;
                blink_time = 10;
            }
            else
            {
                blink_blink = BLINK_BLINK_ON;
                blink_time = LOAD_BLINK_TIMER;
            }
        break;
        
        case BLINK_BLINK_END_PAUSE:
            //pausa di 1s finale - altrimenti non si capisce che ha finito 
            return_blink_phase = BLINK_IN_PROGRESS;
            
            if (blink_time == 0)
                blink_blink = BLINK_BLINK_COMPLETE;
        break;
            
        case BLINK_BLINK_COMPLETE:
            return_blink_phase = BLINK_COMPLETE;
            blink_blink = BLINK_BLINK_START;
            blink_time = 20;
        break;
            
        default :
            blink_blink = START;
        break;
    }
    
    return (return_blink_phase);
    
    #undef BLINK_BLINK_START           
    #undef BLINK_BLINK_ON              
    #undef BLINK_BLINK_OFF             
    #undef BLINK_BLINK_CHECK_POINT     
    #undef BLINK_BLINK_COMPLETE        
}