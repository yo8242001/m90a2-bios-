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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Protocol\PasswordFormCallbackOverride\PasswordFormCallbackOverride.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Protocol\PasswordFormCallbackOverride\PasswordFormCallbackOverride.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.

/**
    Name: PasswordFormCallbackOverride.c
 
    Description: 

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMHddSecurity.h>
#include <PasswordFormCallbackOverrideHook.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef EFI_STATUS (PASSWORD_FORM_CALLBACK)(/*CONTROL_INFO*/VOID *pControlData,UINT16 Key,UINT8 Flags);
extern PASSWORD_FORM_CALLBACK PASSWORD_FORM_CALLBACK_ELIST EndOfPasswordFormCallbackHookList;
PASSWORD_FORM_CALLBACK*  PasswordFromCallbackList[] = {PASSWORD_FORM_CALLBACK_ELIST NULL};

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   PasswordFormCallbackHookHook

    @param 
    
    @retval BOOLEAN
    
**/
EFI_STATUS PasswordFormCallbackHookHook(VOID * pControlData,UINT16 Key,UINT8 Flags)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT32 i;
    
    for(i = 0; (PasswordFromCallbackList[i] != NULL) && (Status != EFI_SUCCESS); i++){
        Status = PasswordFromCallbackList[i](pControlData,Key,Flags); ///*CONTROL_INFO*/
    }
    return Status;
}

/**
    Procedure:   PopupPasswordFormCallback

    @param 
    
    @retval BOOLEAN
    
**/
#if defined OVERRIDE_PopupPasswordFormCallback &&(OVERRIDE_PopupPasswordFormCallback==1)
EFI_STATUS PopupPasswordFormCallback(/*CONTROL_INFO*/VOID * pControlData,UINT16 Key,UINT8 Flags)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]PopupPasswordFormCallback\n")); 
    
    Status = PasswordFormCallbackHookHook(pControlData,Key,Flags);
    
    return Status;
}
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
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
