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
// $Header:\LenovoPkg\Universal\ErrorMessage\SysAssetIdErr.c   2013/11/05 16:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\SysAssetIdErr.c $  
//
// 2. 2016/10/13 10:48:10 IvanHu $
//   Reduce link between this file and AssetID module part, and optimize code. 
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SysAssetIdErr.c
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
#include <Setup.h>
#include <LEMTseEsa.h>
#include <LEMCommonDef.h>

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
    Procedure:   ResetAssetIDStatusCallback
    Description:  Clear AssetID Error Status when save&exit.
        
    @param[in]EFI_EVENT Event
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID ResetAssetIDStatusCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status;
    UINTN                   VarSize;
    UINT8                   AssetIDBadsStatusErrorFlag = 0;
    UINT16                  CRC16OldValue = 0,CRC16Value = 0;
  
    //Check Error Flag.
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"AssetIDBadStatusError",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &AssetIDBadsStatusErrorFlag);

    if( EFI_ERROR(Status) || (AssetIDBadsStatusErrorFlag == 1)) 
    {
        //Clear Error Status
    	AssetIDBadsStatusErrorFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"AssetIDBadStatusError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VarSize,
                                  &AssetIDBadsStatusErrorFlag);
    }
    
    return;
}

/**
    Procedure:    CheckAssetIdStatusError
    Description:  CheckAssetIdStatusError
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckAssetIdStatusError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VarSize;  
    UINT8         AssetIDBadsStatusErrorFlag = 0;
    EFI_EVENT     Event;
    VOID          *pRegistration;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    //Firstly, need to register calLback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(&gLemTseSetupSaveAndResetEventGuid, ResetAssetIDStatusCallback, \
                             NULL,&Event, &pRegistration);
    
    //Check Error Flag.
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"AssetIDBadStatusError",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &AssetIDBadsStatusErrorFlag);
    
    
    if(EFI_ERROR(Status)) 
    {
    	AssetIDBadsStatusErrorFlag = 0;   
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"AssetIDBadStatusError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VarSize,
                                  &AssetIDBadsStatusErrorFlag);         
    }

    if(AssetIDBadsStatusErrorFlag == 1)
    {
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

/**
    Procedure:    SecurityBlockCallback
    Description:  Clear Error Status when save&exit.
        
    @param[in]EFI_EVENT Event
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID InvalidSecurityBlockCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status;
    UINTN                   VarSize;
    UINT8                   SysSecuritycrcErrorFlag;
    UINT16                  CRC16OldValue = 0,CRC16Value = 0;
  
    //Check Error Flag.
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"SysSecuritycrcError",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &SysSecuritycrcErrorFlag);
    
    if( EFI_ERROR(Status) || (SysSecuritycrcErrorFlag == 1)) 
    {
        //Clear Error Status
        SysSecuritycrcErrorFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"SysSecuritycrcError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VarSize,
                                  &SysSecuritycrcErrorFlag);
    }
    
    return;
}

/**
    Procedure:    CheckInvalidSecurityBlockError
    Description:  Check security data corrupted
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckInvalidSecurityBlockError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               SysSecuritycrcErrorFlag = 0;
    UINTN               VarSize;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);

    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(&gLemTseSetupSaveAndResetEventGuid, InvalidSecurityBlockCallback,
                             NULL,&Event, &pRegistration);

    //Get Error Flag!   
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"SysSecuritycrcError",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &SysSecuritycrcErrorFlag);
    
    if (EFI_ERROR(Status))
    {
        SysSecuritycrcErrorFlag = 0;   
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"SysSecuritycrcError",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VarSize,
                                  &SysSecuritycrcErrorFlag);         
    }

 
    if(SysSecuritycrcErrorFlag == 1)
    {
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL);
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
//Add Event Log Function <<<<<
#endif    
    }
    
    return;
}

/**
    Procedure:    InvalidMailBoxCallback
    Description:  Clear mailbox error flag
        
    @param[in]EFI_EVENT Event
    @param[in]VOID *Context  
    
    @retval VOID
    
**/
VOID InvalidMailBoxCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize;
    UINT8                   InvalidMailBoxFlag = 0;
  
    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"InvalidMailBox",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &InvalidMailBoxFlag);
    
    if( EFI_ERROR(Status) || (InvalidMailBoxFlag == 1))
    {
        //Clear Error Flag
        InvalidMailBoxFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"InvalidMailBox",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VarSize,
                                  &InvalidMailBoxFlag);
    }
    return;
}

/**
    Procedure:    CheckInvalidMailBoxError
    Description:  Check mailbox corrupted
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckInvalidMailBoxError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    UINT8               InvalidMailBoxFlag = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);

    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(&gLemTseSetupSaveAndResetEventGuid, InvalidMailBoxCallback,
                             NULL,&Event, &pRegistration);

    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"InvalidMailBox",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VarSize,
                              &InvalidMailBoxFlag);
    
    if(EFI_ERROR(Status)) 
    {
        InvalidMailBoxFlag = 0; //if no this variable,return true!!!
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"InvalidMailBox",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                  VarSize,
                                  &InvalidMailBoxFlag);
    }

    if (InvalidMailBoxFlag == 1) 
    {
        //report error!!!
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL);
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
