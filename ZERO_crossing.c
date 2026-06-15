
#include "ZERO_crossing.h"
#include "Debug.h"

uint8_t slope;
uint8_t freq_acq_status;
uint8_t system_frequency;

inline void ZEROX_get_freq_time(uint16_t event_time)
{
    #define COUNTER_OK_TO_GO 5
    
    static uint16_t appoggio;
    static uint8_t hz_50_ok_counter;
    static uint8_t hz_60_ok_counter;
   
    if (freq_acq_status != DONE2)
    {
        if (event_time <= HZ50_UPPER_LIMIT_TIME && event_time >= HZ50_LOWER_LIMIT_TIME)
        {
            if (hz_50_ok_counter < COUNTER_OK_TO_GO)
            {   
                freq_acq_status = IN_PROGRESS;
                hz_50_ok_counter ++;           
            }
            else
            {
                system_frequency = HZ_50;
                freq_acq_status = DONE2;
            }
        }
        else
        {
            hz_50_ok_counter = 0;
        }
        
        if (event_time <= HZ60_UPPER_LIMIT_TIME && event_time >= HZ60_LOWER_LIMIT_TIME)
        {
            if (hz_60_ok_counter < COUNTER_OK_TO_GO)
            {   
                freq_acq_status = IN_PROGRESS;
                hz_60_ok_counter ++;           
            }
            else
            {
                system_frequency = HZ_60;
                freq_acq_status = DONE2;
            }
        }
        else
        {
            hz_60_ok_counter = 0;
        }
    }
    
    //nessun conteggio corretto nè a 50Hz ne a 60Hz
    if (hz_60_ok_counter == 0 && hz_50_ok_counter == 0)
        freq_acq_status = FREQ_ERROR;

}

inline inline void ZEROX_set_slope (uint8_t slope_polarity)
{
    slope = slope_polarity;
}

uint8_t ZEROX_get_frq_acq_status()
{
    return (freq_acq_status);
}

uint8_t ZEROX_get_slope ()
{
    return (slope);
}

uint8_t ZEROX_get_system_freq()
{
    return (system_frequency);
}
