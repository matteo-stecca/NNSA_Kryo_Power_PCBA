//------------------------------------------------------------------------------
//
// Filename     : communication.h
// Programmer(s): Alessandro De Pin (ADP)
//
// Created      : 24/11/2011
// Last Edit    : 16/11/2012
//
// Description  :
//
// Notes:
//
//------------------------------------------------------------------------------

#ifndef __COMMUNICATION_H__
#define __COMMUNICATION_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void InitComm( void );
void ProcessDisplayMessages( void );

#ifdef __cplusplus
}
#endif

#endif  // __COMMUNICATION_H__

//Dati inviati dalla dy verso la main
typedef struct
{
    uint8_t dy_key_status;
    uint8_t dy_sw_version;
    uint8_t dy_sw_build;
    uint16_t dy_ir_rx1_on_adc;
    uint16_t dy_ir_rx1_off_adc;
    uint16_t dy_ir_rx2_on_adc;
    uint16_t dy_ir_rx2_off_adc;
}t_spi_rx_buff;

//Dati inviati dalla main alla dy
typedef struct
{
    uint16_t rq_dy_led_cfg;
    uint8_t rq_dy_ir_rx_enable;
    uint8_t rq_dy_ir_tx_period_ms;
    uint8_t rq_dy_ir_tx_on_time_us;
}t_spi_tx_buff;


extern t_spi_rx_buff SpiRxBuff;
extern t_spi_tx_buff SpiTxBuff;

//SPI health status monitor
uint8_t COMMUNICATION_get_alm();

//Maschere per l'estrapolazione dei singoli allarmi 
//da mettere in & con il byte ritornato da COMMUNICATION_get_alm()
#define MASK_COMM_LINK_LOST_ALM 0b00000001
