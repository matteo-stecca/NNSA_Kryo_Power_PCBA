/**
  @Generated Pin Manager Header File

  @Company:
    Microchip Technology Inc.

  @File Name:
    pin_manager.h

  @Summary:
    This is the Pin Manager file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  @Description
    This header file provides APIs for driver for .
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.77
        Device            :  PIC18F26Q10
        Driver Version    :  2.11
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

#ifndef PIN_MANAGER_H
#define PIN_MANAGER_H

/**
  Section: Included Files
*/

#include <xc.h>

#define INPUT   1
#define OUTPUT  0

#define HIGH    1
#define LOW     0

#define ANALOG      1
#define DIGITAL     0

#define PULL_UP_ENABLED      1
#define PULL_UP_DISABLED     0

// get/set Heater1_adc aliases
#define Heater1_adc_TRIS                 TRISAbits.TRISA0
#define Heater1_adc_LAT                  LATAbits.LATA0
#define Heater1_adc_PORT                 PORTAbits.RA0
#define Heater1_adc_WPU                  WPUAbits.WPUA0
#define Heater1_adc_OD                   ODCONAbits.ODCA0
#define Heater1_adc_ANS                  ANSELAbits.ANSELA0
#define Heater1_adc_SetHigh()            do { LATAbits.LATA0 = 1; } while(0)
#define Heater1_adc_SetLow()             do { LATAbits.LATA0 = 0; } while(0)
#define Heater1_adc_Toggle()             do { LATAbits.LATA0 = ~LATAbits.LATA0; } while(0)
#define Heater1_adc_GetValue()           PORTAbits.RA0
#define Heater1_adc_SetDigitalInput()    do { TRISAbits.TRISA0 = 1; } while(0)
#define Heater1_adc_SetDigitalOutput()   do { TRISAbits.TRISA0 = 0; } while(0)
#define Heater1_adc_SetPullup()          do { WPUAbits.WPUA0 = 1; } while(0)
#define Heater1_adc_ResetPullup()        do { WPUAbits.WPUA0 = 0; } while(0)
#define Heater1_adc_SetPushPull()        do { ODCONAbits.ODCA0 = 0; } while(0)
#define Heater1_adc_SetOpenDrain()       do { ODCONAbits.ODCA0 = 1; } while(0)
#define Heater1_adc_SetAnalogMode()      do { ANSELAbits.ANSELA0 = 1; } while(0)
#define Heater1_adc_SetDigitalMode()     do { ANSELAbits.ANSELA0 = 0; } while(0)

// get/set Heater2_adc aliases
#define Heater2_adc_TRIS                 TRISAbits.TRISA1
#define Heater2_adc_LAT                  LATAbits.LATA1
#define Heater2_adc_PORT                 PORTAbits.RA1
#define Heater2_adc_WPU                  WPUAbits.WPUA1
#define Heater2_adc_OD                   ODCONAbits.ODCA1
#define Heater2_adc_ANS                  ANSELAbits.ANSELA1
#define Heater2_adc_SetHigh()            do { LATAbits.LATA1 = 1; } while(0)
#define Heater2_adc_SetLow()             do { LATAbits.LATA1 = 0; } while(0)
#define Heater2_adc_Toggle()             do { LATAbits.LATA1 = ~LATAbits.LATA1; } while(0)
#define Heater2_adc_GetValue()           PORTAbits.RA1
#define Heater2_adc_SetDigitalInput()    do { TRISAbits.TRISA1 = 1; } while(0)
#define Heater2_adc_SetDigitalOutput()   do { TRISAbits.TRISA1 = 0; } while(0)
#define Heater2_adc_SetPullup()          do { WPUAbits.WPUA1 = 1; } while(0)
#define Heater2_adc_ResetPullup()        do { WPUAbits.WPUA1 = 0; } while(0)
#define Heater2_adc_SetPushPull()        do { ODCONAbits.ODCA1 = 0; } while(0)
#define Heater2_adc_SetOpenDrain()       do { ODCONAbits.ODCA1 = 1; } while(0)
#define Heater2_adc_SetAnalogMode()      do { ANSELAbits.ANSELA1 = 1; } while(0)
#define Heater2_adc_SetDigitalMode()     do { ANSELAbits.ANSELA1 = 0; } while(0)

// get/set Hsink_H_adc aliases
#define Hsink_H_adc_TRIS                 TRISAbits.TRISA2
#define Hsink_H_adc_LAT                  LATAbits.LATA2
#define Hsink_H_adc_PORT                 PORTAbits.RA2
#define Hsink_H_adc_WPU                  WPUAbits.WPUA2
#define Hsink_H_adc_OD                   ODCONAbits.ODCA2
#define Hsink_H_adc_ANS                  ANSELAbits.ANSELA2
#define Hsink_H_adc_SetHigh()            do { LATAbits.LATA2 = 1; } while(0)
#define Hsink_H_adc_SetLow()             do { LATAbits.LATA2 = 0; } while(0)
#define Hsink_H_adc_Toggle()             do { LATAbits.LATA2 = ~LATAbits.LATA2; } while(0)
#define Hsink_H_adc_GetValue()           PORTAbits.RA2
#define Hsink_H_adc_SetDigitalInput()    do { TRISAbits.TRISA2 = 1; } while(0)
#define Hsink_H_adc_SetDigitalOutput()   do { TRISAbits.TRISA2 = 0; } while(0)
#define Hsink_H_adc_SetPullup()          do { WPUAbits.WPUA2 = 1; } while(0)
#define Hsink_H_adc_ResetPullup()        do { WPUAbits.WPUA2 = 0; } while(0)
#define Hsink_H_adc_SetPushPull()        do { ODCONAbits.ODCA2 = 0; } while(0)
#define Hsink_H_adc_SetOpenDrain()       do { ODCONAbits.ODCA2 = 1; } while(0)
#define Hsink_H_adc_SetAnalogMode()      do { ANSELAbits.ANSELA2 = 1; } while(0)
#define Hsink_H_adc_SetDigitalMode()     do { ANSELAbits.ANSELA2 = 0; } while(0)

