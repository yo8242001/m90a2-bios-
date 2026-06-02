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

/** @file TpmUpdFwUpdAuxLib.c
    Implementation for TPM Firmware Update Library
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <Protocol/AdapterInformation.h>
#include "TpmUpdFwUpdInfo.h"
#include "Tpm12CommandLib.h"
#include "Tpm20.h"
#include "Tpm20CommandLib.h"
#include "Tpm20AuxLib.h"
#include "OemEfiAdpInfo.h"

#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
#endif

// {C0E41406-E199-4d19-BAA5-719A485B1D2B}
#define TPM_FWUPD_SET_INFORM_POLICY_GUID \
    { 0xc0e41406, 0xe199, 0x4d19, { 0xba, 0xa5, 0x71, 0x9a, 0x48, 0x5b, 0x1d, 0x2b } }

STATIC VOID                     *TpmFwUpdDummyProtocol = NULL;

#define TPM_BASE_ADDRESS        0xFED40000
#define TPM_Command_DBG         1

#pragma pack (push)
#pragma pack (1)

typedef struct _TPM_1_2_CMD_HEADER
{
    UINT16          Tag;
    UINT32          ParamSize;
    UINT32          Ordinal;
} TPM_1_2_CMD_HEADER;

typedef struct _TPM_1_2_RET_HEADER
{
    UINT16          Tag;
    UINT32          ParamSize;
    UINT32          RetCode;
} TPM_1_2_RET_HEADER;

#pragma pack (pop)


typedef
EFI_STATUS
(EFIAPI * EFI_TPM_PASS_THROUGH_TO_TPM)(
    IN VOID             *This,
    IN UINT32           TpmInputParamterBlockSize,
    IN UINT8            *TpmInputParamterBlock,
    IN UINT32           TpmOutputParameterBlockSize,
    IN UINT8            *TpmOutputParameterBlock
    );

typedef struct _EFI_TPMx_PROTOCOL
{
    VOID                            *Dummy1;
    VOID                            *Dummy2;
    VOID                            *Dummy3;
    EFI_TPM_PASS_THROUGH_TO_TPM     PassThroughToTpm12_20;
    VOID*                           Dummy5;
} EFI_TPMx_PROTOCOL;

/**
 * Function for Execute TPM 1.2/2.0 command protocol
 *
 * @param   CmdSize             The Input command buffer size
 * @param   InCmdBuf            The Input command buffer
 * @param   ResBuf              The out command buffer size
 * @param   OutResBuf           The out command buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  RETURN_DEVICE_ERROR Did not get any BIOS install TPM communication protocol
 * @retval  others              Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
 */
EFI_STATUS EFIAPI TpmTisSubmitCommand(
    IN      UINT32      CmdSize,
    IN      UINT8*      InCmdBuf,
    IN OUT  UINT32*     ResBuf,
    IN OUT  UINT8*      OutResBuf
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_TPMx_PROTOCOL   *TpmXProtocol = NULL;

#if defined(TPM_Command_DBG) && TPM_Command_DBG
    {
        TPM_1_2_CMD_HEADER      *pTpmCommonHdr = (TPM_1_2_CMD_HEADER*)InCmdBuf;

        DEBUG(( DEBUG_INFO, "TPM Command Buffer:" ));
        PrintBufMixChar( SwapBytes32(pTpmCommonHdr->ParamSize), InCmdBuf );
    }
#endif

    do
    {
        Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, (VOID**)&TpmXProtocol);
        if( !EFI_ERROR(Status) )
        {
            Status = TpmXProtocol->PassThroughToTpm12_20(
                                        TpmXProtocol,
                                        CmdSize,
                                        InCmdBuf,
                                        *ResBuf,
                                        OutResBuf );
            break;
        }

        Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, (VOID**)&TpmXProtocol);
        if( !EFI_ERROR(Status) )
        {
            Status = TpmXProtocol->PassThroughToTpm12_20(
                                        TpmXProtocol,
                                        CmdSize,
                                        InCmdBuf,
                                        *ResBuf,
                                        OutResBuf );
            break;
        }
        else
        {
            Status = RETURN_DEVICE_ERROR;
            break;
        }

    } while( FALSE );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "TPMx Transcat/Communicate Err - %r", Status));
    }
    else
    {
        TPM_1_2_RET_HEADER      *pTpmCommonHdr = (TPM_1_2_RET_HEADER*)OutResBuf;
        *ResBuf =  SwapBytes32(pTpmCommonHdr->ParamSize);
    }


