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

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include "Tpm20.h"
#include "Tpm20AuxLib.h"
#include "Tpm20CommandLib.h"
#include "TpmUpdFwUpdInfo.h"

// Create by HPBirdChen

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
)
{
    TPML_ALG_PROPERTY   AlgList;
    EFI_STATUS          Status;
    UINTN               Index;

    DEBUG(( DEBUG_INFO, "[%d]: Enter SetRandomPlatformAuthEx(...)\n", __LINE__));

    PlatformAuth->size = SHA1_DIGEST_SIZE;
    Status = Tpm2GetCapabilitySupportedAlg (&AlgList);
    if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_INFO, "Tpm2GetCapabilitySupportedAlg fail!\n"));
        goto Exit_L;
    } else {
//        DEBUG ((EFI_D_ERROR, "Tpm2GetCapabilitySupportedAlg - %08x\n", AlgList.count));
        for (Index = 0; Index < AlgList.count; Index++)
        {
//            DEBUG ((EFI_D_ERROR, "alg - %x\n", AlgList.algProperties[Index].alg));
            switch (AlgList.algProperties[Index].alg) 
            {
                case TPM_ALG_SHA1:
                    if (PlatformAuth->size < SHA1_DIGEST_SIZE) {
                        PlatformAuth->size = SHA1_DIGEST_SIZE;
                    }
                    break;
                case TPM_ALG_SHA256:
                    if (PlatformAuth->size < SHA256_DIGEST_SIZE) {
                        PlatformAuth->size = SHA256_DIGEST_SIZE;
                    }
                    break;
                case TPM_ALG_SHA384:
                    if (PlatformAuth->size < SHA384_DIGEST_SIZE) {
                        PlatformAuth->size = SHA384_DIGEST_SIZE;
                    }
                    break;
                case TPM_ALG_SHA512:
                    if (PlatformAuth->size < SHA512_DIGEST_SIZE) {
                        PlatformAuth->size = SHA512_DIGEST_SIZE;
                    }
                    break;
                case TPM_ALG_SM3_256:
                    // TBD: Spec not define TREE_BOOT_HASH_ALG_SM3_256
                    break;
            }
        }
    }
    
    Status = Tpm2GetRandom(
            PlatformAuth->size,
            &PlatformAuth->buffer[0]
    );
    if( EFI_ERROR( Status ) )
    {
        DEBUG(( DEBUG_INFO, "[%d]: Tpm2GetRandom(...) - %r\n" , __LINE__, Status));
        goto Exit_L;
    }

    Status = TPM2PhChangeAuthByPWS (0, NULL, PlatformAuth->size, PlatformAuth->buffer);
    if( EFI_ERROR( Status ) )
    {
        DEBUG(( DEBUG_INFO, "[%d]: Tpm2HierarchyChangeAuth(...) - %r\n" , __LINE__, Status));
        goto Exit_L;
    }

Exit_L:

   return Status;
}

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
)
{
    EFI_STATUS          Status = 0;
    TPM2B_NV_PUBLIC     NvPublic;
    UINT32              TmpVal = 0;
    TPM2B_AUTH          NewAuth;
    CONST UINT8*        HashVectAddr[1];
    UINTN               HashVectAddrLen[1];

    DEBUG(( DEBUG_INFO , "[%d]: Enter DefineTpm2NV(...)\n", __LINE__ ));

    if( NULL == Password || 0 ==PasswordSize )
        return EFI_INVALID_PARAMETER;

    SetMem( &NvPublic, sizeof(NvPublic), 0);

    NvPublic.nvPublic.nvIndex = NVIndex;
    NvPublic.nvPublic.nameAlg = TPM_ALG_SHA256;
    NvPublic.nvPublic.attributes = Attribute;
//    NvPublic.nvPublic.authPolicy.size = 0;
    NvPublic.nvPublic.dataSize = (UINT16)NVIdxSize;
    if( 0 == AuthPolicySize )
    {
        NvPublic.nvPublic.authPolicy.size = 0;
    }
    else
    {
        NvPublic.nvPublic.authPolicy.size = (UINT16)AuthPolicySize;
        CopyMem( NvPublic.nvPublic.authPolicy.buffer, AuthPolicy, AuthPolicySize );
    }


    TmpVal =
                sizeof(NvPublic.nvPublic.nvIndex) +
                sizeof(NvPublic.nvPublic.nameAlg) +
                sizeof(NvPublic.nvPublic.attributes) +
                sizeof(NvPublic.nvPublic.authPolicy.size) +
                NvPublic.nvPublic.authPolicy.size +
                sizeof(NvPublic.nvPublic.dataSize);
    NvPublic.size = (UINT16)TmpVal;

    NewAuth.size = SHA256_DIGEST_SIZE;
    HashVectAddr[0]     = Password;
    HashVectAddrLen[0]  = PasswordSize;
    SHA2_vector( 1, HashVectAddr, HashVectAddrLen, &NewAuth.buffer[0] );

    Status = Tpm20NvDefineSpaceWithPhNull(
        &NewAuth,
        &NvPublic );

    return Status;
}

