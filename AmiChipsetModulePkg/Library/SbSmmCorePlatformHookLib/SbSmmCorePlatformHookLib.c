//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbSmmCorePlatformHookLib.c
    This file contains code for South Bridge SMM Core Platform Hook

*/

#include <Library/SmmCorePlatformHookLib.h>
#include <Token.h>
#include <Library/AmiSmmLib.h>


/**
    Performs South Bridge specific tasks before/after invoking registered SMI 
    handlers.

    @param SaveContext - TRUE = Save / FALSE = Restore

    @retval EFI_SUCCESS - The South Bridge platform hook completes 
                          successfully.

**/
VOID
SbPlatformHookBeforeAfterSmmDispatch (
    IN BOOLEAN        SaveContext
    )
{
    SbSmmSaveRestoreStates (SaveContext);
}

