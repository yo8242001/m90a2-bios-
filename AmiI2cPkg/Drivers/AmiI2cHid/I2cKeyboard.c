//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cKeyboard.c
    AMI I2C Keyboard support implementation

**/
#include "AmiI2cHid.h"

/**
    Configure I2c Keyboard device during HID keyboard driver binding start.

    @param[in] This - Ami Hid IO protocol.

    @retval EFI_SUCCESS   Configure successfully.
    @retval OTHERS        Configure failed.

**/

EFI_STATUS
EFIAPI
I2cConfigureKeyboardDevice (
    IN  AMI_HID_IO    *This
    )
{
    return EFI_SUCCESS;
}


/**
    Shutdown I2c Keyboard device during HID keyboard driver binding stop.

    @param[in] This - Ami Hid IO protocol.

    @retval EFI_SUCCESS   Shutdown successfully.
    @retval OTHERS        Shutdown failed.

**/

EFI_STATUS
EFIAPI
I2cShutdownKeyboardDevice (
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
