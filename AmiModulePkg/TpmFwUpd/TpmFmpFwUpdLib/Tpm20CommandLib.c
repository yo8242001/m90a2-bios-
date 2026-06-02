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

/**
 * Function to execute TPM 2.0 startup
 *
 * @param   StartType       TPM Startup Command Input Parameter
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2Startup (
    TPM_SU          StartupType
)
{
    EFI_STATUS                      Status;
    TPM2_STARTUP_COMMAND            Cmd;
    TPM2_STARTUP_RESPONSE           Res;
    UINT32                          ResultBufSize;

    do
    {
        Cmd.Header.tag          = SwapBytes16(TPM_ST_NO_SESSIONS);
        Cmd.Header.paramSize    = SwapBytes32(sizeof(Cmd));
        Cmd.Header.commandCode  = SwapBytes32(TPM_CC_Startup);
        Cmd.StartupType         = SwapBytes16(StartupType);

        ResultBufSize = sizeof(Res);
        Status = TpmTisSubmitCommand (sizeof(Cmd), (UINT8 *)&Cmd, &ResultBufSize, (UINT8 *)&Res);
        if (EFI_ERROR (Status))
        {
            break;
        }

        if (TPM_RC_INITIALIZE == SwapBytes32(Res.Header.responseCode))
        {
            Status = EFI_NOT_STARTED;
            break;
        }
        else if (TPM_RC_SUCCESS != SwapBytes32(Res.Header.responseCode))
        {
            Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
        }
    } while (FALSE);

  return Status;
}

/**
 * Function to execute TPM 2.0 PCR Read
 *
 * @param   PcrIndex    PCR Index
 * @param   Digest      buffer indicate the PCR digest buffer
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2Sha1PCRRead(
    IN UINT32       PcrIndex,
    OUT UINT8       *Digest )
{
    EFI_STATUS              Status;
    TPM2_PCR_Read           Cmd;
    UINTN                   Idx;
    UINT32                  RetBufSize = 0x200;
    UINT8                   Res[0x200];
    TPM2_PCR_READ_RES       *ResCmd;
    TPML_DIGEST*            RetDigest;

    Cmd.Header.tag         = (TPM_ST) SwapBytes16(TPM_ST_NO_SESSIONS);
    Cmd.Header.commandCode = (TPM_CC) SwapBytes32(TPM_CC_PCR_Read);

    Cmd.pcrSelection.count = SwapBytes32(0x00000001);
    Cmd.pcrSelection.pcrSelections[0].hash = SwapBytes16(TPM_ALG_SHA1);    // SHA-1
    Cmd.pcrSelection.pcrSelections[0].sizeofSelect = (UINT8)PCR_SELECT_MIN;      // PCR 0~24
    // Assign PCR Index.
    Idx = PcrIndex / 8;
    Cmd.pcrSelection.pcrSelections[0].pcrSelect[Idx] = (UINT8)1<<(PcrIndex % 8);

    Cmd.Header.paramSize =
            sizeof(Cmd.Header)+
            sizeof(Cmd.pcrSelection.count)+
            sizeof(Cmd.pcrSelection.pcrSelections[0]);

    Cmd.Header.paramSize = SwapBytes32(Cmd.Header.paramSize);

    Status = TpmTisSubmitCommand(
            SwapBytes32(Cmd.Header.paramSize),
            (UINT8*)&Cmd,
            &RetBufSize,
            Res
            );
    if (EFI_ERROR (Status)) {
        DEBUG(( DEBUG_ERROR,"[%d]: Err. TpmTisSubmitCommand() - %r\n", __LINE__, Status));
       return Status;
   }

    ResCmd = (TPM2_PCR_READ_RES*)Res;

    if( ResCmd->ResHead.responseCode )
    {
        DEBUG(( DEBUG_ERROR,"Tpm2PCRRead(...): ErrorCode[%x]\n", SwapBytes32(ResCmd->ResHead.responseCode) ));
        return EFI_DEVICE_ERROR;
    }

    // Presp
    Idx =
            // TPM2_RESPONSE_HEADER
            sizeof(ResCmd->ResHead)
            // UINT32
            + sizeof(ResCmd->pcrUpdateCounter)
            // UINT32
            + sizeof(ResCmd->pcrSelectionOut.count);

    Idx +=
            // TPML_PCR_SELECTION->count * sizeof(TPMS_PCR_SELECTION)
            SwapBytes32(ResCmd->pcrSelectionOut.count) * sizeof(ResCmd->pcrSelectionOut.pcrSelections[0]);

    RetDigest = (TPML_DIGEST*)&Res[Idx];

    if( NULL != Digest)
    {
        CopyMem( Digest, RetDigest->digests[0].buffer, SwapBytes16(RetDigest->digests[0].size));
    }

    return Status;
}

/**
 * Function to execute TPM 2.0 Get Random number
 *
 * @param   Request     The number of random number, max is 32 for current TPM design
 * @param   OutBuf      Out buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2GetRandom(
    IN  UINTN               Request,
    OUT UINT8*              OutBuf
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;

    TPM2_GET_RANDOM_COMMAND     GetRandom_cmd;
    TPM2_GET_RANDOM_RESPONSE    GetRandom_ret;
    UINT32                      RetSize;

    // Check the Request Size
    if( Request > sizeof(TPM2B_DIGEST) - sizeof(UINT16) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Tpm2GetRandom Error. Request too large\n", __LINE__ ));
        return EFI_BUFFER_TOO_SMALL;
    }

//    MemSet( &GetRandom_cmd, sizeof(GetRandom_cmd), 0 );
//    MemSet( &GetRandom_ret, sizeof(GetRandom_ret), 0 );

    GetRandom_cmd.Header.tag = SwapBytes16(TPM_ST_NO_SESSIONS);
    GetRandom_cmd.Header.commandCode = SwapBytes32(TPM_CC_GetRandom);
    GetRandom_cmd.Header.paramSize = SwapBytes32( sizeof(GetRandom_cmd) );
    GetRandom_cmd.bytesRequested = SwapBytes16( (UINT16)Request );

    RetSize = sizeof(GetRandom_ret);
    Status = TpmTisSubmitCommand ( sizeof(GetRandom_cmd), (UINT8*)&GetRandom_cmd, &RetSize, (UINT8*)&GetRandom_ret );
    if (EFI_ERROR (Status)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Tpm2GetRandom.Error\n", __LINE__ ));
        return Status;
    }

    if (SwapBytes32(GetRandom_ret.Header.responseCode) != TPM_RC_SUCCESS) {
        DEBUG (( DEBUG_ERROR, "[%d]: Tpm2GetRandom: Response Code error! 0x%08x\r\n", __LINE__, SwapBytes32(GetRandom_ret.Header.responseCode) ));
        return EFI_DEVICE_ERROR;
    }

    CopyMem( OutBuf, &GetRandom_ret.randomBytes.buffer[0], Request );

    return Status;
}

/**
 * Function to execute TPM 2.0 Start AuthSession command
 *
 * @param   SessionType     See TPM 2.0 Spec structure
 * @param   NonceCaller     See TPM 2.0 Spec structure
 * @param   SessionHandle   See TPM 2.0 Spec structure
 * @param   NonceTPM        See TPM 2.0 Spec structure
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2StartAuthSession (
    IN  TPM_SE                  SessionType,        // TPM Format, Input
    IN  TPM2B_NONCE             *NonceCaller,       // TPM Format, Output
    OUT TPMI_SH_AUTH_SESSION    *SessionHandle,     // TPM Format, Output
    OUT TPM2B_NONCE             *NonceTPM           // TPM Format, Output
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2_STRATAUTHSESSION_COMMAND   Cmd;
    TPM2_STRATAUTHSESSION_RESPONSE  Res;
    UINT32                          CmdSize;
    UINT32                          RespSize;
    UINT8                           *Buffer;
    UINTN                           TmpVal = 0;

    Buffer = (UINT8*)&Cmd;

    Cmd.Header.tag          = SwapBytes16( TPM_ST_NO_SESSIONS );
    Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
    Cmd.Header.commandCode  = SwapBytes32( TPM_CC_StartAuthSession );
    Buffer                  += sizeof(Cmd.Header);

    Cmd.tpmKey              = SwapBytes32( TPM_RH_NULL );
    Buffer                  += sizeof(Cmd.tpmKey);
    Cmd.bind                = SwapBytes32( TPM_RH_NULL );
    Buffer                  += sizeof(Cmd.bind);

    TmpVal                  = (UINTN)NonceCaller->size;
    if (SHA512_DIGEST_SIZE < TmpVal)
    {
        return EFI_INVALID_PARAMETER;
    }

    Cmd.nonceCaller.size    = SwapBytes16 (NonceCaller->size);
    Buffer                  += sizeof (UINT16);
    CopyMem( Cmd.nonceCaller.buffer, NonceCaller->buffer, TmpVal );
    Buffer                  += TmpVal;
    // slat
    *(UINT16*)Buffer        = 0;
    Buffer                  += sizeof( ((TPM2B_ENCRYPTED_SECRET*)0)->size );
    // session Type
    *(UINT8*)Buffer         = SessionType;
    Buffer                  += sizeof( Cmd.sessionType );
    // symmetric
    ((TPMT_SYM_DEF*)Buffer)->algorithm  = SwapBytes16( TPM_ALG_NULL );
    Buffer += sizeof( ((TPMT_SYM_DEF*)0)->algorithm );
    //authHash
    *((TPMI_ALG_HASH*)Buffer)           =  SwapBytes16( TPM_ALG_SHA256 );
    Buffer += sizeof( TPMI_ALG_HASH );

    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
    Cmd.Header.paramSize = SwapBytes32( CmdSize );

    RespSize = sizeof(Res);
    Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    if( TPM_RC_SUCCESS == Res.Header.responseCode )
    {
        *SessionHandle = SwapBytes32 (Res.sessionHandle);
        TmpVal = (UINTN)SwapBytes16( Res.nonceTPM.size );
        CopyMem( NonceTPM->buffer, &Res.nonceTPM.buffer[0], TmpVal );
        NonceTPM->size = SwapBytes16 (Res.nonceTPM.size);
    }
    else
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Failed with TPM StartAuth CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
        Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
    }

    return Status;
}

/**
 * Function to execute TPM 2.0 Policy Command Code
 *
 * @param   PolicySession   See TPM 2.0 Spec structure
 * @param   commandCode     See TPM 2.0 Spec structure
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2PolicyCommandCode(
    IN  TPMI_SH_POLICY          PolicySession,
    IN  TPM_CC                  commandCode
)
{
    EFI_STATUS                          Status;
    TPM2_POLICY_COMMAND_CODE_COMMAND    Cmd;
    TPM2_POLICY_COMMAND_CODE_RESPONSE   Res;
    UINT32                              CmdSize = 0;
    UINT32                              RespSize = 0;

    CmdSize = sizeof(Cmd);

    Cmd.Header.tag          = SwapBytes16( TPM_ST_NO_SESSIONS );
    Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
    Cmd.Header.commandCode  = SwapBytes32( TPM_CC_PolicyCommandCode );
    Cmd.policySession       = SwapBytes32 (PolicySession);
    Cmd.code                = SwapBytes32( commandCode );

    RespSize = sizeof(Res);
    Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    if( TPM_RC_SUCCESS == Res.Header.responseCode )
    {
    }
    else
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Failed with TPM2PolicyCommandCode CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
        Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
    }

    return Status;
}

/**
  This command causes all context associated with a loaded object or session to be removed from TPM memory.

  @param    FlushHandle             The handle of the item to flush.

  @retval   EFI_SUCCESS             Operation completed successfully.
  @retval   EFI_DEVICE_ERROR        The command was unsuccessful.
**/
EFI_STATUS
EFIAPI
Tpm2FlushContext (
    TPMI_DH_CONTEXT           FlushHandle
)
{
    EFI_STATUS                          Status;
    TPM2_FLUSH_CONTEXT_COMMAND          SendBuffer;
    TPM2_FLUSH_CONTEXT_RESPONSE         RecvBuffer;
    UINT32                              SendBufferSize;
    UINT32                              RecvBufferSize;

    //
    // Construct command
    //
    SendBuffer.Header.tag = SwapBytes16(TPM_ST_NO_SESSIONS);
    SendBuffer.Header.commandCode = SwapBytes32(TPM_CC_FlushContext);

    SendBuffer.FlushHandle = SwapBytes32 (FlushHandle);

    SendBufferSize = (UINT32) sizeof (SendBuffer);
    SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

    //
    // send Tpm command
    //
    RecvBufferSize = sizeof (RecvBuffer);
    Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer);
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    if (RecvBufferSize < sizeof (TPM2_RESPONSE_HEADER))
    {
        DEBUG ((EFI_D_ERROR, "Tpm2FlushContext - RecvBufferSize Error - %x\n", RecvBufferSize));
        return EFI_DEVICE_ERROR;
    }
    if (SwapBytes32(RecvBuffer.Header.responseCode) != TPM_RC_SUCCESS)
    {
        DEBUG ((EFI_D_ERROR, "Tpm2FlushContext - responseCode - %x\n", SwapBytes32(RecvBuffer.Header.responseCode)));
        return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}

