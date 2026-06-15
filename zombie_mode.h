/**
 * @file zombie_mode.h
 * @brief Header file for zombie_mode.c
 *
 * @author Matteo Stecca
 * Created on May 28th 2014
 */

///include files list
#include <stdint.h>

#define ZOMBIE_LIFE_TIMER 10	//escape zombie mode timer

extern uint8_t FunctionRequest;

void ZombieModeStimolous (uint8_t UartFunctRqst);
void IncamingSpiFnctRqst (uint8_t LcdFnctRqst);
void ZombieModeTask (void);
