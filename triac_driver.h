/**
 * @file  triac_driver.h
 * @brief  middle level triac driving. process high level request and dispatch to the lower.
 * @author Matteo Stecca
 * @date   April 2015
 */

#include <stdint.h>

///------------------------- Global function -----------------------------------

//------------------------------------------------------------------------------
/// Triac driver core function. This function has to be call under zero_x ISR event.
/// This function can also be called by triac latch timer ISR.
/// @param none
/// @return none
//------------------------------------------------------------------------------

//routine di rilascio gate triac dopo tempo prestabilito - chiamata da timer2 sotto isr
inline void TRIAC_off_driver (void);

//routine di comando del gate triac in caso di richiesta accensione. Eseguita da isr zero_x
//inline void TRIAC_on_driver (void); //manage all loads but not heaters

void TRIAC_heaters_revolver_reload (); //da inserire sotto zero_x isr. Richiesta reload prossimo stato triac caffè / ifd - ZERO_X ISR
void TRIAC_loads_magazine (void); //Need super fast activation because of EMC problem - MAIN LOOP
void TRIAC_latching_off_isr (uint8_t triac_latch_time_us);

extern bit coffee_triac_bullet; //contiene il prossimo comando del gate triac
extern bit steamer_triac_bullet;
extern bit water_pump_triac_bullet;
extern bit ev_water_triac_bullet;
extern bit ev_steam_triac_bullet;

///Heater's load property - All fields have to be fill
typedef struct
{
    uint8_t Enable;
    uint8_t Power_Idx;
    uint8_t Latch_time_us;
}t_heater;

///Steamer's load property - All fields have to be fill
typedef struct
{
    uint8_t Enable;
    uint8_t Power_Idx;
    uint8_t Latch_time_us;
}t_steamer;

///Water pump load property - All fields have to be fill
typedef struct
{
    uint8_t Enable;
    uint8_t Pulse_mode_enable;
    uint8_t On_wave_number;
    uint8_t Off_wave_number;
    uint8_t Latch_time_us;
}t_water_pump;

///Electrovalve load property - All fields have to be fill
typedef struct
{
    uint8_t Enable;
}t_ev_water;

///Electrovalve load property - All fields have to be fill
typedef struct
{
    uint8_t Enable;
}t_ev_steam;


///lista dei carichi con annesse proprietà
typedef struct
{
    t_heater        Heater;
    t_steamer       Steamer;
    t_water_pump    Water_pump;
    t_ev_water      Ev_water;
    t_ev_steam      Ev_steam;
}T_load;

extern volatile T_load Load;
