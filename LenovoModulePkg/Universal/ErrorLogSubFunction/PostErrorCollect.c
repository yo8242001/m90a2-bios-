//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: /Aptio/Projects/Venice(LENOVO)/IbexPeak/Lenovo/ErrorLogSubFunction/PostErrorCollect/PostErrorCollect.c 1     09/02/06 3:54p Charls $
//
//******************************************************************************
// Revision History
// ----------------
//
// 1     10/16/07 1:18p 
// Add PostErrorCollect module to collect and log POST error into GPNV
//
//******************************************************************************
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\ReportStatusCodeHandler.h>
#include <LEMSystemEventLog.h> 

EFI_GUID gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;

EFI_STATUS
LenovoELogStatusCodeReportWorker (
  IN EFI_STATUS_CODE_TYPE           CodeType,
  IN EFI_STATUS_CODE_VALUE          Value,
  IN UINT32                         Instance,
  IN CONST EFI_GUID                 *CallerId,
  IN CONST EFI_STATUS_CODE_DATA     *Data OPTIONAL
  )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    ELOG_VARIABLE_STRUC    *ELogVar = NULL;
    UINTN   VarSize = sizeof(ELOG_VARIABLE_STRUC);
    UINT8   ElogTpye[System_Event_Log_Count] = {5,12,28,30,31,32,33,34,35,36,37,38,39};
    UINT8   i;
    CHAR16  *LEMELogVarName = NULL;
    EFI_TIME ELogTimeStamp;
    
    if ((CodeType & EFI_STATUS_CODE_TYPE_MASK) == EFI_ERROR_CODE) { 
        for(i=0;i<System_Event_Log_Count;i++){

            if((UINT8)Value == ElogTpye[i]){
                pBS->AllocatePool(EfiBootServicesData, VarSize, &ELogVar);
                pRS->GetTime(&ELogTimeStamp,NULL);
                
                ELogVar->Month = ELogTimeStamp.Month;
                ELogVar->Day = ELogTimeStamp.Day;
                ELogVar->Year = ELogTimeStamp.Year;
                ELogVar->Hour = ELogTimeStamp.Hour;
                ELogVar->Minute = ELogTimeStamp.Minute;
                ELogVar->Second = ELogTimeStamp.Second;
                
                ELogVar->ELogNum = (UINT8)Value;
                
                Status = pBS->AllocatePool(EfiBootServicesData, 0x50, &LEMELogVarName);
                if(EFI_ERROR(Status)) break;
                pBS->SetMem(LEMELogVarName, 0x20, 0);               
                Swprintf(LEMELogVarName,L"%02d/%02d/%04d %02d:%02d:%02dSysELogNum:%02d",
                        ELogVar->Month,ELogVar->Day,ELogVar->Year,
                        ELogVar->Hour,ELogVar->Minute,ELogVar->Second,ELogVar->ELogNum);

                Status = pRS->SetVariable(
                                LEMELogVarName,
                                &gLEMSysELogVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VarSize,
                                ELogVar
                            );

                
                if (ELogVar) pBS->FreePool(ELogVar);
                if (LEMELogVarName) pBS->FreePool(LEMELogVarName);
                
                break;
            }
        }
    }
    return Status;
}
/**
    Procedure:    PostErrorCollectEntry
    Description:   
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS PostErrorCollectEntry(
	IN EFI_HANDLE		ImageHandle,
	IN EFI_SYSTEM_TABLE	*SystemTable
	)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_RSC_HANDLER_PROTOCOL          *RscHandlerProtocol = NULL;

    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->LocateProtocol (
                  &gEfiRscHandlerProtocolGuid,
                  NULL,
                  (VOID **) &RscHandlerProtocol );

    if (!EFI_ERROR (Status)) {

// Register the callback function for ReportStatusCode() notification

        Status = RscHandlerProtocol->Register ((EFI_RSC_HANDLER_CALLBACK)LenovoELogStatusCodeReportWorker, 
                                                TPL_HIGH_LEVEL
                                               );
    }

//
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
