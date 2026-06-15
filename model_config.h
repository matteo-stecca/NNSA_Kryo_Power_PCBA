/**
 * @file model_config.h
 * @brief header file for model_config.c
 * @author Matteo Stecca
 * Created on May 28th 2014
 */

#include <stdint.h>

///Machine market locator : particular sw set up based on the target market
//modello macchina
#define INT_mod                                                                                                                                                  

#undef JPN_mod                                                                                               
#undef MEX_mod               
#undef TWN_mod                                                  
#undef AU_mod
#undef BRZ_220V_mod             
#undef BRZ_mod                   
#undef USA_mod       
#undef CHINA_mod   


#ifdef          INT_mod
#warning SELEZIONATO MODELLO INT!
#elif defined 	JPN_mod
#warning SELEZIONATO MODELLO JPN!
#elif defined	BRZ_mod
#warning SELEZIONATO MODELLO BRZ!
#elif defined	USA_mod
#warning SELEZIONATO MODELLO USA!
#elif defined	BRZ_220V_mod
#warning SELEZIONATO MODELLO BRZ_220V!
#elif defined	TWN_mod
#warning SELEZIONATO MODELLO TWN 110V!  
#elif defined	CHINA_mod
#warning SELEZIONATO MODELLO CINA_230V!  
#elif defined	MEX_mod
#warning SELEZIONATO MODELLO MESSICO 127V!
#endif


//configura le variabili della macchina in base al tipo di sistema
void MODEL_CFG_run();

typedef struct
{
    uint16_t thrblk_heatup_cold_sp;
    uint16_t thrblk_heatup_warm_sp;
    uint16_t thrblk_rtu_sp;
    uint16_t thrblk_short_disp_sp;
    uint16_t thrblk_norm_disp_sp; 
    uint16_t thrblk_long_disp_sp;
    uint16_t thrblk_disp_sp_trim;
    uint16_t thrblk_disp_sp_trim_60Hz;
    uint16_t thrblk_boost_short;
    uint16_t thrblk_boost_normal;
    uint16_t thrblk_boost_long;
    uint16_t thrblk_bst_1st_long_cold;
    uint16_t thrblk_bst_1st_cold;
    uint16_t thrblk_sustain_40pulses_esp;
    uint16_t thrblk_sustain_40pulses_shrt;
    
}t_s_model_cfg;

extern t_s_model_cfg model_cfg;

///------------------------ INTERNATIONAL MARKET SET UP ---------------------------

#ifdef	INT_mod // SENSO NN OK - PUOI RILASCIARE
    
    #define HIDE_PCB_NTC
    //#undef RINSE_&_CLEAN
    #define RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES
    
    //Voce di selezione attivazione funzionalità blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           5 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     1

    #define SW_REV_DAY              3
    #define SW_REV_MONTH            11
    #define SW_REV_YEAR             23

    #define H2O_HARDNESS_IDX_def    4
    #define PUMP_MAX_WATER_PULSES   360 //340
    
    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400

    #define COFFEE_WATER_TRIM_PULSE 130 //110

    #define SMALLCOF_WAT_DEF        78//70
    #define LARGECOF_WAT_DEF        262 //275//280//240
    #define ESPRESSO_WAT_DEF        106 //112//100

    #define LONG_COF_MAX_PULSES     352 //370

    #define CAPPUCCINO_WAT_DEF      112//110
    
//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_92C //TEMP_105C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_92C //TEMP_105C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_92C //TEMP_98C //TEMP_102C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_92C //TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_92C //TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_92C //TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_92C //TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C 
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C 
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C //TEMP_89C//TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C //TEMP_89C//TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_89C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_89C 

    //attenzione! la caldaia nominalmente in full power da 4°C/s, per 3s max di durata del boost, 
    //valori superio a 106°C non hanno molto senso

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_92C //TEMP_105C //TEMP_110C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_92C //TEMP_105C //TEMP_110C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_92C //TEMP_98C 
    
    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_92C //TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_92C //TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_92C //TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_92C //TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_92C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_92C //TEMP_105C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_92C //TEMP_105C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_92C //TEMP_98C //TEMP_90C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_92C //TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_92C //TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_92C //TEMP_98C //TEMP_103C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_92C //TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_94C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_92C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_89C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_89C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C //TEMP_90C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_97C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C //TEMP_98C //TEMP_103C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C //TEMP_110C

