//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/**@file LogDataSmm.c
  This file will install the AMI_CHIPSET_ERROR_REPORT_PROTOCOL protocol. 
  The AMI_CHIPSET_ERROR_REPORT_PROTOCOL Protocol is used to report error logs.

*/

#include <LogDataSmm.h>

//
// Global Variable
//
CHIPSET_ERROR_REPORT_INSTANCE gLogChipset;
EFI_SM_ELOG_PROTOCOL *gElogProtocol;

/**
  Call the report error log function to report error log.

  @param[in]  *ElogData  Error log data.
  @param[in]  Length     Error log length.
  @param[in]  DataType   Error log type.
  
  @retval  EFI_SUCCESS Report error log success
  @retval  Other       Function executed unsuccessfully.
  
**/
EFI_STATUS
ReportError (
  IN UINT8 *ElogData, 
  IN UINTN Length, 
  IN EFI_SM_ELOG_REDIR_TYPE DataType
  )
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT64     RecordId = 0;
    
    if (gElogProtocol != NULL) {
        //
        // Report the Error Log by call the GenericElog protocol.
        //
        Status = gElogProtocol->SetEventLogData(
                                    gElogProtocol,
                                    ElogData,
                                    DataType,
                                    FALSE,
                                    Length,
                                    &RecordId
                                    );
    }
    return Status;
}

/**
  Call the report error log function to report error log.

  @param[in]  *This   AMI_CHIPSET_ERROR_REPORT_PROTOCOL.
  @param[in]  *Record Error log structure.
  
  @retval  EFI_SUCCESS Report error log success
  @retval  Other       Function executed unsuccessfully.
  
**/
EFI_STATUS
EFIAPI
SmmChipsetErrorReport (
  IN AMI_CHIPSET_ERROR_REPORT_PROTOCOL *This,
  IN UINT8                             *Record,
  IN EFI_SM_ELOG_REDIR_TYPE             DataType
  )
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8      Index = 0;
    UINTN      Length;

    if (DataType == EfiElogRedirSmIPMI) {
        EFI_SEL_RECORD_DATA SelRecord;

        //
        // Report the Error Log by call ERROR_CODE
        //
        CopyMem(&SelRecord, Record, sizeof(EFI_SEL_RECORD_DATA));
        Length = sizeof(EFI_SEL_RECORD_DATA);
        Status = ReportError((UINT8 *)&SelRecord, Length, DataType);
    } else if (DataType == EfiElogRedirSmSMBIOS) {
        EFI_STATUS_CODE_ELOG_INPUT GpnvRecord;

        //
        // Report the Error Log by call ERROR_CODE
        //
        CopyMem(&GpnvRecord, Record, sizeof(EFI_STATUS_CODE_ELOG_INPUT));
        if (GpnvRecord.RecordType > 0xff) {
            for (Index = 0;Index < sizeof(NumOfChipsetErrorTypeList);Index++) {
                if (ChipsetErrorTypeList[Index].Source == GpnvRecord.RecordType) {
                    GpnvRecord.RecordType = ChipsetErrorTypeList[Index].Change;
                }
            }
        }

        Length = sizeof(EFI_STATUS_CODE_ELOG_INPUT);
        Status = ReportError((UINT8 *)&GpnvRecord, Length, DataType);
    }

    return Status;
}

/**
  Notification function for GenericElog protocol.
  Locate GenericElog protocol.

  @param[in]  Event    Event which caused this handler
  @param[in]  *Context Context passed during Event Handler registration
  
  @retval EFI_SUCCESS           A protocol instance matching Protocol was found and returned in
                                Interface.
  @retval EFI_NOT_FOUND         No protocol instances were found that match Protocol and
                                Registration.
  @retval EFI_INVALID_PARAMETER Interface is NULL.
  
**/
EFI_STATUS
EFIAPI
GenericElogProtocolCallback (
  IN CONST EFI_GUID  *Protocol,
  IN VOID            *Interface,
  IN EFI_HANDLE      Handle
)
{
    EFI_STATUS Status;
    
    //
    // Locate GenericElog protocol
    //
    Status = gSmst->SmmLocateProtocol(&gEfiGenericElogProtocolGuid, NULL, (VOID**)&gElogProtocol);
    return Status;
}

/**
  Entry point of the Chipset Error Log Report Smm Driver.
  Installs the AMI_CHIPSET_ERROR_REPORT_PROTOCOL Protocol.

  @param[in]  ImageHandle  Image handle
  @param[in]  *SystemTable Pointer to system table
  
  @retval  EFI_SUCCESS Function executed successfully.
  @retval  Other       Function executed unsuccessfully.
  
**/
EFI_STATUS
EFIAPI
SmmLogDataInstall (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
  )
{
    EFI_STATUS                           Status;
    EFI_HANDLE                           NewHandle = NULL;
    AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *GetData;
    LOG_RECORD_HEADER                    *Record = NULL;
    UINT8                                *TempData = NULL;
    UINT64                               Count = 0;
    VOID                                 *Registration;

    Status = gSmst->SmmLocateProtocol(&gEfiGenericElogProtocolGuid, NULL, (VOID**)&gElogProtocol);
    if (EFI_ERROR(Status)) {
          //
          // Create Notification event for GenericElog Protocol GUID
          //
        gSmst->SmmRegisterProtocolNotify(
                 &gEfiGenericElogProtocolGuid,
                 GenericElogProtocolCallback,
                 &Registration
                 );
    }

    gLogChipset.mChipsetErrorData.ChipsetErrorReport = SmmChipsetErrorReport;
    gLogChipset.NewHandle = NULL;
    Status = gSmst->SmmInstallProtocolInterface (
                    &gLogChipset.NewHandle,
                    &gAmiChipsetErrorReportProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &gLogChipset.mChipsetErrorData
                    );
    if (EFI_ERROR(Status)) return Status;

    Status = gSmst->SmmLocateProtocol(&gAmiDxeChipsetErrorStoreProtocolGuid, NULL, (VOID**)&GetData);
    if (!EFI_ERROR(Status)) {
        do {
            Count++;
            Status = GetData->DxeChipsetErrorGet(GetData, &Count, &Record);
            if (EFI_ERROR(Status)) return Status;
            TempData = (UINT8 *)(Record + 1);
            gLogChipset.mChipsetErrorData.ChipsetErrorReport(&gLogChipset.mChipsetErrorData, TempData, Record->DataType);
        } while (!EFI_ERROR(Status));
    }
    return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
