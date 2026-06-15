/**
  ADCC Generated Driver File

  @Company
    Microchip Technology Inc.

  @File Name
    adcc.c

  @Summary
    This is the generated driver implementation file for the ADCC driver using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  @Description
    This source file provides implementations for driver APIs for ADCC.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.77
        Device            :  PIC18F26Q10
        Driver Version    :  2.1.4
    The generated drivers are tested against the following:
        Compiler          :  XC8 2.05 and above
        MPLAB             :  MPLAB X 5.20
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

/**
  Section: Included Files
*/

#include <xc.h>
#include "adcc.h"
#include "mcc.h"
#include "../model_config.h"
#include "../external_ntc_table.h"

#define ACQ_US_DELAY	5
#define MAX_ADC_SAMPLES         32//16
#define MAX_ADC_SAMPLES_LOW_RES 16

#define ACQ_US_DELAY 5

volatile struct {
    uint16_t steamer            [MAX_ADC_SAMPLES];
    uint16_t heater_out         [MAX_ADC_SAMPLES];
    uint16_t pcb_ntc_heater     [MAX_ADC_SAMPLES_LOW_RES];
    uint16_t pcb_ntc_steamer    [MAX_ADC_SAMPLES_LOW_RES];
    uint16_t supply_voltage     [MAX_ADC_SAMPLES];
}raw_adc_data_array;//_BuffIrRx;

struct{
    uint16_t steamer;
    uint16_t heater_out;
    uint16_t pcb_steamer_ntc;
    uint16_t pcb_heater_ntc;
    uint16_t supply_voltage;
    int16_t heaeter_in_der;
    int16_t heaeter_out_der;
    int16_t steamer_der;
    uint8_t der_status;
} NtcValues;

volatile uint8_t idx_an_ch;
volatile uint16_t der_timer_to_match;

/*funzione da usare per interrogare il valore adc filtrato di ogni canale*/
uint16_t ADC_GetFilteredValue (uint8_t channel)
{
	uint16_t adc_filtered_value;

	if      (channel == STEAMER)        adc_filtered_value = NtcValues.steamer;
    else if	(channel == HEATER_OUT)     adc_filtered_value = NtcValues.heater_out;
    else if	(channel == PCB_NTC_HEATER) adc_filtered_value = NtcValues.pcb_heater_ntc;
	else if (channel == PCB_NTC_STEAMER)adc_filtered_value = NtcValues.pcb_steamer_ntc;
    else if (channel == SUPPLY_VOLTAGE) adc_filtered_value = NtcValues.supply_voltage;
    else;
 
	return (adc_filtered_value);
}

/* Funzione per interrogare i valori di derivata delle caldaie */
int16_t ADC_GetFilteredDer (uint8_t der_channel)
{
    int16_t der_filtered_value;
    
    if      (der_channel == HEATER_OUT_DER) der_filtered_value = NtcValues.heaeter_out_der;
    else if (der_channel == STEAMER_DER)    der_filtered_value = NtcValues.steamer_der;
    else if (der_channel == DER_STATUS)     der_filtered_value = (uint16_t) NtcValues.der_status;
    else     der_filtered_value = 0;
    
    return (der_filtered_value);
}

void ADC_set_der_time (uint8_t der_calc_mode)
{
    if (der_calc_mode == DER_CALC_TIME_960MS)       der_timer_to_match = 1920; //960us @ 500us ISR timing
    else if (der_calc_mode == DER_CALC_TIME_500MS)  der_timer_to_match = 1000;
    else                                            der_timer_to_match = 1920;
}

uint8_t fl_buff_adc_on_value_ready;
uint8_t fl_buff_adc_off_value_ready;


/**
  Section: ADCC Module Variables
*/
void (*ADCC_ADI_InterruptHandler)(void);

/**
  Section: ADCC Module APIs
*/