//--- PASTE --------------------------------------------------------------------

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60

    #define IFD_PRIMING_ON_PULSES_60HZ      6
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2//3
    #define IFD_DISP_OFF_PULSES_50HZ        25

    #define IFD_DISP_ON_PULSES_60HZ         4
    #define IFD_DISP_OFF_PULSES_60HZ        30

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    #define NOMINAL_SUPPLY_VOLTAGE          VOLT_230
    #define COFFEE_HEATER_OHM_VALUE         38

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ CINA 230V MARKET SET UP -------------------------------------

#elif defined CHINA_mod //COME INT, PUOI RILASCIARE

    #define HIDE_PCB_NTC
    #undef RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES
    
    //Voce di selezione attivazione funzionalità blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           2 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     1

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    0
    #define PUMP_MAX_WATER_PULSES   360 //340
    
    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400

    #define COFFEE_WATER_TRIM_PULSE 130 //110

    #define SMALLCOF_WAT_DEF        78//70
    #define LARGECOF_WAT_DEF        262 //275//280//240
    #define ESPRESSO_WAT_DEF        106 //112//100

    #define LONG_COF_MAX_PULSES     352 //370

    #define CAPPUCCINO_WAT_DEF      112//110
    
//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_105C //TEMP_110C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_105C //TEMP_110C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_98C //TEMP_102C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C //TEMP_97C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C //TEMP_96C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C //TEMP_96C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_89C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_89C 

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_105C //TEMP_110C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_105C //TEMP_110C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_98C 

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_92C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_105C //TEMP_102C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_105C //TEMP_102C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_98C //TEMP_90C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_94C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_92C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_89C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_89C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C //TEMP_90C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C //TEMP_98C //TEMP_103C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C //TEMP_110C

//--- PASTE --------------------------------------------------------------------

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60

    #define IFD_PRIMING_ON_PULSES_60HZ      6
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2//3
    #define IFD_DISP_OFF_PULSES_50HZ        25

    #define IFD_DISP_ON_PULSES_60HZ         4
    #define IFD_DISP_OFF_PULSES_60HZ        30

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    #define NOMINAL_SUPPLY_VOLTAGE          VOLT_230
    #define COFFEE_HEATER_OHM_VALUE         38

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ BRASILE 220V MARKET SET UP -------------------------------------

#elif defined BRZ_220V_mod // SENSO NN OK - PUOI RILASCIARE

    #define HIDE_PCB_NTC
    #undef RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES
    
    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           2 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     4

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    0
    #define PUMP_MAX_WATER_PULSES   360

    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400

    #define COFFEE_WATER_TRIM_PULSE 130

    #define SMALLCOF_WAT_DEF        78//70
    #define LARGECOF_WAT_DEF        262 //275//280//240
    #define ESPRESSO_WAT_DEF        106 //112//100

    #define LONG_COF_MAX_PULSES     352 //370
    #define CAPPUCCINO_WAT_DEF      106 //112//110    

    //gestione extra potenza al termine della fase di heat up per primo caffè    
    #define COFFEE_BOOST_ENABLE

//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_110C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_110C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_98C //TEMP_102C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C //TEMP_97C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C //TEMP_96C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C //TEMP_96C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_92C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_89C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_89C 

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_110C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_110C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_98C

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_92C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_89C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_89C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_110C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_110C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_98C //TEMP_90C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_94C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_92C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_89C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_89C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C //TEMP_90C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C //TEMP_98C //TEMP_103C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C //TEMP_110C

