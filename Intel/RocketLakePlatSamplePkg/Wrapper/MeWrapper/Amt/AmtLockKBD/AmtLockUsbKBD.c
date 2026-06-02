//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtLockUsbKBD.c
    AMT Lock USB KeyBoard Functions under the legacy boot.

**/
#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/AmiUsbController.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
//============================================================================
// Type definitions
//======================================================================
//Function Prototypes
//======================================================================
// Global and extern variables
EFI_SMM_SYSTEM_TABLE2   *gSmst2 = NULL;
AMI_USB_SMM_PROTOCOL    *gAmiUsbSmmProtocol = NULL;

/**
    Use UsbRtKbcAccessControl() to lock keyboard.

    @param DispatchHandle
    @param Context
    @param CommBuffer
    @param CommBufferSize

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
AmtLockUsbKbdSmi (
  IN     EFI_HANDLE     DispatchHandle,
  IN     CONST VOID     *Context,
  IN OUT VOID           *CommBuffer,
  IN OUT UINTN          *CommBufferSize
  )
{
    URP_STRUC   UrpStruc;
    API_FUNC    UsbRtKbcAccessControl;

    if (gAmiUsbSmmProtocol == NULL) {
        return EFI_SUCCESS;
    }

    // USBAPI_KbcAccessControl is the 17th API_FUNC in UsbApiTable.
    UrpStruc.ApiData.KbcControlCode = 1;
    UsbRtKbcAccessControl = (API_FUNC)gAmiUsbSmmProtocol->UsbApiTable[17];
    if (UsbRtKbcAccessControl != NULL) 
    {
        UsbRtKbcAccessControl(&UrpStruc);
    }
    return EFI_SUCCESS;
}

/**
    If the BootOption is set with LockKeyboard, register the
    event with gEfiEventLegacyBootGuid.

    @param ImageHandle
    @param SystemTable

    @retval EFI_STATUS

**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
#if AMIUSB_SUPPORT == 1
    EFI_STATUS Status;
    EFI_SMM_BASE2_PROTOCOL          *EfiSmmBase2Protocol = NULL;
    EFI_HANDLE                      SmiHandle = NULL;
    ALERT_STANDARD_FORMAT_PROTOCOL  *AsfProtocol;
    ASF_BOOT_OPTIONS                *AsfBootOptions;

    Status = gBS->LocateProtocol( &gEfiSmmBase2ProtocolGuid, NULL,
                                  (VOID**)&EfiSmmBase2Protocol );
    if( !EFI_ERROR(Status) )
    {
        Status = EfiSmmBase2Protocol->GetSmstLocation(
                 EfiSmmBase2Protocol, &gSmst2 );
        if( EFI_ERROR(Status) ) return Status;
    }

    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }

    if( AsfBootOptions->BootOptionsMaskByte1 & LOCK_KEYBOARD )
    {
#if USB_RUNTIME_DRIVER_IN_SMM
        Status = gSmst2->SmmLocateProtocol(&gAmiUsbSmmProtocolGuid , NULL,
                                            (VOID **)&gAmiUsbSmmProtocol);
        if(!EFI_ERROR(Status))
        {
            Status = gSmst2->SmiHandlerRegister( &AmtLockUsbKbdSmi,
                                                 &gEfiEventLegacyBootGuid,
                                                 &SmiHandle );
        }
#endif
    }
    return Status;
#else
    return EFI_NOT_FOUND;
#endif
}
/**
    This function is the entry point for this DXE driver. It implements
    AMT lock USB keyboard function

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/
EFI_STATUS
EFIAPI
AmtLockUsbKbdEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandlerEx (ImageHandle, SystemTable, InSmmFunction, NULL);
}
