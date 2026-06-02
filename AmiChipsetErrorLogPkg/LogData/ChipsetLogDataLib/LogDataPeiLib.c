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

/**@file LogDataPeiLib.c
 This file will install the AMI_PEI_CHIPSET_ERROR_STORE_PPI ppi and create HOB.
 The ChipsetLogData ppi is used to store error logs in HOB.

*/

#include <LogDataPeiLib.h>

/**
  Stores error logs.

  @param[in]  *This          AMI_PEI_CHIPSET_ERROR_STORE_PPI.
  @param[in]  **PeiServices  Pointer to the Pei Services table.
  @param[in]  *Data          Error log data.
  @param[in]  *DataType      Error data type.
  
  @retval  EFI_SUCCESS Function executed successfully.
  
**/
EFI_STATUS
EFIAPI
ChipsetErrorStorePei (
    IN  AMI_PEI_CHIPSET_ERROR_STORE_PPI  *This,
    IN  CONST EFI_PEI_SERVICES           **PeiServices,
    IN  UINT8                            *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE           DataType
    )
{
    EFI_STATUS            Status = EFI_SUCCESS;
    EFI_HOB_GUID_TYPE     *GuidHob;
    PEI_LOG_RECORD_HEADER *TempData1;
    UINT16                Count = 0;

    GuidHob = GetFirstGuidHob (&gAmiChipsetErrorLogHobGuid);
    TempData1 = GET_GUID_HOB_DATA (GuidHob);
    while(!EFI_ERROR(Status)) {
        if(TempData1->LogCount > PEI_ERROR_LOG_COUNT)
            Status = EFI_OUT_OF_RESOURCES;
        else {
            Count = TempData1->LogCount;
            TempData1 = GET_NEXT_ADDRESS(TempData1);
        }
    }

    if (Count > PEI_ERROR_LOG_COUNT) {
                return EFI_OUT_OF_RESOURCES;
    }

    if(DataType == EfiElogRedirSmIPMI)
        (*PeiServices)->CopyMem(&TempData1->DataRaw, Data, sizeof (EFI_SEL_RECORD_DATA));
    else if(DataType == EfiElogRedirSmSMBIOS)
        (*PeiServices)->CopyMem(&TempData1->DataRaw, Data, sizeof (EFI_STATUS_CODE_ELOG_INPUT));

    TempData1->DataType = DataType;
    TempData1->LogCount = Count + 1;

    return EFI_SUCCESS;
}

//
// Instance of AMI_PEI_CHIPSET_ERROR_STORE_PPI.
//
AMI_PEI_CHIPSET_ERROR_STORE_PPI gChipsetLog = {
    ChipsetErrorStorePei
};

//
// PPI Descriptor used to install the AMI_PEI_CHIPSET_ERROR_STORE_PPI.
//
EFI_PEI_PPI_DESCRIPTOR gChipsetLogPpiDescriptor[] = { 
    (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gAmiPeiChipsetErrorStorePpiGuid,
    &gChipsetLog
};

/**
  Installs the AMI_PEI_CHIPSET_ERROR_STORE_PPI and create HOB.

  @param[in]  *Record  Error log data
  @param[in]  DataType Error data type
  
  @retval  None.
  
**/
VOID
LogDataPeiLib(
    IN UINT8                  *Record,
    IN EFI_SM_ELOG_REDIR_TYPE DataType
    )
{
#if (PeiChipsetLog_SUPPORT == 1)
    EFI_STATUS                      Status;
    AMI_PEI_CHIPSET_ERROR_STORE_PPI *LogDataPpi;
    EFI_HOB_GUID_TYPE               *Hob;
    CONST EFI_PEI_SERVICES          **PeiServices;
    PEI_LOG_RECORD_HEADER           *InitFirstData;

    //
    // Get the PeiServices table.
    //
    PeiServices = GetPeiServicesTablePointer ();
    
    //
    // Locate AMI_PEI_CHIPSET_ERROR_STORE_PPI ppi.
    //
    Status = (*PeiServices)->LocatePpi (
                             PeiServices,
                             &gAmiPeiChipsetErrorStorePpiGuid,
                             0,
                             NULL,
                             &LogDataPpi
                             );
    if(Status != EFI_SUCCESS) {
              //
              // Create Hob to store the Error Logs.
              //
              Status = (*PeiServices)->CreateHob (
                                       PeiServices, EFI_HOB_TYPE_GUID_EXTENSION,
                                       (UINT16)((sizeof(PEI_LOG_RECORD_HEADER)*PEI_ERROR_LOG_COUNT) + sizeof (EFI_HOB_GUID_TYPE)),
                                       &Hob
                                       );
              if (EFI_ERROR(Status)) return ;

              (*PeiServices)->CopyMem(&Hob->Name, &gAmiChipsetErrorLogHobGuid, sizeof (EFI_GUID));

              InitFirstData = (PEI_LOG_RECORD_HEADER *)(Hob + 1);
              
              InitFirstData->DataType = DataType;
              if(DataType == EfiElogRedirSmIPMI)
                  (*PeiServices)->CopyMem(&InitFirstData->DataRaw, Record, sizeof (EFI_SEL_RECORD_DATA));
              else if(DataType == EfiElogRedirSmSMBIOS)
                  (*PeiServices)->CopyMem(&InitFirstData->DataRaw, Record, sizeof (EFI_STATUS_CODE_ELOG_INPUT));

              InitFirstData->LogCount = 1;

              //
              // Install the AMI_PEI_CHIPSET_ERROR_STORE_PPI.
              //
              Status = (*PeiServices)->InstallPpi(PeiServices, &gChipsetLogPpiDescriptor[0]);
    } else {
            // 
            // Call PeiChipsetErrorStore to store Error Log. 
            // 
            LogDataPpi->PeiChipsetErrorStore(LogDataPpi, PeiServices, Record, DataType);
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
