//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <Base.h>
#include <Token.h>
#include <Library\EcrotCmdLib.h>
#include <Library\EcrotMeResiliencyLib.h>
#include <Library\BaseMemoryLib.h>
#include <Library\MemoryAllocationLib.h>
#include <Library\BaseLib.h>
#include <Library\DebugLib.h>
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update >>+
#include <Library\UefiBootServicesTableLib.h>
#include <Library\UefiRuntimeServicesTableLib.h>
#include <Protocol\AMIPostMgr.h>
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<+

//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update >>+
static EFI_GUID                     gAmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
static AMI_POST_MANAGER_PROTOCOL    *gAmiPostMgr = NULL;
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<+
/**
    Send unlock command to ec.

    @param VOID

    @retval UINT32  Me firmware Size
**/
EFI_STATUS
SendPfrUnlockCommand()
{
    UINT8           ErrorCode = 0;
    
    ErrorCode = EcRotSendCmdToEC(
                        EcRotCommandLock,
                        EC_ROT_CMD_UNLOCK_EC,
                        ECROT_SAVE_REGISTER);
    if(ErrorCode == EC_ROT_CMD_NO_ERROR)
        return EFI_SUCCESS;
    else
        return EFI_UNSUPPORTED;
}

/**
    Get Me firmware information from SPI_BACK.

    @param MeFwInfo Pointer to MeFwInfo.

    @retval UINT8 Error code of EC.
**/
UINT8
GetMeFwInfoFromSpiBack(
    OUT ECROT_ME_FW_INFO  **MeFwInfo
)
{
    UINT8                   ErrorCode = 0x07;
    UINT8                   *p = NULL;
    UINT32                  Crc32 = 0x23456789;
    
    if(MeFwInfo == NULL)
        return EC_ROT_CMD_UNKNOW;
                
    *MeFwInfo = AllocatePool(sizeof(ECROT_ME_FW_INFO));
    if(*MeFwInfo == NULL)
        return EC_ROT_CMD_UNKNOW;
    for(p=(UINT8 *)*MeFwInfo;p<((UINT8 *)*MeFwInfo + sizeof(ECROT_ME_FW_INFO));) {
        *p++ = 0xFF;
    }
    p = (UINT8 *)*MeFwInfo;
    ErrorCode = SendEcBackupFlashCmd (
                                ECROT_OPERATION_READ,
                                0,
                                sizeof(ECROT_ME_FW_INFO),
                                ECROT_TARGET_REGION_ME,
                                (UINT8 *)*MeFwInfo
                                );
    if(ErrorCode != EC_ROT_CMD_NO_ERROR)
        return ErrorCode;
    
    Crc32 = CalculateCrc32(
            (UINT8 *)*MeFwInfo,
            OFFSET_OF(ECROT_ME_FW_INFO,Crc32)
            );
			
//EIP599413 >>>
    /*if((*MeFwInfo)->Crc32 != Crc32)
        return EC_ROT_CMD_UNKNOW;*/
//EIP599413 <<<
    
    return EC_ROT_CMD_NO_ERROR;
}

/**
    Get Me firmware size

    @param VOID

    @retval UINT32  Me firmware Size
**/
UINT32 GetMeFwSize() 
{
    UINT8               ErrorCode = 0xFF;
    ECROT_ME_FW_INFO    *MeFwInfo = NULL;
    
    ErrorCode = GetMeFwInfoFromSpiBack(&MeFwInfo);
    if(ErrorCode == EC_ROT_CMD_NO_ERROR)
        return MeFwInfo->MeFwSize;
    else
        return 0;
    
}

/**
    Check if there is ME firmware in SPI_BACK

    @param VOID

    @retval TRUE    Exist
    @retval FALSE   Not Exist
**/
BOOLEAN
IsMeRecoveryCapsuleExistOnSpiBack()
{
    EFI_STATUS              Status;

    LVIF_DEBUG((DEBUG_INFO, "[LVIF-EC_ROT] IsMeRecoveryCapsuleExistOnSpiBack() Start\n"));
    Status = SendPfrUnlockCommand();
    if(!EFI_ERROR(Status) && GetMeFwSize())
        return TRUE;
    else
        return FALSE;
}

