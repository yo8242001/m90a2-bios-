//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <AmiHobs.h>
#include <Library\HobLib.h>
#include <Library\MemoryAllocationLib.h>
#include <Include\Pi\PiBootMode.h>
#include <Include\Protocol\DevicePath.h>
#include <Include\Protocol\SimpleFileSystem.h>
#include <Include\Protocol\BlockIo.h>
#include <Include\Protocol\PartitionInfo.h>

#if defined (BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
#include <Library\AmiBiosGuardMiscLib.h>
#endif

/**
  When do capsule update, save Rom file to ESP and name "RECOVERY.CAP"

  @param FileBuf       The rom file buffer
  @param FileSize      The file size
  
  @retval EFI_SUCCESS Execution went successfully
  @retval other       error occured during execution
**/
EFI_STATUS
SaveCapsuleFileToEsp(
IN VOID                        *FileBuf,
IN UINTN                       FileSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  *Handle = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL; 
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL; 
    EFI_BLOCK_IO_PROTOCOL       *BlockIo = NULL;
    EFI_DEVICE_PATH_PROTOCOL    *PartitionDevicePath = NULL;
    HARDDRIVE_DEVICE_PATH       *PartitionNode = NULL;
    CHAR16                      FileName[] = CONVERT_TO_WSTRING(SAVE_AND_DEL_FILE_ROM_NAME);
    UINTN                       Count, n;
    EFI_PARTITION_INFO_PROTOCOL *PartitionInfo = NULL;
    
    //get list of available Block I/O devices    
    Status=pBS->LocateHandleBuffer(ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Count, &Handle);
    //No BlockIo Present
    if(EFI_ERROR(Status)) {
        if (Status == EFI_NOT_FOUND)
            Status = EFI_WRITE_PROTECTED;
        return Status;
    }

    for(n=0; n<Count; n++){
        Status = pBS->HandleProtocol(Handle[n], &gEfiBlockIoProtocolGuid, &BlockIo);
        if(EFI_ERROR(Status)) {
            continue;
        }
        
         // if this is not partition, continue
        if(!BlockIo->Media->LogicalPartition) {
            continue;
        }
        
        Status = pBS->HandleProtocol(Handle[n], &gEfiDevicePathProtocolGuid, &PartitionDevicePath);
        if(EFI_ERROR(Status)) {
            continue;
        }
        // Get last node of the device path. It should be partition node
        PartitionNode = (HARDDRIVE_DEVICE_PATH*)DPGetLastNode(PartitionDevicePath);
        
        //Check if our partition matches Boot partition
        if(PartitionNode->Header.Type != MEDIA_DEVICE_PATH
            || PartitionNode->Header.SubType != MEDIA_HARDDRIVE_DP
        ) {
            continue;
        }
        Status = pBS->HandleProtocol(Handle[n], &gEfiPartTypeSystemPartGuid, &PartitionInfo);
        if(EFI_ERROR(Status)) {
            continue;
        }
        
        Status = pBS->HandleProtocol(Handle[n], &gEfiSimpleFileSystemProtocolGuid, &FileSystem);
        if(EFI_ERROR(Status)) {
            continue;
        }
        Status = FileSystem->OpenVolume(FileSystem,&pRootFile);
        if(EFI_ERROR (Status)) {
            continue;
        }

        //Delete previously existing "RECOVERY.CAP"
        Status = pRootFile->Open(pRootFile,&pFile, FileName,
            EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE | EFI_FILE_MODE_CREATE,0);

        if(!EFI_ERROR(Status)) {
            pFile->Delete(pFile);
            
            Status = pRootFile->Open(pRootFile,&pFile, FileName,
                EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE | EFI_FILE_MODE_CREATE,0);

            Status = pFile->Write(pFile, &FileSize, FileBuf );
            break;
        }
    }
    
    if (pFile) pFile->Close(pFile);
    if (pRootFile) pRootFile->Close(pRootFile);
    if (Handle) pBS->FreePool(Handle);
    
    return Status;
}

/**
  Before the capsule update begins, save Rom file to ESP and name "RECOVERY.CAP".

  This function will judge the BiosGuard value and then determine which file to save.

  @param void
  
  @retval void
**/
VOID SaveRomFileToEsp()
{
#if defined (BIOS_GUARD_RECOVERY_SUPPORT) && (BIOS_GUARD_RECOVERY_SUPPORT == 1)
    EFI_GUID            gBiosGuardRecoveryImageHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;
#endif
    RECOVERY_IMAGE_HOB  *RecoveryHob  = NULL;
    UINT8               *RomBuffer = NULL;
    UINTN               BufferSize = 0;
    EFI_BOOT_MODE       BootMode = 0;
    
#if defined (BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
    if(AmiGetBiosGuard()) {
        //if yes, Save BootGuard Rom to ESP.
        RecoveryHob = (RECOVERY_IMAGE_HOB *) GetFirstGuidHob (&gBiosGuardRecoveryImageHobGuid);
    } else {
        RecoveryHob = (RECOVERY_IMAGE_HOB *) GetFirstGuidHob (&gAmiRecoveryImageHobGuid);
    }
#else
    RecoveryHob = (RECOVERY_IMAGE_HOB *) GetFirstGuidHob (&gAmiRecoveryImageHobGuid);
#endif
    
    if(RecoveryHob != NULL) {
        RomBuffer = (UINT8 *)(UINTN)RecoveryHob->Address;
        BufferSize = RecoveryHob->ImageSize;
    }
    
    BootMode = GetBootMode();
    if(BOOT_ON_FLASH_UPDATE == BootMode && RomBuffer != NULL) {
        //Only BootMode is BOOT_ON_FLASH_UPDATE save file, exclude Recovery Mode 
        SaveCapsuleFileToEsp(RomBuffer,BufferSize);
    }
    
    return;
}

