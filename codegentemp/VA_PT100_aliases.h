/*******************************************************************************
* File Name: VA_PT100.h  
* Version 2.20
*
* Description:
*  This file contains the Alias definitions for Per-Pin APIs in cypins.h. 
*  Information on using these APIs can be found in the System Reference Guide.
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_VA_PT100_ALIASES_H) /* Pins VA_PT100_ALIASES_H */
#define CY_PINS_VA_PT100_ALIASES_H

#include "cytypes.h"
#include "cyfitter.h"


/***************************************
*              Constants        
***************************************/
#define VA_PT100_0			(VA_PT100__0__PC)
#define VA_PT100_0_INTR	((uint16)((uint16)0x0001u << VA_PT100__0__SHIFT))

#define VA_PT100_INTR_ALL	 ((uint16)(VA_PT100_0_INTR))

#endif /* End Pins VA_PT100_ALIASES_H */


/* [] END OF FILE */
