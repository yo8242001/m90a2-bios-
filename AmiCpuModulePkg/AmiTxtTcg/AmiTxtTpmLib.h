//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
 * @file AuxLib.h
 * Auxiliary Library
 */

#ifndef __AMI_TXT_AUX_LIB_H__
#define __AMI_TXT_AUX_LIB_H__

#pragma pack (push)
#pragma pack (1)

typedef struct _TPM_COMM_CMD_HEADER
{
    UINT16          Tag;
    UINT32          ParamSize;
    UINT32          Ordinal;
} TPM_COMM_CMD_HEADER;

typedef struct _TPM_COMM_RET_HEADER
{
    UINT16          Tag;
    UINT32          ParamSize;
    UINT32          RetCode;
} TPM_COMM_RET_HEADER;

#pragma pack (pop)

#ifndef EFI_ERROR_BIT
#define EFI_ERROR_BIT   ((UINTN)1 << (sizeof(UINTN) * 8 - 1))
#endif

/**
  Function for Execute TPM 1.2/2.0 command protocol

  @param   CmdSize             The Input command buffer size
  @param   InCmdBuf            The Input command buffer
  @param   ResBuf              The out command buffer size
  @param   OutResBuf           The out command buffer

  @retval  EFI_SUCCESS
  @retval  RETURN_DEVICE_ERROR Did not get any BIOS install TPM communication protocol
  @retval  others              Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
 */
EFI_STATUS
EFIAPI
Tpm2SubmitCommand (
  IN UINT32             InputParameterBlockSize,
  IN UINT8              *InputParameterBlock,
  IN OUT UINT32         *OutputParameterBlockSize,
  IN UINT8              *OutputParameterBlock
);

/**
  Function for Execute TPM 1.2/2.0 command protocol

  @param   TpmExprCmd           TPM 1.2/2.0 command expression.

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS
EFIAPI
TpmExpressCmd (
    UINT8   *TpmExprCmd
);

/**
   Function for Execute TPM 1.2/2.0 command protocol

   @param   None

   @retval  EFI_SUCCESS         Tpm Present
   @retval  RETURN_DEVICE_ERROR Tpm not present
 */
EFI_STATUS IsTxtTpmPresent (
);

//
//  AMI TXT TPM 1.2 Function Declaration
//

/**
  Read TPM12 Nv index

  @param   TPMIndex             TPM index
  @param   *DataSize            TPM index data size
  @param   *DataBuf             TPM index data buffer

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS ReadTPMNVIdxData(
    UINT32              TPMIndex,
    UINTN               *DataSize,
    UINT8               *DataBuf
);

/**
  Send TPM12 startup clear command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12StartUpClear (
);

/**
  Send TPM12 startup State command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12StartUpState (
);

/**
  Send TPM12 read PCR0 command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12ReadPcr0 ();

//
//  AMI TXT TPM 2.0 Function Declaration
//

/**
  Read TPM2 Nv index

  @param   NVIndex              TPM index
  @param   DataSize             TPM index data size
  @param   *DataBuf             TPM index data buffer

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2NvReadPP(
    UINT32          NVIndex,
    UINTN           DataSize,
    UINT8           *DataBuf
);

/**
  Send TPM2 read PCR0 command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2ReadPcr0 (
);

/**
  Send TPM2 startup clear command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2StartUpClear (
);

/**
  Send TPM12 startup State command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2StartUpState (
);

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
#undef TRACE
#undef DEBUG
    #define DEBUG(Args) SMDbgTrace Args
    #define TRACE(Arguments) SMDbgTrace Arguments
    #undef  ASSERT_EFI_ERROR
    #undef  ASSERT
    #define ASSERT(Condition) if(!(Condition)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: %s\n",__FILE__, __LINE__, #Condition);\
        SMDbgStepBreak("");\
        }
    #define ASSERT_EFI_ERROR(Status) if(EFI_ERROR(Status)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: -%r\n",__FILE__, __LINE__, Status);\
        SMDbgStepBreak("");\
        }
#endif

#endif
