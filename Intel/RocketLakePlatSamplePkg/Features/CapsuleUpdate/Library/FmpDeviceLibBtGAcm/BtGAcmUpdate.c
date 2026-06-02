/** @file
  SetImage instance to update Microcode.

  Caution: This module requires additional review when modified.
  This module will have external input - uCode capsule image.
  This external input must be validated carefully to avoid security issue like
  buffer overflow, integer overflow.

  MicrocodeWrite() and VerifyMicrocode() will receive untrusted input and do basic validation.

  Copyright (c) 2016 - 2018, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/

#include <Token.h>
#include <Protocol/FirmwareManagement.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/FlashUcAcmLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>



/**
    Write BtGAcm.
    
    Caution: This function may receive untrusted input.
    
    @param[in]   Image               The BtGAcm image buffer.
    @param[in]   ImageSize           The size of BtGAcm image buffer in bytes.
    @param[in]   Progress            A function used by the driver to report the
                                     progress of the firmware update.
    
    @retval EFI_SUCCESS              The BtGAcm image is updated successfully.
    @retval Others                   The BtGAcm image is updated failed.
**/
EFI_STATUS
EFIAPI
BtGAcmWrite (
    IN  VOID                                          *Image,
    IN  UINTN                                         ImageSize,
    IN  EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS Progress
    )
{
    EFI_STATUS      Status;

    Progress(50);
    Status = AmiUcAcmFmpFlashWrite (
                (EFI_PHYSICAL_ADDRESS)FV_BOOT_GUARD_ACM_BASE,
                Image,
                (UINTN)MODIFY_ACMSIZE,
                2
                );
    return Status;
}
