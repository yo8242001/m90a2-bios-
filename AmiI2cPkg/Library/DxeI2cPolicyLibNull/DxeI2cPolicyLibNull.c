//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file DxeI2cPolicyLibNull.c
    It is NULL lib for chipset porting.

**/

#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DxeI2cPolicyLib.h>

/**

    According HID over I2C specification, all device followed this specification
    Must have INT pin. This function return INT status.

    @param[in]      Device      A pointer to points EFI_I2C_DEVICE instance.

    @retval FALSE INT pin is high, device haven't data
    @retval TRUE  INT pin is low, device have data

**/
BOOLEAN
EFIAPI
GetI2cIntrruptStatus (
    IN    EFI_I2C_DEVICE    *Device
)
{
    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev1Guid)) {
        return FALSE;
    }

    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev2Guid)) {
        return FALSE;
    }

    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev3Guid)) {
        return FALSE;
    }

    return FALSE;
}

/**
    I2c Device hardware reset.

    @param[in]      Device      A pointer to points EFI_I2C_DEVICE instance.

    @retval EFI_SUCCESS - The function completed successfully

**/
EFI_STATUS
EFIAPI
I2cDeviceReset (
    IN    EFI_I2C_DEVICE    *Device
)
{
    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev1Guid)) {
        DEBUG((DEBUG_INFO,"Reset I2c Device 1\n"));
    }

    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev2Guid)) {
        DEBUG((DEBUG_INFO,"Reset I2c Device 2\n"));
    }

    if (CompareGuid (Device->DeviceGuid, &gAmiI2cDev3Guid)) {
        DEBUG((DEBUG_INFO,"Reset I2c Device 3\n"));
    }

    return EFI_SUCCESS;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