void ADCC_Initialize(void)
{
    // set the ADCC to the options selected in the User Interface
    // ADLTHL 0; 
    ADLTHL = 0x00;
    // ADLTHH 0; 
    ADLTHH = 0x00;
    // ADUTHL 0; 
    ADUTHL = 0x00;
    // ADUTHH 0; 
    ADUTHH = 0x00;
    // ADSTPTL 0; 
    ADSTPTL = 0x00;
    // ADSTPTH 0; 
    ADSTPTH = 0x00;
    // ADRPT 0; 
    ADRPT = 0x00;
    // ADPCH ANA0; 
    ADPCH = 0x00;
    // ADCAP Additional uC disabled; 
    ADCAP = 0x00;
    // ADDSEN disabled; ADGPOL digital_low; ADIPEN disabled; ADPPOL VSS; 
    ADCON1 = 0x00;
    // ADCRS 0; ADMD Basic_mode; ADACLR disabled; ADPSIS ADRES; 
    ADCON2 = 0x00;
    // ADCALC First derivative of Single measurement; ADTMD disabled; ADSOI ADGO not cleared; 
    ADCON3 = 0x00;
    // ADAOV ACC or ADERR not Overflowed; 
    ADSTAT = 0x00;
    // ADNREF VSS; ADPREF VDD; 
    ADREF = 0x00;
    // ADACT disabled; 
    ADACT = 0x00;
    // ADCS FOSC/2; 
    ADCLK = 0x00;
    // ADGO stop; ADFM right; ADON enabled; ADCONT disabled; ADCS FRC; 
    ADCON0 = 0x94;
    // ADACQ 0; 
    ADACQ = 0x00;
    
    // Start the conversion
    ADCON0bits.ADGO = 1;
    // Clear the ADC interrupt flag
    PIR1bits.ADIF = 0;
    // Enabling ADCC interrupt.
    PIE1bits.ADIE = 1;

    ADC_set_der_time(DER_CALC_TIME_960MS);
}

void ADCC_StartConversion (void)//(adcc_channel_t channel)
{
    // select the A/D channel
    //ADPCH = channel;      
  
    // Turn on the ADC module
    ADCON0bits.ADON = 1;

    // Start the conversion
    ADCON0bits.ADGO = 1;
}

bool ADCC_IsConversionDone()
{
    // Start the conversion
    return ((unsigned char)(!ADCON0bits.ADGO));
}

adc_result_t ADCC_GetConversionResult(void)
{
    // Return the result
    return ((adc_result_t)((ADRESH << 8) + ADRESL));
}

adc_result_t ADCC_GetSingleConversion(adcc_channel_t channel)
{
    // select the A/D channel
    ADPCH = channel;  

    // Turn on the ADC module
    ADCON0bits.ADON = 1;
	
    //Disable the continuous mode.
    ADCON0bits.ADCONT = 0;    

    // Start the conversion
    ADCON0bits.ADGO = 1;


    // Wait for the conversion to finish
    while (ADCON0bits.ADGO)
    {
        CLRWDT();
    }
    
    
    // Conversion finished, return the result
    return ((adc_result_t)((ADRESH << 8) + ADRESL));
}

void ADCC_StopConversion(void)
{
    //Reset the ADGO bit.
    ADCON0bits.ADGO = 0;
}

void ADCC_SetStopOnInterrupt(void)
{
    //Set the ADSOI bit.
    ADCON3bits.ADSOI = 1;
}

void ADCC_DischargeSampleCapacitor(void)
{
    //Set the ADC channel to AVss.
    ADPCH = 0x3c;   
}

void ADCC_LoadAcquisitionRegister(uint8_t acquisitionValue)
{
    //Load the ADACQ register.
    ADACQ = acquisitionValue;   
}

void ADCC_SetPrechargeTime(uint8_t prechargeTime)
{
    //Load the ADPRE register.
    ADPRE = prechargeTime;  
}

void ADCC_SetRepeatCount(uint8_t repeatCount)
{
    //Load the ADRPT register.
    ADRPT = repeatCount;   
}

uint8_t ADCC_GetCurrentCountofConversions(void)
{
    //Return the contents of ADCNT register
    return ADCNT;
}

