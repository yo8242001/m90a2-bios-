//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **

//******************************************************************************
// $Header:\LenovoModulePkg\Universal\LenovoSetup\Callback\LemKeyboardLayoutCallback.c   
//
// $Revision: 1 $
//
// $Date: 2013/10/17 13:38:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoModulePkg\Universal\LenovoSetup\Callback\LemKeyboardLayoutCallback.c $
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LemSecureBootCallback.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <Setup.h>
#include <AutoId.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/HiiDatabase.h>
#include <Protocol/HiiConfigAccess.h>
#include <Library/HiiLib.h>
#include <Library/BaseLib.h>
#include <Uefi/UefiBaseType.h>
#include <Library/DebugLib.h>
#include <Library/AmiSetupLibrary.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern
EFI_HII_DATABASE_PROTOCOL *gHiiDatabase;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static EFI_GUID *gKeyboardLayoutGuidBuffer = NULL;


#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT
/**
 * Function to handle change in Keyboard layout in Setup.
 * 
 *  @param        CallbackValues
 *  
 *  @return       EFI_STATUS
**/
EFI_STATUS 
LemKeyBoardSetupQuestionChangedCallback(
  AMI_HII_CALLBACK_PARAMETERS *CallbackValues)
{
    EFI_STATUS Status = EFI_SUCCESS;
    SETUP_DATA SetupData;
    EFI_GUID SetupGuid = SETUP_GUID;
    UINTN BufferSize = sizeof(SETUP_DATA);
    BOOLEAN RequestStatus = TRUE;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"\n LemKeyBoardSetupQuestionChangedCallback Action :%x", CallbackValues->Action));
    
    if(CallbackValues->Action == EFI_BROWSER_ACTION_CHANGED || \
            CallbackValues->Action == EFI_BROWSER_ACTION_RETRIEVE || \
            CallbackValues->Action == EFI_BROWSER_ACTION_FORM_CLOSE )
    {
        RequestStatus = HiiGetBrowserData(&SetupGuid,\
                            L"Setup",\
                            BufferSize,\
                            (UINT8*)&SetupData);
        if (RequestStatus == TRUE)
        {
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
            Status = gHiiDatabase->SetKeyboardLayout(gHiiDatabase,\
                        &(gKeyboardLayoutGuidBuffer[SetupData.KeyboardSelection]));
            LEM_DEBUG((DEBUG_VERBOSE,"\n New KeyboardLayout :%d, Set Status :%r", \
                        SetupData.KeyboardSelection,Status));
            ASSERT_EFI_ERROR(Status);
#endif
        }
    }
    
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#else
    // Handle load default operation.
    if (CallbackValues->Action == EFI_BROWSER_ACTION_DEFAULT_STANDARD) {
        // Load the the first keyboard layout as default one.
        CallbackValues->Value->u8 = 0;
        Status = gHiiDatabase->SetKeyboardLayout(gHiiDatabase,\
                                &(gKeyboardLayoutGuidBuffer[0]));
        ASSERT_EFI_ERROR(Status);
        
        LEM_DEBUG((DEBUG_VERBOSE,"\n Default SetKeyboardLayout Status :%r", Status));
    }
#endif
    
    return Status;
}

/**
 * Initialization function executed from the Setup eModule. This function is only used 
 * to register the StringInitialization and the Callback on changing of the setup question.
 * 
 *  @param        VOID
 *  
 *  @return       VOID
**/
VOID LemKeyboardCallbackInitializers(VOID)
{
    EFI_STATUS Status;
    UINT16 LayoutGuidBufferLength = 0;
    
    if(gHiiDatabase == NULL) {
        Status = gBS->LocateProtocol(&gEfiHiiDatabaseProtocolGuid, \
                                    NULL, \
                                    (VOID**)&gHiiDatabase);
        if (EFI_ERROR(Status)) {
            return;
        }
    }
    Status = gHiiDatabase->FindKeyboardLayouts(gHiiDatabase, \
                                &LayoutGuidBufferLength, \
                                gKeyboardLayoutGuidBuffer);
    if (Status == EFI_BUFFER_TOO_SMALL) {
        Status = gBS->AllocatePool(EfiBootServicesData, \
                                LayoutGuidBufferLength, 
                                (VOID**)&gKeyboardLayoutGuidBuffer);
        ASSERT_EFI_ERROR(Status);
        if (EFI_ERROR(Status)) {
            return;
        }
        Status = gHiiDatabase->FindKeyboardLayouts(gHiiDatabase,\
                            &LayoutGuidBufferLength,\
                            gKeyboardLayoutGuidBuffer);
        if (EFI_ERROR(Status)) {
            return;
        }
    }
    Status = AmiSetupRegisterCallbackHandler( \
                NOTIFY_KEYBOARD_LANGUAGE_CHANGE_KEY,\
                LemKeyBoardSetupQuestionChangedCallback);
    if(EFI_ERROR(Status)) {
        LEM_DEBUG((DEBUG_VERBOSE,"\n Error registering LEM KeyboardLayout callback "));
    }
    LEM_DEBUG((DEBUG_VERBOSE,"\n AmiSetupRegisterCallbackHandler Status:%r\n", Status));
}
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