/**
    Get me firmware from SPI_BACK.

    @param Data     Pointer to the Rom Buffer
    @param DataSize Pointer to the Rom Buffer Size

    @retval Return Status based on errors that occurred while waiting for
        time to expire.
**/
EFI_STATUS
GetMeFwFromSpiBack (
    OUT     UINT8    **Data,
    IN OUT  UINTN   *DataSize
    )
{
    UINT8           ErrorCode = 0;
    UINT8           *pCurrent = NULL;
    UINTN           CurrentCount,TotalCount;
    UINTN           MeFwSize = 0;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] GetMeFwFromSpiBack Start\n"));
    //Get ME firmware size.
    MeFwSize = (UINTN)GetMeFwSize();
    LVIF_DEBUG((DEBUG_INFO, "  C1 MeFwSize:%x\n",MeFwSize));
    if(MeFwSize == 0)
        return EFI_UNSUPPORTED;
    if(Data == NULL || DataSize == NULL)
        return EFI_INVALID_PARAMETER;
    LVIF_DEBUG((DEBUG_INFO, "  C2\n"));
    *DataSize = MeFwSize;
    *Data = NULL;
    *Data = AllocatePool(MeFwSize);
    if(*Data == NULL)
        return EFI_OUT_OF_RESOURCES;
    pCurrent = *Data;
    LVIF_DEBUG((DEBUG_INFO, "  C3\n"));
    //Read ME firmware from SPI_BACK.
    TotalCount = MeFwSize/MAX_WINDOWS_RW_SIZE;
    for(CurrentCount=0; CurrentCount<TotalCount; CurrentCount++) {
        ErrorCode = SendEcBackupFlashCmd (
                            ECROT_OPERATION_READ,
                            (UINT32)(pCurrent - *Data + sizeof(ECROT_ME_FW_INFO)),
                            MAX_WINDOWS_RW_SIZE,
                            ECROT_TARGET_REGION_ME,
                            pCurrent
                            );
        if(ErrorCode != EC_ROT_CMD_NO_ERROR) {
            LVIF_DEBUG((DEBUG_INFO, "  C4 ErrorCode:%x\n",ErrorCode));
            return EFI_UNSUPPORTED;
        }
        pCurrent += MAX_WINDOWS_RW_SIZE;
    }
    LVIF_DEBUG((DEBUG_INFO, "[LVIF-EC_ROT] GetMeFwFromSpiBack() End\n"));
    return EFI_SUCCESS;
}

//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update >>++
/**
  Save me firmware infomation in EC.
  
  @param RecoveryBufferSize The buffer size.
  
  @retval EC_ROT_CMD_NO_ERROR   Success
  @retval Others                Fail
**/
UINT8 SaveMeFirmwareInfoWfu (
    IN UINT32 RecoveryBufferSize
    )
{
    UINT8                   EcReturn = 0xFF;
    ECROT_ME_FW_INFO        *MeFwInfo = NULL;
    UINT8                   *p = NULL;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] SaveMeFirmwareInfo Start\n"));
    MeFwInfo = AllocatePool(sizeof(ECROT_ME_FW_INFO));
    if(!MeFwInfo)
        return EC_ROT_CMD_UNKNOW;
    for(p = (UINT8 *)MeFwInfo; p < ((UINT8 *)MeFwInfo + sizeof(ECROT_ME_FW_INFO)) ;) {
        *p++ = 0xFF;
    }
    MeFwInfo->MeFwSize = RecoveryBufferSize;
    MeFwInfo->Crc32 = CalculateCrc32(
            (UINT8 *)MeFwInfo,
            OFFSET_OF(ECROT_ME_FW_INFO,Crc32)
            );

    EcReturn = SendEcBackupFlashCmd (
                    ECROT_OPERATION_PROGRAM_VERIFY,
                    0,
                    sizeof(ECROT_ME_FW_INFO),
                    ECROT_TARGET_REGION_ME,
                    (UINT8 *)MeFwInfo
                    );
    if(MeFwInfo)
        FreePool(MeFwInfo);
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] BackupMeFwToEC EcReturn:%x End\n",EcReturn));
    return EcReturn;
}

