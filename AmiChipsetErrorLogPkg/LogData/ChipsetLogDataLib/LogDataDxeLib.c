//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/**@file LogDataDxeLib.c
 This file will install the AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL protocol.
 The AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL protocol is used to store error logs.

*/

#include <ChipsetLogData.h>

//
// Global Variable
//
CHIPSET_DATA_INSTANCE gDataInstance;

/**
  Get the next link from the Data Head.

  @param[in]  *Head     The first link head.
  @param[in]  *Counter  The record id.
  
  @retval Record Find the record.
  
**/
LOG_RECORD_HEADER *
GetNextDataRecord (
    IN  LIST_ENTRY *Head,
    IN OUT  UINT64 *Counter
)
{
    LOG_ENTRY         *LogEntry;
    LIST_ENTRY        *Link;
    LOG_RECORD_HEADER *Record = NULL;
    UINT64            RecordId;
    UINT64            LogCount;

    RecordId = *Counter;
    for (Link = GetFirstNode(Head); Link != Head; Link = GetNextNode(Head, Link)) {
              LogEntry = LOG_ENTRY_FROM_LINK (Link);

              //
              // Check the Record Id.
              //
              LogCount = LogEntry->Record->LogCount;
              if(LogCount == RecordId) {
                          Record = LogEntry->Record;
                          *Counter = RecordId;
                          break;
              }
              *Counter = 0;
              Record = NULL;
    }
    return Record;
}

/**
  Get next error logs.

  @param[in]  *This      AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL.
  @param[in]  *RecordId  Count value.
  @param[in]  **Record   Output the record.
  
  @retval EFI_SUCCESS   Find the Error Log record.
  @retval EFI_NOT_FOUND The container is vacant.
  
**/
EFI_STATUS
EFIAPI
ChipsetErrorGetDxe (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This,
    IN OUT UINT64                            *RecordId,
    OUT LOG_RECORD_HEADER                    **Record
)
{
    CHIPSET_DATA_INSTANCE *Private;

    Private = CHIPSET_DATA_INSTANCE_FROM_THIS(This);

    //
    // Get the next record.
    //
    *Record = GetNextDataRecord (&Private->DataListHead, RecordId);

    //
    // Find the Record.
    //
    if(*Record != NULL)return EFI_SUCCESS;
    return EFI_NOT_FOUND;
}

/**
  Stores error logs.

  @param[in]  *This     AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL.
  @param[in]  *Data     Error Log structure.
  @param[in]  DataType  Error log data type.
  
  @retval  EFI_SUCCESS Function executed successfully.
  @retval  Other       Function executed unsuccessfully.
  
**/
EFI_STATUS
EFIAPI
ChipsetErrorStoreDxe (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This, 
    IN  UINT8                                *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE               DataType
)
{
    CHIPSET_DATA_INSTANCE *Private;
    UINT32                TotalSize;
    UINT32                RecordSize;
    LOG_ENTRY             *LogEntry;
    LOG_RECORD_HEADER     *Record;
    UINT8                 *RawData;
    EFI_STATUS_CODE_ELOG_INPUT *Temp;
    
    Private = CHIPSET_DATA_INSTANCE_FROM_THIS(This);

    //
    // Calculate the size.
    //
    if(DataType == EfiElogRedirSmIPMI){
        RecordSize = sizeof (LOG_RECORD_HEADER) + sizeof(EFI_SEL_RECORD_DATA);
    } else {
        RecordSize = sizeof (LOG_RECORD_HEADER) + sizeof(EFI_STATUS_CODE_ELOG_INPUT);
    }
    TotalSize = sizeof (LOG_ENTRY) + RecordSize;
    LogEntry = AllocatePool (TotalSize);

    SetMem(LogEntry, TotalSize, 0);

    //
    // Assign address
    //
    Record = (LOG_RECORD_HEADER *) (LogEntry + 1);
    RawData = (UINT8 *) (Record + 1);

    //
    // Fill in the Header.
    //
    Record->HeaderSize = (UINT16) sizeof(LOG_RECORD_HEADER);
    Record->RecordSize = RecordSize;

    //
    // Ensure LogCount is not zero
    //
    Record->LogCount = ++Private->GlobalLogCount;
    Record->DataType = DataType;

    //
    // Insert log into the internal linked list.
    //
    LogEntry->Signature = LOG_ENTRY_SIGNATURE;
    LogEntry->Record = Record;
    
    if(DataType == EfiElogRedirSmIPMI){
        LogEntry->RecordSize = sizeof(LOG_ENTRY) + sizeof(EFI_SEL_RECORD_DATA);
    } else {
        LogEntry->RecordSize = sizeof(LOG_ENTRY) + sizeof(EFI_STATUS_CODE_ELOG_INPUT);
    }
    InsertTailList (&Private->DataListHead, &LogEntry->Link);
    
    if(DataType == EfiElogRedirSmIPMI){
        CopyMem(RawData, Data, sizeof(EFI_SEL_RECORD_DATA));
    } else {
        CopyMem(RawData, Data, sizeof(EFI_STATUS_CODE_ELOG_INPUT));
        Temp = (EFI_STATUS_CODE_ELOG_INPUT *)RawData;
    }
    return EFI_SUCCESS;
}

