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

/** @file IfxTpmUpdFw.h
    The file of some information is from the Infineon TPM Vender release GUID and special command ... etc.
**/

#ifndef __IFX_TPM_UPD_FW_INFO_H__
#define __IFX_TPM_UPD_FW_INFO_H__

#define EFI_IFXTPM_FIRMWARE_UPDATE_DESCRIPTOR_TPM20_1_GUID \
    { 0x1b903ec7, 0xb325, 0x4f10, {0xa9, 0xdb, 0x7d, 0xf4, 0x64, 0x5c, 0x0f, 0xe1} }

typedef struct {
    /**
     *  @brief  TPM2.0 authorized policy session handle (only required for TPM2.0 update).
     */
    UINT32      SessionHandle;
} EFI_IFXTPM_FIRMWARE_UPDATE_DESCRIPTOR_TPM20_1;

#define IFX_TPM_CC_FieldUpgradeStartVendor   0x2000012F

// {CDBD2D34-0E33-46a8-A6E8-38AE30899FA1}
#define IFX_FMP_DRIVER_FFS_GUID \
{ 0xcdbd2d34, 0xe33, 0x46a8, 0xa6, 0xe8, 0x38, 0xae, 0x30, 0x89, 0x9f, 0xa1 }

/**
 *  @brief  Supported EFI_FIRMWARE_IMAGE_DESCRIPTOR.ImageTypeId in
 *          EFI_FIRMWARE_MANAGEMENT_PROTOCOL.GetImageInfo function.
 */
#define EFI_IFXTPM_FIRMWARE_TYPE_GUID \
    { 0xb6b0baa6, 0x42bc, 0x4710, {0x91, 0x02, 0x3a, 0x6a, 0xf0, 0xeb, 0x86, 0x54} }

/**
  The function that process the Inifineon TPM Fw Update Process

  @param   ImageBuf                Pointer of Setup file browser choose file data buffer
  @param   ImageSize               File data buffer size
  @param   LoadIntBindFmpDrv       The flag, it indicate load the internal FMP UEFI driver.

  @retval  EFI_SUCCESS             Function Success.
  @retval  others                  Status of function { IsIfxChip(), LocateHandleBuffer(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS
EFIAPI
SetIfxTpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize,
    BOOLEAN     LoadIntBindFmpDrv
);

/**
  Function for Identify the current platform is Infineon TPM

  @retval EFI_SUCCESS          Identify the Infineon TPM Chip
 */
EFI_STATUS EFIAPI IsIfxChip(
);

/**
  The function get the Tpm Version for ESRT Report

  @param   ShortVersion            Return the current TPM device version for ESRT Table

  @retval  EFI_SUCCESS             Function Success.
  @retval  EFI_DEVICE_ERROR        TPM communication fail.
  @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI GetIfxTpmVersion(
    UINT32     *ShortVersion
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
