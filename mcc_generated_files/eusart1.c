/**
  EUSART1 Generated Driver File

  @Company
    Microchip Technology Inc.

  @File Name
    eusart1.c

  @Summary
    This is the generated driver implementation file for the EUSART1 driver using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  @Description
    This source file provides APIs for EUSART1.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.77
        Device            :  PIC18F26Q10
        Driver Version    :  2.1.0
    The generated drivers are tested against the following:
        Compiler          :  XC8 2.05 and above
        MPLAB 	          :  MPLAB X 5.20
*/

/*
    (c) 2018 Microchip Technology Inc. and its subsidiaries. 
    
    Subject to your compliance with these terms, you may use Microchip software and any 
    derivatives exclusively with Microchip products. It is your responsibility to comply with third party 
    license terms applicable to your use of third party software (including open source software) that 
    may accompany Microchip software.
    
    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER 
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY 
    IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS 
    FOR A PARTICULAR PURPOSE.
    
    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP 
    HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO 
    THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL 
    CLAIMS IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT 
    OF FEES, IF ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS 
    SOFTWARE.
*/

/**
  Section: Included Files
*/
#include "eusart1.h"
#include "../zombie_mode.h"
#include "../byte_converter.h"
#include "mcc.h"
#include "../eusart_param_list.h"
#include "../ZERO_crossing.h"
#include "../Input_filtering.h"
#include "../machine_status.h"
#include "../triac_mng.h"
#include "../Debug.h"
#include "../system_power_ranking.h"
#include "../communication.h"
#include "../ALARM_mng.h"
#include "../pump_mng.h"
#include "../beverage_preselection.h"
#include "../flowmeter_mng.h"
#include "../thermoblock_mng.h"
#include "../Descale_fnct.h"
#include "../steamer_sustainer.h"
#include "../steamer_mng.h"
#include "../fnct_steamer_heat_up.h"
#include "../mls_manager.h"

/**
  Section: Macro Declarations
*/

#define EUSART1_TX_BUFFER_SIZE 30
#define EUSART1_RX_BUFFER_SIZE 30
#define EUSART_BUFFER_SIZE     30

#define EUSART_RX_HEADER        0x0A

#define UART_DATA0_MSG_LENGTH           4
#define UART_DATA1_MSG_LENGTH           4
#define UART_ZOMBIE_MODE_MSG_LENGTH     5 
#define UART_FTEST_MSG_LENGTH           9
#define UART_DISPLAY_TST_LENGTH         5
#define UART_RD_PAR_MSG_LENGTH          7
#define UART_WR_PAR_MSG_LENGTH          10

/**
  Section: Global Variables
*/

static uint8_t fl_uart_msg_rdy;

static uint8_t uart_tx_cnt;
static uint8_t uart_tx_cnt_end;
volatile uint8_t eusart1TxHead = 0;
volatile uint8_t eusart1TxTail = 0;
volatile uint8_t eusart1TxBuffer[EUSART1_TX_BUFFER_SIZE];
volatile uint8_t eusart1TxBufferRemaining;
volatile uint8_t eusartTxBusy;

static uint8_t uart_rx_cnt;
static uint8_t uart_rx_cnt_end;
volatile uint8_t eusart1RxHead = 0;
volatile uint8_t eusart1RxTail = 0;
volatile uint8_t eusart1RxBuffer[EUSART1_RX_BUFFER_SIZE];
volatile eusart1_status_t eusart1RxStatusBuffer[EUSART1_RX_BUFFER_SIZE];
volatile uint8_t eusart1RxCount;
volatile eusart1_status_t eusart1RxLastError;

/**
  Section: EUSART1 APIs
*/
void (*EUSART1_TxDefaultInterruptHandler)(void);
void (*EUSART1_RxDefaultInterruptHandler)(void);

void (*EUSART1_FramingErrorHandler)(void);
void (*EUSART1_OverrunErrorHandler)(void);
void (*EUSART1_ErrorHandler)(void);

void EUSART1_DefaultFramingErrorHandler(void);
void EUSART1_DefaultOverrunErrorHandler(void);
void EUSART1_DefaultErrorHandler(void);

static uint8_t eusartBuffer[EUSART_BUFFER_SIZE];

s_uart_test_param UartTestParam;

uint8_t EUSART_checksum_calc(uint8_t msg_length);