/*
 * Tpm20 Get Initial Policy
 *
 * @param   OutPolicyHndl       Output Policy Handle
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS EFIAPI TPM2GetInitialPolicy
(
    TPMI_SH_POLICY      *OutPolicyHndl
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_POLICY                  PolicyHandle = 0;

    do
    {
        // Use for get nonce size
        NonceCaller.size = SHA256_DIGEST_SIZE;
        Status = Tpm2StartAuthSession(
            TPM_SE_POLICY,
            &NonceCaller,
            &PolicyHandle,
            &NonceTPM
        );
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        *OutPolicyHndl = PolicyHandle;
    } while (FALSE);

    return Status;
}

/*
 * Tpm20 Process PolicyNV with Platofmr auth empty
 *
 * @param   NVIndex             Tpm20 Nv Index
 * @param   AuthPolicy          Input Auth Policy
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS  EFIAPI TPM2ProcNVPolicyWithPHAuthNull
(
    UINT32                  NVIndex,
    TPMI_SH_POLICY          AuthPolicy
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    TPM2_PolicyNV_COMMAND   PolicyNvCmd;
    UINT8                   *Buffer = NULL;
    TPM2_PolicyNV_RESPONSE  Res;
    UINT32                  RespSize = 0;
    UINT8                   *AuthSizeAddr = NULL;

    do {
        TPMI_SH_POLICY  PolicyHandle = 0;
        UINT32          CmdSize = 0;

        PolicyHandle = SwapBytes32 (AuthPolicy);

        Buffer = (UINT8*)&PolicyNvCmd;

        PolicyNvCmd.Header.tag          = SwapBytes16( TPM_ST_SESSIONS );
        PolicyNvCmd.Header.paramSize    = SwapBytes32( sizeof(PolicyNvCmd) );
        PolicyNvCmd.Header.commandCode  = SwapBytes32( TPM_CC_PolicyNV );
        Buffer                          += sizeof(PolicyNvCmd.Header);

        PolicyNvCmd.authHandle          = SwapBytes32( TPM_RH_PLATFORM );
        Buffer                          += sizeof(UINT32);

        PolicyNvCmd.nvIndex             = SwapBytes32( NVIndex );
        Buffer                          += sizeof(UINT32);

        PolicyNvCmd.policySession       = PolicyHandle;
        Buffer                          += sizeof(UINT32);

        // Assume the first, the ph auth did not been setting, we just using the NULL PWS to access
        AuthSizeAddr                    = Buffer;
        Buffer                          += sizeof(UINT32);

        *(UINT32*)Buffer                = SwapBytes32(TPM_RS_PW);
        Buffer                          += sizeof(UINT32);

        *(UINT16*)Buffer                = SwapBytes16( 0 );
        Buffer                          += sizeof(UINT16);

        *(UINT8 *)Buffer                = 0x01;
        Buffer                          += sizeof(UINT8);

        *(UINT16*)Buffer                = SwapBytes16( 0 );
        Buffer                          += sizeof(UINT16);

        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr          = SwapBytes32( CmdSize );

        // TPM2B_OPERAND, the operand we detect the bit0 is set
        *(UINT16*)Buffer                = SwapBytes16( sizeof(UINT32) );
        Buffer                          += sizeof(UINT16);
        *(UINT32*)Buffer                = 0x00;             // A >= B, Just Binding for TPM NVRAM Authentication
        Buffer                          += sizeof(UINT32);

        // offset
        *(UINT16*)Buffer                = SwapBytes16( 0 );
        Buffer                          += sizeof(UINT16);

        // TPM_EO
        *(UINT16*)Buffer                = SwapBytes16( TPM_EO_UNSIGNED_GE  );
        Buffer                          += sizeof(UINT16);


        // Calc the command param size
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&PolicyNvCmd));
        PolicyNvCmd.Header.paramSize = SwapBytes32( CmdSize );

        RespSize = sizeof(Res);
    //    DEBUG(( DEBUG_INFO, "[%d]: TPM2_PolicyNV( ...)\n", __LINE__ ));
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&PolicyNvCmd, &RespSize, (UINT8 *)&Res);
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        if( TPM_RC_SUCCESS != Res.Header.responseCode )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM2_PolicyNV CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
            Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT ;
            break;
        }

    } while ( FALSE );

    if( EFI_ERROR(Status) )
    {
    }

    return Status;
}

/*
 * Tpm20 Process PolicySecret with NV auth handle
 *
 * @param   NVIndex             Tpm20 Nv Index
 * @param   NvAuthVal           NvIndex Auth Value
 * @param   NvAuthSize          NvIndex Auth Value Size
 * @param   SecretRef           Reference Secret
 * @param   SecretRefSize       Reference Secret Size
 * @param   AuthPolicy          Police handle
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS EFIAPI TPM2ProcNvScretPolicyWithPHAuthRAND
(
    UINT32                  NVIndex,
    UINT8                   *NvAuthVal,
    UINTN                   NvAuthSize,
    UINT8                   *SecretRef,
    UINTN                   SecretRefSize,
    TPMI_SH_POLICY          AuthPolicy
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_AUTH_SESSION            SessionHandle = 0;
    TPM2_POLICY_SECRET_COMMAND      Cmd;
    UINT8                           *Buffer = NULL;
    TPM2_POLICY_SECRET_RESPONSE     Res;
    UINT32                          RespSize = 0;
    UINT8                           *AuthSizeAddr = NULL;

    TPM2B_AUTH                      NewAuth;
    CONST UINT8*                    HashVectAddr[1];
    UINTN                           HashVectAddrLen[1];

    CONST UINT8*                    CpHashAddr[0x20];
    UINTN                           CpHashAddrLen[0x20];
    UINTN                           CpHashCount = 0;
    UINT8                           CpHashDigest[SHA256_DIGEST_SIZE];

    CONST UINT8*                    AuthHMACAddr[0x10];
    UINTN                           AuthHMACAddrLen[0x10];
    UINTN                           AuthHMACCount = 0;

    TPM2B_NV_PUBLIC                 NvPublic;
    TPM2B_NAME                      NvName;

    SetMem(&NvPublic, sizeof(NvPublic), 0);
    SetMem(&NvName, sizeof(NvName), 0);

    do
    {
        TPMI_SH_POLICY  PolicyHandle;
        UINT32          CmdSize = 0;
        UINT8           *AuthBuffer;

        Status = Tpm20NvReadPublic( NVIndex, &NvPublic, &NvName );
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        PolicyHandle = SwapBytes32 (AuthPolicy);
        // Use for get nonce size
        NonceCaller.size = SHA256_DIGEST_SIZE;
    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2StartAuthSession( TPM_SE_HMAC, ...)\n", __LINE__ ));
        Status = Tpm2StartAuthSession(
            TPM_SE_HMAC,
            &NonceCaller,
            &SessionHandle,
            &NonceTPM
        );
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        Buffer = (UINT8*)&Cmd;
        // Header
        Cmd.Header.tag              = SwapBytes16( TPM_ST_SESSIONS );
        Cmd.Header.paramSize        = SwapBytes32( sizeof(Cmd) );
        Cmd.Header.commandCode      = SwapBytes32( TPM_CC_PolicySecret );
        Buffer                      += sizeof(Cmd.Header);

        CpHashAddr[CpHashCount]     = (UINT8*)&Cmd.Header.commandCode;
        CpHashAddrLen[CpHashCount]  = sizeof(Cmd.Header.commandCode);
        ++CpHashCount;

        AuthHMACAddr[AuthHMACCount]     = (UINT8*)&CpHashDigest[0];
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;
        // authHandle
        Cmd.authHandle              = SwapBytes32( NVIndex );
        Buffer                      += sizeof(UINT32);

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        // policySession
        Cmd.policySession           = PolicyHandle;
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT32);
        Buffer                      += sizeof(UINT32);
        ++CpHashCount;

        // Authentic Session
        AuthSizeAddr                = Buffer;
        Buffer                      += sizeof(UINT32);
        // session handle
        *(UINT32*)Buffer            = SwapBytes32 (SessionHandle);
        Buffer                      += sizeof( UINT32 );
        // nonce field
        *(UINT16*)Buffer            = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                      += sizeof(UINT16);
        Status = Tpm2GetRandom( SHA256_DIGEST_SIZE, Buffer );
        if ( EFI_ERROR(Status) )
        {
            break;
        }
        AuthHMACAddr[AuthHMACCount]     = Buffer;
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;
        Buffer                          += SHA256_DIGEST_SIZE;
        //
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
        *(UINT16*)Buffer            = SwapBytes16(SHA256_DIGEST_SIZE);
        Buffer                      += sizeof(UINT16);

        // authorization
        AuthBuffer                  = Buffer;
        Buffer                      += SHA256_DIGEST_SIZE;

        // Calc the AuthParamSize
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr      = SwapBytes32( CmdSize );

        // NonceTPM, Empty Buffer.
        *(UINT16*)Buffer            = 0;
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        ++CpHashCount;
        Buffer                      += sizeof(UINT16);

        // CpHash, Empty Buffer.
        *(UINT16*)Buffer            = 0;
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        ++CpHashCount;
        Buffer                      += sizeof(UINT16);

        // policy Ref Size
        *(UINT16*)Buffer            = SwapBytes16( SHA256_DIGEST_SIZE );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        ++CpHashCount;
        Buffer                      += sizeof(UINT16);
        // policy Ref Auth
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = SHA256_DIGEST_SIZE;
        ++CpHashCount;
        HashVectAddr[0]     = SecretRef;
        HashVectAddrLen[0]  = SecretRefSize;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, Buffer );
        Buffer                      += SHA256_DIGEST_SIZE;

        // expiration
        *(UINT32*)Buffer            = SwapBytes32( 0 );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT32);
        ++CpHashCount;
        Buffer                      += sizeof(UINT32);

        // Calc the command param size
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
        Cmd.Header.paramSize = SwapBytes32( CmdSize );

        // Calc cpHash.
        SHA2_vector( CpHashCount, CpHashAddr, CpHashAddrLen, &CpHashDigest[0] );

        //Calc authHMAC
        NewAuth.size        = SHA256_DIGEST_SIZE;
        HashVectAddr[0]     = NvAuthVal;
        HashVectAddrLen[0]  = NvAuthSize;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, &NewAuth.buffer[0] );
        HMAC_SHA2_vector( &NewAuth.buffer[0], SHA256_DIGEST_SIZE, AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen, AuthBuffer );

        RespSize = sizeof(Res);
    //    DEBUG(( DEBUG_INFO, "[%d]: TPM_CC_PolicySecret( ...)\n", __LINE__ ));
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        if( TPM_RC_SUCCESS != Res.Header.responseCode )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM_CC_PolicySecret CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
            Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT ;
            break;
        }

    } while (FALSE);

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
 * Tpm20 Process PolicyNV with Platofmr auth randomize
 *
 * @param   NVIndex             Tpm20 Nv Index
 * @param   AuthPolicy          Input Auth Policy
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 *
 **/