#if defined(TPM_Command_DBG) && TPM_Command_DBG
    {
        TPM_1_2_RET_HEADER      *pTpmCommonHdr = (TPM_1_2_RET_HEADER*)OutResBuf;

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "TPM Execute Command Err - %r", Status));
            return Status;
        }

        DEBUG(( DEBUG_INFO, "TPM Response Buffer:" ));
        PrintBufMixChar( SwapBytes32(pTpmCommonHdr->ParamSize), OutResBuf );
    }
#endif

    return Status;
}

#pragma pack (push)
#pragma pack (1)

typedef struct _FW_UPD_MODE_RECORD
{
    EFI_GUID        FmpBinGuid;
    BOOLEAN         StartFwUpdMode;
} FW_UPD_MODE_RECORD;

#define TPMFWUPD_MODE_NAME      L"TpmFwUpdMode"

// {ED292D58-1ED2-422f-B685-7BCE8C69EDF2}
#define TPMFWUPD_MODE_GUID \
    { 0xed292d58, 0x1ed2, 0x422f, { 0xb6, 0x85, 0x7b, 0xce, 0x8c, 0x69, 0xed, 0xf2 } };


#pragma pack (pop)

/**
 * Set the Finish Flag after Update TPM FW
 *
 *
 * @retval  EFI_SUCCESS
 * @retval  others              return from gRT->SetVariable().
 */
EFI_STATUS EFIAPI FinishTpmFwUpdMode (
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                TpmFwUpdModeGuid = TPMFWUPD_MODE_GUID;

    Status = gRT->SetVariable (
                    TPMFWUPD_MODE_NAME,
                    &TpmFwUpdModeGuid,
                    0,
                    0,
                    NULL);

    DEBUG(( DEBUG_INFO, "[%d]: Enter FinishTpmFwUpdMode(...) - %r\n", __LINE__, Status ));

    return Status;
}

/**
 * Set the Fw Upd Current Status
 *
 * @param   StartTpmFwUpd       Boolean for Indicate the Start Firmware Update
 * @param   FmpBinGuid          Auxiliary for Indicate the current Internal binding binary GUID
 *
 * @retval  EFI_SUCCESS
 * @retval  others              return from function Set { gRT->SetVariable(), gRT->GetVariable() }
 */
EFI_STATUS EFIAPI SetTpmFwUpdMode (
    BOOLEAN         StartTpmFwUpd,
    EFI_GUID        *FmpBinGuid
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    FW_UPD_MODE_RECORD      TpmFwUpdModeBuffer;
    FW_UPD_MODE_RECORD      *TpmFwUpdModePtr = &TpmFwUpdModeBuffer;
    UINTN                   TpmFwUpdModeVarSize;
    UINT32                  TpmFwUpdModeAttributes = 0;
    EFI_GUID                TpmFwUpdModeGuid = TPMFWUPD_MODE_GUID;

    DEBUG(( DEBUG_INFO, "[%d]: Enter SetTpmFwUpdMode(...)\n", __LINE__  ));;

    do
    {
        SetMem( TpmFwUpdModePtr, sizeof(*TpmFwUpdModePtr), 0 );
        TpmFwUpdModeAttributes = 0;
        TpmFwUpdModeVarSize = sizeof(FW_UPD_MODE_RECORD);
        Status = gRT->GetVariable (
                        TPMFWUPD_MODE_NAME,
                        &TpmFwUpdModeGuid,
                        &TpmFwUpdModeAttributes,
                        &TpmFwUpdModeVarSize,
                        &TpmFwUpdModeBuffer);
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Did not get the Variable[%S]- %r\n", __LINE__, TPMFWUPD_MODE_NAME, Status ));
        }

        if( EFI_NOT_FOUND != Status )
        {
            // Delete to clear all attribute
            Status = gRT->SetVariable (
                            TPMFWUPD_MODE_NAME,
                            &TpmFwUpdModeGuid,
                            0,
                            0,
                            NULL);
            DEBUG(( DEBUG_INFO, "[%d]: Delete Variable[%S] - %r\n", __LINE__, TPMFWUPD_MODE_NAME, Status ));
            ASSERT_EFI_ERROR (Status);
        }

        if( FmpBinGuid )
        {
            CopyMem( &TpmFwUpdModePtr->FmpBinGuid, FmpBinGuid, sizeof(TpmFwUpdModePtr->FmpBinGuid) );
        }

        if( TRUE == StartTpmFwUpd )
        {
            TpmFwUpdModePtr->StartFwUpdMode = StartTpmFwUpd;
        }

        DEBUG(( DEBUG_INFO, "[%d]: FmpBinGuid[%g]\n", __LINE__, TpmFwUpdModePtr->FmpBinGuid ));
        DEBUG(( DEBUG_INFO, "[%d]: StartFwUpdMode[%s]\n", __LINE__, TpmFwUpdModePtr->StartFwUpdMode ? "TRUE" : "FALSE" ));

        TpmFwUpdModeAttributes = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
        TpmFwUpdModeVarSize = sizeof(FW_UPD_MODE_RECORD);
        Status = gRT->SetVariable (
                                    TPMFWUPD_MODE_NAME,
                                    &TpmFwUpdModeGuid,
                                    TpmFwUpdModeAttributes,
                                    TpmFwUpdModeVarSize,
                                    TpmFwUpdModePtr
                                    );
        DEBUG(( DEBUG_INFO, "[%d]: SetVariable(%S) - %r\n", __LINE__, TPMFWUPD_MODE_NAME, Status ));

    } while( FALSE );

    return Status;
}