void EUSART_send_data0(void);
void EUSART_send_data1(void);
void EUSART_send_par (void);
void EUSART_store_par (void);

void EUSART1_Initialize(void)
{
    // disable interrupts before changing states
    PIE3bits.RC1IE = 0;
    EUSART1_SetRxInterruptHandler(EUSART1_Receive_ISR);
    PIE3bits.TX1IE = 0;
    EUSART1_SetTxInterruptHandler(EUSART1_Transmit_ISR);
    // Set the EUSART1 module to the options selected in the user interface.

    // ABDOVF no_overflow; SCKP Non-Inverted; BRG16 16bit_generator; WUE disabled; ABDEN disabled; 
    BAUD1CON = 0x08;

    // SPEN enabled; RX9 8-bit; CREN enabled; ADDEN disabled; SREN disabled; 
    RC1STA = 0x90;

    // TX9 8-bit; TX9D 0; SENDB sync_break_complete; TXEN enabled; SYNC asynchronous; BRGH hi_speed; CSRC slave; 
    TX1STA = 0x24;

    // SP1BRGL 160; 
    SP1BRGL = 0xA0;

    // SP1BRGH 1; 
    SP1BRGH = 0x01;


    EUSART1_SetFramingErrorHandler(EUSART1_DefaultFramingErrorHandler);
    EUSART1_SetOverrunErrorHandler(EUSART1_DefaultOverrunErrorHandler);
    EUSART1_SetErrorHandler(EUSART1_DefaultErrorHandler);

    eusart1RxLastError.status = 0;

    // initializing the driver state
    eusart1TxHead = 0;
    eusart1TxTail = 0;
    eusart1TxBufferRemaining = sizeof(eusart1TxBuffer);

    eusart1RxHead = 0;
    eusart1RxTail = 0;
    eusart1RxCount = 0;

    // enable receive interrupt
    PIE3bits.RC1IE = 1;
}

bool EUSART1_is_tx_ready(void)
{
    return (eusart1TxBufferRemaining ? true : false);
}

bool EUSART1_is_rx_ready(void)
{
    return (eusart1RxCount ? true : false);
}

bool EUSART1_is_tx_done(void)
{
    return TX1STAbits.TRMT;
}

eusart1_status_t EUSART1_get_last_status(void){
    return eusart1RxLastError;
}

uint8_t EUSART1_Read(void)
{
    uint8_t readValue  = 0;
    
    while(0 == eusart1RxCount)
    {
        CLRWDT();
    }

    eusart1RxLastError = eusart1RxStatusBuffer[eusart1RxTail];

    readValue = eusart1RxBuffer[eusart1RxTail++];
    if(sizeof(eusart1RxBuffer) <= eusart1RxTail)
    {
        eusart1RxTail = 0;
    }
    PIE3bits.RC1IE = 0;
    eusart1RxCount--;
    PIE3bits.RC1IE = 1;

    return readValue;
}

void EUSART1_Write(uint8_t txData)
{
    while(0 == eusart1TxBufferRemaining)
    {
        CLRWDT();
    }

    if(0 == PIE3bits.TX1IE)
    {
        TX1REG = txData;
    }
    else
    {
        PIE3bits.TX1IE = 0;
        eusart1TxBuffer[eusart1TxHead++] = txData;
        if(sizeof(eusart1TxBuffer) <= eusart1TxHead)
        {
            eusart1TxHead = 0;
        }
        eusart1TxBufferRemaining--;
    }
    PIE3bits.TX1IE = 1;
}


void EUSART1_Transmit_ISR(void)
{

    // add your EUSART1 interrupt custom code
    if (uart_tx_cnt < uart_tx_cnt_end)             
    {
		TX1REG = eusartBuffer[uart_tx_cnt];
        uart_tx_cnt++;                             
    }
    else
    {
		PIE3bits.TX1IE = 0;
        eusartTxBusy = 0;
    }
}

