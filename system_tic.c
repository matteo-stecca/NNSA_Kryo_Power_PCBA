/*
 * Gestione timer di sistema, calcolati a cascata dal timer hardware a 10ms
 */


#include "system_tic.h"
#include "mcc_generated_files/mcc.h"

#define LOAD_100MS_TIMER	10
#define LOAD_200MS_TIMER	20
#define LOAD_500MS_TIMER	50
#define LOAD_1S_TIMER       100

union
{
	uint8_t all_tic_flag;
	struct
	{
		uint8_t sw10ms	:1;
		uint8_t	sw500ms	:1;
		uint8_t	sw100ms	:1;
		uint8_t sw200ms	:1;
        uint8_t sw1s    :1;
	}tic;
}sw_tic_flag;

//variabili locali ------------------------------------------------------------
uint8_t system_init_timer; //1s @ 100ms
uint8_t system_ready;

uint8_t isr_master_10ms_tic;

uint8_t tic_100ms_timer;
uint8_t tic_200ms_timer;
uint8_t tic_1s_timer;

uint16_t tic_500ms_timer;
//-----------------------------------------------------------------------------

void CLR_master1msTic();
uint8_t GET_master1msTic();

void SET_Sw1msTic ();
void CLR_Sw1msTic ();

void SET_Sw10msTic ();
void CLR_Sw10msTic ();

void SET_Sw100msTic ();
void CLR_Sw100msTic ();

void SET_Sw500msTic ();
void CLR_Sw500msTic ();

void SET_Sw200msTic ();
void CLR_Sw200msTic ();

void SET_Sw1sTic ();
void CLR_Sw1sTic ();
//--------------------------------
void SET_master10msTic()
{
	isr_master_10ms_tic = 1;
}

void CLR_master10msTic()
{
	isr_master_10ms_tic = 0;
}

uint8_t GET_master10msTic()
{
	return (isr_master_10ms_tic);
}
//--------------------------------

void SET_Sw10msTic ()
{
	sw_tic_flag.tic.sw10ms = 1;
}

void CLR_Sw10msTic ()
{
	sw_tic_flag.tic.sw10ms = 0;
}

uint8_t GET_Sw10msTIC()
{
	return (sw_tic_flag.tic.sw10ms);
}
//--------------------------------
void SET_Sw100msTic()
{
	sw_tic_flag.tic.sw100ms = 1;
}

void CLR_Sw100msTic()
{
	sw_tic_flag.tic.sw100ms = 0;
}

uint8_t GET_Sw100msTIC()
{
	return (sw_tic_flag.tic.sw100ms);
}

//---------------------------------
void SET_Sw500msTic ()
{
	sw_tic_flag.tic.sw500ms = 1;
}

void CLR_Sw500msTic ()
{
	 sw_tic_flag.tic.sw500ms = 0;
}

uint8_t GET_Sw500msTIC()
{
	return (sw_tic_flag.tic.sw500ms);
}
//--------------------------------

void SET_Sw200msTic ()
{
	sw_tic_flag.tic.sw200ms = 1;
}

void CLR_Sw200msTic ()
{
	 sw_tic_flag.tic.sw200ms = 0;
}

uint8_t GET_Sw200msTIC()
{
	return (sw_tic_flag.tic.sw200ms);
}

//--------------------------------

void SET_Sw1sTic ()
{
	sw_tic_flag.tic.sw1s = 1;
}

void CLR_Sw1sTic ()
{
	 sw_tic_flag.tic.sw1s = 0;
}

uint8_t GET_Sw1sTIC()
{
	return (sw_tic_flag.tic.sw1s);
}
//--------------------------------


uint8_t GET_system_init_done ()
{
    return (system_ready);
}

void SYSTEM_TIC_ini()
{
	sw_tic_flag.all_tic_flag = 0;
	tic_100ms_timer = LOAD_100MS_TIMER;
    tic_200ms_timer = LOAD_200MS_TIMER;
    tic_500ms_timer = LOAD_500MS_TIMER;
    tic_1s_timer = LOAD_1S_TIMER;
    system_init_timer = 1;
}

/*
 * Core function, da inserire nel main loop
 */
void SYSTEM_TIC_run ()
{
    CLR_Sw10msTic();
    CLR_Sw100msTic();
	CLR_Sw500msTic();
	CLR_Sw200msTic();
    CLR_Sw1sTic();
	
	if (GET_master10msTic()) //mater isr tic @10ms
	{
        CLR_master10msTic();
		SET_Sw10msTic();

		if (tic_100ms_timer != 0)	tic_100ms_timer --;
		if (tic_500ms_timer != 0)	tic_500ms_timer --;
		if (tic_200ms_timer != 0)	tic_200ms_timer --;
        if (tic_1s_timer != 0)      tic_1s_timer --;
        

		if (tic_100ms_timer ==0)
		{
            tic_100ms_timer = LOAD_100MS_TIMER;
			SET_Sw100msTic();
            
            if (system_init_timer != 0) system_init_timer --;
            else system_ready = 1;
            
		}

		if (tic_200ms_timer ==0)
		{
            tic_200ms_timer = LOAD_200MS_TIMER;
			SET_Sw200msTic();
		}

		if (tic_500ms_timer == 0)
		{
            tic_500ms_timer = LOAD_500MS_TIMER;
			SET_Sw500msTic();
		}
        
        if (tic_1s_timer == 0)
        {
            tic_1s_timer = LOAD_1S_TIMER;
			SET_Sw1sTic();
        }
	}
}