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

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Guid/SystemResourceTable.h>
#include <Protocol/FirmwareManagement.h>
#include <Token.h>
#include "TpmFmpUefiDrv.h"

EFI_FIRMWARE_IMAGE_DESCRIPTOR   gDesc                   = {0};
BOOLEAN                         gDescriptorPopulated    = FALSE;
BOOLEAN                         gRuntimeVersionSupported = FALSE;
BOOLEAN                         gFmpInstalled           = FALSE;
EFI_GUID                        ImageTypeIdGuid         = TPM_FMP_IMAGE_ID_GUID;
CHAR16                          *gImageIdName           = TPM_FMP_IMAGE_ID_NAME_STRING;
UINT64                          gImageId                = SIGNATURE_64 ('T', 'P', 'M', ' ', 'F', 'M', 'P',' ');
CHAR16                          *gVersionName           = NULL;

BOOLEAN                         gFmpDeviceLocked = FALSE;
EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS   gProgressFunc      = NULL;
BOOLEAN                                         gProgressSupported = FALSE;

/*
 * Returns a pointer to the ImageTypeId GUID value.
 * @return      The ImageTypeId GUID
 * */
EFI_GUID*
GetImageTypeIdGuid (
    VOID
)
{
    return &ImageTypeIdGuid;
}

/*
 * Returns a pointer to the Null-terminated Unicode ImageIdName string.
 * @return  Null-terminated Unicode ImageIdName string.
 * */
CHAR16*
GetImageTypeNameString (
    VOID
)
{
    return gImageIdName;
}

/*
 * Get Lowest supported version.
 * */
UINT32
GetLowestSupportedVersion (
    VOID
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              ReturnLsv;
    UINT32              ExternLsv;

    do
    {
        // Initial for Lowest support version
        ReturnLsv = DEFAULT_LOWESTSUPPORTEDVERSION;

        Status = GetLowestSupportedVersionFromVariable(&ExternLsv);
        if (!EFI_ERROR (Status))
        {
            ReturnLsv = ExternLsv;
        }
    } while (FALSE);

    if (EFI_ERROR (Status))
    {

    }

    return ReturnLsv;
}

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
)
{
    EFI_STATUS Status;

    Status = EFI_UNSUPPORTED;

    if (!gProgressSupported)
    {
        return Status;
    }

    if (gProgressFunc == NULL)
    {
        return Status;
    }

    //
    // Reserve 6% - 98% for the FmpDeviceLib.  Call the real progress function.
    //
    Status = gProgressFunc (((Completion * 92) / 100) + 6);

    if (Status == EFI_UNSUPPORTED)
    {
        gProgressSupported = FALSE;
        gProgressFunc = NULL;
    }

    return Status;
}

/*
 * Populates the EFI_FIRMWARE_IMAGE_DESCRIPTOR structure in the module global
 * variable gDesc.
 *
 * @retval  Status      Status of Function Sets {FmpDeviceGetVersion, FmpDeviceGetVersionString,
 *                          GetLowestSupportedVersion, FmpDeviceGetSize,
 *                          GetLastAttemptVersionFromVariable, GetLastAttemptStatusFromVariable
 *                      };
 * */
