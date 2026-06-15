/** 
 * @file:   Input_filtering.c
 * @brief:  Read and debounce routine for every physical switch.
 * 8 reading for each input @ 10ms. True value is 8 consecutive reading are HIGH
 * False value even if only one reading of 8 is LOW
 * @author: Matteo Stecca
 *
 */

#include "mcc_generated_files/mcc.h"
#include "communication.h"
#include "Input_filtering.h"
#include "system_tic.h"
#include "menu_fnct.h"
#include "Debug.h"

///Function prototype
volatile union byte_split Transition_keys;
volatile union byte_split actual_keys;

uint8_t keys_delay;
uint8_t filtered_ext_sw_status;
uint8_t milk_key_menu_sts;

union 
{
    uint8_t all_beverage;
    struct
    {
        uint8_t short_coffee  :1;
        uint8_t long_coffee   :1;
        uint8_t milk          :1;
    }single_bev;
}get_prog_rq;


/*
 * Permette di sapaere se tramite tasti si sta richiedendo la programmazione di qualche bevanda
 */
uint8_t GET_key_prg_rq (void)
{
    return(get_prog_rq.all_beverage);
}

/*
 * Restutisce lo stato filtrato degli sw esterni per gli accessori
 */
uint8_t GET_ext_sw_combo()
{
    return (filtered_ext_sw_status);
}

/*
 * Restituisco il tipo di pressione associata al tasto milk, usato solo nel modo menù
 */
uint8_t GET_milk_menu_sts()
{
    return (milk_key_menu_sts);
}

/*
 * Definisce il tempo che intercorre fra quanto un tasto è premuto e l'effettiva 
 * gestione dello stimolo dal fw. Serve per la pressione simultanea dei tasti
 */
void INPUT_FILTERING_set_key_delay_time(uint8_t delay_ms)
{
    keys_delay = delay_ms;
}


//------------------------------------------------------------------------------
///
/// input filtering function 
/// @param none
/// @return none
//------------------------------------------------------------------------------
void input_filtering (void)
{
    static uint8_t short_coffee_prog_timer, long_coffee_prog_timer;
 	static uint8_t milk_key_status, milk_key_long_press;
    static uint8_t keys_delay_timer;
    uint8_t tmp_actual_keys;
    
    static uint8_t ext_sw_timer, ext_sw_status;
    
    static bit mem_ifd_combo;
   
    Transition_keys.entire_byte = 0x00;
       
    tmp_actual_keys = (SpiRxBuff.dy_key_status & 0x07); //tutti i tasti senza switch esterni
    
    //nessun tasto premuto, precarico timer delay
    if (tmp_actual_keys == 0)
    {
        keys_delay_timer = keys_delay;
        actual_keys.entire_byte = (SpiRxBuff.dy_key_status & 0x18); // in ogni caso faccio passare i bit relativi agli switch esterni
    }
    //qualche tasto premuto, eseguo il ritardo e al termine popolo il byte actual_keys
    else
    {
        if (keys_delay_timer != 0 && GET_Sw10msTIC())
            keys_delay_timer --;
        
        if (keys_delay_timer == 0)
        {
            //creation of the transition signal ( low to high )
            Transition_keys.entire_byte = (actual_keys.entire_byte ^ SpiRxBuff.dy_key_status) & SpiRxBuff.dy_key_status;
            actual_keys.entire_byte = SpiRxBuff.dy_key_status;
        }
    }
    
    COMBOKEY_get_data(actual_keys.entire_byte,Transition_keys.entire_byte);
    
    if (ACT_SHORT_COFFEE_KEY)
    {
        if(GET_Sw100msTIC() && short_coffee_prog_timer != 0)
            short_coffee_prog_timer --;
        
        if (short_coffee_prog_timer == 0)
            get_prog_rq.single_bev.short_coffee = 1;
    }
    else
    {
        get_prog_rq.single_bev.short_coffee = 0;
        short_coffee_prog_timer = CHAR_ENTER_PROG_TIME;
    }
        
    if (ACT_LONG_COFFEE_KEY)
    {
        if(GET_Sw100msTIC() && long_coffee_prog_timer != 0)
            long_coffee_prog_timer --;
        
        if (long_coffee_prog_timer == 0)
            get_prog_rq.single_bev.long_coffee = 1;   
    }
    else
    {
        get_prog_rq.single_bev.long_coffee = 0;
        long_coffee_prog_timer = CHAR_ENTER_PROG_TIME;
    }
    
          
/***************************************************************************
 * Gestione particolare del funzionamento del testo MILK durante l'esecuzione
 * del menù
 ****************************************************************************/
    #define LOAD_MILK_LONG_PRESS_TIMER 30
        
    switch (milk_key_status)
    {
        case 0 :
            milk_key_menu_sts = MILK_KEY_IDLE;
            milk_key_long_press = LOAD_MILK_LONG_PRESS_TIMER;

            //transizione low to high ?
            if (TRN_HOT_FOAM_KEY)
                milk_key_status = 1;
        break;
        
        case 1:
            //vedo ancora il tasto premuto?
            if (ACT_WARM_MILK_KEY)
            {
                if (milk_key_long_press != 0 && GET_Sw100msTIC())
                    milk_key_long_press --;
        
                if (milk_key_long_press == 0)
                {
                    milk_key_menu_sts = MILK_KEY_LONG_PRESS;
                    milk_key_status = 0;
                }
            }
            //il tasto non è più premuto
            else
            {
                milk_key_status = 0;
                milk_key_menu_sts = MILK_KEY_SHORT_PRESS;
            }
        break;
    }
    
/******************************************************************************
 * gestione particolare per gli sw ingressi caraffa latte / pippa deca 
 ******************************************************************************/
    ext_sw_status = ((actual_keys.entire_byte & MASK_EXT_SW)>>3);
    
    //nessun accessorio inserito, tengo vivo il timer di filtro 
    if (ext_sw_status == 3)
    {
        ext_sw_timer = LOAD_EXT_SW_TIMER;
        filtered_ext_sw_status = NO_ACCESSORIES;
        
        mem_ifd_combo = 0;
    }
    else
    {
        if (ext_sw_timer != 0 && GET_Sw100msTIC())
            ext_sw_timer --;
        
        if (ext_sw_timer == 0)
        {
            if (ext_sw_status == 0)
            {
                mem_ifd_combo = 1;
                filtered_ext_sw_status = IFD_CARAFE;
            }
            else
            {
                if (mem_ifd_combo == 0)
                    filtered_ext_sw_status = DESC_WATER_PIPE;
                else
                    filtered_ext_sw_status = NO_ACCESSORIES;
            }
        }
    }
}