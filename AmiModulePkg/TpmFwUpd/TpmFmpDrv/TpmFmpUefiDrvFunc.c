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
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Protocol/VariableLock.h>
#include <Guid/SystemResourceTable.h>
#include <Protocol/FirmwareManagement.h>
#include <Library/DevicePathLib.h>
#include <Protocol/FirmwareVolume2.h>
#include <Library/PrintLib.h>
#include <Token.h>
#include "TpmFmpUefiDrv.h"

// The follow declaration is for Identify TPM Chip +>
EFI_STATUS EFIAPI IsIfxChip ();
EFI_STATUS EFIAPI IsNtcChip ();
EFI_STATUS EFIAPI IsNtzChip ();
EFI_STATUS EFIAPI IsStChip ();

EFI_STATUS EFIAPI GetIfxTpmVersion(
    UINT32     *ShortVersion
);
EFI_STATUS EFIAPI GetNtcTpmVersion(
    UINT32     *ShortVersion
);
EFI_STATUS EFIAPI GetNtzTpmVersion(
    UINT32     *ShortVersion
);
EFI_STATUS EFIAPI GetStTpmVersion(
    UINT32     *ShortVersion
);
// <+ Declaration is for Identify TPM Chip

EFI_STATUS
EFIAPI
SetIfxTpmFwUpdProc(
    UINT8   *ImageBuf,
    UINTN   ImageSize,
    BOOLEAN LoadIntBindFmpDrv
);

EFI_STATUS
EFIAPI
SetNtcTpmFwUpdProc(
    UINT8   *ImageBuf,
    UINTN   ImageSize,
    BOOLEAN LoadIntBindFmpDrv
);

EFI_STATUS
EFIAPI
SetStTpmFwUpdProc(
    UINT8   *ImageBuf,
    UINTN   ImageSize,
    BOOLEAN LoadIntBindFmpDrv
);

EFI_STATUS
EFIAPI
SetNtzTpmFwUpdProc(
    UINT8   *ImageBuf,
    UINTN   ImageSize,
    BOOLEAN LoadIntBindFmpDrv
);

EFI_STATUS  LoadTrustUefiFmpDrv(
    UINT8*      ImageBuf,
    UINTN       ImageSize
);

/*
 * Global Variable, Record the TPM Device Type
 * */
enum {
    NONE_TPM = 0,
    IFX_TPM,
    NTC_TPM,
    ST_TPM,
    NTZ_TPM
} gTPM_TYPE = NONE_TPM;

/*
 * Global Variable, Record the TPM FMP Report Version
 * */
UINT32      gTpmHwVersion = 0;


/*
 * Check does the support TPM Vender.
 *
 * @retval  EFI_SUCCESS         Supported
 * @retval  EFI_NOT_FOUND       Not Found
 * */
EFI_STATUS
EFIAPI
FmpCheckSupportTpmDev(
)
{
    EFI_STATUS          Status = EFI_NOT_FOUND;
    static BOOLEAN      Initialize = FALSE;

    do
    {
        if (TRUE == Initialize)
        {
            if (NONE_TPM != gTPM_TYPE)
            {
                Status = EFI_SUCCESS;
                break;
            }
        }
        // Check does it Infineon
        if (EFI_SUCCESS == IsIfxChip() )
        {
            Status = EFI_SUCCESS;
            gTPM_TYPE = IFX_TPM;
            break;
        }
        // Check does it Nuvuton
        if (EFI_SUCCESS == IsNtcChip() )
        {
            Status = EFI_SUCCESS;
            gTPM_TYPE = NTC_TPM;
            break;
        }
        // Check does it NationZ
        if (EFI_SUCCESS == IsNtzChip() )
        {
            Status = EFI_SUCCESS;
            gTPM_TYPE = NTZ_TPM;
            break;
        }
        // Check does it ST
        if (EFI_SUCCESS == IsStChip() )
        {
            Status = EFI_SUCCESS;
            gTPM_TYPE = ST_TPM;
            break;
        }
    } while (FALSE);

    Initialize = TRUE;

    return Status;
}

