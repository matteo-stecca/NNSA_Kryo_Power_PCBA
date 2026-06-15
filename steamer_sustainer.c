
#include "steamer_sustainer.h"
#include "mcc_generated_files/mcc.h"
#include "steamer_mng.h"
#include "system_tic.h"
#include "external_ntc_table.h"
#include "Debug.h"


uint16_t steamer_freeze_time;
uint16_t steamer_sustain_time;
uint8_t sustain_phase;

/*
 * Funzione di inizializzazione
 */
void STAMER_sustainer_ini(void)
{
    sustain_phase = SUSTAIN_IDLE;
}

/*
 * Gestione del tempo si sustainer per la caldaia IFD al termine di una erogazione latte
 */
void STEAMER_sustain_run(void)
{
    switch (sustain_phase)
    {
        case SUSTAIN_IDLE:
            if (steamer_freeze_time != 0 || steamer_sustain_time != 0)
                sustain_phase = SUSTAIN_EXEC_FREEZE;
        break;
        
        case SUSTAIN_EXEC_FREEZE:
            if (GET_Sw100msTIC() && steamer_freeze_time)
                steamer_freeze_time --;
            
            if (steamer_freeze_time != 0)
                STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_90C);
            else
                sustain_phase = SUSTAIN_EXEC_KEEP_RTU;
        break;

        case SUSTAIN_EXEC_KEEP_RTU:
            if (GET_Sw100msTIC() && steamer_sustain_time)
                steamer_sustain_time --;
            
            if (steamer_sustain_time != 0)
//                STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_135C); // IFD_BOOST
                STEAMER_run(STEAMER_KEEP_RTU_CRTL, TEMP_120C); // IFD_BOOST
            else
                sustain_phase = SUSTAIN_IDLE;
        break;
    }
}

/*
 * In questa funzione vengono passati alla funzione del giro di main i 
 * parametri funzionali. Tempo di freeze dopo ifd, e tempo di mantenimento
 * a seguire il tempo di freeze.
 */
void STEAMER_sustain_cfg(uint16_t freeze_time_ms, uint16_t sustain_time_ms)
{
    sustain_phase = SUSTAIN_IDLE;
    steamer_freeze_time = freeze_time_ms;
    steamer_sustain_time = sustain_time_ms;
}

/*
 * Ritorna lo stato della funzione sustainer.
 */
uint8_t STEAMER_sustain_get_status (void)
{
    return (sustain_phase);
}