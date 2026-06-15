/*
 * Gestione del funzionamento del flussimetro
 */

#include "mcc_generated_files/mcc.h"
#include "mcc_generated_files/pin_manager.h"
#include "flowmeter_mng.h"
#include "system_tic.h"
#include "system_power_ranking.h"
#include "model_config.h"
#include "eeprom_mng.h"
#include "Descale_fnct.h"
#include "Debug.h"
//-------------- FLOWMETER COMPENSATION TABLE -------------------------------//
#define FLOW_0  1   // Water Flow 0 [pulses/1sec]
#define FLOW_1  2   // Water Flow 1 [pulses/1sec]
#define FLOW_2  2   // Water Flow 2 [pulses/1sec]
#define FLOW_3  3   // Water Flow 3 [pulses/1sec]
#define FLOW_4  4   // Water Flow 4 [pulses/1sec]
#define FLOW_5  5   // Water Flow 5 [pulses/1sec]
#define FLOW_6  6   // Water Flow 6 [pulses/1sec]
#define FLOW_7  7   // Water Flow 7 [pulses/1sec]
#define FLOW_8  8   // Water Flow 8 [pulses/1sec]
#define FLOW_9  9   // Water Flow 9 [pulses/1sec]

#define NUM_FLOW            10
#define MAX_FLOW            FLOW_9
#define MIN_FLOW            FLOW_0
#define MIN_IX_FLOW         0               // Min Flow Index
#define MAX_IX_FLOW         (NUM_FLOW-1)    // Max Flow Index
#define INI_FLOW_COFFEE     9

#define LOAD_KEEP_FLUX_ALIVE_TIMER   2
#define LOAD_FLUX_DEB_TIMER 4 //@1ms

const uint8_t TABLE_FLOW[NUM_FLOW]=
{
    FLOW_0,
	FLOW_1,
	FLOW_2,
	FLOW_3,
	FLOW_4,
	FLOW_5,
	FLOW_6,
	FLOW_7,
	FLOW_8,
	FLOW_9,
};

volatile uint8_t flowmeter_deb_timer;
volatile bit fl_water_flow_inp;
uint16_t water_pulse_count;

volatile struct
{
    uint8_t inc_water_flow :1;
    uint8_t pulse_for_coffee :1;
    uint8_t pulse_for_stat:1;
    uint8_t reinit:1;
    uint8_t pulse_for_flux_block:1;
    uint8_t reinit_block_check:1;
    uint8_t reinit_recovery_check:1;
    uint8_t reinit_wat_qty_check:1;
}fl_flux;

uint8_t flowmeter_reinit_timer;
uint8_t flux_block_check_reinit_timer;
uint8_t flux_recovery_reinit_timer;
uint8_t flux_get_wat_qty_reinit_timer;
uint8_t flux_alm_status;

/*
 * Funzione di init, niente di particolare. Da chiamare prima di entrare nel 
 * loopone di main
 */
void FLOWMETER_ini()
{
    fl_flux.inc_water_flow = 0;
    fl_flux.pulse_for_coffee = 0;
    fl_flux.pulse_for_stat = 0;
    fl_flux.reinit = 1;
    fl_flux.reinit_block_check  = 1;
    fl_flux.reinit_recovery_check = 1;
    fl_flux.reinit_recovery_check = 1;
    flowmeter_deb_timer = LOAD_FLUX_DEB_TIMER;
    water_pulse_count = 0;
} 

//stato istantaneo del flussimetro,ad ogni lettura viene resettato
uint8_t FLOWMETER_get_pulse()
{
    uint8_t to_return;
    
    if (fl_flux.pulse_for_stat == 1)
    {
        to_return = 1;
        fl_flux.pulse_for_stat = 0;
    }
    else
        to_return = 0;
    
    return (to_return);
}