void ADCC_ClearAccumulator(void)
{
    //Reset the ADCON2bits.ADACLR bit.
    ADCON2bits.ADACLR = 1;
}

uint16_t ADCC_GetAccumulatorValue(void)
{
    //Return the contents of ADACCH and ADACCL registers
    return ((uint16_t)((ADACCH << 8) + ADACCL));
}

bool ADCC_HasAccumulatorOverflowed(void)
{
    //Return the status of ADSTATbits.ADAOV
    return ADSTATbits.ADAOV;
}

uint16_t ADCC_GetFilterValue(void)
{
    //Return the contents of ADFLTRH and ADFLTRL registers
    return ((uint16_t)((ADFLTRH << 8) + ADFLTRL));
}

uint16_t ADCC_GetPreviousResult(void)
{
    //Return the contents of ADPREVH and ADPREVL registers
    return ((uint16_t)((ADPREVH << 8) + ADPREVL));
}

void ADCC_DefineSetPoint(uint16_t setPoint)
{
    //Sets the ADSTPTH and ADSTPTL registers
    ADSTPTH = setPoint >> 8;
    ADSTPTL = setPoint;
}

void ADCC_SetUpperThreshold(uint16_t upperThreshold)
{
    //Sets the ADUTHH and ADUTHL registers
    ADUTHH = upperThreshold >> 8;
    ADUTHL = upperThreshold;
}

void ADCC_SetLowerThreshold(uint16_t lowerThreshold)
{
    //Sets the ADLTHH and ADLTHL registers
    ADLTHH = lowerThreshold >> 8;
    ADLTHL = lowerThreshold;
}

uint16_t ADCC_GetErrorCalculation(void)
{
	//Return the contents of ADERRH and ADERRL registers
	return ((uint16_t)((ADERRH << 8) + ADERRL));
}

void ADCC_EnableDoubleSampling(void)
{
    //Sets the ADCON1bits.ADDSEN
    ADCON1bits.ADDSEN = 1;
}

void ADCC_EnableContinuousConversion(void)
{
    //Sets the ADCON0bits.ADCONT
    ADCON0bits.ADCONT = 1;
}

void ADCC_DisableContinuousConversion(void)
{
    //Resets the ADCON0bits.ADCONT
    ADCON0bits.ADCONT = 0;
}

bool ADCC_HasErrorCrossedUpperThreshold(void)
{
    //Returns the value of ADSTATbits.ADUTHR bit.
    return ADSTATbits.ADUTHR;
}

bool ADCC_HasErrorCrossedLowerThreshold(void)
{
    //Returns the value of ADSTATbits.ADLTHR bit.
    return ADSTATbits.ADLTHR;
}

uint8_t ADCC_GetConversionStageStatus(void)
{
    //Returns the contents of ADSTATbits.ADSTAT field.
    return ADSTATbits.ADSTAT;
}