/**
  Reset the Policy context.

  @param    PolicyHandle            Policy Handle

  @retval   EFI_SUCCESS             Operation completed successfully.
  @retval   EFI_DEVICE_ERROR        The command was unsuccessful.
**/
EFI_STATUS
EFIAPI
Tpm2PolicyRestart (
    TPMI_SH_POLICY              PolicyHandle
)
{
    EFI_STATUS                          Status;
    TPM2_POLICY_RESTART_COMMAND         SendBuffer;
    TPM2_POLICY_RESTART_RESPONSE        RecvBuffer;
    UINT32                              SendBufferSize;
    UINT32                              RecvBufferSize;

    //
    // Construct command
    //
    SendBuffer.Header.tag = SwapBytes16(TPM_ST_NO_SESSIONS);
    SendBuffer.Header.commandCode = SwapBytes32(TPM_CC_PolicyRestart);

    SendBuffer.SessionHandle = SwapBytes32 (PolicyHandle);

    SendBufferSize = (UINT32) sizeof (SendBuffer);
    SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

    //
    // send Tpm command
    //
    RecvBufferSize = sizeof (RecvBuffer);
    Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer);
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    if (RecvBufferSize < sizeof (TPM2_RESPONSE_HEADER))
    {
        DEBUG ((EFI_D_ERROR, "Tpm2PolicyRestart - RecvBufferSize Error - %x\n", RecvBufferSize));
        return EFI_DEVICE_ERROR;
    }
    if (SwapBytes32(RecvBuffer.Header.responseCode) != TPM_RC_SUCCESS)
    {
        DEBUG ((EFI_D_ERROR, "Tpm2PolicyRestart - responseCode - %x\n", SwapBytes32(RecvBuffer.Header.responseCode)));
        return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}