/*
 * Funzione da inserire su isr a 100ms. Controlla lo stato della porta a cui è 
 * collegato il flussimetro e genera i flag che ne segnalano il movimento,
*/
inline void FLOWMETER_isr_routine()
{
    //stato alto della porta corrispondente al pin del flussimetro
    if (Flux_inp_GetValue())
    {
        //fronte di salita del flussimetro
        if (!fl_water_flow_inp)
        {
            flowmeter_deb_timer -- ;
            if (flowmeter_deb_timer == 0)
            {
                fl_water_flow_inp = 1;
                fl_flux.inc_water_flow = 1;
                fl_flux.pulse_for_coffee = 1;
                fl_flux.pulse_for_flux_block = 1;
                fl_flux.pulse_for_stat = 1;
                DESCALE_get_flowmeter_inc_pulses();
                
                flowmeter_deb_timer = LOAD_FLUX_DEB_TIMER;
            }
        }
        else
            flowmeter_deb_timer = LOAD_FLUX_DEB_TIMER;
    }
    else
    {
        //fronte di discesa del flussimetro
        if (fl_water_flow_inp)
        {
            flowmeter_deb_timer --;
            if (flowmeter_deb_timer == 0)
            {
                fl_water_flow_inp = 0; 
                fl_flux.inc_water_flow = 0;
                fl_flux.pulse_for_coffee = 0;
                fl_flux.pulse_for_flux_block = 0;
                //fl_flux.pulse_for_stat = 0;
                
                flowmeter_deb_timer = LOAD_FLUX_DEB_TIMER;
            }
        }
        else
            flowmeter_deb_timer = LOAD_FLUX_DEB_TIMER;
    }
}

/*
 * Funzione da inserire nel giro di main.
 */
void FLOWMETER_run()
{
    //questo timer viene tenuto vivo quando la funzione viene chiamata da qualcuno.
    //se nessuno chiama la funzione, dopo il tempo prestabilito di richiede il reinit
    if (GET_Sw100msTIC())
    {
        if (flowmeter_reinit_timer != 0)
            flowmeter_reinit_timer --;
             
        if (flux_block_check_reinit_timer != 0)
            flux_block_check_reinit_timer --;
    
        if (flux_recovery_reinit_timer != 0)
            flux_recovery_reinit_timer -- ;
    
        if (flux_get_wat_qty_reinit_timer != 0)
            flux_get_wat_qty_reinit_timer --;
    }
        
    
    if (flowmeter_reinit_timer == 0)
        fl_flux.reinit = 1;
    if (flux_block_check_reinit_timer == 0)
        fl_flux.reinit_block_check = 1;
    if (flux_recovery_reinit_timer == 0)
        fl_flux.reinit_recovery_check = 1;
    if (flux_get_wat_qty_reinit_timer == 0)
        fl_flux.reinit_wat_qty_check = 1;
}

/*
 * Questa funzione restituisce il numero di impulsi registari dal flussimetro 
 * a partire da quanto è chiamata.
 */
uint16_t FLOWMETER_get_wat_qty()
{
    #define INIT    0
    #define RUN     1
    
    static uint8_t wat_count_seq;
    
    flux_get_wat_qty_reinit_timer = LOAD_KEEP_FLUX_ALIVE_TIMER;
    
    if(fl_flux.reinit_wat_qty_check)
    {
        fl_flux.reinit_wat_qty_check = 0;
        wat_count_seq = INIT;
    }
    
    switch (wat_count_seq)
    {
        case INIT:
            water_pulse_count = 0;
            wat_count_seq = RUN;
        break;

        case RUN:
            if (fl_flux.inc_water_flow)
            {
                fl_flux.inc_water_flow = 0;
                if (water_pulse_count < 65535)
                    water_pulse_count ++;
            }
        break;

        default:
            wat_count_seq = INIT;
            break;
    }
    
    return (water_pulse_count);

    #undef INIT
    #undef RUN     
}

/*
 * Questa funzione restituisce staticamente la quantità di impulsi generati 
 * dall'ultima bevanda erogata. Ad ogni nuova erogazione riparte da zero.
 */