/*
 * Gets the current running version.
 * @param   Version         On return this value represents the current running version
 *
 * @retval  Status          Status of function { SetVariable() }.
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetVersion(
    UINT32* Version
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          IntVersion = DEFAULT_VERSION;


    do
    {
        Size = sizeof(IntVersion);
        Status = gRT->GetVariable ( TPM_FMP_VERSION_NAME, &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &IntVersion);

        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_INFO, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_VERSION_NAME, Status));
            Status = gRT->SetVariable ( TPM_FMP_VERSION_NAME, &ImageTypeIdGuid, 0, 0, NULL);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_VERSION_NAME, Status));
//                break;
            }

            Attribute = TPM_FMP_VERSION_NAME_ATTRIBUTE;
            Size = sizeof(IntVersion);
            IntVersion = DEFAULT_VERSION;
            Status = gRT->SetVariable ( TPM_FMP_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &IntVersion);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error. SetVariable [%S] - %r\n", __LINE__, TPM_FMP_VERSION_NAME, Status));
                break;
            }
        }

#if defined(TPM_FMP_VERSION_FROM_HARDWARE) && TPM_FMP_VERSION_FROM_HARDWARE
        do
        {
            static BOOLEAN          Initialize = FALSE;

            Status = EFI_NOT_FOUND;

            if (TRUE == Initialize)
            {
                Status = EFI_SUCCESS;
                break;
            }
            if (IFX_TPM == gTPM_TYPE)
            {
                Status = GetIfxTpmVersion (&gTpmHwVersion);
                Initialize = TRUE;
                break;
            }

            if (NTC_TPM == gTPM_TYPE)
            {
                Status = GetNtcTpmVersion (&gTpmHwVersion);
                Initialize = TRUE;
                break;
            }

            if (NTZ_TPM == gTPM_TYPE)
            {
                Status = GetNtzTpmVersion (&gTpmHwVersion);
                Initialize = TRUE;
                break;
            }

            if (ST_TPM == gTPM_TYPE)
            {
                Status = GetStTpmVersion (&gTpmHwVersion);
                Initialize = TRUE;
                break;
            }
        } while (FALSE);

        if (!EFI_ERROR (Status))
        {
            IntVersion = gTpmHwVersion;
        }
        else
        {
            gTpmHwVersion = 0;
            DEBUG (( DEBUG_ERROR, "[%d]: Error for Get TPM FMP Version from Tpm Device - %r\n", __LINE__, Status));
            ASSERT_EFI_ERROR (Status);
        }
#endif

        *Version = IntVersion;

    } while (FALSE);

    return Status;
}

/*
 * Returns the Null-terminated Unicode string
 * @param   VersionString       The version string retrieved from the currently
 *                              firmware image was returned in Version.
 *
 * @retval  EFI_SUCCESS             Success
 * @retval  EFI_INVALID_PARAMETER   VersionString is NULL.
 * @retval  EFI_OUT_OF_RESOURCES    There are not enough resources to allocate memory
 * @retval  Status                  Status of function { FmpDeviceGetVersion(...) }
 *
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetVersionString (
    CHAR16  **VersionString
)
{
    UINT32      Version;
    EFI_STATUS  Status;
    UINTN       Tmp;

    do
    {
        UINT8   *Buffer;

        Status = EFI_SUCCESS;

        if (VersionString == NULL)
        {
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        Status = FmpDeviceGetVersion (&Version);
        if (EFI_ERROR (Status))
        {
            break;
        }

        *VersionString = AllocateCopyPool (
                             sizeof (VERSION_STRING_NAME),
                             VERSION_STRING_NAME
                             );
        if (NULL == *VersionString)
        {
            Status = EFI_OUT_OF_RESOURCES;
            break;
        }

        Buffer = (UINT8*)&Version;
        Tmp = UnicodeSPrint (*VersionString,
                            sizeof (VERSION_STRING_NAME),
                            VERSION_STRING_FORMAT,
                            (UINTN)Buffer[0], (UINTN)Buffer[1], (UINTN)Buffer[2], (UINTN)Buffer[3]);
    } while (FALSE);

    return Status;
}

/*
 * Returns values used to fill in the AttributesSupported and AttributesSettings
 * fields of the EFI_FIRMWARE_IMAGE_DESCRIPTOR structure
 * The following bit values from the Firmware Management Protocol may be combined:
 *      IMAGE_ATTRIBUTE_IMAGE_UPDATABLE
 *      IMAGE_ATTRIBUTE_RESET_REQUIRED
 *      IMAGE_ATTRIBUTE_AUTHENTICATION_REQUIRED
 *      IMAGE_ATTRIBUTE_IN_USE
 *      IMAGE_ATTRIBUTE_UEFI_IMAGE
 * @param   Supported       Attributes supported by this firmware device.
 * @param   Setting         Attributes settings for this firmware device.
 *
 * @retval  EFI_SUCCESS     The attributes supported by the firmware device were returned.
 * @retval  EFI_INVALID_PARAMETER
 *                          Input param is NULL
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetAttributes (
    UINT64      *Supported,
    UINT64      *Setting
)
{
    if (Supported == NULL || Setting == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }
    *Supported = (IMAGE_ATTRIBUTE_IMAGE_UPDATABLE | IMAGE_ATTRIBUTE_IN_USE | IMAGE_ATTRIBUTE_RESET_REQUIRED);
    *Setting   = (IMAGE_ATTRIBUTE_IMAGE_UPDATABLE | IMAGE_ATTRIBUTE_IN_USE | IMAGE_ATTRIBUTE_RESET_REQUIRED);
    return EFI_SUCCESS;
}

/*
 * Used to get the size of the image in bytes.
 * @param   Size    Retrieval the Size
 * @retval  UINTN   The represents the size of the firmware.
 * */