//--- PASTE --------------------------------------------------------------------

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60
    
    #define IFD_PRIMING_ON_PULSES_60HZ      6
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2
    #define IFD_DISP_OFF_PULSES_50HZ        25
    
    #define IFD_DISP_ON_PULSES_60HZ         2
    #define IFD_DISP_OFF_PULSES_60HZ        25//28

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello Brasile 220V sono 220V (310 è il valore di picco)
    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    #define NOMINAL_SUPPLY_VOLTAGE          VOLT_220
    #define COFFEE_HEATER_OHM_VALUE         38

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ BRASILE127V MARKET SET UP ---------------------------

#elif defined BRZ_mod // SENSO NN OK - PUOI RILASCIARE

    #undef HIDE_PCB_NTC
    #undef RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES

    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           2 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     5

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    0
    #define PUMP_MAX_WATER_PULSES   340

    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400

    #define SMALLCOF_WAT_DEF        78//70
    #define LARGECOF_WAT_DEF        262 //275//280//240
    #define ESPRESSO_WAT_DEF        106 //112//100

    #define LONG_COF_MAX_PULSES     352 //370
    #define CAPPUCCINO_WAT_DEF      106 //103

    #define COFFEE_WATER_TRIM_PULSE 130

    //gestione extra potenza al termine della fase di heat up per primo caffè    
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_92C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_92C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_105C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_105C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C //TEMP_97C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C //TEMP_96C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C //TEMP_96C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_92C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_92C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_105C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_105C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C


//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_105C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_105C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_94C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_96C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_94C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_94C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60
    
    #define IFD_PRIMING_ON_PULSES_60HZ      6
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2
    #define IFD_DISP_OFF_PULSES_50HZ        25
    
    #define IFD_DISP_ON_PULSES_60HZ         2
    #define IFD_DISP_OFF_PULSES_60HZ        25 //28 //30

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello Brasile 127V sono 127V (179 è il valore di picco)
    #define NOMINAL_SUPPLY_VOLTAGE  VOLT_127
    #define COFFEE_HEATER_OHM_VALUE 12

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ MESSICO MARKET SET UP ---------------------------

#elif defined MEX_mod

    #undef HIDE_PCB_NTC    
    #define RINSE_&_CLEAN   
    
    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    //#define DEMO_MODE_YES
    #undef DEMO_MODE_YES

    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON
    //#undef DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           0 // MAX 25
    #define PUBLIC_SW_REL           0 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     6

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    4
    #define PUMP_MAX_WATER_PULSES   360 //340

    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400
    
    #define COFFEE_WATER_TRIM_PULSE 110

    //modifiche Arcangelo 19/03/2019
    #define SMALLCOF_WAT_DEF        70
    #define LARGECOF_WAT_DEF        254
    #define ESPRESSO_WAT_DEF        103

    #define LONG_COF_MAX_PULSES     340
    #define CAPPUCCINO_WAT_DEF      103

//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_93C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_93C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_96C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_106C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_96C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_96C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_93C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_93C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_96C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_94C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_94C 

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_104C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_96C 
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_99C 

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_96C

    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_93C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_93C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_96C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_106C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_96C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_96C
    
    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_93C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_93C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_96C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_96C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_94C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_94C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_96C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_96C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_96C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_96C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_96C
    
    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C


//--- PASTE --------------------------------------------------------------------

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60

    #define IFD_PRIMING_ON_PULSES_60HZ      6
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2 //3
    #define IFD_DISP_OFF_PULSES_50HZ        25 //25

    #define IFD_DISP_ON_PULSES_60HZ         2 //4
    #define IFD_DISP_OFF_PULSES_60HZ        25 //30

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello Brasile 127V sono 127V (179 è il valore di picco)
    #define NOMINAL_SUPPLY_VOLTAGE  VOLT_127 //179
    #define COFFEE_HEATER_OHM_VALUE 10

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ USA 120V MARKET SET UP ---------------------------

