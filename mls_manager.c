
#include <xc.h>
#include "mls_manager.h"
#include "system_tic.h"
#include "mcc_generated_files/mcc.h"
#include "Input_filtering.h"
#include "communication.h"
#include "byte_converter.h"
#include "Debug.h"

uint8_t mls_status;
uint8_t mls_sensor_on;
uint16_t mls_set_trigger_value_dwn;
uint16_t mls_set_trigger_value_up;

bit mls_adc_acq_en;
bit mls_uart_force_on;

//Local function prototype ----------------------------------------------------
void IR_DirectAlmStatus ();
uint8_t IrRxDwnStatus ();
uint8_t IrRxUpStatus ();
//-----------------------------------------------------------------------------

typedef enum 
{
    MILK_DETECTED = 1,
    RX_BLINDED,          
    NO_MILK,         
    UNDEFINED_ZONE,
    SYSTEM_ERROR,
} system_status_event;

/*
 * Funzione di init
 */
void MLS_ini ()
{
    IR_TX_STATUS        = IR_TX_OFF;
    IR_TX_SET_ON_TIME   = IR_ON_TIME_US;
    IR_TX_SET_OFF_TIME  =  IR_OFF_TIME_MS;
    mls_uart_force_on   = 0;
    MSL_disable();
}

/*
 * Restituisce lo stato dei sensori. Latte si, latte no, latte quasi finito
 */
uint8_t MLS_get_status()
{
    return (mls_status);
    //return (MILK_FULL);
}

/*
 * Spegne il sensore MLS
 */
void MLS_enable()
{
    mls_sensor_on = 1;
}


/*
 * La routine di test funzionale comandata da UART ha la necessità di forzare
 * l'accensione del sensore latte indipendentemente dalle condizioni al contorno
 */
void MLS_uart_force_enable (uint8_t mls_set_status)
{
    if (mls_set_status == MLS_UART_FORCE_ON)
        mls_uart_force_on = 1;
    else if (mls_set_status == MLS_UART_FORCE_OFF)
        mls_uart_force_on = 0;
    else
        mls_uart_force_on = 0;
}

/*
 * Permette di aggiornare fino a quando è possibile il valore ADC letto dal 
 * sensore sotto per determinare la soglia di scatto dinamica.
 */
void MLS_adc_force_update(void)
{
    mls_adc_acq_en = 1;
}
/*
 * Accende il sensore MLS
 */
void MSL_disable()
{
    mls_sensor_on = 0;
}