void ADCC_ISR(void)
{
    //Durata ISR 30us tipico
    #define FIRST_NOT_GOOD  0   
    #define GOOD_SAMPLE     1
    #define WAIT            2

    static uint8_t idx_an_ch = heater_out_adc;
    static uint8_t steamer_adc_idx, heater_out_adc_idx;
    static uint8_t supply_volt_adc_idx,pcb_ntc_steamer_adc_idx, pcb_ntc_heater_adc_idx;
    static uint16_t heater_temp_prev_out, steamer_temp_prev;
    static uint16_t der_timer_counter;
    static uint8_t der_fuse;
    
    ADCC_DischargeSampleCapacitor();
      
//Calcolo delle derivata per caldaia caffè e steamer----------------------------
    if (der_timer_counter < der_timer_to_match)
    {
        der_timer_counter ++;
    }
    else
    {
        der_timer_counter = 0;
        NtcValues.heaeter_out_der = (NtcValues.heater_out - heater_temp_prev_out);
        heater_temp_prev_out = NtcValues.heater_out;
        
        NtcValues.steamer_der = NtcValues.steamer - steamer_temp_prev;
        steamer_temp_prev = NtcValues.steamer;
        
        if (der_fuse == 0) //evita di generare valori di derivata errati.
        {
            der_fuse = 1;
            NtcValues.der_status = 0;
            NtcValues.heaeter_out_der = 0;
            NtcValues.heaeter_in_der = 0;
            NtcValues.steamer_der = 0;
        }
        else
            NtcValues.der_status = 1;
    }
//------------------------------------------------------------------------------            
    
//scansione degli ingressi ADC -------------------------------------------------    
    
    switch (idx_an_ch)
    {
        case (heater_out_adc): //qua dentro ogni 2.5ms - regen completo array in 80ms
            raw_adc_data_array.heater_out[heater_out_adc_idx] = ADCC_GetConversionResult();
            
            if (heater_out_adc_idx < MAX_ADC_SAMPLES)
                heater_out_adc_idx ++;

            if (heater_out_adc_idx == MAX_ADC_SAMPLES)
                heater_out_adc_idx = 0;
            
            idx_an_ch = hsink_heater_adc;
            
        break;        

        case (hsink_heater_adc):
            raw_adc_data_array.pcb_ntc_heater[pcb_ntc_heater_adc_idx] = ADCC_GetConversionResult();

            if (pcb_ntc_heater_adc_idx < MAX_ADC_SAMPLES_LOW_RES)
                pcb_ntc_heater_adc_idx ++;

            if (pcb_ntc_heater_adc_idx == MAX_ADC_SAMPLES_LOW_RES)
                pcb_ntc_heater_adc_idx = 0;
                
            idx_an_ch = hsink_steamer_adc;
            
        break;        
        
        case (hsink_steamer_adc): //refresh completo dei 16 valori ogni 120ms
            raw_adc_data_array.pcb_ntc_steamer[pcb_ntc_steamer_adc_idx] = ADCC_GetConversionResult();

            if (pcb_ntc_steamer_adc_idx < MAX_ADC_SAMPLES_LOW_RES)
                pcb_ntc_steamer_adc_idx ++;

            if (pcb_ntc_steamer_adc_idx == MAX_ADC_SAMPLES_LOW_RES)
                pcb_ntc_steamer_adc_idx = 0;
                
            
            idx_an_ch = steamer_adc;
            
        break;        
        
        case (steamer_adc): //refresh completo dei 16 valori ogni 120ms 
            raw_adc_data_array.steamer[steamer_adc_idx] = ADCC_GetConversionResult();
            
            if (steamer_adc_idx < MAX_ADC_SAMPLES)
                steamer_adc_idx ++;

            if (steamer_adc_idx == MAX_ADC_SAMPLES)
                steamer_adc_idx = 0;

            idx_an_ch = vdect_out_adc;
            
        break;
        
        case (vdect_out_adc): //refresh completo dei 16 valori ogni 120ms 
            raw_adc_data_array.supply_voltage[supply_volt_adc_idx] = ADCC_GetConversionResult();
            
            if (supply_volt_adc_idx < MAX_ADC_SAMPLES)
                supply_volt_adc_idx ++;
            
            if (supply_volt_adc_idx == MAX_ADC_SAMPLES)
                supply_volt_adc_idx = 0;
            
            idx_an_ch = heater_out_adc;
            
        break;

        default:
            idx_an_ch = steamer_adc;
        break;
    }
    
    //ADC_StartConversion(idx_an_ch);
    //set up nex channel to be read
    
    ADPCH = idx_an_ch;
    PIR1bits.ADIF = 0;
}

