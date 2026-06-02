//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiBiosGuardFMPUpdateLib.c


*/

#include <Token.h>
#include <Base.h>
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiLib.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/FirmwareManagement.h>


//----------------------------------------------------------------------------

/**    
    This function is use to process Update FMP with BiosGuard bin
    
    @param Image - pointer to BiosGuard bin.
    @param ImageSize - size of the BiosGuard bin.
    @param Progress - option for show progress bar percentage.

    @retval  EFI_SUCCESS - Image is verify pass.
**/
EFI_STATUS
BiosGuardFMPUpdateProcess (
  IN  CONST VOID                                     *Image,
  IN  UINTN                                          ImageSize,
  IN  EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS  Progress
)
{
    return EFI_UNSUPPORTED;

}

