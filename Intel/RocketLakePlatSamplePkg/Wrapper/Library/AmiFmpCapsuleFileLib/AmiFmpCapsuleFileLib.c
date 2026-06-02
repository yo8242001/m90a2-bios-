//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/SeamlessRecoverySupportLib.h>
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
#include <Library/DevicePathLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiLib.h>
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. >>+
#include <Setup.h> 
#include <SetupVariable.h>

#define OsFilePath                              L"\\EFI\\BOOT\\BOOTX64.EFI"
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. <<+
#define CAPSULE_UPDATE_BACKUP_FILE_TEMP         L"CapUptBkTemp"


EFI_HANDLE    CapsuleDeviceHandle = NULL;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
/**
  This function returns handle for given device path in case of HDD device

  @param[in] Dp        A pointer to device path of the device
  
  @return Handle of the device
**/
EFI_HANDLE AmiFmpGetHddHandle(
    EFI_DEVICE_PATH_PROTOCOL *DevicePathNode
    )
{
    EFI_STATUS                 Status;
    EFI_HANDLE                 *Handle;
    EFI_HANDLE                 Result = NULL;
    UINTN                      BlockIoHandleCount;
    UINTN                      i;
    VOID                       *Interface;
    EFI_DEVICE_PATH_PROTOCOL   *Hdp;
    EFI_DEVICE_PATH_PROTOCOL   *Pdp;
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. >>+	
    UINT8                          *Buffer;
    UINTN                          Length;
    PCH_SETUP                   PchSetup;
    UINT32                      Attribute;  
    UINTN                       PchSetupSize = sizeof(PCH_SETUP) ;
    
    Buffer           = NULL;
    Length           = 0;
    
    Status = gRT->GetVariable(L"PchSetup", &gPchSetupVariableGuid, &Attribute, &PchSetupSize, &PchSetup);
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. <<+    
    Status = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &BlockIoHandleCount, &Handle);
    if (EFI_ERROR (Status))
        return NULL;
    
    for (i = 0; i < BlockIoHandleCount; i++) {
        Status = gBS->HandleProtocol (Handle[i], &gEfiSimpleFileSystemProtocolGuid, &Interface);
        if (EFI_ERROR (Status))
            continue;
        
        Status = gBS->HandleProtocol (Handle[i], &gEfiDevicePathProtocolGuid, &Hdp);
        if (EFI_ERROR (Status))
            continue;
        
        while (!IsDevicePathEnd(Hdp)) { //find partition node, that should be last one
            Pdp = Hdp;
            Hdp = NextDevicePathNode (Hdp);
        }
        
        if (!CompareMem (Pdp, DevicePathNode, DevicePathNodeLength (Pdp))) {
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. >>+		
            if (PchSetup.SataInterfaceMode == 1 ) {
              Status = ReadBackupFile (Handle[i], OsFilePath, (VOID **) &Buffer, &Length);
              if (EFI_ERROR (Status)) gBS->ConnectController (Handle[i], NULL, NULL, TRUE);
            }
//EIP604412 [USI][Lenovo-AIO][M90a-2] The BIOS 1BA RAID1 function test fail. <<+			
            Result = Handle[i];
            break;
        }
    }
    gBS->FreePool (Handle);
    return Result;
}

/**
  This function returns handle for given device path in case of Non-HDD device

  @param[in] Dp        A pointer to device path of the device
  
  @return Handle of the device
**/
EFI_HANDLE AmiFmpGetNonHddHandle(
    EFI_DEVICE_PATH_PROTOCOL *DevicePathNode
    )
{
    EFI_STATUS Status;
    EFI_HANDLE Handle;
    
    Status = gBS->LocateDevicePath(&gEfiSimpleFileSystemProtocolGuid, &DevicePathNode, &Handle);
    return (EFI_ERROR(Status)) ? NULL : Handle;
}

