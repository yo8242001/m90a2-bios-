//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
 * @file AmiTxtTpm20CommandLib.c
 * AMI TXT TPM20 Command Library
 */

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include "Tpm20.h"
#include "AmiTxtTpmLib.h"

UINT8   Tpm20StartUpClearCmd[12] = {             \
                0x80, 0x01,                     \
                0x00, 0x00, 0x00, 0x0C,         \
                0x00, 0x00, 0x01, 0x44,         \
                0x00, 0x00                      \
};

UINT8   Tpm20StartUpStateCmd[12] = {             \
                0x80, 0x01,                     \
                0x00, 0x00, 0x00, 0x0C,         \
                0x00, 0x00, 0x01, 0x44,         \
                0x00, 0x01                      \
};

UINT8   Tpm20ShutdownClearCmd[12] = {            \
                0x80, 0x01,                     \
                0x00, 0x00, 0x00, 0x0c,         \
                0x00, 0x00, 0x01, 0x45,         \
                0x00, 0x00                      \
};

UINT8   Tpm20ShutdownStateCmd[12] = {            \
                0x80, 0x01,                     \
                0x00, 0x00, 0x00, 0x0c,         \
                0x00, 0x00, 0x01, 0x45,         \
                0x00, 0x01                      \
};

UINT8   Tpm20ReadPcr0Sha1[20] = {                \
            0x80, 0x01,                         \
            0x00, 0x00, 0x00, 0x14,             \
            0x00, 0x00, 0x01, 0x7e,             \
            0x00, 0x00, 0x00, 0x01,             \
            0x00, 0x04,                         \
            0x03, 0x01, 0x00, 0x00              \
};

UINT8   Tpm20ReadPcr0Sha256[20] = {              \
            0x80, 0x01,                         \
            0x00, 0x00, 0x00, 0x14,             \
            0x00, 0x00, 0x01, 0x7e,             \
            0x00, 0x00, 0x00, 0x01,             \
            0x00, 0x0b,                         \
            0x03, 0x01, 0x00, 0x00              \
};

UINT8   Tpm20ReadPcr0Sha12[26] = {               \
            0x80, 0x01,                         \
            0x00, 0x00, 0x00, 0x1A,             \
            0x00, 0x00, 0x01, 0x7e,             \
            0x00, 0x00, 0x00, 0x02,             \
            0x00, 0x04,                         \
            0x03, 0x01, 0x00, 0x00,             \
            0x00, 0x0b,                         \
            0x03, 0x01, 0x00, 0x00              \
};

UINT8   Tpm20ReadPcr0Sha384[20] = {              \
            0x80, 0x01,                         \
            0x00, 0x00, 0x00, 0x14,             \
            0x00, 0x00, 0x01, 0x7e,             \
            0x00, 0x00, 0x00, 0x01,             \
            0x00, 0x0C,                         \
            0x03, 0x01, 0x00, 0x00              \
};

UINT8   Tpm20ReadPcr0Sha512[20] = {              \
            0x80, 0x01,                         \
            0x00, 0x00, 0x00, 0x14,             \
            0x00, 0x00, 0x01, 0x7e,             \
            0x00, 0x00, 0x00, 0x01,             \
            0x00, 0x0D,                         \
            0x03, 0x01, 0x00, 0x00              \
};

