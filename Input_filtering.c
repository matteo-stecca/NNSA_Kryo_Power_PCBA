/**
 * @file:   Input_filtering.c
 * @brief:  Routine per la gestione degli stati associati ai tasti.
 *          Segnale di transizione a rilascio, segnale di programmazione per
 *          pressione prolungata, segnale di stato attuale.
 * @Author : L'unico, l'inimitabile, il supremo, Matteo Steccaaaaaa
 * @Date : AD 19 Maggio 2020 - In piena fase 2 Covid-19. The plague
 */

#include "mcc_generated_files/mcc.h"
#include "communication.h"
#include "Input_filtering.h"
#include "system_tic.h"
#include "menu_fnct.h"
#include "Debug.h"

static uint8_t init_rqst;

uint8_t filtered_ext_sw_status;

///Function prototype
union byte_split Transition_keys;
union byte_split actual_keys;
union byte_split Prg_keys;

static union 
{
    uint8_t all_key;
    struct
    {
        uint8_t bit_0:1;
        uint8_t bit_1:1;
        uint8_t bit_2:1;
        uint8_t bit_3:1;
        uint8_t bit_4:1;
        uint8_t bit_5:1;
        uint8_t bit_6:1;
        uint8_t bit_7:1;
    }s_local_act_key_bit;
}u_local_act_key;
    
static union 
{
   uint8_t all_key;
   struct
   {
       uint8_t bit_0:1;
       uint8_t bit_1:1;
       uint8_t bit_2:1;
       uint8_t bit_3:1;
       uint8_t bit_4:1;
       uint8_t bit_5:1;
       uint8_t bit_6:1;
       uint8_t bit_7:1;
   }s_local_trn_key_bit;

}u_local_trn_key;    
    
static union 
{
   uint8_t all_key;
   struct
   {
       uint8_t bit_0:1;
       uint8_t bit_1:1;
       uint8_t bit_2:1;
       uint8_t bit_3:1;
       uint8_t bit_4:1;
       uint8_t bit_5:1;
       uint8_t bit_6:1;
       uint8_t bit_7:1;
   }s_local_prg_key_bit;
}u_local_prg_key;    

/******************************************************************************
Initialization function for keys reading routine
*******************************************************************************/
void input_filtering_ini()
{
    init_rqst = 1;
}

/******************************************************************************
 * Richiesta reset delle variabili contententi lo stato dei tasti
 * 
*******************************************************************************/
void RST_key_status()
{
    actual_keys.entire_byte = 0;
    u_local_act_key.all_key = 0;
    Transition_keys.entire_byte = 0; 
    u_local_trn_key.all_key = 0;
    Prg_keys.entire_byte = 0;
    u_local_prg_key.all_key = 0; 
}


/******************************************************************************
 * Restutisce lo stato filtrato degli sw esterni per gli accessori
*******************************************************************************/
uint8_t GET_ext_sw_combo()
{
    return (filtered_ext_sw_status);
}

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key1_status (uint8_t key_actual_status, uint8_t reset);

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key2_status (uint8_t key_actual_status, uint8_t reset);

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key3_status (uint8_t key_actual_status, uint8_t reset);

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key4_status (uint8_t key_actual_status, uint8_t reset);

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key5_status (uint8_t key_actual_status, uint8_t reset);