/**
 * Get the Fw Upd Current Status
 *
 * @param   PreLoad             Retrieval the before loading binding binary GUID
 *
 * @retval  EFI_SUCCESS
 * @retval  EFI_NOT_FOUND       Did not get the before update status.
 * @retval  others              return from function Set { gRT->GetVariable() }
 */
EFI_STATUS EFIAPI IsTpmFwUpdMode(
    EFI_GUID* PreLoad
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    FW_UPD_MODE_RECORD      TpmFwUpdModeBuffer;
    FW_UPD_MODE_RECORD      *TpmFwUpdModePtr = &TpmFwUpdModeBuffer;
    UINTN                   TpmFwUpdModeVarSize;
    UINT32                  TpmFwUpdModeAttributes = 0;
    EFI_GUID                TpmFwUpdModeGuid = TPMFWUPD_MODE_GUID;

    DEBUG(( DEBUG_INFO, "[%d]: Enter IsTpmFwUpdMode( ... )\n", __LINE__  ));;

    do
    {
        TpmFwUpdModeAttributes = 0;
        TpmFwUpdModeVarSize = sizeof(FW_UPD_MODE_RECORD);
        Status = gRT->GetVariable (
                        TPMFWUPD_MODE_NAME,
                        &TpmFwUpdModeGuid,
                        &TpmFwUpdModeAttributes,
                        &TpmFwUpdModeVarSize,
                        &TpmFwUpdModeBuffer);
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. GetVariable(%S)- %r\n", __LINE__, TPMFWUPD_MODE_NAME, Status ));
            break;
        }

        if( PreLoad )
        {
            CopyMem( PreLoad, &TpmFwUpdModePtr->FmpBinGuid ,sizeof(*PreLoad) );
        }

        if( FALSE == TpmFwUpdModePtr->StartFwUpdMode )
        {
            Status = EFI_NOT_FOUND;
            break;
        }
    } while( FALSE );

    DEBUG(( DEBUG_INFO, "  IsTpmFwUpdMode - %r\n", Status ));
    if( PreLoad )
    {
        DEBUG(( DEBUG_INFO, "  PreLoad[%g]\n", PreLoad ));
    }

    return Status;
}

/**
 * Function for set the TPM20 PlatformAuth be empty buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  other           Status of function { GetAdapterPhAuthInfo(), TPM2ResetPhAuthEmpty(), FillAdapterPhAuth() }
 */
