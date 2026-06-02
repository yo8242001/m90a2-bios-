//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
 * @file AmiTxtTpm12CommandLib.c
 * AMI TXT TPM12 Command Library
 */

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include "AmiTxtTpmLib.h"
#include "Tpm12.h"

UINT8   Tpm12StartUpClearCmd[12] = {            \
                0x00, 0xc1,                     \
                0x00, 0x00, 0x00, 0x0c,         \
                0x00, 0x00, 0x00, 0x99,         \
                0x00, 0x01                      \
};

UINT8   Tpm12StartUpStateCmd[12] = {            \
                0x00, 0xc1,                     \
                0x00, 0x00, 0x00, 0x0c,         \
                0x00, 0x00, 0x00, 0x99,         \
                0x00, 0x02                      \
};

UINT8   Tpm12SaveSateCmd[10] = {                   \
                0x00, 0xc1,                     \
                0x00, 0x00, 0x00, 0x0a,         \
                0x00, 0x00, 0x00, 0x98          \
};

UINT8   Tpm12ReadPcr0Cmd[] = {                  \
                0x00, 0xc1,                     \
                0x00, 0x00, 0x00, 0x0e,         \
                0x00, 0x00, 0x00, 0x15,         \
                0x00, 0x00, 0x00, 0x00          \
};

#pragma pack(1)
typedef struct TPM_NV_READ_CMD
{
    TPM_TAG           tag;
    UINT32            paramSize;
    TPM_COMMAND_CODE  ordinal;
    TPM_NV_INDEX      nvIndex;
    UINT32            offset;
    UINT32            dataSize;
} TPM_NV_READ_CMD;

typedef struct TPM_NV_READ_RET
{
    TPM_TAG           tag;
    UINT32            paramSize;
    TPM_RESULT        returnCode;
    UINT32            dataSize;
    UINT8             data[1];
    UINT8             nonceEven[20];
    UINT8             nonceOdd[20];
    BOOLEAN           ContinueAuthSession;
    UINT8             ownerAuth[20];
} TPM_NV_READ_RET;

#pragma pack()

/**
  Send TPM12 startup clear command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12StartUpClear ()
{
    return TpmExpressCmd (Tpm12StartUpClearCmd);
}

/**
  Send TPM12 startup State command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12StartUpState ()
{
    return TpmExpressCmd (Tpm12StartUpStateCmd);
}

/**
  Send TPM12 read PCR0 command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm12ReadPcr0 ()
{
    return TpmExpressCmd (Tpm12ReadPcr0Cmd);
}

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
    UINT8               *DataBuf )
{
    EFI_STATUS          Status;
    TPM_NV_READ_CMD     ReadCmd;
    UINT8               ReadRetBuf[0x400];
    TPM_NV_READ_RET     *ReadRet;
    UINTN               TmpVal = 0;
    UINT32              TpmRecvSize;
    UINT32              TpmSendSize;


    ReadRet             = (TPM_NV_READ_RET*)&ReadRetBuf[0];
    TpmRecvSize         = sizeof (ReadRetBuf);
    TpmSendSize         = sizeof (TPM_NV_READ_CMD);

    ReadCmd.tag         = SwapBytes16 (TPM_TAG_RQU_COMMAND);
    ReadCmd.paramSize   = SwapBytes32 (sizeof(TPM_NV_READ_CMD));
    ReadCmd.ordinal     = SwapBytes32 (TPM_ORD_NV_ReadValue);
    ReadCmd.nvIndex     = SwapBytes32 (TPMIndex);
    ReadCmd.offset      = SwapBytes32 (0x00000000);
    ReadCmd.dataSize    = SwapBytes32 ((UINT32)*DataSize);

    Status = Tpm2SubmitCommand ( TpmSendSize, (UINT8 *)&ReadCmd, &TpmRecvSize, ReadRetBuf);

    if ( EFI_ERROR(Status) || (ReadRet->returnCode != 0) )
    {
        DEBUG((EFI_D_ERROR, "(TPM Error) Status: %r; RetCode: %x.\n", Status, SwapBytes32(ReadRet->returnCode) ));
        Status |= EFI_ERROR_BIT;
        Status |= SwapBytes32(ReadRet->returnCode);
        return Status;
    }

    if( 0 == *DataSize )
        return Status;

    TmpVal = (UINTN)SwapBytes32(ReadRet->dataSize);

    if( *DataSize < TmpVal )
    {
        TmpVal = *DataSize;
    }

    *DataSize = TmpVal;

    CopyMem (DataBuf, &(ReadRet->data[0]), TmpVal);

    return EFI_SUCCESS;
}

