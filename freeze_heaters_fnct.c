
#include "freeze_heaters_fnct.h"
#include "system_tic.h"

static uint8_t heaters_freeze_timer;
static uint8_t heaters_are_lock;

void FREEZE_heater_fnct_ini()
{
    heaters_are_lock = NOT_LOCKED;   
    heaters_freeze_timer = 0;
}

void FREEZE_heater_fnct_run()
{
    if(GET_Sw100msTIC() && heaters_freeze_timer != 0)
        heaters_freeze_timer --;
    
    if (heaters_freeze_timer != 0)
        heaters_are_lock = YES_LOCKED;
    else
        heaters_are_lock = NOT_LOCKED;
}

void FREEZE_heater_fnct_set_time(uint8_t freeze_time_mls)
{
    heaters_freeze_timer = freeze_time_mls;
}

uint8_t FREEZE_heater_get_status(void)
{
    return (heaters_are_lock);
}
