//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspFlashLib.h
  This file contains South Bridge(LPC) chipset porting library FLASH 
  functions and data structure definitions for both PEI & DXE stages.
  
*/

#ifndef __AMI_CSP_FLASH_LIB_H__
#define __AMI_CSP_FLASH_LIB_H__

#include <Uefi.h>

#ifdef __cplusplus
extern "C" {
#endif

#if BIOS_LOCK_ENABLE
VOID BiosLockEnableSmiFlashHook (
    IN UINT8                        SwSmiNum,
    IN OUT UINT64                   Buffer
);
#endif

EFI_STATUS SbFlashProtectedRange (
    VOID
);

BOOLEAN IsTopSwapOn(
    VOID
);

VOID  SetTopSwap(
    IN BOOLEAN                      On
);

EFI_STATUS ReadSpiDescriptor (
    IN UINT8                SectionSelect,
    IN UINT8                SectionIndex,
    OUT UINT32              *SectionData
);


#ifdef __cplusplus
}
#endif
#endif

