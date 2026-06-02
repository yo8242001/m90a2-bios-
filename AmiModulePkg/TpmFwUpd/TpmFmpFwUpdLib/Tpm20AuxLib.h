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

/**
 * @file Tpm20AuxLib.h
 * Header file
 */

#ifndef __TPM20_AUX_LIB_H__
#define __TPM20_AUX_LIB_H__
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(1)

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_NV_AUTH           authHandle;
  TPMI_RH_NV_INDEX          nvIndex;
  TPMI_SH_POLICY            policySession;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_OPERAND             operandB;
  UINT16                    offset;
  TPM_EO                    operation;
} TPM2_PolicyNV_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER      Header;
  UINT32                    ParameterSize;
  TPMS_AUTH_RESPONSE        AuthSession;
} TPM2_PolicyNV_RESPONSE;

#pragma pack()

/*
 * Set Random Platform Auth
 *
 * @param   PlatformAuth        Platform Auth
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS EFIAPI SetRandomPlatformAuthEx(
    TPM2B_AUTH  *PlatformAuth
);

/*
 * Define Tpm20 NvIndex with Password
 *
 * @param   NVIndex             TPM20 Nv Index
 * @param   NVIdxSize           TPM20 Nv Index Size
 * @param   Attribute           TPM20 Nv Attribute
 * @param   Password            Password
 * @param   PasswordSize        Password Size
 * @param   AuthPolicy          Auth Policy
 * @param   AuthPolicySize      Auth Policy Size
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS EFIAPI DefineTpm2NVWithPWS(
    TPMI_RH_NV_INDEX    NVIndex,
    UINT32              NVIdxSize,
    TPMA_NV             Attribute,
    UINT8*              Password,
    UINTN               PasswordSize,
    UINT8*              AuthPolicy,
    UINTN               AuthPolicySize
);

/*
  Read TPM20 NV data.
  @param   NvIndex             Nv Index.
  @param   AuthVal             Nv Index AuthVal
  @param   AuthSize            Nv Index Auth Val Size
  @param   DataSize            Data Buffer Size
  @param   DataBuf             Output Data Buffer

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS EFIAPI TPM2NVReadWithSession
(
    UINT32                  NVIndex,
    UINT8                   *AuthVal,
    UINTN                   AuthSize,
    UINTN                   DataSize,
    UINT8                   *DataBuf
);

/*
  Write TPM20 NV data.
  @param   NvIndex             Nv Index.
  @param   AuthVal             Nv Index AuthVal
  @param   AuthSize            Nv Index Auth Val Size
  @param   DataSize            Data Buffer Size
  @param   DataBuf             Input Data Buffer

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS EFIAPI TPM2NVWriteWithSession
(
    UINT32                  NVIndex,
    UINT8                   *AuthVal,
    UINTN                   AuthSize,
    UINTN                   DataSize,
    UINT8                   *DataBuf
);

/*
  Tpm20 Get Initial Policy

  @param   OutPolicyHndl       Output Policy Handle

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status

 **/
EFI_STATUS EFIAPI TPM2GetInitialPolicy
(
    TPMI_SH_POLICY      *OutPolicyHndl
);

