//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiPciPlatform.h
    AMI Pci Platform header file

**/
#ifndef _AMI_PCI_PLATFORM_H_
#define _AMI_PCI_PLATFORM_H_

#include <PiDxe.h>
#include <Edk2PciHostBridge.h>
#include <PciRootBridge.h>
#include <PciHostResource.h>
#include <Protocol/PciPlatform.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/PciHostBridgeLib.h>
#include <Library/PciAccessCspLib.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS
EFIAPI
PhaseNotify(
    IN  EFI_PCI_PLATFORM_PROTOCOL                     *This,
    IN  EFI_HANDLE                                    HostBridge,
    IN  EFI_PCI_HOST_BRIDGE_RESOURCE_ALLOCATION_PHASE Phase,
    IN  EFI_PCI_CHIPSET_EXECUTION_PHASE               ChipsetPhase
);

EFI_STATUS
EFIAPI
PlatformPrepController(
    IN EFI_PCI_PLATFORM_PROTOCOL                      *This,
    IN  EFI_HANDLE                                    HostBridge,
    IN  EFI_HANDLE                                    RootBridge,
    IN  EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_PCI_ADDRESS   PciAddress,
    IN  EFI_PCI_CONTROLLER_RESOURCE_ALLOCATION_PHASE  Phase,
    IN  EFI_PCI_CHIPSET_EXECUTION_PHASE               ChipsetPhase
);

EFI_STATUS
EFIAPI    
GetPlatformPolicy(
    IN CONST EFI_PCI_PLATFORM_PROTOCOL                *This,
    OUT EFI_PCI_PLATFORM_POLICY                       *PciPolicy
);

EFI_STATUS
EFIAPI
GetPciRom(
    IN CONST EFI_PCI_PLATFORM_PROTOCOL                *This,
    IN EFI_HANDLE                                     PciHandle,
    OUT  VOID                                         **RomImage,
    OUT  UINTN                                        *RomSize
);

#endif

