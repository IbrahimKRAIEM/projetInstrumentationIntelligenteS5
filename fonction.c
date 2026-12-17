#include <stdlib.h>                                   
#include <stdio.h>                                    
#include "fonction.h"                                 
#define N 123                                         // 122 caracteres max de trame + 1 pour le \0
static char message[N];                               // tampon de la trame, en SRAM statique

void startup()                                        // initialisation, appelee une fois par main
{
    Clock_Start();                                    // horloge 1 kHz du Timer
    UART_Start();                                     // liaison serie 9600 bauds 8N1

    PGA_1_Start();                                    // 1er etage du thermocouple (x48)
    PGA_2_Start();                                    // 2e etage du thermocouple (x16)
    PGA_3_Start();                                    // etage du LM35CZ (x4)
    AMux_Start();                                     // multiplexeur

    ADC_SAR_Start();                                  // ADC 12 bits (voies TC et LM35CZ)
    ADC_DelSig_Start();                               // ADC 20 bits differentiel (voie Pt100)


    Timer_Start();                                    // Timer en dernier : la chaine est prete
    isr_StartEx(isrTimer);                            // installe la routine et active l'interruption
}                                                     

CY_ISR(isrTimer)                                      // routine appelee toutes les secondes
{
    int16 TC  ;                                       // code brut SAR du thermocouple (0 a 4095)
    int16 VTC ;                                       // tension TC en uV, a l'entree du capteur

    int16 LM35CZ ;                                    // code brut SAR du LM35CZ
    int16 VLM35CZ ;                                   // tension LM35CZ en mV, a la sortie du capteur

    int32  PT100;                                     // code 20 bits signe du DelSig
    int32 VPT100 ;                                    // tension du pont Uab en uV

    Timer_ReadStatusRegister();                       // efface le drapeau d'interruption, sinon l'ISR boucle

    // Voie 0 de AMux : Thermocouple
    AMux_Select(0);                                   // voie 0 (sortie de PGA_2) vers le SAR
    ADC_SAR_StartConvert();                           // lance la conversion
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT); // attend la fin de conversion (bloquant)
    TC = ADC_SAR_GetResult16();                       // lit le code (int16, aucune conversion)
    VTC = (ADC_SAR_CountsTo_uVolts(TC))/768;          // code -> uV a l'ADC, puis /768 (gain 48x16)
    ADC_SAR_StopConvert();                            // arrete la conversion

    // Voie 1 de AMux :LM35CZ
    AMux_Select(1);                                   // voie 1 (sortie de PGA_3) vers le SAR
    ADC_SAR_StartConvert();                           // lance la conversion
    ADC_SAR_IsEndConversion(ADC_SAR_WAIT_FOR_RESULT); // attend la fin de conversion
    LM35CZ = ADC_SAR_GetResult16();                   // lit le code
    VLM35CZ = ADC_SAR_CountsTo_mVolts(LM35CZ) / 4 ;   // code -> mV, puis /4 (gain du PGA_3)
    ADC_SAR_StopConvert();                            // arrete la conversion
 
    
    // PT100
    ADC_DelSig_StartConvert();                        // lance la conversion (mode continu)
    ADC_DelSig_IsEndConversion(ADC_DelSig_WAIT_FOR_RESULT); // attend un echantillon (~67 ms)
    PT100 = ADC_DelSig_GetResult32();                 // 32 bits : le code depasse 16 bits et est signe
    VPT100 = ADC_DelSig_CountsTo_uVolts(PT100)/2 ;    // code -> uV, puis /2 (gain du buffer d'entree)
    ADC_DelSig_StopConvert();                         // arrete la conversion
    
    sprintf(message,                                  // ecrit la trame JSON dans le tampon
        "{\"TC\": {\"value\": %d ,\"unit\": \"uV\"},"        // voie TC : int16 (%d), unite uV
        "\"LM35CZ\": {\"value\": %d , \"unit\": \"mV\"},"    // voie LM35CZ : int16 (%d), unite mV
        "\"PT100\": {\"value\": %ld, \"unit\": \"uV\"}}\r\n", // voie Pt100 : int32 (%ld), \r\n = fin de trame
        VTC, VLM35CZ, VPT100);                        // valeurs dans l'ordre des formats
    UART_PutString(message);                          // envoie la trame sur la liaison serie
}                                                     