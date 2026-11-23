#include <stdlib.h>
#include <stdio.h>
#include "fonction.h"
#define N 200 // on utilise N à calculer caracteres +1 pour le \0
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

    ADC_DelSig_StartConvert();
    Timer_Start();
    isr_StartEx(isrTimer);
}

CY_ISR(isrTimer)
{
    uint16 TC = 0 ;    
    uint16 VTempTC ;
   
    uint16 LM35CZ ;
    uint16 VLM35CZ ;
    
    int16  PT100= 0;
    uint16 VTempPT100 ;

    Timer_ReadStatusRegister();   
    /*
    // Voie 0 de AMux : Thermocouple
    AMux_Select(0);
    ADC_SAR_StartConvert();
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT);
    tc = ADC_SAR_GetResult16();
    ADC_SAR_StopConvert();
*/
    // Voie 1 de AMux :LM35CZ
    AMux_Select(1);
    ADC_SAR_StartConvert();
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT);
    LM35CZ = ADC_SAR_GetResult16();
    VLM35CZ = ADC_SAR_CountsTo_mVolts(LM35CZ) / 4 ;
    ADC_SAR_StopConvert();
/*
    // PT100
    ADC_DelSig_IsEndConversion(ADC_DelSig_WAIT_FOR_RESULT);
    pt100 = ADC_DelSig_GetResult16();
    */
    sprintf(message,
        "{\"TC\": {\"value\": %u ,\"unit\": \"mV\"},"
        "\"LM35CZ\": {\"value\": %u , \"unit\": \"mV\"},"
        "\"PT100\": {\"value\": %u, \"unit\": \"mV\"}}\r\n",
        TC, VLM35CZ, PT100);
    UART_PutString(message);
}