/******************************************************************************
Vediamo di fare una routine fatta meglio con gestione dei tasti al rilaascio
*******************************************************************************/
void input_filtering (void)
{
    #define KEY_STS_IDLE        0
    #define KEY_STS_PRESSED     1
    #define KEY_STS_TRANSITION  2
    #define KEY_STS_PRG_RQST    3
    
    static uint8_t ext_sw_timer, ext_sw_status;
    static bit mem_ifd_combo;
    
    uint8_t local_short_coffee_key_sts;
    uint8_t local_long_coffee_key_sts;
    uint8_t local_warm_milk_key_sts;
    uint8_t local_ifd_switch1_key_sts;
    uint8_t local_ifd_switch2_key_sts;
    
    u_local_trn_key.all_key = 0;
    u_local_act_key.all_key = 0;
    u_local_prg_key.all_key = 0;
        
    local_short_coffee_key_sts  = GET_key1_status ((SpiRxBuff.dy_key_status & 0x01),init_rqst);
    local_long_coffee_key_sts   = GET_key2_status (((SpiRxBuff.dy_key_status & 0x02) >> 1),init_rqst);
    local_warm_milk_key_sts     = GET_key3_status (((SpiRxBuff.dy_key_status & 0x04) >> 2),init_rqst);
    local_ifd_switch1_key_sts   = GET_key4_status (((SpiRxBuff.dy_key_status & 0x08) >> 3),init_rqst);
    local_ifd_switch2_key_sts   = GET_key5_status (((SpiRxBuff.dy_key_status & 0x16) >> 4),init_rqst);
    
   if (init_rqst)
        init_rqst = 0;

    switch (local_short_coffee_key_sts)
    {
        case KEY_STS_IDLE:
            u_local_trn_key.s_local_trn_key_bit.bit_0 = 0;
            u_local_act_key.s_local_act_key_bit.bit_0 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_0 = 0;
        break;
        
        case KEY_STS_PRESSED:
            u_local_trn_key.s_local_trn_key_bit.bit_0 = 0;
            u_local_act_key.s_local_act_key_bit.bit_0 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_0 = 0;
        break;
            
        case KEY_STS_TRANSITION:
            u_local_trn_key.s_local_trn_key_bit.bit_0 = 1;
            u_local_act_key.s_local_act_key_bit.bit_0 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_0 = 0;
        break;
            
        case KEY_STS_PRG_RQST: 
            u_local_trn_key.s_local_trn_key_bit.bit_0 = 0;
            u_local_act_key.s_local_act_key_bit.bit_0 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_0 = 1;
        break;
            
        default:
            u_local_trn_key.s_local_trn_key_bit.bit_0 = 0;
            u_local_act_key.s_local_act_key_bit.bit_0 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_0 = 0;
        break;
    }    
    
    switch (local_long_coffee_key_sts)
    {
        case KEY_STS_IDLE:
            u_local_trn_key.s_local_trn_key_bit.bit_1 = 0;
            u_local_act_key.s_local_act_key_bit.bit_1 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_1 = 0;
        break;
        
        case KEY_STS_PRESSED:
            u_local_trn_key.s_local_trn_key_bit.bit_1 = 0;
            u_local_act_key.s_local_act_key_bit.bit_1 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_1 = 0;            
        break;
            
        case KEY_STS_TRANSITION:
            u_local_trn_key.s_local_trn_key_bit.bit_1 = 1;
            u_local_act_key.s_local_act_key_bit.bit_1 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_1 = 0;                        
        break;
            
        case KEY_STS_PRG_RQST:
            u_local_trn_key.s_local_trn_key_bit.bit_1 = 0;
            u_local_act_key.s_local_act_key_bit.bit_1 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_1 = 1;                        
        break;
            
        default:
            u_local_trn_key.s_local_trn_key_bit.bit_1 = 0;
            u_local_act_key.s_local_act_key_bit.bit_1 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_1 = 0;                        
        break;      
    }
    
    switch (local_warm_milk_key_sts)
    {
        case KEY_STS_IDLE:
            u_local_trn_key.s_local_trn_key_bit.bit_2 = 0;
            u_local_act_key.s_local_act_key_bit.bit_2 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_2 = 0;                        
        break;

        case KEY_STS_PRESSED:
            u_local_trn_key.s_local_trn_key_bit.bit_2 = 0;
            u_local_act_key.s_local_act_key_bit.bit_2 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_2 = 0;                        
        break;        
            
        case KEY_STS_TRANSITION:
            u_local_trn_key.s_local_trn_key_bit.bit_2 = 1;
            u_local_act_key.s_local_act_key_bit.bit_2 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_2 = 0;                        
        break;
            
        case KEY_STS_PRG_RQST:
            u_local_trn_key.s_local_trn_key_bit.bit_2 = 0;
            u_local_act_key.s_local_act_key_bit.bit_2 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_2 = 1;                        
        break;
            
        default:
            u_local_trn_key.s_local_trn_key_bit.bit_2 = 0;
            u_local_act_key.s_local_act_key_bit.bit_2 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_2 = 0;                        
        break;        
    }
    
    switch (local_ifd_switch1_key_sts)
    {
        case KEY_STS_IDLE:
            u_local_trn_key.s_local_trn_key_bit.bit_3 = 0;
            u_local_act_key.s_local_act_key_bit.bit_3 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_3 = 0;
        break;
        
        case KEY_STS_PRESSED:
            u_local_trn_key.s_local_trn_key_bit.bit_3 = 0;
            u_local_act_key.s_local_act_key_bit.bit_3 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_3 = 0;            
        break;          
            
        case KEY_STS_TRANSITION:
            u_local_trn_key.s_local_trn_key_bit.bit_3 = 1;
            u_local_act_key.s_local_act_key_bit.bit_3 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_3 = 0;            
        break;
            
        case KEY_STS_PRG_RQST:
            u_local_trn_key.s_local_trn_key_bit.bit_3 = 0;
            u_local_act_key.s_local_act_key_bit.bit_3 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_3 = 1;                        
        break;
            
        default:
            u_local_trn_key.s_local_trn_key_bit.bit_3 = 0;
            u_local_act_key.s_local_act_key_bit.bit_3 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_3 = 0;                        
        break;        
    }    
    
    switch (local_ifd_switch2_key_sts)
    {
        case KEY_STS_IDLE:
            u_local_trn_key.s_local_trn_key_bit.bit_4 = 0;
            u_local_act_key.s_local_act_key_bit.bit_4 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_4 = 0;
        break;
        
        case KEY_STS_PRESSED:
            u_local_trn_key.s_local_trn_key_bit.bit_4 = 0;
            u_local_act_key.s_local_act_key_bit.bit_4 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_4 = 0;            
        break;          
                    
        case KEY_STS_TRANSITION:
            u_local_trn_key.s_local_trn_key_bit.bit_4 = 1;
            u_local_act_key.s_local_act_key_bit.bit_4 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_4 = 0;            
        break;
            
        case KEY_STS_PRG_RQST:
            u_local_trn_key.s_local_trn_key_bit.bit_4 = 0;
            u_local_act_key.s_local_act_key_bit.bit_4 = 1;
            u_local_prg_key.s_local_prg_key_bit.bit_4 = 1;                        
        break;
            
        default:
            u_local_trn_key.s_local_trn_key_bit.bit_4 = 0;
            u_local_act_key.s_local_act_key_bit.bit_4 = 0;
            u_local_prg_key.s_local_prg_key_bit.bit_4 = 0;                        
        break;        
    }        
    
    actual_keys.entire_byte = u_local_act_key.all_key;
    Prg_keys.entire_byte = u_local_prg_key.all_key;
    Transition_keys.entire_byte = u_local_trn_key.all_key;
    
    COMBOKEY_get_data(actual_keys.entire_byte, Transition_keys.entire_byte);
    
    
/******************************************************************************
 * gestione particolare per gli sw ingressi caraffa latte / pippa deca
 ******************************************************************************/
    ext_sw_status = ((SpiRxBuff.dy_key_status & MASK_EXT_SW)>>3);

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

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key1_status (uint8_t key_actual_status, uint8_t reset)
{
    #define KEY_IDLE        0
    #define KEY_PRESS       1
    #define KEY_PRG_RQST    2    
    #define KEY_TRANSITION  3
    #define KEY_RESET       4

    #define LOAD_PRG_PRESS_TIMER 20
    
    static uint8_t prg_press_timer;
    static uint8_t status_key;
    
    static uint8_t return_value;
    
    if(reset)
        status_key = KEY_IDLE;
    
    switch (status_key)
    {
        case KEY_IDLE:
            return_value = KEY_STS_IDLE;
            
            if (key_actual_status == 1)
            {
                status_key = KEY_PRESS;
                prg_press_timer = LOAD_PRG_PRESS_TIMER;
            }
        break;

        case KEY_PRESS:
            //ho ancora il mio ditozzo sul tasto
            if (key_actual_status == 1)
            {
                return_value = KEY_STS_PRESSED;
                
                if (prg_press_timer != 0 && GET_Sw100msTIC())
                    prg_press_timer --;

                if (prg_press_timer == 0)      
                    status_key = KEY_PRG_RQST;
            }
            //non ho più il mio ditozzo sul tasto oppure voglio andare in 
            //modalità programmazione bevanda
            else
            {
                status_key = KEY_TRANSITION;
            }
        break;

        case KEY_PRG_RQST:
            if (key_actual_status == 1)
                return_value = KEY_STS_PRG_RQST;
            else
                status_key = KEY_RESET;
        break;
        
        case KEY_TRANSITION:
            return_value = KEY_STS_TRANSITION;
            status_key = KEY_RESET;
        break;
            
        case KEY_RESET:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
            
        default:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
    }
    
    return (return_value);
    
    #undef KEY_IDLE        
    #undef KEY_PRESS       
    #undef KEY_PRG_RQST        
    #undef KEY_TRANSITION  
    #undef KEY_RESET       
    #undef LOAD_PRG_PRESS_TIMER
}

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key2_status (uint8_t key_actual_status, uint8_t reset)
{
    #define KEY_IDLE        0
    #define KEY_PRESS       1
    #define KEY_PRG_RQST    2    
    #define KEY_TRANSITION  3
    #define KEY_RESET       4

    #define LOAD_PRG_PRESS_TIMER 20
    
    static uint8_t prg_press_timer;
    static uint8_t status_key;
    
    static uint8_t return_value;
    
    if(reset)
        status_key = KEY_IDLE;
    
    switch (status_key)
    {
        case KEY_IDLE:
            return_value = KEY_STS_IDLE;
            
            if (key_actual_status == 1)
            {
                status_key = KEY_PRESS;
                prg_press_timer = LOAD_PRG_PRESS_TIMER;
            }
        break;

        case KEY_PRESS:
            //ho ancora il mio ditozzo sul tasto
            if (key_actual_status == 1)
            {
                return_value = KEY_STS_PRESSED;

                if (prg_press_timer != 0 && GET_Sw100msTIC())
                    prg_press_timer --;

                if (prg_press_timer == 0)      
                    status_key = KEY_PRG_RQST;
            }
            //non ho più il mio ditozzo sul tasto oppure voglio andare in 
            //modalità programmazione bevanda
            else
            {
                status_key = KEY_TRANSITION;
            }
        break;

        case KEY_PRG_RQST:
            if (key_actual_status == 1)
                return_value = KEY_STS_PRG_RQST;
            else
                status_key = KEY_RESET;
        break;
        
        case KEY_TRANSITION:
            return_value = KEY_STS_TRANSITION;
            status_key = KEY_RESET;
        break;
            
        case KEY_RESET:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
            
        default:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
    }
    
    return (return_value);
    
    #undef KEY_IDLE        
    #undef KEY_PRESS       
    #undef KEY_PRG_RQST        
    #undef KEY_TRANSITION  
    #undef KEY_RESET       
    #undef LOAD_PRG_PRESS_TIMER
}

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key3_status (uint8_t key_actual_status, uint8_t reset)
{
    #define KEY_IDLE        0
    #define KEY_PRESS       1
    #define KEY_PRG_RQST    2    
    #define KEY_TRANSITION  3
    #define KEY_RESET       4

    #define LOAD_PRG_PRESS_TIMER 20
    
    static uint8_t prg_press_timer;
    static uint8_t status_key;
    
    static uint8_t return_value;
    
    if(reset)
        status_key = KEY_IDLE;
    
    switch (status_key)
    {
        case KEY_IDLE:
            return_value = KEY_STS_IDLE;
            
            if (key_actual_status == 1)
            {
                status_key = KEY_PRESS;
                prg_press_timer = LOAD_PRG_PRESS_TIMER;
            }
        break;

        case KEY_PRESS:
            //ho ancora il mio ditozzo sul tasto
            if (key_actual_status == 1)
            {
                return_value = KEY_STS_PRESSED;//KEY_STS_IDLE;
                
                if (prg_press_timer != 0 && GET_Sw100msTIC())
                    prg_press_timer --;

                if (prg_press_timer == 0)      
                    status_key = KEY_PRG_RQST;
            }
            //non ho più il mio ditozzo sul tasto oppure voglio andare in 
            //modalità programmazione bevanda
            else
            {
                status_key = KEY_TRANSITION;
            }
        break;

        case KEY_PRG_RQST:
            if (key_actual_status == 1)
                return_value = KEY_STS_PRG_RQST;
            else
                status_key = KEY_RESET;
        break;
        
        case KEY_TRANSITION:
            return_value = KEY_STS_TRANSITION;
            status_key = KEY_RESET;
        break;
            
        case KEY_RESET:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
            
        default:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
    }
    
    return (return_value);
    
    #undef KEY_IDLE        
    #undef KEY_PRESS       
    #undef KEY_PRG_RQST        
    #undef KEY_TRANSITION  
    #undef KEY_RESET       
    #undef LOAD_PRG_PRESS_TIMER
}

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key4_status (uint8_t key_actual_status, uint8_t reset)
{
    #define KEY_IDLE        0
    #define KEY_PRESS       1
    #define KEY_PRG_RQST    2    
    #define KEY_TRANSITION  3
    #define KEY_RESET       4

    #define LOAD_PRG_PRESS_TIMER 20
    
    static uint8_t prg_press_timer;
    static uint8_t status_key;
    
    static uint8_t return_value;
    
    if(reset)
        status_key = KEY_IDLE;
    
    switch (status_key)
    {
        case KEY_IDLE:
            return_value = KEY_STS_IDLE;
            
            if (key_actual_status == 1)
            {
                status_key = KEY_PRESS;
                prg_press_timer = LOAD_PRG_PRESS_TIMER;
            }
        break;

        case KEY_PRESS:
            //ho ancora il mio ditozzo sul tasto
            if (key_actual_status == 1)
            {
                return_value = KEY_STS_PRESSED;//KEY_STS_IDLE;
                
                if (prg_press_timer != 0 && GET_Sw100msTIC())
                    prg_press_timer --;

                if (prg_press_timer == 0)      
                    status_key = KEY_PRG_RQST;
            }
            //non ho più il mio ditozzo sul tasto oppure voglio andare in 
            //modalità programmazione bevanda
            else
            {
                status_key = KEY_TRANSITION;
            }
        break;

        case KEY_PRG_RQST:
            if (key_actual_status == 1)
                return_value = KEY_STS_PRG_RQST;
            else
                status_key = KEY_RESET;
        break;
        
        case KEY_TRANSITION:
            return_value = KEY_STS_TRANSITION;
            status_key = KEY_RESET;
        break;
            
        case KEY_RESET:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
            
        default:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
    }
    
    return (return_value);
    
    #undef KEY_IDLE        
    #undef KEY_PRESS       
    #undef KEY_PRG_RQST        
    #undef KEY_TRANSITION  
    #undef KEY_RESET       
    #undef LOAD_PRG_PRESS_TIMER
}

/******************************************************************************
 * Gestione stato tasto generico
 * IN : stato attuale del tasto per il quale viene richiesta la funzione
 *      reset: comando per reset macchina a stati interna
 * OUT : stato filtrato del tasto
 *       0 : tasto non premuto
 *       1 : tasto in modo transizione (con segnale al rilascio) 
 *       2 : tasto in modo programmazione
 *****************************************************************************/
uint8_t GET_key5_status (uint8_t key_actual_status, uint8_t reset)
{
    #define KEY_IDLE        0
    #define KEY_PRESS       1
    #define KEY_PRG_RQST    2    
    #define KEY_TRANSITION  3
    #define KEY_RESET       4

    #define LOAD_PRG_PRESS_TIMER 20
    
    static uint8_t prg_press_timer;
    static uint8_t status_key;
    
    static uint8_t return_value;
    
    if(reset)
        status_key = KEY_IDLE;
    
    switch (status_key)
    {
        case KEY_IDLE:
            return_value = KEY_STS_IDLE;
            
            if (key_actual_status == 1)
            {
                status_key = KEY_PRESS;
                prg_press_timer = LOAD_PRG_PRESS_TIMER;
            }
        break;

        case KEY_PRESS:
            //ho ancora il mio ditozzo sul tasto
            if (key_actual_status == 1)
            {
                return_value = KEY_STS_PRESSED;//KEY_STS_IDLE;
                
                if (prg_press_timer != 0 && GET_Sw100msTIC())
                    prg_press_timer --;

                if (prg_press_timer == 0)      
                    status_key = KEY_PRG_RQST;
            }
            //non ho più il mio ditozzo sul tasto oppure voglio andare in 
            //modalità programmazione bevanda
            else
            {
                status_key = KEY_TRANSITION;
            }
        break;

        case KEY_PRG_RQST:
            if (key_actual_status == 1)
                return_value = KEY_STS_PRG_RQST;
            else
                status_key = KEY_RESET;
        break;
        
        case KEY_TRANSITION:
            return_value = KEY_STS_TRANSITION;
            status_key = KEY_RESET;
        break;
            
        case KEY_RESET:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
            
        default:
            status_key = KEY_IDLE;
            return_value = KEY_STS_IDLE;
        break;
    }
    
    return (return_value);
    
    #undef KEY_IDLE        
    #undef KEY_PRESS       
    #undef KEY_PRG_RQST        
    #undef KEY_TRANSITION  
    #undef KEY_RESET       
    #undef LOAD_PRG_PRESS_TIMER
}