EFI_STATUS Tpm20ResetEmptyPlatformAuth()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT16          AuthSize = 64;
    UINT8           AuthVal[64];
    UINT32          CurrentPolicyCmdCode;
    UINT32          PolicyHandle;
    TPM2B_DIGEST    PolicyDigest;

    DEBUG(( DEBUG_INFO, "[%d]: Tpm20ResetEmptyPlatformAuth(...)\n", __LINE__));

    do {
        // Check does it Empty Platform Auth?
        Status = TPM2ResetPhAuthEmpty (0, NULL);
        if ( !EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "    Tpm20 current is Empty Platform Auth.\n", __LINE__));
            break;
        }

        // Check the Policy is belong to TPM Fw Update Command.
        AuthSize = sizeof (AuthVal);
        Status = GetAdapterPolicyAuthInfo ( &CurrentPolicyCmdCode, &AuthSize, AuthVal);
        if (!EFI_ERROR (Status))
        {
            // Current Policy already be set.
            // Here, we need to check does the policy is set by TpmFwUpd or set by others
            // For set by others, we will not reset the PH.
            if (TPM_CC_HierarchyChangeAuth == CurrentPolicyCmdCode)
            {
                Status = GetRtTpmFwUpdPolicyHndl (TPM_CC_HierarchyChangeAuth, &PolicyHandle);
                if (EFI_ERROR (Status))
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2SimpleGetPolicyHandleWithPHAuthNull(...) - %r\n", __LINE__, Status));
                    break;
                }

                Status = TPM2PolicyGetDigest (PolicyHandle, &PolicyDigest);
                if (EFI_ERROR (Status))
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2PolicyGetDigest(...) - %r\n", __LINE__, Status));
                    break;
                }

                if (0 == CompareMem (AuthVal, PolicyDigest.buffer, (UINTN)PolicyDigest.size))
                {
                    DEBUG(( DEBUG_INFO, "[%d]: Reset Platform Auth via Policy.\n", __LINE__));
                    Status = TPM2ChangePhAuthByPolicyHndl (PolicyHandle, 0, NULL);
                    if (EFI_ERROR (Status))
                    {
                        DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2ChangePhAuthByPolicyHndl(...) - %r\n", __LINE__, Status));
                        break;
                    }

                    DEBUG(( DEBUG_INFO, "    Success Reset Platform Auth via Policy.\n"));
                    break;
                }

                DEBUG(( DEBUG_INFO, "[%d]: Warring, the current Policy Digest is set by other Policy used.\n", __LINE__));
                break;
            }
        }
        // Else, it might have the security hole.
        // we just have a try to reset Ph empty buffer.
        else
        {
            if      (TPM_CC_HierarchyChangeAuth == IFX_TPM_FW_UPD_POLICY_CODE && !EFI_ERROR (IsIfxChip ()) ) {}
            else if (TPM_CC_HierarchyChangeAuth == NTC_TPM_FW_UPD_POLICY_CODE && !EFI_ERROR (IsNtcChip ()) ) {}
            else if (TPM_CC_HierarchyChangeAuth == ST_TPM_FW_UPD_POLICY_CODE && !EFI_ERROR (IsStChip ()) ) {}
            else if (TPM_CC_HierarchyChangeAuth == NTZ_TPM_FW_UPD_POLICY_CODE && !EFI_ERROR (IsNtzChip ()) ) {}
            else
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Secure Protect for TpmFwUpd PolicCode is not TPM_CC_HierarchyChangeAuth\n", __LINE__));
                break;
            }

            Status = GetRtTpmFwUpdPolicyHndl (TPM_CC_HierarchyChangeAuth, &PolicyHandle);
            if (EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2SimpleGetPolicyHandleWithPHAuthNull(...) - %r\n", __LINE__, Status));
                break;
            }

            Status = TPM2PolicyGetDigest (PolicyHandle, &PolicyDigest);
            if (EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2PolicyGetDigest(...) - %r\n", __LINE__, Status));
                break;
            }

            DEBUG(( DEBUG_INFO, "[%d]: Reset Platform Auth via Policy.\n", __LINE__));
            Status = TPM2ChangePhAuthByPolicyHndl (PolicyHandle, 0, NULL);
            if (!EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Success RsetPlatform to Empty Buffer - %r\n", __LINE__, Status));
                break;
            }
        }

        // Get the PlatformAuth Value
        AuthSize = sizeof (AuthVal);
        Status = GetAdapterPhAuthInfo( &AuthSize, AuthVal );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. GetAdapterPhAuthInfo(...) - %r\n", __LINE__, Status));
            break;
        }

        if( AuthSize )
        {
            DEBUG(( DEBUG_INFO, "[%d]: AuthSize[%x]\n", __LINE__, AuthSize ));
            Status = TPM2ResetPhAuthEmpty( AuthSize, AuthVal );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TpmResetPhAuthEmpty(...) - %r\n", __LINE__, Status));
                break;
            }

            Status = FillAdapterPhAuth( 0, NULL );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. FillAdapterPhAuth(...) - %r\n", __LINE__, Status));
                break;
            }
        }
        else
        {
            Status = EFI_INVALID_PARAMETER;
            break;
        }

    } while(0);

    return Status;
}

