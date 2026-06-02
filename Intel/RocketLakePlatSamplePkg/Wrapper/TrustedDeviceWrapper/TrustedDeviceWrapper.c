//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985 - 2020, American Megatrends International LLC. *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file TrustedDeviceWrapper.c
    This wrapper code is copied from
    Intel\RockLakePlatSamplePkg\Library\DxePlatformBootManagerLib\BdsPlatform.c.
*/

#include <Base.h>
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <TrustedDeviceSetup.h>
#include <ChassisIntrDetHob.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/DxeAsfLib.h>
#include <Library/PcdLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/AmtWrapperProtocol.h>
#include <Protocol/PciIo.h>
#include <Protocol/AsfProtocol.h>
#include <IndustryStandard/Pci.h>
#include <Token.h>

///
/// This wrapper code is copied from Intel\RockLakePlatSamplePkg\Library\DxePlatformBootManagerLib\BdsPlatform.c.
///

/**
   This function prints the string corresponding to the device's path into the serial output.

   @param Name                        A string to pre-append to the device path being dumped.
   @param DevicePath                  A pointer to the device path structure.
**/
VOID
DumpDevicePath (
  IN CHAR16           *Name,
  IN EFI_DEVICE_PATH  *DevicePath
  )
{
  CHAR16 *Str;

  Str = ConvertDevicePathToText (DevicePath, TRUE, TRUE);
  if (Str != NULL) {
    DEBUG ((DEBUG_INFO, "%s: %s\n", Name, Str));
    FreePool (Str);
  } else {
    DEBUG ((DEBUG_INFO, "%s: NULL\n", Name));
  }
}

/**
  Return whether the device is trusted console.

  @param Device  The device to be tested.

  @retval TRUE   The device can be trusted.
  @retval FALSE  The device cannot be trusted.
**/
BOOLEAN
IsTrustedConsole (
  IN CONSOLE_TYPE              ConsoleType,
  IN EFI_DEVICE_PATH_PROTOCOL  *Device
  )
{
  VOID                      *TrustedConsoleDevicepath;
  EFI_DEVICE_PATH_PROTOCOL  *TempDevicePath;
  EFI_DEVICE_PATH_PROTOCOL  *Instance;
  UINTN                     Size;
  EFI_DEVICE_PATH_PROTOCOL  *ConsoleDevice;
  EFI_STATUS                Status;
  AMT_WRAPPER_PROTOCOL      *AmtWrapper;
  EFI_DEVICE_PATH_PROTOCOL  *SolDevicePath;
  EFI_DEVICE_PATH_PROTOCOL  *SolInstance;

  if (Device == NULL) {
    return FALSE;
  }

  ConsoleDevice = DuplicateDevicePath (Device);

  //
  // Add dummy check to prevent from complaining of Klockwork
  //
  if (ConsoleDevice == NULL) {
    return FALSE;
  }

  Status = gBS->LocateProtocol (&gAmtWrapperProtocolGuid, NULL, (VOID **) &AmtWrapper);
  if (!EFI_ERROR (Status) && AmtWrapper->IsSolEnabled ()) {
    if (AmtWrapper->Get ((VOID **) &SolDevicePath)) {
      SolInstance = GetNextDevicePathInstance (&SolDevicePath, &Size);
      if (CompareMem (ConsoleDevice, SolInstance, GetDevicePathSize (SolInstance)) == 0) {
        //
        // SOL should be considered as Trusted console in/out
        //
        return TRUE;
      }
    }
  }

  TrustedConsoleDevicepath = NULL;

  switch (ConsoleType) {
  case ConIn:
    TrustedConsoleDevicepath = PcdGetPtr (PcdTrustedConsoleInputDevicePath);
    break;
  case ConOut:
    //
    // Check GOP and remove last node
    //
    TempDevicePath = ConsoleDevice;
    while (!IsDevicePathEndType (TempDevicePath)) {
      if (DevicePathType (TempDevicePath) == ACPI_DEVICE_PATH &&
          DevicePathSubType (TempDevicePath) == ACPI_ADR_DP) {
        SetDevicePathEndNode (TempDevicePath);
        break;
      }
      TempDevicePath = NextDevicePathNode (TempDevicePath);
    }

    TrustedConsoleDevicepath = PcdGetPtr (PcdTrustedConsoleOutputDevicePath);
    break;
  default:
    ASSERT(FALSE);
    break;
  }

  TempDevicePath = TrustedConsoleDevicepath;
  do {
    Instance = GetNextDevicePathInstance (&TempDevicePath, &Size);
    if (Instance == NULL) {
      break;
    }

    if (CompareMem (ConsoleDevice, Instance, Size - END_DEVICE_PATH_LENGTH) == 0) {
      FreePool (Instance);
      FreePool (ConsoleDevice);
      return TRUE;
    }

    FreePool (Instance);
  } while (TempDevicePath != NULL);

  FreePool (ConsoleDevice);

  return FALSE;
}

