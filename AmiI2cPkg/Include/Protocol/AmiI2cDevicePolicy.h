//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cDevicePolicy.h


**/

#ifndef __AMI_I2C_DEVICE_POLICY_PROTOCOL_H__
#define __AMI_I2C_DEVICE_POLICY_PROTOCOL_H__
#include <Pi/PiI2c.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>

#define AMI_I2C_DEVICE_POLICY_PROTOCOL_GUID { 0x223C5153, 0x6FF2, 0x4A12, { 0xBE, 0x4F, 0x13, 0xC5, 0x50, 0x67, 0xFB, 0x5E } }

typedef struct _AMI_I2C_DEVICE_POLICY_PROTOCOL AMI_I2C_DEVICE_POLICY_PROTOCOL;

/**

    According I2C specification, all device followed this specification
    Must have INT pin. This function return INT status.

    @param[in]      I2cDevice      A pointer to points EFI_I2C_DEVICE instance.

    @retval FALSE INT pin is high, device haven't data
    @retval TRUE  INT pin is low, device have data

**/
typedef
BOOLEAN
(EFIAPI *GET_I2C_INTRRUPT_STATUS) (
    IN    EFI_I2C_DEVICE              *I2cDevice
    );

/**
    I2c Device hardware reset.

    @param[in]      I2cDevice      A pointer to points EFI_I2C_DEVICE instance.

    @retval EFI_SUCCESS - The function completed successfully

**/
typedef
EFI_STATUS
(EFIAPI *I2C_DEVICE_RESET) (
    IN    EFI_I2C_DEVICE              *I2cDevice
);


typedef struct  {
    UINTN                   Signature;
    LIST_ENTRY              ListNode;
    UINT32                  I2cControllerIndex;
    EFI_I2C_DEVICE          I2cDevice;
    EFI_GUID                DeviceGuid;
    UINT32                  I2cSlaveAddr;
    UINT16                  HidAddress;
    GET_I2C_INTRRUPT_STATUS GetI2cInterruptStatus;
    I2C_DEVICE_RESET        I2cDeviceReset;
} AMI_I2C_DEVICE;

#define AMI_I2C_DEV_SIGNATURE  SIGNATURE_32('I','2','C','d')

#define AMI_I2C_DEV_FROM_THIS(a,b) \
    CR(a, AMI_I2C_DEVICE, b, AMI_I2C_DEV_SIGNATURE)


/**

    Add I2c device

    @param[in]  This                  AMI_I2C_DEVICE_POLICY_PROTOCOL
    @param[in]  DeviceGuid            The I2c device guid.
    @param[in]  ControllerIndex       The I2c device is under which controller index.
    @param[in]  BusConfiguration      The I2c device bus speed configuration.
    @param[in]  SlaveAddress          I2c slave address.
    @param[in]  HidAddress            An hid address

    @retval EFI_SUCCESS               Add the device to the list successfully.
    @retval EFI_INVALID_PARAMETER     The DeviceGuid is invalid.
    @retval EFI_OUT_OF_RESOURCES      Failed to allocate the resource for new devcie.

**/
typedef
EFI_STATUS
(EFIAPI *ADD_I2C_DEVICE) (
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid,
    IN      UINT32                          ControllerIndex,
    IN      UINT32                          BusConfiguration,
    IN      UINT32                          SlaveAddress,
    IN      UINT16                          HidAddress,
    IN      GET_I2C_INTRRUPT_STATUS         GetI2cIntFn,
    IN      I2C_DEVICE_RESET                I2cDevResetFn
    );

/**

    Remove I2c device

    @param[in]  This                  AMI_I2C_DEVICE_POLICY_PROTOCOL
    @param[in]  DeviceGuid            The I2c device guid.

    @retval EFI_SUCCESS               Add the device to the list successfully.
    @retval EFI_NOT_FOUND             The specific device can not found.

**/
typedef
EFI_STATUS
(EFIAPI *REMOVE_I2C_DEVICE) (
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid
    );


/**

    Get I2c device by specific guid.

    @param[in]  This                  I2c device policy protocol
    @param[in]  DeviceGuid            I2c Devcie guid
    @param[in out]  I2cDevice        A pointer to pointed EFI_I2C_DEVICE instance.


    @retval EFI_SUCCESS               Get the I2c devcie successfully.
    @retval EFI_NOT_FOUND             Can not find the match I2c device by Device guid.

**/
typedef
EFI_STATUS
(EFIAPI *GET_I2C_DEVICE) (
    IN      AMI_I2C_DEVICE_POLICY_PROTOCOL  *This,
    IN      EFI_GUID                        *DeviceGuid,
    IN OUT  EFI_I2C_DEVICE                  **I2cDevice
    );


struct _AMI_I2C_DEVICE_POLICY_PROTOCOL {
    ADD_I2C_DEVICE                   AddI2cDevice;
    REMOVE_I2C_DEVICE                RemoveI2cDevice;
    GET_I2C_DEVICE                   GetI2cDevice;
    LIST_ENTRY                       I2cDeviceList;
};

extern EFI_GUID gAmiI2cDevicePolicyProtocolGuid;

#endif  //  __AMI_I2C_DEVICE_POLICY_PROTOCOL_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