/**
 * The function that process TPM Device Update Process
 *
 * @param ImageBuf                  Pointer of Setup file browser choose file data buffer
 * @param ImageSize                 File data buffer size
 *
 * @retval EFI_SUCCESS              Function Success.
 * @retval others                   Status of function { SetIfxTpmFwUpdProc(), SetNtcTpmFwUpdProc(), SetStTpmFwUpdProc() }
 */
EFI_STATUS EFIAPI SetTpmFwUpdProc( UINT8* ImageBuf, UINTN ImageSize  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    BOOLEAN                     LoadIntBindFmpDrv = DEFAULT_EZFMPOPT_DEFAULT_DRV_LOAD;      // Default did not load Internal binary.

    do
    {
        Status =  SetIfxTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status =  SetNtcTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status =  SetStTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

        Status =  SetNtzTpmFwUpdProc( ImageBuf, ImageSize, LoadIntBindFmpDrv );
        if( !EFI_ERROR(Status) )
        {
            break;
        }

    } while(FALSE);

    return Status;
}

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
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CHAR8                           DefaultSecret[sizeof (CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret))];
    UINT8                           AuthVal[64];
    UINTN                           AuthValSize;
    UINT8                           RollNonce[TPM_FWUPD_ONTTIME_POLICY_NONCE_SIZE];
    EFI_GUID                        TpmFwUpdOneTimeNonceGuid = TPM_FWUPD_ONETIME_POLICY_NONCE_GUID;
    UINTN                           RollNonceSize;

    do
    {
        DEBUG(( DEBUG_INFO, "[%d]: Get TPM Policy by TPM FW set Secure roll nonce.\n\r", __LINE__));

        gBS->SetMem (DefaultSecret, sizeof(DefaultSecret), 0);
        gBS->CopyMem (DefaultSecret, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret));
        AuthValSize = CopyAuthVal32( AuthVal, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret) );

        RollNonceSize = sizeof(RollNonce);
        Status = gRT->GetVariable ( TPM_FWUPD_ONETIME_POLICY_NAME,
                                    &TpmFwUpdOneTimeNonceGuid,
                                    NULL,
                                    &RollNonceSize,
                                    RollNonce);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on GetVariable(%S) - %r\n", __LINE__, TPM_FWUPD_ONETIME_POLICY_NAME, Status));
            break;
        }

        // Get the Correct Policy with Authentication.
        Status = TPM2GetPolicyWithPHAuthRAND(
                            TPM20_FWUPD_Policy_NVIdx,
                            AuthVal,
                            AuthValSize,
                            PolicyCommandCode,
                            RollNonce,
                            RollNonceSize,
                            PolicyHdl
                        );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on TPM2GetPolicyWithPHAuthRAND(...) - %r\n", __LINE__, Status));
            break;
        }
    } while (FALSE);

    return Status;
}

EFI_STATUS TPM2_DefStorage()
{
    EFI_STATUS      Status;
    TPMA_NV         attributes;
    UINT8           Tpm2PrivBuf[TPM20_FWUPD_Policy_NVSize];
    CHAR8           DefaultSecret[sizeof (CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret) )];
    UINT8           AuthVal[64];
    UINTN           AuthValSize;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TPM2_DefStorage(...)\n", __LINE__));

    gBS->SetMem (DefaultSecret, sizeof(DefaultSecret), 0);
    gBS->CopyMem (DefaultSecret, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret));

    gBS->SetMem( &attributes, sizeof(attributes), 0 );
    attributes.TPMA_NV_PLATFORMCREATE = 1;
    attributes.TPMA_NV_PPREAD = 1;
    attributes.TPMA_NV_PPWRITE = 1;
    attributes.TPMA_NV_NO_DA = 1;
    attributes.TPMA_NV_AUTHREAD = 1;
    attributes.TPMA_NV_AUTHWRITE = 1;

    AuthValSize = CopyAuthVal32( AuthVal, DefaultSecret, sizeof(DefaultSecret) );

    Status = DefineTpm2NVWithPWS(
            TPM20_FWUPD_Policy_NVIdx,
            sizeof(Tpm2PrivBuf),
            attributes,
            AuthVal,
            AuthValSize,
            NULL,
            0
            );
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "[%d]: Err, DefineTpm2NVWithPWS(...) - %r\n", __LINE__, Status));
        ASSERT_EFI_ERROR( Status );
        return Status;
    }

    // Initial default value.
    gBS->SetMem( Tpm2PrivBuf, sizeof(Tpm2PrivBuf), 0 );
