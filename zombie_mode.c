/**
 * @file zombie_mode.c
 * @brief switch between operation requested by DY or via UART.
 * 
 * @author Matteo Stecca
 * Created on May 28th 2014
 */

///Include files list
#include "zombie_mode.h"
#include "system_tic.h"
#include "communication.h"

///Global function definition
uint8_t FunctionRequest;

///Local variables definition 
static uint8_t uart_stimolous = 0;
static uint8_t zombie_control_time = 0;
static uint8_t spi_incaming_data = 0;

//------------------------------------------------------------------------------
///
/// Task called by UART comm, request of function execution from extrnal PC
/// @param none 
/// @return UINT8 UartFunctRqst
//------------------------------------------------------------------------------
void ZombieModeStimolous (uint8_t UartFunctRqst)
{
	uart_stimolous		 = UartFunctRqst;
	zombie_control_time	 = ZOMBIE_LIFE_TIMER;
}

//------------------------------------------------------------------------------
///
/// Task called by SPI comm each time display send a function request.
/// @param none 
/// @return UINT8 LcdFnctRqst
//------------------------------------------------------------------------------
void IncamingSpiFnctRqst (uint8_t LcdFnctRqst)
{
	spi_incaming_data = LcdFnctRqst;
}

//------------------------------------------------------------------------------
///
/// Task called by main loop. Switch between UART or SPI function request.
/// @param none 
/// @return none
//------------------------------------------------------------------------------
void ZombieModeTask(void)
{
	if (zombie_control_time != 0 && GET_Sw100msTIC())
		zombie_control_time --;

	//richiesta via uart di mascherare funzioni richieste da spi
	if (zombie_control_time != 0)
	{
        //gli switch esterni sono mappati sui bit 3 e 4 del byte spi invitao la dy. Non devono essere inquinati dal comando uart
        SpiRxBuff.dy_key_status = ((uart_stimolous & 0x07) | spi_incaming_data );
	}
	//funzionamento normale.
	else
	{
		///questa richiesta arriva dalla DY e sarà poi processata nel programma ->  spi_incaming_data = OPTYPE_IDLE;
		SpiRxBuff.dy_key_status = spi_incaming_data;
	}
}