EFI_STATUS
EFIAPI
FmpDeviceGetSize (
    UINTN  *Size
)
{
    if (Size == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }
    *Size = sizeof(EFI_FIRMWARE_IMAGE_DESCRIPTOR);
    return EFI_SUCCESS;
}

/*
 * Get the Last Attempt Version From Variable
 *
 * @retval  UINT32      Return last attempt version.
 * */
UINT32
GetLastAttemptVersionFromVariable (
    VOID
)
{
    EFI_STATUS      Status;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          Version = DEFAULT_LOWESTSUPPORTEDVERSION;

    do
    {
        Size = sizeof(Version);
        Status = gRT->GetVariable ( TPM_FMP_LAST_ATTEMPT_VERSION_NAME,
                            &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &Version);

        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_VERSION_NAME, Status));
            Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_VERSION_NAME, &ImageTypeIdGuid, 0, 0, NULL);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_VERSION_NAME, Status));
//                break;
            }

            Attribute = TPM_FMP_LAST_ATTEMPT_VERSION_ATTRIBUTE;
            Size = sizeof(Version);
            Version = DEFAULT_LOWESTSUPPORTEDVERSION;
            Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &Version);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error. Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_VERSION_NAME, Status));
                break;
            }
        }
    } while (FALSE);

    return Version;
}

/*
 * Get the Last Attempt Update Status From Variable
 *
 * @retval  UINT32      Return last attempt status.
 * */
UINT32
GetLastAttemptStatusFromVariable (
    VOID
)
{
    EFI_STATUS      Status;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          Version = DEFAULT_LASTATTEMPT;

    do
    {
        Size = sizeof(Version);
        Status = gRT->GetVariable ( TPM_FMP_LAST_ATTEMPT_STATUS_NAME,
                            &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &Version);

        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
            Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_STATUS_NAME, &ImageTypeIdGuid, 0, 0, NULL);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
//                break;
            }

            Attribute = TPM_FMP_LAST_ATTEMPT_STATUS_ATTRIBUTE;
            Size = sizeof(Version);
            Version = DEFAULT_LASTATTEMPT;
            Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_STATUS_NAME, &ImageTypeIdGuid, Attribute, Size, &Version);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error. Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
                break;
            }
        }
    } while (FALSE);

    return Version;
}

/*
 * Check the Update Image exclusive authentication session.
 *
 * @param   Image           The Update Image body
 * @param   ImageSize       Size of the Image buffer
 * @param   ImageUpdatable  Return Flag for image update.
 *
 * @retval  EFI_SUCCESS             The image was successfully checked.
 * @retval  EFI_INVALID_PARAMETER   Bad Input Image
 * */