/**
  Backup ME firmware to EC main process
  
  @param VOID
  
  @retval EFI_SUCCESS 
  @retval EFI_NOT_FOUND
**/
EFI_STATUS BackupMeFwToEC()
{
    EFI_STATUS                      Status;
    UINT32                          CurrentCount;
    UINT32                          SendTotalCount = 0;
    UINT8                           EcReturn;
    UINT8                           *pCurrent = NULL;
    UINT32                          *EraseBlock = NULL;
    UINT32                          EraseOffset = 0;
    UINTN                           VariableSize;
    UINTN                           MeFwBuffSize = 0;
    UINT8                          *MeFwBuffer = NULL;
    ECROT_CAPUSULE_BUFFER_INFO      BufferInfo;
    
    UINT8                           *FirstBuffer = NULL;
    UINT32                          FirstOffsetLength;
    ECROT_ME_FW_INFO                *MeFwInfo = NULL;
    UINT8                           *p = NULL;
    
    
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] BackupMeFwToEC Start\n"));
    Status = gBS->LocateProtocol( &gAmiPostManagerProtocolGuid, NULL, &gAmiPostMgr );
    if( EFI_ERROR(Status) ) gAmiPostMgr = NULL;
    
    VariableSize = sizeof(ECROT_CAPUSULE_BUFFER_INFO);
    Status = gRT->GetVariable(
                    L"EcrotCapsuleBufferInfo",
                    &gAmiGlobalVariableGuid,
                    NULL,
                    &VariableSize,
                    &BufferInfo
                    );
    if(EFI_ERROR(Status) || !BufferInfo.BackupMeFwFlag) {
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] D0 Status:%r BackupMeFwFlag:%x\n",Status,BufferInfo.BackupMeFwFlag));
        return EFI_UNSUPPORTED;
    } else {
        BufferInfo.BackupMeFwFlag = FALSE;
        Status =  gRT->SetVariable(
                L"EcrotCapsuleBufferInfo",
                &gAmiGlobalVariableGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                VariableSize,
                &BufferInfo
                );
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] D0 SetVariable Status:%r\n",Status));
        MeFwBuffer = (UINT8 *)BufferInfo.MeFwBuffAddr;
        MeFwBuffSize = BufferInfo.MeFwBuffSize;
    }

    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_START,0,0,0,NULL);
    
    //
    // Erase ME FW
    //
    SendTotalCount = EcRotInitEraseProcess((UINT32)MeFwBuffSize + sizeof(ECROT_ME_FW_INFO), NULL);
    EraseBlock = AllocateZeroPool(SendTotalCount*sizeof(UINT32));
    EcRotInitEraseProcess((UINT32)MeFwBuffSize + sizeof(ECROT_ME_FW_INFO), EraseBlock);
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, 1, ECROT_OPERATION_ERASE, SendTotalCount, 0, gAmiPostMgr);
    for (CurrentCount=0; CurrentCount < SendTotalCount ; CurrentCount++) {
	#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
        EcReturn = SendEcBackupFlashCmd( ECROT_OPERATION_ERASE,
                                            EraseOffset,
                                            EraseBlock[CurrentCount] >> 12,
                                            ECROT_TARGET_REGION_ME,
                                            NULL
                                            );
    #endif
	#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
	    EcReturn = SendEcBackupFlashCmd( ECROT_OPERATION_ERASE,
                                            EraseOffset,
                                            EraseBlock[CurrentCount] >> 16,
                                            ECROT_TARGET_REGION_ME,
                                            NULL
                                            );
    #endif
	    if(EcReturn != EC_ROT_CMD_NO_ERROR){
            LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] D3 EcReturn:%x\n",EcReturn));
            LVIF_DEBUG((DEBUG_INFO,"                 CurrentCount:%x\n",CurrentCount));
            LVIF_DEBUG((DEBUG_INFO,"                 SendTotalCount:%x\n",SendTotalCount));
            LVIF_DEBUG((DEBUG_INFO,"                 EraseOffset:%x\n",EraseOffset));
            LVIF_DEBUG((DEBUG_INFO,"                 Block:%x\n",EraseBlock[CurrentCount]));
            return EFI_UNSUPPORTED;
        }
        EraseOffset += EraseBlock[CurrentCount];
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, 1, ECROT_OPERATION_ERASE, SendTotalCount, CurrentCount, gAmiPostMgr);
    }
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, 1, ECROT_OPERATION_ERASE, 0, 0, gAmiPostMgr);
        
    // Backup ME FW Info
    //EcReturn = SaveMeFirmwareInfoWfu((UINT32)MeFwBuffSize);
	
    MeFwInfo = AllocatePool(sizeof(ECROT_ME_FW_INFO));
    if(!MeFwInfo)
        return EC_ROT_CMD_UNKNOW;
    for(p = (UINT8 *)MeFwInfo; p < ((UINT8 *)MeFwInfo + sizeof(ECROT_ME_FW_INFO)) ;) {
        *p++ = 0xFF;
    }
    MeFwInfo->MeFwSize = (UINT32)MeFwBuffSize;
    MeFwInfo->Crc32 = CalculateCrc32(
            (UINT8 *)MeFwInfo,
            OFFSET_OF(ECROT_ME_FW_INFO,Crc32)
            );
    FirstBuffer = AllocatePool(MAX_WINDOWS_RW_SIZE);
    memcpy(FirstBuffer,MeFwInfo,sizeof(ECROT_ME_FW_INFO));
    FirstOffsetLength = (UINT32)(MAX_WINDOWS_RW_SIZE - sizeof(ECROT_ME_FW_INFO));
    memcpy(FirstBuffer+sizeof(ECROT_ME_FW_INFO),MeFwBuffer,FirstOffsetLength);
    
    if (EcReturn != EC_ROT_CMD_NO_ERROR) {
            return EFI_UNSUPPORTED;
    }
    
    //
    // Backup ME FW
    //
    SendTotalCount = ((UINT32)MeFwBuffSize) / MAX_WINDOWS_RW_SIZE;
    ProcessBarForOption(AMI_PROGRESS_BOX_INIT, 1, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, 0, gAmiPostMgr);
    pCurrent = MeFwBuffer;  
    
    EcReturn = SendEcBackupFlashCmd (
            ECROT_OPERATION_PROGRAM_VERIFY,
            0,
            MAX_WINDOWS_RW_SIZE,
            ECROT_TARGET_REGION_ME,
            FirstBuffer
            );
    if (EcReturn != EC_ROT_CMD_NO_ERROR) {
            return EFI_UNSUPPORTED;
    }
    pCurrent += FirstOffsetLength;
    if(MeFwInfo)
        FreePool(MeFwInfo);
    if(FirstBuffer)
        FreePool(FirstBuffer);
    
    
    // Transfer Rom data to EC.
    for (CurrentCount=0; CurrentCount < SendTotalCount ; CurrentCount++) {        
        EcReturn = SendEcBackupFlashCmd (
                ECROT_OPERATION_PROGRAM_VERIFY,
                (UINT32)(sizeof(ECROT_ME_FW_INFO) + pCurrent - MeFwBuffer),
                (UINT16)MAX_WINDOWS_RW_SIZE,
                ECROT_TARGET_REGION_ME,
                pCurrent
                );
        if (EcReturn != EC_ROT_CMD_NO_ERROR) {
                return EFI_UNSUPPORTED;
        }
        ProcessBarForOption(AMI_PROGRESS_BOX_UPDATE, 1, ECROT_OPERATION_PROGRAM_VERIFY, SendTotalCount, CurrentCount, gAmiPostMgr);
        pCurrent += MAX_WINDOWS_RW_SIZE;
    }
    //if ((MeFwBuffSize < MAX_WINDOWS_RW_SIZE) && (MeFwBuffSize > 0) ) {
    //if (MeFwBuffSize % MAX_WINDOWS_RW_SIZE ) {
    if ((MeFwBuffSize - FirstOffsetLength) % MAX_WINDOWS_RW_SIZE ) {
        SendEcBackupFlashCmd (
                ECROT_OPERATION_PROGRAM_VERIFY,
                (UINT32)(sizeof(ECROT_ME_FW_INFO) + pCurrent - MeFwBuffer),
                //(UINT16)(MeFwBuffSize % MAX_WINDOWS_RW_SIZE),
                (UINT16)((MeFwBuffSize - FirstOffsetLength) % MAX_WINDOWS_RW_SIZE ),                
                ECROT_TARGET_REGION_ME,
                pCurrent
                );
    }
    EcReturn = SendEcBackupFlashCmd(ECROT_OPERATION_END,0,0,0,NULL);
    ProcessBarForOption(AMI_PROGRESS_BOX_CLOSE, 1, ECROT_OPERATION_PROGRAM_VERIFY, 0, 0, gAmiPostMgr);
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] BackupMeFwToEC End\n"));
    return EFI_SUCCESS;
}
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<++