EFI_STATUS
PopulateDescriptor (
    VOID
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    DEBUG (( DEBUG_INFO, "[%d]: Enter PopulateDescriptor(...)\n", __LINE__));

    do
    {
        gDesc.ImageIndex = 1;
        CopyGuid (&gDesc.ImageTypeId, GetImageTypeIdGuid());
        gDesc.ImageId = gImageId;
        gDesc.ImageIdName = GetImageTypeNameString();

        Status = FmpDeviceGetVersion (&gDesc.Version);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_INFO, "[%d]: Error FmpDeviceGetVersion(...) - %r\n", __LINE__, Status));
            break;
        }

        if (gVersionName != NULL)
        {
            FreePool (gVersionName);
            gVersionName = NULL;
        }

        Status = FmpDeviceGetVersionString (&gVersionName);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_INFO, "[%d]: Error FmpDeviceGetVersionString(...) - %r\n", __LINE__, Status));
            break;
        }

        gDesc.VersionName = gVersionName;

        gDesc.LowestSupportedImageVersion = GetLowestSupportedVersion();

        Status = FmpDeviceGetAttributes (&gDesc.AttributesSupported, &gDesc.AttributesSetting);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_INFO, "[%d]: Error FmpDeviceGetAttributes(...) - %r\n", __LINE__, Status));
            break;
        }

        // Force set the updatable bits in the attributes;
        gDesc.AttributesSupported |= IMAGE_ATTRIBUTE_IMAGE_UPDATABLE;
        gDesc.AttributesSetting   |= IMAGE_ATTRIBUTE_IMAGE_UPDATABLE;

        //
        // Force set the authentication bits in the attributes;
        //
        gDesc.AttributesSupported |= (IMAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED);
        gDesc.AttributesSetting   |= (IMAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED);

        gDesc.Compatibilities = 0;

        Status = FmpDeviceGetSize (&gDesc.Size);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_INFO, "[%d]: Error FmpDeviceGetSize(...) - %r\n", __LINE__, Status));
            gDesc.Size = 0;
        }

        gDesc.LastAttemptVersion = GetLastAttemptVersionFromVariable ();
        gDesc.LastAttemptStatus  = GetLastAttemptStatusFromVariable ();

        gDescriptorPopulated = TRUE;
    } while (FALSE);

    return Status;
}

/*
 * Returns information about the current firmware image(s) of the device.
 *
 * @param   This                A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   ImageInfoSize       A pointer to the size, in bytes, of the ImageInfo buffer.
 * @param   ImageInfo           A pointer to the buffer in which firmware places the current image(s)
 * @param   DescriptorVersion   A pointer to the location in which firmware returns the version number
 * @param   DescriptorCount     DescriptorVersion count
 * @param   DescriptorSize      A pointer to the location in which firmware returns the size, in bytes.
 * @param   PackageVersion      A version number that represents all the firmware images in the device.
 * @param   PackageVersionName  A pointer to a pointer to a null-terminated string representing, it might be NULL.
 *
 * @retval  EFI_SUCCESS             The device was successfully updated with the new image.
 * @retval  EFI_BUFFER_TOO_SMALL    The ImageInfo buffer was too small. The current buffer size
 * @retval  EFI_INVALID_PARAMETER   Invalid Input parameter
 * @retval  EFI_DEVICE_ERROR        Valid information could not be returned. Possible corrupted image.
 * */
