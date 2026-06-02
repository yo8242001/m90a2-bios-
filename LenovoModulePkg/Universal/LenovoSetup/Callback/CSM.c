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
// $Header:\LenovoPkg\Universal\LEMSetupCallback\LemSecureBootCallback.c   
//
// $Revision: 1 $
//
// $Date: 2013/10/17 13:38:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMSetupCallback\LemSecureBootCallback.c $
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
#include <Setup.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"
#include <Protocol\SetupItemLinkageProtocol.h>
#include <AutoId.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  EFI_GUID    mSetupItemLinkageTseProtocolGuid = SETUP_ITEM_LINKAGE_TSE_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_STATUS
LEMCsmSupportLinkCallBack(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16         Class, 
    IN UINT16         SubClass, 
    IN UINT16         Key
)
{
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    CALLBACK_PARAMETERS             *Callback;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol = NULL;
    
    
    Callback = GetCallbackParameters();
    if(!Callback) return EFI_UNSUPPORTED;
    if(Callback->Action != EFI_BROWSER_ACTION_CHANGING) return EFI_UNSUPPORTED;
    
    Status = pBS->LocateProtocol(&mSetupItemLinkageTseProtocolGuid, NULL, (VOID **)&SetupItemLinkageProtocol);
    if(!EFI_ERROR(Status)){
        Status = SetupItemLinkageProtocol->CSMSupportLinkage(Callback->Value->u8);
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
