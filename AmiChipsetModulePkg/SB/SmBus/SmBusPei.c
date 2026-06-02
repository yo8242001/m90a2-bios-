//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SmBusPei.c
    SMBUS driver PEI functions implementation

*/

#include <Library/DebugLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/PeimEntryPoint.h>
#include <Library/PcdLib.h>
#if FixedPcdGetBool(PcdSmbusArpSupport) == 0x1
#include <AmiPeiSmbusLib.h>
#include "SmBusPei.h"

static 
EFI_PEI_NOTIFY_DESCRIPTOR SmbusArpList[] = {
  {EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK |  EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiPeiSmbus2PpiGuid,
    SmbusArpBeforeMrc
  },
};
#endif

#if FixedPcdGetBool(PcdSmbusArpSupport) == 0x1
/**
    Call ArpDevice to check if Smbus slave address conflicts after installing gEfiPeiSmbus2PpiGuid before MRC.
    
    @param PeiServices      An indirect pointer to the EFI_PEI_SERVICES table published by the PEI Foundation
    @param NotifyDescriptor Address of the notification descriptor data structure.
    @param Ppi              Address of the PPI that was installed.

    @retval EFI_SUCCESS     Call ArpDevice successfully.         
    @return if not EFI_SUCESS, Fail to locate gEfiPeiSmbus2PpiGuid or Fail to Call ArpDevice.

**/
EFI_STATUS
EFIAPI
SmbusArpBeforeMrc(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS             Status;
    EFI_PEI_SMBUS2_PPI     *SmbusPpi;

    Status = (*PeiServices)->LocatePpi (PeiServices, &gEfiPeiSmbus2PpiGuid, 0, NULL, (VOID **) &SmbusPpi);
    if(!EFI_ERROR (Status)){
        Status = SmbusPpi->ArpDevice(SmbusPpi, TRUE, NULL, NULL);
    }
    return Status;
}
#endif

/**
    SMBUS driver PEI entry point

    @param FileHandle  - File handle from which the image was loaded
    @param PeiServices - Pointer to the PEI services table

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/
EFI_STATUS
EFIAPI
SmBusPeiEntryPoint(
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
#if FixedPcdGetBool(PcdSmbusArpSupport) == 0x1
    (*PeiServices)->NotifyPpi(PeiServices, SmbusArpList);
#endif
      
    return EFI_SUCCESS;
}

