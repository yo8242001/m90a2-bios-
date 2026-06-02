//
// This file contains 'Framework Code' and is licensed as such
// under the terms of your license agreement with Intel or your
// vendor.  This file may not be modified, except as allowed by
// additional terms of your license agreement.
//                                           
/** @file

Copyright (c) 2012 - 2013, Intel Corporation. All rights reserved.<BR>
This software and associated documentation (if any) is furnished
under a license and may only be used or copied in accordance
with the terms of the license.  Except as permitted by such
license, no part of this software or documentation may be
reproduced, stored in a retrieval system, or transmitted in any
form or by any means without the express written consent of
Intel Corporation.

Module Name:

  BdsPlatform.c

Abstract:

  This file include all platform action which can be customized
  by IBV/OEM.

**/

#include <Uefi.h>

#include <Pi/PiStatusCode.h>

#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseLib.h>
#include <Library/UefiLib.h>
#include <Library/DevicePathLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/PrintLib.h>

#include <Protocol/DevicePathToText.h>
#include <Protocol/AtaPassThru.h>
#include <Library/PcdLib.h>
#include <BootState.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/UsbIo.h>
#include <Protocol/SuperIo.h>
#include <Token.h>
//
//Below header file is the OUTPUTREGISTER from RocketLakePlatSamplePkg\Features\TrustedDeviceSetup\TrustedDeviceSetupExtensionProtocol.h
//
#include <AmiTrustedDeviceSetupExtensionProtocol.h>

extern EFI_GUID                        gEfiBlockIoProtocolGuid;

/**
  This function converts an input device structure to a Unicode string.

  @param DevPath                  A pointer to the device path structure.

  @return A new allocated Unicode string that represents the device path.
**/
CHAR16 *
DevicePathToStr (
  IN EFI_DEVICE_PATH_PROTOCOL     *DevPath
  )
{
  EFI_STATUS                       Status;
  CHAR16                           *ToText;
  EFI_DEVICE_PATH_TO_TEXT_PROTOCOL *DevPathToText;

  if (DevPath == NULL) {
    return NULL;
  }

  Status = gBS->LocateProtocol (
                  &gEfiDevicePathToTextProtocolGuid,
                  NULL,
                  (VOID **) &DevPathToText
                  );
  ASSERT_EFI_ERROR (Status);
  ToText = DevPathToText->ConvertDevicePathToText (
                            DevPath,
                            FALSE,
                            TRUE
                            );
  ASSERT (ToText != NULL);
  return ToText;
}