EFI_STATUS  TPM2ProcNVPolicyWithPHAuthRAND
(
    UINT32                  NVIndex,
    UINT8                   *AuthVal,
    UINTN                   AuthSize,
    TPMI_SH_POLICY          AuthPolicy
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_AUTH_SESSION            SessionHandle = 0;
    TPM2_PolicyNV_COMMAND           Cmd;
    UINT8                           *Buffer = NULL;
    TPM2_PolicyNV_RESPONSE          Res;
    UINT32                          RespSize = 0;
    UINT8                           *AuthSizeAddr = NULL;
    TPM2B_AUTH                      NewAuth;
    CONST UINT8*                    HashVectAddr[1];
    UINTN                           HashVectAddrLen[1];

    CONST UINT8*                    CpHashAddr[0x10];
    UINTN                           CpHashAddrLen[0x10];
    UINTN                           CpHashCount = 0;
    UINT8                           CpHashDigest[SHA256_DIGEST_SIZE];

    CONST UINT8*                    AuthHMACAddr[0x10];
    UINTN                           AuthHMACAddrLen[0x10];
    UINTN                           AuthHMACCount = 0;

    TPM2B_NV_PUBLIC                 NvPublic;
    TPM2B_NAME                      NvName;

    SetMem(&NvPublic, sizeof(NvPublic), 0);
    SetMem(&NvName, sizeof(NvName), 0);

    do
    {
        TPMI_SH_POLICY  PolicyHandle = 0;
        UINT32          CmdSize = 0;
        UINT8           *AuthBuffer;

    //    DEBUG(( DEBUG_INFO, "[%d]: Tpm2NvReadPublic(...)\n", __LINE__ ));
        Status = Tpm20NvReadPublic( NVIndex, &NvPublic, &NvName );
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        //
        PolicyHandle = SwapBytes32 (AuthPolicy);
    //    DEBUG(( DEBUG_INFO, "[%d]: Enter Tpm2StartAuthSession( TPM_SE_HMAC, ...)\n", __LINE__ ));
        // Use for get nonce size
        NonceCaller.size = SHA256_DIGEST_SIZE;
        Status = Tpm2StartAuthSession(
            TPM_SE_HMAC,
            &NonceCaller,
            &SessionHandle,
            &NonceTPM
        );
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        Buffer = (UINT8*)&Cmd;

        Cmd.Header.tag              = SwapBytes16( TPM_ST_SESSIONS );
        Cmd.Header.paramSize        = SwapBytes32( sizeof(Cmd) );
        Cmd.Header.commandCode      = SwapBytes32( TPM_CC_PolicyNV );
        Buffer                      += sizeof(Cmd.Header);

        CpHashAddr[CpHashCount]     = (UINT8*)&Cmd.Header.commandCode;
        CpHashAddrLen[CpHashCount]  = sizeof(Cmd.Header.commandCode);
        ++CpHashCount;

        AuthHMACAddr[AuthHMACCount]     = (UINT8*)&CpHashDigest[0];
        AuthHMACAddrLen[AuthHMACCount]  = SHA256_DIGEST_SIZE;
        ++AuthHMACCount;

        Cmd.authHandle              = SwapBytes32( NVIndex );
        Buffer                      += sizeof(UINT32);

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        Cmd.nvIndex                 = SwapBytes32( NVIndex );
        Buffer                      += sizeof(UINT32);

        CpHashAddr[CpHashCount]     = &NvName.name[0];
        CpHashAddrLen[CpHashCount]  =  (UINTN)NvName.size;
        ++CpHashCount;

        Cmd.policySession           = PolicyHandle;
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT32);
        Buffer                      += sizeof(UINT32);
        ++CpHashCount;

        // Authentic Session
        AuthSizeAddr                = Buffer;
        Buffer                      += sizeof(UINT32);
        // session handle
        *(UINT32*)Buffer            = SwapBytes32 (SessionHandle);
        Buffer                      += sizeof( UINT32 );
        // nonce field
        *(UINT16*)Buffer            = SwapBytes16( SHA256_DIGEST_SIZE );
        Buffer                      += sizeof(UINT16);

        Status = Tpm2GetRandom( SHA256_DIGEST_SIZE, Buffer );
        if ( EFI_ERROR(Status) )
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
        *(UINT16*)Buffer            = SwapBytes16(SHA256_DIGEST_SIZE);
        Buffer                      += sizeof(UINT16);

        // authorization
    //    CopyMem( Buffer, &NewAuth.buffer[0], SHA256_DIGEST_SIZE);
        AuthBuffer                  = Buffer;
        Buffer                      += SHA256_DIGEST_SIZE;

        // Calc the AuthParamSize
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
        *(UINT32*)AuthSizeAddr      = SwapBytes32( CmdSize );

        // TPM2B_OPERAND, the operand we detect the bit0 is set
        *(UINT16*)Buffer            = SwapBytes16( sizeof(UINT32) );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        ++CpHashCount;
        Buffer                      += sizeof(UINT16);
        *(UINT32*)Buffer            = 0x00;             // A >= B, Just Binding for Authentication
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT32);
        Buffer                      += sizeof(UINT32);
        ++CpHashCount;

        // offset
        *(UINT16*)Buffer            = SwapBytes16( 0 );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;

        // TPM_EO
        *(UINT16*)Buffer            = SwapBytes16( TPM_EO_UNSIGNED_GE );
        CpHashAddr[CpHashCount]     = Buffer;
        CpHashAddrLen[CpHashCount]  = sizeof(UINT16);
        Buffer                      += sizeof(UINT16);
        ++CpHashCount;

        // Calc the command param size
        CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&Cmd));
        Cmd.Header.paramSize = SwapBytes32( CmdSize );

        // Calc cpHash.
        SHA2_vector( CpHashCount, CpHashAddr, CpHashAddrLen, &CpHashDigest[0] );

        //Calc authHMAC
        NewAuth.size        = SHA256_DIGEST_SIZE;
        HashVectAddr[0]     = AuthVal;
        HashVectAddrLen[0]  = AuthSize;
        SHA2_vector( 1, HashVectAddr, HashVectAddrLen, &NewAuth.buffer[0] );
        HMAC_SHA2_vector( &NewAuth.buffer[0], SHA256_DIGEST_SIZE, AuthHMACCount, AuthHMACAddr, AuthHMACAddrLen, AuthBuffer );

        RespSize = sizeof(Res);
    //    DEBUG(( DEBUG_INFO, "[%d]: TPM2_PolicyNV( ...)\n", __LINE__ ));
        Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&Cmd, &RespSize, (UINT8 *)&Res);
        if ( EFI_ERROR(Status) )
        {
            break;
        }

        if( TPM_RC_SUCCESS != Res.Header.responseCode )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Failed with TPM2_PolicyNV CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
            Status = SwapBytes32(Res.Header.responseCode) | MAX_BIT ;
            break;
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