void EUSART1_Receive_ISR(void)
{
    uint8_t tmp_rx_byte;

    if(1 == RC1STAbits.OERR)
    {
        // EUSART error - restart

        RC1STAbits.CREN = 0;
        RC1STAbits.CREN = 1;
    }

    tmp_rx_byte = RC1REG;                    

    if (!fl_uart_msg_rdy && !eusartTxBusy)
    {
        if (uart_rx_cnt == 0)               
        {
            if (tmp_rx_byte == EUSART_RX_HEADER)
            {
                eusartBuffer[0] = tmp_rx_byte;        
                uart_rx_cnt++;
            }
        }
        else if (uart_rx_cnt == 1)             /* second rx byte is length */
        {
            if (tmp_rx_byte < EUSART_BUFFER_SIZE)    /* check maximum length */
            {
                eusartBuffer[1] = tmp_rx_byte;         /* save rx character */
                uart_rx_cnt++;
                uart_rx_cnt_end = tmp_rx_byte;
            }
            else
            {
                uart_rx_cnt = 0;
            }
         }

        else
        {
            eusartBuffer[uart_rx_cnt] = tmp_rx_byte;       /* save rx character */
            uart_rx_cnt++;

            if (uart_rx_cnt > uart_rx_cnt_end)
            {
                fl_uart_msg_rdy = 1;          /* check for last byte */
            }
        }
    }    
}

uint8_t EUSART_checksum_calc(uint8_t msg_length)
{
    #define OFF_CHKSUM 0x55
    
    uint8_t chksum = OFF_CHKSUM;
    uint8_t i;

    for (i=0; i<msg_length; i++)
    {
        chksum ^= eusartBuffer[i];
    }

    return(chksum);
}

void EUSART1_RxDataHandler(void){
    // use this default receive interrupt handler code
    eusart1RxBuffer[eusart1RxHead++] = RC1REG;
    if(sizeof(eusart1RxBuffer) <= eusart1RxHead)
    {
        eusart1RxHead = 0;
    }
    eusart1RxCount++;
}

void EUSART1_DefaultFramingErrorHandler(void){}

void EUSART1_DefaultOverrunErrorHandler(void){
    // EUSART1 error - restart

    RC1STAbits.CREN = 0;
    RC1STAbits.CREN = 1;

}

void EUSART1_DefaultErrorHandler(void){
    EUSART1_RxDataHandler();
}

void EUSART1_SetFramingErrorHandler(void (* interruptHandler)(void)){
    EUSART1_FramingErrorHandler = interruptHandler;
}

void EUSART1_SetOverrunErrorHandler(void (* interruptHandler)(void)){
    EUSART1_OverrunErrorHandler = interruptHandler;
}

void EUSART1_SetErrorHandler(void (* interruptHandler)(void)){
    EUSART1_ErrorHandler = interruptHandler;
}

void EUSART1_SetTxInterruptHandler(void (* interruptHandler)(void)){
    EUSART1_TxDefaultInterruptHandler = interruptHandler;
}

void EUSART1_SetRxInterruptHandler(void (* interruptHandler)(void)){
    EUSART1_RxDefaultInterruptHandler = interruptHandler;
}

