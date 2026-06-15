//------------------------------------------------------------------------------
//
// Filename     : spi.c
// Programmer(s): Alessandro De Pin (ADP)
//
// Created      : 28/08/2012
// Last Edit    : 14/11/2012
//
// Description  :
//
// Notes:
//
//------------------------------------------------------------------------------

#define __SPI_C__

#include <xc.h>
#include "spi.h"
#include "../utils.h"
#include <stddef.h>
#include "pin_manager.h"


#define SLAVE_MODE      0x04
#define MASTER_MODE     0x00
#define SLAVE_WITH_SS   ( SLAVE_MODE | 0x00 )
#define SLAVE_NO_SS     ( SLAVE_MODE | 0x01 )

#define CHKSPI_TMR_RLD_MSEC    (8)

typedef enum {
    SPI_IDLE,
    SPI_DATA,
} SpiState_t;

volatile bit FlSpiNewPkt;
static volatile SpiState_t spiState = SPI_IDLE;

static volatile uint8_t tmr_check_spi = 0;
static volatile uint8_t checksum_main = CHKSUM_KEY ^ PKT_START;
static volatile uint8_t checksum_disp = CHKSUM_KEY ^ PKT_START;

static volatile uint8_t spiTxBuffer[SPI_TX_BUFF_LENGHT - 1];
volatile uint8_t spiRxBuffer[SPI_RX_BUFF_LENGHT];

static volatile uint8_t spiTxIdx = 0;

static volatile uint8_t spiRxInIdx = 0;
static volatile uint8_t spiRxOutIdx = 0;

//------------------------------------------------------------------------------
///
/// This function initializes the spi module
///
/// @return result of operation
//------------------------------------------------------------------------------
void Spi_Init( void )
{
    volatile uint8_t dummy;

    SSP1CON1bits.SSPEN = 0; // SSPEN = 0;  // Disable SPI
    // SMP High Speed; CKE Active to Idle; 
    SSP1STAT = 0x40;
    // SSPEN enabled; CKP Idle:High, Active:Low; SSPM SCKx_nSSxdisabled; 
    SSP1CON1 = 0x35;
    
    // SBCDE disabled; BOEN disabled; SCIE disabled; PCIE disabled; DHEN disabled; SDAHT 100ns; AHEN disabled; 
    SSP1CON3 = 0x00;
    
	PIE3bits.SSP1IE = 1; // SSPIE = 1;   // Enable spi interrupt
	PEIE = 1;    // Enable peripheral interrupts

    // to avoid possible overflow from the beginning
	dummy = SSP1BUF;
    SSP1BUF = PKT_START; // Prepare 1st byte to send

    util_memset((uint8_t *)spiTxBuffer, 0, SPI_TX_BUFF_LENGHT);
    util_memset((uint8_t *)spiRxBuffer, 0, SPI_RX_BUFF_LENGHT);

    spiTxIdx = 0;
    spiRxInIdx = 0;
    spiRxOutIdx = 0;
	SSP1CON1bits.SSPEN = 1; // SSPEN = 1;  // Enable SPI
}

//------------------------------------------------------------------------------
///
/// This function writes to spi
///
/// @return result of operation
///
/// @param [in] *_pBuf is a pointer to the buffer data to send
/// @param [in] _len is the number of bytes to send
//------------------------------------------------------------------------------
void Spi_Write( uint8_t *_pBuf, uint8_t _len )
{
    // Lock for sending data buffer
    while ( SPI_IDLE != spiState );

    util_memcopy( (uint8_t *)spiTxBuffer, _pBuf, _len );
    NOP();
}

//------------------------------------------------------------------------------
///
/// This function reads a byte from spi
///
/// @return number of bytes read
///
/// @param [out] * _pData is a pointer to the buffer which will contain the data read
//------------------------------------------------------------------------------
bit Spi_ReadByte( uint8_t * _pData )
{
    static bit res = 0;
	
	res = 0;
    if ( spiRxOutIdx == spiRxInIdx ) 
    {
        goto lbl_exit;
    }

    if (_pData != NULL )
    {
        *_pData = spiRxBuffer[ spiRxOutIdx ];

        spiRxOutIdx = ( spiRxOutIdx + 1 ) % SPI_RX_BUFF_LENGHT;
    }
    res = 1;

lbl_exit:
    return res;
}