//sub function for the direct IR beam
void IR_DirectAlmStatus () //-> questa routine necessita di sapere se la caraffa è presente o meno,
{
    //define per switch level_detection - macchina a stati generale
    #define START           0
    #define KETCH_EMPTYING  1

    #define TILL_COOL_DOWN          0
    #define TILL_SUDDEN_STOP        1
    #define WAIT_FOR_RST_CONDITION  2

    #define MLS_TRIGGER_DWN_VALUE   270 //200 //valore massimo di go per presenza latte
    #define MLS_TRIGGER_UP_VALUE    150 //130 //valore massimo di go per presenza latte

    #define MLS_POS_NOISE_EDGE 5 //30//50
    #define MLS_NEG_NOISE_EDGE -5 //-30//-50
    
    //#define LOAD_RESIDUAL_MILK_TIMER    35
    
    #define MILK_UP_DOWN_HIGH_OPACITY   35 //35 //timer scorrimento latte sopra - sotto per latte che ha alta densità e quindi potrebbe metterci più tempo a scoprire il sensore up generando sbuffi
    #define MILK_UP_DOWN_LOW_OPACITY    55 //50 //timer scorrimento latte sopra - sotto per latte che ha bassa densità e quindi scopre prima il sensore sopra lasciando più residuo in caraffa

    #define LOAD_MLS_MIN_DISP_TIMER     70 //con 30ml in caraffa, l'erogazione in ogni caso non può durare meno di 7s - portata attorno ai 3.4gr/s
    
    //local variables definition
    static uint8_t level_detection;
    static uint8_t wait_time;
    static uint8_t milk_level;
    static uint8_t fl_update_value_once;
    static uint8_t timer_residual_milk_set;
    static uint8_t mls_min_disp_timer;
    
    static int16_t mls_old_new_diff;
    static uint16_t mls_T1_buffer_value, mls_T0_buffer_value;
    static uint8_t milk_up_down_timer;
    
    char_var_dbg1 = timer_residual_milk_set;
    
    
    if (wait_time != 0 && GET_Sw100msTIC())
        wait_time --;
    
    if( (GET_ext_sw_combo() == IFD_CARAFE && mls_sensor_on == 1) || mls_uart_force_on == 1)//verifica presenza caraffa IFD ed abilitazione sensore settata
    {
        IR_TX_STATUS = IR_TX_ON;
        
        switch (level_detection)
        {
            //inizio del mondo, verifico se sono sopra o sotto la soglia per dire che c'è latte
            case START :
                //per partire devo vedere per forza il latte sopra il livello di Rx UP
                mls_adc_acq_en = 0;
                fl_update_value_once = 1;

                mls_set_trigger_value_dwn = MLS_TRIGGER_DWN_VALUE;  
                mls_set_trigger_value_up = MLS_TRIGGER_UP_VALUE;
                
                if (wait_time == 0) //timer anti sciabordio latte su caraffa
                {
                    if( (IrRxDwnStatus() == MILK_DETECTED) && (IrRxUpStatus() == MILK_DETECTED))
                    {
                        level_detection = KETCH_EMPTYING;
                        mls_status = MILK_FULL;
                    }
                    else
                        mls_status = MILK_EMPTY;                    
                }
            break;
        
            case KETCH_EMPTYING:
                
                //forzo l'update dei valori fino a quando la funzione IFD mi comunica che non sta attivando la pompa e 
                //quindi variando il livello di latte in caraffa.
                if(mls_adc_acq_en == 1)
                {
                    mls_adc_acq_en = 0;
                    
                    if (RX_DOWN_LIGHT < 70) 
                    {
                        mls_set_trigger_value_dwn = (RX_DOWN_LIGHT + 160 /*80*/);
                        milk_up_down_timer = MILK_UP_DOWN_HIGH_OPACITY;
                    }
                    else
                    {
                        mls_set_trigger_value_dwn = (RX_DOWN_LIGHT + 250 /*300*/);
                        milk_up_down_timer = MILK_UP_DOWN_LOW_OPACITY;
                    }
                }
                else
                {
                    if (mls_min_disp_timer != 0 && GET_Sw100msTIC())
                        mls_min_disp_timer --;
                }
                
                if (1 == fl_update_value_once)
                {
                    fl_update_value_once = 0;
                    mls_T1_buffer_value = RX_UP_LIGHT; 
                }

                //il valore di 1s fa viene caricato in T0, mentre il valore della differenza attuale viene caricato in T1
                if (GET_Sw1sTIC())
                {
                    mls_T0_buffer_value = mls_T1_buffer_value;
                    mls_T1_buffer_value = RX_UP_LIGHT; 
                }

                //se la differenza fra il valore attuale ed il precedente è maggiore della soglia di rumore allora scatto
                mls_old_new_diff = mls_T1_buffer_value - mls_T0_buffer_value;
                
                //pulizia dal rumore 
                if (mls_old_new_diff >= MLS_NEG_NOISE_EDGE && mls_old_new_diff <= MLS_POS_NOISE_EDGE)
                    mls_old_new_diff = 0;

                switch (milk_level)
                {
                    //qui devo controllare quando la pendenza della differenza fra sensore UP e DOWN diventa positiva.
                    //INIZIO SCOPERTURA SENSORE SOPRA
                    case TILL_COOL_DOWN:  
                        //definizione dello status : caraffa piena di latte
                        mls_status = MILK_FULL;

                        //il valore di "X"s fa è minore di quello attuale più OFFSET? Inizio scopertura sensore sopra
                        if (mls_T0_buffer_value < mls_T1_buffer_value)
                        {
                            if (mls_old_new_diff >= MLS_POS_NOISE_EDGE)
                            {
                                mls_status = MILK_LOW_LEVEL;
                                milk_level = TILL_SUDDEN_STOP;
                                timer_residual_milk_set = milk_up_down_timer; //LOAD_RESIDUAL_MILK_TIMER;
                            }
                        }
                        
                        //sicurezza, se non becco il trigger di cambio stato, aspetto quello sotto
                        if(IrRxDwnStatus() == RX_BLINDED || IrRxDwnStatus() == NO_MILK)
                        {
                            mls_status = MILK_EMPTY;
                            milk_level = WAIT_FOR_RST_CONDITION;                                 
                        }
                    break;

                    //qui invece devo controllare quando la pendenza della rampa diventa zero o negativo
                    case TILL_SUDDEN_STOP: 
                        //definizione dello status : caraffa quasi vuota
                        mls_status = MILK_LOW_LEVEL;
                    
//                        if (timer_residual_milk_set != 0 && GET_Sw100msTIC())
//                            timer_residual_milk_set --;
                        
//                        //a causa dello sporco si potrebbe verificare la situazione nella quale il sensore sopra si scopre poco
//                        //mentre il sensore sotto, essendo meno sensibile, darebbe subito segnale di STOP.
//                        if( (IrRxDwnStatus() == RX_BLINDED || IrRxDwnStatus() == NO_MILK || timer_residual_milk_set == 0) && mls_min_disp_timer == 0)
//                        {
//                            mls_status = MILK_EMPTY;
//                            milk_level = WAIT_FOR_RST_CONDITION;                        
//                        }
                        
                            mls_status = MILK_EMPTY;
                            milk_level = WAIT_FOR_RST_CONDITION;                        
                    break;

                    case WAIT_FOR_RST_CONDITION:
                        //aspetto che la caraffa si riempia di nuovo per ricominciare il giro
                        if( (IrRxDwnStatus() == MILK_DETECTED) && (IrRxUpStatus() == MILK_DETECTED))
                        {
                            milk_level = TILL_COOL_DOWN;
                            level_detection = START;
                        }
                    break;
                }
            break;
        }
    }
    else
    {
        IR_TX_STATUS = IR_TX_OFF;
        level_detection = START;
        milk_level = TILL_COOL_DOWN;
        mls_status = MILK_EMPTY;
        wait_time = 2;
    }
}

