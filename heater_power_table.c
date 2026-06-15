
#include "heater_power_table.h"
#include "triac_mng.h"
#include "system_power_ranking.h"

#define IX_FLOW_IDX 10

/* In base all'indice di flusso e alla potenza del sistema questa funzione
 * resistuisce l'indice di potenza da dare alla caldaia tale per cui la sua 
 * temperatura di stabilizzi al di sopra del set point
 */
uint8_t HEATER_get_max_power (uint8_t system_class_power , uint8_t current_ix_flow)
{
    //Corretta 06 Agosto 2020
    //const uint8_t low_power_table [IX_FLOW_IDX]  = {POW_0PC, POW_40PC,POW_40PC, POW_60PC, POW_60PC, POW_100PC, POW_100PC, POW_100PC, POW_100PC, POW_100PC};
    const uint8_t low_power_table [IX_FLOW_IDX]    = {POW_0PC, POW_40PC, POW_50PC, POW_50PC, POW_60PC, POW_80PC,  POW_80PC,	 POW_100PC,	POW_100PC, POW_100PC};
    
    //corretta
    const uint8_t normal_power_table [IX_FLOW_IDX] = {POW_0PC, POW_20PC, POW_40PC, POW_40PC, POW_50PC, POW_60PC, POW_80PC, POW_80PC, POW_100PC, POW_100PC };
    
    //corretta 06 Agosto 2020
    //const uint8_t high_power_table [IX_FLOW_IDX] = {POW_0PC, POW_0PC, POW_20PC, POW_40PC, POW_60PC, POW_60PC,  POW_60PC,  POW_60PC,  POW_60PC,  POW_60PC};
    const uint8_t high_power_table [IX_FLOW_IDX]   = {POW_0PC, POW_20PC,POW_40PC, POW_40PC,	POW_40PC, POW_50PC,	 POW_50PC,	POW_60PC,  POW_60PC,  POW_80PC};
                                                      
    if (current_ix_flow >= 0 && current_ix_flow < 10)
    {
        if      (system_class_power == SYSTEM_LOW_POWER)        
            return(low_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_NORMAL_POWER)     
            return(normal_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_HIGH_POWER)       
            return (high_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_AB_NORMAL_POWER)  
            return (high_power_table[current_ix_flow]);
        else 
            return (POW_0PC);
    }
    else
        return (POW_0PC);
}

/* In base all'indice di flusso e alla potenza del sistema questa funzione
 * resistuisce l'indice di potenza da dare alla caldaia tale per cui la sua 
 * temperatura di stabilizzi sotto al di sotto del set point
 */
uint8_t HEATER_get_min_power (uint8_t system_class_power , uint8_t current_ix_flow)
{
    //Corretta 06 Agosto 2020
    //const uint8_t low_power_table [IX_FLOW_IDX]    = {POW_0PC, POW_0PC, POW_20PC, POW_40PC, POW_40PC, POW_60PC, POW_60PC, POW_60PC, POW_100PC, POW_100PC};
    const uint8_t low_power_table [IX_FLOW_IDX]    = {POW_0PC, POW_20PC,POW_20PC, POW_40PC,	POW_50PC, POW_60PC,	POW_60PC, POW_80PC,	POW_80PC,  POW_100PC};
                                                      
    //a pareria bona
    //const uint8_t normal_power_table [IX_FLOW_IDX] = {POW_0PC, POW_20PC, POW_20PC, POW_40PC, POW_40PC, POW_40PC, POW_60PC, POW_60PC, POW_80PC, POW_80PC};
    const uint8_t normal_power_table [IX_FLOW_IDX] = {POW_0PC, POW_0PC,	 POW_20PC, POW_20PC, POW_40PC, POW_40PC, POW_50PC, POW_60PC, POW_60PC, POW_80PC};
                                                      
    //Corretta 06 Agosto 2020
    //const uint8_t high_power_table [IX_FLOW_IDX]   = {POW_0PC, POW_0PC, POW_0PC,  POW_20PC, POW_20PC, POW_40PC, POW_40PC, POW_40PC, POW_60PC,  POW_60PC};
    const uint8_t high_power_table [IX_FLOW_IDX]   = {POW_0PC, POW_0PC, POW_20PC, POW_20PC,	POW_20PC, POW_40PC,	POW_40PC, POW_50PC, POW_50PC,  POW_60PC};
                                                      
    if (current_ix_flow >= 0 && current_ix_flow < 10)
    {
        if      (system_class_power == SYSTEM_LOW_POWER)        
            return(low_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_NORMAL_POWER)     
            return(normal_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_HIGH_POWER)       
            return (high_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_AB_NORMAL_POWER)  
            return (high_power_table[current_ix_flow]);
        else 
            return (POW_0PC);
    }
    else
        return (POW_0PC);
}

//--------------------------------------------------------------------------------------------------------------------

uint8_t HEATER_trim_power ( uint8_t system_class_power, uint8_t current_ix_flow)
{
    //Corretta 06 Agosto 2020
    //const uint8_t low_power_table [IX_FLOW_IDX]    = {POW_40PC, POW_40PC, POW_40PC, POW_60PC, POW_60PC, POW_100PC, POW_100PC, POW_100PC, POW_100PC, POW_100PC};
    const uint8_t low_power_table [IX_FLOW_IDX]    = {POW_0PC,	POW_20PC, POW_40PC,	POW_40PC, POW_50PC,	POW_80PC,  POW_80PC,  POW_80PC,  POW_100PC,	POW_100PC};
                                                      
    //me par bona
    const uint8_t normal_power_table [IX_FLOW_IDX] = {POW_0PC, POW_20PC, POW_40PC, POW_40PC, POW_50PC, POW_50PC, POW_60PC, POW_80PC, POW_80PC, POW_100PC};
    
    //Corretta 06 Agosto 2020
    //const uint8_t high_power_table [IX_FLOW_IDX]   = {POW_20PC, POW_20PC, POW_20PC, POW_40PC, POW_40PC, POW_60PC,  POW_60PC,  POW_60PC,  POW_100PC, POW_100PC};
    const uint8_t high_power_table [IX_FLOW_IDX]   = {POW_0PC,  POW_20PC, POW_20PC,	POW_40PC, POW_40PC,	POW_50PC,  POW_50PC,  POW_50PC,  POW_60PC,	POW_80PC};
    
    if (current_ix_flow >= 0 && current_ix_flow < 10)
    {
        if      (system_class_power == SYSTEM_LOW_POWER)        
            return(low_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_NORMAL_POWER)     
            return(normal_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_HIGH_POWER)       
            return (high_power_table[current_ix_flow]);
        else if (system_class_power == SYSTEM_AB_NORMAL_POWER)  
            return (high_power_table[current_ix_flow]);
        else 
            return (POW_0PC);
    }
    else
        return (POW_0PC);
}

