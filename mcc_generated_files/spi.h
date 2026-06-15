//------------------------------------------------------------------------------
//
// Filename     : spi.h
// Programmer(s): Alessandro De Pin (ADP)
//                
// Created      : 28/08/2012
// Last Edit    : 12/10/2012
//
// Description  :
//
// Notes:
// 
//------------------------------------------------------------------------------

#ifndef __SPI_H__
#define __SPI_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CHKSUM_KEY          0x55
#define PKT_START           0xF0
    
#define SPI_TX_BUFF_LENGHT  13
#define SPI_RX_BUFF_LENGHT  15
        
void Spi_Init( void );
void Spi_Isr( void );
void Spi_Write( uint8_t *_pBuf, uint8_t _len );
bit Spi_ReadByte( uint8_t * _pData );
void CheckSpiComm( void );

void unpack_spi_buffer (void);
extern volatile bit FlSpiNewPkt;

#ifdef __cplusplus
}
#endif

#endif  // __SPI_H__
