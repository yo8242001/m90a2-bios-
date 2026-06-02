//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************


#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <TransferNvramPasswordToSmram.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>

/**
    Procedure:  TransferNVMePasswordToSmram
    Description: Transfer NVMe password from NVRAM to Smram.
    
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS TransferNVMePasswordToSmram(VOID)
{
    EFI_STATUS                              Status                      =   EFI_SUCCESS;
    UINT8                                   NVMePasswordSize            =   0;
    UINT8                                   NVMePasswordType            =   0;
    UINT8                                   NVMeMasterPwdIdentifier     =   0;
    UINT8                                   *HashedBuffer               =   NULL;
    UINT8                                   *SaveHddHashedBuffer        =   NULL;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL        *LemHdpBackupToNvramProtocol =  NULL;
    LEM_PASSWORD_STORE_PROTOCOL             *LemPasswordStoreProtocol   =   NULL;
    IDENTIFY_CONTROLLER_DATA                *NVMeIdentifyData           =   NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL        *sLEMSataPortOverride2Protocol = NULL;
    UINT8                                   MaxPcieNvmeNum = 0, i = 0, j = 0;
    LEM_DISK_RELATED2_PROTOCOL              *sLEMDiskRelated2Protocol = NULL;
    UINT8                                   *PcieSlotBuff = NULL;
    UINT8                                   PcieSlotSize = 0;
    AMI_HDD_SECURITY_PROTOCOL               *AMIHddSecurityProtocol = NULL;
    AMI_HDD_PASSWORD_FLAGS                  IdePasswordFlags;
    //NVME_SECURITY_RECEIVE_BUFFER            *SecReceiveBuffer = NULL;
    
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, (VOID **)&LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNVMeSNFVMNCheckSum ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
            //no pcie nvme device present
            if(MaxPcieNvmeNum == 0) continue;
            
            //show pcie nvme ModelNumber
            for(j=0; j<MaxPcieNvmeNum; j++){
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(PcieSlotBuff[i], j, &NVMeIdentifyData);
                LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeIdentifyData Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                if(EFI_ERROR(Status)) continue;
                
                //Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecReceiveBuffer(PcieSlotBuff[i], j, &SecReceiveBuffer);
                //if(EFI_ERROR(Status)) continue;
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeSecurityProtocol(PcieSlotBuff[i], j, &AMIHddSecurityProtocol);
                if(EFI_ERROR(Status)) continue;
                Status = AMIHddSecurityProtocol->ReturnIdePasswordFlags(AMIHddSecurityProtocol, &IdePasswordFlags);
                if(EFI_ERROR(Status)) continue;
                
                //Get MasterPwdIdentifier which is the same with Hdd_Password_Rev_92.
                //NVMeMasterPwdIdentifier = (UINT8)(((SecReceiveBuffer->MasterPwdIdentifier>>8) | (SecReceiveBuffer->MasterPwdIdentifier<<8)) & 0x0003);
//EIP577869 update OpalPasswordSupport minimum patch >>+
                if(IdePasswordFlags & 0x00020000){
                    NVMeMasterPwdIdentifier = Rev92_USER_ADMIN;
                }else if(IdePasswordFlags & 0x00010000){
                    NVMeMasterPwdIdentifier = Rev92_ADMIN;
                }
//EIP577869 update OpalPasswordSupport minimum patch <<+
                
                for(NVMePasswordType = USER_NVME_HDP; NVMePasswordType < MAX_HDP_TYPE; NVMePasswordType ++){ //EIP577869*
                    Status = LemHdpBackupToNvramProtocol->ReadHdpFromNvram(NVMeIdentifyData->SerialNumber, NVMePasswordType, &NVMePasswordSize, &HashedBuffer);
                    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadHdpFromNvram = %r \n",Status));
                    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] NVMePasswordType = %x \n",NVMePasswordType));
                    if(!EFI_ERROR(Status)){
                        Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &SaveHddHashedBuffer);
                        
                        MemSet((void*)SaveHddHashedBuffer, VALID_HASH_RESULT_LENGTH, 0x0);
                        
                        MemCpy((UINT8*)SaveHddHashedBuffer, (UINT8*)HashedBuffer, VALID_HASH_RESULT_LENGTH);
                        
                        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PCIeSlotNum = %x \n",PcieSlotBuff[i]));
                        Status = LemPasswordStoreProtocol->SaveHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, 
                                PcieSlotBuff[i],
                                NVMePasswordType,
                                VALID_HASH_RESULT_LENGTH,
                                NVMeMasterPwdIdentifier,
                                SaveHddHashedBuffer
                                );
                        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SaveHddPasswordByPrintPort = %r \n",Status));
                        
                        if(SaveHddHashedBuffer){
                            pBS->FreePool(SaveHddHashedBuffer);
                        }
                    }
                }
            }
        }
    }
    
    return Status;
}

/**
    Procedure:  TransferHDDPasswordToSmram
    Description: Transfer Hard disk password from NVRAM to SMRam.
    
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS TransferHDDPasswordToSmram(VOID)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINT8                               index, SATAPasswordType = 0;
    UINT8                               SATAPrintedPortNum = 0;
    UINT8                               SATAActualPortNum = 0;
    UINT8                               TotalSATAPortNums = 0;
    UINT8                               HddPasswordBufferSize = 0;
    UINT8                               *Password = NULL;
    IDENTIFY_DATA                       SATAIdentifyData;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL     *LemHddPortOverrideProtocol = NULL;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL         *LemPasswordStoreProtocol = NULL;
    LEM_DISK_RELATED_PROTOCOL           *LemDiskRelatedPortocol = NULL;
    UINT8                               *HashedBuffer = NULL;
    UINT8                               Hdd_Password_Rev_92 = 0;
    UINT8                               *SaveHddHashedBuffer = NULL;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid, NULL, (VOID **)&LemHddPortOverrideProtocol); 
    if(EFI_ERROR(Status)) return Status;

    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, (VOID **)&LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid, NULL, (VOID **)&LemDiskRelatedPortocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalSATAPortNums);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] TotalSATAPortNums = %x \n",TotalSATAPortNums));
    if(EFI_ERROR(Status)||TotalSATAPortNums == 0) return Status;
    
    for(index=0; index<TotalSATAPortNums; index++){
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(LEM_SATA_MODE_AHCI, index, &SATAPrintedPortNum, &SATAActualPortNum);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SATAPrintedPortNum = %x \n",SATAPrintedPortNum));
        if(!EFI_ERROR(Status)){
            Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(SATAPrintedPortNum, &SATAIdentifyData );
            if(!EFI_ERROR(Status)){
                Hdd_Password_Rev_92 = (UINT8)(SATAIdentifyData.Master_Password_Rev_92 & 0x0003);
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Hdd_Password_Rev_92 = %x \n",Hdd_Password_Rev_92));
            }else{
                continue;
            }
        }else{
            continue;
        }
        
        for(SATAPasswordType = USER_HDP; SATAPasswordType < USER_OR_MASTER; SATAPasswordType++){
            Status = LemHdpBackupToNvramProtocol->ReadHdpFromNvram(SATAIdentifyData.Serial_Number_10, SATAPasswordType, &HddPasswordBufferSize, &HashedBuffer);
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SATAPasswordType = %x ReadHdpFromNvram = %r \n",SATAPasswordType,Status));
            if(!EFI_ERROR(Status)){
                Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &SaveHddHashedBuffer);
                
                MemSet((void*)SaveHddHashedBuffer, VALID_HASH_RESULT_LENGTH, 0x0);
                
                MemCpy((UINT8*)SaveHddHashedBuffer, (UINT8*)HashedBuffer, VALID_HASH_RESULT_LENGTH);
                
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SATAPrintedPortNum = %x \n",SATAPrintedPortNum));
                
                Status = LemPasswordStoreProtocol->SaveHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, 
                        SATAPrintedPortNum, 
                        SATAPasswordType, 
                        VALID_HASH_RESULT_LENGTH, 
                        Hdd_Password_Rev_92, 
                        SaveHddHashedBuffer
                        );
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SaveHddPasswordByPrintPort = %r \n",Status));
                
                if(SaveHddHashedBuffer){
                    pBS->FreePool(SaveHddHashedBuffer);
                }
            }
        }
    }
    
    return Status;
}

/**
    Procedure:  TransferNvramPasswordToSmram
    Description: Transfer password from NVRAM to Smram.
    
    @param[in]EFI_EVENT    Event,
    @param[in]VOID         *Context
    
    @retval  
    
**/
VOID 
EFIAPI
TransferNvramPasswordToSmram(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    TransferHDDPasswordToSmram();
    
    TransferNVMePasswordToSmram();
    
    if(Event)pBS->CloseEvent(Event);
    
    return;
}

EFI_STATUS TransferNvramPasswordToSmramEntryPoint(
	IN EFI_HANDLE       ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       ReadyToBootEvent;
    
	InitAmiLib(ImageHandle,SystemTable);

    Status = CreateReadyToBootEvent(
                TPL_CALLBACK,
                TransferNvramPasswordToSmram,
                NULL,
                &ReadyToBootEvent
            );
    
	return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
