//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file
  I2C Bus Configuration Management Protocol as defined in the PI 1.3 specification.

**/

#ifndef __AMI_I2C_PROTOCOL_H__
#define __AMI_I2C_PROTOCOL_H__

#include <Library/DebugLib.h>
#include <Protocol/DevicePath.h>
#include <Pi/PiI2c.h>
#include <Protocol/AmiI2cHcOperation.h>
#include <Protocol/I2cBusConfigurationManagement.h>
#include <Protocol/I2cMaster.h>
#include <AmiI2cEnumerate.h>

#define AMI_I2C_HOST_DEVICE_PATH_GUID  \
    { 0xB1B8B47D, 0xA43C, 0x4F13, { 0xBA, 0xA5, 0x22, 0x23, 0x40, 0xE5, 0x1E, 0x30 } }

#define AMI_I2C_BUS_CONFN_MGMT_SERVICE_BINDING_PROTOCOL_GUID \
    { 0x83899F0B, 0xC087, 0x4538, { 0x8D, 0x5E, 0xB8, 0x2B, 0x41, 0x2E, 0xD5, 0xB1 } }

#define AMI_I2C_MASTER_SERVICE_BINDING_PROTOCOL_GUID \
    { 0x72C8B294, 0x1CD0, 0x47E5, { 0xA4, 0x7F, 0x40, 0xC0, 0xE5, 0xD4, 0x53, 0x18 } }


typedef struct _AMI_I2C_SERVICE_BINDING AMI_I2C_SERVICE_BINDING;

typedef struct {
    VENDOR_DEVICE_PATH              DevicePath;
    UINTN                           I2cBusConfiguration;
    UINTN                           I2cControllerIndex;
    UINT8                           Connect;
} AMI_I2C_HOST_DEVICE_PATH;

typedef struct {
    AMI_I2C_HOST_DEVICE_PATH          I2cHostDevicePath;
    EFI_DEVICE_PATH_PROTOCOL          End;
} AMI_I2C_HOST_DEVICE_PATH_EX;

struct _AMI_I2C_SERVICE_BINDING {
    UINT32                                          Signature;
    EFI_I2C_MASTER_PROTOCOL                         I2cMasterProtocol;
    AMI_I2C_HOST_DEVICE_PATH                        *I2cHostDevicePath;
    EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL   I2cBusConfMgmtProtocol;
    AMI_I2C_ENUMERATE_CONTEXT                       I2cEnumerateContext;
    AMI_I2C_HC_OPERATION_PROTOCOL                   *I2cHcOperationProtocol;
};

#define AMI_I2C_SRV_SIGNATURE       SIGNATURE_32 ('i', '2', 'c', 's')

#define AMI_I2C_SERVICE_BINDING_FROM_THIS(a) \
    CR (a, AMI_I2C_SERVICE_BINDING, I2cMasterProtocol, AMI_I2C_SRV_SIGNATURE)

#define AMI_I2C_SERVICE_BINDING_FROM_BUS_CONF_MGMT_PROTOCOL(a) \
    CR (a, AMI_I2C_SERVICE_BINDING, I2cBusConfMgmtProtocol, AMI_I2C_SRV_SIGNATURE)

#define AMI_I2C_SERVICE_BINDING_FROM_ENUMERATE_CONTEXT(a) \
    CR (a, AMI_I2C_SERVICE_BINDING, I2cEnumerateContext, AMI_I2C_SRV_SIGNATURE)


extern EFI_GUID     gAmiI2cHostDevicePathGuid;
extern EFI_GUID     gAmiI2cBusConfnMgmtServiceBindingProtocolGuid;
extern EFI_GUID     gAmiI2cMasterServiceBindingProtocolGuid;

#endif  //  __AMI_I2C_PROTOCOL_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