EFI_STATUS
EFIAPI
GetTheImageInfo (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *This,
    UINTN                               *ImageInfoSize,
    EFI_FIRMWARE_IMAGE_DESCRIPTOR       *ImageInfo,
    UINT32                              *DescriptorVersion,
    UINT8                               *DescriptorCount,
    UINTN                               *DescriptorSize,
    UINT32                              *PackageVersion,
    CHAR16                              **PackageVersionName
)
{
    EFI_STATUS Status;

    do
    {
        Status = FmpCheckSupportTpmDev();
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: Did not detected Support TPM Chip.\n", __LINE__));
            Status = EFI_UNSUPPORTED;
            break;
        }

        //
        // Check for valid pointer
        //
        if (ImageInfoSize == NULL)
        {
            DEBUG ((DEBUG_ERROR, "FmpDxe: GetImageInfo() - ImageInfoSize is NULL.\n"));
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        //
        // Check the buffer size
        // NOTE: Check this first so caller can get the necessary memory size it must allocate.
        //
        if (*ImageInfoSize < (sizeof (EFI_FIRMWARE_IMAGE_DESCRIPTOR)))
        {
            *ImageInfoSize = sizeof (EFI_FIRMWARE_IMAGE_DESCRIPTOR);
            DEBUG ((DEBUG_ERROR, "FmpDxe: GetImageInfo() - ImageInfoSize is to small.\n"));
            Status = EFI_BUFFER_TOO_SMALL;
            break;
        }

        //
        // Confirm that buffer isn't null
        //
        if ( (ImageInfo == NULL) || (DescriptorVersion == NULL)
                || (DescriptorCount == NULL) || (DescriptorSize == NULL)
                || (PackageVersion == NULL))
        {
            DEBUG ((DEBUG_ERROR, "FmpDxe: GetImageInfo() - Pointer Parameter is NULL.\n"));
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        //
        // Set the size to whatever we need
        //
        *ImageInfoSize = sizeof (EFI_FIRMWARE_IMAGE_DESCRIPTOR);

        if (!gDescriptorPopulated)
        {
            PopulateDescriptor();
        }

        //
        // Copy the image descriptor
        //
        CopyMem (ImageInfo, &gDesc, sizeof (EFI_FIRMWARE_IMAGE_DESCRIPTOR));

        *DescriptorVersion = EFI_FIRMWARE_IMAGE_DESCRIPTOR_VERSION;
        *DescriptorCount = 1;
        *DescriptorSize = sizeof (EFI_FIRMWARE_IMAGE_DESCRIPTOR);

        //
        // means unsupported
        //
        *PackageVersion = 0xFFFFFFFF;

        //
        // Do not update PackageVersionName since it is not supported in this instance.
        //
    } while (FALSE);

    return Status;
}

/*
 * Retrieves a copy of the current firmware image of the device.
 *
 * @param   This                A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   ImageIndex          A unique number identifying the firmware image(s) within the device.
 * @param   Image               Points to the buffer where the current image is copied to.
 * @param   ImageSize           Point the size of the Image
 *
 * @retval  EFI_SUCCESS         The device was successfully updated with the new image.
 * @retval  EFI_UNSUPPORTED     The operation is not supported.
 * */
EFI_STATUS
EFIAPI
GetTheImage (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *This,
    UINT8                               ImageIndex,
    VOID                                *Image,
    UINTN                               *ImageSize
)
{
    EFI_STATUS    Status;

    // For Hardware TPM device, the function is not supported.

    Status = EFI_UNSUPPORTED;

    return Status;
}

/*
 * Checks if the firmware image is valid for the device.
 *
 * @param   This                    A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   ImageIndex              A unique number identifying the firmware image(s) within the device.
 * @param   Image                   Points to the new image.
 * @param   ImageSize               Size of the new image in bytes.
 * @param   ImageUpdatable          Indicates if the new image is valid for update.
 *
 * @retval  EFI_SUCCESS             The image was successfully checked.
 * @retval  EFI_INVALID_PARAMETER   The Image was NULL.
 * @retval  EFI_ABORTED             The operation is aborted.
 * @retval  EFI_UNSUPPORTED         The operation is not supported.
 * @retval  EFI_SECURITY_VIOLATION  The operation could not be performed due to an authentication failure.
 * @retval  others                  Return Error of Function Set {AuthenticateFmpImage(...)}
 *
 * */
EFI_STATUS
EFIAPI
CheckTheImage (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *This,
    UINT8                               ImageIndex,
    CONST VOID                          *Image,
    UINTN                               ImageSize,
    UINT32                              *ImageUpdatable
)
{
    EFI_STATUS          Status;
    UINTN               RawSize;
    VOID                *FmpPayloadHeader;
    UINTN               FmpPayloadSize;
    UINT32              Version;
    UINT32              FmpHeaderSize;
    UINTN               AllHeaderSize;
    UINTN               PublicKeyDataLength;

    Status              = EFI_SUCCESS;
    RawSize             = 0;
    FmpPayloadHeader    = NULL;
    FmpPayloadSize      = 0;
    Version             = 0;
    FmpHeaderSize       = 0;
    AllHeaderSize       = 0;

    do
    {
        VOID    *PublicKeyData;

        Status = FmpCheckSupportTpmDev();
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: Did not detected Support TPM Chip.\n", __LINE__));
            Status = EFI_UNSUPPORTED;
            break;
        }

        //
        // make sure the descriptor has already been loaded
        //
        if (!gDescriptorPopulated)
        {
            PopulateDescriptor();
        }

        if (ImageUpdatable == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: Error. ImageUpdatable Pointer Parameter is NULL.\n", __LINE__));
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        //
        //Set to valid and then if any tests fail it will update this flag.
        //
        *ImageUpdatable = IMAGE_UPDATABLE_VALID;

        if (Image == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckImage() - Image Pointer Parameter is NULL.\n", __LINE__));
            //
            // not sure if this is needed
            //
            *ImageUpdatable = IMAGE_UPDATABLE_INVALID;
            break;
        }

        PublicKeyData = NULL;
        PublicKeyDataLength = 0;
        Status = AuthenticateFmpImage (
                    (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image,
                    ImageSize,
                    PublicKeyData,
                    PublicKeyDataLength
                    );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckTheImage() - Authentication Failed - %r.\n", __LINE__, Status));
            break;
        }

        //
        // Check to make sure index is 1
        //
        if (ImageIndex != 1)
        {
            DEBUG ((DEBUG_INFO, "[%d]: CheckImage() - Image Index Invalid.\n", __LINE__));
            *ImageUpdatable = IMAGE_UPDATABLE_INVALID_TYPE;
            Status = EFI_SUCCESS;
            break;
        }

        //
        // Check the FmpPayloadHeader
        //
        FmpPayloadHeader = GetFmpHeader ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image, ImageSize, &FmpPayloadSize );
        if (FmpPayloadHeader == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckTheImage() - GetFmpHeader failed.\n"));
            Status = EFI_ABORTED;
            break;
        }

        Status = GetFmpPayloadHeaderVersion (FmpPayloadHeader, FmpPayloadSize, &Version);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "FmpDxe: CheckTheImage() - GetFmpPayloadHeaderVersion failed %r.\n", Status));
            *ImageUpdatable = IMAGE_UPDATABLE_INVALID;
            Status = EFI_SUCCESS;
            break;
        }

        //
        // Check the lowest supported version
        //
        if (Version < gDesc.LowestSupportedImageVersion)
        {
            DEBUG (
                (DEBUG_ERROR,
                "[%d]: CheckTheImage() - Version Lower than lowest supported version. 0x%08X < 0x%08X\n",
                __LINE__, Version, gDesc.LowestSupportedImageVersion)
            );
            *ImageUpdatable = IMAGE_UPDATABLE_INVALID_OLD;
            Status = EFI_SUCCESS;
            break;
        }

        //
        // Get the FmpHeaderSize so we can determine the real payload size
        //
        Status = GetFmpPayloadHeaderSize (FmpPayloadHeader, FmpPayloadSize, &FmpHeaderSize);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckTheImage() - GetFmpPayloadHeaderSize failed %r.\n", __LINE__, Status));
            *ImageUpdatable = IMAGE_UPDATABLE_INVALID;
            Status = EFI_SUCCESS;
            break;
        }

        //
        // Call FmpDevice Lib Check Image on the
        // Raw payload.  So all headers need stripped off
        //
        AllHeaderSize = GetAllHeaderSize ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image, FmpHeaderSize );
        if (AllHeaderSize == 0)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckTheImage() - GetAllHeaderSize failed.\n"));
            Status = EFI_ABORTED;
            break;
        }
        RawSize = ImageSize - AllHeaderSize;

        //
        // FmpDeviceLib CheckImage function to do any specific checks
        //
        Status = FmpDeviceCheckImage ((((UINT8 *)Image) + AllHeaderSize), RawSize, ImageUpdatable);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: CheckTheImage() - FmpDeviceLib CheckImage failed. Status = %r\n", __LINE__, Status));
        }

    } while (FALSE);

    return Status;
}

