/*
 * Funzione di inizializzazione di tutte le funzione coinvolte nel funzionamento
 * della macchina. Usata per ripartenze da stand-by
 */


#include "machine_ini.h"
#include "system_power_ranking.h"
#include "triac_mng.h"
#include "system_tic.h"
#include "led_cfg.h"
#include "eeprom_mng.h"
#include "machine_status.h"
#include "thermoblock_mng.h"
#include "flowmeter_mng.h"
#include "pump_mng.h"
#include "mls_manager.h"
#include "visual_mng.h"
#include "communication.h"
#include "auto_off_fnct.h"
#include "steamer_mng.h"
#include "beverage_preselection.h"
#include "CLEAN_led_mng.h"
#include "clean_fnct.h"
#include "Descale_fnct.h"
#include "click_clack_sound_mng.h"
#include "fnct_steamer_heat_up.h"
#include "steamer_sustainer.h"
#include "ui_control_mng.h"
#include "emptying_fluid_fnct.h"
#include "menu_fnct.h"
#include "freeze_heaters_fnct.h"
#include "coffee_fnct.h"
#include "milk_fnct_V2.h"

void machine_ini ()
{
    UI_control_ini();
    SYS_POW_RANK_init();
    TRIAC_mng_ini();
    SYSTEM_TIC_ini();
    LED_ini();
    MACHINE_OP_ini();
    THRMBLK_ini();
    THRMBLK_keep_rtu_rst();
    STEAMER_ini();
    STEAMER_to_rtu_ini();
    FLOWMETER_ini();
    PUMP_ini();
    MLS_ini();
    VISUAL_ini();
    InitComm();
    ONOFF_ini();
    EMPTYING_FLUID_ini();
    COMBOKEY_ini();
    PRESELECTION_beverage_ini();
    CLEAN_led_ini();
    DESCALE_ini();
    CLICK_CLACK_SOUND_ini();
    STAMER_sustainer_ini();
    MILK_fnct_ini();
    COFFEE_function_ini();
    FREEZE_heater_fnct_ini();
    CLEAN_ini();
}

void FUNCTIONS_reset (void)
{
    COFFEE_function_ini();
    MILK_fnct_ini();
    DESCALE_ini();
    EMPTYING_FLUID_ini();
    FREEZE_heater_fnct_ini();
    THRMBLK_keep_rtu_rst();
}
