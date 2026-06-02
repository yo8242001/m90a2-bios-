//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file CspMeud.h

**/

#ifndef _EFI_CSP_MEUD_H_
#define _EFI_CSP_MEUD_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <Token.h>

#define FLASH_VALID_SIGNATURE 0x0FF0A55A

#ifdef PCIEX_BASE_ADDRESS 
#define ME_PCIE_CFG_ADDRESS(bus, dev, func, reg) \
            ((UINTN)(PCIEX_BASE_ADDRESS + ((UINT8)(bus) << 20) + \
            ((UINT8)(dev) << 15) + ((UINT8)(func) << 12) + (reg)))
#endif

VOID InitializeSpiBase( VOID );

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
