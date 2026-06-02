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

/** @file   Tpm12CommandLib.h
**/

#ifndef _TPM_FWUPD_TPM12_COMMON_LIB__H
#define _TPM_FWUPD_TPM12_COMMON_LIB__H
// ---

#pragma pack (1)

typedef struct _TPM_RESPONSE_HEADER
{
    UINT16 tag;
    UINT32 paramSize;
    UINT32 returnCode;
} TPM_RESPONSE_HEADER;

typedef struct _TPM_CMD_HEADER
{
    UINT16  tag;
    UINT32  paramSize;
    UINT32  ordinal;
} TPM_CMD_HEADER;

typedef struct _TPM_GET_CAPABILITIES_INPUT
{
    UINT16 Tag;
    UINT32 ParamSize;
    UINT32 CommandCode;
    UINT32 caparea;
    UINT32 subCapSize;
    UINT32 subCap;
} TPM_GET_CAPABILITIES_INPUT;

typedef struct _TPM_STARTUP_CMD
{
    UINT16              tag;
    UINT32              paramSize;
    UINT32              ordinal;
    UINT16              startupType;
} TPM_STARTUP_CMD;

typedef struct _TPM12_PCRREAD_CMD
{
  UINT16                tag;
  UINT32                paramSize;
  UINT32                ordinal;
  UINT32                pcrIndex;
} TPM12_PCRREAD_CMD;

typedef struct _TPM12_PCRREAD_RET
{
  UINT16                tag;
  UINT32                paramSize;
  UINT32                returnCode;
  UINT8                 outDigest[20];
} TPM12_PCRREAD_RET;

typedef struct _TPM_SET_CAPABILITY_FWUPGRADE
{
    UINT16              tag;
    UINT32              paramSize;
    UINT32              ordinal;
    UINT32              capArea;
    UINT32              subCapSize;
    UINT32              subCap;
    UINT32              setValueSize;
    UINT32              setValue;
    // ...
} TPM_SET_CAPABILITY_FWUPGRADE;

typedef struct _TPM_PHYSICAL_PRESENCE_CMD
{
    UINT16              tag;
    UINT32              paramSize;
    UINT32              ordinal;
    UINT16              physicalPresence;
} TPM_PHYSICAL_PRESENCE_CMD;

#pragma pack ()


/**
  Function for Execute TPM 1.2/2.0 command protocol

  @param   uCmdSize,           The Input command buffer size
  @param   pInCmdBuf           The Input command buffer
  @param   uResBuf             The out command buffer size
  @param   pOutResBuf          The out command buffer

  @retval  EFI_SUCCESS
  @retval  RETURN_DEVICE_ERROR Did not get any BIOS install TPM communication protocol
  @retval  others              Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
 */
EFI_STATUS EFIAPI TpmTisSubmitCommand(
    UINT32      uCmdSize,
    UINT8*      pInCmdBuf,
    UINT32*     uResBuf,
    UINT8*      pOutResBuf
);

/**
  Function to execute TPM 1.2 PCR Read

  @param   PCRIndex        PCR Index
  @param   Digest          buffer indicate the PCR digest buffer

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm12PCRRead(
    UINT32      PCRIndex,
    UINT8       *Digest
);

/**
  Function to execute TPM 1.2 startup

  @param   StartType       The TPM Command Parameter

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM_Startup(
    UINT16      StartType
);

/**
  Function for Get TPM Owner Status

  @param   TPM_Ownership,      Return the Tpm Owner status

  @retval  EFI_SUCCESS
  @retval  Status of Mix ( MAX_BIT | TPM_ERROR_CODE ).
 */
EFI_STATUS EFIAPI CheckTpmOwnership(
    BOOLEAN    *TPM_Ownership
);

/**
  Function to execute TPM 1.2 Set Physical Presence

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM_SetPhysicalPresence(
    UINT16  PhysicalPresence
);

/**
  Function to execute TPM 1.2 Force Clear

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm_ForceClear();

/**
  Function to execute TPM 1.2 Set Deffered Physical Presence

  @retval  EFI_STATUS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI SetDefferedPP();

/**
  Function to execute TPM 1.2 S3 SaveState
 
  @param   None
 
  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS  EFIAPI Tpm12SaveState();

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
