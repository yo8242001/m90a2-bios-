//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2011, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
#include <EFI.h>
#include <AmiLib.h>
#include "AutoId.h"
#include "minisetup.h"
#include <token.h>
#include <Setup.h>
#include <Protocol/DevicePath.h>
#include <AmiProtocol.h>
#include <Protocol/BlockIo.h>
#include <Protocol\UsbIo.h>
#include "Protocol\SimpleFileSystem.h"
#include "DeviceFirmwareUpdGuid.h"


#define     LEM_ZH_OS_EFI_FILE_NAME      L"\\EFI\\Microsoft\\Boot\\Resources\\zh-CN"
#define     LEM_EN_OS_EFI_FILE_NAME      L"\\EFI\\Microsoft\\Boot\\Resources\\en-US"

static EFI_DEVICE_PATH_PROTOCOL* 
FindDeviceNodeInDevicePath (
  IN EFI_DEVICE_PATH_PROTOCOL *DevicePath,
  IN UINT8 Type,
  IN UINT8 SubType)
{
    while(DevicePath != NULL && !isEndNode(DevicePath))
    {
        if(DevicePath->Type == Type && DevicePath->SubType == SubType)
            return DevicePath;
        DevicePath = NEXT_NODE(DevicePath);
    }
    return NULL;
}

//Lenovo Windows Firmware Update User Experience v03.docx
//4 Appendix Desktop Firmware Update Boot Screen
//Before BIOS start to display the firmware update screen, BIOS should check whether
//there is folder "zh-cn" under path:FS1:\EFI\microsoft\boot\resources\ . if there is
//zh-cn folder, then BIOS should display English + Chinese warning message.
VOID
LEMOsUpdateCapsuleGetOSLanguage(
  UINT8 *OSLanguage
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Count = 0, n = 0;
    EFI_HANDLE                  *Handle = NULL;
    EFI_DEVICE_PATH_PROTOCOL    *PartDevicePath = NULL;
    EFI_USB_IO_PROTOCOL         *UsbIo = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_GUID                    gSimpleFileSystemGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL;
    
    
    //get list of available Block I/O devices
    Status = gBS->LocateHandleBuffer(ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Count, &Handle);
    //No BlockIo Present
    if(EFI_ERROR(Status)) goto Exit;
    
    for(n = 0; n < Count; n++){
        EFI_BLOCK_IO_PROTOCOL       *BlockIo = NULL;
        EFI_DEVICE_PATH_PROTOCOL    *PartitionDevicePath = NULL;
        HARDDRIVE_DEVICE_PATH       *PartitionNode = NULL;
        
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiBlockIoProtocolGuid, &BlockIo);
        if(EFI_ERROR(Status)) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiUsbIoProtocolGuid, &UsbIo);
        if(!EFI_ERROR(Status)) continue;
        
         // if this is not partition, continue
        if(!BlockIo->Media->LogicalPartition) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiDevicePathProtocolGuid, &PartitionDevicePath);
        if(EFI_ERROR(Status)) continue;
        
        // Get last node of the device path. It should be partition node
//        PartitionNode = (HARDDRIVE_DEVICE_PATH*)DPGetLastNode(PartitionDevicePath);
        //Check GPT partiton.
//        if(PartitionNode->MBRType != 0x02) continue;
        
        //Check if our partition matches Boot partition
//        if(PartitionNode->Header.Type != MEDIA_DEVICE_PATH
//            || PartitionNode->Header.SubType != MEDIA_HARDDRIVE_DP
//        ) continue;
        
        PartitionNode = (HARDDRIVE_DEVICE_PATH *)FindDeviceNodeInDevicePath(PartitionDevicePath, MEDIA_DEVICE_PATH, MEDIA_HARDDRIVE_DP);
        if(PartitionNode == NULL) continue;
        if(PartitionNode->MBRType != 0x02) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gSimpleFileSystemGuid, &FileSystem);
        if(EFI_ERROR(Status)) continue;
        
        Status = FileSystem->OpenVolume(FileSystem,&pRootFile);
        if(EFI_ERROR (Status)) continue;
        
        Status = pRootFile->Open(pRootFile, &pFile, LEM_ZH_OS_EFI_FILE_NAME, EFI_FILE_MODE_READ, 0);
        if(!EFI_ERROR(Status)){
            if(pFile){
                pFile->Close(pFile);
                pFile = NULL;
            }
            
            *OSLanguage = LEM_OS_LANGUAGE_ZH;
            break;
        }
    }
    
Exit:
    
    if(Handle) gBS->FreePool(Handle);
    
    return;
}

//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2011, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