EFI_STATUS
EFIAPI
FmpDeviceCheckImage(
    CONST VOID                  *Image,
    UINTN                       ImageSize,
    UINT32                      *ImageUpdateable
)
{
    EFI_STATUS status = EFI_SUCCESS;

    // Current, the Image have already been authentication, skip the image body check.

    if (ImageUpdateable == NULL)
    {
        DEBUG((DEBUG_ERROR, "CheckImage - ImageUpdateable Pointer Parameter is NULL.\n"));
        status = EFI_INVALID_PARAMETER;
        goto cleanup;
    }

    //
    //Set to valid and then if any tests fail it will update this flag.
    //
    *ImageUpdateable = IMAGE_UPDATABLE_VALID;

    if (Image == NULL)
    {
        DEBUG((DEBUG_ERROR, "CheckImage - Image Pointer Parameter is NULL.\n"));
        *ImageUpdateable = IMAGE_UPDATABLE_INVALID; //not sure if this is needed
        return EFI_INVALID_PARAMETER;
    }

cleanup:
    return status;
}// CheckImage()


/*
 * Saves the last attempt version value of the most recent FMP capsule update
 *
 * @param   LastAttemptVersion      The last attempt version value.
 * */
VOID
SetLastAttemptVersionInVariable (
    UINT32      LastAttemptVersion
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          LastVersion;

    do
    {
        // Get and Initialize the Variable
        LastVersion = GetLastAttemptVersionFromVariable ();

        Size = sizeof(LastVersion);
        Status = gRT->GetVariable ( TPM_FMP_LAST_ATTEMPT_VERSION_NAME,
                            &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &LastVersion);
        if( EFI_ERROR(Status) )
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
            break;
        }

        LastVersion = LastAttemptVersion;

        Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &LastVersion);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. Set Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_VERSION_NAME, Status));
            break;
        }

    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        // Do nothing
    }

    return;
}

/*
 * Updates the firmware image of the device.
 * @param   Image               Points to the new image.
 * @param   ImageSize           Size of the new image in bytes.
 * @param   VendorCode          This enables vendor to implement vendor-specific firmware image update policy.
 * @param   Progress            A function used by the driver to report the progress of the firmware update.
 * @param   CapsuleFwVersion    FMP Payload Header version of the image
 * @param   AbortReason         A pointer to a pointer to a null-terminated string providing more
 *                              details for the aborted operation. The buffer is allocated by this function
 *                              with AllocatePool(), and it is the caller's responsibility to free it with a
 *                              call to FreePool().
 * @retval  EFI_SUCCESS         The device was successfully updated with the new image.
 * @retval  EFI_ABORTED         The operation is aborted.
 * @retval  EFI_INVALID_PARAMETER   The Image was NULL.
 * @retval  EFI_UNSUPPORTED     The operation is not supported.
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
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          Updateable = 0;
    FMP_PAYLOAD_IMAGE_DESCRIPTOR_1  *PayloadImgDesc = NULL;
    UINT8                           *FmpUefiDrv = NULL;
    UINTN                           FmpUefiDrvSize = 0;
    UINT8                           *FmpData = NULL;
    UINTN                           FmpDataSize = 0;
    UINTN                           Index = 0;

    do
    {
        Status = FmpDeviceCheckImage(Image, ImageSize, &Updateable);
        if (EFI_ERROR(Status))
        {
            DEBUG((DEBUG_ERROR, "[%d]: SetImage - Check Image failed with %r.\n", __LINE__, Status));
            break;
        }

        if (Updateable != IMAGE_UPDATABLE_VALID)
        {
            DEBUG((DEBUG_ERROR, "[%d]: SetImage - Check Image returned that the Image was not valid for update.  Updatable value = 0x%X.\n", __LINE__, Updateable));
            Status = EFI_ABORTED;
            break;
        }

        if (Progress == NULL)
        {
            DEBUG((DEBUG_ERROR, "[%d]: SetImage - Invalid progress callback\n", __LINE__));
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        // Parsing the FMP Payload
        PayloadImgDesc = (FMP_PAYLOAD_IMAGE_DESCRIPTOR_1*)Image;
        for (Index = 0; Index < PayloadImgDesc->PayLoadItemCount; ++Index)
        {
            if (PAY_LOAD_UEFI_FMP_DRV_ITEM_TYPE == PayloadImgDesc->ItemOffsetList[Index].ItemType)
            {
                FmpUefiDrv = (UINT8*)((UINTN)Image + PayloadImgDesc->ItemOffsetList[Index].ItemOffset);
                FmpUefiDrvSize = (UINTN)PayloadImgDesc->ItemOffsetList[Index].ItemSize;
            }
            else if (PAY_LOAD_UEFI_FMP_BIN_ITEM_TYPE == PayloadImgDesc->ItemOffsetList[Index].ItemType)
            {
                FmpData = (UINT8*)((UINTN)Image + PayloadImgDesc->ItemOffsetList[Index].ItemOffset);
                FmpDataSize = (UINTN)PayloadImgDesc->ItemOffsetList[Index].ItemSize;
            }
        }

        if ((NULL == FmpUefiDrv || 0 == FmpUefiDrvSize)   ||
            (NULL == FmpData || 0 == FmpDataSize) )
        {
            DEBUG((DEBUG_ERROR, "[%d] - Payload analysis Failed\n"));
            *AbortReason = AllocateCopyPool (
                             sizeof (TPM_FMP_PAYLOAD_IMAGE_PARSING_FAILED),
                             TPM_FMP_PAYLOAD_IMAGE_PARSING_FAILED
                             );
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        // Load the Payload of FMP UEFI Driver
        Status = LoadTrustUefiFmpDrv (FmpUefiDrv, FmpUefiDrvSize);
        if (EFI_ERROR (Status))
        {
            DEBUG((DEBUG_ERROR, "[%d] - Load UEFI Fmp Driver Failed - %r\n", __LINE__, Status));
            break;
        }

        // Update for TPM binary
        Status = ProcTpmFwUpdProc( FmpData, FmpDataSize, FALSE );
        if (EFI_ERROR (Status))
        {
            DEBUG((DEBUG_ERROR, "[%d] - Error. SetEsrtTpmFwUpdProc(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    return Status;
}

/*
 * Saves the version current of the firmware image in the firmware device to a
 * UEFI variable.
 *
 * @param   Version         The version of the firmware image in the firmware device.
 * */