#elif defined USA_mod // IN ATTESA DI ALTITUDE TEST

    #undef HIDE_PCB_NTC    
    #define RINSE_&_CLEAN   
    
    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES

    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           3 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     6

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    4
    #define PUMP_MAX_WATER_PULSES   360 //340

    #define IFD_MAX_PRG_TIME        600//700//550
    #define IFD_MAX_PRG_TIME_SHORT  600//700//400
    
    #define COFFEE_WATER_TRIM_PULSE 110

    //modifiche Arcangelo 19/03/2019
    #define SMALLCOF_WAT_DEF        70
    #define LARGECOF_WAT_DEF        250
    #define ESPRESSO_WAT_DEF        103

    #define LONG_COF_MAX_PULSES     340

    #define CAPPUCCINO_WAT_DEF      103

//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_106C //TEMP_102C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_106C //TEMP_102C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_94C//TEMP_92C

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_106C //TEMP_102C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_106C //TEMP_102C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_99C

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C


//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_106C //TEMP_102C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_106C //TEMP_102C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_99C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_90C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_96C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_94C //TEMP_95C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_94C //TEMP_92C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_94C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_94C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C

//--- PASTE --------------------------------------------------------------------

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60

    #define IFD_PRIMING_ON_PULSES_60HZ      8
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2//3
    #define IFD_DISP_OFF_PULSES_50HZ        25

    #define IFD_DISP_ON_PULSES_60HZ         2
    #define IFD_DISP_OFF_PULSES_60HZ        28

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello USA sono 120V (169 è il valore di picco)
    #define NOMINAL_SUPPLY_VOLTAGE  VOLT_120 //169
    #define COFFEE_HEATER_OHM_VALUE 10

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ JAPPAN MARKET SET UP --------------------------

#elif defined JPN_mod // SENSO NN OK - PUOI RILASCIARE

    #undef HIDE_PCB_NTC
    #undef RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES    

    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           2 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     3

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    0
    #define PUMP_MAX_WATER_PULSES   350 //370
    
    #define IFD_MAX_PRG_TIME        600
    #define IFD_MAX_PRG_TIME_SHORT  600

    #define COFFEE_WATER_TRIM_PULSE 130 //85

    //modifiche Arcangelo 19/03/2019
    #define SMALLCOF_WAT_DEF        73
    #define LARGECOF_WAT_DEF        260 //240
    #define ESPRESSO_WAT_DEF        105

    #define CAPPUCCINO_WAT_DEF      105
    #define LONG_COF_MAX_PULSES     340 //368

    //gestione extra potenza al termine della fase di heat up per primo caffè    
    #define COFFEE_BOOST_ENABLE

//--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_95C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_92C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_102C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_102C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_90C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C //TEMP_97C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C //TEMP_96C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C //TEMP_96C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_95C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_92C 

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_102C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_102C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_100C 

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_95C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_92C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_102C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_102C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_90C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_94C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_96C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_95C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_92C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C //TEMP_90C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C //TEMP_98C //TEMP_103C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C //TEMP_110C

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60
    
    #define IFD_PRIMING_ON_PULSES_60HZ      8
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2
    #define IFD_DISP_OFF_PULSES_50HZ        25
    
    #define IFD_DISP_ON_PULSES_60HZ         2
    #define IFD_DISP_OFF_PULSES_60HZ        25

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello Jpn sono 100V (141 è il valore di picco)
    #define NOMINAL_SUPPLY_VOLTAGE  VOLT_100 

    #define COFFEE_HEATER_OHM_VALUE 8

    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