/******************************************************************************
 * This is the core function, to be putted on the main loop
 * ****************************************************************************/
void MLS_run ()
{
    IR_DirectAlmStatus();
}

/*******************************************************************************
 * Gestione IR livello minimo
 ******************************************************************************/
uint8_t IrRxDwnStatus ()
{
    #define MILK_DARK_LEVEL     800
    
    uint8_t system_status;
        
    //set up condizione che definisce inequivocabilmente la presenza di caraffa con latte sopra il livello del led RX
    if (RX_DOWN_DARK >= MILK_DARK_LEVEL && RX_DOWN_LIGHT <= mls_set_trigger_value_dwn)
    {
        system_status = MILK_DETECTED;
    }
    //condizione che identifica la situazione di sensore RX abbagliato da forte luce esterna (e quindi senza caraffa)
    else if(RX_DOWN_DARK <= MILK_DARK_LEVEL && RX_DOWN_LIGHT <= mls_set_trigger_value_dwn)
    {
        system_status = RX_BLINDED;
    }
    //condizione di nessuna riflessione presente, buio totale su RX
    else if(RX_DOWN_DARK >= MILK_DARK_LEVEL && RX_DOWN_LIGHT >= mls_set_trigger_value_dwn)
    {
        system_status = NO_MILK;
    }
    else if(RX_DOWN_DARK <= MILK_DARK_LEVEL && RX_DOWN_LIGHT >= mls_set_trigger_value_dwn)
    {
        system_status = UNDEFINED_ZONE;
    }
    else
        system_status = SYSTEM_ERROR;

    return (system_status);
}

/*******************************************************************************
 * Gestione IR livello massimo
 ******************************************************************************/
uint8_t IrRxUpStatus ()
{
    #define MILK_DARK_LEVEL     800
    
    uint8_t system_status;
   
    //set up condizione che definisce inequivocabilmente la presenza di caraffa con latte sopra il livello del led RX
    if (RX_UP_DARK >= MILK_DARK_LEVEL && RX_UP_LIGHT <= mls_set_trigger_value_up)
    {
        system_status = MILK_DETECTED;
    }
    //condizione che identifica la situazione di sensore RX abbagliato da forte luce esterna (e quindi senza caraffa)
    else if(RX_UP_DARK <= MILK_DARK_LEVEL && RX_UP_LIGHT <= mls_set_trigger_value_up)
    {
        system_status = RX_BLINDED;
    }
    //condizione di nessuna riflessione presente, buio totale su RX
    else if(RX_UP_DARK >= MILK_DARK_LEVEL && RX_UP_LIGHT >= mls_set_trigger_value_up)
    {
        system_status = NO_MILK;
    }
    else if(RX_UP_DARK <= MILK_DARK_LEVEL && RX_UP_LIGHT >= mls_set_trigger_value_up)
    {
        system_status = UNDEFINED_ZONE;
    }
    else
        system_status = SYSTEM_ERROR;

    return (system_status);
}