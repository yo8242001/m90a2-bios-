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

/** @file
  TPM 2.0 Common Library for TPM Firmware Update
**/

//#include <EFI.h>
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include "Tpm20.h"
#include "TpmUpdFwUpdInfo.h"
#include "Tpm20CommandLib.h"
#include "Tpm20AuxLib.h"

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
  UINT32                     ParameterSize;
  TPM2B_MAX_BUFFER           Data;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_NV_READ_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_NV_AUTH           AuthHandle;
  TPMI_RH_NV_INDEX          NvIndex;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_MAX_BUFFER          Data;
  UINT16                    Offset;
} TPM2_NV_WRITE_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER       Header;
  UINT32                     ParameterSize;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_NV_WRITE_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_NV_INDEX          NvIndex;
} TPM2_NV_READPUBLIC_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER      Header;
  TPM2B_NV_PUBLIC           NvPublic;
  TPM2B_NAME                NvName;
} TPM2_NV_READPUBLIC_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_PROVISION         AuthHandle;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_AUTH                Auth;
  TPM2B_NV_PUBLIC           NvPublic;
} TPM2_NV_DEFINESPACE_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER       Header;
  UINT32                     AuthSessionSize;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_NV_DEFINESPACE_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_PROVISION         AuthHandle;
  TPMI_RH_NV_INDEX          NvIndex;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
} TPM2_NV_UNDEFINESPACE_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER       Header;
  UINT32                     AuthSessionSize;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_NV_UNDEFINESPACE_RESPONSE;

#pragma pack()

VOID DmpVector( UINTN HashCount, CONST UINT8 *Addr[], UINTN AddrLen[] )
{
    UINTN           unIdx = 0;
    DEBUG ((-1, "DumpHash Vectore:\n"));
    for (unIdx = 0; unIdx < HashCount; ++unIdx )
    {
        DEBUG ((-1, "[%d]:", unIdx));
        PrintBufMixChar (AddrLen[unIdx], Addr[unIdx]);
    }
    return;
}