/**
  This function returns handle of first boot device

  @return Handle of first device in boot order

**/
EFI_HANDLE AmiGetCapsuleDevice (
    VOID
    )
{
    UINT8                      *Variable;
    EFI_LOAD_OPTION            *BootOption;
    EFI_STATUS                 Status;
    CHAR16                     BootOptionName[9];
    EFI_DEVICE_PATH_PROTOCOL   *DevicePathNode;
    EFI_HANDLE                 Handle;
    
    Status = GetEfiGlobalVariable2 (L"BootNext", &Variable, NULL);
    if (EFI_ERROR (Status)) {
        Status = GetEfiGlobalVariable2 (L"BootOrder", &Variable, NULL);
        if (EFI_ERROR (Status))
            return NULL;
    }
    
    UnicodeSPrintAsciiFormat (BootOptionName, 18, "Boot%4X", *(UINT16 *) Variable);
    gBS->FreePool (Variable);
    
    Status = GetEfiGlobalVariable2 (BootOptionName, &BootOption, NULL);
    if (EFI_ERROR (Status))
        return NULL;
    
    Variable = (UINT8 *) (BootOption + 1);
    DevicePathNode = (EFI_DEVICE_PATH_PROTOCOL *) (Variable + StrSize ((CHAR16 *) Variable));
    
    if (DevicePathNode->Type == MEDIA_DEVICE_PATH && DevicePathNode->SubType == MEDIA_HARDDRIVE_DP) {
        Handle = AmiFmpGetHddHandle (DevicePathNode);
    } else {
        Handle = AmiFmpGetNonHddHandle (DevicePathNode);
    }
    gBS->FreePool (BootOption);
    return Handle;
}
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++

/**
    Write Capsule image file to disk
    
    @param[in] Image                  Pointers to Capsule image file.
    @param[in] CapsuleImageSize       Capsule image file size.
    
    @retval EFI_SUCCESS               Wrote the file successfully.
    @retval Others                    Failed to write the file.

**/
EFI_STATUS
FmpSaveCapsuleToDisk (
    IN  UINT8               *Image,
    IN  UINTN               CapsuleImageSize
    )
{
    DEBUG ((DEBUG_INFO, "FmpSaveCapsuleToDisk - entry\n"));

    if (CapsuleDeviceHandle == NULL) {
        CapsuleDeviceHandle = AmiGetCapsuleDevice (); //EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page **
        if (CapsuleDeviceHandle == NULL)
            return EFI_NOT_FOUND;      
    }
    
    return WriteBackupFile (CapsuleDeviceHandle, CAPSULE_UPDATE_BACKUP_FILE_TEMP, Image, CapsuleImageSize);
}

/**
    Delete Capsule image file from disk
    
    @param[in]                        None
    
    @retval EFI_SUCCESS               Delete the file successfully.
    @retval Others                    Failed to delete the file.

**/
EFI_STATUS
FmpDeleteCapsuleFromDisk (
    VOID
    )
{
    DEBUG ((DEBUG_INFO, "FmpDeleteCapsuleFromDisk - entry\n"));

    if (CapsuleDeviceHandle == NULL) {
        CapsuleDeviceHandle = AmiGetCapsuleDevice (); //EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page **
        if (CapsuleDeviceHandle == NULL)
            return EFI_NOT_FOUND;      
    }

    return DeleteFile (CapsuleDeviceHandle, CAPSULE_UPDATE_BACKUP_FILE_TEMP);
}

