//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/**@file LogDataDxe.c
 This file will install the AMI_CHIPSET_ERROR_REPORT_PROTOCOL protocol. 
 The AMI_CHIPSET_ERROR_REPORT_PROTOCOL Protocol is used to report error logs.

*/

#include <LogDataDxe.h>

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
  
**/
EFI_STATUS
ReportError(UINT8 *ElogData, UINTN Length, EFI_SM_ELOG_REDIR_TYPE DataType)
{
    EFI_STATUS Status = EFI_DEVICE_ERROR;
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

  @param[in]  *This    AMI_CHIPSET_ERROR_REPORT_PROTOCOL.
  @param[in]  *Record  Error log structure.
  @param[in]  DataType Error log type.
  
  @retval  EFI_SUCCESS Report error log success
  
**/
EFI_STATUS
EFIAPI
ChipsetErrorReport (
    IN  AMI_CHIPSET_ERROR_REPORT_PROTOCOL *This,
    IN  UINT8                             *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE            DataType)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8      Index = 0;
    UINTN      Length;

    if (DataType == EfiElogRedirSmIPMI) {
        EFI_SEL_RECORD_DATA SelRecord;
        
        //
        // Report the Error Log by call ERROR_CODE
        //
        gBS->CopyMem(&SelRecord, Record, sizeof(EFI_SEL_RECORD_DATA));
        Length = sizeof(EFI_SEL_RECORD_DATA);
        Status = ReportError((UINT8 *)&SelRecord, Length, DataType);
    } else if (DataType == EfiElogRedirSmSMBIOS) {
        EFI_STATUS_CODE_ELOG_INPUT GpnvRecord;
        //
        // Report the Error Log by call ERROR_CODE
        //
        gBS->CopyMem(&GpnvRecord, Record, sizeof(EFI_STATUS_CODE_ELOG_INPUT));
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
  
  @retval  None
  
**/
VOID
EFIAPI
GenericElogProtocolNotificationFunction (
    IN EFI_EVENT Event,
    IN VOID      *Context)
{
    //
    // Locate GenericElog protocol
    //
    gBS->LocateProtocol(&gEfiGenericElogProtocolGuid, NULL, (VOID**)&gElogProtocol);
    return;
}

/**
  Entry point of the Chipset Error Log Report Dxe Driver.
  Installs the AMI_CHIPSET_ERROR_REPORT_PROTOCOL Protocol.

  @param[in]  ImageHandle  Image handle
  @param[in]  *SystemTable Pointer to system table
  
  @retval  EFI_SUCCESS Function executed successfully.
  @retval  Other       Function executed unsuccessfully.
  
**/
EFI_STATUS
EFIAPI
LogDataInstall (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS                           Status;
    AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *GetData = NULL;
    LOG_RECORD_HEADER                    *Record = NULL;
    PEI_LOG_RECORD_HEADER                *PeiTempData = NULL;
#if (DxeChipsetLog_SUPPORT == 1)
    UINT8                                *DxeTempData;
#endif
    
#if (PeiChipsetLog_SUPPORT == 1)
    EFI_HOB_GUID_TYPE                    *GuidHob;
#endif
    EFI_EVENT                            LocateProtocolEvent;
    VOID                                 *LocateProtocolEventReg;
    UINT64 Counter = 0;

    //
    // Locate GenericElog protocol
    //
    Status = gBS->LocateProtocol(&gEfiGenericElogProtocolGuid, NULL, (VOID**)&gElogProtocol);

    if (EFI_ERROR(Status)) {
        //
        // Create Notification event for GenericElog Protocol GUID
        //
        Status = gBS->CreateEvent (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      GenericElogProtocolNotificationFunction,
                      NULL,
                      &LocateProtocolEvent
                      );

        ASSERT_EFI_ERROR (Status);
        gBS->RegisterProtocolNotify (
             &gEfiGenericElogProtocolGuid,
             LocateProtocolEvent,
             &LocateProtocolEventReg
             );
    }

    //
    // Install the AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL protocol
    //
    gLogChipset.mChipsetErrorData.ChipsetErrorReport = ChipsetErrorReport;
    gLogChipset.NewHandle = NULL;
    Status = gBS->InstallProtocolInterface (
                  &gLogChipset.NewHandle,
                  &gAmiChipsetErrorReportProtocolGuid,
                  EFI_NATIVE_INTERFACE,
                  &gLogChipset.mChipsetErrorData
                  );
    if (EFI_ERROR(Status)) return Status;

#if (PeiChipsetLog_SUPPORT == 1)

    // 
    // Get Pei logs
    //
    GuidHob = GetFirstGuidHob (&gAmiChipsetErrorLogHobGuid);
    if (GuidHob != NULL) { 
      PeiTempData = GET_GUID_HOB_DATA (GuidHob);
      while (!EFI_ERROR(Status)) {
          if (PeiTempData->LogCount > PEI_ERROR_LOG_COUNT) {
              Status = EFI_OUT_OF_RESOURCES;
          } else {
              //
              // Call ChipsetErrorReport
              //            
              gLogChipset.mChipsetErrorData.ChipsetErrorReport(&gLogChipset.mChipsetErrorData, PeiTempData->DataRaw, PeiTempData->DataType);
              PeiTempData = GET_NEXT_ADDRESS(PeiTempData);
          }
      }
    }
#endif

#if (DxeChipsetLog_SUPPORT == 1)
    //
    // Get Dxe logs
    //
    Status = gBS->LocateProtocol(&gAmiDxeChipsetErrorStoreProtocolGuid, NULL, (VOID**)&GetData);
    if (!EFI_ERROR(Status)) {
        do {
            Counter++;
            Status = GetData->DxeChipsetErrorGet(GetData, &Counter, &Record);
            if (EFI_ERROR(Status)) return Status;
            DxeTempData = (UINT8 *)(Record + 1);
            //
            // Call ChipsetErrorReport
            //
            gLogChipset.mChipsetErrorData.ChipsetErrorReport(&gLogChipset.mChipsetErrorData, DxeTempData, Record->DataType);
        } while (!EFI_ERROR(Status));
    }
#endif

    return EFI_SUCCESS;
}
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
