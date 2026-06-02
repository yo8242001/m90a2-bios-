//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtCompatiblity.c

**/
#include <Protocol/AmtCompatiblity.h>

EFI_GUID gMbpWrapperProtocolGuid = MBP_WRAP_PROTOCOL_GUID;


/**
    This function is the entry point for this DXE driver. It implements
    Change the MBP protocol guid by OEM

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/

EFI_STATUS
EFIAPI
AmtCompatiblityEntry (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
  )
{
    ME_BIOS_PAYLOAD_HOB    *MbpHob;
    EFI_HANDLE             Handle = NULL;
    EFI_STATUS             Status;

    //
    // Get Mbp Protocol
    //
    MbpHob = GetFirstGuidHob (&gMeBiosPayloadHobGuid);

    if (MbpHob != NULL) {

        Status = gBS->InstallMultipleProtocolInterfaces (
                        &Handle,
                        &gMbpWrapperProtocolGuid,
                        &MbpHob->MeBiosPayload,
                        NULL
                        );
        if (EFI_ERROR (Status)) {
          DEBUG ((DEBUG_ERROR, "MBP data protocol install failed, Status is %r \n", Status));
        }
    }
return EFI_SUCCESS;
}

