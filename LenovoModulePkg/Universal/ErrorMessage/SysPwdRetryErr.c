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
// $Header:\LenovoPkg\Universal\ErrorMessage\SysPwdRetryErr.c   2013/11/05 15:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\SysPwdRetryErr.c $
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SysPwdRetryErr.c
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
    Procedure:    SecurityInvalidRestoreCallback
    Description:  Clear system password invalid error when save&exit.  
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID SecurityInvalidRestoreCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS	            Status;
    UINTN                   VarSize;
    UINT8                   SysPwdInvalidError;

    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"SysPwdInvalidError",
                             &gLenovoGlobalVariableGuid,
                             NULL,
                             &VarSize,
                             &SysPwdInvalidError
                             );
    if( EFI_ERROR(Status) || (SysPwdInvalidError != 0)) {
        //Clear Error Flag
        SysPwdInvalidError = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"SysPwdInvalidError",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    &SysPwdInvalidError
                                );
    }
    return;
}

/**
    Procedure:    CheckSecurityPasswordError
    Description:  Check if security password error occured. 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckSecurityPasswordError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    EFI_EVENT           Event;
	VOID                *pRegistration;
    UINT8               SysPwdInvalidError = 0;
    SETUP_DATA          SetupData;
    EFI_GUID            gSetupGuid = SETUP_GUID;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, SecurityInvalidRestoreCallback,
        NULL,&Event, &pRegistration
        );

    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"SysPwdInvalidError",
                             &gLenovoGlobalVariableGuid,
                             NULL,
                             &VarSize,
                             &SysPwdInvalidError
                             );
    if(EFI_ERROR(Status)) SysPwdInvalidError = 0;
    
    VarSize = sizeof(SETUP_DATA);	
    Status = pRS->GetVariable(L"Setup",
                      &gSetupGuid,
                      NULL,
                      &VarSize,
                      &SetupData
                  );
    
     if (SysPwdInvalidError != 0 && !EFI_ERROR(Status) && SetupData.Post0199ErrorEnable == 1) {
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
        LenovoELogStatusCodeReportWorker(34);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 34, 0, NULL, NULL);
//<<<< Add Event Log Function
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