uint16_t FLOWMETER_get_last_bev_pulses (void)
{
    return (water_pulse_count);
}


/*
 * Core della funzione flussimetro. Viene chiamata dalla routine che ne ha 
 * bisogno, una volta teminata la necessità provvederà al ripristino delle 
 * condizioni iniziali.
 * Restituisce il numero di count flussimetro su 1s
 */
uint8_t GET_flowmeter_pps()
{
    #define INIT    0   
    #define RUN     1
    #define LOAD_FLUX_WINDOW_TIMER 10
    
    static uint8_t ix_flow;
    static uint8_t sequence,flux_blind_time;
    static uint8_t flowmeter_counter_timer, flux_pulse_counter;
    uint8_t i;
        
    //reload timer per il reset della funzione. Se non viene più chiamata scatta il reset dei parametri iniziali.
    flowmeter_reinit_timer = LOAD_KEEP_FLUX_ALIVE_TIMER;
    
    //controllo richiesta di reinit della funzione, generata da funzione su main loop
    if (fl_flux.reinit)
    {
        sequence = INIT;
        fl_flux.reinit = 0;
    }
    
    //gestione tempo cieco
    if (flux_blind_time != 0 && GET_Sw100msTIC())
        flux_blind_time --;
    
    //incremento del contatore impulsi e controllo overflow. 
    if (fl_flux.pulse_for_coffee && flux_pulse_counter < 255)
    {
        flux_pulse_counter ++;
        fl_flux.pulse_for_coffee = 0;
    }
    
    //core della funzione.
    switch (sequence)
    {
        case INIT:
            
            flowmeter_counter_timer = LOAD_FLUX_WINDOW_TIMER;
            flux_pulse_counter = 0;
            ix_flow = INI_FLOW_COFFEE;
            
            sequence = RUN;
        break;

        case RUN:
            
            if (GET_Sw100msTIC() && (flowmeter_counter_timer != 0))
            {
                flowmeter_counter_timer --;
                
                if (flowmeter_counter_timer == 0)
                {
                    flowmeter_counter_timer = LOAD_FLUX_WINDOW_TIMER;
                    
                    if (1)//(flux_blind_time == 0)
                    {
                        if(flux_pulse_counter >= MAX_FLOW)
                        {
                            ix_flow = MAX_IX_FLOW;
                        }
                        else if (flux_pulse_counter <= MIN_FLOW)
                        {
                            ix_flow = MIN_IX_FLOW;
                        }
                        else
                        {
                            for (i=0; flux_pulse_counter > TABLE_FLOW[i+1]; i++);  /* find segment index */
                            ix_flow = i;
                        }
                    }
                
                    flux_pulse_counter = 0;
                }
            }

        break;

        default:
            sequence = INIT;
        break;
    }
    
    return(ix_flow);

    #undef INIT    
    #undef RUN     
    #undef LOAD_FLUX_WINDOW_TIMER
}
    
    
/*
 * Allarme "bolla". controlla il funzionamento del flussimetro durante il dispensing
 * di ogni bevanda. 
 * function : che bevanda sta erogango
 * flux_mode : monitoraggio flussimetro con pompa in full mode o parzializzata
 * Questa funzione setta allarme da esportare verso l'esterno
 */
