//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file RecoveryControl.c
    This file contains code to install ppi for Nvme or Rst drivers
    in the PEI stage

*/

#include <Token.h>
#include <Uefi.h>
#include <PiPei.h>
#include <IndustryStandard/Pci.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PeiServicesLib.h>
#include <Sb.h>

EFI_STATUS
EFIAPI
RecoveryControlEntryPoint (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_PEI_PPI_DESCRIPTOR  *PpiDescriptor;
    UINTN                   SataPciRegBase;
    EFI_GUID                *PpiGuid;
    EFI_STATUS              Status;

    SataPciRegBase = (UINTN)SB_PCIE_CFG_ADDRESS(SB_SATA_BUS, SB_SATA_DEV, SB_SATA_FUN, 0); 
    
    if ((MmioRead8(SataPciRegBase + PCI_CLASSCODE_OFFSET + 2) == PCI_CLASS_MASS_STORAGE) && \
        (MmioRead8(SataPciRegBase + PCI_CLASSCODE_OFFSET + 1) == PCI_CLASS_MASS_STORAGE_RAID)) {
        PpiGuid  = &gAmiReadyForRstResourcePpiGuid;
        DEBUG((DEBUG_INFO, "[RecoveryControlEntryPoint] Install ReadyForRstResourcePpi:"));
    } else {
        PpiGuid  = &gAmiReadyForRecoveryDeviceExecutionPpiGuid;
        DEBUG((DEBUG_INFO, "[RecoveryControlEntryPoint] Install ReadyForRecoveryDeviceExecutionPpi:"));
    }
    
    PpiDescriptor = AllocatePool(sizeof(EFI_PEI_PPI_DESCRIPTOR));
    if (PpiDescriptor == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    PpiDescriptor->Guid  = PpiGuid;
    PpiDescriptor->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    PpiDescriptor->Ppi   = NULL;
    Status = PeiServicesInstallPpi(PpiDescriptor);
    DEBUG((DEBUG_INFO, " %r.\n", Status));  
    return Status;
}
