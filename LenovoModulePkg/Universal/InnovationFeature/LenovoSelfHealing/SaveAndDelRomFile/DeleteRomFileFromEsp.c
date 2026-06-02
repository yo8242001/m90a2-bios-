//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


#include <AmiDxeLib.h>
#include <Token.h>
#include <Guid\FileInfo.h>
#include <Protocol\SimpleFileSystem.h>
#include <Include\Protocol\PartitionInfo.h>

/**
  After the update is completed, the "RECOVERY.CAP" in the ESP file will be deleted.

  @param void
  
  @retval void
**/
VOID
DeleteRomFileFromEsp (
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      *FileSysHandle = NULL;
    EFI_FILE_PROTOCOL               *RootFile = NULL;
    EFI_FILE_PROTOCOL               *File = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *pVolume = NULL;
    UINTN                           HandleNum, Index;
    CHAR16                          *OpenFileName = CONVERT_TO_WSTRING(SAVE_AND_DEL_FILE_ROM_NAME);
    EFI_PARTITION_INFO_PROTOCOL     *PartitionInfo = NULL;
    
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                        &gEfiSimpleFileSystemProtocolGuid,
                                        NULL,
                                        &HandleNum,
                                        &FileSysHandle);
    if(!EFI_ERROR(Status)){
        for(Index=0; Index<HandleNum; Index++){
            
            Status = pBS->HandleProtocol(FileSysHandle[Index], &gEfiPartTypeSystemPartGuid, &PartitionInfo);
            if(EFI_ERROR(Status)) continue;
            Status = pBS->HandleProtocol(FileSysHandle[Index], &gEfiSimpleFileSystemProtocolGuid, (VOID **)&pVolume);
            if(EFI_ERROR(Status)) continue;
            Status = pVolume->OpenVolume(pVolume, &RootFile);
            if(EFI_ERROR(Status)) continue;
            
            Status = RootFile->Open(RootFile,
                                &File,
                                OpenFileName,
                                EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE,
                                0);
            if(EFI_ERROR(Status)) continue;
            
            Status = File->Delete(File);
            if(RootFile){
                RootFile->Close(RootFile);
                RootFile = NULL;
            }
        }
    }
    if(FileSysHandle)
        pBS->FreePool(FileSysHandle);
    return;
}

