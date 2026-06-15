/**
  Generated Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This is the main file generated using MPLAB® Code Configurator

  Description:
    This header file provides implementations for driver APIs for all modules selected in the GUI.
    Generation Information :
        Product Revision  :  MPLAB® Code Configurator - v2.25.2
        Device            :  PIC16F1938
        Driver Version    :  2.00
    The generated drivers are tested against the following:
        Compiler          :  XC8 v1.34
        MPLAB             :  MPLAB X v2.35 or v3.00
 */

/*
Copyright (c) 2013 - 2015 released Microchip Technology Inc.  All rights reserved.

Microchip licenses to you the right to use, modify, copy and distribute
Software only when embedded on a Microchip microcontroller or digital signal
controller that is integrated into your product or third party product
(pursuant to the sublicense terms in the accompanying license agreement).

You should refer to the license agreement accompanying this Software for
additional information regarding your rights and obligations.

SOFTWARE AND DOCUMENTATION ARE PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND,
EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF
MERCHANTABILITY, TITLE, NON-INFRINGEMENT AND FITNESS FOR A PARTICULAR PURPOSE.
IN NO EVENT SHALL MICROCHIP OR ITS LICENSORS BE LIABLE OR OBLIGATED UNDER
CONTRACT, NEGLIGENCE, STRICT LIABILITY, CONTRIBUTION, BREACH OF WARRANTY, OR
OTHER LEGAL EQUITABLE THEORY ANY DIRECT OR INDIRECT DAMAGES OR EXPENSES
INCLUDING BUT NOT LIMITED TO ANY INCIDENTAL, SPECIAL, INDIRECT, PUNITIVE OR
CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF PROCUREMENT OF
SUBSTITUTE GOODS, TECHNOLOGY, SERVICES, OR ANY CLAIMS BY THIRD PARTIES
(INCLUDING BUT NOT LIMITED TO ANY DEFENSE THEREOF), OR OTHER SIMILAR COSTS.
 */


#include "mcc_generated_files/mcc.h"
#include "mcc_generated_files/adcc.h"
#include "mls_manager.h"
#include "system_tic.h"
#include "Input_filtering.h"
#include "led_cfg.h"
#include "triac_mng.h"
#include "machine_status.h"
#include "flowmeter_mng.h"
#include "pump_mng.h"
#include "communication.h"
#include "eeprom_mng.h"
#include "system_power_ranking.h"
#include "mls_manager.h"
#include "visual_mng.h"
#include "auto_off_fnct.h"
#include "zombie_mode.h"
#include "machine_ini.h"
#include "beverage_preselection.h"
#include "click_clack_sound_mng.h"
#include "ui_control_mng.h"
#include "DEMO_mode.h"
#include "model_config.h"
#include "ALARM_mng.h"
#include "freeze_heaters_fnct.h"
#include "coffee_fnct.h"
#include "CLEAN_led_mng.h"
#include "triac_timer.h"
#include "ifd_hygiene_maintenance.h"
/*
                         Main application
 */
void main(void)
{
    // initialize the device
    SYSTEM_Initialize();

    // When using interrupts, you need to set the Global and Peripheral Interrupt Enable bits
    // Use the following macros to:

    DATAEE_ini();
    machine_ini();
    
    // Enable high priority global interrupts
    INTERRUPT_GlobalInterruptHighEnable();

    // Enable low priority global interrupts.
    INTERRUPT_GlobalInterruptLowEnable();

    INTERRUPT_PeripheralInterruptEnable();
    
    while (1)
    {
        //Durata loop di main max 1ms - Fosc 32Mhz - 1:1
        CLRWDT();

        UI_control_run();               
        DATAEE_run();                   
        SYSTEM_TIC_run();               
        SYS_POW_RANK_run();             
        ADC_run();                      
        EUSART_run();                   
        TRIAC_mng();                    
        PUMP_run();                     
        FLOWMETER_run();                
        MLS_run();                      
        ProcessDisplayMessages(); 
        ZombieModeTask();
        input_filtering();        
        PRESELECTION_beverage_run();   
        ALARM_mng_run();                
        MODEL_CFG_run();                
                
       //blocco FW 20lt - poi la macchina si blocca.
        #ifdef DEMO_MODE_YES
            DEMO_MODE_run(); 

            if(DEMO_MODE_get_status() != DEMO_MODE_EXPIRED)
            {
                if (GET_system_init_done() == 1)
                    MACHINE_OP_run(); //< the core        
            }
            else
            {
                DEMO_MODE_vis_block();
            }            
        #else
            if (GET_system_init_done() == 1)
                MACHINE_OP_run(); //< the core        
        #endif
        
        FREEZE_heater_fnct_run();
        LED_run();                  
        ONOFF_mng();                
        CLICK_CLACK_SOUND_run();    
        COFFEE_top_up_run();        
        IFD_hygiene_maintenance_run();
    }
}
/**
 End of File
 * 
 * 
 */