/**
  Send TPM2 read PCR0 command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2ReadPcr0 ()
{
    return TpmExpressCmd (Tpm20ReadPcr0Sha12);
}

/**
  Send TPM2 startup clear command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2StartUpClear ()
{
    return TpmExpressCmd (Tpm20StartUpClearCmd);
}

/**
  Send TPM12 startup State command

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS Tpm2StartUpState ()
{
    return TpmExpressCmd (Tpm20StartUpStateCmd);
}

#pragma pack(1)
typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_NV_AUTH           AuthHandle;
  TPMI_RH_NV_INDEX          NvIndex;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
  UINT16                    Size;
  UINT16                    Offset;
} TPM2_NV_READ_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER       Header;
  UINT32                     AuthSessionSize;
  TPM2B_MAX_BUFFER           Data;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_NV_READ_RESPONSE;
#pragma pack()

/**
  Read TPM2 Nv index wiht PW

  @param   NVIndex              TPM index
  @param   AuthHandle           Auth handle
  @param   *AuthVal             Auth value
  @param   AuthSize             Auth size
  @param   DataSize             TPM index data size
  @param   *DataBuf             TPM index data buffer

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS NVReadWihtPW
(
    UINT32          NVIndex,
    UINT32          AuthHandle,
    UINT8           *AuthVal,
    UINTN           AuthSize,
    UINTN           DataSize,
    UINT8           *DataBuf
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2_NV_READ_COMMAND            Cmd;
    TPM2_NV_READ_RESPONSE           Res;
    UINT32                          CmdSize;
    UINT32                          RespSize;
    UINT8                           *Buffer;
    UINT8                           *authSizeAddr;

    Buffer = (UINT8*)&Cmd;

    Cmd.Header.tag          = SwapBytes16( TPM_ST_SESSIONS );
    Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
    Cmd.Header.commandCode  = SwapBytes32( TPM_CC_NV_Read );
    Buffer                  += sizeof(Cmd.Header);

    Cmd.AuthHandle          = SwapBytes32( AuthHandle );
    Buffer                  += sizeof( Cmd.AuthHandle );

    Cmd.NvIndex             = SwapBytes32( NVIndex );
    Buffer                  += sizeof(Cmd.NvIndex);
    // authorization size
    authSizeAddr            = Buffer;
    *(UINT32*)Buffer        = SwapBytes32( 0x16 );
    Buffer                  += sizeof(UINT32);
    // session handle
    *(UINT32*)Buffer        = SwapBytes32( TPM_RS_PW );
    Buffer                  += sizeof( UINT32 );
    // nonce size field
    *(UINT16*)Buffer        = 0x0000;
    Buffer                  += sizeof(UINT16);
    //session attribute
    *(UINT8*)Buffer          = 0x00;
    Buffer                  += sizeof(UINT8);

    // size field
    *(UINT16*)Buffer        = SwapBytes16( (UINT16)AuthSize );
    Buffer                  += sizeof(UINT16);
    // authorization
    CopyMem( Buffer, AuthVal, AuthSize);
    Buffer                  += AuthSize;

    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)authSizeAddr) - sizeof(UINT32);
    *(UINT32*)authSizeAddr  = SwapBytes32( CmdSize );
    //size
    *(UINT16*)Buffer         = SwapBytes16( (UINT16)DataSize );
    Buffer                  += sizeof(UINT16);
    //offset
    *(UINT16*)Buffer        = SwapBytes16( 0x00 );
    Buffer                  += sizeof(UINT16);

    CmdSize = (UINT32)Buffer-(UINT32)&Cmd;
    Cmd.Header.paramSize = SwapBytes32( CmdSize );

    RespSize = sizeof(Res);
    Status = Tpm2SubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    if( TPM_RC_SUCCESS == Res.Header.responseCode )
    {
        Buffer = (UINT8*)&Res;
        Buffer += sizeof( Res.Header ) + sizeof( Res.AuthSessionSize );
        RespSize = (UINT32) (*(UINT16*)Buffer);  // Actually Size
        Buffer += sizeof(UINT16);
        if( DataSize > RespSize )
            DataSize = (UINTN)RespSize;
        CopyMem( DataBuf, Buffer, DataSize );
    }
    else
    {
        Status = SwapBytes32(Res.Header.responseCode) | EFI_ERROR_BIT;
    }

    return Status;
}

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
)
{
    return NVReadWihtPW ( NVIndex, NVIndex, NULL, 0, DataSize, DataBuf);
}