//    Tpm2PrivBuf[0] = 0x01;

    Status = TPM2NVWriteWithSession (
                    TPM20_FWUPD_Policy_NVIdx,
                    AuthVal,
                    AuthValSize,
                    sizeof(Tpm2PrivBuf),
                    Tpm2PrivBuf
                    );
//    Status = SetTPMNVIdxData( TPM20_FWUPD_Policy_NVIdx, sizeof(Tpm2PrivBuf), Tpm2PrivBuf );
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "[%d]: Err, TPM2NVWriteWithSession(...)  - %r\n", __LINE__, Status));
        ASSERT_EFI_ERROR( Status );
    }

    return Status;
}

EFI_STATUS  TPM2_ChkDefNVListAndCreate()
{
    EFI_STATUS      Status;
    UINTN           Idx;
    TPML_HANDLE     ChkNvList;
    BOOLEAN         FoundDefTpmNVIdx = FALSE;
    UINT8           Tpm2PrivBuf[TPM20_FWUPD_Policy_NVSize];
    CHAR8           DefaultSecret[sizeof (CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret) )];
    UINT8           AuthVal[64];
    UINTN           AuthValSize;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TPM2_ChkDefNVListAndCreate(...)\n", __LINE__));

    gBS->SetMem (DefaultSecret, sizeof(DefaultSecret), 0);
    gBS->CopyMem (DefaultSecret, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret));
    AuthValSize = CopyAuthVal32( AuthVal, DefaultSecret, sizeof(DefaultSecret) );

    do
    {
        Status = Tpm2GetCapabilityNVList( &ChkNvList );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Err, Tpm2GetCapabilityNVList(...)  - %r\n", __LINE__, Status));
            break;
        }

        for( Idx=0; Idx < ChkNvList.count; ++Idx )
        {
            DEBUG(( DEBUG_INFO, "  ChkTpm20NvList[%d]: 0x%08x\n", __LINE__, ChkNvList.handle[Idx] ));
            if( TPM20_FWUPD_Policy_NVIdx == ChkNvList.handle[Idx] )
            {
                DEBUG(( DEBUG_INFO, "  TPM2NVReadWithSession(...), NvIndex[0x%x]\n", TPM20_FWUPD_Policy_NVIdx));
                Status = TPM2NVReadWithSession (
                                TPM20_FWUPD_Policy_NVIdx,
                                AuthVal, AuthValSize,
                                sizeof (Tpm2PrivBuf),
                                Tpm2PrivBuf
                                );
                if ( !EFI_ERROR(Status))
                {
                    FoundDefTpmNVIdx = TRUE;
                    break;
                }

                DEBUG(( DEBUG_INFO, "  Tpm20NvUndefineSpaceWithPhNull(...), NvIndex[0x%x]\n", TPM20_FWUPD_Policy_NVIdx));
                Status = Tpm20NvUndefineSpaceWithPhNull (TPM20_FWUPD_Policy_NVIdx);
                if (EFI_ERROR (Status))
                {
                    DEBUG(( DEBUG_INFO, "[%d]: Error, Can not delete TPM NVIndex [0x%x] - %r\n", __LINE__, TPM20_FWUPD_Policy_NVIdx, Status ));
                    ASSERT_EFI_ERROR (Status);
                }

            }
        }

        if( FALSE == FoundDefTpmNVIdx )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Waring, Did not find the System Define TPM20 NVIdx\n", __LINE__ ));
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: Find Default Policy TPM20 NVIdx, Success\n", __LINE__ ));
            break;
        }

        Status = TPM2_DefStorage();
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2_DefStorage(...) - %r\n", __LINE__, Status ));
            ASSERT_EFI_ERROR (Status);
        }

    } while(FALSE);

    return Status;
}