void EUSART_run(void)
{
    #define COM_UART_CODE       eusartBuffer[2]
    #define UART_MSG_LENGTH     eusartBuffer[1]
    
    #define MES_UARTDATA0_cc        0x60
    #define MES_UARTDATA1_cc        0x70
    #define MES_UARTZOMBIEMODE_cc   0x82
    #define MES_UARTFTEST_cc        0x80
    #define MES_UARTPAR_RD_cc       0x95
    #define	MES_UARTPAR_WR_cc       0x90
    #define MES_UARTLCDFTEST_cc     0xff
   
    uint8_t chksum_rx_msg;
    static uint8_t addr_test;
    static uint8_t bit_toggle_data_msg;

    if (fl_uart_msg_rdy)                    // Check message arrived
    {
        chksum_rx_msg = EUSART_checksum_calc(eusartBuffer[1]);
        if (eusartBuffer[eusartBuffer[1]] == chksum_rx_msg)
        { // Rx Message from Uart
            addr_test = eusartBuffer[3];
            
            switch (COM_UART_CODE)               // Command Code
            {
                case MES_UARTDATA0_cc:
                    if ((UART_MSG_LENGTH == UART_DATA0_MSG_LENGTH) && (addr_test == ADDR_MAIN))   
                        EUSART_send_data0();
                break;

                case MES_UARTDATA1_cc:
                    if ((UART_MSG_LENGTH == UART_DATA1_MSG_LENGTH) && (addr_test == ADDR_MAIN))  
                        EUSART_send_data1();
                break;

                //parte simulazione pressione tasti comandata da seriale COLLAUDO .
                case MES_UARTZOMBIEMODE_cc:
                    if ((UART_MSG_LENGTH == UART_ZOMBIE_MODE_MSG_LENGTH) && (addr_test == ADDR_MAIN) )
                    { // Functional Test
                        ZombieModeStimolous (eusartBuffer[4]);
                        bit_toggle_data_msg ^= 1;

                        if   (bit_toggle_data_msg) EUSART_send_data0();
                        else                       EUSART_send_data1();
                    }
                break;

                case MES_UARTFTEST_cc:
                    if ((UART_MSG_LENGTH == UART_FTEST_MSG_LENGTH) && (addr_test == ADDR_MAIN))
                    { // Functional Test
                        
                        UartTestParam.expire_time_s = 20;
                        UartTestParam.type = FUNCTIONAL_TEST;
                        UartTestParam.command = eusartBuffer[4];
                        UartTestParam.set_point_0 = eusartBuffer[5];
                        UartTestParam.set_point_1 = eusartBuffer[6];
                        UartTestParam.set_point_2 = eusartBuffer[7];
                        UartTestParam.set_point_3 = eusartBuffer[8];

                        bit_toggle_data_msg ^= 1;

                        if   (bit_toggle_data_msg)  EUSART_send_data0();
                        else                        EUSART_send_data1();
                    }
                break;

				case MES_UARTLCDFTEST_cc:

					if ((UART_MSG_LENGTH == UART_DISPLAY_TST_LENGTH) && (addr_test == ADDR_DISPLAY))
					{
                        UartTestParam.expire_time_s = 20;
                        UartTestParam.type = DISPLAY_TEST;
                        UartTestParam.command = eusartBuffer[4];
                        
                        bit_toggle_data_msg ^= 1;

                        if   (bit_toggle_data_msg)  EUSART_send_data0();
                        else                        EUSART_send_data1();
					}

				break;

                case MES_UARTPAR_RD_cc:
                    if ((UART_MSG_LENGTH == UART_RD_PAR_MSG_LENGTH) && ((addr_test == ADDR_MAIN) || (addr_test == ADDR_DISPLAY)))
                        EUSART_send_par();
                break;

                case MES_UARTPAR_WR_cc:
                    if ((UART_MSG_LENGTH == UART_WR_PAR_MSG_LENGTH) && (addr_test == ADDR_MAIN))
                        EUSART_store_par();
                break;
            }
        }
        uart_rx_cnt = 0; 
        fl_uart_msg_rdy = 0;
    }
}

void EUSART_send_data0(void)
{
    #define EUSART_DATA0_HEADER_TX  0xA0
    #define EUSART_DATA0_MSG_LENGTH 29

    eusartBuffer[0]  = EUSART_DATA0_HEADER_TX;
    eusartBuffer[1]  = EUSART_DATA0_MSG_LENGTH;
    eusartBuffer[2]  = MES_UARTDATA0_cc;
    eusartBuffer[3]  = ADDR_MAIN;
	
    if (Direct_spare_GetValue() == 1) actual_keys.entire_byte |= 0x80;
    else                  actual_keys.entire_byte &= 0x7F;
    
    eusartBuffer[4]  = actual_keys.entire_byte;
	eusartBuffer[5]  = SYS_POW_RANK_get_class();
	eusartBuffer[6]  = ALARM_pubblic_byte0();
    eusartBuffer[7]  = ALARM_pubblic_byte1();
    eusartBuffer[8]  = TRIAC_get_current_status();
    eusartBuffer[9]  = GET_machine_op();
    eusartBuffer[10] = GET_machine_phase();
	
    eusartBuffer[11] = int_to_char (PUMP_get_req_wat_qty(), MSB);
    eusartBuffer[12] = int_to_char (PUMP_get_req_wat_qty(), LSB);

    eusartBuffer[13] = int_to_char(FLOWMETER_get_last_bev_pulses(), MSB);
    eusartBuffer[14] = int_to_char(FLOWMETER_get_last_bev_pulses(), LSB);

    eusartBuffer[15] = int_to_char(ADC_GetFilteredValue(HEATER_OUT),MSB);
    eusartBuffer[16] = int_to_char(ADC_GetFilteredValue(HEATER_OUT),LSB);

    eusartBuffer[17] = int_to_char(ADC_GetFilteredValue(STEAMER),MSB);
    eusartBuffer[18] = int_to_char(ADC_GetFilteredValue(STEAMER),LSB);

    eusartBuffer[19] = GET_machine_bev_type();
    eusartBuffer[20] = MLS_get_status();
    eusartBuffer[21] = ZEROX_get_system_freq();
        
    eusartBuffer[22] = int_to_char(SYS_POW_RANK_get_peak_value(),MSB);
    eusartBuffer[23] = int_to_char(SYS_POW_RANK_get_peak_value(),LSB);
    
    eusartBuffer[24]  = ALARM_pubblic_byte2();
    
    eusartBuffer[25] = 0;//int_to_char(int_var_dbg1,MSB);
    eusartBuffer[26] = 0;//int_to_char(int_var_dbg1,LSB);     
        
    eusartBuffer[27] = 0;//int_to_char(int_var_dbg2,MSB);
    eusartBuffer[28] = char_var_dbg1; //int_to_char(int_var_dbg2,LSB);
    
    eusartBuffer[29] = EUSART_checksum_calc(eusartBuffer[1]);

    uart_tx_cnt_end  = eusartBuffer[1] + 1; //number of bytes to be sent
    uart_tx_cnt = 1;
    eusartTxBusy = 1;
    TXREG = eusartBuffer[0]; //send first carachter
    TXIE  = 1;            
}

