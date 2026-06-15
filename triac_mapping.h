/**
 * @file:   triac_mapping.c
 * @brief:  low level triac map. HW dependant
 * @author: Matteo Stecca
 *
 */

#include <stdint.h>

///List of all triacs on board
typedef union
{
    uint8_t All;
    struct
    {
        uint8_t Steamer   :1;
        uint8_t Heater    :1;
        uint8_t Pump      :1;
        uint8_t Ev_water  :1;
        uint8_t Ev_steam  :1;
    }traic_list;

}Ttriac;

extern Ttriac Triac;

#define FIRE    1 ///< to switch on a triac
#define CLEAR   0 ///< to switch off a triac

//------------------------------------------------------------------------------
/// This is the core function. Take in activation request and execute.
/// Physical pin driving - Call by triac_driver fnct.
/// @param none
/// @return none
//------------------------------------------------------------------------------
void triac_map();
