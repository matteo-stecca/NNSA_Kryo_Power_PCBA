/********************************************************************************************
*  input conditioning function header file.                                                 *
*  High level of each input is setted only for 1 main loop, than resetted                   *
*                                                                                           *
********************************************************************************************/

#include <stdint.h>

// global variables for the interfacement

void input_filtering (void);

//permette di parametrizzare il tempo del filtro sw sui tasti.
void INPUT_FILTERING_set_key_delay_time(uint8_t delay_ms);

//strutture della funzione
union byte_split
{
    unsigned char entire_byte;

    struct s_bit
    {
        unsigned char  	bit_member0:1;
        unsigned char  	bit_member1:1;
        unsigned char	bit_member2:1;
        unsigned char	bit_member3:1;
        unsigned char	bit_member4:1;
        unsigned char	bit_member5:1;
        unsigned char	bit_member6:1;
        unsigned char	bit_member7:1;
    }s_bit;
};

//tasti fisici ( a tasto premuto bit alto )

extern volatile union byte_split actual_keys;

#define ActSw1              actual_keys.s_bit.bit_member0
#define ActSw2              actual_keys.s_bit.bit_member1
#define	ActSw3              actual_keys.s_bit.bit_member2
#define ActSw4              actual_keys.s_bit.bit_member3
#define ActSw5              actual_keys.s_bit.bit_member4
#define Aspare_input_4      actual_keys.s_bit.bit_member5
#define Aspare_input_5      actual_keys.s_bit.bit_member6
#define Aspare_input_6      actual_keys.s_bit.bit_member7

//tasti a transizione alto basso ( bit alto per un solo giro di main )

extern volatile union byte_split Transition_keys;

#define TrnSw1              Transition_keys.s_bit.bit_member0
#define TrnSw2              Transition_keys.s_bit.bit_member1
#define	TrnSw3              Transition_keys.s_bit.bit_member2
#define TrnSw4              Transition_keys.s_bit.bit_member3
#define TrnSw5              Transition_keys.s_bit.bit_member4
#define Trnspare_input_4    Transition_keys.s_bit.bit_member5
#define Trnspare_input_5    Transition_keys.s_bit.bit_member6
#define Trnspare_input_6    Transition_keys.s_bit.bit_member7


uint8_t GET_key_prg_rq (void); //< Contiene le richeste di programmazione bevande

#define RQ_PROG_NONE       0
#define RQ_PROG_ESPRESSO   1
#define RQ_PROG_LUNGO      2

//bit mask
#define b0  0x0001
#define b1  0x0002
#define b2  0x0004
#define b3  0x0008
#define b4  0x0010
#define b5  0x0020
#define b6  0x0040
#define b7  0x0080

//physical keys bitmap mapping
#define MASK_SW1    b0
#define MASK_SW2    b1
#define MASK_SW3    b2 
#define MASK_SW4    b3
#define MASK_SW5    b4

#define MASK_EXT_SW 0x18

//-- Redefine : give them a family name. Trn : signal on transistion. Act : key phisical status
#define TRN_SHORT_COFFEE_KEY   TrnSw1  
#define TRN_LONG_COFFEE_KEY     TrnSw2  
#define TRN_HOT_FOAM_KEY        TrnSw3
#define TRN_EXT1_SW            TrnSw4
#define TRN_EXT2_SW            TrnSw5

#define TRN_IFD_SW              ((Transition_keys.entire_byte & MASK_IFD_CARAFFE_SW)>>3) == 3
#define TRN_DESC_PIPE_SW        ((Transition_keys.entire_byte & MASK_DESC_PIPE_SW)>>3) == 1

#define TRN_ALL_KEYS            Transition_keys.entire_byte
#define ACT_ALL_KEYS            actual_keys.entire_byte

#define MASK_ONLY_CAPPUCCINO_KEY 0x00

#define TRN_ONLY_CAPPUCCINO_KEY (TRN_ALL_KEYS & MASK_ONLY_CAPPUCCINO_KEY) > 7



#define ACT_SHORT_COFFEE_KEY    ActSw1
#define ACT_LONG_COFFEE_KEY     ActSw2
#define ACT_WARM_MILK_KEY       ActSw3
#define ACT_EXT1_SW             ActSw4
#define ACT_EXT2_SW             ActSw5

#define EXTERNAL_SWITCH_MASK    ((actual_keys.entire_byte & MASK_EXT_SW)>>3)

#define CHAR_ENTER_PROG_TIME 30 //< tempo pressione tasto per l'ingresso in programmazione. Base tempo 100ms. Max valore ammesso 255

/*
 * Gestione particolare per micro sw esteri
 */
uint8_t GET_ext_sw_combo(); //Chiamare questa funzione per conoscere lo stato degli sw esterni

typedef enum
{
    IFD_CARAFE = 0,
    DESC_WATER_PIPE,
    NO_ACCESSORIES,

    LAST_COMBO
}e_get_ext_sw_combo;

/*
 * Gestione particolare del tasto milk durante il modo menù
 */
uint8_t GET_milk_menu_sts (); //restituisce lo stato del tasto milk. Specifico usa durante il modo menù

typedef enum
{
    MILK_KEY_IDLE = 0,
    MILK_KEY_SHORT_PRESS, //transizione HIGH TO LOW (rilascio)
    MILK_KEY_LONG_PRESS,
            
    MILK_KEY_LAST,
}e_get_milk_menu_sts;



//Settare questo parametro per definire il tempo di debounce sul cambiamento dello stato degli sw esterni
#define LOAD_EXT_SW_TIMER 5//3 //tempo di filtro sulle combinazioni dei micro accessori ifd. Tempo timer 0.1s.