VOID
SetVersionInVariable (
   UINT32  Version
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          IntVersion;


    do
    {
        // Initial the Version variable
        Status = FmpDeviceGetVersion(&IntVersion);
        if (EFI_ERROR (Status))
        {
            break;
        }

        Size = sizeof(IntVersion);
        Status = gRT->GetVariable ( TPM_FMP_VERSION_NAME, &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &IntVersion);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_VERSION_NAME, Status));
            break;
        }

        Size = sizeof(Version);
        Status = gRT->SetVariable ( TPM_FMP_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &Version);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_VERSION_NAME, Status));
            break;
        }
    } while (FALSE);

    return;
}

/*
 * Saves the last attempt status value of the most recent FMP capsule update to a
 * UEFI variable.
 *
 * @param   LastAttemptStatus   The last attempt status of the most recent FMP capsule update.
 * */
VOID
SetLastAttemptStatusInVariable (
   UINT32  LastAttemptStatus
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          LastSts;

    do
    {
        // Get and Initialize the Variable
        LastSts = GetLastAttemptStatusFromVariable ();

        Size = sizeof(LastSts);
        Status = gRT->GetVariable ( TPM_FMP_LAST_ATTEMPT_STATUS_NAME,
                            &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &LastSts);
        if( EFI_ERROR(Status) )
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
            break;
        }

        LastSts = LastAttemptStatus;

        Status = gRT->SetVariable ( TPM_FMP_LAST_ATTEMPT_STATUS_NAME, &ImageTypeIdGuid, Attribute, Size, &LastSts);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. Set Variable [%S] - %r\n", __LINE__, TPM_FMP_LAST_ATTEMPT_STATUS_NAME, Status));
            break;
        }

    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        // Do nothing
    }

    return;
}

/*
 * Get the Extra Lowest Support Version
 * For OEM extra porting
 *
 * */
