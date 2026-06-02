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
// $Header:\LenovoPkg\Universal\ErrorMessage\PostErrorCollect.c   2017/1/10 10:00:15    IvanGu $
//
// $Revision: 1.0 $
//
// $Date:2017/1/10 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\PostErrorCollect.c $
// 
// 1. 2017/1/10 10:04:58    IvanGu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: PostErrorCollect.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMSystemEventLog.h> 
#include <Protocol\LEMErrorMessage.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    LenovoELogStatusCodeReportWorker
    Description:  Report Lenovo System Event Log
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID
LenovoELogStatusCodeReportWorker (IN UINT8 ErrorNumber)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    ELOG_VARIABLE_STRUC    *ELogVar = NULL;
    UINTN   VarSize;
    CHAR16  *LEMELogVarName = NULL;
    EFI_TIME ELogTimeStamp;
    UINT8   EvtLogCount = 0,i;
    UINT32  VarAttribute;
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"SysEventLogCount",
                      &gLenovoGlobalSmiFlashSaveVarGuid,
                      &VarAttribute,
                      &VarSize,
                      &EvtLogCount);
    if(EFI_ERROR(Status)) return;
    
    if(EvtLogCount >= MAX_SEL_COUNT){
        EvtLogCount = 0;
        for( i = 0; i < MAX_SEL_COUNT; i++ ){
            Status = pBS->AllocatePool(EfiBootServicesData, 5*sizeof(CHAR16), &LEMELogVarName);
            if(EFI_ERROR(Status)) break;
            pBS->SetMem(LEMELogVarName, 5*sizeof(CHAR16), 0);
            Swprintf(LEMELogVarName,L"SEL%02x",i);
            
            Status = pRS->SetVariable(LEMELogVarName,
                              &gLEMSysELogVariableGuid,
                              0,
                              0,
                              NULL);
            if(LEMELogVarName) pBS->FreePool(LEMELogVarName);
        } 
        Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &ELogVar);
        pBS->SetMem(ELogVar, sizeof(ELOG_VARIABLE_STRUC), 0);
        Status = pRS->GetTime(&ELogTimeStamp,NULL);
        ELogVar->Month = ELogTimeStamp.Month;
        ELogVar->Day = ELogTimeStamp.Day;
        ELogVar->Year = ELogTimeStamp.Year;
        ELogVar->Hour = ELogTimeStamp.Hour;
        ELogVar->Minute = ELogTimeStamp.Minute;
        ELogVar->Second = ELogTimeStamp.Second;

        //set "System Event Log Cleared" log
        Status = pRS->SetVariable(L"LemClearSysEventLog",
                          &gLEMSysELogVariableGuid,
                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                          sizeof(ELOG_VARIABLE_STRUC),
                          ELogVar
                      );
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, VarSize, &ELogVar);
    if(EFI_ERROR(Status)) return;
    
    Status = pRS->GetTime(&ELogTimeStamp,NULL);
    if(EFI_ERROR(Status)) return;
    
    ELogVar->Month = ELogTimeStamp.Month;
    ELogVar->Day = ELogTimeStamp.Day;
    ELogVar->Year = ELogTimeStamp.Year;
    ELogVar->Hour = ELogTimeStamp.Hour;
    ELogVar->Minute = ELogTimeStamp.Minute;
    ELogVar->Second = ELogTimeStamp.Second;
    
    ELogVar->ELogNum = ErrorNumber;
    
    Status = pBS->AllocatePool(EfiBootServicesData, 5*sizeof(CHAR16), &LEMELogVarName);
    if(EFI_ERROR(Status)) return;
    pBS->SetMem(LEMELogVarName, 5*sizeof(CHAR16), 0);
    Swprintf(LEMELogVarName,L"SEL%02x",EvtLogCount);
    
    VarSize = sizeof(ELOG_VARIABLE_STRUC);
    Status = pRS->SetVariable( LEMELogVarName,
                                &gLEMSysELogVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VarSize,
                                ELogVar
                            );
    
    EvtLogCount++;
    VarSize = sizeof(UINT8);
    Status = pRS->SetVariable (
                        L"SysEventLogCount",
                        &gLenovoGlobalSmiFlashSaveVarGuid,
                        VarAttribute,
                        VarSize,
                        &EvtLogCount);
    
    if (ELogVar) pBS->FreePool(ELogVar);
    if (LEMELogVarName) pBS->FreePool(LEMELogVarName);
    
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