EFI_STATUS  SetTpmFwUpdPolicy(
    UINT32      TpmVenderCommandCode
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Tpm20PolicyHandle = 0;
    CHAR8               DefaultSecret[sizeof (CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret))];
    UINT8               AuthVal[64];
    UINTN               AuthValSize;
    static BOOLEAN      Initialize = FALSE;
    TPM2B_DIGEST        PolicyDigest;
    UINT32              CurrentPolicyCmdCode;
    UINT8               RollNonce[TPM_FWUPD_ONTTIME_POLICY_NONCE_SIZE];
    EFI_GUID            TpmFwUpdOneTimeNonceGuid = TPM_FWUPD_ONETIME_POLICY_NONCE_GUID;

    DEBUG(( DEBUG_INFO, "[%d]: Enter SetTpmFwUpdPolicy(...), TpmVenderCommandCode[0x%08x]\n", __LINE__, TpmVenderCommandCode));

    do
    {
        // 1. Check Does it belong to TPM 2.0 .. OK
        // 2. Check the TPM Vender, it may use different CommandCode or Policy, .. Testing ...
        // 3. Set the PrimaryPolicy .. OK
        // 4. Set the Adaptor Info for PHPolicy, ... OK.
        if (TRUE == Initialize)
        {
            break;
        }

        // Does platform auth been empty buffer
        Status = TPM2ResetPhAuthEmpty (0, NULL);
        if ( EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d] Warring, TPM 20 Platofmr Auth is not empty buffer.\n", __LINE__));
            break;
        }

        PolicyDigest.size = sizeof (PolicyDigest.buffer);
        Status = GetAdapterPolicyAuthInfo ( &CurrentPolicyCmdCode, &PolicyDigest.size, PolicyDigest.buffer);
        if (!EFI_ERROR (Status))
        {
            // Current Policy already be set.
            if (TPM_CC_HierarchyChangeAuth == CurrentPolicyCmdCode)
            {
                break;
            }
        }

        Status = Tpm2GetRandom ( sizeof(RollNonce), RollNonce);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on Tpm2GetRandom(...) - %r\n", __LINE__, Status));
            break;
        }

        gBS->SetMem (DefaultSecret, sizeof(DefaultSecret), 0);
        gBS->CopyMem (DefaultSecret, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret));
        AuthValSize = CopyAuthVal32( AuthVal, CONVERT_TO_WSTRING (TPM20_FWUPD_Policy_NVInnerSecret), sizeof(DefaultSecret) );

        Status = TPM2SetPolicyWithPHAuthNull (
                        TPM20_FWUPD_Policy_NVIdx,
                        AuthVal,
                        AuthValSize,
                        TpmVenderCommandCode,
                        RollNonce,
                        sizeof(RollNonce),
                        &Tpm20PolicyHandle
                        );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2SetPolicyWithPHAuthNull(...) - %r\n", __LINE__, Status));
            break;
        }

        // Save the RollNonce in BIOS NVRAM
        Status = gRT->SetVariable (
                                    TPM_FWUPD_ONETIME_POLICY_NAME,
                                    &TpmFwUpdOneTimeNonceGuid,
                                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                    sizeof(RollNonce),
                                    RollNonce
                                    );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: SetVariable(%S) - %r\n", __LINE__, TPM_FWUPD_ONETIME_POLICY_NAME, Status ));
            break;
        }


        DEBUG ((DEBUG_INFO, "[%d]: TPM2PolicyGetDigest (...)\n", __LINE__));
        Status = TPM2PolicyGetDigest( Tpm20PolicyHandle, &PolicyDigest);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2PolicyGetDigest( ...) - %r\n", __LINE__, Status ));
            break;
        }

        Status = FillAdapterPolicyAuth (TpmVenderCommandCode, PolicyDigest.size, &PolicyDigest.buffer[0]);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on FillAdapterPolicyAuth( ...) - %r\n", __LINE__, Status ));
            // break;
        }

        Initialize = TRUE;

    } while (FALSE);

    if( Tpm20PolicyHandle )
    {
        DEBUG(( DEBUG_INFO, "[%d]: TPM2FlushContext( ...)\n", __LINE__ ));
        Tpm2FlushContext( Tpm20PolicyHandle );
    }

    return Status;
}

