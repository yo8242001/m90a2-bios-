//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiGpioLib.h
  This file contains South Bridge(LPC) chipset porting library GPIO 
  functions and data structure definitions for both PEI & DXE stages.
  
*/

#ifndef __AMI_GPIO_LIB_H__
#define __AMI_GPIO_LIB_H__

#include <Uefi.h>

#ifdef __cplusplus
extern "C" {
#endif

// Extra definition for ICL >>>

// See the definition of GPIO Groups in GpioPinsIclH.h, GpioPinsIclLp.h, GpioPinsIclN.h
typedef UINT16  AMI_GPIO_GROUP_TYPE;

typedef struct {
	UINT16 Offset;
	UINT32 Buffer32;
} SB_GPE0_DESC;
// Extra definition for ICL <<<

// Follow PchRegsPmc.h
typedef enum {
	TYPE_HOT_PLUG = 0,
	TYPE_SWGPE,
	TYPE_TCOSCI,
	TYPE_RI,
	TYPE_PCI_EXP,
	TYPE_BATLOW,
	TYPE_PME,
	TYPE_ME_SCI,
	TYPE_PME_B0,
	TYPE_ESPI_SCI,
	TYPE_GPIO_TIER2_SCI,
	TYPE_GP27,
	TYPE_USB_CON_DSX_STS,
	TYPE_WADT
} SB_GPE0_TYPE;

typedef enum {
	GPE0_EN_OP_SAVE,
	GPE0_EN_OP_RESTORE,
	GPE0_EN_OP_CLEAR_ALL
} GPE0_EN_OP;

// Follow PchRegsGpio.h
typedef enum {
	PCONF0,
	PCONF1,
	PCONF2,
	PADVAL
} GPIO_REG_TYPE;

typedef struct _AMI_OEM_GPIO {
	AMI_GPIO_GROUP_TYPE   Group;
	UINT8                 PinNum;
} AMI_OEM_GPIO;


BOOLEAN SbGetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
);

VOID SbSetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
);

VOID SbResetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
);

VOID SbGpe0Operation (
    IN GPE0_EN_OP   Operation
);

BOOLEAN SbGetGpe0Sts (
    IN SB_GPE0_TYPE Gpe0Type
);

VOID SbClearGpe0Sts (
    IN SB_GPE0_TYPE Gpe0Type
);

VOID SbSetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
);

BOOLEAN SbGetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
);

VOID SbResetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
);

BOOLEAN SbGetGpe0GpinSts (
    IN AMI_OEM_GPIO Gpio
);

VOID SbClearGpe0GpinSts (
    IN AMI_OEM_GPIO Gpio
);

BOOLEAN SbGetGpioUseSel (
    IN AMI_OEM_GPIO Gpio
);

VOID SbProgGpioUseSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      GpioMode,
    IN UINT8        MulFunc
);

UINT8 SbGetGpioIoSel (
    IN AMI_OEM_GPIO Gpio
);

VOID SbSetGpioIoSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      InputMode
);

BOOLEAN SbGetGpioLvlSel (
    IN AMI_OEM_GPIO Gpio
);

VOID SbSetGpioLvlSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      High
);

UINT32 SbReadAltGpiSmiSts (
    VOID
);

VOID SbClearAltGpiSmiSts (
    IN AMI_OEM_GPIO Gpio
);

VOID SbProgramAltGpiSmi (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      Set
);

VOID SbProgramGpioRout (
    IN AMI_OEM_GPIO Gpio,
    IN UINT8        Mode
);

VOID SbProgramGpioRegister (
    IN AMI_OEM_GPIO   Gpio,
    IN GPIO_REG_TYPE  RegType,
    IN UINT32         AndData,
    IN UINT32         OrData
);

UINT32 SbReadGpioRegister (
    IN AMI_OEM_GPIO   Gpio,
    IN GPIO_REG_TYPE  RegType
);

// Extra function for ICL >>>
VOID SbProgramGpioGPE (
  IN AMI_OEM_GPIO Gpio
);
// Extra function for ICL <<<
#ifdef __cplusplus
}
#endif
#endif