// get/set Hsink_S_adc aliases
#define Hsink_S_adc_TRIS                 TRISAbits.TRISA3
#define Hsink_S_adc_LAT                  LATAbits.LATA3
#define Hsink_S_adc_PORT                 PORTAbits.RA3
#define Hsink_S_adc_WPU                  WPUAbits.WPUA3
#define Hsink_S_adc_OD                   ODCONAbits.ODCA3
#define Hsink_S_adc_ANS                  ANSELAbits.ANSELA3
#define Hsink_S_adc_SetHigh()            do { LATAbits.LATA3 = 1; } while(0)
#define Hsink_S_adc_SetLow()             do { LATAbits.LATA3 = 0; } while(0)
#define Hsink_S_adc_Toggle()             do { LATAbits.LATA3 = ~LATAbits.LATA3; } while(0)
#define Hsink_S_adc_GetValue()           PORTAbits.RA3
#define Hsink_S_adc_SetDigitalInput()    do { TRISAbits.TRISA3 = 1; } while(0)
#define Hsink_S_adc_SetDigitalOutput()   do { TRISAbits.TRISA3 = 0; } while(0)
#define Hsink_S_adc_SetPullup()          do { WPUAbits.WPUA3 = 1; } while(0)
#define Hsink_S_adc_ResetPullup()        do { WPUAbits.WPUA3 = 0; } while(0)
#define Hsink_S_adc_SetPushPull()        do { ODCONAbits.ODCA3 = 0; } while(0)
#define Hsink_S_adc_SetOpenDrain()       do { ODCONAbits.ODCA3 = 1; } while(0)
#define Hsink_S_adc_SetAnalogMode()      do { ANSELAbits.ANSELA3 = 1; } while(0)
#define Hsink_S_adc_SetDigitalMode()     do { ANSELAbits.ANSELA3 = 0; } while(0)

// get/set Spare aliases
#define Spare_TRIS                 TRISAbits.TRISA4
#define Spare_LAT                  LATAbits.LATA4
#define Spare_PORT                 PORTAbits.RA4
#define Spare_WPU                  WPUAbits.WPUA4
#define Spare_OD                   ODCONAbits.ODCA4
#define Spare_ANS                  ANSELAbits.ANSELA4
#define Spare_SetHigh()            do { LATAbits.LATA4 = 1; } while(0)
#define Spare_SetLow()             do { LATAbits.LATA4 = 0; } while(0)
#define Spare_Toggle()             do { LATAbits.LATA4 = ~LATAbits.LATA4; } while(0)
#define Spare_GetValue()           PORTAbits.RA4
#define Spare_SetDigitalInput()    do { TRISAbits.TRISA4 = 1; } while(0)
#define Spare_SetDigitalOutput()   do { TRISAbits.TRISA4 = 0; } while(0)
#define Spare_SetPullup()          do { WPUAbits.WPUA4 = 1; } while(0)
#define Spare_ResetPullup()        do { WPUAbits.WPUA4 = 0; } while(0)
#define Spare_SetPushPull()        do { ODCONAbits.ODCA4 = 0; } while(0)
#define Spare_SetOpenDrain()       do { ODCONAbits.ODCA4 = 1; } while(0)
#define Spare_SetAnalogMode()      do { ANSELAbits.ANSELA4 = 1; } while(0)
#define Spare_SetDigitalMode()     do { ANSELAbits.ANSELA4 = 0; } while(0)

// get/set Steamer_adc aliases
#define Steamer_adc_TRIS                 TRISAbits.TRISA5
#define Steamer_adc_LAT                  LATAbits.LATA5
#define Steamer_adc_PORT                 PORTAbits.RA5
#define Steamer_adc_WPU                  WPUAbits.WPUA5
#define Steamer_adc_OD                   ODCONAbits.ODCA5
#define Steamer_adc_ANS                  ANSELAbits.ANSELA5
#define Steamer_adc_SetHigh()            do { LATAbits.LATA5 = 1; } while(0)
#define Steamer_adc_SetLow()             do { LATAbits.LATA5 = 0; } while(0)
#define Steamer_adc_Toggle()             do { LATAbits.LATA5 = ~LATAbits.LATA5; } while(0)
#define Steamer_adc_GetValue()           PORTAbits.RA5
#define Steamer_adc_SetDigitalInput()    do { TRISAbits.TRISA5 = 1; } while(0)
#define Steamer_adc_SetDigitalOutput()   do { TRISAbits.TRISA5 = 0; } while(0)
#define Steamer_adc_SetPullup()          do { WPUAbits.WPUA5 = 1; } while(0)
#define Steamer_adc_ResetPullup()        do { WPUAbits.WPUA5 = 0; } while(0)
#define Steamer_adc_SetPushPull()        do { ODCONAbits.ODCA5 = 0; } while(0)
#define Steamer_adc_SetOpenDrain()       do { ODCONAbits.ODCA5 = 1; } while(0)
#define Steamer_adc_SetAnalogMode()      do { ANSELAbits.ANSELA5 = 1; } while(0)
#define Steamer_adc_SetDigitalMode()     do { ANSELAbits.ANSELA5 = 0; } while(0)

