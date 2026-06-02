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

#ifndef _NTZ_TPM_UPD_FW_CAPSULE_H_
#define _NTZ_TPM_UPD_FW_CAPSULE_H_

#pragma pack (1)

typedef struct _NTZ_FMP_VENDOR_CODE_COMM_HEADER
{
    EFI_GUID    guidType;
    UINT8       Data[1];
} NTZ_FMP_VENDOR_CODE_COMM_HEADER;

typedef struct _NTZ_FMP_VENDOR_CODE_POLICY_HEADER
{
    EFI_GUID    guidType;
    UINT32      PolicyHandle;
} NTZ_FMP_VENDOR_CODE_POLICY_HEADER;

#pragma pack ()

#define NTZ_VENDER_CODE_POLICY_HANDLE_GUID \
    { 0x27bc9064, 0xeded, 0x4820, { 0x85, 0xce, 0x47, 0xba, 0x9b, 0x3e, 0x49, 0x20 } }

// {41E18891-FB01-4da3-A483-5B05CCBB5767}
#define NTZ_FMP_DRIVER_FFS_GUID \
 { 0x41e18891, 0xfb01, 0x4da3, { 0xa4, 0x83, 0x5b, 0x5, 0xcc, 0xbb, 0x57, 0x67 } }


/**
  The function that implement the NationZ TPM Firmware Update process
  This function that OEM/Customer can add their device FMP update

  @param ImageBuf                          Pointer of Setup file browser choose file data buffer
  @param ImageSize                         File data buffer size
  @param LoadIntBindFmpDrv                 The flag, it indicate load the internal FMP UEFI driver.

  @retval EFI_SUCCESS                      Function Success.
  @retval others                           Status of function { IsNtzChip(), LocateHandleBuffer(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS
EFIAPI
SetNtzTpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize,
    BOOLEAN     LoadIntBindFmpDrv
);

/**
  Function for Identify the current platform is NationZ TPM

  @retval EFI_SUCCESS         Identify the NationZ TPM Chip
 */
EFI_STATUS EFIAPI IsNtzChip(
);

/**
  The function get the Tpm Version for ESRT Report

  @param   ShortVersion            Return the current TPM device version for ESRT Table

  @retval  EFI_SUCCESS             Function Success.
  @retval  EFI_DEVICE_ERROR        TPM communication fail.
  @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI GetNtzTpmVersion(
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
