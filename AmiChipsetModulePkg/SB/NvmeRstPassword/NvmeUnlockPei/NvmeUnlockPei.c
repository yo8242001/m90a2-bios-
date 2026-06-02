//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NvmeUnlockPei.c

**/
#include <NvmeUnlockPei.h>

NVME_LOCK_BOX_DATA       *gRestoreLockBoxData = NULL;
UINTN                    gTotalDeviceCount = 0;

EFI_GUID gPeiToTcgSecSmmDataGuid = PEI_TO_TCG_SEC_SMM_DATA_GUID;
EFI_GUID gPeiToHddSecSmmDataGuid = PEI_TO_HDD_SEC_SMM_DATA_GUID;
EFI_GUID gHddSecLockBoxDataGuid = HDD_SEC_LOCK_BOX_DATA_GUID;
EFI_GUID gTcgSecLockBoxDataGuid = TCG_SEC_LOCK_BOX_DATA_GUID;

EFI_PEI_NOTIFY_DESCRIPTOR gPostScriptTableNotifyDesc = {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gPeiPostScriptTablePpiGuid,
    PostScriptTableCallback
};


/**
    Sends remapped NVMe's MmioBase to SMM
    
    @param OpalDeviceInfo
    @param MmioBase
    @param IsTcgPwd
    
    @return EFI_STATUS
 
**/
EFI_STATUS
SendMmioBaseToSmm(
    IN  PEI_OPAL_DEVICE_INFO        *OpalDeviceInfo,
    IN  UINTN                       MmioBase,
    IN  BOOLEAN                     IsTcgPwd
)
{
    EFI_STATUS                         Status;
    REMAPPED_NVME_DATA                 *RemappedNvmeData;
    EFI_PEI_SMM_COMMUNICATION_PPI      *SmmCommunicationPpi;
    EFI_SMM_COMMUNICATE_HEADER         *CommHeader;
    UINT8                              CommBuffer[sizeof(EFI_GUID) + sizeof(UINT64) + sizeof(REMAPPED_NVME_DATA)];
    UINTN                              CommSize;
    EFI_GUID                           *CommGuid;
    
    Status = PeiServicesLocatePpi ( &gEfiPeiSmmCommunicationPpiGuid,
                                    0,
                                    NULL,
                                    (VOID **)&SmmCommunicationPpi );
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    CommHeader = (EFI_SMM_COMMUNICATE_HEADER *)&CommBuffer[0];
    
    ZeroMem(CommHeader, sizeof(CommBuffer));
   
    CommHeader->MessageLength = sizeof(REMAPPED_NVME_DATA);
    CommSize = sizeof(CommBuffer);
    
    if(IsTcgPwd){
        CommGuid = &gPeiToTcgSecSmmDataGuid;
    } else {
        CommGuid = &gPeiToHddSecSmmDataGuid;
    }
    
    CopyMem (&CommHeader->HeaderGuid, CommGuid, sizeof(EFI_GUID));
    
    RemappedNvmeData = (REMAPPED_NVME_DATA*)&CommBuffer[sizeof(EFI_GUID) + sizeof(UINT64)];
    
    RemappedNvmeData->Bus = OpalDeviceInfo->Bus;
    RemappedNvmeData->Device = OpalDeviceInfo->Device;
    RemappedNvmeData->Function = OpalDeviceInfo->Function;
    RemappedNvmeData->Port = OpalDeviceInfo->Port;
    RemappedNvmeData->PortMultiplierPort = OpalDeviceInfo->PortMultiplierPort;
    RemappedNvmeData->MmioBase = (UINT64)MmioBase;
    RemappedNvmeData->Signature = RST_PWD_SIGNATURE;
    
    Status = SmmCommunicationPpi->Communicate ( SmmCommunicationPpi,
                                                &CommBuffer,
                                                &CommSize );
    DEBUG((DEBUG_INFO, "NvmeUnlockPei: Communicate Status - %r\n", Status));
    
    return EFI_SUCCESS;
}

