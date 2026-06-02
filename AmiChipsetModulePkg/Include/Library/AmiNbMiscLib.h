//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiNbMiscLib.h
  This file contains North Bridge chipset porting library Miscellaneous 
  functions and data structure definitions for both PEI & DXE stages.
  
*/

#ifndef __AMI_NB_MISC_LIB_H__
#define __AMI_NB_MISC_LIB_H__

#include <Uefi.h>
#include "Token.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    UINT8     ChannelNumber;  //< Zero based channel number.
    UINT8     DimmNumber;     //< Zero based DIMM number.
    UINT8     Rank;           //< Zero based rank number.
    UINT8     Bank;           //< Zero based bank number.
    UINT16    Cas;            //< Zero based CAS number.
    UINT32    Ras;            //< Zero based RAS number.
} NB_ADDRESS_DECODE;

VOID NbResetCpuOnly (
    VOID
);

UINT32 NBGetTsegBase (
    VOID
);

BOOLEAN NbCheckVtdSupport (
    VOID
);

BOOLEAN NbIsDualChannel (
    IN UINT8                MemoryChannelType
);

EFI_STATUS NbLockPavpc (
    IN BOOLEAN              MODE
);

EFI_STATUS NbGetDimmLocInfo (
    IN CONST UINTN          MemoryAddr,
    OUT NB_ADDRESS_DECODE   *NbAddressDecode
);

UINT32 NbFindCapPtr(
    IN UINT64               PciAddress,
    IN UINT8                CapId
);

VOID NbRetrainLinkPciDevice (
    IN UINT8                PciBus,
    IN UINT8                PciDev,
    IN UINT8                PciFun,
    IN UINT8                CapPtr
);

EFI_STATUS 
EFIAPI
NBProtectedPciDevice (
    IN VOID              *This,
    IN UINTN             *Function,
    IN OUT VOID          *ParameterBlock
);

EFI_STATUS 
EFIAPI
NBProgramPciDevice (
    IN VOID              *This,
    IN UINTN             *Function,
    IN OUT VOID          *ParameterBlock
);

EFI_STATUS 
EFIAPI
NBUpdatePciDeviceAttributes (
    IN VOID              *This,
    IN UINTN             *Function,
    IN OUT VOID          *ParameterBlock
);

#ifdef __cplusplus
}
#endif
#endif

