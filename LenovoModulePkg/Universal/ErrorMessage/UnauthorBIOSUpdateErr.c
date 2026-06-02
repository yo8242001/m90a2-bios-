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
// $Header:LenovoPkg\Universal\ErrorMessage\UnauthorBIOSUpdateErr.c   2013/11/06 09:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/06 09:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\UnauthorBIOSUpdateErr.c $
//
// 1. 2013/11/06 09:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: UnauthorBIOSUpdateErr.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <Include\AssetIDLib.h>
#include <Setup.h>
#include <LEMTseEsa.h>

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

/**
    Procedure:    UnauthorBIOSUpdatedCallback
    Description:  Clear unauthor bios updated error.
        
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID UnauthorBIOSUpdatedCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS	            Status;
    UINTN                   VarSize;
    UINT8                   UnauthorBIOSUpdatedFlag = 0;
 
    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"UnauthorBIOSUpdated",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &UnauthorBIOSUpdatedFlag
    );
    if( EFI_ERROR(Status) || (UnauthorBIOSUpdatedFlag == 1)) {
        //Clear Error Flag
        UnauthorBIOSUpdatedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"UnauthorBIOSUpdated",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    &UnauthorBIOSUpdatedFlag
                    );
    }
    return;
}

/**
    Procedure:    CheckUnauthorBIOSUpdatedError
    Description:   Check unauthor bios updated error. 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckUnauthorBIOSUpdatedError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    UINT8               UnauthorBIOSUpdatedFlag = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
   
    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, UnauthorBIOSUpdatedCallback,
        NULL,&Event, &pRegistration
        );

    //Check Error Flag!
    VarSize = sizeof(UINT8);
	Status = pRS->GetVariable(L"UnauthorBIOSUpdated",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &UnauthorBIOSUpdatedFlag
                );
    if(EFI_ERROR(Status)) {
        UnauthorBIOSUpdatedFlag = 1; //if no this variable,return ERROR!!!
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"UnauthorBIOSUpdated",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    &UnauthorBIOSUpdatedFlag
                    );
    }

    if (UnauthorBIOSUpdatedFlag == 1) {
        //report error!!!
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel             
    }
    return;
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
