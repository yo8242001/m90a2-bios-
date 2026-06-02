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

/** @file Tpm20OemChgPHAuth.c
  TPM 2.0 E-Link for TCG SetPlatformAuth
**/

#include <AmiTcg/TrEEProtocol.h>
#include <Protocol/TcgPlatformSetupPolicy.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#if defined(TCG2_VERSION) && TCG2_VERSION > 9
#include <AmiTcg/AmiTpmStatusCodes.h>
#endif
#include "Tpm20.h"
#include <Protocol/AdapterInformation.h>
#include "OemEfiAdpInfo.h"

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

EFI_GUID gEfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

// The function is make use the TCG2 GetRandom function, not the EZFMP Implement
EFI_STATUS Tpm2GetRandom(
    UINTN                   AuthSize,
    UINT8*                  pOutBuf
);

EFI_STATUS
EFIAPI
Tpm2HierarchyChangeAuth (
    IN TPMI_RH_HIERARCHY_AUTH       AuthHandle,
#if defined(TCG2_VERSION) && TCG2_VERSION >= 9
    IN TPMS_AUTH_COMMAND            *AuthSession,
#else
    IN TPMS_AUTH_SESSION_COMMAND    *AuthSession,
#endif
    IN TPM2B_AUTH                   *NewAuth
);

VOID PrintBufMixChar(
    UINTN           BufSize,
    CONST UINT8*    Buffer
)
{
    UINTN           Idx;
    UINT8           LineBuf[0x10];
    UINT8           LineBuf2[0x11];
    UINTN           Remainder;

    DEBUG(( DEBUG_INFO, "\n"));
    gBS->SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);

    for( Idx = 0; Idx<BufSize; ++Idx )
    {
        LineBuf[ Idx%0x10 ] = Buffer[Idx];

        if( Buffer[Idx] > 0x1F && Buffer[Idx] < 0x7F )
            LineBuf2[ Idx%0x10 ] = Buffer[Idx];
        else
            LineBuf2[ Idx%0x10 ] = '.';

        if( 0x0F == Idx % 0x10 )
        {
            DEBUG(( DEBUG_INFO, " "));
            for( Remainder=0; Remainder < 0x10; ++Remainder )
            {
                DEBUG(( DEBUG_INFO, " %02x", (UINTN)LineBuf[Remainder] ));
            }
            DEBUG(( DEBUG_INFO, " | " ));
            for( Remainder=0; Remainder < 0x10; ++Remainder )
            {
                DEBUG(( DEBUG_INFO, "%c", (UINTN)LineBuf2[Remainder] ));
            }
            DEBUG(( DEBUG_INFO, "\n"));
            gBS->SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);
        }
    }

    Remainder = Idx % 0x10;

    if( Remainder )
    {
        DEBUG(( DEBUG_INFO, " "));
        for( Idx=0; Idx<Remainder; ++Idx)
        {
            DEBUG(( DEBUG_INFO, " %02x", (UINTN)LineBuf[Idx] ));
        }
        for( ; Idx%0x10; ++Idx )
        {
            DEBUG(( DEBUG_INFO, "   "));
        }
        DEBUG(( DEBUG_INFO, " | " ));
        for( Idx=0; Idx<Remainder; ++Idx)
        {
            DEBUG(( DEBUG_INFO, "%c", (UINTN)LineBuf2[Idx] ));
        }
        DEBUG(( DEBUG_INFO, "\n"));
    }
}

/**
 * Implement the E-Link for TCG2 ChangePlatformAuth
 *
 * @return  VOID
 */
VOID OemEzChgPHAuth(void)
{
    TPM2B_AUTH                        NewAuth;
    TCG_PLATFORM_SETUP_PROTOCOL       *ProtocolInstance = NULL;
    EFI_GUID                          Policyguid = TCG_PLATFORM_SETUP_POLICY_GUID;
    static UINT32                     HashPolicysize = 0xFFFFFFFF;
    EFI_STATUS                        Status;

#if (defined(TPM2_DISABLE_PLATFORM_HIERARCHY_RANDOMIZATION) && (TPM2_DISABLE_PLATFORM_HIERARCHY_RANDOMIZATION == 1))
    Status = gBS->LocateProtocol (&Policyguid,  NULL, &ProtocolInstance);
    if (!EFI_ERROR (Status))
    {
        if(ProtocolInstance->ConfigFlags.Reserved3 == 0)
        {
            DEBUG(( DEBUG_INFO, "DisablePhRandomization has been set. Returning\n"));
            return;
        }
    }
#endif

    DEBUG(( DEBUG_INFO, "[%d]: Setting PhRandomization, OemEzChgPHAuth(...)\n", __LINE__));

    // have a Initial Value of Size Buffer.
    NewAuth.size = 64;
    Status = GetAdapterPhAuthInfo( &NewAuth.size, NewAuth.buffer );
    if( !EFI_ERROR(Status) )
    {
        if( 0 != NewAuth.size )
        {
            DEBUG(( DEBUG_INFO, "[%d]: The PH have already setting\n", __LINE__));
            return;
        }
    }

    if(HashPolicysize == 0xFFFFFFFF)
    {
        //
        //  The changed is for Old TCG2_9 Before, there might have some structure loss.
        //
#if defined(TCG2_VERSION) && TCG2_VERSION > 9
        Status = gBS->LocateProtocol (&Policyguid,  NULL, &ProtocolInstance);
        if (EFI_ERROR (Status))
        {
            //use default SHA1 size
            HashPolicysize = SHA1_DIGEST_SIZE;
        }
        else
        {
            if(ProtocolInstance->ConfigFlags.Tcg2SpecVersion == TCG2_PROTOCOL_SPEC_TCG_1_2)
            {
                HashPolicysize = SHA1_DIGEST_SIZE;
            }
            else if(ProtocolInstance->ConfigFlags.Tcg2SpecVersion == TCG2_PROTOCOL_SPEC_TCG_2)
            {
                HashPolicysize = SHA256_DIGEST_SIZE;
            }
        }
#else
        HashPolicysize = SHA256_DIGEST_SIZE;
#endif
    }

    NewAuth.size = HashPolicysize;

    Tpm2GetRandom(
        NewAuth.size,
        &NewAuth.buffer[0]
    );

    Status = Tpm2HierarchyChangeAuth (TPM_RH_PLATFORM, NULL, &NewAuth);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err. Tpm2HierarchyChangeAuth(...) -%r\n", __LINE__,Status ));
    }
    else
    {
        DEBUG(( DEBUG_INFO, "[%d]: The PH Auth Value:", __LINE__));
        PrintBufMixChar( (UINTN)NewAuth.size,  &NewAuth.buffer[0] );
        FillAdapterPhAuth( NewAuth.size, &NewAuth.buffer[0] );
    }
#if defined(TCG2_VERSION) && TCG2_VERSION > 9
    TpmDxeReportStatusCode(EFI_PROGRESS_CODE, AMI_SPECIFIC_TPM_2_0_PH_RANDOMIZED | EFI_SOFTWARE_DXE_BS_DRIVER);
#endif
    return;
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