/**
  Function to Set Primary Policy with specific way

  @param   NVIndex         TPM NV Index
  @param   NvAuthVal       TPM NV Auth Value
  @param   NvAuthSize      TPM NV Auth Value Size
  @param   CommandCode     TPM Policy Command Code
  @param   SecretRef       BIOS Secure Rolling nonce
  @param   SecuretRefSize  SecretRef size
  @param   OutPolicyHdl    Output Policy Handle

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2SetPolicyWithPHAuthNull
(
    UINT32              NVIndex,
    UINT8               *NvAuthVal,
    UINTN               NvAuthSize,
    UINT32              CommandCode,
    UINT8               *SecretRef,
    UINTN               SecretRefSize,
    TPMI_SH_POLICY      *OutPolicyHdl
);

/**
  Function to execute TPM 2.0 Get Policy Handle

  @param   PolicyHdl           See TPM 2.0 Spec structure
  @param   PolicyCommandCode   Policy Command Code

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2SimpleGetPolicyHandleWithPHAuthNull
(
    TPM_CC              PolicyCommandCode,
    TPMI_SH_POLICY      *PolicyHdl
);

/**
  Function to Set Primary Policy with specific way

  @param   NVIndex         TPM NV Index
  @param   NvAuthVal       TPM NV Auth Value
  @param   NvAuthSize      TPM NV Auth Value Size
  @param   CommandCode     TPM Policy Command Code
  @param   SecretRef       BIOS Secure Rolling nonce
  @param   SecuretRefSize  SecretRef size
  @param   OutPolicyHdl    Output Policy Handle

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2GetPolicyWithPHAuthRAND
(
    UINT32              NVIndex,
    UINT8               *NvAuthVal,
    UINTN               NvAuthSize,
    UINT32              CommandCode,
    UINT8               *SecretRef,
    UINTN               SecretRefSize,
    TPMI_SH_POLICY      *OutPolicyHdl
);

/**
 * The function get runtime TPM Fw Update Policy Handle
 *
 * @param PolicyCommandCode         Policy command code
 * @param PolicyHdl                 File data buffer size
 *
 * @retval EFI_SUCCESS              Function Success.
 * @retval others                   Status of function { TPM2GetPolicyWithPHAuthRAND() }
 */
EFI_STATUS EFIAPI GetRtTpmFwUpdPolicyHndl(
    TPM_CC              PolicyCommandCode,
    TPMI_SH_POLICY      *PolicyHdl
);

/*
  The function is for Support CryptLib hmac_sha256_vector (RFC 2104)

  @param   key             Key for HMAC operations
  @param   key_len         Length of the key in bytes
  @param   num_elem        Number of elements in the data vector
  @param   addr            Pointers to the data areas
  @param   len             Lengths of the data blocks
  @param   mac             Buffer for the hash (32 bytes)

 * */
VOID HMAC_SHA2_vector(
    CONST UINT8     *key,
    UINTN           key_len,
    UINTN           num_elem,
    CONST UINT8     *addr[],
    CONST UINTN     *len,
    UINT8           *mac
);

//void sha256_vector(UINTN num_elem, const UINT8 *addr[], const UINTN *len,
//            UINT8 *mac);
VOID SHA2_vector(
    UINTN       num_elem,
    CONST UINT8 *addr[],
    CONST UINTN *len,
    UINT8       *mac
);

UINTN CopyAuthVal32( VOID* Dest, CONST VOID* Src, UINTN _size );

EFI_STATUS CheckHMAC();

#define IFX_TPM_CC_FieldUpgradeStartVendor   0x2000012F

#ifndef CONVERT_TO_WSTRING
#define ___INTERNAL_CONVERT_TO_STRING___(a) #a
#define CONVERT_TO_STRING(a) ___INTERNAL_CONVERT_TO_STRING___(a)
#define ___INTERNAL_CONVERT_TO_WSTRING___(a) L###a
#define CONVERT_TO_WSTRING(a) ___INTERNAL_CONVERT_TO_WSTRING___(a)
#endif

// {F7486A10-0DD3-4927-A37C-D892B3A69EE1}
#define TPM_FWUPD_ONETIME_POLICY_NONCE_GUID \
    { 0xf7486a10, 0xdd3, 0x4927, { 0xa3, 0x7c, 0xd8, 0x92, 0xb3, 0xa6, 0x9e, 0xe1 } }

#define TPM_FWUPD_ONETIME_POLICY_NAME       L"TpmFwUpdRollNonce"

#define TPM_FWUPD_ONTTIME_POLICY_NONCE_SIZE 0x10

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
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
