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
// $Header:LenovoPkg\Universal\ErrorMessage\UnauthorSecDataChangeErr.c   2013/11/06 09:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/06 09:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\UnauthorSecDataChangeErr.c $
//
// 1. 2013/11/06 09:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: UnauthorSecDataChangeErr.c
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
    Procedure:    UnauthorSecDataChangedCallback
    Description:  Call back event to clear unauthor secdata changed error 
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID UnauthorSecDataChangedCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status;
    UINTN                   VarSize;
    UINT8                   UnauthorSecDataChangedFlag = 0;
 

    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"UnauthorSecDataChanged",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &UnauthorSecDataChangedFlag
    );
    if( EFI_ERROR(Status) || (UnauthorSecDataChangedFlag == 1)) {
        //Clear Error Flag
        UnauthorSecDataChangedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"UnauthorSecDataChanged",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &UnauthorSecDataChangedFlag
                    );
    }
    return;
}

/**
    Procedure:    CheckUnauthorSecDataChangedError
    Description:  Check unauthor secdata changed error 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckUnauthorSecDataChangedError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    UINT8               UnauthorSecDataChangedFlag = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
 
    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, UnauthorSecDataChangedCallback,
        NULL,&Event, &pRegistration
        );

    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(
                L"UnauthorSecDataChanged",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &UnauthorSecDataChangedFlag
                );
    if(EFI_ERROR(Status)) {
        UnauthorSecDataChangedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(
                    L"UnauthorSecDataChanged",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &UnauthorSecDataChangedFlag
                    );
    }

    if (UnauthorSecDataChangedFlag == 1) {
        //report error!!!
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
//Add Event Log Function <<<<
#endif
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
