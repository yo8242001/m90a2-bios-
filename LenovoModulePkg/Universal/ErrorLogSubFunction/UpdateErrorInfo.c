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
// $Header:\Lenovo\OEMEM\XXXXX\XXXXX.c   2012/8/31 10:00:15    Updator $
//
// $Revision: X $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\XXXXX\XXXXX.c $
//
// 2. 2012/8/31 10:05:07    UPdator
//  [TAG]         LEM_D20120727_DL_LOGOTEXTSTRING
//  [Category]    Improvement
//  [Description] Remove text string on logo following WIN8 reqirement
// 
// 1. 2012/8/31 10:04:58    Creator
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: XXXXX.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Library\OEMEMLib.h>
#include <LEMSystemEventLog.h> 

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
    Procedure:    UpdateErrorInfoEntryPoint
    Description:  This function describe the template format.
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS UpdateErrorInfoEntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    ELOG_VARIABLE_STRUC  *ClearElogVar = NULL;
    EFI_TIME  ELogTimeStamp;
    UINT8  EvtLogCount = 0;
    UINTN  VariableSize;
    EFI_GUID  gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;
    
    InitAmiLib(ImageHandle,SystemTable);   
    
    VariableSize = sizeof(ELOG_VARIABLE_STRUC);
    Status = pBS->AllocatePool(EfiBootServicesData, VariableSize, &ClearElogVar);
    if (EFI_ERROR(Status)) return Status;
    
    MemSet(ClearElogVar, VariableSize, 0);
    
    Status = pRS->GetVariable(  L"LemClearSysEventLog",\
                                &gLEMSysELogVariableGuid,\
                                NULL, \
                                &VariableSize, \
                                ClearElogVar);
    
    if(Status == EFI_NOT_FOUND){
        pRS->GetTime(&ELogTimeStamp,NULL);
        
        ClearElogVar->Month = ELogTimeStamp.Month;
        ClearElogVar->Day = ELogTimeStamp.Day;
        ClearElogVar->Year = ELogTimeStamp.Year;
        ClearElogVar->Hour = ELogTimeStamp.Hour;
        ClearElogVar->Minute = ELogTimeStamp.Minute;
        ClearElogVar->Second = ELogTimeStamp.Second;
        
        //set "System Event Log Cleared" log
        Status = pRS->SetVariable(
                         L"LemClearSysEventLog",
                         &gLEMSysELogVariableGuid,
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                         VariableSize,
                         ClearElogVar
                         ); 
        if (EFI_ERROR(Status)) {
            pBS->FreePool(ClearElogVar);
            return Status;
        }
    }
    
    if(ClearElogVar) pBS->FreePool(ClearElogVar);
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(  L"SysEventLogCount",\
                                &gLenovoGlobalSmiFlashSaveVarGuid,\
                                NULL, \
                                &VariableSize, \
                                &EvtLogCount);
    if(Status == EFI_NOT_FOUND){
        EvtLogCount = 0;
        Status = pRS->SetVariable (
                            L"SysEventLogCount",
                            &gLenovoGlobalSmiFlashSaveVarGuid,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                            VariableSize,
                            &EvtLogCount);
    }
    
    return Status;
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