// get/set Vcap_spare aliases
#define Vcap_spare_TRIS                 TRISAbits.TRISA6
#define Vcap_spare_LAT                  LATAbits.LATA6
#define Vcap_spare_PORT                 PORTAbits.RA6
#define Vcap_spare_WPU                  WPUAbits.WPUA6
#define Vcap_spare_OD                   ODCONAbits.ODCA6
#define Vcap_spare_ANS                  ANSELAbits.ANSELA6
#define Vcap_spare_SetHigh()            do { LATAbits.LATA6 = 1; } while(0)
#define Vcap_spare_SetLow()             do { LATAbits.LATA6 = 0; } while(0)
#define Vcap_spare_Toggle()             do { LATAbits.LATA6 = ~LATAbits.LATA6; } while(0)
#define Vcap_spare_GetValue()           PORTAbits.RA6
#define Vcap_spare_SetDigitalInput()    do { TRISAbits.TRISA6 = 1; } while(0)
#define Vcap_spare_SetDigitalOutput()   do { TRISAbits.TRISA6 = 0; } while(0)
#define Vcap_spare_SetPullup()          do { WPUAbits.WPUA6 = 1; } while(0)
#define Vcap_spare_ResetPullup()        do { WPUAbits.WPUA6 = 0; } while(0)
#define Vcap_spare_SetPushPull()        do { ODCONAbits.ODCA6 = 0; } while(0)
#define Vcap_spare_SetOpenDrain()       do { ODCONAbits.ODCA6 = 1; } while(0)
#define Vcap_spare_SetAnalogMode()      do { ANSELAbits.ANSELA6 = 1; } while(0)
#define Vcap_spare_SetDigitalMode()     do { ANSELAbits.ANSELA6 = 0; } while(0)

// get/set Direct_spare aliases
#define Direct_spare_TRIS                 TRISAbits.TRISA7
#define Direct_spare_LAT                  LATAbits.LATA7
#define Direct_spare_PORT                 PORTAbits.RA7
#define Direct_spare_WPU                  WPUAbits.WPUA7
#define Direct_spare_OD                   ODCONAbits.ODCA7
#define Direct_spare_ANS                  ANSELAbits.ANSELA7
#define Direct_spare_SetHigh()            do { LATAbits.LATA7 = 1; } while(0)
#define Direct_spare_SetLow()             do { LATAbits.LATA7 = 0; } while(0)
#define Direct_spare_Toggle()             do { LATAbits.LATA7 = ~LATAbits.LATA7; } while(0)
#define Direct_spare_GetValue()           PORTAbits.RA7
#define Direct_spare_SetDigitalInput()    do { TRISAbits.TRISA7 = 1; } while(0)
#define Direct_spare_SetDigitalOutput()   do { TRISAbits.TRISA7 = 0; } while(0)
#define Direct_spare_SetPullup()          do { WPUAbits.WPUA7 = 1; } while(0)
#define Direct_spare_ResetPullup()        do { WPUAbits.WPUA7 = 0; } while(0)
#define Direct_spare_SetPushPull()        do { ODCONAbits.ODCA7 = 0; } while(0)
#define Direct_spare_SetOpenDrain()       do { ODCONAbits.ODCA7 = 1; } while(0)
#define Direct_spare_SetAnalogMode()      do { ANSELAbits.ANSELA7 = 1; } while(0)
#define Direct_spare_SetDigitalMode()     do { ANSELAbits.ANSELA7 = 0; } while(0)

// get/set Zero_x aliases
#define Zero_x_TRIS                 TRISBbits.TRISB0
#define Zero_x_LAT                  LATBbits.LATB0
#define Zero_x_PORT                 PORTBbits.RB0
#define Zero_x_WPU                  WPUBbits.WPUB0
#define Zero_x_OD                   ODCONBbits.ODCB0
#define Zero_x_ANS                  ANSELBbits.ANSELB0
#define Zero_x_SetHigh()            do { LATBbits.LATB0 = 1; } while(0)
#define Zero_x_SetLow()             do { LATBbits.LATB0 = 0; } while(0)
#define Zero_x_Toggle()             do { LATBbits.LATB0 = ~LATBbits.LATB0; } while(0)
#define Zero_x_GetValue()           PORTBbits.RB0
#define Zero_x_SetDigitalInput()    do { TRISBbits.TRISB0 = 1; } while(0)
#define Zero_x_SetDigitalOutput()   do { TRISBbits.TRISB0 = 0; } while(0)
#define Zero_x_SetPullup()          do { WPUBbits.WPUB0 = 1; } while(0)
#define Zero_x_ResetPullup()        do { WPUBbits.WPUB0 = 0; } while(0)
#define Zero_x_SetPushPull()        do { ODCONBbits.ODCB0 = 0; } while(0)
#define Zero_x_SetOpenDrain()       do { ODCONBbits.ODCB0 = 1; } while(0)
#define Zero_x_SetAnalogMode()      do { ANSELBbits.ANSELB0 = 1; } while(0)
#define Zero_x_SetDigitalMode()     do { ANSELBbits.ANSELB0 = 0; } while(0)

