/**
 * @file:   triac_timer.c
 * @brief:  This timer is dedicated to the traic driving.
 * @author: Matteo Stecca
 * @date:   April 2015
 */

#include "triac_timer.h"
#include "triac_driver.h"
#include <xc.h>

//------------------------------------------------------------------------------
/// Init for the dedicated triac timer - needed a ISR every 16us
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_ini()
{
	TMR2   = 0x00;
    T2PR = 0x00;
	// T2CKPS 1:128; T2OUTPS 1:1; TMR2ON off;
    T2CON  = 0x71;//0x60;
    // T2CS FOSC; 
    T2CLKCON = 0x02; //0x01;

    // T2PSYNC Not Synchronized; T2MODE Software control; T2CKPOL Rising Edge; T2CKSYNC Not Synchronized; 
    T2HLT = 0x00;
    // T2RSEL T2CKIPPS pin; 
    T2RST = 0x00;
    // TMR2 0; 
    T2TMR = 0x00;
    
    // Clearing IF flag.
    PIR4bits.TMR2IF = 0;
    TMR2ON = 0x00;
    TMR2IF = 0x00;
    TMR2IE = 0x00;
}

//------------------------------------------------------------------------------
/// Timer enable and preset for isr in 16us. To be put on zero_x isr
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_enable_fast_isr()
{
    // TMR2 0; 
    T2TMR = 0x00;
   	T2PR  = 0x00;
	
	T2CON = 0x71; //0x60;
    T2CLKCON = 0x01;
    // T2PSYNC Not Synchronized; T2MODE Software control; T2CKPOL Rising Edge; T2CKSYNC Not Synchronized; 
    T2HLT = 0x00;
    // T2RSEL T2CKIPPS pin; 
    T2RST = 0x00;
    // TMR2 0; 
    T2TMR = 0x00;

    TMR2ON = 0x01;
    TMR2IF = 0x00;
    TMR2IE = 0x01;
}

//------------------------------------------------------------------------------
/// Disable timer ISR and clear ISR event flag.
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_disable_isr ()
{
    TMR2IF = 0x00;
    TMR2IE = 0x00;
}

//------------------------------------------------------------------------------
/// Load the match value for the triac timer. (when match value and timer value are
/// the same the ISR is generated.
/// @param timer matching value (o - 255)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_load(uint8_t value)
{
	T2PR = value;
}

//------------------------------------------------------------------------------
/// Enable the triac timer and set it up for the next ISR
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_enable_latch_isr()
{
    TMR2   = 0x00;
	T2CON = 0x71; //0x60;
    T2CLKCON = 0x02; //0x01;
    // T2PSYNC Not Synchronized; T2MODE Software control; T2CKPOL Rising Edge; T2CKSYNC Not Synchronized; 
    T2HLT = 0x00;
    // T2RSEL T2CKIPPS pin; 
    T2RST = 0x00;
    // TMR2 0; 
    T2TMR = 0x00;
    // Clearing IF flag.
    PIR4bits.TMR2IF = 0;
    TMR2ON = 0x01;
	TMR2IF = 0x00;
    TMR2IE = 0x01;
}

//------------------------------------------------------------------------------
/// Clear triac timer interrupt flag
/// @param none
/// @return none
//------------------------------------------------------------------------------
inline void TRIAC_timer_clr_if (void)
{
	PIR4bits.TMR2IF = 0;
}

//------------------------------------------------------------------------------
/// This is the core function. Is called by timer ISR event for the load driving
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_isr()
{
	//1 tic del timer ogni 9us
    TRIAC_timer_clr_if();
    TRIAC_off_driver();
}