EFI_STATUS
EFIAPI
GetLowestSupportedVersionFromVariable (
    UINT32      *RetLsv
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          IntVersion = DEFAULT_LOWESTSUPPORTEDVERSION;


    do
    {
        Size = sizeof(IntVersion);
        Status = gRT->GetVariable ( TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &IntVersion);

        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, Status));
            Status = gRT->SetVariable ( TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, &ImageTypeIdGuid, 0, 0, NULL);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, Status));
//                break;
            }

            Attribute = TPM_FMP_LOWEST_SUPPORTED_VERSION_ATTRIBUTE;
            Size = sizeof(IntVersion);
            IntVersion = DEFAULT_LOWESTSUPPORTEDVERSION;
            Status = gRT->SetVariable ( TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &IntVersion);
            if (EFI_ERROR (Status))
            {
                DEBUG (( DEBUG_ERROR, "[%d]: Error. Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, Status));
                break;
            }
        }

        *RetLsv = IntVersion;

    } while (FALSE);

    return Status;
}

/*
 * Saves the lowest supported version current of the firmware image in the
 * firmware device to a UEFI variable.
 *
 * @param   LowestSupportedVersion  The lowest supported version
 *
 * */
VOID
SetLowestSupportedVersionInVariable (
   UINT32  LowestSupportedVersion
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          Attribute;
    UINTN           Size;
    UINT32          IntVersion;


    do
    {
        // Initial the Version variable
        Status = GetLowestSupportedVersionFromVariable(&IntVersion);
        if (EFI_ERROR (Status))
        {
            break;
        }

        Size = sizeof(IntVersion);
        Status = gRT->GetVariable ( TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, &ImageTypeIdGuid,
                            &Attribute,
                            &Size,
                            &IntVersion);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Get Variable [%S] - %r\n", __LINE__, TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, Status));
            break;
        }

        Size = sizeof(LowestSupportedVersion);
        Status = gRT->SetVariable ( TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, &ImageTypeIdGuid, Attribute, Size, &LowestSupportedVersion);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error for Delete Variable [%S] - %r\n", __LINE__, TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME, Status));
            break;
        }

    } while (FALSE);

    return;
}

typedef struct {
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH   File;
  EFI_DEVICE_PATH_PROTOCOL            End;
} FV_FILEPATH_DEVICE_PATH;

/**
 * Function for load UEFI driver from exist Image Buffer
 *
 * @param   ImageBuf        Point to the Image buffer
 * @param   ImageSize       Indicate the Image buffer size.
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of function { LoadImage(), StartImage() }
 */