///------------------------ TAIWAN MARKET SET UP --------------------------
#elif defined TWN_mod

    #undef HIDE_PCB_NTC
    #undef RINSE_&_CLEAN

    /*ATTENZIONE! verificare se è neccessario il modo demo 20lt*/
    #undef DEMO_MODE_YES   

    //Attivazione - disattivazione modo funzionamento blocco decalcifica
    #define DESCALE_BLOCK_MODE_ON

    #define PUBLIC_SW_VER           1 // MAX 25
    #define PUBLIC_SW_REL           2 // MAX 5
    #define BUILD_STEP              0 // MAX 255

    #define MACHINE_FAMILY_CODE     96
    #define MACHINE_SET_UP_CODE     6

    #define SW_REV_DAY              19
    #define SW_REV_MONTH            5
    #define SW_REV_YEAR             22

    #define H2O_HARDNESS_IDX_def    0
    #define PUMP_MAX_WATER_PULSES   360

    #define IFD_MAX_PRG_TIME        600
    #define IFD_MAX_PRG_TIME_SHORT  600

    #define COFFEE_WATER_TRIM_PULSE 130 //110

    #define SMALLCOF_WAT_DEF        70
    #define LARGECOF_WAT_DEF        260 //240
    #define ESPRESSO_WAT_DEF        103

    #define CAPPUCCINO_WAT_DEF      103
    #define LONG_COF_MAX_PULSES     340

    
 //--- COPY ---------------------------------------------------------------------
    //gestione extra potenza al termine della fase di heat up per primo caffè
    #define COFFEE_BOOST_ENABLE

    //Definizione dei set point caffè in base alla classe di potenza del sistema
    #define SYS_LP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_LP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_LP_THRBLK_RTU_SP            TEMP_94C 
    
    #define SYS_LP_THRBLK_SHRT_DISP_SP      TEMP_90C //TEMP_92C //TEMP_90C 
    #define SYS_LP_THRBLK_NORM_DISP_SP      TEMP_90C //TEMP_92C //TEMP_90C 
    #define SYS_LP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_LP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_LP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_LP_THRBLK_BOOST_SHRT_SP     TEMP_104C //TEMP_104C //TEMP_102C
    #define SYS_LP_THRBLK_BOOST_NORM_SP     TEMP_104C //TEMP_104C //TEMP_102C
    #define SYS_LP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_90C

    #define SYS_LP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_LP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C

    //kick for the first coffee starting from cold condition
    #define SYS_LP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_LP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_NP_THRBLK_HEATUP_COLD_SP    TEMP_94C //TEMP_97C
    #define SYS_NP_THRBLK_HEATUP_WARM_SP    TEMP_90C //TEMP_96C
    #define SYS_NP_THRBLK_RTU_SP            TEMP_94C //TEMP_96C
    
    #define SYS_NP_THRBLK_SHRT_DISP_SP      TEMP_90C //TEMP_94C //TEMP_90C
    #define SYS_NP_THRBLK_NORM_DISP_SP      TEMP_90C //TEMP_94C //TEMP_90C
    #define SYS_NP_THRBLK_LONG_DISP_SP      TEMP_96C 

    #define SYS_NP_THRBLK_DISP_TRIM_SP      TEMP_94C 
    #define SYS_NP_THRBLK_DISP_TRIM_60_SP   TEMP_94C 

    #define SYS_NP_THRBLK_BOOST_SHRT_SP     TEMP_104C //TEMP_105C //TEMP_106C //TEMP_102C
    #define SYS_NP_THRBLK_BOOST_NORM_SP     TEMP_104C //TEMP_105C //TEMP_106C //TEMP_102C
    #define SYS_NP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_100C 

    #define SYS_NP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_NP_THRBLK_SUSTAIN_SP_ESP    TEMP_100C
    
    //kick for the first coffee starting from cold condition
    #define SYS_NP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_NP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_HP_THRBLK_HEATUP_COLD_SP    TEMP_94C
    #define SYS_HP_THRBLK_HEATUP_WARM_SP    TEMP_90C
    #define SYS_HP_THRBLK_RTU_SP            TEMP_94C
    
    #define SYS_HP_THRBLK_SHRT_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_NORM_DISP_SP      TEMP_90C
    #define SYS_HP_THRBLK_LONG_DISP_SP      TEMP_96C

    #define SYS_HP_THRBLK_DISP_TRIM_SP      TEMP_94C
    #define SYS_HP_THRBLK_DISP_TRIM_60_SP   TEMP_94C

    #define SYS_HP_THRBLK_BOOST_SHRT_SP     TEMP_104C
    #define SYS_HP_THRBLK_BOOST_NORM_SP     TEMP_104C
    #define SYS_HP_THRBLK_BOOST_LONG_SP     TEMP_99C //TEMP_90C

    #define SYS_HP_THRBLK_SUSTAIN_SP_SHRT   TEMP_100C    
    #define SYS_HP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_HP_THRBLK_BST_1ST_LONG_SP   TEMP_98C //TEMP_103C
    #define SYS_HP_THRBLK_BST_1ST_SP        TEMP_110C