//------------------------------------------------------------------------------
///
/// This function manages spi communication message timings
///
/// @return none
//------------------------------------------------------------------------------
void CheckSpiComm( void )
{
    if ( 0 == tmr_check_spi ) {
        return;
    }

    if ( 1 == tmr_check_spi ) 
    {
        SSP1CON1bits.SSPEN = 0;
        NOP();
        SSP1CON1bits.SSPEN = 1;

        spiState = SPI_IDLE;

        checksum_main = CHKSUM_KEY ^ PKT_START;
        checksum_disp = CHKSUM_KEY ^ PKT_START;

		SSP1BUF = PKT_START;
        spiTxIdx = 0;
    }
    tmr_check_spi--;
}

//------------------------------------------------------------------------------
///
/// This function is the Spi module Isr.
/// It manages tx (it retrieves a byte from tx fifo to tx register)
/// and rx (it gets a byte from rx register and puts it into rx fifo).
///
/// @return none
//------------------------------------------------------------------------------
static volatile uint8_t spi_buffer[SPI_TX_BUFF_LENGHT - 2];

void Spi_Isr( void )
{
    volatile uint8_t data;
    volatile uint8_t recv_byte;
    volatile uint8_t send_byte = 0x00;
    static volatile uint8_t buff_idx = 0;

	// Clean overrun error - zero errori qua 
    if (SSP1CON1bits.SSPOV ) {
        SSP1CON1bits.SSPOV = 0;
    }

    // if collision has been detected... - zero errori qua
    if ( SSP1CON1bits.WCOL ) {
        SSP1CON1bits.WCOL = 0;
        
        //// ADP: Patchone! reset spi
        // When the SPI module resets, the bit counter is forced to ‘0’.
        SSP1CON1bits.SSPEN = 0; // SSPEN = 0;  // Disable SPI
        SSP1CON1bits.SSPEN = 1; // SSPEN = 1;  // Enable SPI
    }
    
    recv_byte = SSP1BUF;
  
    switch ( spiState )
    {
        case SPI_IDLE: 
        {
            if ( tmr_check_spi ) 
            {
                break;
            }
            if ( PKT_START == recv_byte ) 
            {
                SSP1BUF = spiTxBuffer[spiTxIdx++]; //DEBUG
                spiState = SPI_DATA;
                buff_idx = 0;
            }
        } 
        break;

        case SPI_DATA: {
			SSP1BUF = spiTxBuffer[spiTxIdx++]; //DEBUG
            if ( (SPI_TX_BUFF_LENGHT) == spiTxIdx ) {
                // Last byte has been received
                spiState = SPI_IDLE;
                if ( checksum_disp == recv_byte ) {
                    if ( spiRxOutIdx == ((spiRxInIdx + SPI_TX_BUFF_LENGHT - 2) % SPI_RX_BUFF_LENGHT) ) {
                        // buffer full: discard packet
                        break;
                    }
                    
                    FlSpiNewPkt = 1;

					//questo ciclo for ci mette 1ms (a 16mhz) per essere eseguito, ed essendo dentro un interrupt
					//blocca tutti gli altri, specilamente la UART, causando la mancata ricezione della richiesta
					//spostato dentro normale giro di main                    
//                    for ( int ii = 0; ii < SPI_PKT_SIZE - 2; ii++ ) {
//                        spiRxBuffer[ spiRxInIdx ] = spi_buffer[ ii ];
//                        spiRxInIdx = ( spiRxInIdx + 1 ) % SPI_BUFSIZE; //da 0 a 14
//                        NOP();
//                    }
                }
                break;
            }
            checksum_disp ^= recv_byte;
            spi_buffer[buff_idx++] = recv_byte;
        } break;
    }

    tmr_check_spi = CHKSPI_TMR_RLD_MSEC;
}

///spacchettamento buffer SPI ricevuto - prima era dentro interrupt spi. 
void unpack_spi_buffer (void)
{
    for ( int ii = 0; ii < SPI_TX_BUFF_LENGHT - 2; ii++ ) {
        spiRxBuffer[ spiRxInIdx ] = spi_buffer[ ii ];
        spiRxInIdx = ( spiRxInIdx + 1 ) % SPI_RX_BUFF_LENGHT; //da 0 a 14
    }
}