void EUSART_send_data1(void)
{
    #define EUSART_DATA1_HEADER_TX 0xa0
    #define EUSART_DATA1_MSG_LENGTH 26

    eusartBuffer[0] = EUSART_DATA1_HEADER_TX;
    eusartBuffer[1] = EUSART_DATA1_MSG_LENGTH;
    eusartBuffer[2] = MES_UARTDATA1_cc;
    eusartBuffer[3] = ADDR_MAIN;

    
    eusartBuffer[4] = 0x00;//int_to_char(ADC_GetFilteredValue(HEATER_IN),MSB);
    eusartBuffer[5] = 0x00;//int_to_char(ADC_GetFilteredValue(HEATER_IN),LSB);

	eusartBuffer[6] = int_to_char(ADC_GetFilteredValue(PCB_NTC_HEATER),MSB);
    eusartBuffer[7] = int_to_char(ADC_GetFilteredValue(PCB_NTC_HEATER),LSB);

	eusartBuffer[8] = int_to_char(ADC_GetFilteredValue(PCB_NTC_STEAMER),MSB);
    eusartBuffer[9] = int_to_char(ADC_GetFilteredValue(PCB_NTC_STEAMER),LSB);

    eusartBuffer[10] = int_to_char(THRMBLK_rq_temp_set(),MSB);
    eusartBuffer[11] = int_to_char(THRMBLK_rq_temp_set(),LSB);

	eusartBuffer[12] = int_to_char(STEAMER_rq_temp_set(),MSB);
    eusartBuffer[13] = int_to_char(STEAMER_rq_temp_set(),LSB);

    eusartBuffer[14] = int_to_char(RX_UP_LIGHT,MSB);
    eusartBuffer[15] = int_to_char(RX_UP_LIGHT,LSB);
            
    eusartBuffer[16] = int_to_char(RX_UP_DARK,MSB);
    eusartBuffer[17] = int_to_char(RX_UP_DARK,LSB);
            
    eusartBuffer[18] = int_to_char(RX_DOWN_LIGHT,MSB);
    eusartBuffer[19] = int_to_char(RX_DOWN_LIGHT,LSB);
    
    eusartBuffer[20] = int_to_char(RX_DOWN_DARK,MSB);
    eusartBuffer[21] = int_to_char(RX_DOWN_DARK,LSB);
    
    eusartBuffer[22] = int_to_char(int_var_dbg,MSB); //0;
    eusartBuffer[23] = int_to_char(int_var_dbg,LSB); //0;
           
    eusartBuffer[24] = 0;
    eusartBuffer[25] = 0;
    
    eusartBuffer[26]  = EUSART_checksum_calc(eusartBuffer[1]);
    
    uart_tx_cnt_end  = eusartBuffer[1] + 1;  /* number of bytes to be sent */
    uart_tx_cnt = 1;
    eusartTxBusy = 1;
    TXREG = eusartBuffer[0];            /* send first carachter */
    TXIE  = 1;                   /* enable tx interrupt */    
}

