//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file DxeI2cBdsLib.c
    Connect I2c host controller by gAmiI2cHcOperationProtocolGuid during BDS phase.

**/

#include <AmiI2c.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>

/**
 * Function that attempts to connect Ami I2c Host
 */
VOID
EFIAPI
ConnectAmiI2cHost (
    VOID
    )
{
    EFI_STATUS                Status;
    UINTN                     Index;
    UINTN                     HandleCount;
    EFI_HANDLE                *HandleBuffer;
    AMI_I2C_HOST_DEVICE_PATH  *I2cHostDp;

    //
    // Connect I2c host device path.
    //
    Status = gBS->LocateHandleBuffer (
            ByProtocol,
            &gAmiI2cHcOperationProtocolGuid,
            NULL,
            &HandleCount,
            &HandleBuffer
            );

    if (!EFI_ERROR (Status)) {
        for(Index = 0; Index < HandleCount; Index++) {
            Status = gBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiDevicePathProtocolGuid,
                    (VOID **) &I2cHostDp
                    );
            if (!EFI_ERROR(Status)) {
                Status = (I2cHostDp->DevicePath.Header.Type == HARDWARE_DEVICE_PATH &&
                        I2cHostDp->DevicePath.Header.SubType == HW_VENDOR_DP) ? EFI_SUCCESS : EFI_UNSUPPORTED;

                if (!EFI_ERROR(Status)) {
                    if (CompareGuid (&I2cHostDp->DevicePath.Guid, &gAmiI2cHostDevicePathGuid)) {
                        I2cHostDp->Connect = TRUE;
                        gBS->ConnectController(HandleBuffer[Index], NULL, NULL, TRUE);
                    }
                }
            }
        }
    }

    gBS->FreePool(HandleBuffer);
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
