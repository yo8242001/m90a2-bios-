//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbSetup.c
    South Bridge Setup Routines

**/

#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <SetupVariable.h>
#include <Library/HiiLib.h>
#include <Library/MemoryAllocationLib.h>
//
// Print primitives
//
#define LEFT_JUSTIFY  0x01
#define PREFIX_SIGN   0x02
#define PREFIX_BLANK  0x04
#define COMMA_TYPE    0x08
#define LONG_TYPE     0x10
#define PREFIX_ZERO   0x20

/**

    @param HiiHandle IN UINT16 Class

    @retval VOID

**/
VOID InitSbStrings(IN EFI_HII_HANDLE HiiHandle, IN UINT16 Class)
{

}


EFI_STATUS
EFIAPI
SbSetupCallback (
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16         Class, 
    IN UINT16         SubClass, 
    IN UINT16         Key
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SA_SETUP                SaSetup;
    UINTN                   BufferSize = sizeof(SA_SETUP);
    CALLBACK_PARAMETERS     *Callback;
  
    Callback = GetCallbackParameters();
    if (!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    if (!HiiGetBrowserData(
               &gSaSetupVariableGuid, L"SaSetup",
               BufferSize, (UINT8*) &SaSetup
               ))
        return EFI_NOT_FOUND;
    
    switch (Key) {
        case SB_CRID_KEY:
           // Sync up value of PchEnableCrid to EnableNbCrid.
            SaSetup.CridEnable = Callback->Value->u8;
           break;     
    }

    if(!HiiSetBrowserData(
               &gSaSetupVariableGuid, L"SaSetup", 
               BufferSize, (UINT8 *) &SaSetup, NULL
               )){
        Status = EFI_NOT_FOUND;
        ASSERT_EFI_ERROR(Status);
    }

    return Status;
}
