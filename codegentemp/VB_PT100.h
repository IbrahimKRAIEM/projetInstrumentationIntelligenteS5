/*******************************************************************************
* File Name: VB_PT100.h  
* Version 2.20
*
* Description:
*  This file contains Pin function prototypes and register defines
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_VB_PT100_H) /* Pins VB_PT100_H */
#define CY_PINS_VB_PT100_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VB_PT100_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VB_PT100__PORT == 15 && ((VB_PT100__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VB_PT100_Write(uint8 value);
void    VB_PT100_SetDriveMode(uint8 mode);
uint8   VB_PT100_ReadDataReg(void);
uint8   VB_PT100_Read(void);
void    VB_PT100_SetInterruptMode(uint16 position, uint16 mode);
uint8   VB_PT100_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VB_PT100_SetDriveMode() function.
     *  @{
     */
        #define VB_PT100_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VB_PT100_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VB_PT100_DM_RES_UP          PIN_DM_RES_UP
        #define VB_PT100_DM_RES_DWN         PIN_DM_RES_DWN
        #define VB_PT100_DM_OD_LO           PIN_DM_OD_LO
        #define VB_PT100_DM_OD_HI           PIN_DM_OD_HI
        #define VB_PT100_DM_STRONG          PIN_DM_STRONG
        #define VB_PT100_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VB_PT100_MASK               VB_PT100__MASK
#define VB_PT100_SHIFT              VB_PT100__SHIFT
#define VB_PT100_WIDTH              1u

/* Interrupt constants */
#if defined(VB_PT100__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VB_PT100_SetInterruptMode() function.
     *  @{
     */
        #define VB_PT100_INTR_NONE      (uint16)(0x0000u)
        #define VB_PT100_INTR_RISING    (uint16)(0x0001u)
        #define VB_PT100_INTR_FALLING   (uint16)(0x0002u)
        #define VB_PT100_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VB_PT100_INTR_MASK      (0x01u) 
#endif /* (VB_PT100__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VB_PT100_PS                     (* (reg8 *) VB_PT100__PS)
/* Data Register */
#define VB_PT100_DR                     (* (reg8 *) VB_PT100__DR)
/* Port Number */
#define VB_PT100_PRT_NUM                (* (reg8 *) VB_PT100__PRT) 
/* Connect to Analog Globals */                                                  
#define VB_PT100_AG                     (* (reg8 *) VB_PT100__AG)                       
/* Analog MUX bux enable */
#define VB_PT100_AMUX                   (* (reg8 *) VB_PT100__AMUX) 
/* Bidirectional Enable */                                                        
#define VB_PT100_BIE                    (* (reg8 *) VB_PT100__BIE)
/* Bit-mask for Aliased Register Access */
#define VB_PT100_BIT_MASK               (* (reg8 *) VB_PT100__BIT_MASK)
/* Bypass Enable */
#define VB_PT100_BYP                    (* (reg8 *) VB_PT100__BYP)
/* Port wide control signals */                                                   
#define VB_PT100_CTL                    (* (reg8 *) VB_PT100__CTL)
/* Drive Modes */
#define VB_PT100_DM0                    (* (reg8 *) VB_PT100__DM0) 
#define VB_PT100_DM1                    (* (reg8 *) VB_PT100__DM1)
#define VB_PT100_DM2                    (* (reg8 *) VB_PT100__DM2) 
/* Input Buffer Disable Override */
#define VB_PT100_INP_DIS                (* (reg8 *) VB_PT100__INP_DIS)
/* LCD Common or Segment Drive */
#define VB_PT100_LCD_COM_SEG            (* (reg8 *) VB_PT100__LCD_COM_SEG)
/* Enable Segment LCD */
#define VB_PT100_LCD_EN                 (* (reg8 *) VB_PT100__LCD_EN)
/* Slew Rate Control */
#define VB_PT100_SLW                    (* (reg8 *) VB_PT100__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VB_PT100_PRTDSI__CAPS_SEL       (* (reg8 *) VB_PT100__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VB_PT100_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VB_PT100__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VB_PT100_PRTDSI__OE_SEL0        (* (reg8 *) VB_PT100__PRTDSI__OE_SEL0) 
#define VB_PT100_PRTDSI__OE_SEL1        (* (reg8 *) VB_PT100__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VB_PT100_PRTDSI__OUT_SEL0       (* (reg8 *) VB_PT100__PRTDSI__OUT_SEL0) 
#define VB_PT100_PRTDSI__OUT_SEL1       (* (reg8 *) VB_PT100__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VB_PT100_PRTDSI__SYNC_OUT       (* (reg8 *) VB_PT100__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VB_PT100__SIO_CFG)
    #define VB_PT100_SIO_HYST_EN        (* (reg8 *) VB_PT100__SIO_HYST_EN)
    #define VB_PT100_SIO_REG_HIFREQ     (* (reg8 *) VB_PT100__SIO_REG_HIFREQ)
    #define VB_PT100_SIO_CFG            (* (reg8 *) VB_PT100__SIO_CFG)
    #define VB_PT100_SIO_DIFF           (* (reg8 *) VB_PT100__SIO_DIFF)
#endif /* (VB_PT100__SIO_CFG) */

/* Interrupt Registers */
#if defined(VB_PT100__INTSTAT)
    #define VB_PT100_INTSTAT            (* (reg8 *) VB_PT100__INTSTAT)
    #define VB_PT100_SNAP               (* (reg8 *) VB_PT100__SNAP)
    
	#define VB_PT100_0_INTTYPE_REG 		(* (reg8 *) VB_PT100__0__INTTYPE)
#endif /* (VB_PT100__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VB_PT100_H */


/* [] END OF FILE */