/*
 * Get the TPM NVIndex List
 *
 * @param   NVList              Output NvList
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS
EFIAPI
Tpm2GetCapabilityNVList(
    TPML_HANDLE   *NVList
)
{
    TPMS_CAPABILITY_DATA    TpmCap;
    TPMI_YES_NO             MoreData;
    UINTN                   Index;
    EFI_STATUS              Status;

    Status = Tpm2GetCapability (
             TPM_CAP_HANDLES ,
             HR_NV_INDEX ,
             MAX_CAP_DATA/sizeof( NVList->handle[0] ),
             &MoreData,
             &TpmCap
             );
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    CopyMem (NVList, &TpmCap.data.handles, sizeof (TPML_HANDLE));

    NVList->count = SwapBytes32 (NVList->count);

    for (Index = 0; Index < NVList->count; Index++)
    {
        NVList->handle[Index] = SwapBytes32 (NVList->handle[Index]);
    }

    return EFI_SUCCESS;
}

/*
 * Read the TPM NVIndex Public space
 *
 * @param   NvIndex             Nv Index
 * @param   NvPublic            Nv Public Space
 * @param   NvName              Nv Name
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS
EFIAPI
Tpm20NvReadPublic (
    TPMI_RH_NV_INDEX        NvIndex,
    TPM2B_NV_PUBLIC         *NvPublic,
    TPM2B_NAME              *NvName
)
{
    EFI_STATUS                      Status;
    TPM2_NV_READPUBLIC_COMMAND      SendBuffer;
    TPM2_NV_READPUBLIC_RESPONSE     RecvBuffer;
    UINT32                          RecvBufferSize;

    do
    {
        UINT32  SendBufferSize;
        UINT16  NvPublicSize;
        UINT16  NvNameSize;
        UINT8   *Buffer;
        TPM_RC  ResponseCode;

        SendBuffer.Header.tag = SwapBytes16(TPM_ST_NO_SESSIONS);
        SendBuffer.Header.commandCode = SwapBytes32(TPM_CC_NV_ReadPublic);

        SendBuffer.NvIndex = SwapBytes32 (NvIndex);

        SendBufferSize = (UINT32) sizeof (SendBuffer);
        SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

        RecvBufferSize = sizeof (RecvBuffer);
        Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer);
        if (EFI_ERROR (Status))
        {
            break;
        }

        ResponseCode = SwapBytes32(RecvBuffer.Header.responseCode);
        if (ResponseCode != TPM_RC_SUCCESS)
        {
            DEBUG ((EFI_D_ERROR, "Tpm20NvReadPublic - responseCode - %x\n", SwapBytes32(RecvBuffer.Header.responseCode)));
            Status = SwapBytes32(RecvBuffer.Header.responseCode) | MAX_BIT;
            break;
        }

        NvPublicSize = SwapBytes16 (RecvBuffer.NvPublic.size);
        Buffer = (UINT8 *)&RecvBuffer;
        Buffer += ( sizeof(TPM2_RESPONSE_HEADER) + sizeof(UINT16) + NvPublicSize );
        NvNameSize = SwapBytes16 ( *(UINT16*)Buffer );

        CopyMem (NvPublic, &RecvBuffer.NvPublic, sizeof(UINT16) + NvPublicSize);
        NvPublic->size              = NvPublicSize;
        NvPublic->nvPublic.nvIndex  = SwapBytes32 (NvPublic->nvPublic.nvIndex);
        NvPublic->nvPublic.nameAlg  = SwapBytes16 (NvPublic->nvPublic.nameAlg);
        *(UINT32*)(&NvPublic->nvPublic.attributes)  = SwapBytes32 (*(UINT32*)(&NvPublic->nvPublic.attributes));
        NvPublic->nvPublic.authPolicy.size          = SwapBytes16 (NvPublic->nvPublic.authPolicy.size);
        Buffer                      = (UINT8 *)&NvPublic->nvPublic.authPolicy;
        Buffer                      += sizeof(UINT16) + NvPublic->nvPublic.authPolicy.size;
        NvPublic->nvPublic.dataSize = SwapBytes16 (*(UINT16*)Buffer);

        Buffer                      = (UINT8*)&RecvBuffer;
        Buffer                      += sizeof(TPM2_RESPONSE_HEADER) + sizeof(UINT16) + NvPublicSize + sizeof(UINT16);
        CopyMem (&NvName->name[0], Buffer, NvNameSize);
        NvName->size                = NvNameSize;
    } while (FALSE);

  return Status;
}

/*
 * Perform TPM20 NV define command.
 * @param   Auth                The authorization data.
 * @param   NvPublic            The public area of the index.
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 * */
EFI_STATUS
EFIAPI
Tpm20NvDefineSpaceWithPhNull (
    TPM2B_AUTH              *Auth,
    TPM2B_NV_PUBLIC         *NvPublic
)
{
    EFI_STATUS                      Status;
    TPM2_NV_DEFINESPACE_COMMAND     SendBuffer;
    TPM2_NV_DEFINESPACE_RESPONSE    RecvBuffer;
    UINT32                          RecvBufferSize;

    do
    {
        UINT32  SendBufferSize;
        UINT16  NvPublicSize;
        UINT8   *Buffer;
        TPM_RC  ResponseCode;

        SendBuffer.Header.tag = SwapBytes16(TPM_ST_SESSIONS);
        SendBuffer.Header.commandCode = SwapBytes32(TPM_CC_NV_DefineSpace);
        SendBuffer.AuthHandle = SwapBytes32 (TPM_RH_PLATFORM);

        Buffer                  = (UINT8 *)&SendBuffer.AuthSession;
        //  SessionHandle
        *(UINT32*)Buffer        = SwapBytes32(TPM_RS_PW);
        Buffer                  += sizeof(UINT32);
        // nonce
        *(UINT16*)Buffer        = SwapBytes16( 0 );
        Buffer                  += sizeof(UINT16);
        // sessionAttributes
        *(UINT8 *)Buffer        = 0x00;
        Buffer                  += sizeof(UINT8);
        // hmac
        *(UINT16*)Buffer        = SwapBytes16( 0 );
        Buffer                  += sizeof(UINT16);
        // AuthSessionSize
        SendBufferSize = (UINT32)((UINTN)Buffer - (UINTN)&SendBuffer.AuthSession);
        SendBuffer.AuthSessionSize  = SwapBytes32( SendBufferSize );

        // Auth
        *(UINT16*)Buffer    = SwapBytes16(Auth->size);
        Buffer              += sizeof(UINT16);
        CopyMem(Buffer, Auth->buffer, Auth->size);
        Buffer              += Auth->size;

        // NvPublic
        NvPublicSize        = NvPublic->size;
        // size
        *(UINT16*)Buffer    = SwapBytes16(NvPublicSize);
        Buffer              += sizeof(UINT16);
        // nvIndex
        *(UINT32*)Buffer    = SwapBytes32 (NvPublic->nvPublic.nvIndex);
        Buffer += sizeof(UINT32);
        // nameAlg
        *(UINT16*)Buffer    = SwapBytes16 (NvPublic->nvPublic.nameAlg);
        Buffer              += sizeof(UINT16);
        // attribute
        *(UINT32*)Buffer    = SwapBytes32 (*(UINT32*)&NvPublic->nvPublic.attributes);
        Buffer              += sizeof(UINT32);
        // authPolicy
        *(UINT16*)Buffer    = SwapBytes16 (NvPublic->nvPublic.authPolicy.size);
        Buffer              += sizeof(UINT16);
        CopyMem (Buffer, NvPublic->nvPublic.authPolicy.buffer, NvPublic->nvPublic.authPolicy.size);
        Buffer              += NvPublic->nvPublic.authPolicy.size;
        // dataSize
        *(UINT16*)Buffer    = SwapBytes16 (NvPublic->nvPublic.dataSize);
        Buffer              += sizeof(UINT16);

        // paramSize
        SendBufferSize              = (UINT32)(Buffer - (UINT8 *)&SendBuffer);
        SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

        RecvBufferSize = sizeof (RecvBuffer);
        Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer);
        if (EFI_ERROR (Status))
        {
            break;
        }

        ResponseCode = SwapBytes32(RecvBuffer.Header.responseCode);
        if (ResponseCode != TPM_RC_SUCCESS)
        {
            DEBUG ((EFI_D_ERROR, "Tpm2NvDefineSpace - responseCode - %x\n", SwapBytes32(RecvBuffer.Header.responseCode)));
            Status = SwapBytes32(RecvBuffer.Header.responseCode) | MAX_BIT;
            break;
        }
    } while (FALSE);

  return Status;
}