//-------------------------- END ISR ROUTINE -----------------------------------
//non isr, tutto in giro di main
void ADC_run ()
{
    #define CALC_HEATER_NCT     0
    #define CALC_HSINK_HEATER   1
    #define CALC_HSINK_STEAMER  2 
    #define CALC_STEAMER_NTC    3
    #define CALC_VADC_INP       4
    
    static uint8_t get_adc_value;
    static uint16_t tmp_adc_value;

    switch (get_adc_value)
    {
        case CALC_HEATER_NCT:

            tmp_adc_value = 0;
            
            for (uint8_t i = 0; i< MAX_ADC_SAMPLES; i++)
            {
                tmp_adc_value += raw_adc_data_array.heater_out[i];
            }

            if (tmp_adc_value != 0)
                tmp_adc_value = tmp_adc_value / MAX_ADC_SAMPLES;
            
    		GIE = 0;
            NtcValues.heater_out = 0;
            NtcValues.heater_out = tmp_adc_value;
            GIE = 1;
                        
            get_adc_value = CALC_HSINK_HEATER;
        break;

        case CALC_HSINK_HEATER:

            tmp_adc_value = 0;
             
            for (uint8_t i = 0; i< (MAX_ADC_SAMPLES_LOW_RES) ; i++)
            {
                tmp_adc_value += raw_adc_data_array.pcb_ntc_heater[i];
            }

            if (tmp_adc_value != 0)
                tmp_adc_value = tmp_adc_value / MAX_ADC_SAMPLES_LOW_RES;
			
			#ifdef HIDE_PCB_NTC
                NtcValues.pcb_heater_ntc = 0;
                NtcValues.pcb_heater_ntc = 82; //valore di 30°C 
            #else
            	GIE = 0;
            	NtcValues.pcb_heater_ntc = 0;
            	NtcValues.pcb_heater_ntc = tmp_adc_value;
            	GIE = 1;
			#endif
            
            get_adc_value = CALC_HSINK_STEAMER;

        break;        
    
        case CALC_HSINK_STEAMER:

            tmp_adc_value = 0;
            
            for (uint8_t i = 0; i< (MAX_ADC_SAMPLES_LOW_RES) ; i++)
            {
                tmp_adc_value += raw_adc_data_array.pcb_ntc_steamer[i];
            }

            if (tmp_adc_value != 0)
                tmp_adc_value = tmp_adc_value / MAX_ADC_SAMPLES_LOW_RES;
            
			#ifdef HIDE_PCB_NTC
                NtcValues.pcb_steamer_ntc = 0;
                NtcValues.pcb_steamer_ntc = 82;//valore di 30°C 
            #else
				GIE = 0;
            	NtcValues.pcb_steamer_ntc = 0;
            	NtcValues.pcb_steamer_ntc = tmp_adc_value;
            	GIE = 1;
			#endif
                       
            get_adc_value = CALC_STEAMER_NTC;

        break;    
    
        case CALC_STEAMER_NTC:

            tmp_adc_value = 0;
            
            for (uint8_t i = 0; i< (MAX_ADC_SAMPLES) ; i++)
            {
                tmp_adc_value += raw_adc_data_array.steamer[i];
            }

            if (tmp_adc_value != 0)
                tmp_adc_value = tmp_adc_value / MAX_ADC_SAMPLES;
            
			GIE = 0;
            NtcValues.steamer = 0;
            NtcValues.steamer = tmp_adc_value;
            GIE = 1;
            
            get_adc_value = CALC_VADC_INP;

        break;

        case CALC_VADC_INP:

            tmp_adc_value = 0;
            
            for (uint8_t i = 0; i< (MAX_ADC_SAMPLES) ; i++)
            {
                tmp_adc_value += raw_adc_data_array.supply_voltage[i];
            }

            if (tmp_adc_value != 0)
                tmp_adc_value = tmp_adc_value / MAX_ADC_SAMPLES; 
            
			GIE = 0;
            NtcValues.supply_voltage = 0;   
            NtcValues.supply_voltage = tmp_adc_value;
            GIE = 1;
            
            get_adc_value = CALC_HEATER_NCT;

        break;
                
        default:
            idx_an_ch = CALC_HEATER_NCT;
        break;
    }
    
    #undef CALC_HEATER_NCT     
    #undef CALC_HSINK_HEATER   
    #undef CALC_HSINK_STEAMER   
    #undef CALC_STEAMER_NTC    
    #undef CALC_VADC_INP       
}

/**
 End of File
*/