// get/set Vdect_out_adc aliases
#define Vdect_out_adc_TRIS                 TRISBbits.TRISB1
#define Vdect_out_adc_LAT                  LATBbits.LATB1
#define Vdect_out_adc_PORT                 PORTBbits.RB1
#define Vdect_out_adc_WPU                  WPUBbits.WPUB1
#define Vdect_out_adc_OD                   ODCONBbits.ODCB1
#define Vdect_out_adc_ANS                  ANSELBbits.ANSELB1
#define Vdect_out_adc_SetHigh()            do { LATBbits.LATB1 = 1; } while(0)
#define Vdect_out_adc_SetLow()             do { LATBbits.LATB1 = 0; } while(0)
#define Vdect_out_adc_Toggle()             do { LATBbits.LATB1 = ~LATBbits.LATB1; } while(0)
#define Vdect_out_adc_GetValue()           PORTBbits.RB1
#define Vdect_out_adc_SetDigitalInput()    do { TRISBbits.TRISB1 = 1; } while(0)
#define Vdect_out_adc_SetDigitalOutput()   do { TRISBbits.TRISB1 = 0; } while(0)
#define Vdect_out_adc_SetPullup()          do { WPUBbits.WPUB1 = 1; } while(0)
#define Vdect_out_adc_ResetPullup()        do { WPUBbits.WPUB1 = 0; } while(0)
#define Vdect_out_adc_SetPushPull()        do { ODCONBbits.ODCB1 = 0; } while(0)
#define Vdect_out_adc_SetOpenDrain()       do { ODCONBbits.ODCB1 = 1; } while(0)
#define Vdect_out_adc_SetAnalogMode()      do { ANSELBbits.ANSELB1 = 1; } while(0)
#define Vdect_out_adc_SetDigitalMode()     do { ANSELBbits.ANSELB1 = 0; } while(0)

// get/set Ev1_cmd aliases
#define Ev1_cmd_TRIS                 TRISBbits.TRISB2
#define Ev1_cmd_LAT                  LATBbits.LATB2
#define Ev1_cmd_PORT                 PORTBbits.RB2
#define Ev1_cmd_WPU                  WPUBbits.WPUB2
#define Ev1_cmd_OD                   ODCONBbits.ODCB2
#define Ev1_cmd_ANS                  ANSELBbits.ANSELB2
#define Ev1_cmd_SetHigh()            do { LATBbits.LATB2 = 1; } while(0)
#define Ev1_cmd_SetLow()             do { LATBbits.LATB2 = 0; } while(0)
#define Ev1_cmd_Toggle()             do { LATBbits.LATB2 = ~LATBbits.LATB2; } while(0)
#define Ev1_cmd_GetValue()           PORTBbits.RB2
#define Ev1_cmd_SetDigitalInput()    do { TRISBbits.TRISB2 = 1; } while(0)
#define Ev1_cmd_SetDigitalOutput()   do { TRISBbits.TRISB2 = 0; } while(0)
#define Ev1_cmd_SetPullup()          do { WPUBbits.WPUB2 = 1; } while(0)
#define Ev1_cmd_ResetPullup()        do { WPUBbits.WPUB2 = 0; } while(0)
#define Ev1_cmd_SetPushPull()        do { ODCONBbits.ODCB2 = 0; } while(0)
#define Ev1_cmd_SetOpenDrain()       do { ODCONBbits.ODCB2 = 1; } while(0)
#define Ev1_cmd_SetAnalogMode()      do { ANSELBbits.ANSELB2 = 1; } while(0)
#define Ev1_cmd_SetDigitalMode()     do { ANSELBbits.ANSELB2 = 0; } while(0)

