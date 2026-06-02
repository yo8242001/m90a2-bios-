//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiI2cEnumerate.h


**/

#ifndef __AMI_I2C_ENUMERATE_H__
#define __AMI_I2C_ENUMERATE_H__

#include <Pi/PiI2c.h>
#include <Protocol/I2cEnumerate.h>
#include <Protocol/AmiI2cDevicePolicy.h>

typedef struct {
    EFI_I2C_ENUMERATE_PROTOCOL          I2cEnumerateProtocol;
    AMI_I2C_DEVICE_POLICY_PROTOCOL      *I2cDevicePolicy;
} AMI_I2C_ENUMERATE_CONTEXT;;

#define AMI_I2C_ENUMERATE_CONTEXT_FROM_THIS(a) \
    BASE_CR(a, AMI_I2C_ENUMERATE_CONTEXT, I2cEnumerateProtocol)

#endif  //  __AMI_I2C_ENUMERATE_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