/**
    Read Capsule image file from disk
    
    @param[out] Buffer                Address of the buffer to which file is read.
    @param[out] BufferSize            The size of Buffer.
    
    @retval EFI_SUCCESS               Read the file successfully.
    @retval Others                    Failed to read the file.

**/
EFI_STATUS
FmpReadCapsuleFromDisk (
    OUT VOID       **Buffer,
    OUT UINTN      *BufferSize
    )
{
    DEBUG ((DEBUG_INFO, "FmpReadCapsuleFromDisk - entry\n"));
    
    if (CapsuleDeviceHandle == NULL) {
        CapsuleDeviceHandle = AmiGetCapsuleDevice (); //EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page **
        if (CapsuleDeviceHandle == NULL)
            return EFI_NOT_FOUND;      
    }
    
    return ReadBackupFile (CapsuleDeviceHandle, CAPSULE_UPDATE_BACKUP_FILE_TEMP, (VOID **) Buffer, (UINTN *) BufferSize);
}
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
/**
  Save current ME FMP Capsule as ME recovery capsule.

  @param[in] PayloadImage       Pointer to ME FMP payload image (FMP image header is stripped off).
  @param[in] PayloadImageSize   The size of PayloadImage.

  @retval  EFI_SUCCESS    Successfully backed up necessary files on external storage.
  @retval  Others         Failed to back up necessary files.

**/
EFI_STATUS
AmiSaveMeRecoveryCapsule (
  IN VOID                         *PayloadImage,
  IN UINTN                        PayloadImageSize
  )
{
  EFI_STATUS                            Status;

  DEBUG ((DEBUG_INFO, "AmiSaveMeRecoveryCapsule - entry\n"));

  if ((PayloadImage == NULL) || (PayloadImageSize == 0)) {
    return EFI_INVALID_PARAMETER;
  }
  
  if (CapsuleDeviceHandle == NULL) {
      CapsuleDeviceHandle = AmiGetCapsuleDevice ();
      if (CapsuleDeviceHandle == NULL)
          return EFI_NOT_FOUND;      
  }

  //
  // Replace the any existing old recovery capsule with new capsule.
  //
  Status = DeleteFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME_NEW);
  if (!EFI_ERROR (Status) || (Status == EFI_NOT_FOUND)) {
    Status = WriteBackupFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME_NEW, (UINT8 *) (UINTN) PayloadImage, PayloadImageSize);
  }

  return Status;
}

/**
  Search for ME recovery capsule on storage.

  @retval  EFI_SUCCESS    Successfully read recovery capsule.
  @retval  Others         Failed to read recovery capsules.

**/
EFI_STATUS
AmiIsMeRecoveryCapsuleExistOnStorage (
  OUT VOID       **Buffer,
  OUT UINTN      *BufferSize
  )
{
  EFI_STATUS               Status;
  DEBUG ((DEBUG_INFO, "AmiIsMeRecoveryCapsuleExistOnStorage - entry\n"));

  if (CapsuleDeviceHandle == NULL) {
      CapsuleDeviceHandle = AmiGetCapsuleDevice ();
      if (CapsuleDeviceHandle == NULL)
      {
          return EFI_NOT_FOUND;
      }
  }

  Status = ReadBackupFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME, (VOID **) Buffer, (UINTN *) BufferSize);
  return Status;
}

/**
  Replace MeRecovCap with MeRecovCapNew upon successful capsule update.


  @retval  EFI_SUCCESS    Successfully old recovery capsule with new recovery capsule.
  @retval  Others         Failed to sync old/new recovery capsules.

**/
EFI_STATUS
AmiSyncMeRecoveryCapsules (
  VOID
  )
{
  EFI_STATUS                     Status;
  UINT8                          *Buffer;
  UINTN                          Length;

  Status           = EFI_SUCCESS;
  Buffer           = NULL;
  Length           = 0;

  DEBUG ((DEBUG_INFO, "AmiSyncMeRecoveryCapsules - entry\n"));

  if (CapsuleDeviceHandle == NULL) {
      CapsuleDeviceHandle = AmiGetCapsuleDevice ();
      if (CapsuleDeviceHandle == NULL)
      {
          return EFI_NOT_FOUND;
      }
  }

  Status = ReadBackupFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME_NEW, (VOID **) &Buffer, &Length);
  if (!EFI_ERROR (Status)) {
    //
    // A new ME Recovery capsule exists on storage. Replace old recovery capsule with new capsule.
    //
    Status = DeleteFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME);
    if (!EFI_ERROR (Status) || (Status == EFI_NOT_FOUND)) {
      Status = WriteBackupFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME, (UINT8 *) (UINTN) Buffer, Length);
      if (!EFI_ERROR (Status)) {
        DeleteFile (CapsuleDeviceHandle, SYSFW_UPDATE_ME_RECOVERY_CAPSULE_NAME_NEW);
      }
    }
    gBS->FreePool (Buffer);
  }

  return Status;
}
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++