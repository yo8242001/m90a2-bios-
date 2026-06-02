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

/**@file LogDataSmmLib.c
 This file will use Runtime Service SetVarable function to store Smm Error Logs.

*/

#include <ChipsetLogData.h>

//
// Global Variable
//
CHIPSET_DATA_INSTANCE gDataInstance;

/**
  Store the Smm Error Log

  @param[in]  *Record   Error Log structure.
  @param[in]  DataType  Error Log data type.
  
  @retval  None.
  
**/
VOID
LogDataSmmLib (
    IN UINT8                  *Record,
    IN EFI_SM_ELOG_REDIR_TYPE DataType)
{
#if (SmmChipsetLog_SUPPORT == 1)
    EFI_STATUS                           Status;
    AMI_CHIPSET_ERROR_REPORT_PROTOCOL    *OuputData;
    AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *StoreData;

    //
    // Get the Variable
    //
    Status = gSmst->SmmLocateProtocol(&gAmiChipsetErrorReportProtocolGuid, NULL, (VOID**)&OuputData);
    if(!EFI_ERROR(Status)) {
        //
        // Report the Error Logs
        //
        Status = OuputData->ChipsetErrorReport(OuputData, Record, DataType);
        return;
    }
    Status = gSmst->SmmLocateProtocol(&gAmiDxeChipsetErrorStoreProtocolGuid, NULL, (VOID**)&StoreData);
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
        Status = gSmst->SmmInstallProtocolInterface (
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
