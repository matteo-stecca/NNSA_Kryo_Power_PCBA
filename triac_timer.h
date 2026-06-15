/**
 * @file:   triac_timer.h
 * @brief:  This timer is dedicated to the traic driving.
 * @author: Matteo Stecca
 * @date:   April 2015
 */

#include <stdint.h>

//------------------------------------------------------------------------------
/// Init for the dedicated triac timer - needed a ISR every 16us
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_ini();

//------------------------------------------------------------------------------
/// Timer enable and preset for isr in 16us. To be put on zero_x isr
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_enable_fast_isr();

//------------------------------------------------------------------------------
/// Enable the triac timer and set it up for the next ISR
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_enable_latch_isr();

//------------------------------------------------------------------------------
/// Disable timer ISR and clear ISR event flag.
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_disable_isr();

//------------------------------------------------------------------------------
/// Load the match value for the triac timer. (when match value and timer value are
/// the same the ISR is generated.
/// @param timer matching value (o - 255)
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_load(uint8_t value);

//------------------------------------------------------------------------------
/// Clear triac timer interrupt flag
/// @param none
/// @return none
//------------------------------------------------------------------------------
inline void TRIAC_timer_clr_if (void);

//------------------------------------------------------------------------------
/// This is the core function. Is called by timer ISR event for the load driving
/// @param none
/// @return none
//------------------------------------------------------------------------------
void TRIAC_timer_isr();

#define TRIAC_LATCH_2MS_TIMER 222