// get/set Ev2_cmd aliases
#define Ev2_cmd_TRIS                 TRISBbits.TRISB3
#define Ev2_cmd_LAT                  LATBbits.LATB3
#define Ev2_cmd_PORT                 PORTBbits.RB3
#define Ev2_cmd_WPU                  WPUBbits.WPUB3
#define Ev2_cmd_OD                   ODCONBbits.ODCB3
#define Ev2_cmd_ANS                  ANSELBbits.ANSELB3
#define Ev2_cmd_SetHigh()            do { LATBbits.LATB3 = 1; } while(0)
#define Ev2_cmd_SetLow()             do { LATBbits.LATB3 = 0; } while(0)
#define Ev2_cmd_Toggle()             do { LATBbits.LATB3 = ~LATBbits.LATB3; } while(0)
#define Ev2_cmd_GetValue()           PORTBbits.RB3
#define Ev2_cmd_SetDigitalInput()    do { TRISBbits.TRISB3 = 1; } while(0)
#define Ev2_cmd_SetDigitalOutput()   do { TRISBbits.TRISB3 = 0; } while(0)
#define Ev2_cmd_SetPullup()          do { WPUBbits.WPUB3 = 1; } while(0)
#define Ev2_cmd_ResetPullup()        do { WPUBbits.WPUB3 = 0; } while(0)
#define Ev2_cmd_SetPushPull()        do { ODCONBbits.ODCB3 = 0; } while(0)
#define Ev2_cmd_SetOpenDrain()       do { ODCONBbits.ODCB3 = 1; } while(0)
#define Ev2_cmd_SetAnalogMode()      do { ANSELBbits.ANSELB3 = 1; } while(0)
#define Ev2_cmd_SetDigitalMode()     do { ANSELBbits.ANSELB3 = 0; } while(0)

// get/set Heater_cmd aliases
#define Heater_cmd_TRIS                 TRISBbits.TRISB4
#define Heater_cmd_LAT                  LATBbits.LATB4
#define Heater_cmd_PORT                 PORTBbits.RB4
#define Heater_cmd_WPU                  WPUBbits.WPUB4
#define Heater_cmd_OD                   ODCONBbits.ODCB4
#define Heater_cmd_ANS                  ANSELBbits.ANSELB4
#define Heater_cmd_SetHigh()            do { LATBbits.LATB4 = 1; } while(0)
#define Heater_cmd_SetLow()             do { LATBbits.LATB4 = 0; } while(0)
#define Heater_cmd_Toggle()             do { LATBbits.LATB4 = ~LATBbits.LATB4; } while(0)
#define Heater_cmd_GetValue()           PORTBbits.RB4
#define Heater_cmd_SetDigitalInput()    do { TRISBbits.TRISB4 = 1; } while(0)
#define Heater_cmd_SetDigitalOutput()   do { TRISBbits.TRISB4 = 0; } while(0)
#define Heater_cmd_SetPullup()          do { WPUBbits.WPUB4 = 1; } while(0)
#define Heater_cmd_ResetPullup()        do { WPUBbits.WPUB4 = 0; } while(0)
#define Heater_cmd_SetPushPull()        do { ODCONBbits.ODCB4 = 0; } while(0)
#define Heater_cmd_SetOpenDrain()       do { ODCONBbits.ODCB4 = 1; } while(0)
#define Heater_cmd_SetAnalogMode()      do { ANSELBbits.ANSELB4 = 1; } while(0)
#define Heater_cmd_SetDigitalMode()     do { ANSELBbits.ANSELB4 = 0; } while(0)

// get/set Steamer_cmd aliases
#define Steamer_cmd_TRIS                 TRISBbits.TRISB5
#define Steamer_cmd_LAT                  LATBbits.LATB5
#define Steamer_cmd_PORT                 PORTBbits.RB5
#define Steamer_cmd_WPU                  WPUBbits.WPUB5
#define Steamer_cmd_OD                   ODCONBbits.ODCB5
#define Steamer_cmd_ANS                  ANSELBbits.ANSELB5
#define Steamer_cmd_SetHigh()            do { LATBbits.LATB5 = 1; } while(0)
#define Steamer_cmd_SetLow()             do { LATBbits.LATB5 = 0; } while(0)
#define Steamer_cmd_Toggle()             do { LATBbits.LATB5 = ~LATBbits.LATB5; } while(0)
#define Steamer_cmd_GetValue()           PORTBbits.RB5
#define Steamer_cmd_SetDigitalInput()    do { TRISBbits.TRISB5 = 1; } while(0)
#define Steamer_cmd_SetDigitalOutput()   do { TRISBbits.TRISB5 = 0; } while(0)
#define Steamer_cmd_SetPullup()          do { WPUBbits.WPUB5 = 1; } while(0)
#define Steamer_cmd_ResetPullup()        do { WPUBbits.WPUB5 = 0; } while(0)
#define Steamer_cmd_SetPushPull()        do { ODCONBbits.ODCB5 = 0; } while(0)
#define Steamer_cmd_SetOpenDrain()       do { ODCONBbits.ODCB5 = 1; } while(0)
#define Steamer_cmd_SetAnalogMode()      do { ANSELBbits.ANSELB5 = 1; } while(0)
#define Steamer_cmd_SetDigitalMode()     do { ANSELBbits.ANSELB5 = 0; } while(0)

