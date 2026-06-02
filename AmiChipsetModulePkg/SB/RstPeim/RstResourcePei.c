//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file RstResourcePei.c
    This file contains code to enumerate PCI resource for RST
    in the PEI stage

*/

#include <Token.h>
#include <Uefi.h>
#include <PiPei.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/AmiPeiPciEnumeration.h>
#include <Sb.h>


static EFI_PEI_PPI_DESCRIPTOR gReadyForRstPeimExecutionPpi = {
    (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
    &gAmiReadyForRstPeimExecutionPpiGuid, \
    NULL \
};


/**
    This function is to enumerate PCI device in PEI phase.

    @param PeiServices - Pointer to the PEI services table

    @retval Return Status based on errors that occurred during initialization.

**/
EFI_STATUS
EFIAPI
ExecutePeiPciEnumeration (
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS                    Status;
    AMI_PEI_PCI_ENUMERATION_PPI   *PeiPciEnumerationPpi;

    Status = PeiServicesLocatePpi(
                 &gAmiPeiPciEnumerationPpiGuid,
                 0,
                 NULL,
                 (VOID **)&PeiPciEnumerationPpi
                 );

    if(EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[ExecutePeiPciEnumeration] Unable to locate gAmiPeiPciEnumerationPpiGuid.\n"));
        return Status;
    }

    Status = PeiPciEnumerationPpi->InitDevices(PeiPciEnumerationPpi);
    DEBUG((DEBUG_INFO, "[ExecutePeiPciEnumeration] InitDevices: %r.\n", Status));
    return Status;
}

/**
    This function is the entry point for this PEI. This function
    initializes PCI Resource for RST.

    @param FileHandle - Handle of the file being invoked
    @param PeiServices - Pointer to the PEI services table

    @retval Return Status based on errors that occurred during initialization.

**/
EFI_STATUS
EFIAPI
RstResourcePeiEntryPoint (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS    Status;
    
    Status = ExecutePeiPciEnumeration(PeiServices);
    if (EFI_ERROR(Status)) {
        return Status;
    }
      
    Status = PeiServicesInstallPpi(&gReadyForRstPeimExecutionPpi);
      
    return Status;
}
