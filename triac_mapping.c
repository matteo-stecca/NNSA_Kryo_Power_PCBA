/**
 * @file:   triac_mapping.c
 * @brief:  low level triac map. HW dependant
 * @author: Matteo Stecca
 * @date:   April 2015
 */

#include "triac_mapping.h"
#include <xc.h>
///port bit mask
#define BIT_0 0b00000001
#define BIT_1 0b00000010
#define BIT_2 0b00000100
#define BIT_3 0b00001000
#define BIT_4 0b00010000
#define BIT_5 0b00100000
#define BIT_6 0b01000000
#define BIT_7 0b10000000

Ttriac Triac;

//------------------------------------------------------------------------------
/// This is the core function. Take in activation request and execute.
/// Physical pin driving
/// @param none
/// @return none
//------------------------------------------------------------------------------
void triac_map()
{
    uint8_t tmp_port_value;

	///Driving for the pin related to the Steamer triac gate - ON
	if (Triac.traic_list.Steamer == FIRE)
    {
        if (PORTBbits.RB4 == 0)
        {
            tmp_port_value = PORTB;
            PORTB = (tmp_port_value | BIT_5);
        }
    }
    
    ///Driving for the pin related to the Steamer triac gate - OFF
    if (Triac.traic_list.Steamer == CLEAR)
    {
        tmp_port_value = PORTB;
        PORTB = (tmp_port_value & ~BIT_5);
    }

    ///Driving for the pin related to the Heater triac gate - ON
    if (Triac.traic_list.Heater == FIRE)
    {
		if (PORTBbits.RB5 == 0)
        {
            tmp_port_value = PORTB;
            PORTB = (tmp_port_value | BIT_4);   
        }
    }
    ///Driving for the pin related to the Heater triac gate - OFF
    if (Triac.traic_list.Heater == CLEAR)
    {
		tmp_port_value = PORTB;
        PORTB = (tmp_port_value & ~BIT_4);
    }

    ///Driving for the pin related to the Pump triac gate - ON
    if (Triac.traic_list.Pump == FIRE)
    {
        tmp_port_value = PORTC;
        PORTC = (tmp_port_value | BIT_0);
    }
    ///Driving for the pin related to the Pump triac gate - OFF
    if (Triac.traic_list.Pump == CLEAR)
    {
        tmp_port_value = PORTC;
        PORTC = (tmp_port_value & ~BIT_0);
    }

    ///Driving for the pin related to the EvWater triac gate - ON
    if (Triac.traic_list.Ev_water == FIRE)
    {
        tmp_port_value = PORTB;
        PORTB = (tmp_port_value | BIT_2);
    }
    ///Driving for the pin related to the EvWater triac gate - OFF
    if (Triac.traic_list.Ev_water == CLEAR)
    {
        tmp_port_value = PORTB;
        PORTB = (tmp_port_value & ~BIT_2);
    }

    ///Driving for the pin related to the EvSteam triac gate - ON
    if (Triac.traic_list.Ev_steam == FIRE)
    {
        tmp_port_value = PORTB;
        PORTB = (tmp_port_value | BIT_3);
    }
    ///Driving for the pin related to the EvSteam triac gate - OFF
    if (Triac.traic_list.Ev_steam == CLEAR)
    {
        tmp_port_value = PORTB;
        PORTB = (tmp_port_value & ~BIT_3);
    }
}
