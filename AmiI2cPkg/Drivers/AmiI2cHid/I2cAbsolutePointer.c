//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cAbsolutePointer.c
    AMI I2C Absolute Device support implementation

**/
#include "AmiI2cHid.h"

/**
    Configure the absolute device during HID absolute driver binding start.

    @param[in] This - Ami Hid IO protocol.

    @retval EFI_SUCCESS   Configure successfully.
    @retval OTHERS        Configure failed.

**/
EFI_STATUS
EFIAPI
I2cConfigureAbsDevice (
    IN  AMI_HID_IO    *This
    )
{
    return EFI_SUCCESS;
}
/**
    Shutdown I2c Abs device during HID absolute driver binding stop.

    @param[in] This - Ami Hid IO protocol.

    @retval EFI_SUCCESS   Shutdown successfully.
    @retval OTHERS        Shutdown failed.

**/

EFI_STATUS
EFIAPI
I2cShutdownAbsDevice (
    IN  AMI_HID_IO    *This
    )
{
    return EFI_SUCCESS;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
