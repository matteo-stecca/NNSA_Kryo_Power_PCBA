//------------------------------------------------------------------------------
//
// Filename     : communication.c
// Programmer(s): Alessandro De Pin (ADP)
//
// Created      : 29/08/2012
// Last Edit    : 14/01/2013
//
// Description  :
//
// Notes:
//
//------------------------------------------------------------------------------

#define __COMMUNICATION_C__

#include "mcc_generated_files/mcc.h"
#include "mcc_generated_files/spi.h"
#include "communication.h"
#include "byte_converter.h"
#include "utils.h"
#include "zombie_mode.h"
#include "menu_fnct.h"
#include <stddef.h>
#include "system_tic.h"

//
// Local module functions
//
#define DATABUFF_SIZE   (SPI_TX_BUFF_LENGHT - 1)
static uint8_t dataBuff[ DATABUFF_SIZE ];

static uint8_t prepare_req(uint8_t * _pBuff, uint8_t _buffLen );
static uint8_t get_checksum( uint8_t * _pBuff, uint8_t _buffLen );

bit bit_comm_link_fail;

t_spi_rx_buff SpiRxBuff;
t_spi_tx_buff SpiTxBuff;

#define COMM_EVENTS_MAX    8
#if (COMM_EVENTS_MAX != 8) && (COMM_EVENTS_MAX != 4)
# error COMM_EVENTS_MAX must be a power of 2!
#endif

#define COMM_QUEUE_DIM     COMM_EVENTS_MAX * 2
static volatile uint8_t CommQueue[ COMM_QUEUE_DIM ];///< Tx buffer

//------------------------------------------------------------------------------
///
/// This function initialilzes communication
///
/// @return none
//------------------------------------------------------------------------------
void InitComm( void )
{
    util_memset((uint8_t *)CommQueue, 0, COMM_QUEUE_DIM);
    Spi_Init();
}

//------------------------------------------------------------------------------
///
/// This function manages external message from Display:
/// it has a protected access
///
/// @return bits value
///
/// @param [in] _field is the byte position number on Main status message
/// @param [in] _mask is the bitmask on Main status message
//------------------------------------------------------------------------------
void ProcessDisplayMessages( void )
{
    #define LOAD_COMM_LNK_FAIL_TIMER 50
    
    static uint8_t temp;
    uint8_t payload[SPI_TX_BUFF_LENGHT - 2];
    uint8_t temp_int_msb, temp_int_lsb;
    
    static uint8_t communication_link_fail_timer = LOAD_COMM_LNK_FAIL_TIMER; //5s @ 100ms timer
    static bit wait_for_next_main_loop;

    bit_comm_link_fail = 0;
    
    //questa routine ci mette 2ms ad essere eseguita
    if (FlSpiNewPkt)
	{
		FlSpiNewPkt = 0;
		unpack_spi_buffer();
        wait_for_next_main_loop = 1;
        
        communication_link_fail_timer = LOAD_COMM_LNK_FAIL_TIMER;
	}

    if (communication_link_fail_timer != 0 && GET_Sw100msTIC())
        communication_link_fail_timer --;
    
    if (communication_link_fail_timer == 0)
        bit_comm_link_fail = 1;
    
    //anche questa routine ci mette 2ms ad essere eseguita. é stata spezzata in un 
    //secondo giro di main per dimezzare il tempo di un main loop
    if (wait_for_next_main_loop == 0)
    {
        //primo byte com spi dopo header
        if (!Spi_ReadByte(NULL)) {
            return;
        }

        // pop del payload - estrazione tutti i byte dopo il primo 
        for ( uint8_t ii = 0; ii < SPI_TX_BUFF_LENGHT - 2; ii++ ) {
            Spi_ReadByte( &payload[ii] );
        }

        SpiRxBuff.dy_sw_version = payload[0];
        SpiRxBuff.dy_sw_build = payload[1];
        IncamingSpiFnctRqst(payload[2]);

        temp_int_msb = payload[3];
        temp_int_lsb = payload[4];
        SpiRxBuff.dy_ir_rx1_on_adc = char_to_int(temp_int_msb, temp_int_lsb);

        temp_int_msb = payload[5];
        temp_int_lsb = payload[6];
        SpiRxBuff.dy_ir_rx1_off_adc = char_to_int(temp_int_msb, temp_int_lsb);

        temp_int_msb = payload[7];
        temp_int_lsb = payload[8];
        SpiRxBuff.dy_ir_rx2_on_adc = char_to_int(temp_int_msb, temp_int_lsb);

        temp_int_msb = payload[9];
        temp_int_lsb = payload[10];
        SpiRxBuff.dy_ir_rx2_off_adc = char_to_int(temp_int_msb, temp_int_lsb);

        temp = prepare_req( dataBuff, sizeof(dataBuff) );
        dataBuff[ DATABUFF_SIZE - 7/*3*/ ] = get_checksum( dataBuff, sizeof(dataBuff) );
        Spi_Write( dataBuff, DATABUFF_SIZE );       
    }
    else
        wait_for_next_main_loop = 0;

}

//------------------------------------------------------------------------------

static uint8_t get_checksum( uint8_t * _pBuff, uint8_t _buffLen )
{
    uint8_t checksum = CHKSUM_KEY ^ PKT_START;

    for ( uint8_t ii = 0; ii < _buffLen; ii++ ) {
        checksum ^= _pBuff[ ii ];
    }

    return checksum;
}
//Preparo il buffer di risposta da inviare il prossimo giro.--------------------
static uint8_t prepare_req(uint8_t * _pBuff, uint8_t _buffLen )
{
    uint8_t len = 0;
    static uint16_t tmp;
    
    util_memset( _pBuff, 0, _buffLen );
    
    //riempimento buffer di trasmissione
    _pBuff[len++] = int_to_char(SpiTxBuff.rq_dy_led_cfg, LSB);
    _pBuff[len++] = int_to_char(SpiTxBuff.rq_dy_led_cfg, MSB);
    _pBuff[len++] = SpiTxBuff.rq_dy_ir_rx_enable;
    
    //50us su 20ms con 220uF + 6 Ohm => 325mA
    //50us su 5ms con 220uF + 6 Ohm => 230mA
    _pBuff[len++] = 100;//5;//SpiTxBuff.rq_dy_ir_tx_period_ms;
    _pBuff[len++] = 50;//100;//200;//200;//SpiTxBuff.rq_dy_ir_tx_on_time_us;
    
    _pBuff[len++] = 0; //0;//spare byte, put to zero after checksum
    _pBuff[len++] = 0; //0;//spare byte, put to zero after checksum
    
    return len;
}


/****************************************
 * void COMMUNICATION_get_alm()
 * Communication module error exporter
 ****************************************/
uint8_t COMMUNICATION_get_alm()
{
    union
    {
        uint8_t all_alm;
        struct
        {
            uint8_t communication_link_lost:1;
        }single_alm;
    }desc_status;
    
    desc_status.all_alm = 0;
    
    if (bit_comm_link_fail == 1) desc_status.single_alm.communication_link_lost = 1;
    
    return (desc_status.all_alm);
}