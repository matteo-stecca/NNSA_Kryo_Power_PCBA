
#include<xc.h>
#include "ui_control_mng.h"

#define UI_CMD_PORT RC2

#define UI_POWER_ON     1
#define UI_POWER_OFF    0

uint8_t ui_set_power_status;

/*
 * Definisce lo statao iniziale per l'alimentazione all'interfaccia utente
 */
void UI_control_ini(void)
{
    ui_set_power_status = UI_POWER_ON;
}

/*
 * Da mettere nel giro di main, gestisce l'alimentazione per la scheda UI
 */
void UI_control_run(void)
{
    if (ui_set_power_status == UI_POWER_ON) 
        UI_CMD_PORT = UI_POWER_ON;
    else
        UI_CMD_PORT = UI_POWER_OFF;
}

/*
 * Collettore per le richieste di accensione e spegnimento della interfaccia
 * utente
 */
void UI_control_set (uint8_t command)
{
    if      (command == UI_RQ_POWER_ON)  ui_set_power_status = UI_POWER_ON;
    else if (command == UI_RQ_POWER_OFF) ui_set_power_status = UI_POWER_OFF;
    else                                 ui_set_power_status = UI_POWER_ON;
}

/*
 * Ritorna lo stato attuale di alimentazione della interfacci utente
 */
uint8_t UI_control_get_sts(void)
{
    if (ui_set_power_status == UI_POWER_ON) 
        return (UI_IS_ON);
    else if (ui_set_power_status == UI_POWER_OFF)
        return (UI_IS_OFF);
}