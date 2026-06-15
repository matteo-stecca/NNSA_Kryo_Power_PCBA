/**
  Generated Interrupt Manager Header File

  @Company:
    Microchip Technology Inc.

  @File Name:
    interrupt_manager.h

  @Summary:
    This is the Interrupt Manager file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  @Description:
    This header file provides implementations for global interrupt handling.
    For individual peripheral handlers please see the peripheral driver for
    all modules selected in the GUI.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.77
        Device            :  PIC18F26Q10
        Driver Version    :  2.12
    The generated drivers are tested against the following:
        Compiler          :  XC8 2.05 and above or later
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

#include "interrupt_manager.h"
#include "mcc.h"
#include "../triac_timer.h"
#include "../ZERO_crossing.h"
#include "../triac_driver.h"
#include "../auto_off_fnct.h"
#include "../Debug.h"
#include "spi.h"

void  INTERRUPT_Initialize (void)
{
    // Enable Interrupt Priority Vectors
    INTCONbits.IPEN = 1;

    // Assign peripheral interrupt priority vectors

    // CI - high priority
    IPR2bits.C2IP = 1;

    // ADI - low priority
    IPR1bits.ADIP = 0;    

    // TXI - low priority
    IPR3bits.TX1IP = 0;    

    // RCI - low priority
    IPR3bits.RC1IP = 0;    

    // TMRI - low priority
    IPR0bits.TMR0IP = 0;    

    // TMRI - low priority
    IPR4bits.TMR6IP = 0;    
    
    //low priority SPI1
    IPR3bits.SSP1IP = 0;    
    
    // TMRI - low priority
    IPR4bits.TMR2IP = 0;
}

void __interrupt() INTERRUPT_InterruptManagerHigh (void)
{
   // interrupt handler
    if(PIE2bits.C2IE == 1 && PIR2bits.C2IF == 1)
    {
        CMP2_ISR(); //ok
    }
    else
    {
        //Unhandled Interrupt
    }
}

void __interrupt(low_priority) INTERRUPT_InterruptManagerLow (void)
{
    // interrupt handler
    if(PIE1bits.ADIE == 1 && PIR1bits.ADIF == 1)
    {
        ADCC_ISR(); //ok
    }
    else if (PIE4bits.TMR2IE == 1 && PIR4bits.TMR2IF == 1)
    {
        TRIAC_timer_isr();   
    }
    else if(PIE3bits.TX1IE == 1 && PIR3bits.TX1IF == 1)
    {
        EUSART1_TxDefaultInterruptHandler();
    }
    else if(PIE3bits.RC1IE == 1 && PIR3bits.RC1IF == 1)
    {
        EUSART1_RxDefaultInterruptHandler();
    }
    else if(PIE0bits.TMR0IE == 1 && PIR0bits.TMR0IF == 1)
    {
        TMR0_ISR();
    }
    else if(PIE4bits.TMR6IE == 1 && PIR4bits.TMR6IF == 1)
    {
        TMR6_ISR();
    }
    else if (PIE3bits.SSP1IE == 1 && PIR3bits.SSP1IF == 1)
    {
        PIR3bits.SSP1IF = 0;
        Spi_Isr();
    }
    else
    {
        //Unhandled Interrupt
    }
}
/**
 End of File
*/