/*
 * Perform TPM20 NV Undefine command.
 * @param   Auth                The authorization data.
 * @param   NvPublic            The public area of the index.
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 * */
EFI_STATUS
EFIAPI
Tpm20NvUndefineSpaceWithPhNull (
    TPMI_RH_NV_INDEX        NvIndex
)
{
    EFI_STATUS                          Status;
    TPM2_NV_UNDEFINESPACE_COMMAND       SendBuffer;
    TPM2_NV_UNDEFINESPACE_RESPONSE      RecvBuffer;
    UINT32                              RecvBufferSize;

    do
    {
        UINT32  SendBufferSize;
        UINT8   *Buffer;
        TPM_RC  ResponseCode;

        SendBuffer.Header.tag           = SwapBytes16(TPM_ST_SESSIONS);
        SendBuffer.Header.commandCode   = SwapBytes32(TPM_CC_NV_UndefineSpace);

        SendBuffer.AuthHandle           = SwapBytes32 (TPM_RH_PLATFORM);
        SendBuffer.NvIndex              = SwapBytes32 (NvIndex);

        Buffer                  = (UINT8 *)&SendBuffer.AuthSession;
        //  SessionHandle
        *(UINT32*)Buffer        = SwapBytes32(TPM_RS_PW);
        Buffer                  += sizeof(UINT32);
        // nonce
        *(UINT16*)Buffer        = SwapBytes16( 0 );
        Buffer                  += sizeof(UINT16);
        // sessionAttributes
        *(UINT8 *)Buffer        = 0x00;
        Buffer                  += sizeof(UINT8);
        // hmac
        *(UINT16*)Buffer        = SwapBytes16( 0 );
        Buffer                  += sizeof(UINT16);
        // AuthSessionSize
        SendBufferSize = (UINT32)((UINTN)Buffer - (UINTN)&SendBuffer.AuthSession);
        SendBuffer.AuthSessionSize  = SwapBytes32( SendBufferSize );

        // paramSize
        SendBufferSize              = (UINT32)(Buffer - (UINT8 *)&SendBuffer);
        SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

        RecvBufferSize = sizeof (RecvBuffer);
        Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer);
        if (EFI_ERROR (Status))
        {
            break;
        }

        ResponseCode = SwapBytes32(RecvBuffer.Header.responseCode);
        if (ResponseCode != TPM_RC_SUCCESS)
        {
            DEBUG ((EFI_D_ERROR, "Tpm2NvUndefineSpace - responseCode - %x\n", SwapBytes32(RecvBuffer.Header.responseCode)));
            Status = SwapBytes32(RecvBuffer.Header.responseCode) | MAX_BIT;
            break;
        }
    } while (FALSE);

    return Status;
}

