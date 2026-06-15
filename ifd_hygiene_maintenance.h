/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File: IFD_hygiene_maintenance_run
 * Author: Matteo Stecca
 * Comments: no comment
 * Revision history: 01
 */

#include <stdint.h>

/**
 * void START_hygiene_maintenance ()
 * This function kicks the timer in. No effect after first time called.
 *
 */
void START_hygiene_maintenance ();

/**
 * void CLEAR_hygiene_maintenance ()
 * Clear and reset timer. Start from beginning
 *
 */
void CLEAR_hygiene_maintenance ();

/**
 * uint8_t GET_hygiene_maintenance_sts()
 * return status of Hygiene maintenance fnct.
 * if return 1 = IFD block. Dismantle.
 * if retunr 0 = IFD free to run
 */
uint8_t GET_hygiene_maintenance_sts();

typedef enum
{
    IFD_HYGIENE_GO = 0,
    IFD_HYGIENE_NOGO,
    
    IFD_HYGIENE_LAST,
}e_hyg_sts;

/**
 * void FORCE_hygiene_maintenance()
 * Request of sudden stop ifd for maintenance
 * 
 */
void FORCE_hygiene_maintenance();


/**
 * void IFD_hygiene_maintenance_run()
 * Core function. To be put on the main loop
 *
 */
void IFD_hygiene_maintenance_run();


/*
 * uint8_t MANTENANCE_msg_get_phase()
 * @return : stato avanzamento funzione
 * 
 */
uint8_t MANTENANCE_msg_get_phase();
typedef enum
{
    MANTENANCE_MSG_NOT_COMPLETE = 0,
    MANTENANCE_MSG_COMPLETE,
    MANTENANCE_MSG_LAST,
}e_maintenance_msg_get;


/*
 * void INCREASE_hygiene_counter ()
 * incrementa il contatore delle bevande IFD erogatate sequenzialmente
 * (quindi senza sconnettere la caraffa dalla macchina)
 * 
 */
void INCREASE_hygiene_counter ();

#define MAX_IFD_IN_A_ROW 5 
#define IFD_RST_BLOCK_TIMER_LOAD 50//300 //600  //max 65535 base timer 100ms

/*
 * void MAINTENANCE_msg_run();
 * esegue la visualizzazione del messaggio "eseguire pulizia caraffa"
 * 
 */
void MAINTENANCE_msg_run();
