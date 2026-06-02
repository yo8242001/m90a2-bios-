//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file RtErrorLoggingHookLib.c
    RtErrorLogging Hook Lib.
**/
//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <Library/SmmCorePlatformHookLib.h>
#include <Library/IoLib.h>
#include <Token.h>
#include <Sb.h>
#include <Guid/Rtc.h>

/**
    Performs RtErrorlogging specific tasks before invoking registered SMI
    handlers.

    @param BeforeFlag  - BOOLEAN
    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
RtErrorloggingHookBeforeAfterSmmDispatch ( 
   IN BOOLEAN BeforeFlag
)
{
    // clear bit 7 of port 70h to make sure NMI_EN is enabled.
    IoWrite8(0x70,IoRead8(0x74));
    
    return EFI_SUCCESS;
}