/**
 * Function to execute TPM 2.0 Policy Get Digest
 *
 * @param   PolicySession   See TPM 2.0 Spec structure
 * @param   policyDigest    See TPM 2.0 Spec structure
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2PolicyGetDigest(
    TPMI_SH_POLICY          PolicySession,
    TPM2B_DIGEST            *policyDigest
)
{
    EFI_STATUS                      Status;
    TPM2_POLICY_GET_DIGEST_COMMAND  Cmd;
    TPM2_POLICY_GET_DIGEST_RESPONSE Res;
    UINT32                          CmdSize = 0;
    UINT32                          RespSize = 0;
    UINTN                           TmpVal;

    CmdSize = sizeof(Cmd);

    Cmd.Header.tag          = SwapBytes16( TPM_ST_NO_SESSIONS );
    Cmd.Header.paramSize    = SwapBytes32( sizeof(Cmd) );
    Cmd.Header.commandCode  = SwapBytes32( TPM_CC_PolicyGetDigest );

    Cmd.policySession       = SwapBytes32 (PolicySession);

    RespSize = sizeof(Res);
    Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    if( TPM_RC_SUCCESS == Res.Header.responseCode )
    {
        TmpVal = (UINTN)SwapBytes16( Res.policyDigest.size );
        CopyMem( policyDigest->buffer, &Res.policyDigest.buffer[0], TmpVal );
        policyDigest->size = (UINT16)TmpVal;
    }
    else
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Failed with TPM2PolicyGetDigest CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
        Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
    }

    return Status;
}

/**
 * Function to Change Platform Auth by Policy Handle
 *
 * @param   PolicyHandle    Input Policy Handle
 * @param   NewAuthSize     New Platform Auth size
 * @param   NewAuthVal      New Platform Auth buffer
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS  TPM2ChangePhAuthByPolicyHndl
(
    TPMI_SH_POLICY              PolicyHandle,
    UINT16                      NewAuthSize,
    UINT8                       *NewAuthVal
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           *Buffer = NULL;
    UINT32                          RespSize = 0;
    UINT8                           *AuthSizeAddr = NULL;

    TPM2_HIERARCHY_CHANGE_AUTH_COMMAND  ChgPHCmd;
    TPM2_HIERARCHY_CHANGE_AUTH_RESPONSE ChgPHRes;

    do
    {
        UINT32  CmdSize = 0;

        // Execute set PH to Empty Buffer
        Buffer = (UINT8*)&ChgPHCmd;

        ChgPHCmd.Header.tag         = SwapBytes16( TPM_ST_SESSIONS );
        ChgPHCmd.Header.commandCode = SwapBytes32( TPM_CC_HierarchyChangeAuth );
        Buffer                      += sizeof( ChgPHCmd.Header );

        ChgPHCmd.AuthHandle         = SwapBytes32( TPM_RH_PLATFORM );
        Buffer                      += sizeof(UINT32);

        // authorization size
        AuthSizeAddr            = Buffer;
        Buffer                  += sizeof(UINT32);
        // session handle
        *(UINT32*)Buffer        = SwapBytes32 (PolicyHandle);
        Buffer                  += sizeof( UINT32 );
        // nonce size field
        *(UINT16*)Buffer        = 0x0000;
        Buffer                  += sizeof(UINT16);
        //session attribute
        *(UINT8*)Buffer          = 0x00;
        Buffer                  += sizeof(UINT8);
        // authorization size
        *(UINT16*)Buffer        = 0x0000;
        Buffer                  += sizeof(UINT16);

        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr  = SwapBytes32( CmdSize );

        // New Authorization size
        *(UINT16*)Buffer        = SwapBytes16( NewAuthSize );
        Buffer                  += sizeof(UINT16);
        CopyMem( Buffer, NewAuthVal, (UINTN)NewAuthSize );
        Buffer                  += (UINTN)NewAuthSize;

        CmdSize = (UINT32)((UINTN)Buffer-(UINTN)(&ChgPHCmd));
        ChgPHCmd.Header.paramSize = SwapBytes32( CmdSize );

        RespSize = sizeof(ChgPHRes);
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&ChgPHCmd, &RespSize, (UINT8 *)&ChgPHRes);
        if (EFI_ERROR(Status))
        {
            break;
        }

        if( TPM_RC_SUCCESS != ChgPHRes.Header.responseCode )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Failed with TPM_CC_HierarchyChangeAuth CMD, Res:[%x]\n", __LINE__, SwapBytes32(ChgPHRes.Header.responseCode) ));
            Status = SwapBytes32(ChgPHRes.Header.responseCode) | MAX_BIT ;
            break;
        }

    } while( FALSE );

    if( EFI_ERROR(Status) )
    {
        if( PolicyHandle )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Tpm2FlushContext( ...)\n", __LINE__ ));
            Tpm2FlushContext( SwapBytes32 (PolicyHandle) );
        }
    }

    return Status;
}

/**
 * Function to execute TPM 2.0 Set Primary Policy
 *
 * @param   AuthPolicy      See TPM 2.0 Spec structure
 *
 * @retval  EFI_EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2SetPrimaryPolicyWithPHAuthNull
(
    TPM2B_DIGEST    *AuthPolicy
)
{
    EFI_STATUS                          Status;
    TPM2_SET_PRIMARY_POLICY_COMMAND     Cmd;
    TPM2_SET_PRIMARY_POLICY_RESPONSE    Res;
    UINT32                              CmdSize = 0;
    UINT32                              RespSize = 0;
    UINTN                               TmpVal;
    UINT8                               *Buffer;
    UINT8                               *AuthSizeAddr;


    Buffer = (UINT8*)&Cmd;

    Cmd.Header.tag                  = SwapBytes16( TPM_ST_SESSIONS );
    Cmd.Header.paramSize            = SwapBytes32( sizeof(Cmd) );
    Cmd.Header.commandCode          = SwapBytes32( TPM_CC_SetPrimaryPolicy );
    Buffer                          += sizeof(Cmd.Header);

    Cmd.authHandle                  = SwapBytes32( TPM_RH_PLATFORM );
    Buffer                          += sizeof(UINT32);

    // Assume the first, the ph auth did not been setting, we just using the NULL PWS to access
    AuthSizeAddr                    = Buffer;
    Buffer                          += sizeof(UINT32);

    *(UINT32*)Buffer                = SwapBytes32(TPM_RS_PW);
    Buffer                          += sizeof(UINT32);

    *(UINT16*)Buffer                = SwapBytes16( 0 );
    Buffer                          += sizeof(UINT16);

    *(UINT8 *)Buffer                = 0x00;
    Buffer                          += sizeof(UINT8);

    *(UINT16*)Buffer                = SwapBytes16( 0 );
    Buffer                          += sizeof(UINT16);

    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
    *(UINT32*)AuthSizeAddr  = SwapBytes32( CmdSize );

    // Copy the AuthPolicy
    *(UINT16*)Buffer                = SwapBytes16 (AuthPolicy->size);
    Buffer                          += sizeof(UINT16);

//    unTmpVal = (UINTN)SwapBytes16( AuthPolicy->size );
    TmpVal = AuthPolicy->size;
    CopyMem( Buffer, &AuthPolicy->buffer[0], TmpVal );
    Buffer                          += TmpVal;
    // The hashAlg is used for session policy algorithm.
    *(UINT16*)Buffer                = SwapBytes16( TPM_ALG_SHA256 );
    Buffer                          += sizeof(UINT16);

    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
    Cmd.Header.paramSize = SwapBytes32( CmdSize );

    RespSize = sizeof(Res);
//    DEBUG(( DEBUG_INFO, "[%d]: TPM2_SetPrimartPolicy( ...)\n", __LINE__ ));
    Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status))
    {
        return Status;
    }

    if( TPM_RC_SUCCESS != Res.Header.responseCode )
    {
        DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM2_SetPrimartPolicy CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
        Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT ;
    }

    return Status;
}

/**
 * Function to execute TPM 2.0 change PlatformAuth
 *
 * @param   OrigAuthSize        Original Auth Buffer size
 * @param   OrigAuthVal         Original Auth Buffer
 * @param   NewAuthSize         New Auth Buffer size
 * @param   NewAuthVal          New Auth Buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2PhChangeAuthByPWS (
    UINT16      OrigAuthSize,
    UINT8       *OrigAuthVal,
    UINT16      NewAuthSize,
    UINT8       *NewAuthVal

)
{
    EFI_STATUS                          Status;
    TPM2_HIERARCHY_CHANGE_AUTH_COMMAND  Cmd;
    TPM2_HIERARCHY_CHANGE_AUTH_RESPONSE Res;
    UINT32                              CmdSize;
    UINT32                              RespSize;
    UINT8                               *Buffer;
    UINT8                               *ResultBuf;
    UINT32                              ResultBufSize;

    //
    // Construct command
    //
    Cmd.Header.tag          = SwapBytes16(TPM_ST_SESSIONS);
    Cmd.Header.paramSize    = SwapBytes32(sizeof(Cmd));
    Cmd.Header.commandCode  = SwapBytes32(TPM_CC_HierarchyChangeAuth);
    Cmd.AuthHandle          = SwapBytes32(TPM_RH_PLATFORM);

    //
    // Add in Auth session
    //
    Buffer = (UINT8 *)&Cmd.AuthSession;

    //  SessionHandle
    *(UINT32*)Buffer = SwapBytes32(TPM_RS_PW);
    Buffer += sizeof(UINT32);
    // nonce
    *(UINT16*)Buffer = 0;
    Buffer += sizeof(UINT16);
    // sessionAttributes
    *(UINT8*)Buffer = 0;
    Buffer += sizeof(UINT8);
    // hmac
    *(UINT16*)Buffer = SwapBytes16( OrigAuthSize );
    Buffer += sizeof(UINT16);
    CopyMem( Buffer, OrigAuthVal, (UINTN)OrigAuthSize );
    Buffer += (UINTN)OrigAuthSize;

    // sessionInfoSize
    Cmd.AuthorizationSize = SwapBytes32( (UINT32)(Buffer - (UINT8 *)&Cmd.AuthSession) );

    // New Authorization size
    *(UINT16*)Buffer = SwapBytes16( NewAuthSize );
    Buffer += sizeof(UINT16);
    CopyMem( Buffer, NewAuthVal, (UINTN)NewAuthSize );
    Buffer += (UINTN)NewAuthSize;

    CmdSize = (UINT32)(Buffer - (UINT8 *)&Cmd);
    Cmd.Header.paramSize = SwapBytes32(CmdSize);

    ResultBuf     = (UINT8 *) &Res;
    ResultBufSize = sizeof(Res);

    //
    // Call the TPM
    //
    Status = TpmTisSubmitCommand (
             CmdSize,
             (UINT8 *)&Cmd,
             &ResultBufSize,
             ResultBuf
             );
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    //
    // Validate response headers
    //
    RespSize = SwapBytes32(Res.Header.paramSize);
    if (RespSize > sizeof(Res))
    {
        Status = EFI_BUFFER_TOO_SMALL;
        DEBUG (( DEBUG_ERROR, "HierarchyChangeAuth: Response size too large! %d\r\n", RespSize));
        return Status;
    }

    //
    // Fail if command failed
    //
    if (SwapBytes32(Res.Header.responseCode) != TPM_RC_SUCCESS)
    {
        Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
        return Status;
    }

    return EFI_SUCCESS;
}

/**
 * Function to execute TPM 2.0 Reset PlatformAuth Empty
 *
 * @param   AuthSize        See TPM 2.0 Spec structure
 * @param   AuthVal         See TPM 2.0 Spec structure
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2ResetPhAuthEmpty (
    IN UINT16       AuthSize,
    IN UINT8        *AuthVal
)
{
    EFI_STATUS  Status;

    Status = TPM2PhChangeAuthByPWS (AuthSize, AuthVal, 0, NULL);

    return Status;
}

/**
 * Send Shutdown command to TPM2.
 *
 * @param   ShutdownType        TPM_SU_CLEAR or TPM_SU_STATE.
 *
 * @retval  EFI_SUCCESS         Operation completed successfully.
 * @retval  EFI_DEVICE_ERROR    Unexpected device behavior.
**/
EFI_STATUS EFIAPI Tpm2Shutdown (
    TPM_SU  ShutdownType
)
{
  EFI_STATUS                        Status;
  TPM2_SHUTDOWN_COMMAND             Cmd;
  TPM2_SHUTDOWN_RESPONSE            Res;
  UINT32                            ResultBufSize;

  Cmd.Header.tag         = SwapBytes16(TPM_ST_NO_SESSIONS);
  Cmd.Header.paramSize   = SwapBytes32(sizeof(Cmd));
  Cmd.Header.commandCode = SwapBytes32(TPM_CC_Shutdown);
  Cmd.ShutdownType       = SwapBytes16(ShutdownType);

  ResultBufSize = sizeof(Res);
  Status = TpmTisSubmitCommand (sizeof(Cmd), (UINT8 *)&Cmd, &ResultBufSize, (UINT8 *)&Res);

  return Status;
}