/*
 * Read TPM20 NV data.
 * @param   NvIndex             Nv Index.
 * @param   AuthVal             Nv Index AuthVal
 * @param   AuthSize            Nv Index Auth Val Size
 * @param   DataSize            Data Buffer Size
 * @param   DataBuf             Output Data Buffer
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS EFIAPI TPM2NVReadWithSession
(
    UINT32                  NVIndex,
    UINT8                   *AuthVal,
    UINTN                   AuthSize,
    UINTN                   DataSize,
    UINT8                   *DataBuf
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_AUTH_SESSION            SessionHandle = 0;
    CONST UINT8*                    CpHashAddr[0x10];
    UINTN                           CpHashAddrLen[0x10];
    UINTN                           CpHashCount = 0;
    UINT8                           CpHashDigest[SHA256_DIGEST_SIZE];

    TPM2_NV_READ_COMMAND            Cmd;
    TPM2_NV_READ_RESPONSE           Res;
    UINT32                          RespSize = 0;
    UINT8                           *Buffer = NULL;
    UINT8                           *AuthSizeAddr = NULL;

    CONST UINT8*                    AuthHMACAddr[0x10];
    UINTN                           AuthHMACAddrLen[0x10];
    UINTN                           AuthHMACCount = 0;

    TPM2B_AUTH                      NewAuth;
    CONST UINT8*                    HashVectAddr[1];
    UINTN                           HashVectAddrLen[1];

    TPM2B_NV_PUBLIC                 NvPublic;
    TPM2B_NAME                      NvName;

    SetMem(&NvPublic, sizeof(NvPublic), 0);
    SetMem(&NvName, sizeof(NvName), 0);

    // Reset all command buffer 0
    SetMem(&Cmd, sizeof(Cmd), 0);

    do
    {
        UINT8   *AuthBuffer;
        UINT32  CmdSize = 0;

    //    DEBUG(( DEBUG_INFO, "[%d]: Tpm20NvReadPublic(...)\n", __LINE__ ));
        Status = Tpm20NvReadPublic( NVIndex, &NvPublic, &NvName );
        if (EFI_ERROR(Status))
        {
            break;
        }

    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2StartAuthSession( TPM_SE_HMAC, ...)\n", __LINE__ ));
        // Use for get nonce size
        NonceCaller.size = SHA256_DIGEST_SIZE;
        Status = Tpm2StartAuthSession(
            TPM_SE_HMAC,
            &NonceCaller,
            &SessionHandle,
            &NonceTPM
        );
        if (EFI_ERROR(Status))
        {
            break;
        }

        Buffer = (UINT8*)&Cmd;

        Cmd.Header.tag          = SwapBytes16( TPM_ST_SESSIONS );
        Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
        Cmd.Header.commandCode  = SwapBytes32( TPM_CC_NV_Read );
        Buffer                  += sizeof(Cmd.Header);

        CpHashAddr[CpHashCount]     = (UINT8*)&Cmd.Header.commandCode;
        CpHashAddrLen[CpHashCount]  = sizeof(Cmd.Header.commandCode);
        ++CpHashCount;

        AuthHMACAddr[AuthHMACCount]     = (UINT8*)&CpHashDigest[0];
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;

        Cmd.AuthHandle          = SwapBytes32( NVIndex );
        Buffer                  += sizeof( Cmd.AuthHandle );

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        Cmd.NvIndex             = SwapBytes32( NVIndex );
        Buffer                  += sizeof(Cmd.NvIndex);

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        // authorization size
        AuthSizeAddr            = Buffer;
        *(UINT32*)Buffer        = 0x00000000;
        Buffer                  += sizeof(UINT32);
        // session handle
        *(UINT32*)Buffer        = SwapBytes32 (SessionHandle);
        Buffer                  += sizeof( UINT32 );
        // nonce size field
        *(UINT16*)Buffer        = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                  += sizeof(UINT16);

    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2GetRandom(...)\n", __LINE__ ));
        Status = Tpm2GetRandom( SHA256_DIGEST_SIZE, Buffer );
        if (EFI_ERROR(Status))
        {
            break;
        }
        AuthHMACAddr[AuthHMACCount]     = Buffer;
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;
        Buffer                          += SHA256_DIGEST_SIZE;

        AuthHMACAddr[AuthHMACCount]     = &NonceTPM.buffer[0];
        AuthHMACAddrLen[AuthHMACCount]  = (UINTN)NonceTPM.size;
        ++AuthHMACCount;

        //session attribute
        *(UINT8*)Buffer                 = 0x00;
        AuthHMACAddr[AuthHMACCount]     = Buffer;
        AuthHMACAddrLen[AuthHMACCount]  = sizeof(UINT8);
        ++AuthHMACCount;
        Buffer                          += sizeof(UINT8);
        // size field
        *(UINT16*)Buffer        = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                  += sizeof(UINT16);
        // authorization
        AuthBuffer              = Buffer;
        Buffer                  += SHA256_DIGEST_SIZE;

        // Calc the AuthParamSize
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr  = SwapBytes32( CmdSize );

        //size
        *(UINT16*)Buffer            = SwapBytes16( (UINT16)DataSize );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;
        //offset
        *(UINT16*)Buffer            = SwapBytes16( 0x00 );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;

        // Calc the command param size
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
        Cmd.Header.paramSize = SwapBytes32( CmdSize );

        // Calc cpHash.
    //    DEBUG((DEBUG_INFO, "[%d]: Calc cpHash", __LINE__));
        DmpVector( CpHashCount, CpHashAddr, CpHashAddrLen );
        SHA2_vector( CpHashCount, CpHashAddr, CpHashAddrLen, &CpHashDigest[0] );

        //Calc authHMAC
    //    DEBUG((DEBUG_INFO, "[%d]: Calc authHMAC", __LINE__));
        NewAuth.size = SHA256_DIGEST_SIZE;
        HashVectAddr[0]     = AuthVal;
        HashVectAddrLen[0]  = AuthSize;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, &NewAuth.buffer[0] );
    //    PrintBuf( SHA256_DIGEST_SIZE, &NewAuth.buffer[0] );
    //    DmpVector( AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen );
        HMAC_SHA2_vector( &NewAuth.buffer[0], SHA256_DIGEST_SIZE, AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen, AuthBuffer );

        RespSize = sizeof(Res);
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
        if (EFI_ERROR(Status))
        {
            break;
        }

        if( TPM_RC_SUCCESS == Res.Header.responseCode )
        {
            Buffer = (UINT8*)&Res;
            Buffer += sizeof( Res.Header ) + sizeof( Res.ParameterSize );
            RespSize = (UINT32) (*(UINT16*)Buffer);  // Actually Size
            Buffer += sizeof(UINT16);
            if( DataSize > RespSize )
                DataSize = (UINTN)RespSize;
            CopyMem( DataBuf, Buffer, DataSize );
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM_CC_NV_Read CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
            Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT;
        }

    } while( FALSE );

    if (EFI_ERROR (Status))
    {
        if( SessionHandle )
        {
            DEBUG(( DEBUG_INFO, "[%d]: TPM2FlushContext( ...)\n", __LINE__ ));
            Tpm2FlushContext( SwapBytes32 (SessionHandle) );
        }
    }


    return Status;
}

/*
 * Write TPM20 NV data.
 * @param   NvIndex             Nv Index.
 * @param   AuthVal             Nv Index AuthVal
 * @param   AuthSize            Nv Index Auth Val Size
 * @param   DataSize            Data Buffer Size
 * @param   DataBuf             Input Data Buffer
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS EFIAPI TPM2NVWriteWithSession
(
    UINT32                  NVIndex,
    UINT8                   *AuthVal,
    UINTN                   AuthSize,
    UINTN                   DataSize,
    UINT8                   *DataBuf
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_AUTH_SESSION            SessionHandle = 0;
    CONST UINT8*                    CpHashAddr[0x10];
    UINTN                           CpHashAddrLen[0x10];
    UINTN                           CpHashCount = 0;
    UINT8                           CpHashDigest[SHA256_DIGEST_SIZE];

    TPM2_NV_WRITE_COMMAND           Cmd;
    TPM2_NV_WRITE_RESPONSE          Res;
    UINT32                          RespSize = 0;
    UINT8                           *Buffer = NULL;
    UINT8                           *AuthSizeAddr = NULL;

    CONST UINT8*                    AuthHMACAddr[0x10];
    UINTN                           AuthHMACAddrLen[0x10];
    UINTN                           AuthHMACCount = 0;

    TPM2B_AUTH                      NewAuth;
    CONST UINT8*                    HashVectAddr[1];
    UINTN                           HashVectAddrLen[1];

    TPM2B_NV_PUBLIC                 NvPublic;
    TPM2B_NAME                      NvName;

    SetMem(&NvPublic, sizeof(NvPublic), 0);
    SetMem(&NvName, sizeof(NvName), 0);

    // Reset all command buffer 0
    SetMem(&Cmd, sizeof(Cmd), 0);

    do
    {
        UINT8   *AuthBuffer;
        UINT32  CmdSize = 0;

    //    DEBUG(( DEBUG_INFO, "[%d]: Tpm20NvReadPublic(...)\n", __LINE__ ));
        Status = Tpm20NvReadPublic( NVIndex, &NvPublic, &NvName );
        if (EFI_ERROR(Status))
        {
            break;
        }

    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2StartAuthSession( TPM_SE_HMAC, ...)\n", __LINE__ ));
        // Use for get nonce size
        NonceCaller.size = SHA256_DIGEST_SIZE;
        Status = Tpm2StartAuthSession(
            TPM_SE_HMAC,
            &NonceCaller,
            &SessionHandle,
            &NonceTPM
        );
        if (EFI_ERROR(Status))
        {
            break;
        }

        Buffer = (UINT8*)&Cmd;

        Cmd.Header.tag          = SwapBytes16( TPM_ST_SESSIONS );
        Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
        Cmd.Header.commandCode  = SwapBytes32( TPM_CC_NV_Write );
        Buffer                  += sizeof(Cmd.Header);

        CpHashAddr[CpHashCount]     = (UINT8*)&Cmd.Header.commandCode;
        CpHashAddrLen[CpHashCount]  = sizeof(Cmd.Header.commandCode);
        ++CpHashCount;

        AuthHMACAddr[AuthHMACCount]     = (UINT8*)&CpHashDigest[0];
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;

        Cmd.AuthHandle          = SwapBytes32( NVIndex );
        Buffer                  += sizeof( Cmd.AuthHandle );

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        Cmd.NvIndex             = SwapBytes32( NVIndex );
        Buffer                  += sizeof(Cmd.NvIndex);

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        // authorization size
        AuthSizeAddr            = Buffer;
        *(UINT32*)Buffer        = 0x00000000;
        Buffer                  += sizeof(UINT32);
        // session handle
        *(UINT32*)Buffer        = SwapBytes32 (SessionHandle);
        Buffer                  += sizeof( UINT32 );
        // nonce size field
        *(UINT16*)Buffer        = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                  += sizeof(UINT16);

    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2GetRandom(...)\n", __LINE__ ));
        Status = Tpm2GetRandom( SHA256_DIGEST_SIZE, Buffer );
        if (EFI_ERROR(Status))
        {
            break;
        }
        AuthHMACAddr[AuthHMACCount]     = Buffer;
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;
        Buffer                          += SHA256_DIGEST_SIZE;

        AuthHMACAddr[AuthHMACCount]     = &NonceTPM.buffer[0];
        AuthHMACAddrLen[AuthHMACCount]  = (UINTN)NonceTPM.size;
        ++AuthHMACCount;

        //session attribute
        *(UINT8*)Buffer                 = 0x00;
        AuthHMACAddr[AuthHMACCount]     = Buffer;
        AuthHMACAddrLen[AuthHMACCount]  = sizeof(UINT8);
        ++AuthHMACCount;
        Buffer                          += sizeof(UINT8);
        // size field
        *(UINT16*)Buffer        = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                  += sizeof(UINT16);
        // authorization
        AuthBuffer              = Buffer;
        Buffer                  += SHA256_DIGEST_SIZE;

        // Calc the AuthParamSize
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr  = SwapBytes32( CmdSize );

        //size
        *(UINT16*)Buffer            = SwapBytes16( (UINT16)DataSize );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;
        //Buffer
        CopyMem( Buffer, DataBuf, DataSize);
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = DataSize;
        Buffer                      += DataSize;
        ++CpHashCount;
        //offset
        *(UINT16*)Buffer            = SwapBytes16( 0x00 );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;

        // Calc the command param size
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
        Cmd.Header.paramSize = SwapBytes32( CmdSize );

        // Calc cpHash.
    //    DEBUG((DEBUG_INFO, "[%d]: Calc cpHash", __LINE__));
    //    DmpVector( CpHashCount, CpHashAddr, CpHashAddrLen );
        SHA2_vector( CpHashCount, CpHashAddr, CpHashAddrLen, &CpHashDigest[0] );

        //Calc authHMAC
    //    DEBUG((DEBUG_INFO, "[%d]: Calc authHMAC", __LINE__));
        NewAuth.size = SHA256_DIGEST_SIZE;
        HashVectAddr[0]     = AuthVal;
        HashVectAddrLen[0]  = AuthSize;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, &NewAuth.buffer[0] );
    //    PrintBuf( SHA256_DIGEST_SIZE, &NewAuth.buffer[0] );
        DmpVector( AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen );
        HMAC_SHA2_vector( &NewAuth.buffer[0], SHA256_DIGEST_SIZE, AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen, AuthBuffer );

        RespSize = sizeof(Res);
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
        if (EFI_ERROR(Status))
        {
            break;
        }

        if( TPM_RC_SUCCESS == Res.Header.responseCode )
        {

        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM_CC_NV_Write CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
            Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT;
        }

    } while(0);

    if (EFI_ERROR (Status))
    {
        if( SessionHandle )
        {
            DEBUG(( DEBUG_INFO, "[%d]: TPM2FlushContext( ...)\n", __LINE__ ));
            Tpm2FlushContext( SwapBytes32 (SessionHandle) );
        }
    }


    return Status;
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