/*
 * Updates the firmware image of the device.
 *
 * @param   This                A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   ImageIndex          A unique number identifying the firmware image(s) within the device.
 * @param   Image               Points to the new image.
 * @param   ImageSize           Size of the new image in bytes.
 * @param   VendorCode          This enables vendor to implement vendor-specific firmware image update policy.
 * @param   Progress            A function used by the driver to report the progress of the firmware update.
 * @param   AbortReason         A pointer to a pointer to a null-terminated string providing more
 *                              details for the aborted operation. The buffer is allocated by this function
 *                              with AllocatePool(), and it is the caller's responsibility to free it with a
 *                              call to FreePool().
 * @retval  EFI_SUCCESS         The device was successfully updated with the new image.
 * @retval  EFI_ABORTED         The operation is aborted.
 * @retval  EFI_INVALID_PARAMETER   Invalid Input parameter.
 * @retval  EFI_UNSUPPORTED     The operation is not supported.
 * @retval  EFI_SECURITY_VIOLATION  The operation could not be performed due to an authentication failure.
 * */
EFI_STATUS
EFIAPI
SetTheImage (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL        *This,
    UINT8                                   ImageIndex,
    CONST VOID                              *Image,
    UINTN                                   ImageSize,
    CONST VOID                              *VendorCode,
    EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS   Progress,
    CHAR16                                  **AbortReason
)
{
    EFI_STATUS              Status;
    UINT32                  Updateable;
    BOOLEAN                 BooleanValue;
    UINT32                  FmpHeaderSize;
    VOID                    *FmpHeader;
    UINTN                   FmpPayloadSize;
    UINT32                  AllHeaderSize;
    UINT32                  IncommingFwVersion;
    UINT32                  LastAttemptStatus;
    EFI_STATUS              GetAttributesStatus;
    UINT64                  AttributesSupported;
    UINT64                  AttributesSetting;
    UINT32                  Version;
    UINT32                  LowestSupportedVersion;

    Status                  = EFI_SUCCESS;
    Updateable              = 0;
    BooleanValue            = FALSE;
    FmpHeaderSize           = 0;
    FmpHeader               = NULL;
    FmpPayloadSize          = 0;
    AllHeaderSize           = 0;
    IncommingFwVersion      = 0;
    LastAttemptStatus       = LAST_ATTEMPT_STATUS_ERROR_UNSUCCESSFUL;

    do
    {
        Status = FmpCheckSupportTpmDev();
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: Did not detected Support TPM Chip.\n", __LINE__));
            Status = EFI_UNSUPPORTED;
            return Status;
        }

//        SetLastAttemptVersionInVariable (IncommingFwVersion); //set to 0 to clear any previous results.

        //
        // if we have locked the device, then skip the set operation.
        // it should be blocked by hardware too but we can catch here even faster
        //
        if (gFmpDeviceLocked)
        {
            DEBUG ((DEBUG_ERROR, "[%d[]: SetTheImage() - Device is already locked.  Can't update.\n", __LINE__));
            Status = EFI_UNSUPPORTED;
            return Status;
        }

        //
        // Call check image to verify the image
        //
        Status = CheckTheImage (This, ImageIndex, Image, ImageSize, &Updateable);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() - Check The Image failed with %r.\n", __LINE__, Status));
            if (Status == EFI_SECURITY_VIOLATION)
            {
                LastAttemptStatus = LAST_ATTEMPT_STATUS_ERROR_AUTH_ERROR;
            }

            *AbortReason = AllocateCopyPool (
                             sizeof (TPM_FMP_IMAGE_CHECK_FAILED),
                             TPM_FMP_IMAGE_CHECK_FAILED
                             );
            break;
        }

        //
        // No functional error in CheckTheImage.  Attempt to get the Version to
        // support better error reporting.
        //
        FmpHeader = GetFmpHeader ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image, ImageSize, &FmpPayloadSize );
        if (FmpHeader == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() - GetFmpHeader failed.\n", __LINE__));
            Status = EFI_ABORTED;
            break;
        }

        Status = GetFmpPayloadHeaderVersion (FmpHeader, FmpPayloadSize, &IncommingFwVersion);
        if (!EFI_ERROR (Status))
        {
            //
            // Set to actual value
            //
            SetLastAttemptVersionInVariable (IncommingFwVersion);
        }

        if (Updateable != IMAGE_UPDATABLE_VALID)
        {
            DEBUG (
                (DEBUG_ERROR,
                "[%d]: SetTheImage() - Check The Image returned that the Image was not valid for update.  Updatable value = 0x%X.\n",
                __LINE__,
                Updateable)
            );
            Status = EFI_ABORTED;
            break;
        }

        if (Progress == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() - Invalid progress callback\n", __LINE__));
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        gProgressFunc = Progress;
        gProgressSupported = TRUE;

        //
        // Strip off all the headers so the device can process its firmware
        //
        Status = GetFmpPayloadHeaderSize (FmpHeader, FmpPayloadSize, &FmpHeaderSize);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() - GetFmpPayloadHeaderSize failed %r.\n", __LINE__, Status));
            break;
        }

        AllHeaderSize = GetAllHeaderSize ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image, FmpHeaderSize );
        if (AllHeaderSize == 0)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() - GetAllHeaderSize failed.\n", __LINE__));
            Status = EFI_ABORTED;
            break;
        }

        // Indicate for AMI FMP TPM Start Progress, it might will be re-initialize by Inner FMP caller
        // Just for indicate,
        Progress (5);

        //
        //Copy the requested image to the firmware using the FmpDeviceLib
        //
        Status = FmpDeviceSetImage (
                     (((UINT8 *)Image) + AllHeaderSize),
                     ImageSize - AllHeaderSize,
                     VendorCode,
                     FmpDxeProgress,
                     IncommingFwVersion,
                     AbortReason
                 );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: SetTheImage() SetImage from FmpDeviceLib failed. Status =  %r.\n", __LINE__, Status));
            break;
        }

        //
        // Finished the update without error
        // Indicate that control has been returned from FmpDeviceLib
        //
        Progress (99);

        //
        // Update the version stored in variable
        //
        if (!gRuntimeVersionSupported)
        {
            Version = DEFAULT_VERSION;
            GetFmpPayloadHeaderVersion (FmpHeader, FmpPayloadSize, &Version);
            SetVersionInVariable (Version);
        }

        //
        // Update lowest supported variable
        //
        {
            LowestSupportedVersion = DEFAULT_LOWESTSUPPORTEDVERSION;
            GetFmpPayloadHeaderLowestSupportedVersion (FmpHeader, FmpPayloadSize, &LowestSupportedVersion);
            SetLowestSupportedVersionInVariable (LowestSupportedVersion);
        }

        LastAttemptStatus = LAST_ATTEMPT_STATUS_SUCCESS;

        //
        // Set flag so the descriptor is repopulated
        // This is only applied to devices that do not require reset
        //
        GetAttributesStatus = FmpDeviceGetAttributes (&AttributesSupported, &AttributesSetting);
        if (!EFI_ERROR (GetAttributesStatus))
        {
            if (((AttributesSupported & IMAGE_ATTRIBUTE_RESET_REQUIRED) == 0) ||
                    ((AttributesSetting & IMAGE_ATTRIBUTE_RESET_REQUIRED) == 0))
            {
                gDescriptorPopulated = FALSE;
            }
        }

        gProgressFunc = NULL;
        gProgressSupported = FALSE;

        if (Progress != NULL)
        {
            //
            // Set progress to 100 after everything is done including recording Status.
            //
            Progress (100);
        }

    } while (FALSE);

    SetLastAttemptStatusInVariable (LastAttemptStatus);

    return Status;
}

