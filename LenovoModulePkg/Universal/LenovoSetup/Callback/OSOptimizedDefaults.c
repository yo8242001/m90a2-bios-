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
// $Header:\LenovoPkg\Universal\LEMSetupCallback\LEMSetupCallback.c   2013/10/17 13:38:16 CliffZhu $
//
// $Revision: 1 $
//
// $Date: 2013/10/17 13:38:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMSetupCallback\LEMSetupCallback.c $
//
// 1. 2013/12/18 14:07:20 DerekLun
//   Separate Secureboot and Network code..
//
// 1. 2013/10/17 13:38:16 CliffZhu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMSetupCallback.c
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
#include <Setup.h>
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
static  EFI_GUID    mSetupItemLinkageTseProtocolGuid = SETUP_ITEM_LINKAGE_TSE_PROTOCOL_GUID;

/**
    OSOptimizeDefaultCallback
        OS Optimized Defaults setup callback. 
    
    @param EFI_HII_HANDLE HiiHandle, 
    @param UINT16 Class, 
    @param UINT16 SubClass, 
    @param UINT16 Key
    
    @retval EFI_STATUS
    
**/
EFI_STATUS OSOptimizeDefaultCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status;
    CALLBACK_PARAMETERS             *Callback = NULL;
    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
    AMI_POST_MGR_KEY                OutKey;
    UINTN                           StringSize;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol = NULL;
    UINTN                           SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                        SetupGuid = SETUP_GUID;
    SETUP_DATA                      sSetupData;
    
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    Status = HiiLibGetBrowserData(&SetupVarSize, &sSetupData, &SetupGuid, L"Setup" );
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    //the same
    if(sSetupData.OsOptimize == Callback->Value->u8) return EFI_INVALID_PARAMETER;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OSOptimizeDefaultCallback entry \n"));
    
    pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
    pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(!EFI_ERROR(Status)){
        StringSize = sizeof(StrTitle);
        Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_OS_OPTIMIZED_DEFAULTS_ATTENTION), &StringSize, StrTitle);
        
        StringSize = sizeof(StrMessage);
        if(Callback->Value->u8 == 0){
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_OS_OPTIMIZED_DEFAULTS_DISABLE), &StringSize, StrMessage);
        }
        if(Callback->Value->u8 == 1){
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_OS_OPTIMIZED_DEFAULTS_ENABLE), &StringSize, StrMessage);
        }
        
        Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
            StrTitle,
            StrMessage,
            NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
            NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
        );
        if(!EFI_ERROR(Status)){
            if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
        }
        LEM_DEBUG (( DEBUG_VERBOSE, "DisplayMsgBoxEx Status = %r; MsgBoxSel = %x \n",Status,MsgBoxSel));
    }
    
    Status = pBS->LocateProtocol(&mSetupItemLinkageTseProtocolGuid, NULL, &SetupItemLinkageProtocol);
    if(!EFI_ERROR(Status)){
        SetupItemLinkageProtocol->OSOptimizedDefaultsLinkage(Callback->Value->u8);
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