void FLOWMETER_block_check(uint8_t function_mode, uint8_t flux_mode)
{
    #define INIT        0
    #define SET_PARAM   1
    #define EXEC_CHECK  2

    #define HIGH_TRANSITION 1
    #define LOW_TRANSITION  0
            
    //define di config per flussimetro in modo continuo
    #define COF_FLUX_WINDOW_TIME_NUM    10
    #define IFD_FLUX_WINDOW_TIME_NUM    2
    #define DESC_FLUX_WINDOW_TIME_NUM   2

    //define di config per flussimetro in modo pulsato
    #define FLUX_PM_IFD_WINDOWS_TIME    PR_dTIME_3SEC
    #define FLUX_PM_IFD_PPW_NUMBER      3
    
    #define FLUX_PM_DESC_WINDOW_TIME    PR_dTIME_5SEC
    #define FLUX_PM_DESC_PPW_NUMBER     4
    
    const uint16_t coffee_window_time [COF_FLUX_WINDOW_TIME_NUM] = {700, 500, 35, 35, 35, 35, 35, 35, 35, 70}; //based on 10ms timer
    const uint16_t ifd_window_time[IFD_FLUX_WINDOW_TIME_NUM] = {40,35};
    const uint16_t descale_window_time [DESC_FLUX_WINDOW_TIME_NUM] = {700,200};
        
    static uint8_t sequence , pulse_to_watch_idx, window_time_for_pulse;
    static uint8_t flux_status_to_watch;
    static uint8_t window_time_number;
    static uint8_t pulse_sequence, flux_watch_window, pulse_per_window, ppw_counter;
    
    //reload timer per il reset della funzione. Se non viene più chiamata scatta il reset dei parametri iniziali.
     flux_block_check_reinit_timer = LOAD_KEEP_FLUX_ALIVE_TIMER; 
    
    //scaduto tempo durante il quale la funzione non è stata chiamata, reinit generale dei parametri
    if (fl_flux.reinit_block_check)
    {
        fl_flux.reinit_block_check = 0;
        pulse_sequence = INIT;
        sequence = INIT;
    }
    
    //questa funzione deve generare il segnale per interrompere la funzione e settare l'allarme bolla in eeprom
    switch (flux_mode)
    {
        case FLUX_CONT_MODE:
            
            switch (sequence)
            {
                case INIT: //quale set di parametri devo caricare ??
                    
                    if (function_mode == FLUX_MODE_COFFEE)
                        window_time_number = COF_FLUX_WINDOW_TIME_NUM - 1;
                    else if (function_mode == FLUX_MODE_IFD)
                        window_time_number = IFD_FLUX_WINDOW_TIME_NUM - 1;
                    else if (function_mode == FLUX_MODE_DESCALE)
                        window_time_number = DESC_FLUX_WINDOW_TIME_NUM - 1;
                        
                    pulse_to_watch_idx = 0;
                    sequence = SET_PARAM;
                
                break;

                case SET_PARAM:

                    if (function_mode == FLUX_MODE_COFFEE)
                        window_time_for_pulse = coffee_window_time[pulse_to_watch_idx]; 
                    else if (function_mode == FLUX_MODE_IFD)
                        window_time_for_pulse = ifd_window_time [pulse_to_watch_idx];
                    else if (function_mode == FLUX_MODE_DESCALE)
                        window_time_for_pulse = descale_window_time [pulse_to_watch_idx];
                        
                    if (fl_flux.pulse_for_flux_block)
                        flux_status_to_watch = LOW_TRANSITION;
                    else
                        flux_status_to_watch = HIGH_TRANSITION;               
                    
                    sequence = EXEC_CHECK;
                    
                break;

                case EXEC_CHECK:
                    
                    if (GET_Sw10msTIC() && window_time_for_pulse != 0)
                        window_time_for_pulse --;
                    
                    if (window_time_for_pulse != 0)
                    {
                        //devo attendere transizione HIGH TO LOW
                        if (flux_status_to_watch == LOW_TRANSITION)
                        {
                            //avvenuta tranzisione HIGH TO LOW
                            if (!fl_flux.pulse_for_flux_block)
                            {
                                //gestione dei primi 10 impulsi di flussimetro
                                if (pulse_to_watch_idx < window_time_number)
                                {
                                    pulse_to_watch_idx ++;
                                    sequence = SET_PARAM;
                                }
                                //gestione di tutti i successivi
                                else
                                    sequence = SET_PARAM;
                            }
                        }
                        //devo attendere transizione LOW TO HIGH
                        else if (flux_status_to_watch == HIGH_TRANSITION)
                        {
                            //avvenuta transizione LOW TO HIGH
                            if (fl_flux.pulse_for_flux_block)
                            {
                                if (pulse_to_watch_idx < window_time_number)
                                {
                                    pulse_to_watch_idx ++;
                                    sequence = SET_PARAM;
                                }
                                else
                                    sequence = SET_PARAM;
                            }
                        }
                    }
                    else
                        DATAEE_update_param(IDX_PAR_ALARM_PUMP,1);
                break;
            }

        break;
        
        case FLUX_PULSE_MODE:
            
            switch (pulse_sequence)
            {
                case INIT:
                    if (function_mode == FLUX_MODE_DISP_IFD)
                    {
                        flux_watch_window = FLUX_PM_IFD_WINDOWS_TIME;
                        pulse_per_window = FLUX_PM_IFD_PPW_NUMBER;
                    }
                    else if (function_mode == FLUX_MODE_DESCALE)
                    {
                        flux_watch_window = FLUX_PM_DESC_WINDOW_TIME;
                        pulse_per_window = FLUX_PM_DESC_PPW_NUMBER;
                    }
                    else
                    {
                        flux_watch_window = 0;
                        pulse_per_window = 0;
                    }

                    ppw_counter = 0;
                    pulse_sequence = EXEC_CHECK;

                break;
                
                case EXEC_CHECK :
                    //avvenuto evento transizione alta flussimetro?
                    if (fl_flux.pulse_for_flux_block && ppw_counter < 255)
                    {
                        fl_flux.pulse_for_flux_block = 0;
                        ppw_counter ++;
                    }
                    
                    if(GET_Sw100msTIC() && flux_watch_window != 0)
                    {
                        flux_watch_window --;

                        if (flux_watch_window == 0)
                        {
                            if ( ppw_counter < pulse_per_window )   
                            {
                                DATAEE_update_param(IDX_PAR_ALARM_PUMP,1);
                            }
                            else
                            {
                                pulse_sequence = INIT;
                            }
                        }
                    }                    

                break;
            }
            break;
    }

    #undef INIT        
    #undef SET_PARAM   
    #undef EXEC_CHECK  
    #undef HIGH_TRANSITION 
    #undef LOW_TRANSITION  
    #undef COF_FLUX_WINDOW_TIME_NUM    
    #undef IFD_FLUX_WINDOW_TIME_NUM    
    #undef DESC_FLUX_WINDOW_TIME_NUM   
}

