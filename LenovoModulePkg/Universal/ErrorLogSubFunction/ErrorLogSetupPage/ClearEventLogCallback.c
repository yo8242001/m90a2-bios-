//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\ErrorLogSubFunction\ErrorLogSetupPage\ClearEventLogCallback.c   2014/6/13 15:51:17  CliffZhu $
//
// $Revision: 1 $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\ErrorLogSubFunction\ErrorLogSetupPage\ClearEventLogCallback.c $
//
// 1. 2014/6/13 15:51:17	CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ClearEventLogCallback.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <AutoId.h>
#include <protocol\AMIPostMgr.h>
#include <Protocol\FormBrowser2.h>
#include <Include\GenericVar.h>
#include <Setup.h>
#include <SmbiosElogSetupScreen.h>


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN gBrowserCallbackEnabled;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINTN               VarSize = sizeof(SYS_EVT_LOG_STYLE);
static SYS_EVT_LOG_STYLE   *ClearEventLogFlag = NULL;
static EFI_GUID gEfiLemClearEventProtocolGuid = LEM_CLEAR_EVENT_LOG_PROTOCOL_GUID;
static  EFI_GUID    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    GetELogStyleBeforeLoadDefaults
    Description:  HOOK Before LoadSetupDefaults
        
    @param[in]VOID *defaults,
    @param[in]UINTN data 
    
    @retval VOID
    
**/
VOID
GetELogStyleBeforeLoadDefaults(
    VOID *defaults,
    UINTN data 
){
    EFI_STATUS                       Status = EFI_SUCCESS;
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GetELogStyleBeforeLoadDefaults org gBrowserCallbackEnabled = %x \n",tmpBrowserCallbackEnabled));
    
    gBrowserCallbackEnabled = TRUE;
    
    gBS->AllocatePool(EfiBootServicesData, VarSize, &ClearEventLogFlag);
    
    Status = HiiLibGetBrowserData(
                &VarSize, 
                ClearEventLogFlag,
                &gLenovoGlobalVariableGuid, 
                L"LemSysEventLogStyle"
                );
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
}

/**
    Procedure:    LoadDefaultKeepELogStyle
    Description:  HOOK After LoadSetupDefaults for keepping System Event Log Page Style
        
    @param[in] 
    @param[in] 
    
    @retval VOID
    
**/
VOID
LoadDefaultKeepELogStyle(){
    EFI_STATUS                       Status = EFI_SUCCESS;
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    gBrowserCallbackEnabled = TRUE;
    
    Status = HiiLibSetBrowserData( 
                VarSize,
                ClearEventLogFlag,
                &gLenovoGlobalVariableGuid,
                L"LemSysEventLogStyle");
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
}

/**
    Procedure:    ClearEventLogCallback
    Description:  Call back function for clear event log item.
        
    @param[in] 
    @param[in] 
    
    @retval VOID
    
**/
void ClearEventLogCallback(	
)
{      
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_POST_MANAGER_PROTOCOL   *gAmiPostManagerProtocol = NULL;
    UINT8                       MsgBoxSel = 0;
    AMI_POST_MGR_KEY            OutKey;
    BOOLEAN                     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    EFI_HANDLE                  Handle = NULL;
    
    
    Status = gBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
            HiiGetString( gHiiHandle, STRING_TOKEN(STR_CLEAR_ELOG_T)),
            HiiGetString( gHiiHandle, STRING_TOKEN(STR_CLEAR_ELOG_MSG)),
            NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
            NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
        );
    
    if (MsgBoxSel == MSGBOX_YES)
    {
        gBrowserCallbackEnabled = TRUE;
        gBS->InstallProtocolInterface (
                &Handle, &gEfiLemClearEventProtocolGuid, EFI_NATIVE_INTERFACE, NULL
            );
        gBS->UninstallProtocolInterface (
                Handle, &gEfiLemClearEventProtocolGuid, NULL
        );
        gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    }
    
    return ;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