VOID EFIAPI PrepareTPMFirmwareUpdPolicy(
    EFI_EVENT       Ev,
    VOID            *Ctx
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    VOID                *DummyProtocol = NULL;
    UINT32              TpmFwUpdCommandCode = TPM_CC_FieldUpgradeStart;
    EFI_GUID            TpmFwUpdSetInformPolicyGuid = TPM_FWUPD_SET_INFORM_POLICY_GUID;
    EFI_HANDLE          handle = NULL;


    DEBUG(( DEBUG_INFO, "[%d]: Enter PrepareTPMFirmwareUpdPolicy(...)\n", __LINE__));

    do
    {
        Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on PrepareTPMFirmwareUpdPolicy - %r(...)\n", __LINE__, Status));
            break;
        }

        Status = gBS->LocateProtocol ( &TpmFwUpdSetInformPolicyGuid, NULL, &DummyProtocol);
        if (!EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Success. TPM FW Upd Policy already been Set - %r(...)\n", __LINE__, Status));
            break;
        }

        Status = TPM2_ChkDefNVListAndCreate();
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on TPM2_ChkDefNVListAndCreate(...) - %r\n", __LINE__, Status));
            break;
        }

        // Identify for different vender pass different CommandCode
        if (!EFI_ERROR (IsIfxChip ()) )
        {
            TpmFwUpdCommandCode = IFX_TPM_FW_UPD_POLICY_CODE;
        }
        else if (!EFI_ERROR (IsNtcChip ()) )
        {
            TpmFwUpdCommandCode = NTC_TPM_FW_UPD_POLICY_CODE;
        }
        else if (!EFI_ERROR (IsStChip ()) )
        {
            TpmFwUpdCommandCode = ST_TPM_FW_UPD_POLICY_CODE;
        }
        else if (!EFI_ERROR (IsNtzChip ()) )
        {
            TpmFwUpdCommandCode = NTZ_TPM_FW_UPD_POLICY_CODE;
        }
        else
        {
            // Error for Identify the TPM Chip.
            Status = EFI_NOT_FOUND;
            DEBUG(( DEBUG_INFO, "[%d]: Error for Identify TPM Support Chip(...) - %r\n", __LINE__, Status));
        }

        Status = SetTpmFwUpdPolicy (TpmFwUpdCommandCode);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on SetTpmFwUpdPolicy(...) - %r\n", __LINE__, Status));
            break;
        }

        // Install the TPM Fw Upd Policy Inform Protocol
        Status = gBS->InstallProtocolInterface( &handle, &TpmFwUpdSetInformPolicyGuid, EFI_NATIVE_INTERFACE, &TpmFwUpdDummyProtocol );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Fail on SetTpmFwUpdPolicy(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    if (EFI_ERROR (Status))
    {
        // Do something ...
    }

    gBS->CloseEvent(Ev);

    return;
}

/**
 *
 * The constructor function done the initial constructor.
 *
 * @param  ImageHandle   The firmware allocated handle for the EFI image.
 * @param  SystemTable   A pointer to the EFI System Table.
 *
 * @retval EFI_SUCCESS   The constructor always returns EFI_SUCCESS.
 *
**/
EFI_STATUS
EFIAPI
TpmFmpFwUpdLibConstructor (
  IN      EFI_HANDLE                ImageHandle,
  IN      EFI_SYSTEM_TABLE          *SystemTable
  )
{
  EFI_STATUS            Status;
  VOID                  *DummyProtocol = NULL;
  EFI_EVENT             TpmFwPolicyEvent;
  EFI_GUID              BdsConnectDriversProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;
  static VOID           *TpmFwPolicyReg = NULL;

  do
  {
      // Install the OEM BIOS Adapter Info Protocol
      Status = InstallOemPhAuthPolicyAdpProtocol();
      if( EFI_ERROR(Status) )
      {
          DEBUG(( DEBUG_ERROR, "[%d]: Err InstallOemPhAuthPolicyAdpProtocol(...) - %r\n", __LINE__, Status));
          break;
      }

    // Prepare for TPM Fw Update Policy
    Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
    if (EFI_ERROR (Status))
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Register TPM 2.0 Protocol for Prepare TPM Fw Update Policy\n", __LINE__ ));
        Status = gBS->CreateEvent( EVT_NOTIFY_SIGNAL,
                                   TPL_CALLBACK, PrepareTPMFirmwareUpdPolicy, NULL, &TpmFwPolicyEvent );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err CreateEvent(PrepareTPMFirmwareUpdPolicy) - %r\n", __LINE__, Status));
            break;
        }

        Status = gBS->RegisterProtocolNotify( &BdsConnectDriversProtocolGuid, TpmFwPolicyEvent, &TpmFwPolicyReg );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. RegisterProtocolNotify(BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID) - %r\n", __LINE__, Status));
            break;
        }
    }
    else
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Call PrepareTPMFirmwareUpdPolicy(...)\n", __LINE__ ));
        PrepareTPMFirmwareUpdPolicy (NULL, NULL);
    }
  } while( FALSE );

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
