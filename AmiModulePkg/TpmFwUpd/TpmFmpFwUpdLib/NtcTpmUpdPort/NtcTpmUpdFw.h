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

/** @file NtcTpmUpdFw.h
    The file of some information is from the Nuvoton TPM Vender release GUID and special command ... etc.
**/

#ifndef _NTC_TPM_UPD_FW_CAPSULE_H_
#define _NTC_TPM_UPD_FW_CAPSULE_H_

typedef UINT16  NFM_OP_TAG;

#define NFM_CODE_TAG        0xA5A5
#define NFM_CODE_VER_1      0x0001

#define NFM_OP_TAG_TPM20_PLATFORM_AUTH          ((NFM_OP_TAG)0x01)
#define NFM_OP_TAG_TPM12_DEF_PP                 ((NFM_OP_TAG)0x02)
#define NFM_OP_TAG_TPM12_TAKE_OWNERSHIP         ((NFM_OP_TAG)0x03)
#define NFM_OP_TAG_TPM20_PERFORM_PROVISIONING   ((NFM_OP_TAG)0x04)

#pragma pack (1)

typedef struct
{
    UINT16      tag;
    UINT16      size;
    UINT8       *data;
} NFM_OP;

typedef struct
{
    UINT16      tag;
    UINT16      version;
    UINT16      numOfOps;
    NFM_OP*     ops;
//    NFM_OP_PLATFORM_AUTH      PlatformAuthOp;
} NFM_CODE;

typedef struct
{
    UINT16      revision;
    UINT8       minor;
    UINT8       major;
} NTCTpmSpecVersion;

#pragma pack ()

// {489E23AB-F146-40d2-931D-90275F151DF1}
#define NTC_FMP_DRIVER_FFS_GUID \
{ 0x489e23ab, 0xf146, 0x40d2, 0x93, 0x1d, 0x90, 0x27, 0x5f, 0x15, 0x1d, 0xf1 }

/**
  The function that implement the Nuvoton TPM Firmware Update process

  @param ImageBuf                          Pointer of Setup file browser choose file data buffer
  @param ImageSize                         File data buffer size
  @param LoadIntBindFmpDrv                 The flag, it indicate load the internal FMP UEFI driver.

  @retval EFI_SUCCESS              Function Success.
  @return not EFI_SUCCUESS         Function fail with different case.
 */
EFI_STATUS
EFIAPI
SetNtcTpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize,
    BOOLEAN     LoadIntBindFmpDrv
);

/**
  Function for Identify the current platform is Nuvoton TPM

  @retval EFI_SUCCESS              Identify the Nuvoton TPM Chip
 */
EFI_STATUS EFIAPI IsNtcChip(
);

/**
  The function get the Tpm Version for ESRT Report

  @param   ShortVersion            Return the current TPM device version for ESRT Table

  @retval  EFI_SUCCESS             Function Success.
  @retval  EFI_DEVICE_ERROR        TPM communication fail.
  @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI GetNtcTpmVersion(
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
