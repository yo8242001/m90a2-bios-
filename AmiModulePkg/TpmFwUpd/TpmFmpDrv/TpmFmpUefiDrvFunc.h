//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#ifndef __AMI_TPM_FMP_UEFI_DRIVER_FUNC_H
#define __AMI_TPM_FMP_UEFI_DRIVER_FUNC_H

/*
  Check does the support TPM Vender.

  @retval  EFI_SUCCESS         Supported
  @retval  EFI_NOT_FOUND       Not Found
 * */
EFI_STATUS
EFIAPI
FmpCheckSupportTpmDev(
);

/*
  Get the Extra Lowest Support Version
  For OEM extra porting
 * */
EFI_STATUS
EFIAPI
GetLowestSupportedVersionFromVariable (
    UINT32  *RetLsv
);

/*
  Saves the lowest supported version current of the firmware image in the
  firmware device to a UEFI variable.

  @param   LowestSupportedVersion  The lowest supported version

 * */
VOID
SetLowestSupportedVersionInVariable (
   UINT32  LowestSupportedVersion
);

/*
  Gets the current running version.
  @param   Version         On return this value represents the current running version

  @retval  Status          Status of function { SetVariable() }.
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetVersion(
    UINT32* Version
);

/*
  Returns the Null-terminated Unicode string
  @param   VersionString       The version string retrieved from the currently
                               firmware image was returned in Version.

  @retval  EFI_SUCCESS             Success
  @retval  EFI_INVALID_PARAMETER   VersionString is NULL.
  @retval  EFI_OUT_OF_RESOURCES    There are not enough resources to allocate memory
  @retval  Status                  Status of function { FmpDeviceGetVersion(...) }

 * */
EFI_STATUS
EFIAPI
FmpDeviceGetVersionString (
    CHAR16  **VersionString
);

/*
  Returns values used to fill in the AttributesSupported and AttributesSettings
  fields of the EFI_FIRMWARE_IMAGE_DESCRIPTOR structure
  The following bit values from the Firmware Management Protocol may be combined:
       IMAGE_ATTRIBUTE_IMAGE_UPDATABLE
       IMAGE_ATTRIBUTE_RESET_REQUIRED
       IMAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED
       IMAGE_ATTRIBUTE_IN_USE
       IMAGE_ATTRIBUTE_UEFI_IMAGE
  @param   Supported       Attributes supported by this firmware device.
  @param   Setting         Attributes settings for this firmware device.

  @retval  EFI_SUCCESS     The attributes supported by the firmware device were returned.
  @retval  EFI_INVALID_PARAMETER
                           Input param is NULL
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetAttributes (
    UINT64      *Supported,
    UINT64      *Setting
);

/*
  Used to get the size of the image in bytes.
  @param   Size    Retrieval the Size
  @retval  UINTN   The represents the size of the firmware.
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetSize (
    UINTN  *Size
);

/*
  Get the Last Attempt Version From Variable

  @retval  UINT32      Return last attempt version.
 * */
UINT32
GetLastAttemptVersionFromVariable (
    VOID
);

/*
  Get the Last Attempt Update Status From Variable

  @retval  UINT32      Return last attempt status.
 * */
UINT32
GetLastAttemptStatusFromVariable (
    VOID
);

/*
  Check the Update Image exclusive authentication session.

  @param   Image           The Update Image body
  @param   ImageSize       Size of the Image buffer
  @param   ImageUpdatable  Return Flag for image update.

  @retval  EFI_SUCCESS             The image was successfully checked.
  @retval  EFI_INVALID_PARAMETER   Bad Input Image
 * */
EFI_STATUS
EFIAPI
FmpDeviceCheckImage(
    CONST VOID                  *Image,
    UINTN                       ImageSize,
    UINT32                      *ImageUpdateable
);

/*
  Saves the last attempt version value of the most recent FMP capsule update

  @param   LastAttemptVersion      The last attempt version value.
 * */
VOID
SetLastAttemptVersionInVariable (
    UINT32      LastAttemptVersion
);

/*
  Updates the firmware image of the device.
  @param   Image               Points to the new image.
  @param   ImageSize           Size of the new image in bytes.
  @param   VendorCode          This enables vendor to implement vendor-specific firmware image update policy.
  @param   Progress            A function used by the driver to report the progress of the firmware update.
  @param   CapsuleFwVersion    FMP Payload Header version of the image
  @param   AbortReason         A pointer to a pointer to a null-terminated string providing more
                               details for the aborted operation. The buffer is allocated by this function
                               with AllocatePool(), and it is the caller's responsibility to free it with a
                               call to FreePool().
  @retval  EFI_SUCCESS         The device was successfully updated with the new image.
  @retval  EFI_ABORTED         The operation is aborted.
  @retval  EFI_INVALID_PARAMETER   The Image was NULL.
  @retval  EFI_UNSUPPORTED     The operation is not supported.
 * */
EFI_STATUS
EFIAPI
FmpDeviceSetImage (
    CONST VOID                                      *Image,
    UINTN                                           ImageSize,
    CONST VOID                                      *VendorCode,
    EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS   Progress,
    UINT32                                          CapsuleFwVersion,
    CHAR16                                          **AbortReason
);

/*
  Saves the version current of the firmware image in the firmware device to a
  UEFI variable.

  @param   Version         The version of the firmware image in the firmware device.
 * */
VOID
SetVersionInVariable (
   UINT32  Version
);

/*
  Saves the last attempt status value of the most recent FMP capsule update to a
  UEFI variable.

  @param   LastAttemptStatus   The last attempt status of the most recent FMP capsule update.
 * */
VOID
SetLastAttemptStatusInVariable (
   UINT32  LastAttemptStatus
);

/**
  Function for load UEFI driver from exist Image Buffer

  @param   ImageBuf        Point to the Image buffer
  @param   ImageSize       Indicate the Image buffer size.

  @retval  EFI_SUCCESS
  @retval  others          Status of function { LoadImage(), StartImage() }
 */
EFI_STATUS  LoadUefiFmpDrv(
    UINT8*      ImageBuf,
    UINTN       ImageSize
);

/*
 * Callback function to report the process of the firmware updating.
 *
 * FmpDxe        1% -   5%  for validation
 * FmpDeviceLib  6% -  98%  for flashing/update
 * FmpDxe       99% - 100%  finish
 *
 * @param   Completion      A value between 1 and 100 indicating the current completion progress
 *
 * @retval  EFI_SUCCESS     The progress was updated.
 * @retval  EFI_UNSUPPORTED Updating progress is not supported.
 * */
EFI_STATUS
EFIAPI
FmpDxeProgress (
    UINTN  Completion
);

/**
  The function that process TPM Device Update Process
 
  @param   ImageBuf                Pointer of Setup file browser choose file data buffer
  @param   ImageSize               File data buffer size
  @param   LoadIntBindFmpDrv       The flag, it indicate load the internal FMP UEFI driver.
 
  @retval  EFI_SUCCESS             Function Success.
  @retval  others                  Status of function { SetIfxTpmFwUpdProc(), SetNtcTpmFwUpdProc(), SetStTpmFwUpdProc() }
 */
EFI_STATUS EFIAPI ProcTpmFwUpdProc(
    UINT8*          ImageBuf,
    UINTN           ImageSize,
    BOOLEAN         LoadIntBindFmpDrv
);

/**
  Debug Print Buffer

  @param   unBufSize   Input Buffer Size
  @param   _buf        Input Buffer

 */
VOID PrintBuf(
    UINTN           BufSize,
    CONST UINT8*    Buf
);

#endif


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