//------------------------------------------------------------------------------

    #define SYS_VHP_THRBLK_HEATUP_COLD_SP   TEMP_90C
    #define SYS_VHP_THRBLK_HEATUP_WARM_SP   TEMP_90C
    #define SYS_VHP_THRBLK_RTU_SP           TEMP_94C
    
    #define SYS_VHP_THRBLK_SHRT_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_NORM_DISP_SP     TEMP_90C
    #define SYS_VHP_THRBLK_LONG_DISP_SP     TEMP_96C

    #define SYS_VHP_THRBLK_DISP_TRIM_SP     TEMP_94C
    #define SYS_VHP_THRBLK_DISP_TRIM_60_SP  TEMP_94C

    #define SYS_VHP_THRBLK_BOOST_SHRT_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_NORM_SP    TEMP_94C //TEMP_100C
    #define SYS_VHP_THRBLK_BOOST_LONG_SP    TEMP_94C //TEMP_90C

    #define SYS_VHP_THRBLK_SUSTAIN_SP_SHRT   TEMP_97C    
    #define SYS_VHP_THRBLK_SUSTAIN_SP_ESP    TEMP_97C

    //kick for the first coffee starting from cold condition
    #define SYS_VHP_THRBLK_BST_1ST_LONG_SP   TEMP_94C //TEMP_98C //TEMP_103C
    #define SYS_VHP_THRBLK_BST_1ST_SP        TEMP_94C //TEMP_110C

    //Definizione duty cycle pompa in modo IFD
    #define IFD_PRIMING_ON_PULSES_50HZ      6
    #define IFD_PRIMING_OFF_PULSES_50HZ     60
    
    #define IFD_PRIMING_ON_PULSES_60HZ      8
    #define IFD_PRIMING_OFF_PULSES_60HZ     75

    #define IFD_DISP_ON_PULSES_50HZ         2
    #define IFD_DISP_OFF_PULSES_50HZ        25
    
    #define IFD_DISP_ON_PULSES_60HZ         2
    #define IFD_DISP_OFF_PULSES_60HZ        25//28

    //definisce il valore nominale per il quale la macchiana è stata realizzata.
    //per il modello Twn sono 110V (155 è il valore di picco)
    #define NOMINAL_SUPPLY_VOLTAGE  VOLT_110

    #define COFFEE_HEATER_OHM_VALUE 8//9
    #define STEAMER_TRIAC_SET_ALM   TEMP_TRIAC_100C
    #define STEAMER_TRIAC_RST_ALM   TEMP_TRIAC_80C

#endif


#ifdef DEMO_MODE_YES
    #warning BLOCCO 20lt ATTIVO!
#endif

#ifdef  DESCALE_BLOCK_MODE_ON
    #warning BLOCCO DECALCIFICA ATTVO!
#endif

#ifdef RINSE_&_CLEAN
    #warning OU! ARA CHE THE GA EL RINSE_&_CLEAN TACA! SITU SICURO???
#endif