EFI_STATUS  LoadTrustUefiFmpDrv(
    UINT8*      ImageBuf,
    UINTN       ImageSize
)
{
    EFI_STATUS                      Status;
    UINT8                           *FfsFile;
    UINTN                           FfsSize;
    UINTN                           NumHandles;
    EFI_HANDLE                      *HandleBuffer;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    UINTN                           Index1;
    UINT32                          AuthStat;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL        *TempDevicePath;
    FV_FILEPATH_DEVICE_PATH         FvDevicePath;
    EFI_HANDLE                      FmpImageHandle = NULL;
    UINTN                           ExitDataSize = 0;

    DEBUG(( DEBUG_INFO, "[%d]: Load the FFS DRIVER by GUID from ROM\n", __LINE__));

    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiFirmwareVolume2ProtocolGuid,NULL,&NumHandles,&HandleBuffer);
    if (EFI_ERROR(Status)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Can not locate gEfiFVProtocolGuid - %r\n", __LINE__, Status));
        return Status;
    }

    TempDevicePath = NULL;
    do
    {
        for (Index1 = 0; Index1 < NumHandles; ++Index1)
        {
            Status = gBS->HandleProtocol( HandleBuffer[Index1], &gEfiFirmwareVolume2ProtocolGuid, (VOID**)&FwVol);
            if (EFI_ERROR(Status))
            {
                continue;
            }

            FfsFile = NULL;
            Status     = FwVol->ReadSection(
                FwVol,
                &gEfiCallerIdGuid,
                EFI_SECTION_PE32,
                0,
                (VOID**)&FfsFile,
                &FfsSize,
                &AuthStat
                );

            if( !EFI_ERROR(Status))
            {
                DEBUG(( DEBUG_INFO, "[%d]: -- Find Match Ffs Guid --\n", __LINE__));
                gBS->FreePool( FfsFile );
                FfsFile = NULL;
                break;
            }
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: -- Did not find the FFS - %r\n", __LINE__, Status));
            break;
        }

        DevicePath = NULL;
        Status = gBS->HandleProtocol (
                      HandleBuffer[Index1],
                      &gEfiDevicePathProtocolGuid,
                      (VOID**)&DevicePath
                      );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for Locate DevicePath - %r\n", __LINE__, Status));
            break;
        }

        EfiInitializeFwVolDevicepathNode (&FvDevicePath.File, &gEfiCallerIdGuid);
        SetDevicePathEndNode (&FvDevicePath.End);

        TempDevicePath = AppendDevicePath (
                                DevicePath,
                                (EFI_DEVICE_PATH_PROTOCOL *)&FvDevicePath
                                );

        Status = gBS->LoadImage(
                        FALSE,
                        gImageHandle,
                        TempDevicePath,
                        ImageBuf,
                        ImageSize,
                        &FmpImageHandle
                        );

        if( EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for LoadImage(...) - %r\n", __LINE__, Status));
            break;
        }

        Status = gBS->StartImage(
                        FmpImageHandle,
                        &ExitDataSize,
                        NULL
                        );
        if (EFI_ERROR(Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for StartImage(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    if( TempDevicePath != NULL )
    {
        gBS->FreePool( TempDevicePath );
        TempDevicePath = NULL;
    }

    if( NULL != HandleBuffer )
    {
        gBS->FreePool( HandleBuffer );
        HandleBuffer = NULL;
    }

    return Status;
}

/**
 * The function that process TPM Device Update Process
 *
 * @param   ImageBuf                Pointer of Setup file browser choose file data buffer
 * @param   ImageSize               File data buffer size
 * @param   LoadIntBindFmpDrv       The flag, it indicate load the internal FMP UEFI driver.
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function { SetIfxTpmFwUpdProc(), SetNtcTpmFwUpdProc(), SetStTpmFwUpdProc() }
 */
EFI_STATUS EFIAPI ProcTpmFwUpdProc( UINT8* ImageBuf, UINTN ImageSize, BOOLEAN LoadIntBindFmpDrv )
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;

    do
    {
        Status =  SetIfxTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status =  SetNtcTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status =  SetStTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status = SetNtzTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if ( !EFI_ERROR(Status) )
        {
            break;
        }
    } while (FALSE);

    return Status;
}

/**
 * Function for FMP FW update callback progress function
 *
 * @retval  others      Status of function { ShowProgressStatus() }
 */
EFI_STATUS
EFIAPI
ShowUpdateProgressCallBack(
    UINTN   Completion
)
{
    EFI_STATUS      Status;

    Status = FmpDxeProgress( Completion );

    return Status;
}

/**
 * Function for Physical Presence to confirm Yes/No Message
 *
 * @param   Msg         the string point to the msg buffer
 * @param   YesNoSel    if NULL, it means did not retrieval the confirm message
 *                      Output for Yes or No. 0:Yes, 1:No
 *
 * @retval  EFI_SUCCESS
 * @retval  others      Meaning that there will have the error, I will stopping TPM update library procedure.
 *
 */
EFI_STATUS
EFIAPI
ShowSetupMsgBox(
    CHAR16      *Msg,
    UINT8       *YesNoSel
)
{
    // For Silence confirm
    if (NULL != YesNoSel)
    {
        *YesNoSel = 0;
    }

    return EFI_SUCCESS;
}

/**
 * Debug Print Buffer
 *
 * @param   BufSize   Input Buffer Size
 * @param   Buf        Input Buffer
 *
 */
VOID PrintBuf(
    UINTN           BufSize,
    CONST UINT8*    Buf
)
{
    UINTN   Idx;
    for( Idx = 0; Idx<BufSize; ++Idx )
    {
        if( Idx % 0x10 == 0 )
            DEBUG(( DEBUG_INFO, "\n" ));

        DEBUG(( DEBUG_INFO, " %02x", Buf[Idx] ));
    }

    DEBUG(( DEBUG_INFO, "\n" ));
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
