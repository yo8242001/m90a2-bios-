//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PcieSetup.c
    This file contains PCIE Setup Routines

**/

#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Guid/MdeModuleHii.h>
#include <Library/BaseLib.h>
#include <SetupPrivate.h>
#include "AmiSetupPrivate.h"


/**
    This function validates the PcieImrRpSelection setup value

    @param[in] AMI_HII_CALLBACK_PARAMETERS  *CallbackValues

    @retval EFI_SUCCESS        Call Back Function executed successfully
**/
EFI_STATUS
EFIAPI
PcieImrCallBackFunction (
    IN AMI_HII_CALLBACK_PARAMETERS          *CallbackValues
    )
{
    EFI_BROWSER_ACTION      Action;
    EFI_QUESTION_ID         KeyValue;
    EFI_IFR_TYPE_VALUE      *Value;
    UINTN                   VarSize;
    SI_SETUP                *SiSetup;
    UINT8                   MaxImrRpIndex;

    Action    = CallbackValues->Action;
    KeyValue  = CallbackValues->QuestionId;
    Value     = CallbackValues->Value;

    if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
        return EFI_UNSUPPORTED;
    }

    VarSize = sizeof (SI_SETUP);
    SiSetup = AllocatePool (VarSize);
    if (SiSetup == NULL) {
        return EFI_UNSUPPORTED;
    }

    // GetBrowserData by VarStore Name (Setup)
    if (!HiiGetBrowserData (&gSiSetupVariableGuid, L"SiSetup", VarSize, (UINT8 *) SiSetup)) {
        FreePool (SiSetup);
        return EFI_UNSUPPORTED;
    }

    switch (SiSetup->PcieImrRpLocation) {
        case 1:
            MaxImrRpIndex = 23;
            break;

        case 2:
            MaxImrRpIndex = 3;
            break;

        default:
            return EFI_UNSUPPORTED;
    }

    if (Value->u8 > MaxImrRpIndex) {
        Value->u8 = MaxImrRpIndex;
    }

    FreePool (SiSetup);

    return EFI_SUCCESS;
}

/**
    Initialize PCIE strings.

    @param[in] EFI_EVENT    Event
    @param[in] VOID         *Context
**/
VOID
InitPcieInfo (
    IN EFI_EVENT Event,
    IN VOID      *Context
    )
{
    AmiSetupRegisterCallbackHandler (KEY_PcieImrRpSelection, PcieImrCallBackFunction);
}