/**
    Once BootScript restoration done, gets remapped device BAR using OpalDeviceInfoPpi
    and send it to SMM
    
    @param PeiServices
    @param NotifyDesc
    @param InvokePpi
    
    @return EFI_STATUS
 
**/
EFI_STATUS
EFIAPI
PostScriptTableCallback(
    IN  EFI_PEI_SERVICES               **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR      *NotifyDesc,
    IN  VOID                           *InvokePpi
)
{
    EFI_STATUS                         Status;
    PEI_OPAL_DEVICE_INFO_PPI           *OpalDeviceInfoPpi = NULL;
    PEI_OPAL_DEVICE_INFO               OpalDeviceInfo;
    UINTN                              MmioBase;
    UINT32                             NamespaceId;
    UINTN                              Index;
    
    DEBUG((DEBUG_INFO, "NvmeUnlockPei: PostScriptTableCallback\n"));
    
    Status = PeiServicesLocatePpi( &gPeiOpalDeviceInfoPpiGuid, 
                                   0, 
                                   NULL, 
                                   (VOID**)&OpalDeviceInfoPpi );
    if (EFI_ERROR(Status)) { // TCG NVMe device not remapped
        DEBUG((DEBUG_INFO, "NvmeUnlockPei: Locate PeiOpalDeviceInfoPpi Status - %r\n", Status));
        return Status;
    }
        
    for (Index = 0; Index < gTotalDeviceCount; Index++) {
        
        // If the device is remapped then Port and PmPort number will be valid
        if (!gRestoreLockBoxData[Index].Port && !gRestoreLockBoxData[Index].PortMultiplierPort) {
            DEBUG((DEBUG_INFO, "NvmeUnlockPei: Invalid Port and PmPort number\n"));
            continue;
        }
        
        OpalDeviceInfo.Bus = gRestoreLockBoxData[Index].Bus;
        OpalDeviceInfo.Device = gRestoreLockBoxData[Index].Device;
        OpalDeviceInfo.Function = gRestoreLockBoxData[Index].Function;
        OpalDeviceInfo.Port = gRestoreLockBoxData[Index].Port;
        OpalDeviceInfo.PortMultiplierPort = gRestoreLockBoxData[Index].PortMultiplierPort;
        
        Status = OpalDeviceInfoPpi->GetDeviceInfo( OpalDeviceInfoPpi,
                                                   &OpalDeviceInfo,
                                                   &MmioBase,
                                                   &NamespaceId );
        if (EFI_ERROR(Status)) {
            DEBUG((DEBUG_INFO, "NvmeUnlockPei: GetDeviceInfo Status - %r\n", Status));
            continue;
        }
        
        DEBUG((DEBUG_INFO, "NvmeUnlockPei: MmioBase - 0x%x\n", MmioBase));
        
        Status = SendMmioBaseToSmm(&OpalDeviceInfo, MmioBase, gRestoreLockBoxData[Index].IsTcgPwd);
        DEBUG((DEBUG_INFO, "SendMmioBaseToSmm - %r\n", Status));
    }
    
    return EFI_SUCCESS;
}

/**
    Entry Point for NvmeUnlockPei driver

    @param  FileHandle
    @param  PeiServices

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
NvmeUnlockPeiEntry (
  IN EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES    **PeiServices
)
{
    EFI_STATUS                         Status;
    EFI_STATUS                         Status1 = EFI_SUCCESS;
    EFI_BOOT_MODE                      BootMode;
    UINTN                              TcgSecLockBoxSize = 0;
    UINTN                              HddSecLockBoxSize = 0;
    
    Status = PeiServicesGetBootMode (&BootMode);
    if (EFI_ERROR(Status) || (BootMode != BOOT_ON_S3_RESUME)) {
        return Status;
    }
    
    // First get LockBox data size
    TcgSecLockBoxSize = sizeof(gRestoreLockBoxData);
    Status = RestoreLockBox (&gTcgSecLockBoxDataGuid, &gRestoreLockBoxData, &TcgSecLockBoxSize);
    if (Status != EFI_BUFFER_TOO_SMALL){
        TcgSecLockBoxSize = 0;
    }
    
    HddSecLockBoxSize = sizeof(gRestoreLockBoxData);
    Status = RestoreLockBox (&gHddSecLockBoxDataGuid, &gRestoreLockBoxData, &HddSecLockBoxSize);
    if (Status != EFI_BUFFER_TOO_SMALL){
        HddSecLockBoxSize = 0;
    }
    
    // If LockBox data size is zero, then return
    if((TcgSecLockBoxSize + HddSecLockBoxSize) == 0) {
        DEBUG ((DEBUG_INFO, "NvmeUnlockPei: LockBox data not found\n"));
        return EFI_SUCCESS;
    }
        
    // Restore LockBox data
    gRestoreLockBoxData = AllocateZeroPool(TcgSecLockBoxSize + HddSecLockBoxSize);
    if (gRestoreLockBoxData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
	
	Status = EFI_SUCCESS;
    
    // Check whether TcgStorageSecurity LockBox data present or not
    if(TcgSecLockBoxSize && (TcgSecLockBoxSize != sizeof(gRestoreLockBoxData))) {
        Status = RestoreLockBox (&gTcgSecLockBoxDataGuid, gRestoreLockBoxData, &TcgSecLockBoxSize);
    }
    
    // Check whether HddSecurity LockBox data present or not
    if(HddSecLockBoxSize && (HddSecLockBoxSize != sizeof(gRestoreLockBoxData))) {
        Status1 = RestoreLockBox (&gHddSecLockBoxDataGuid, (VOID*)((UINT8*)gRestoreLockBoxData + TcgSecLockBoxSize), &HddSecLockBoxSize);
    }

    if (EFI_ERROR(Status) || EFI_ERROR(Status1)) {
        DEBUG ((DEBUG_ERROR, "NvmeUnlockPei: Failed to restore Lock box data Status: %r, Status1: %r\n", Status, Status1));
        return Status;
    }
    
    gTotalDeviceCount = (TcgSecLockBoxSize + HddSecLockBoxSize) / sizeof(NVME_LOCK_BOX_DATA);
    DEBUG((DEBUG_INFO, "NvmeUnlockPei: TotalDeviceCount - %d\n", gTotalDeviceCount));
    if (gTotalDeviceCount == 0) {
        return EFI_NOT_FOUND;
    }
    
    Status = PeiServicesNotifyPpi (&gPostScriptTableNotifyDesc);
    return Status;
}
