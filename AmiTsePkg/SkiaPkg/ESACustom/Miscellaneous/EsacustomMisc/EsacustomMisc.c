//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2019, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		EsaStrings.c
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

// For the string compatibility with binary builds
#include "Token.h"
#include <Setup.h>
#include <AutoId.h>
#include <AmiDxeLib.h>
#include <Library/UefiBootServicesTableLib.h>

#if LenovoSecureWipe_SUPPORT
#include <Protocol/LoadSecureWipeAppProtocol.h>
#endif
#if UefiDiagnostic_SUPPORT
#include <Protocol/LoadDiagnosticAppProtocol.h>
#endif
#if AssetQrCode_SUPPORT
#include <Protocol/LoadSmartAssetAppProtocol.h>
#endif

#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
#include <Protocol\LEMKeyboardLayoutProtocol.h>

static LEM_KEYBOARD_LAYOUT_PROTOCOL *gESACustom_LEMKeyboardLayoutProtocol = NULL;
#endif

UINT8 GetESABootOrderLayoutType()
{
#if ExBootSequence_SUPPORT
    return 1;
#else
    return 0;
#endif
}

#if !OVERRIDE_ESACustom_IsLEMKeyboardLayoutProtocolSupport
BOOLEAN ESACustom_IsLEMKeyboardLayoutProtocolSupport()
{
    BOOLEAN bSupport = FALSE;

#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
    if(gESACustom_LEMKeyboardLayoutProtocol == NULL)
    {
        EFI_STATUS Status = EFI_UNSUPPORTED;

        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoKeyboardLayoutProtocolGuid, (void *)NULL, (void **)&gESACustom_LEMKeyboardLayoutProtocol);
        if(EFI_ERROR(Status))
            return FALSE;
    }
    bSupport = gESACustom_LEMKeyboardLayoutProtocol->LenovoKeyboardLayoutSupported(gESACustom_LEMKeyboardLayoutProtocol);
#endif

    return bSupport;
}
#endif

UINTN ESACustom_GetKeyboardLayoutPlacedPageId()
{
#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
    return LEM_SECURITY_MAIN;
#else
    return MAIN_MAIN;
#endif
}

UINTN ESACustom_GetKeyboardLayoutQuestionId()
{
    UINTN QuestionID = 0;

#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
    QuestionID = NOTIFY_KEYBOARD_LANGUAGE_CHANGE_KEY;
#else
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
    QuestionID = NOTIFY_KEYBOARD_CHANGE_KEY;
#endif
#endif

    return QuestionID;
}

#if !OVERRIDE_ESACustom_LEMKBLProtocolLenovoGetSetupKeyboardLayout
EFI_STATUS ESACustom_LEMKBLProtocolLenovoGetSetupKeyboardLayout(UINT16 *SetupKeyboardSelection)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;

#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
    if(gESACustom_LEMKeyboardLayoutProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoKeyboardLayoutProtocolGuid, (void *)NULL, (void **)&gESACustom_LEMKeyboardLayoutProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    Status = gESACustom_LEMKeyboardLayoutProtocol->LenovoGetSetupKeyboardLayout(gESACustom_LEMKeyboardLayoutProtocol, SetupKeyboardSelection);
#endif

    return Status;
}
#endif

#if !OVERRIDE_ESACustom_LEMKBLProtocolSetKeyboardLayout
EFI_STATUS ESACustom_LEMKBLProtocolSetKeyboardLayout(UINT16 NewSelection, UINT16 *OldSelection)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;

#if ESACUSTOM_OEM_KEYBOARD_LAYOUT_SUPPORT
    if(gESACustom_LEMKeyboardLayoutProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoKeyboardLayoutProtocolGuid, (void *)NULL, (void **)&gESACustom_LEMKeyboardLayoutProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    Status = gESACustom_LEMKeyboardLayoutProtocol->LenovoSetKeyboardLayout(gESACustom_LEMKeyboardLayoutProtocol, NewSelection, OldSelection);
#endif

    return Status;
}
#endif

/**
    F12 APP menu options display status
    
    @retval OptionState 
            Normal = 0: display and work normally
            Disabled = 1: display but items cannot be selected
            Hidden = 2: not display
**/
UINT8 ESACustom_GetLenovoDiagnosticsOptionState()   //Return Normal=0, Disabled=1, Hidden=2
{
    
#if defined (UefiDiagnostic_SUPPORT) && (UefiDiagnostic_SUPPORT == 1)
    return 0; 
#else
    return 2; 
#endif
    
}