BOOLEAN
IsUsbShortForm (
  IN EFI_DEVICE_PATH_PROTOCOL  *DevicePath
  )
{
  if ((DevicePathType (DevicePath) == MESSAGING_DEVICE_PATH) &&
      ((DevicePathSubType (DevicePath) == MSG_USB_CLASS_DP) ||
       (DevicePathSubType (DevicePath) == MSG_USB_WWID_DP)) ) {
    return TRUE;
  }

  return FALSE;
}

/**
  Connect the USB short form device path.

  @param DevicePath   USB short form device path

  @retval EFI_SUCCESS           Successfully connected the USB device
  @retval EFI_NOT_FOUND         Cannot connect the USB device
  @retval EFI_INVALID_PARAMETER The device path is invalid.
**/
EFI_STATUS
ConnectUsbShortFormDevicePath (
  IN EFI_DEVICE_PATH_PROTOCOL   *DevicePath
  )
{
  EFI_STATUS                            Status;
  EFI_HANDLE                            *Handles;
  UINTN                                 HandleCount;
  UINTN                                 Index;
  EFI_PCI_IO_PROTOCOL                   *PciIo;
  UINT8                                 Class[3];
  BOOLEAN                               AtLeastOneConnected;

  //
  // Check the passed in parameters
  //
  if (DevicePath == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  if (!IsUsbShortForm (DevicePath)) {
    return EFI_INVALID_PARAMETER;
  }

  //
  // Find the usb host controller firstly, then connect with the remaining device path
  //
  AtLeastOneConnected = FALSE;
  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiPciIoProtocolGuid,
                  NULL,
                  &HandleCount,
                  &Handles
                  );

  for (Index = 0; Index < HandleCount; Index++) {
    Status = gBS->HandleProtocol (
                    Handles[Index],
                    &gEfiPciIoProtocolGuid,
                    (VOID **) &PciIo
                    );

    if (!EFI_ERROR (Status)) {
      //
      // Check whether the Pci device is the wanted usb host controller
      //
      Status = PciIo->Pci.Read (PciIo, EfiPciIoWidthUint8, 0x09, 3, &Class);
      if (!EFI_ERROR (Status) &&
          ((PCI_CLASS_SERIAL == Class[2]) && (PCI_CLASS_SERIAL_USB == Class[1]))
         ) {
        Status = gBS->ConnectController (
                        Handles[Index],
                        NULL,
                        DevicePath,
                        FALSE
                        );
        if (!EFI_ERROR(Status)) {
          AtLeastOneConnected = TRUE;
        }
      }
    }
  }

  return AtLeastOneConnected ? EFI_SUCCESS : EFI_NOT_FOUND;
}