/**
  Check whether there is a instance in BlockIoDevicePath, which contain multi device path
  instances, has the same partition node with HardDriveDevicePath device path

  @param  BlockIoDevicePath      Multi device path instances which need to check
  @param  HardDriveDevicePath    A device path which starts with a hard drive media
                                 device path.

  @retval TRUE                   There is a matched device path instance.
  @retval FALSE                  There is no matched device path instance.

**/
BOOLEAN
DevPathContainsPartion (
  IN  HARDDRIVE_DEVICE_PATH           *ParitionDevPath,
  IN  EFI_DEVICE_PATH_PROTOCOL        *FullDevPath
  )
{
  HARDDRIVE_DEVICE_PATH               *PartitionToCompare;
  EFI_DEVICE_PATH_PROTOCOL            *DevicePath;
  BOOLEAN                              Match;

  DEBUG ((DEBUG_INFO , "Device Path Contains Partition\n"));

  if ((FullDevPath == NULL) || (ParitionDevPath == NULL)) {
    return FALSE;
  }

  //
  // find the partition device path node
  //
  DevicePath = (EFI_DEVICE_PATH_PROTOCOL*)FullDevPath;
  PartitionToCompare = NULL;
  while (!IsDevicePathEnd (DevicePath)) {
    if ((DevicePathType (DevicePath) == MEDIA_DEVICE_PATH) &&
        (DevicePathSubType (DevicePath) == MEDIA_HARDDRIVE_DP)) {

      PartitionToCompare = (HARDDRIVE_DEVICE_PATH *) DevicePath;
      break;
    }
    DevicePath = NextDevicePathNode (DevicePath);
  }

  if (PartitionToCompare == NULL) {
    return FALSE;
  }

  DEBUG_CODE(
      CHAR16                          *PartitionToCompareStr;
      CHAR16                          *PartitionStr;
      PartitionToCompareStr = DevicePathToStr ((EFI_DEVICE_PATH_PROTOCOL*)PartitionToCompare);
      PartitionStr = DevicePathToStr ((EFI_DEVICE_PATH_PROTOCOL*)ParitionDevPath);
      DEBUG ((DEBUG_INFO, "\t\tpartition         : \"%s\"\n\t\tpartitionToCompare: \"%s\"\n", PartitionStr, PartitionToCompareStr));
      FreePool (PartitionStr);
      FreePool (PartitionToCompareStr);
  );

  //
  // Check for the match
  //
  Match = FALSE;

  if ((PartitionToCompare->MBRType == ParitionDevPath->MBRType) &&
      (PartitionToCompare->SignatureType == ParitionDevPath->SignatureType)) {

    switch (PartitionToCompare->SignatureType) {
    case SIGNATURE_TYPE_GUID:
      Match = CompareGuid (
                (EFI_GUID *)PartitionToCompare->Signature,
                (EFI_GUID *)ParitionDevPath->Signature
              );

      DEBUG ((
          DEBUG_INFO, "GUID Signature\n\t\tpartition          %016X%016X\n"
              "\t\tpartitionToCompare: %016X%016X\n",
          (UINT64*) ((VOID*)&ParitionDevPath->Signature[0]),
          (UINT64*) ((VOID*)&ParitionDevPath->Signature[1]),
          (UINT64*) ((VOID*)&PartitionToCompare->Signature[0]),
          (UINT64*) ((VOID*)&PartitionToCompare->Signature[1])
      ));
      break;

    case SIGNATURE_TYPE_MBR:
      Match = (
                (BOOLEAN)(*((UINT32 *)(&(PartitionToCompare->Signature[0]))) ==
                ReadUnaligned32((UINT32 *)(&(ParitionDevPath->Signature[0]))))
              );

      DEBUG ((
          DEBUG_INFO,
          "MBR signature type:\n\tpartition          %08X\n\tpartitionToCompare %08X\n",
          ReadUnaligned32((UINT32 *)(&(ParitionDevPath->Signature[0]))),
          *((UINT32 *)(&(PartitionToCompare->Signature[0])))
      ));
      break;

    default:
      Match = FALSE;
      break;
    }
  }

  if (Match) {
    DEBUG ((DEBUG_INFO, "Partition is contained inside dev path.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "Partition is not contained inside dev path.\n"));
  }

  return Match;
}

/**
  Tries to expand the given partitions device path to start with physical HDD
  device path
  @param[in]       LoadOption          pointer to an Efi Boot Manager boot option
  @param[out]      BootDevicePath      indirect pointer to retrieved device path

  @retval          EFI_SUCCESS         Function found
**/
EFI_STATUS
ExpandPartitionsDevPath (
  IN EFI_BOOT_MANAGER_LOAD_OPTION     *LoadOption,
  OUT EFI_DEVICE_PATH_PROTOCOL       **BootDevicePath
  )
{
  EFI_STATUS                           Status;
  UINTN                                BlockIoHandleCount;
  EFI_HANDLE                          *BlockIoBuffer;
  EFI_DEVICE_PATH_PROTOCOL            *PartitionDevPath;
  EFI_DEVICE_PATH                     *BlockIoDevicePath;
  UINT32                               i;
  DEBUG ((DEBUG_INFO, "Expand partitions device path\n"));

  *BootDevicePath = NULL;
  PartitionDevPath = LoadOption->FilePath;

  DEBUG_CODE (
    CHAR16                            *DevPathStr;
    DevPathStr = DevicePathToStr(PartitionDevPath);
    DEBUG ((DEBUG_INFO, "Partition dev path : %s\n", DevPathStr));
    FreePool (DevPathStr);
  );

  Status = gBS->LocateHandleBuffer (ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &BlockIoHandleCount, &BlockIoBuffer);
  if (EFI_ERROR (Status) || BlockIoHandleCount == 0 || BlockIoBuffer == NULL) {
    return EFI_NOT_FOUND;
  }

  for (i=0; i < BlockIoHandleCount ; i++) {

    Status = gBS->HandleProtocol (BlockIoBuffer[i], &gEfiDevicePathProtocolGuid, (VOID *) &BlockIoDevicePath);
    if (EFI_ERROR (Status) || BlockIoDevicePath == NULL) {
      continue;
    }

    DEBUG_CODE (
      CHAR16                          *DevPathStr;
      DevPathStr = DevicePathToStr(BlockIoDevicePath);
      DEBUG ((DEBUG_INFO, "Checking dev path : %s\n", DevPathStr));
      FreePool (DevPathStr);
    );

    if (DevPathContainsPartion((HARDDRIVE_DEVICE_PATH*) PartitionDevPath, BlockIoDevicePath)) {
      *BootDevicePath = DuplicateDevicePath(BlockIoDevicePath);
      break;
    }
  }

  if (*BootDevicePath == NULL) {
    Status = EFI_NOT_FOUND;
  }
  if (BlockIoBuffer != NULL) {
    FreePool (BlockIoBuffer);
  }
  return Status;
}

/**
  Checks whenever a given load option starts with a partition device path

  @param[in]       LoadOption          Pointer to load option to test

  @retval          TRUE
  @retval          FALSE
**/
BOOLEAN
IsItPartitionsDevicePath(
    IN EFI_BOOT_MANAGER_LOAD_OPTION     *LoadOption
  )
{
  return  DevicePathType (LoadOption->FilePath) == MEDIA_DEVICE_PATH &&
          (DevicePathSubType (LoadOption->FilePath) == MEDIA_HARDDRIVE_DP);
}

/**
  This function will change video resolution and text mode
  for internal shell when internal shell is launched.

  @param   None.

  @retval  EFI_SUCCESS  Mode is changed successfully.
  @retval  Others       Mode failed to changed.
**/
EFI_STATUS
EFIAPI
ChangeModeForInternalShell (
  VOID
  )
{
  EFI_GRAPHICS_OUTPUT_PROTOCOL          *GraphicsOutput;
  EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL       *SimpleTextOut;
  UINTN                                 SizeOfInfo;
  EFI_GRAPHICS_OUTPUT_MODE_INFORMATION  *Info;
  UINT32                                MaxGopMode;
  UINT32                                MaxTextMode;
  UINT32                                ModeNumber;
  UINTN                                 HandleCount;
  EFI_HANDLE                            *HandleBuffer;
  EFI_STATUS                            Status;
  UINTN                                 Index;
  UINTN                                 CurrentColumn;
  UINTN                                 CurrentRow;
  UINT32                                ShellModeColumn;
  UINT32                                ShellModeRow;
  UINT32                                ShellHorizontalResolution;
  UINT32                                ShellVerticalResolution;

  ShellHorizontalResolution = PcdGet32(PcdSetupVideoHorizontalResolution);
  ShellVerticalResolution = PcdGet32(PcdSetupVideoVerticalResolution);
  ShellModeColumn = PcdGet32(PcdSetupConOutColumn);
  ShellModeRow = PcdGet32(PcdSetupConOutRow);

  Status = gBS->HandleProtocol (
                  gST->ConsoleOutHandle,
                  &gEfiGraphicsOutputProtocolGuid,
                  (VOID**)&GraphicsOutput
                  );
  if (EFI_ERROR (Status)) {
    GraphicsOutput = NULL;
  }

  Status = gBS->HandleProtocol (
                  gST->ConsoleOutHandle,
                  &gEfiSimpleTextOutProtocolGuid,
                  (VOID**)&SimpleTextOut
                  );
  if (EFI_ERROR (Status)) {
    SimpleTextOut = NULL;
  }

  if ((GraphicsOutput == NULL) || (SimpleTextOut == NULL)) {
    return EFI_UNSUPPORTED;
  }

  MaxGopMode  = GraphicsOutput->Mode->MaxMode;
  MaxTextMode = SimpleTextOut->Mode->MaxMode;

  //
  // 1. If current video resolution is same with new video resolution,
  //    video resolution need not be changed.
  //    1.1. If current text mode is same with new text mode, text mode need not be change.
  //    1.2. If current text mode is different with new text mode, text mode need be change to new text mode.
  // 2. If current video resolution is different with new video resolution, we need restart whole console drivers.
  //
  for (ModeNumber = 0; ModeNumber < MaxGopMode; ModeNumber++) {
    Status = GraphicsOutput->QueryMode (
                       GraphicsOutput,
                       ModeNumber,
                       &SizeOfInfo,
                       &Info
                       );
    if (!EFI_ERROR (Status)) {
      if ((Info->HorizontalResolution == ShellHorizontalResolution) &&
          (Info->VerticalResolution == ShellVerticalResolution)) {
        if ((GraphicsOutput->Mode->Info->HorizontalResolution == ShellHorizontalResolution) &&
            (GraphicsOutput->Mode->Info->VerticalResolution == ShellVerticalResolution)) {
          //
          // If current video resolution is same with new resolution,
          // then check if current text mode is same with new text mode.
          //
          Status = SimpleTextOut->QueryMode (SimpleTextOut, SimpleTextOut->Mode->Mode, &CurrentColumn, &CurrentRow);
          ASSERT_EFI_ERROR (Status);
          if (CurrentColumn == ShellModeColumn && CurrentRow == ShellModeRow) {
            //
            // Current text mode is same with new text mode, text mode need not be change.
            //
            FreePool (Info);
            return EFI_SUCCESS;
          } else {
            //
            // Current text mode is different with new text mode, text mode need be change to new text mode.
            //
            for (Index = 0; Index < MaxTextMode; Index++) {
              Status = SimpleTextOut->QueryMode (SimpleTextOut, Index, &CurrentColumn, &CurrentRow);
              if (!EFI_ERROR(Status)) {
                if ((CurrentColumn == ShellModeColumn) && (CurrentRow == ShellModeRow)) {
                  //
                  // New text mode is supported, set it.
                  //
                  Status = SimpleTextOut->SetMode (SimpleTextOut, Index);
                  ASSERT_EFI_ERROR (Status);
                  //
                  // Update text mode PCD.
                  //
                  PcdSet32S (PcdConOutColumn, ShellModeColumn);
                  PcdSet32S (PcdConOutRow, ShellModeRow);
                  FreePool (Info);
                  return EFI_SUCCESS;
                }
              }
            }
            if (Index == MaxTextMode) {
              //
              // If new text mode is not supported, return error.
              //
              FreePool (Info);
              return EFI_UNSUPPORTED;
            }
          }
        } else {
          FreePool (Info);
          //
          // If current video resolution is not same with the new one, set new video resolution.
          // In this case, the driver which produces simple text out need be restarted.
          //
          Status = GraphicsOutput->SetMode (GraphicsOutput, ModeNumber);
          if (!EFI_ERROR (Status)) {
            //
            // Set PCD to restart GraphicsConsole and Consplitter to change video resolution
            // and produce new text mode based on new resolution.
            //
            PcdSet32S (PcdVideoHorizontalResolution, ShellHorizontalResolution);
            PcdSet32S (PcdVideoVerticalResolution, ShellVerticalResolution);
            PcdSet32S (PcdConOutColumn, ShellModeColumn);
            PcdSet32S (PcdConOutRow, ShellModeRow);

            Status = gBS->LocateHandleBuffer (
                             ByProtocol,
                             &gEfiSimpleTextOutProtocolGuid,
                             NULL,
                             &HandleCount,
                             &HandleBuffer
                             );
            if (!EFI_ERROR (Status)) {
              for (Index = 0; Index < HandleCount; Index++) {
                gBS->DisconnectController (HandleBuffer[Index], NULL, NULL);
              }
              for (Index = 0; Index < HandleCount; Index++) {
                gBS->ConnectController (HandleBuffer[Index], NULL, NULL, TRUE);
              }
              if (HandleBuffer != NULL) {
                FreePool (HandleBuffer);
              }
              break;
            }
          }
        }
      }
      FreePool (Info);
    }
  }

  if (ModeNumber == MaxGopMode) {
    //
    // If the new resolution is not supported, return error.
    //
    return EFI_UNSUPPORTED;
  }

  return EFI_SUCCESS;
}

/**
  Do the platform specific action before the console is ready
  Possible things that can be done in PlatformBootManagerBeforeConsole:
  > Update console variable
  > Register new Driver#### or Boot####
  > Signal ReadyToLock event
  > Authentication action: 1. connect Auth devices; 2. Identify auto logon user.

**/
VOID
EFIAPI
PlatformBootManagerBeforeConsole (
  VOID
  )
{
  return;
}

/**
  Set the BootState variable by following with PcdBootState.
  
  @param       VOID       

  @retval      VOID         
  
**/
VOID
EFIAPI
PlatformBootManagerAfterConsole (
  VOID
  )
{
  BOOLEAN                       IsFirstBoot; 
  VOID                          *BootState;
  EFI_STATUS                    Status;
  BOOLEAN                       PcdBootState;
  
  //
  // Check BootState variable, NULL means it's the first boot after reflashing
  //
  GetVariable2 (BOOT_STATE_VARIABLE_NAME, &gBootStateGuid, &BootState, NULL);
  if (BootState != NULL) {
    FreePool (BootState);
  }
  
  //
  // Use a DynamicHii type pcd to save the boot status, which is used to
  // control configuration mode, such as FULL/MINIMAL/NO_CHANGES configuration.
  //
  IsFirstBoot = PcdGetBool(PcdBootState);
  DEBUG ((DEBUG_INFO, "IsFirstBoot : %x\n", IsFirstBoot));
  if (IsFirstBoot) {
    PcdBootState = FALSE;
    Status = gRT->SetVariable (
                    BOOT_STATE_VARIABLE_NAME,
                    &gBootStateGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    sizeof (BOOLEAN),
                    &PcdBootState
                    );
    ASSERT_EFI_ERROR(Status);
  }  
    
  return;
}

/**
  This function is called each second during the boot manager waits the timeout.

  @param TimeoutRemain  The remaining timeout.
**/
VOID
EFIAPI
PlatformBootManagerWaitCallback (
  UINT16          TimeoutRemain
  )
{
  return;
}

EFI_STATUS
EFIAPI
AmiTdsDisablePartialKeySupport (
  VOID        
  )
{
  EFI_STATUS                            Status;
  UINTN                                 Index;    
  EFI_HANDLE                            *Handles;
  UINTN                                 HandleCount;
  EFI_USB_IO_PROTOCOL                   *UsbIo = NULL;
  EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL     *TxtInEx;
  EFI_KEY_TOGGLE_STATE                  ToggleState;
  EFI_KEY_DATA                          KeyData;
  EFI_SIO_PROTOCOL                      *KbdEfiSio = NULL;
  EFI_GUID                              gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;

  ToggleState = EFI_TOGGLE_STATE_VALID | EFI_KEY_STATE_EXPOSED; 
  
  gBS->LocateHandleBuffer (
          ByProtocol,
          &gEfiSimpleTextInputExProtocolGuid,
          NULL,
          &HandleCount,
          &Handles
          );

  for (Index = 0; Index < HandleCount; Index++) {
    Status = gBS->HandleProtocol (
                     Handles[Index], 
                     &gEfiUsbIoProtocolGuid, 
                     (VOID**)&UsbIo
                     );  
    if (!EFI_ERROR(Status)) {  
      Status = gBS->HandleProtocol (
                       Handles[Index], 
                       &gEfiSimpleTextInputExProtocolGuid, 
                       (VOID **) &TxtInEx
                       );
      Status = TxtInEx->ReadKeyStrokeEx (TxtInEx,&KeyData);
      
      ToggleState = KeyData.KeyState.KeyToggleState;
      DEBUG ((DEBUG_INFO, "AmiTdsDisablePartialKeySupport:: Current ToggleState == %x\n", ToggleState));
    }
#if defined(TDS_OPT_OUT_PS2KB_SUPPORT) && (TDS_OPT_OUT_PS2KB_SUPPORT == 0)    
    Status = gBS->HandleProtocol (
                     Handles[Index], 
                     &gEfiSioProtocolGuid, 
                     (VOID**)&KbdEfiSio
                     );
    if (!EFI_ERROR(Status)) { 
      Status = gBS->HandleProtocol (
                       Handles[Index], 
                       &gEfiSimpleTextInputExProtocolGuid, 
                       (VOID **) &TxtInEx
                       );
      
      Status = gBS->UninstallProtocolInterface (
                       Handles[Index],
                       &gEfiSimpleTextInputExProtocolGuid,
                       TxtInEx
                       );
      DEBUG ((DEBUG_INFO, "AmiTdsDisablePartialKeySupport:: Uninstall gEfiSimpleTextInputExProtocolGuid from PS2 keyboard handle Status == %r\n", Status));
    }
#endif    
  }

  Status = gRT->SetVariable (
                  L"TdsToggleState",
                  &gTrustedDeviceSupportedVariableGuid,
                  EFI_VARIABLE_BOOTSERVICE_ACCESS,
                  sizeof(ToggleState),
                  &ToggleState
                  );
  ToggleState = ToggleState & ~EFI_KEY_STATE_EXPOSED;
  DEBUG ((DEBUG_INFO, "AmiTdsDisablePartialKeySupport:: Turn off EFI_KEY_STATE_EXPOSED bit,set ToggleState to %x.\n", ToggleState));
  
  for (Index = 0; Index < HandleCount; Index++) {
    Status = gBS->HandleProtocol (Handles[Index], &gEfiSimpleTextInputExProtocolGuid, (VOID **) &TxtInEx);
    if (!EFI_ERROR(Status)) {
      Status = TxtInEx->SetState (TxtInEx,&ToggleState);
    }
  }  
  
  return Status;
}

EFI_STATUS
EFIAPI
AmiTdsRestoreToggleState (
  VOID        
  )
{
  EFI_STATUS                              Status;
  UINTN                                   Index;    
  EFI_HANDLE                              *Handles;
  UINTN                                   HandleCount;
  EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL       *TxtInEx;
  TRUSTED_DEVICE_SETUP_EXTENSION_PROTOCOL *TrustedDeviceSetupExtensionProtocol;
  EFI_KEY_TOGGLE_STATE                    ToggleStateOri;  
  UINTN                                   DataSize;
  UINT32                                  Attribute = 0;  
  EFI_GUID                                gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;  

  Status = gBS->LocateProtocol (
                   &gTrustedDeviceSetupExtensionProtocolGuid, 
                   NULL, 
                   (VOID**)&TrustedDeviceSetupExtensionProtocol
                   );    
  if (Status == EFI_SUCCESS) {
    DataSize = sizeof (ToggleStateOri);
      Status = gRT->GetVariable (
                      L"TdsToggleState",
                      &gTrustedDeviceSupportedVariableGuid,
                      &Attribute,
                      &DataSize,
                      (VOID *)&ToggleStateOri
                      );  
    if (!EFI_ERROR(Status)) {      
      gBS->LocateHandleBuffer (
              ByProtocol,
              &gEfiSimpleTextInputExProtocolGuid,
              NULL,
              &HandleCount,
              &Handles
              );
      for (Index = 0; Index < HandleCount; Index++) {
        Status = gBS->HandleProtocol (Handles[Index], &gEfiSimpleTextInputExProtocolGuid, (VOID **) &TxtInEx);
        DEBUG ((DEBUG_INFO, "AmiTdsRestoreToggleState:: Restore ToggleState to %x.\n", ToggleStateOri));
        Status = TxtInEx->SetState (TxtInEx,&ToggleStateOri);
      }
    }
  }  
  return Status;
}
