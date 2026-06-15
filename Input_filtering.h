/********************************************************************************************
*  input conditioning function header file.                                                 *
*  High level of each input is setted only for 1 main loop, than resetted                   *
*                                                                                           *
********************************************************************************************/

#include <stdint.h>

// global variables for the interfacement

void input_filtering (void);
void RST_key_status();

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

extern union byte_split actual_keys;

#define ActSw1              actual_keys.s_bit.bit_member0
#define ActSw2              actual_keys.s_bit.bit_member1
#define	ActSw3              actual_keys.s_bit.bit_member2
#define ActSw4              actual_keys.s_bit.bit_member3
#define ActSw5              actual_keys.s_bit.bit_member4
#define Aspare_input_4      actual_keys.s_bit.bit_member5
#define Aspare_input_5      actual_keys.s_bit.bit_member6
#define Aspare_input_6      actual_keys.s_bit.bit_member7

#define ACT_SHORT_COFFEE_KEY    ActSw1
#define ACT_LONG_COFFEE_KEY     ActSw2
#define ACT_WARM_MILK_KEY       ActSw3
#define ACT_EXT1_SW             ActSw4
#define ACT_EXT2_SW             ActSw5

extern union byte_split Transition_keys;

#define TrnSw1              Transition_keys.s_bit.bit_member0
#define TrnSw2              Transition_keys.s_bit.bit_member1
#define	TrnSw3              Transition_keys.s_bit.bit_member2
#define TrnSw4              Transition_keys.s_bit.bit_member3
#define TrnSw5              Transition_keys.s_bit.bit_member4
#define Trnspare_input_6    Transition_keys.s_bit.bit_member5
#define Trnspare_input_7    Transition_keys.s_bit.bit_member6
#define Trnspare_input_8    Transition_keys.s_bit.bit_member7

#define TRN_SHORT_COFFEE_KEY   TrnSw1  
#define TRN_LONG_COFFEE_KEY    TrnSw2  
#define TRN_HOT_FOAM_KEY       TrnSw3
#define TRN_EXT1_SW            TrnSw4
#define TRN_EXT2_SW            TrnSw5

extern union byte_split Prg_keys;

#define PrgSw1              Prg_keys.s_bit.bit_member0
#define PrgSw2              Prg_keys.s_bit.bit_member1
#define	PrgSw3              Prg_keys.s_bit.bit_member2
#define PrgSpare_input_4    Prg_keys.s_bit.bit_member3
#define PrgSpare_input_5    Prg_keys.s_bit.bit_member4
#define PrgSpare_input_6    Prg_keys.s_bit.bit_member5
#define PrgSpare_input_7    Prg_keys.s_bit.bit_member6
#define PrgSpare_input_8    Prg_keys.s_bit.bit_member7

#define PRG_SHORT_COFFEE_KEY   PrgSw1  
#define PRG_LONG_COFFEE_KEY    PrgSw2  
#define PRG_HOT_FOAM_KEY       PrgSw3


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

#define TRN_ALL_KEYS            Transition_keys.entire_byte
#define ACT_ALL_KEYS            actual_keys.entire_byte

#define MASK_ONLY_CAPPUCCINO_KEY 0x00

#define TRN_ONLY_CAPPUCCINO_KEY (TRN_ALL_KEYS & MASK_ONLY_CAPPUCCINO_KEY) > 7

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


//Settare questo parametro per definire il tempo di debounce sul cambiamento dello stato degli sw esterni
#define LOAD_EXT_SW_TIMER 5//3 //tempo di filtro sulle combinazioni dei micro accessori ifd. Tempo timer 0.1s.