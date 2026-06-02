//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspUsbPeiLib.c
    AmiCspUsbPei Library implementation

*/
#include <Token.h>
#include <PiPei.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>

EFI_STATUS
EFIAPI
AmiCspUsbPeiLibConstructor(
    IN EFI_PEI_FILE_HANDLE        FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
#if defined (USB_PEI_EDKII_IOMMU_PPI_SUPPORT) && (USB_PEI_EDKII_IOMMU_PPI_SUPPORT == 1)
    if ((PcdGet8(PcdVTdPolicyPropertyMask) & BIT0) == 0) {
        PcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, AmiPcdUsbPeiEdkiiIommuPpiSupport, FALSE);
    } else {
        PcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, AmiPcdUsbPeiEdkiiIommuPpiSupport, TRUE);
    }
#endif
    
    return EFI_SUCCESS;
}

