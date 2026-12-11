#include <stdlib.h>
#include <stdio.h>
#include "fonction.h"
#define N 153 // on utilise N à calculer caracteres +1 pour le \0
static char message[N];

void startup()
{
    Clock_Start();
    UART_Start();

    PGA_1_Start();            
    PGA_2_Start();
    PGA_3_Start();
    AMux_Start();             

    ADC_SAR_Start();
    ADC_DelSig_Start();

    
    Timer_Start();
    isr_StartEx(isrTimer);
}

CY_ISR(isrTimer)
{
    int16 TC  ;    
    int16 VTC ;
   
    int16 LM35CZ ;
    int16 VLM35CZ ;
    
    int32  PT100;
    int32 VPT100 ;

    Timer_ReadStatusRegister();   
   
    // Voie 0 de AMux : Thermocouple
    AMux_Select(0);
    ADC_SAR_StartConvert();
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT);
    TC = ADC_SAR_GetResult16();
    VTC = (ADC_SAR_CountsTo_uVolts(TC))/768;
    ADC_SAR_StopConvert();

    // Voie 1 de AMux :LM35CZ
    AMux_Select(1);
    ADC_SAR_StartConvert();
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT);
    LM35CZ = ADC_SAR_GetResult16();
    VLM35CZ = ADC_SAR_CountsTo_mVolts(LM35CZ) / 4 ;
    ADC_SAR_StopConvert();
 
    
    // PT100
    ADC_DelSig_StartConvert();
    ADC_DelSig_IsEndConversion(ADC_DelSig_WAIT_FOR_RESULT);
    PT100 = ADC_DelSig_GetResult32();
    VPT100 = ADC_DelSig_CountsTo_uVolts(PT100)/2 ;
    ADC_DelSig_StopConvert();
    
    sprintf(message,
        "{\"TC\": {\"value\": %d ,\"unit\": \"uV\"},"
        "\"LM35CZ\": {\"value\": %d , \"unit\": \"mV\"},"
        "\"PT100\": {\"value\": %ld, \"unit\": \"uV\"}}\r\n",
        VTC, VLM35CZ, VPT100);
    UART_PutString(message);
}