/* 
 * File:   beverage_preselection.h
 * Author: LELMS403
 *
 * Created on 11 ottobre 2016, 9.50
 */

#ifndef BEVERAGE_PRESELECTION_H
#define	BEVERAGE_PRESELECTION_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>
    
    void PRESELECTION_beverage_ini ();
    void PRESELECTION_beverage_run ();
    
    //Decide quali bevande è possibile selesione in baso allo stato della macchina
    void PRESELECTION_beverage_enable (uint8_t mode);
    typedef enum
    {
        MODE_NONE = 0,
        MODE_ALL_BEVERAGE,
        //MODE_ONLY_MILK,
                
        MODE_LAST
    }e_presel_mode;    
    
    //Restituisce lo stato della richiesta di preselezione. E' possibile preselezionare 
    //solo una bevanda per volta.
    uint8_t PRESELECTION_beverage_get_rq();
    typedef enum
    {
        PRESEL_BEV_NONE =0,
        PRESEL_BEV_SHORT_COF,
        PRESEL_BEV_LONG_COF,
        PRESEL_NOT_VALID, //trucco...questa combinazione non ha alcun significato, non si deve mai e poi mai usare, capito ?
        PRESEL_BEV_WARM_MILK,

        PRESEL_BEV_LAST
        
    }e_bev_presel;



#ifdef	__cplusplus
}
#endif

#endif	/* BEVERAGE_PRESELECTION_H */