// get/set Pgc_spare aliases
#define Pgc_spare_TRIS                 TRISBbits.TRISB6
#define Pgc_spare_LAT                  LATBbits.LATB6
#define Pgc_spare_PORT                 PORTBbits.RB6
#define Pgc_spare_WPU                  WPUBbits.WPUB6
#define Pgc_spare_OD                   ODCONBbits.ODCB6
#define Pgc_spare_ANS                  ANSELBbits.ANSELB6
#define Pgc_spare_SetHigh()            do { LATBbits.LATB6 = 1; } while(0)
#define Pgc_spare_SetLow()             do { LATBbits.LATB6 = 0; } while(0)
#define Pgc_spare_Toggle()             do { LATBbits.LATB6 = ~LATBbits.LATB6; } while(0)
#define Pgc_spare_GetValue()           PORTBbits.RB6
#define Pgc_spare_SetDigitalInput()    do { TRISBbits.TRISB6 = 1; } while(0)
#define Pgc_spare_SetDigitalOutput()   do { TRISBbits.TRISB6 = 0; } while(0)
#define Pgc_spare_SetPullup()          do { WPUBbits.WPUB6 = 1; } while(0)
#define Pgc_spare_ResetPullup()        do { WPUBbits.WPUB6 = 0; } while(0)
#define Pgc_spare_SetPushPull()        do { ODCONBbits.ODCB6 = 0; } while(0)
#define Pgc_spare_SetOpenDrain()       do { ODCONBbits.ODCB6 = 1; } while(0)
#define Pgc_spare_SetAnalogMode()      do { ANSELBbits.ANSELB6 = 1; } while(0)
#define Pgc_spare_SetDigitalMode()     do { ANSELBbits.ANSELB6 = 0; } while(0)

// get/set Pgd_spare aliases
#define Pgd_spare_TRIS                 TRISBbits.TRISB7
#define Pgd_spare_LAT                  LATBbits.LATB7
#define Pgd_spare_PORT                 PORTBbits.RB7
#define Pgd_spare_WPU                  WPUBbits.WPUB7
#define Pgd_spare_OD                   ODCONBbits.ODCB7
#define Pgd_spare_ANS                  ANSELBbits.ANSELB7
#define Pgd_spare_SetHigh()            do { LATBbits.LATB7 = 1; } while(0)
#define Pgd_spare_SetLow()             do { LATBbits.LATB7 = 0; } while(0)
#define Pgd_spare_Toggle()             do { LATBbits.LATB7 = ~LATBbits.LATB7; } while(0)
#define Pgd_spare_GetValue()           PORTBbits.RB7
#define Pgd_spare_SetDigitalInput()    do { TRISBbits.TRISB7 = 1; } while(0)
#define Pgd_spare_SetDigitalOutput()   do { TRISBbits.TRISB7 = 0; } while(0)
#define Pgd_spare_SetPullup()          do { WPUBbits.WPUB7 = 1; } while(0)
#define Pgd_spare_ResetPullup()        do { WPUBbits.WPUB7 = 0; } while(0)
#define Pgd_spare_SetPushPull()        do { ODCONBbits.ODCB7 = 0; } while(0)
#define Pgd_spare_SetOpenDrain()       do { ODCONBbits.ODCB7 = 1; } while(0)
#define Pgd_spare_SetAnalogMode()      do { ANSELBbits.ANSELB7 = 1; } while(0)
#define Pgd_spare_SetDigitalMode()     do { ANSELBbits.ANSELB7 = 0; } while(0)

// get/set Pump_cmd aliases
#define Pump_cmd_TRIS                 TRISCbits.TRISC0
#define Pump_cmd_LAT                  LATCbits.LATC0
#define Pump_cmd_PORT                 PORTCbits.RC0
#define Pump_cmd_WPU                  WPUCbits.WPUC0
#define Pump_cmd_OD                   ODCONCbits.ODCC0
#define Pump_cmd_ANS                  ANSELCbits.ANSELC0
#define Pump_cmd_SetHigh()            do { LATCbits.LATC0 = 1; } while(0)
#define Pump_cmd_SetLow()             do { LATCbits.LATC0 = 0; } while(0)
#define Pump_cmd_Toggle()             do { LATCbits.LATC0 = ~LATCbits.LATC0; } while(0)
#define Pump_cmd_GetValue()           PORTCbits.RC0
#define Pump_cmd_SetDigitalInput()    do { TRISCbits.TRISC0 = 1; } while(0)
#define Pump_cmd_SetDigitalOutput()   do { TRISCbits.TRISC0 = 0; } while(0)
#define Pump_cmd_SetPullup()          do { WPUCbits.WPUC0 = 1; } while(0)
#define Pump_cmd_ResetPullup()        do { WPUCbits.WPUC0 = 0; } while(0)
#define Pump_cmd_SetPushPull()        do { ODCONCbits.ODCC0 = 0; } while(0)
#define Pump_cmd_SetOpenDrain()       do { ODCONCbits.ODCC0 = 1; } while(0)
#define Pump_cmd_SetAnalogMode()      do { ANSELCbits.ANSELC0 = 1; } while(0)
#define Pump_cmd_SetDigitalMode()     do { ANSELCbits.ANSELC0 = 0; } while(0)