void EUSART_send_par (void)
{
    #define EUSART_SENDPAR_HEADER       0xA0
    #define EUSART_SENDPAR_LENGTH       0x06
    #define NUM_PAR_TO_SEND_BUFF_IDX    eusartBuffer[6]
    #define ADDR_PAR_MSB_BUFF_IDX       eusartBuffer[4]
    #define ADDR_PAR_LSB_BUFF_IDX       eusartBuffer[5]
        
    uint8_t i;
	uint8_t tmp_num_par = NUM_PAR_TO_SEND_BUFF_IDX;
    uint16_t first_byte_idx;
    
    first_byte_idx = char_to_int (ADDR_PAR_MSB_BUFF_IDX , ADDR_PAR_LSB_BUFF_IDX);
    
	eusartBuffer[0] = EUSART_SENDPAR_HEADER;
	eusartBuffer[1] = EUSART_SENDPAR_LENGTH;
	eusartBuffer[2] = MES_UARTPAR_RD_cc;
	eusartBuffer[3] = ADDR_MAIN;
	eusartBuffer[4] = ADDR_PAR_MSB_BUFF_IDX;
	eusartBuffer[5] = ADDR_PAR_LSB_BUFF_IDX;

	for (i=0; i<tmp_num_par; i++)
	{
		eusartBuffer[1] += 4;
		
        eusartBuffer[6+4*i] = long_to_char(get_sds_par(i+first_byte_idx), L_CHAR_UU);
		eusartBuffer[7+4*i] = long_to_char(get_sds_par(i+first_byte_idx), L_CHAR_UL);
		eusartBuffer[8+4*i] = long_to_char(get_sds_par(i+first_byte_idx), L_CHAR_LU);
		eusartBuffer[9+4*i] = long_to_char(get_sds_par(i+first_byte_idx), L_CHAR_LL); 
	}

	eusartBuffer[eusartBuffer[1]] = EUSART_checksum_calc(eusartBuffer[1]);

	uart_tx_cnt_end  = eusartBuffer[1] + 1; 
	uart_tx_cnt = 1;
    eusartTxBusy = 1;
	TXREG = eusartBuffer[0];                
	TXIE  = 1;                                  
}

void EUSART_store_par (void)
{
    #define EUSART_STOREPAR_HEADER 0xA0
    #define EUSART_STOREPAR_MSG_LENGTH 0x07
    
    #define OK  0
    #define NOK 0xff
    
    #define ADDR_PAR_MSB_BUFF_IDX   eusartBuffer[4]
    #define ADDR_PAR_LSB_BUFF_IDX   eusartBuffer[5]

    #define PAR_TO_WRITE_UU_BUFF_IDX eusartBuffer[6]
    #define PAR_TO_WRITE_UL_BUFF_IDX eusartBuffer[7]
    #define PAR_TO_WRITE_LU_BUFF_IDX eusartBuffer[8]
    #define PAR_TO_WRITE_LL_BUFF_IDX eusartBuffer[9]
  
    uint16_t par_to_write_addr;
    uint32_t par_to_write_value;
    
    par_to_write_addr = char_to_int (ADDR_PAR_MSB_BUFF_IDX , ADDR_PAR_LSB_BUFF_IDX);
	par_to_write_value = char_to_long (PAR_TO_WRITE_UU_BUFF_IDX, PAR_TO_WRITE_UL_BUFF_IDX, PAR_TO_WRITE_LU_BUFF_IDX, PAR_TO_WRITE_LL_BUFF_IDX);
    
    eusartBuffer[0]     = EUSART_STOREPAR_HEADER;
	eusartBuffer[1]     = EUSART_STOREPAR_MSG_LENGTH;
	eusartBuffer[2]     = MES_UARTPAR_WR_cc;
	eusartBuffer[3]     = ADDR_MAIN;
	eusartBuffer[4]     = ADDR_PAR_MSB_BUFF_IDX;
	eusartBuffer[5]     = ADDR_PAR_LSB_BUFF_IDX;

	if   ((store_sds_par(par_to_write_addr, par_to_write_value)) == OK) eusartBuffer[6] = OK;
	else                                                                eusartBuffer[6] = NOK;

	eusartBuffer[eusartBuffer[1]] = EUSART_checksum_calc(eusartBuffer[1]);  /* chksum */

	uart_tx_cnt_end  = eusartBuffer[1] + 1;         /* number of bytes to be sent */
	uart_tx_cnt = 1;
	eusartTxBusy = 1;
    TXREG = eusartBuffer[0];                       /* send first carachter */
	TXIE  = 1; 
}

/**
  End of File
*/