UINT8 ESACustom_GetAssetInformationOptionState()   //Return Normal=0, Disabled=1, Hidden=2
{

#if defined (AssetQrCode_SUPPORT) && (AssetQrCode_SUPPORT == 1)
    return 0; 
#else
    return 2; 
#endif

}

UINT8 ESACustom_GetSecureWipeOptionState()   //Return Normal=0, Disabled=1, Hidden=2
{
  
#if defined (LenovoSecureWipe_SUPPORT) && (LenovoSecureWipe_SUPPORT == 1)
    EFI_STATUS           Status = EFI_SUCCESS;
    EFI_GUID             SetupGuid = SETUP_GUID;
    UINT32               SetupAttr;
    SETUP_DATA           SetupData;
    UINTN                SetupDataSize = sizeof(SETUP_DATA);
    
    Status = pRS->GetVariable(L"Setup",
                              &SetupGuid,
                              &SetupAttr,
                              &SetupDataSize,
                              &SetupData); 
    if(!EFI_ERROR(Status)){
        if(SetupData.SecureWipeEnable == 1){
            return 0; 
        }
    }
#endif
    
    return 2; 
}

EFI_STATUS ESACustom_LaunchLenovoDiagnostics()
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if UefiDiagnostic_SUPPORT
    EFI_GUID                      LoadDiagnosticAppProtocolGuid = LOAD_DIAGNOSTIC_APP_PROTOCOL_GUID;
    LOAD_DIAGNOSTIC_APP_PROTOCOL  *LoadDiagnosticAppProtocol= NULL;
    
    LEM_DEBUG((-1,"[ASP] ESACustom_LaunchLenovoDiagnostics\n"));
 
    Status = pBS->LocateProtocol(&LoadDiagnosticAppProtocolGuid,NULL, &LoadDiagnosticAppProtocol);
    if(EFI_ERROR(Status)) return Status; 
    
    LoadDiagnosticAppProtocol->LoadDiagnosticApp();
#endif
    return Status;
}

EFI_STATUS ESACustom_LaunchAssetInformation()
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if AssetQrCode_SUPPORT
    EFI_GUID                      LoadSmartAssetAppProtocolGuid = LOAD_SMARTASSET_APP_PROTOCOL_GUID;
    LOAD_SMARTASSET_APP_PROTOCOL  *LoadSmartAssetAppProtocol= NULL;
    
    LEM_DEBUG((-1,"[ASP] ESACustom_LaunchAssetInformation\n"));
    
    Status = pBS->LocateProtocol(&LoadSmartAssetAppProtocolGuid,NULL, &LoadSmartAssetAppProtocol);
    if(EFI_ERROR(Status)) return Status; 
    
    LoadSmartAssetAppProtocol->LoadSmartAssetApp();
#endif
    return Status;
}

EFI_STATUS ESACustom_LaunchSecureWipe()
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoSecureWipe_SUPPORT
    EFI_GUID   LoadSecureWipeAppProtocolGuid = LOAD_SECURE_WIPE_APP_PROTOCOL_GUID;
    LOAD_SECURE_WIPE_APP_PROTOCOL * LoadSecureWipeAppProtocol= NULL;

    LEM_DEBUG((-1,"[ASP] ESACustom_LaunchSecureWipe\n"));
    
    Status = pBS->LocateProtocol(&LoadSecureWipeAppProtocolGuid,NULL, &LoadSecureWipeAppProtocol);
    if(EFI_ERROR(Status)) return Status; 
    
    Status = LoadSecureWipeAppProtocol->LoadSecureWipeApp();
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LoadSecureWipeApp is %r\n",Status));
#endif
    return Status;
}

UINT8 ESACustom_IsPauseKeySupported()
{
#if PauseKey_SUPPORT
    return 1;
#else
    return 0;
#endif
}

UINT8 ESACustom_IsPauseMsgSuppressed()
{
#if SUPPRESS_PAUSE_MESSAGE
    return 1; //True, suppress the string
#else
    return 0; //False, display the string
#endif
}

UINT32 ESACustom_GetPOSTErrorTimeoutSec() //Value in seconds
{
#ifdef ESA_POSTERROR_TIMEOUT_SEC
    return ESA_POSTERROR_TIMEOUT_SEC; //Get token value
#else
    return 3; //Default 3 sec
#endif
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