/**
  Installs the Store Error Log Protocol.

  @param[in]  *Record Error Log structure
  @param[in]  DataType Error Log data type
  
  @retval  None.
  
**/
VOID
LogDataDxeLib (
    IN UINT8                 *Record,
    IN EFI_SM_ELOG_REDIR_TYPE DataType)
{
#if (DxeChipsetLog_SUPPORT == 1)
    EFI_STATUS                           Status = EFI_SUCCESS;
    AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *StoreData;
    AMI_CHIPSET_ERROR_REPORT_PROTOCOL    *OuputData;

    //
    // Locate AMI_CHIPSET_ERROR_REPORT_PROTOCOL protocol.
    //
    Status = gBS->LocateProtocol(&gAmiChipsetErrorReportProtocolGuid, NULL, (VOID**)&OuputData);
    if(!EFI_ERROR(Status)) {
        //
        // Report the Error Logs
        //
        Status = OuputData->ChipsetErrorReport(OuputData, Record, DataType);
        return;
    }

    //
    // Locate ChipsetLogData.
    //
    Status = gBS->LocateProtocol(&gAmiDxeChipsetErrorStoreProtocolGuid, NULL, (VOID**)&StoreData);
    if(EFI_ERROR(Status)) {
        //
        // Install the AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL
        //
        gDataInstance.ChipsetLogDataProtocol.DxeChipsetErrorStore = ChipsetErrorStoreDxe;
        gDataInstance.ChipsetLogDataProtocol.DxeChipsetErrorGet = ChipsetErrorGetDxe;
        gDataInstance.Signature = CHIPSET_DATA_INSTANCE_SIGNATURE;
        gDataInstance.Handle = NULL;
        gDataInstance.GlobalLogCount = 0;

        InitializeListHead (&gDataInstance.DataListHead);
        Status = gBS->InstallProtocolInterface (
                      &gDataInstance.Handle,
                      &gAmiDxeChipsetErrorStoreProtocolGuid,
                      EFI_NATIVE_INTERFACE,
                      &gDataInstance.ChipsetLogDataProtocol
                      );
        if(Status == EFI_SUCCESS)
            gDataInstance.ChipsetLogDataProtocol.DxeChipsetErrorStore(&gDataInstance.ChipsetLogDataProtocol, Record, DataType);
    } else {
        //
        // Call the DxeChipsetErrorStore to store Error Logs
        //
        StoreData->DxeChipsetErrorStore(StoreData, Record, DataType);
        return ;
    }
#endif
    return ;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
