
#include <stdint.h> 
#include "model_config.h"
 
//deve essere chiamata in RTU e aggiorna i dati eeprom dell'ultima funzione erogata
void STATISTICS_exec_update();

//Prende in carico la richeista di programmazione di una bevanda. Viene chiamata dalla funzione attualmente in corso
void STATISTICS_rq_prog_bev_qty ();

void STATISTICS_cof_wat_pulses_buff(uint16_t tmp_cof_wat_pulses); //<buffer che memorizza quanta acqua per caffè ha fatto l'ultima funzione
void STATISTICS_ifd_wat_pulses_buff(uint16_t tmp_ifd_wat_pulses); //<buffer che memorizza quanta acqua per ifd ha fatto l'ultima funzione
void STATISTICS_clean_wat_pulses_buff(uint16_t tmp_clean_wat_pulses); //< buffer che memorizza quanta acqua per clean ha fatto l'ultima funzione

//Prende in carico le richieste di aggiornamento dati statistici. Viene chiamata dalla funzione attualmente in corso
void STATISTICS_rq_update (uint8_t param);
typedef enum
{
    //parametri incremento statistica
    UPDATE_ABS_CNT_SHORT_COF,
    UPDATE_ABS_CNT_LONG_COF,      
    UPDATE_ABS_CNT_ESPRESSO_COF,
    UPDATE_ABS_CNT_CAPPUCCINO,
    UPDATE_ABS_CNT_LATTE_MAC,
    UPDATE_ABS_CNT_HOT_FOAM,
    UPDATE_ABS_CNT_FLAT_WHITE,
    UPDATE_ABS_CNT_CAFFE_LATTE,
    UPDATE_ABS_CNT_HOT_MILK,
    UPDATE_ABS_CNT_CLEAN,
    UPDATE_ABS_CNT_DESCALE,
    UPDATE_ABS_CNT_DESCALE_KO,

    //parametri modifica lunghezza bevande
    UPDATE_SHORT_COF_WAT_QTY,
    UPDATE_LONG_COF_WAT_QTY,
    UPDATE_ESPRESSO_COF_WAT_QTY,
    
    UPDATE_CAP_FOAM_WAT_QTY,
    UPDATE_CAP_MILK_WAT_QTY,
    UPDATE_CAP_COF_WAT_QTY,
    
    UPDATE_LATMAC_FOAM_WAT_QTY,
    UPDATE_LATMAC_MILK_WAT_QTY,
    UPDATE_LATMAC_COF_WAT_QTY,
            
    UPDATE_HOTFOAM_FOAM_WAT_QTY,
    UPDATE_HOTFOAM_MILK_WAT_QTY,
            
    UPDATE_FLATW_FOAM_WAT_QTY,
    UPDATE_FLATW_MILK_WAT_QTY,
    UPDATE_FLATW_COF_WAT_QTY,

    UPDATE_CAFLAT_FOAM_WAT_QTY,
    UPDATE_CAFLAT_MILK_WAT_QTY,
    UPDATE_CAFLAT_COF_WAT_QTY,            
            
    UPDATE_HOTMILK_FOAM_WAT_QTY,
    UPDATE_HOTMILK_MILK_WAT_QTY,
    
    LAST_STAT_PARAM
}e_stat_param_list;


//Soglie minime e massime per il conteggio delle bevande in statistica
#define INC_COF_SHORT_MIN_LIMIT 60 //55  //47
#define INC_COF_SHORT_MAX_LIMIT 95  //100

//#define INC_COF_NORM_MIN_LIMIT  95  //100

#define INC_COF_NORM_MIN_LIMIT  INC_COF_SHORT_MIN_LIMIT
#define INC_COF_NORM_MAX_LIMIT  175 //196

#define INC_COF_LONG_MIN_LIMIT  175 //196
#define INC_COF_LONG_MAX_LIMIT  LONG_COF_MAX_PULSES 

//Soglie minime e massime per il conteggio delle bevande in statistica
#define INC_COFFEE_LOW_LIMIT    INC_COF_SHORT_MIN_LIMIT//70 
#define INC_COFFEE_HIGH_LIMIT   PUMP_MAX_WATER_PULSES+10 //500

#define INC_IFD_LOW_LIMIT       10

#define INC_IFD_TIME_LOW_LIMIT  100
#define INC_IFD_TIME_HIGH_LIMIT 550

#define PULSE_per_LITER_COFFEE  2000
#define PULSE_per_LITER_IFD     5000




        
