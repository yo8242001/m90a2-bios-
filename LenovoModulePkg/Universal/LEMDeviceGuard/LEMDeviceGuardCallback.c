//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\LEMDeviceGuard\LEMDeviceGuardCallback.c   $
//
// $Revision: 1 $
//
// $Date: 2015/6/24
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\LEMDeviceGuardCallback.c $
//
// 1. 2015/6/24 13:38:16
//   Initial Version.
 
/**
     Name: LEMDeviceGuardCallback.c
     
     Description: 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"
#include <Protocol\AMIPostMgr.h>
#include <Protocol\SetupItemLinkageProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
#define StrMaxSize 500
static CHAR16 StrTitle[StrMaxSize], StrMessage[StrMaxSize];
static  EFI_GUID    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
static  EFI_GUID    mSetupItemLinkageTseProtocolGuid = SETUP_ITEM_LINKAGE_TSE_PROTOCOL_GUID;
 
/**
     Procedure:   LEMDeviceGuardCallback
     Description:  Device Guard setup callback
     
     @param EFI_HII_HANDLE     HiiHandle
            UINT16             Class
            UINT16             SubClass
            UINT16             Key
     
     @retval    EFI_STATUS
**/
EFI_STATUS LEMDeviceGuardCallback(
    IN EFI_HII_HANDLE   HiiHandle, 
    IN UINT16           Class, 
    IN UINT16           SubClass, 
    IN UINT16           Key
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CALLBACK_PARAMETERS             *Callback = NULL;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
    AMI_POST_MGR_KEY                OutKey;
    UINTN                           StringSize;
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    UINTN                           SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                        SetupGuid = SETUP_GUID;
    SETUP_DATA                      sSetupData;
    
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING) return EFI_UNSUPPORTED;
    
    Status = HiiLibGetBrowserData(&SetupVarSize, &sSetupData, &SetupGuid, L"Setup" );
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    //the same
    if(sSetupData.LEMDeviceGuard == Callback->Value->u8) return EFI_INVALID_PARAMETER;
    
    pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
    pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(!EFI_ERROR(Status)){
        StringSize = sizeof(StrTitle);
        Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_DEVICE_GUARD_ATTENTION), &StringSize, StrTitle);
        
        StringSize = sizeof(StrMessage);
        if(Callback->Value->u8 == 1){
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_CREDENTIAL_GUARD_CONTENT), &StringSize, StrMessage);
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    StrTitle,
                    StrMessage,
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
        }
    }
    
    Status = pBS->LocateProtocol(&mSetupItemLinkageTseProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(!EFI_ERROR(Status)){
        Status = gSetupItemLinkageProtocol->DeviceGuardLinkage(Callback->Value->u8);
    }
    
    return EFI_SUCCESS;
}
 
/**
     Procedure:   LEMCredentialGuardCallback
     Description: Credential Guard setup callback
     
     @param EFI_HII_HANDLE     HiiHandle
            UINT16             Class
            UINT16             SubClass
            UINT16             Key
     
     @retval    EFI_STATUS
**/
EFI_STATUS LEMCredentialGuardCallback(
    IN EFI_HII_HANDLE   HiiHandle, 
    IN UINT16           Class, 
    IN UINT16           SubClass, 
    IN UINT16           Key
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CALLBACK_PARAMETERS             *Callback = NULL;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
    AMI_POST_MGR_KEY                OutKey;
    UINTN                           StringSize;
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    UINTN                           SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                        SetupGuid = SETUP_GUID;
    SETUP_DATA                      sSetupData;
    
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING) return EFI_UNSUPPORTED;
    
    Status = HiiLibGetBrowserData(&SetupVarSize, &sSetupData, &SetupGuid, L"Setup" );
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    //the same
    if(sSetupData.LEMCredentialGuard == Callback->Value->u8) return EFI_INVALID_PARAMETER;
    
    pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
    pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(!EFI_ERROR(Status)){
        StringSize = sizeof(StrTitle);
        Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_DEVICE_GUARD_ATTENTION), &StringSize, StrTitle);
        
        StringSize = sizeof(StrMessage);
        if(Callback->Value->u8 == 1){
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_CREDENTIAL_GUARD_CONTENT), &StringSize, StrMessage);
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    StrTitle,
                    StrMessage,
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
        }
    }
    
    Status = pBS->LocateProtocol(&mSetupItemLinkageTseProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(!EFI_ERROR(Status)){
        Status = gSetupItemLinkageProtocol->CredentialGuardLinkage(Callback->Value->u8);
    }
    
    return EFI_SUCCESS;
}


//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