/**
  The function connects the trusted consoles and returns whether both,
  a trusted input and output consoles are present.

  @retval TRUE   The device can be trusted.
  @retval FALSE  The device cannot be trusted.

**/
BOOLEAN
ConnectTrustedConsole (
  VOID
  )
{
  BOOLEAN                      TrustedConOutPresent;
  BOOLEAN                      TrustedConInPresent;
  EFI_DEVICE_PATH_PROTOCOL     *Consoles;
  EFI_DEVICE_PATH_PROTOCOL     *TempDevicePath;
  EFI_DEVICE_PATH_PROTOCOL     *Instance;
  EFI_DEVICE_PATH_PROTOCOL     *Next;
  UINTN                        Size;
  UINTN                        Index;
  EFI_HANDLE                   Handle;
  EFI_STATUS                   Status;
  CHAR16                       *ConsoleVar[] = {L"ConIn", L"ConOut"};

  TrustedConOutPresent = FALSE;
  TrustedConInPresent  = FALSE;

  DumpDevicePath (L"TrustedConsoleIn", PcdGetPtr (PcdTrustedConsoleInputDevicePath));
  DumpDevicePath (L"TrustedConsoleOut", PcdGetPtr (PcdTrustedConsoleOutputDevicePath));

  for (Index = 0; Index < sizeof (ConsoleVar) / sizeof (ConsoleVar[0]); Index++) {

    GetEfiGlobalVariable2 (ConsoleVar[Index], (VOID **)&Consoles, NULL);

    TempDevicePath = Consoles;
    do {
      Instance = GetNextDevicePathInstance (&TempDevicePath, &Size);
      if (Instance == NULL) {
        break;
      }
      if (IsTrustedConsole (Index, Instance)) {
        //
        // Flag when either a input or output trusted console is present.
        //
        switch (Index) {
        case ConIn:
          TrustedConInPresent = TRUE;
          DEBUG ((DEBUG_INFO, "[TCG] PP: Trusted input console detected...\n"));
          break;
        case ConOut:
          DEBUG ((DEBUG_INFO, "[TCG] PP: Trusted output console detected...\n"));
          TrustedConOutPresent = TRUE;
          break;
        default:
          break;
        }

        if (IsUsbShortForm (Instance)) {
          ConnectUsbShortFormDevicePath (Instance);
        } else {
          for (Next = Instance; !IsDevicePathEnd (Next); Next = NextDevicePathNode (Next)) {
            if (DevicePathType (Next) == ACPI_DEVICE_PATH && DevicePathSubType (Next) == ACPI_ADR_DP) {
              break;
            } else if (DevicePathType (Next) == HARDWARE_DEVICE_PATH &&
                       DevicePathSubType (Next) == HW_CONTROLLER_DP &&
                       DevicePathType (NextDevicePathNode (Next)) == ACPI_DEVICE_PATH &&
                       DevicePathSubType (NextDevicePathNode (Next)) == ACPI_ADR_DP
                       ) {
              break;
            }
          }
          if (!IsDevicePathEnd (Next)) {
            SetDevicePathEndNode (Next);
            Status = EfiBootManagerConnectDevicePath (Instance, &Handle);
            if (!EFI_ERROR (Status)) {
              gBS->ConnectController (Handle, NULL, NULL, TRUE);
            }
          } else {
            EfiBootManagerConnectDevicePath (Instance, NULL);
          }
        }
      }
      FreePool (Instance);
    } while (TempDevicePath != NULL);

    if (Consoles != NULL) {
      FreePool (Consoles);
    }
  }

  return (TrustedConInPresent && TrustedConOutPresent);
}