// get/set Flux_inp aliases
#define Flux_inp_TRIS                 TRISCbits.TRISC1
#define Flux_inp_LAT                  LATCbits.LATC1
#define Flux_inp_PORT                 PORTCbits.RC1
#define Flux_inp_WPU                  WPUCbits.WPUC1
#define Flux_inp_OD                   ODCONCbits.ODCC1
#define Flux_inp_ANS                  ANSELCbits.ANSELC1
#define Flux_inp_SetHigh()            do { LATCbits.LATC1 = 1; } while(0)
#define Flux_inp_SetLow()             do { LATCbits.LATC1 = 0; } while(0)
#define Flux_inp_Toggle()             do { LATCbits.LATC1 = ~LATCbits.LATC1; } while(0)
#define Flux_inp_GetValue()           PORTCbits.RC1
#define Flux_inp_SetDigitalInput()    do { TRISCbits.TRISC1 = 1; } while(0)
#define Flux_inp_SetDigitalOutput()   do { TRISCbits.TRISC1 = 0; } while(0)
#define Flux_inp_SetPullup()          do { WPUCbits.WPUC1 = 1; } while(0)
#define Flux_inp_ResetPullup()        do { WPUCbits.WPUC1 = 0; } while(0)
#define Flux_inp_SetPushPull()        do { ODCONCbits.ODCC1 = 0; } while(0)
#define Flux_inp_SetOpenDrain()       do { ODCONCbits.ODCC1 = 1; } while(0)
#define Flux_inp_SetAnalogMode()      do { ANSELCbits.ANSELC1 = 1; } while(0)
#define Flux_inp_SetDigitalMode()     do { ANSELCbits.ANSELC1 = 0; } while(0)

// get/set Gnd_cmd aliases
#define Gnd_cmd_TRIS                 TRISCbits.TRISC2
#define Gnd_cmd_LAT                  LATCbits.LATC2
#define Gnd_cmd_PORT                 PORTCbits.RC2
#define Gnd_cmd_WPU                  WPUCbits.WPUC2
#define Gnd_cmd_OD                   ODCONCbits.ODCC2
#define Gnd_cmd_ANS                  ANSELCbits.ANSELC2
#define Gnd_cmd_SetHigh()            do { LATCbits.LATC2 = 1; } while(0)
#define Gnd_cmd_SetLow()             do { LATCbits.LATC2 = 0; } while(0)
#define Gnd_cmd_Toggle()             do { LATCbits.LATC2 = ~LATCbits.LATC2; } while(0)
#define Gnd_cmd_GetValue()           PORTCbits.RC2
#define Gnd_cmd_SetDigitalInput()    do { TRISCbits.TRISC2 = 1; } while(0)
#define Gnd_cmd_SetDigitalOutput()   do { TRISCbits.TRISC2 = 0; } while(0)
#define Gnd_cmd_SetPullup()          do { WPUCbits.WPUC2 = 1; } while(0)
#define Gnd_cmd_ResetPullup()        do { WPUCbits.WPUC2 = 0; } while(0)
#define Gnd_cmd_SetPushPull()        do { ODCONCbits.ODCC2 = 0; } while(0)
#define Gnd_cmd_SetOpenDrain()       do { ODCONCbits.ODCC2 = 1; } while(0)
#define Gnd_cmd_SetAnalogMode()      do { ANSELCbits.ANSELC2 = 1; } while(0)
#define Gnd_cmd_SetDigitalMode()     do { ANSELCbits.ANSELC2 = 0; } while(0)

// get/set Spi_clk aliases
#define Spi_clk_TRIS                 TRISCbits.TRISC3
#define Spi_clk_LAT                  LATCbits.LATC3
#define Spi_clk_PORT                 PORTCbits.RC3
#define Spi_clk_WPU                  WPUCbits.WPUC3
#define Spi_clk_OD                   ODCONCbits.ODCC3
#define Spi_clk_ANS                  ANSELCbits.ANSELC3
#define Spi_clk_SetHigh()            do { LATCbits.LATC3 = 1; } while(0)
#define Spi_clk_SetLow()             do { LATCbits.LATC3 = 0; } while(0)
#define Spi_clk_Toggle()             do { LATCbits.LATC3 = ~LATCbits.LATC3; } while(0)
#define Spi_clk_GetValue()           PORTCbits.RC3
#define Spi_clk_SetDigitalInput()    do { TRISCbits.TRISC3 = 1; } while(0)
#define Spi_clk_SetDigitalOutput()   do { TRISCbits.TRISC3 = 0; } while(0)
#define Spi_clk_SetPullup()          do { WPUCbits.WPUC3 = 1; } while(0)
#define Spi_clk_ResetPullup()        do { WPUCbits.WPUC3 = 0; } while(0)
#define Spi_clk_SetPushPull()        do { ODCONCbits.ODCC3 = 0; } while(0)
#define Spi_clk_SetOpenDrain()       do { ODCONCbits.ODCC3 = 1; } while(0)
#define Spi_clk_SetAnalogMode()      do { ANSELCbits.ANSELC3 = 1; } while(0)
#define Spi_clk_SetDigitalMode()     do { ANSELCbits.ANSELC3 = 0; } while(0)

