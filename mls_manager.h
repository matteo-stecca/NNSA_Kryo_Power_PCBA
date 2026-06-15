/* 
 * File:   mls_manager.h
 * Author: LELMS403
 *
 * Created on 15 giugno 2015, 17.09
 */

#ifndef MLS_MANAGER_H
#define	MLS_MANAGER_H

#ifdef	__cplusplus
extern "C" {
#endif

    #include <stdint.h>

#include "communication.h"
    void MLS_ini ();
    void MLS_run ();
   
    //Definisce la possibilità di aggiornare la soglia dimanica ADC per caraffa
    //vuota 
    void MLS_adc_force_update(void);
    
    void MLS_enable(); //< set MLS ON
    void MSL_disable(); //< set MLS OFF
    
    void MLS_uart_force_enable(uint8_t mls_set_status); //< UART is forcing mls to turn on
    typedef enum
    {
        MLS_UART_FORCE_OFF = 0,
        MLS_UART_FORCE_ON,
                
        MLS_UART_LAST,
    }e_mls_uart_forcing;
    
    uint8_t MLS_get_status();
    typedef enum
    {
        MILK_EMPTY = 1,
        MILK_FULL,
        MILK_LOW_LEVEL,

        MILK_LAST_ITEM,
    }e_milk_status;
    
    
//Set up sensori IR -----------------------------------------------------------
#define IR_ON_TIME_US   150
#define IR_OFF_TIME_MS  5

#define IR_TX_ON    1
#define IR_TX_OFF   0
    
#define IR_TX_STATUS        SpiTxBuff.rq_dy_ir_rx_enable
#define IR_TX_SET_ON_TIME   SpiTxBuff.rq_dy_ir_tx_on_time_us
#define IR_TX_SET_OFF_TIME  SpiTxBuff.rq_dy_ir_tx_period_ms

#define RX_UP_LIGHT         SpiRxBuff.dy_ir_rx1_on_adc
#define RX_UP_DARK          SpiRxBuff.dy_ir_rx1_off_adc
#define RX_DOWN_LIGHT       SpiRxBuff.dy_ir_rx2_on_adc
#define RX_DOWN_DARK        SpiRxBuff.dy_ir_rx2_off_adc
//----------------------------------------------------------------------------
#ifdef	__cplusplus
}
#endif

#endif	/* MLS_MANAGER_H */

