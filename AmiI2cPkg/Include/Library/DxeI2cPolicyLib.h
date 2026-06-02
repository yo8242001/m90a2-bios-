//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file DxeI2cPolicyLib.h
  I2C Bus Configuration Management Protocol as defined in the PI 1.3 specification.

**/

#ifndef __I2C_POLICY_LIB_H__
#define __I2C_POLICY_LIB_H__

#include <Pi/PiI2c.h>


#define DELAY_5MS		5000
#define DELAY_10MS		10000
#define DELAY_100MS		100000

#define LOW_VOLT		0x00
#define HIGH_VOLT		0x01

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
    IN    EFI_I2C_DEVICE              *Device
    );

/**
    I2c Device hardware reset.

    @param[in]      Device      A pointer to points EFI_I2C_DEVICE instance.

    @retval EFI_SUCCESS - The function completed successfully

**/
EFI_STATUS
EFIAPI
I2cDeviceReset (
    IN    EFI_I2C_DEVICE    *Device
    );

#endif  //  __I2C_POLICY_LIB_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