/*
 * Bisogna crare una funzione per il flussimetro per gestire il recovery da allarme bolla
 * a seconda della funzione che bisogna erogare.
 * Qeuesta funzione resetta allarme 
 */
void FLOWMETER_block_recovery (uint8_t pulse_for_reset)
{
    #define INIT    0
    #define RUN     1
    #define END     2
    
    static uint8_t flux_pulse_counter;
    static uint8_t recovery_sequence;
    
    flux_recovery_reinit_timer = LOAD_KEEP_FLUX_ALIVE_TIMER;
    
    //incremento del contatore impulsi e controllo overflow. 
    if (fl_flux.pulse_for_flux_block && flux_pulse_counter < 255)
    {
        flux_pulse_counter ++;
        fl_flux.pulse_for_flux_block = 0;
    }
    
    //scaduto tempo durante il quale la funzione non è stata chiamata, reinit generale dei parametri
    if (fl_flux.reinit_recovery_check)
    {
        fl_flux.reinit_recovery_check = 0;
        recovery_sequence = INIT;
    }
        
    switch (recovery_sequence)
    {
        case INIT:
            flux_pulse_counter = 0;
            recovery_sequence = RUN;
        break;

        case RUN:
            if (flux_pulse_counter >= pulse_for_reset)
            {
                DATAEE_update_param(IDX_PAR_ALARM_PUMP,0);            
                recovery_sequence = END;
            }
        break;
        
        case END:
        break;
    }
}

/*
 * Questa funzione serve per esportare l'allarme all'esterno verso il manager allarmi
 */
uint8_t FLOWMETER_alarm_status ()
{
    return(EeUserPar.alm_ee.single_alm.water_pump);
}