/**
 * Function to Set Primary Policy with specific way
 *
 * @param   NVIndex         TPM NV Index
 * @param   NvAuthVal       TPM NV Auth Value
 * @param   NvAuthSize      TPM NV Auth Value Size
 * @param   CommandCode     TPM Policy Command Code
 * @param   SecretRef       BIOS Secure Rolling nonce
 * @param   SecuretRefSize  SecretRef size
 * @param   OutPolicyHdl    Output Policy Handle
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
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
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    TPMI_SH_POLICY      PolicyHandle;
    TPM2B_DIGEST        PolicyDigest;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TPM2SetPolicyWithPHAuthNull( ...)\n", __LINE__ ));

    do
    {
        DEBUG(( DEBUG_INFO, "[%d]: call TPM2GetInitialPolicy( ...)\n", __LINE__ ));
        Status = TPM2GetInitialPolicy(&PolicyHandle);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2GetInitialPolicy( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2ProcNvScretPolicyWithPHAuthRAND (...)\n"));
        Status = TPM2ProcNvScretPolicyWithPHAuthRAND (
                                NVIndex,
                                NvAuthVal,
                                NvAuthSize,
                                SecretRef,
                                SecretRefSize,
                                PolicyHandle
                            );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2ProcNvScretPolicyWithPHAuthRAND( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG(( DEBUG_INFO, "[%d]: call TPM2ProcNVPolicyWithPHAuthNull( ...)\n", __LINE__ ));
        Status = TPM2ProcNVPolicyWithPHAuthNull (NVIndex, PolicyHandle);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2ProcNVPolicyWithPHAuthNull( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2PolicyCommandCode (...)\n"));
        Status = TPM2PolicyCommandCode (PolicyHandle, CommandCode);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2PolicyCommandCode( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2PolicyGetDigest (...)\n"));
        Status = TPM2PolicyGetDigest( PolicyHandle, &PolicyDigest);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2PolicyGetDigest( ...) - %r\n", __LINE__, Status ));
            break;
        }

        Status = TPM2SetPrimaryPolicyWithPHAuthNull( &PolicyDigest );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on TPM2SetPrimaryPolicyWithPHAuthNull(...) - %r\n", __LINE__, Status));
            break;
        }

        *OutPolicyHdl = PolicyHandle;

    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        DEBUG(( DEBUG_INFO, "[%d]: TPM2FlushContext( ...)\n", __LINE__ ));
        Tpm2FlushContext( PolicyHandle );
    }

    return Status;
}

/**
 * Function to execute TPM 2.0 Get Policy Handle
 *
 * @param   PolicyHdl       See TPM 2.0 Spec structure
 * @param   TPM_CC          Policy Command Code
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2SimpleGetPolicyHandleWithPHAuthNull
(
    TPM_CC              PolicyCommandCode,
    TPMI_SH_POLICY      *PolicyHdl
)
{
    EFI_STATUS                      Status;
    TPM2B_NONCE                     NonceCaller;
    TPM2B_NONCE                     NonceTPM;
    TPMI_SH_POLICY                  PolicyHandle;
    TPM2_POLICY_SECRET_COMMAND      PolicySecretCmd;
    UINT8                           *Buffer = NULL;
    UINT32                          CmdSize = 0;
    TPM2_POLICY_SECRET_RESPONSE     Res;
    UINT32                          RespSize = 0;
    UINT8                           *AuthSizeAddr = NULL;
    TPM2B_DIGEST                    PolicyDigest;
    UINTN                           TmpVal = 0;
//#define TPM_CC_FieldUpgradeStartVendor   0x2000012F

    // Use for get nonce size
    NonceCaller.size = SHA256_DIGEST_SIZE;
    DEBUG(( DEBUG_INFO, "[%d]: Tpm2StartAuthSession( TPM_SE_POLICY, ...)\n", __LINE__ ));
    Status = Tpm2StartAuthSession(
        TPM_SE_POLICY,
        &NonceCaller,
        &PolicyHandle,
        &NonceTPM
    );
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Tpm2StartAuthSession - %r\n", __LINE__, Status));
        return Status;
    }

    Buffer = (UINT8*)&PolicySecretCmd;

    PolicySecretCmd.Header.tag          = SwapBytes16( TPM_ST_SESSIONS );
    PolicySecretCmd.Header.paramSize    = SwapBytes32( sizeof(PolicySecretCmd) );
    PolicySecretCmd.Header.commandCode  = SwapBytes32( TPM_CC_PolicySecret );
    Buffer                              += sizeof(PolicySecretCmd.Header);

    PolicySecretCmd.authHandle          = SwapBytes32( TPM_RH_PLATFORM );
    Buffer                              += sizeof(UINT32);

    PolicySecretCmd.policySession       = SwapBytes32 (PolicyHandle);
    Buffer                              += sizeof(UINT32);

    // Using the PH_NULL Auth Session
    AuthSizeAddr                    = Buffer;
    Buffer                          += sizeof(UINT32);

    *(UINT32*)Buffer                = SwapBytes32(TPM_RS_PW);
    Buffer                          += sizeof(UINT32);

    *(UINT16*)Buffer                = SwapBytes16( 0 );
    Buffer                          += sizeof(UINT16);

    *(UINT8 *)Buffer                = 0x01;             // continueSession
    Buffer                          += sizeof(UINT8);

    *(UINT16*)Buffer                = SwapBytes16( 0 );
    Buffer                          += sizeof(UINT16);

    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)AuthSizeAddr) - sizeof(UINT32);
    *(UINT32*)AuthSizeAddr          = SwapBytes32( CmdSize );

    // NonceTPM
    *(UINT16*)Buffer                = SwapBytes16 (NonceTPM.size);
    Buffer                          += sizeof(UINT16);
    CopyMem( Buffer, NonceTPM.buffer, (UINTN)NonceTPM.size );
    Buffer                          += (UINTN)NonceTPM.size ;

    // CpHash, Empty Buffer.
    *(UINT16*)Buffer                = SwapBytes16( 0 );
    Buffer                          += sizeof(UINT16);

    // policy Ref
    *(UINT16*)Buffer                = SwapBytes16( sizeof(UINT32) );
    Buffer                          += sizeof(UINT16);
    *(UINT32*)Buffer                = SwapBytes32( TPM_RH_PLATFORM );
    Buffer                          += sizeof(UINT32);

    // expiration
    *(UINT32*)Buffer                = SwapBytes32( 0 );
    Buffer                          += sizeof(UINT32);

    // Calc the command param size
    CmdSize = (UINT32)((UINTN)Buffer - (UINTN)(&PolicySecretCmd));
    PolicySecretCmd.Header.paramSize = SwapBytes32( CmdSize );

    RespSize = sizeof(Res);
    DEBUG(( DEBUG_INFO, "[%d]: TPM_CC_PolicySecret( ...)\n", __LINE__ ));
    Status = TpmTisSubmitCommand (CmdSize, (UINT8 *)&PolicySecretCmd, &RespSize, (UINT8 *)&Res);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    if( TPM_RC_SUCCESS == Res.Header.responseCode )
    {
    }
    else
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Failed with TPM_CC_PolicySecret CMD, Res:[%x]\n", __LINE__, SwapBytes32(Res.Header.responseCode) ));
        Status = SwapBytes32(Res.Header.responseCode) | (RETURN_STATUS)MAX_BIT ;
        return Status;
    }

    DEBUG(( DEBUG_INFO, "[%d]: TPM2PolicyCommandCode( ...)\n", __LINE__ ));
    TPM2PolicyCommandCode( PolicyHandle, PolicyCommandCode );

    TPM2PolicyGetDigest( PolicyHandle, &PolicyDigest);
    DEBUG(( DEBUG_INFO, "[%d]: Current PolicyDigest:", __LINE__));
    TmpVal = PolicyDigest.size;
    PrintBufMixChar( TmpVal, &PolicyDigest.buffer[0] );

    Status = TPM2SetPrimaryPolicyWithPHAuthNull( &PolicyDigest );
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: TPM2SetPrimaryPolicyWithPHAuthNull(...) - %r\n", __LINE__, Status));
        return Status;
    }

//    *PolicyHdl = SwapBytes32( PolicyHandle );
    *PolicyHdl = PolicyHandle;

    return Status;
}

/**
 * Function to Set Primary Policy with specific way
 *
 * @param   NVIndex         TPM NV Index
 * @param   NvAuthVal       TPM NV Auth Value
 * @param   NvAuthSize      TPM NV Auth Value Size
 * @param   CommandCode     TPM Policy Command Code
 * @param   SecretRef       BIOS Secure Rolling nonce
 * @param   SecuretRefSize  SecretRef size
 * @param   OutPolicyHdl    Output Policy Handle
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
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
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    TPMI_SH_POLICY      PolicyHandle;
    TPM2B_DIGEST        PolicyDigest;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TPM2GetPolicyWithPHAuthRAND( ...)\n", __LINE__ ));

    do
    {
        DEBUG ((DEBUG_INFO, "[%d]: call TPM2GetInitialPolicy( ...)\n", __LINE__ ));
        Status = TPM2GetInitialPolicy(&PolicyHandle);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2GetInitialPolicy( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2ProcNvScretPolicyWithPHAuthRAND (...)\n"));
        Status = TPM2ProcNvScretPolicyWithPHAuthRAND (
                                NVIndex,
                                NvAuthVal,
                                NvAuthSize,
                                SecretRef,
                                SecretRefSize,
                                PolicyHandle
                            );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2ProcNvScretPolicyWithPHAuthRAND( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2ProcNVPolicyWithPHAuthRAND (...)\n"));
        Status = TPM2ProcNVPolicyWithPHAuthRAND (
                                NVIndex,
                                NvAuthVal,
                                NvAuthSize,
                                PolicyHandle
                            );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail TPM2ProcNVPolicyWithPHAuthRAND( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2PolicyCommandCode (...)\n"));
        Status = TPM2PolicyCommandCode (PolicyHandle, CommandCode);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2PolicyCommandCode( ...) - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG ((DEBUG_INFO, " call TPM2PolicyGetDigest (...)\n"));
        Status = TPM2PolicyGetDigest( PolicyHandle, &PolicyDigest);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: TPM2PolicyGetDigest( ...) - %r\n", __LINE__, Status ));
            break;
        }

        *OutPolicyHdl = PolicyHandle;
    }while (FALSE);

    if (EFI_ERROR (Status))
    {
        DEBUG(( DEBUG_INFO, "[%d]: TPM2FlushContext( ...)\n", __LINE__ ));
        Tpm2FlushContext( PolicyHandle );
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