/*
 * Returns information about the firmware package.
 *
 * @param   This                        A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   PackageVersion              A version number that represents all the firmware images in the device.
 * @param   PackageVersionName          A pointer to a pointer to a null-terminated string representing
 *                                      the package version name. The buffer is allocated by this function with
 *                                      AllocatePool(), and it is the caller's responsibility to free it with a
 *                                      call to FreePool().
 * @param   PackageVersionNameMaxLen    The maximum length of package version name
 * @param   AttributesSupported         Package attributes that are supported by this device.
 * @param   AttributesSetting           Package attributes.
 *
 * @param   EFI_SUCCESS                 The package information was successfully returned.
 * @param   EFI_UNSUPPORTED             The operation is not supported.
 * */
EFI_STATUS
EFIAPI
GetPackageInfo (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *This,
    UINT32                              *PackageVersion,
    CHAR16                              **PackageVersionName,
    UINT32                              *PackageVersionNameMaxLen,
    UINT64                              *AttributesSupported,
    UINT64                              *AttributesSetting
)
{
    return EFI_UNSUPPORTED;
}

/*
 * Updates information about the firmware package.
 *
 * @param   This                A pointer to the EFI_FIRMWARE_MANAGEMENT_PROTOCOL instance.
 * @param   Image               Points to the authentication image.
 * @param   ImageSize           Size of the authentication image in bytes.
 * @param   VendorCode          This enables vendor to implement vendor-specific
 * @param   PackageVersion      The new package version.
 * @param   PackageVersionName  A pointer to the new null-terminated Unicode string representing
 *                              the package version name.
 *                              The string length is equal to or less than the value returned in
 *                              PackageVersionNameMaxLen.
 * @retval  EFI_SUCCESS         The device was successfully updated with the new package information.
 * @retval  EFI_UNSUPPORTED     The operation is not supported.
 * */