VOID
EFIAPI
TrustedDeviceBds (
    VOID
    )
{
  EFI_STATUS                          Status;
  ALERT_STANDARD_FORMAT_PROTOCOL      *AsfProtocol;
  TRUSTED_DEVICE_SETUP_PROTOCOL       *TrustedDeviceSetupProtocol;
  CHASSIS_INTR_DET_HOB                *ChassisIntrDetHob;
  UINT16                              ChassisIntrDetStatus = 0;
  UINT8                               SpecialCommandParamHighByte;
  UINT8                               TrustedDeviceSetupParam = 0;
  BOOLEAN                             TrustedDeviceSupported = FALSE;
  EFI_GUID                            gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;

  Status = gBS->LocateProtocol (&gAlertStandardFormatProtocolGuid, NULL, (VOID **) &AsfProtocol);
  if (EFI_ERROR (Status)) {
     // TDS is executed in Corporate ME only.
     return;
  }

  Status = gBS->LocateProtocol(&gTrustedDeviceSetupMainProtocolGuid, NULL, (VOID **)&TrustedDeviceSetupProtocol);
  DEBUG((DEBUG_INFO, "Locate gTrustedDeviceSetupMainProtocolGuid Status: %r\n", Status));
  if (!EFI_ERROR (Status)) {
    ChassisIntrDetHob = GetFirstGuidHob (&gChassisIntrudeDetHobGuid);
    if (ChassisIntrDetHob != NULL) {
      ChassisIntrDetStatus = ChassisIntrDetHob->Status;
    }
    SpecialCommandParamHighByte  = AsfGetSpecialCmdParamHighByte ();
    TrustedDeviceSetupParam |= ChassisIntrDetStatus;  // BIT0 for Chassis Intrusion Detection Status
    ConnectTrustedConsole();
    //
    // TDS is the child FV in FvAdvanced
    //
    Status = TrustedDeviceSetupProtocol->TrustedDeviceSetupEntry (FV_MAIN_BASE, FV_MAIN_SIZE, SpecialCommandParamHighByte, TrustedDeviceSetupParam);
    DEBUG((DEBUG_INFO, "TrustedDeviceSetup Status: %r\n", Status));
    if ((Status == EFI_SUCCESS) || (Status == EFI_ALREADY_STARTED)) {
        //
        // Updating the PcdSkipOpalPasswordPrompt to TRUE since PBA will take control over OPAL's unlocking process During TDS boot
        //
        TrustedDeviceSupported = TRUE;
        PcdSetBoolS (PcdSkipOpalPasswordPrompt, TRUE);
    }
    Status = gRT->SetVariable(
                    L"TrustedDeviceSupported",
                    &gTrustedDeviceSupportedVariableGuid,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(TrustedDeviceSupported),
                    &TrustedDeviceSupported
                    );
    if (EFI_ERROR(Status)){
      DEBUG ((DEBUG_ERROR, "SetVariable %r with gTrustedDeviceSupportedVariableGuid in TrustedDeviceBds\n", Status));
      ASSERT_EFI_ERROR (Status);
    }
  }
}

VOID
EFIAPI
ReconnectOpalDevice (
    VOID
    )
{
  EFI_STATUS           Status;
  UINTN                Index;
  UINTN                HandleCount;
  EFI_HANDLE           *HandleBuffer;

  if (!(PcdGetBool (PcdSkipOpalPasswordPrompt))) {
    return;
  }

  //
  // Opal password is unlocked in BDS.RunSysPrepApps by Intel_TDS_Extension.efi
  // Need to reconnect Opal device to install gEfiSimpleFileSystemProtocolGuid
  //
  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiStorageSecurityCommandProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
  if (EFI_ERROR(Status)) {
    HandleCount = 0;
  }

  for (Index = 0; Index < HandleCount; Index++) {
    Status = gBS->OpenProtocol (
                    HandleBuffer[Index],
                    &gEfiStorageSecurityCommandProtocolGuid,
                    NULL,
                    NULL,
                    NULL,
                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL);
    if (!EFI_ERROR(Status)) {
      // Indicate this is Opal device.
      gBS->ConnectController (HandleBuffer[Index], NULL, NULL, TRUE);
    }
  }

  if (HandleBuffer) {
    gBS->FreePool (HandleBuffer);
  }
}

VOID
EFIAPI
TrustedDeviceAfterRunSysPrepApps (
    VOID
    )
{
  EFI_STATUS           Status;
  
  DEBUG ((DEBUG_INFO, "TrustedDeviceAfterRunSysPrepApps:: entry.\n"));
  Status = AmiTdsRestoreToggleState();
}
