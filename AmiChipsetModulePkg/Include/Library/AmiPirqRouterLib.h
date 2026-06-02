//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiPirqRouterLib.h
  This file contains South Bridge(LPC) chipset porting library Pirq Router 
  functions and data structure definitions for both PEI & DXE stages.
  
*/

#ifndef __AMI_PIRQ_ROUTER_LIB_H__
#define __AMI_PIRQ_ROUTER_LIB_H__

#include <PiDxe.h>
#include <Token.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/LegacyInterrupt.h>


#ifdef __cplusplus
extern "C" {
#endif

#if     CSM_SUPPORT
EFI_STATUS SbGenInitializeRouterRegisters(
    IN EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL *PciRBIo
);

UINT8 SBGen_GetPIRQIndex(
    IN UINT8 PIRQRegister
);

EFI_STATUS 
EFIAPI
SbGenReadPirq(
    IN EFI_LEGACY_INTERRUPT_PROTOCOL    *This,
    IN UINT8                            PirqNumber,
    OUT UINT8                           *PirqData 
);

EFI_STATUS 
EFIAPI
SbGenWritePirq(
    IN EFI_LEGACY_INTERRUPT_PROTOCOL    *This,
    IN UINT8                            PirqNumber,
    IN UINT8                            PirqData
);
#endif

#ifdef __cplusplus
}
#endif
#endif