EFI_STATUS
EFIAPI
SetPackageInfo (
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *This,
    CONST VOID                          *Image,
    UINTN                               ImageSize,
    CONST VOID                          *VendorCode,
    UINT32                              PackageVersion,
    CONST CHAR16                        *PackageVersionName
)
{
    return EFI_UNSUPPORTED;
}


/*
 * Function to install FMP instance.
 *
 * @param   Handle              The device handle to install a FMP instance on.
 *
 * @retval  EFI_SUCCESS         FMP Installed
 * #retval  other               Error installing FMP
 * */
EFI_STATUS
EFIAPI
InstallFmpInstance (
    EFI_HANDLE      Handle
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;

    do
    {
        EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *Fmp;

        UINT32  Attribute = 0;
        UINTN   Size = 0;

        //
        // Only allow a single FMP Protocol instance to be installed
        //
        if (gFmpInstalled)
        {
            Status =  EFI_ALREADY_STARTED;
            break;
        }

        //
        // Allocate FMP Protocol instance
        //
        Fmp = AllocateZeroPool (sizeof (EFI_FIRMWARE_MANAGEMENT_PROTOCOL));
        if (Fmp == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: Failed to allocate memory for FMP Protocol instance.\n", __LINE__));
            Status = EFI_OUT_OF_RESOURCES;
            break;
        }

        //
        // Set up FMP Protocol function pointers
        //
        Fmp->GetImageInfo   = GetTheImageInfo;
        Fmp->GetImage       = GetTheImage;
        Fmp->SetImage       = SetTheImage;
        Fmp->CheckImage     = CheckTheImage;
        Fmp->GetPackageInfo = GetPackageInfo;
        Fmp->SetPackageInfo = SetPackageInfo;

        //
        // Install FMP Protocol and FMP Progress Protocol
        //
        Status = gBS->InstallMultipleProtocolInterfaces (
                      &Handle,
                      &gEfiFirmwareManagementProtocolGuid,
                      Fmp,
                      NULL
                      );
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: FMP Protocol install error. Status = %r.\n", __LINE__, Status));
            FreePool (Fmp);
            break;
        }

        DEBUG ((DEBUG_INFO, "[%d]: FmpDxe, TPM FMP Protocol Installed!\n", __LINE__));
        gFmpInstalled = TRUE;

        // Set the Last Install TPM FMP handle variable for later reference
        Attribute = TPM_FMP_LAST_INST_HANDLE_ATTRIBUTE;
        Size = sizeof(Handle);
        Status = gRT->SetVariable ( TPM_FMP_LAST_INST_HANDLE_NAME, &ImageTypeIdGuid, Attribute, Size, &Handle);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. SetVariable [%S] - %r\n", __LINE__, TPM_FMP_LAST_INST_HANDLE_NAME, Status));
            ASSERT_EFI_ERROR (Status);
            break;
        }

    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        // delete variable of Last Install handle temp variable,
        // The reason is, consider that there might have more than one TPM FMP Install, For TPM ESRT Module
        // it will load the internal TPM FMP, we want is just to record the last FMP install handle.
        // it will be un-install by TPM ESRT module.
        Status = gRT->SetVariable ( TPM_FMP_LAST_INST_HANDLE_NAME, &ImageTypeIdGuid, 0, 0, NULL);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. SetVariable [%S] - %r\n", __LINE__, TPM_FMP_LAST_INST_HANDLE_NAME, Status));
            ASSERT_EFI_ERROR (Status);
        }
    }

    return Status;
}

/**
  Main entry for this driver/library.

  @param[in] ImageHandle  Image handle this driver.
  @param[in] SystemTable  Pointer to SystemTable.

**/
/*
 * Main entry for this driver/library.
 *
 * @param   ImageHandle     Image handle this driver.
 * @param   SystemTable     Pointer to SystemTable.
 *
 * @retval  EFI_SUCCESS     Success
 * @retval  others          fail set of error status.
 * */
EFI_STATUS
EFIAPI
TpmFmpUefiDrvEntryPoint (
    EFI_HANDLE          ImageHandle,
    EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;

    DEBUG (( DEBUG_INFO, "[%d]: Enter TpmFmpUefiDrvEntryPoint(...)\n", __LINE__));

    do
    {
        Status = InstallFmpInstance (ImageHandle);
        if (EFI_ERROR (Status))
        {
            break;
        }
    } while (FALSE);

    return Status;
}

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
