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
// $Header:\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetupMsgBox.c   2013/6/25 14:37:00    DerekLun$
//
// $Revision: 1 $
//
// $Date : 2013/6/25 14:37:15 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetupMsgBox.c $
//
// 1. 2013/6/25 14:37:38  DerekLun
 
/**
    Name: HddSecSetupMsgBox.c
 
    Description: 
       This file will show lenovo style message box for hdd sec.
     
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "string.h"
#include "HiiLib.h"
#include <LEMHddSecurity.h>
#include <Protocol\HiiString.h>
#include <LEMTseEsa.h>
#include <PopupPassword.h>
#include <Protocol\AMIPostMgr.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS _DoDualPopupEdit( POPUP_PASSWORD_DATA PopupPassword, UINT16 Title0, UINT16 Title1, CHAR16 **Text, UINT16 Title2, CHAR16 **Text2);
EFI_STATUS _DoSinglePopupEdit( POPUP_PASSWORD_DATA PopupPassword, UINT16 Title0, UINT16 Title1, CHAR16 **Text);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
#if defined LENOVO_TSE_BUILD
 
/**
    Procedure:   LemPswSetupPopupEdit
    Description: This function will show the popup edit for password type. Text2
                    should be null when popupedit type is single.
    @param   IN      VOID   *pControlData ,
             IN      UINT8  PopupEditType,
             IN OUT  CHAR16 **Text1,
             IN OUT  CHAR16 **Text2 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LemPswSetupPopupEdit(
  IN      VOID   *pControlData ,
  IN      UINT8  PopupEditType ,
  IN UINT16 PageTitleStrToken,
  IN OUT  CHAR16 **Text1,
  IN OUT  CHAR16 **Text2
)
{
    EFI_STATUS          Status;
    UINTN               Offset;
    POPUP_PASSWORD_DATA *PasswordData;


    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LemPswSetupPopupEdit entry \n"));
    
    Offset = (UINTN)&((POPUP_PASSWORD_DATA*)0)->ControlData;
    PasswordData = (POPUP_PASSWORD_DATA*)((UINTN)pControlData-Offset);

    switch(PopupEditType)
    {
        //EFI_UNSUPPORTED if "ESC"
        case SINGLE_POPUP_EDIT:
            Status = _DoSinglePopupEdit(*PasswordData,STRING_TOKEN(STR_COMFIRM_OLD_PSWD),STRING_TOKEN(STR_SETUP_CONFIRMATION), Text1);
//		Status = _DoPopupEdit( PasswordData, STRING_TOKEN(STR_COMFIRM_OLD_PSWD), Text1);
            break;

        //EFI_ABORTED if "ESC"
        case DUAL_POPUP_EDIT_SET_USER_HDP :     
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_SET_USER_PASSWORD),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            break;
            
        case DUAL_POPUP_EDIT_SET_MASTER_HDP :     
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_SET_MASTER_PASSWORD),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            break;
        
        case DUAL_POPUP_EDIT_SET_PAP :
            #if LEM_SMP_SUPPORT
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_SUPER_PASSWORD_PROMPT),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            #else
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_ADMIN_PASSWORD_PROMPT),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            #endif
            break;

        case DUAL_POPUP_EDIT_SET_POP :    
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_USER_PASSWORD_PROMPT),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            break;

        case SINGLE_HDP_ERASE_GET_MHDP :    
            Status = _DoSinglePopupEdit(*PasswordData,STRING_TOKEN(STR_MHDP_ERASE_INPUT_PASSWORD),STRING_TOKEN(STR_SETUP_CONFIRMATION), Text1);
//-		Status = _DoPopupEdit( PasswordData, STRING_TOKEN(STR_MHDP_ERASE_INPUT_PASSWORD), Text1);
            break;
            
        case SINGLE_HDP_ERASE_GET_UHDP :    
            Status = _DoSinglePopupEdit(*PasswordData,STRING_TOKEN(STR_UHDP_ERASE_INPUT_PASSWORD),STRING_TOKEN(STR_SETUP_CONFIRMATION), Text1);
//-		Status = _DoPopupEdit( PasswordData, STRING_TOKEN(STR_UHDP_ERASE_INPUT_PASSWORD), Text1);
            break;
            
        case DUAL_POPUP_EDIT_SET_SMP :    
//-         Status = _DoSinglePopupEdit(*PasswordData,STRING_TOKEN(STR_UHDP_ERASE_INPUT_PASSWORD),STRING_TOKEN(STR_SETUP_CONFIRMATION), Text1);
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_SYSTEM_PASSWORD_PROMPT),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            break;
            
//EIP577869 update OpalPasswordSupport minimum patch >>+
        //EFI_ABORTED if "ESC"
        case DUAL_POPUP_EDIT_SET_ADMIN_NVMEP :     
            Status = _DoDualPopupEdit(*PasswordData,STRING_TOKEN(STR_SET_ADMIN_PASSWORD),STRING_TOKEN(STR_HDP_NEW_PSWD),Text1,STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD), Text2);
            break;
//EIP577869 update OpalPasswordSupport minimum patch <<+
            
        default :
            return  EFI_SUCCESS;
    }

    return  Status;
}

/**
    Procedure:   LemPswSetupPopupEditEx
    Description: This function will show the popup edit for password type. 
                 Text2 should be null when popupedit type is single.
                 Text3 should be null when popupedit type is single or dual.
    @param   IN      VOID   *pControlData ,
             IN      UINT8  PopupEditType,
             IN OUT  CHAR16 **Text1,
             IN OUT  CHAR16 **Text2,
             IN OUT  CHAR16 **Text3
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LemPswSetupPopupEditEx(
  IN      VOID   *pControlData ,
  IN      UINT8  PopupEditType,
  IN OUT  CHAR16 **Text1,
  IN OUT  CHAR16 **Text2,
  IN OUT  CHAR16 **Text3
)
{
    return  EFI_SUCCESS;
}
#endif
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
