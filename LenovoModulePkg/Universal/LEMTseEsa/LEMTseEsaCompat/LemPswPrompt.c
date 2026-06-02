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
// $Header:\Universal\OemTSE\OemTSE.c   2012/12/21 15:05:12    DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/21 15:07:44  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\OemTSE\OemTSE.c  $
//
// 1. 2012/12/21 15:08:17	DerekLun
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OemTSE.c
//
// Description: 
//   This file will include all the generic routine which will be used by TSE,
// This file has no relation with function layer.   
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "ezport.h"
#include "AUTOID.h"
#include "GenericVar.h"
#include "AMITSEStrTokens.h"
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  EFI_GUID    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;

#ifndef MSGBOX_TYPE_RED_ERROR
#define MSGBOX_TYPE_RED_ERROR   10
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   LemPswSetupMessagebox
    Description: This function will show the message box in hdd sec setup page.
    
    @param  UINT8   MsgBoxType

    @retval 

**/
UINT8 LemPswSetupMessagebox(
    IN  UINT8   MsgBoxType
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8   MSGBoxCallBackValue = 0xff;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
    AMI_POST_MGR_KEY                OutKey;
    EFI_EVENT                       Event = NULL;
    UINT16                          OptionToken = STR_LEM_FATAL_ERROR;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  LemPswSetupMessagebox start \n"));
    
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(EFI_ERROR(Status)) return MSGBOX_CANCEL;
    
    switch(MsgBoxType)
    {
        case CHANGE_ALL_HDP_MSGBOX: 
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_CONFIRMATION)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CHANGE_USER_MASTER_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_UHDPMHDP,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
//EIP577869 update OpalPasswordSupport minimum patch >>+
            //NVME ADMIN
        case CHANGE_ALL_NVMEP_MSGBOX: 
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_CONFIRMATION)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CHANGE_ADMIN_USER_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_ANVPUNVP,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
            
        case SET_NVMEP_ALL_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_CONFIRMATION)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SELECT_ADMIN_USER_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_ADMINUSER,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
            //NVME ADMIN
//EIP577869 update OpalPasswordSupport minimum patch <<+			
        case SET_HDP_ALL_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_CONFIRMATION)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SELECT_USER_MASTER_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_USERMASTER,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case HDP_CHECKEC_FAIL_MSGBOX :   
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CHECK_FAIL_PSWD)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case HDP_FROZEN_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_HD_FROZEN_WARNING_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case HDP_SET_PASSWORD_FAIL_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_PASSWORD_FAIL)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break; 
        case REQ_MASTER_DISABLE_PSWD_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_REQ_MASTER_DISABLE_PSWD)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case REQ_ADMIN_DISABLE_PSWD_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_REQ_ADMIN_DISABLE_PSWD)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case SET_HDP_MASTER_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_NOTICE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_MHDP_FIRST_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case SET_HDP_USER_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_NOTICE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_UHDP_THEN_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
           //NVME ADMIN
        case SET_NVMEP_ADMIN_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_NOTICE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_ANVP_FIRST_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case SET_NVMEP_USER_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_NOTICE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_UNVP_THEN_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
            //NVME ADMIN
//EIP577869 update OpalPasswordSupport minimum patch <<*
        case CHANGES_HAVE_BEEN_SAVED:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_NOTICE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SAVE_UHDP_MHDP_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_NORMAL, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case DONT_CLEAR_POP_UNDER_USERMODE_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CLEAR_POP_WARNING)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case HDP_ERASE_UNIT_WARNING_MSGBOX:    
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_HDP_ERASE_WARNING)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;
        case HDP_ERASE_UNIT_CONFIRM_MSGBOX:    
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_ERASE_CONFIRM)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_MAKE_EFFECT)),
                    NULL, MSGBOX_EX_CATAGORY_HELP, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
           break;
        case MHDP_CHANGE_BYPOP_MSGBOX:    
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_MHDP_CHANGE_BY_POP_WARNING)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;     
        case UHDP_CLEAR_BYPOP_MSGBOX:    
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_UHDP_CLEAR_BY_POP_WARNING)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;               
        case SECURITY_ERASE_FAIL_MSGBOX:    
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SECURITY_ERASE_FAIL_MSG)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            break;  
        case FATAL_ERROR_MSGBOX:
            MsgBoxSel = 4;
            //Status = gAmiPostManagerProtocol->DisplayInfoBox(HiiGetString (INVALID_HANDLE, STRING_TOKEN(STR_SETUP_WARNING)), HiiGetString (INVALID_HANDLE, STRING_TOKEN(STR_LEM_FATAL_ERROR)), 1, &Event);
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CHECK_FAIL_PSWD)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_RED_ERROR,
                    &OptionToken, 1, NULL, 0, &MsgBoxSel, &OutKey
                );
            
            LemBeep(NULL,1,2,50000);
            gBS->RaiseTPL( EFI_TPL_HIGH_LEVEL );
    
            // Halt here !!!
            for(;1;);
            
            break;
        case SET_STRONG_PASSWORD_FAIL_MSGBOX:
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                                HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                                HiiGetString( gHiiHandle, STRING_TOKEN(STR_SET_STRONG_PASSWORD_FAIL)),
                                NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                                NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                            );
            break;
        case HDP_FATAL_ERROR_MSGBOX:
            MsgBoxSel = 4;
            OptionToken = STR_LEM_HDP_FATAL_ERROR;
            
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_SETUP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_CHECK_FAIL_PSWD)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_RED_ERROR,
                    &OptionToken, 1, NULL, 0, &MsgBoxSel, &OutKey
                );
            
            LemBeep(NULL,1,2,50000);
            gBS->RaiseTPL( EFI_TPL_HIGH_LEVEL );
    
            // Halt here !!!
            for(;1;);
            
            break;
    }
    
    MSGBoxCallBackValue = MsgBoxSel;
    
    return  MSGBoxCallBackValue;
}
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
