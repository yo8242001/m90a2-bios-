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

/** @file StTpmUpdFw.h
    The file of some information is from the ST TPM Vender release GUID and special command ... etc.
**/

#ifndef _ST_TPM_UPD_FW_CAPSULE_H_
#define _ST_TPM_UPD_FW_CAPSULE_H_

#pragma pack (1)

#pragma pack ()

// {07EDEF55-24EC-43f3-8E3E-8C0831E21E68}
#define ST_FMP_DRIVER_FFS_GUID \
{ 0x7edef55, 0x24ec, 0x43f3, 0x8e, 0x3e, 0x8c, 0x8, 0x31, 0xe2, 0x1e, 0x68 }


// {3B96ABE6-8F12-4ba9-8982-E7D8F3000C00}
#define ST_FMP_DRIVER2_FFS_GUID \
{ 0x3b96abe6, 0x8f12, 0x4ba9, { 0x89, 0x82, 0xe7, 0xd8, 0xf3, 0x0, 0xc, 0x0 } }

// {6662CF73-47E3-4b6a-85C2-D96BE32B7CB9}
#define ST_FMP_DRIVER3_FFS_GUID \
{ 0x6662cf73, 0x47e3, 0x4b6a, { 0x85, 0xc2, 0xd9, 0x6b, 0xe3, 0x2b, 0x7c, 0xb9 } }

/**
  The function that implement the ST TPM Firmware Update process
  This function that OEM/Customer can add their device FMP update

  @param ImageBuf                          Pointer of Setup file browser choose file data buffer
  @param ImageSize                         File data buffer size
  @param LoadIntBindFmpDrv                 The flag, it indicate load the internal FMP UEFI driver.

  @retval EFI_SUCCESS                      Function Success.
  @retval others                           Status of function { IsStChip(), LocateHandleBuffer(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS
EFIAPI
SetStTpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize,
    BOOLEAN     LoadIntBindFmpDrv
);

/**
  Function for Identify the current platform is ST TPM

  @retval EFI_SUCCESS         Identify the ST TPM Chip
 */
EFI_STATUS EFIAPI IsStChip(
);

/**
  The function get the Tpm Version for ESRT Report

  @param   ShortVersion            Return the current TPM device version for ESRT Table

  @retval  EFI_SUCCESS             Function Success.
  @retval  EFI_DEVICE_ERROR        TPM communication fail.
  @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI GetStTpmVersion(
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