/**
 * Get TPM20 Capability
 *
 * @param   Capability      Group selection; determines the format of the response.
 * @param   Property        Further definition of information.
 * @param   PropertyCount   Number of properties of the indicated type to return.
 * @param   MoreData        Flag to indicate if there are more values of this type.
 * @param   CapabilityData  The capability data.
 *
 * @retval  EFI_SUCCESS     Operation completed successfully.
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS
EFIAPI
Tpm2GetCapability (
    TPM_CAP                 Capability,
    UINT32                  Property,
    UINT32                  PropertyCount,
    TPMI_YES_NO             *MoreData,
    TPMS_CAPABILITY_DATA    *CapabilityData
)
{
  EFI_STATUS                        Status;
  TPM2_GET_CAPABILITY_COMMAND       SendBuffer;
  TPM2_GET_CAPABILITY_RESPONSE      RecvBuffer;
  UINT32                            SendBufferSize;
  UINT32                            RecvBufferSize;


  SendBuffer.Header.tag = SwapBytes16(TPM_ST_NO_SESSIONS);
  SendBuffer.Header.commandCode = SwapBytes32(TPM_CC_GetCapability);

  SendBuffer.Capability = SwapBytes32 (Capability);
  SendBuffer.Property = SwapBytes32 (Property);
  SendBuffer.PropertyCount = SwapBytes32 (PropertyCount);

  SendBufferSize = (UINT32) sizeof (SendBuffer);
  SendBuffer.Header.paramSize = SwapBytes32 (SendBufferSize);

  //
  // send Tpm command
  //
  RecvBufferSize = sizeof (RecvBuffer);
  Status = TpmTisSubmitCommand (SendBufferSize, (UINT8 *)&SendBuffer, &RecvBufferSize, (UINT8 *)&RecvBuffer );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  if (RecvBufferSize <= sizeof (TPM2_RESPONSE_HEADER) + sizeof (UINT8)) {
    return EFI_DEVICE_ERROR;
  }

  if( RecvBuffer.Header.responseCode )
  {
      Status = SwapBytes32(RecvBuffer.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
      return Status;
  }

  //
  // Return the response
  //
  *MoreData = RecvBuffer.MoreData;
  //
  // Does not unpack all possiable property here, the caller should unpack it and note the byte order.
  //
  CopyMem (CapabilityData, &RecvBuffer.CapabilityData, RecvBufferSize - sizeof (TPM2_RESPONSE_HEADER) - sizeof (UINT8));

  return EFI_SUCCESS;
}

/*
 * Get TPM Support Algorithm
 * @param       AlgList         List of algorithm.
 *
 * @retval  EFI_SUCCESS     Operation completed successfully.
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 * */
EFI_STATUS
EFIAPI
Tpm2GetCapabilitySupportedAlg (
    TPML_ALG_PROPERTY       *AlgList
)
{
  TPMS_CAPABILITY_DATA    TpmCap;
  TPMI_YES_NO             MoreData;
  UINTN                   Index;
  EFI_STATUS              Status;

  Status = Tpm2GetCapability (
             TPM_CAP_ALGS,
             1,
             MAX_CAP_ALGS,
             &MoreData,
             &TpmCap
             );
  if (EFI_ERROR (Status))
  {
      return Status;
  }

  CopyMem (AlgList, &TpmCap.data.algorithms, sizeof (TPML_ALG_PROPERTY));

  AlgList->count = SwapBytes32 (AlgList->count);
  for (Index = 0; Index < AlgList->count; Index++)
  {
      AlgList->algProperties[Index].alg = SwapBytes16 (AlgList->algProperties[Index].alg);
      WriteUnaligned32 ((UINT32 *)&AlgList->algProperties[Index].algProperties, SwapBytes32 (ReadUnaligned32 ((UINT32 *)&AlgList->algProperties[Index].algProperties)));
  }

  return EFI_SUCCESS;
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