// get/set Spi_mosi aliases
#define Spi_mosi_TRIS                 TRISCbits.TRISC4
#define Spi_mosi_LAT                  LATCbits.LATC4
#define Spi_mosi_PORT                 PORTCbits.RC4
#define Spi_mosi_WPU                  WPUCbits.WPUC4
#define Spi_mosi_OD                   ODCONCbits.ODCC4
#define Spi_mosi_ANS                  ANSELCbits.ANSELC4
#define Spi_mosi_SetHigh()            do { LATCbits.LATC4 = 1; } while(0)
#define Spi_mosi_SetLow()             do { LATCbits.LATC4 = 0; } while(0)
#define Spi_mosi_Toggle()             do { LATCbits.LATC4 = ~LATCbits.LATC4; } while(0)
#define Spi_mosi_GetValue()           PORTCbits.RC4
#define Spi_mosi_SetDigitalInput()    do { TRISCbits.TRISC4 = 1; } while(0)
#define Spi_mosi_SetDigitalOutput()   do { TRISCbits.TRISC4 = 0; } while(0)
#define Spi_mosi_SetPullup()          do { WPUCbits.WPUC4 = 1; } while(0)
#define Spi_mosi_ResetPullup()        do { WPUCbits.WPUC4 = 0; } while(0)
#define Spi_mosi_SetPushPull()        do { ODCONCbits.ODCC4 = 0; } while(0)
#define Spi_mosi_SetOpenDrain()       do { ODCONCbits.ODCC4 = 1; } while(0)
#define Spi_mosi_SetAnalogMode()      do { ANSELCbits.ANSELC4 = 1; } while(0)
#define Spi_mosi_SetDigitalMode()     do { ANSELCbits.ANSELC4 = 0; } while(0)

// get/set Spi_miso aliases
#define Spi_miso_TRIS                 TRISCbits.TRISC5
#define Spi_miso_LAT                  LATCbits.LATC5
#define Spi_miso_PORT                 PORTCbits.RC5
#define Spi_miso_WPU                  WPUCbits.WPUC5
#define Spi_miso_OD                   ODCONCbits.ODCC5
#define Spi_miso_ANS                  ANSELCbits.ANSELC5
#define Spi_miso_SetHigh()            do { LATCbits.LATC5 = 1; } while(0)
#define Spi_miso_SetLow()             do { LATCbits.LATC5 = 0; } while(0)
#define Spi_miso_Toggle()             do { LATCbits.LATC5 = ~LATCbits.LATC5; } while(0)
#define Spi_miso_GetValue()           PORTCbits.RC5
#define Spi_miso_SetDigitalInput()    do { TRISCbits.TRISC5 = 1; } while(0)
#define Spi_miso_SetDigitalOutput()   do { TRISCbits.TRISC5 = 0; } while(0)
#define Spi_miso_SetPullup()          do { WPUCbits.WPUC5 = 1; } while(0)
#define Spi_miso_ResetPullup()        do { WPUCbits.WPUC5 = 0; } while(0)
#define Spi_miso_SetPushPull()        do { ODCONCbits.ODCC5 = 0; } while(0)
#define Spi_miso_SetOpenDrain()       do { ODCONCbits.ODCC5 = 1; } while(0)
#define Spi_miso_SetAnalogMode()      do { ANSELCbits.ANSELC5 = 1; } while(0)
#define Spi_miso_SetDigitalMode()     do { ANSELCbits.ANSELC5 = 0; } while(0)

// get/set RC6 procedures
#define RC6_SetHigh()            do { LATCbits.LATC6 = 1; } while(0)
#define RC6_SetLow()             do { LATCbits.LATC6 = 0; } while(0)
#define RC6_Toggle()             do { LATCbits.LATC6 = ~LATCbits.LATC6; } while(0)
#define RC6_GetValue()              PORTCbits.RC6
#define RC6_SetDigitalInput()    do { TRISCbits.TRISC6 = 1; } while(0)
#define RC6_SetDigitalOutput()   do { TRISCbits.TRISC6 = 0; } while(0)
#define RC6_SetPullup()             do { WPUCbits.WPUC6 = 1; } while(0)
#define RC6_ResetPullup()           do { WPUCbits.WPUC6 = 0; } while(0)
#define RC6_SetAnalogMode()         do { ANSELCbits.ANSELC6 = 1; } while(0)
#define RC6_SetDigitalMode()        do { ANSELCbits.ANSELC6 = 0; } while(0)

// get/set RC7 procedures
#define RC7_SetHigh()            do { LATCbits.LATC7 = 1; } while(0)
#define RC7_SetLow()             do { LATCbits.LATC7 = 0; } while(0)
#define RC7_Toggle()             do { LATCbits.LATC7 = ~LATCbits.LATC7; } while(0)
#define RC7_GetValue()              PORTCbits.RC7
#define RC7_SetDigitalInput()    do { TRISCbits.TRISC7 = 1; } while(0)
#define RC7_SetDigitalOutput()   do { TRISCbits.TRISC7 = 0; } while(0)
#define RC7_SetPullup()             do { WPUCbits.WPUC7 = 1; } while(0)
#define RC7_ResetPullup()           do { WPUCbits.WPUC7 = 0; } while(0)
#define RC7_SetAnalogMode()         do { ANSELCbits.ANSELC7 = 1; } while(0)
#define RC7_SetDigitalMode()        do { ANSELCbits.ANSELC7 = 0; } while(0)

/**
   @Param
    none
   @Returns
    none
   @Description
    GPIO and peripheral I/O initialization
   @Example
    PIN_MANAGER_Initialize();
 */
void PIN_MANAGER_Initialize (void);

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handling routine
 * @Example
    PIN_MANAGER_IOC();
 */
void PIN_MANAGER_IOC(void);



#endif // PIN_MANAGER_H
/**
 End of File
*/