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

/** @file TpmEsrtFmpUpdEntry.c
    C Source file of main entry point
**/
#include <Token.h>
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>
#include <Library/PrintLib.h>
#include <Protocol/EsrtManagement.h>
#include <Protocol/FirmwareManagement.h>
#include <Protocol/FirmwareVolume2.h>
// Do not changed the scope +>
#if !defined(GUID_VARIABLE_DECLARATION)
#define GUID_VARIABLE_DECLARATION(a,b)
#define UNDEF_INNER_GUID_VARIABLE_DECLARATION
#endif
#include <Protocol/AmiDigitalSignature.h>
#if defined(UNDEF_INNER_GUID_VARIABLE_DECLARATION)
#undef GUID_VARIABLE_DECLARATION
#undef UNDEF_INNER_GUID_VARIABLE_DECLARATION
#endif
// End for "Do not changed the scope" <+
#include <Guid/FmpCapsule.h>
#include <Guid/CapsuleVendor.h>
#if defined(TPM_UPD_USE_AMI_REFLASH_PROTOCOL) && TPM_UPD_USE_AMI_REFLASH_PROTOCOL == 1
#include <Protocol/AmiReflashProtocol.h>
#include <Setup.h>
#endif
#include "TpmEsrtFmpUpd.h"
#include "../TpmFmpDrv/TpmFmpUefiDrv.h"

#ifndef SHA256_DIGEST_SIZE
#define SHA256_DIGEST_SIZE  32
#endif

//
// Global Define
//

EFI_GUID            gTpmFmpEsrtClassGuid = TPM_FMP_IMAGE_ID_GUID;

EFI_GUID            *gEstrSupportTbl[] = {
                                &gTpmFmpEsrtClassGuid
                                };
#if !defined (W8_SCREEN_IMAGE_CAPSULE_GUID)
#define W8_SCREEN_IMAGE_CAPSULE_GUID \
    { 0x3b8c8162, 0x188c, 0x46a4, 0xae, 0xc9, 0xbe, 0x43, 0xf1, 0xd6, 0x56, 0x97 }
#endif

#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
#endif

EFI_GUID            gWinOsScreenImageCapsuleGuid= W8_SCREEN_IMAGE_CAPSULE_GUID;

#if defined(TPM_UPD_USE_AMI_REFLASH_PROTOCOL) && TPM_UPD_USE_AMI_REFLASH_PROTOCOL == 1

//
// Declaration for Inner function
//
typedef struct __TPM_FW_UPD_REFLASH_INFO {
    UINT8                   *TpmUpdateImg;
    UINTN                   TpmUpdateImgSize;
    W8_IMAGE_CAPSULE        *pWinImageCapsule;
    EFI_REFLASH_PROTOCOL    TpmFwUpdReflashProtocol;
} TPM_FW_UPD_REFLASH_INFO;

EFI_STATUS EFIAPI TpmFwUpdateSetupCallback(
    EFI_REFLASH_PROTOCOL    *This
);

EFI_STATUS EFIAPI GetDisplayImage(
    EFI_REFLASH_PROTOCOL    *This,
    UINTN                   *CoordinateX,
    UINTN                   *CoordinateY,
    VOID                    **ImageAddress
);

TPM_FW_UPD_REFLASH_INFO     gTpmFwUpdReFlashInst = { 0 };   // Initialize all 0
#endif

typedef
EFI_STATUS
(EFIAPI * AMI_TCG2_DXE_FUNCTION_OVERRIDE)(
);

typedef struct _AMI_TCG2_DXE_FUNCTION_OVERRIDE_PROTOCOL
{
    AMI_TCG2_DXE_FUNCTION_OVERRIDE   Function;
} AMI_TCG2_DXE_FUNCTION_OVERRIDE_PROTOCOL;


/**
 * Correct the TPM20 Shutdown Command
 *
 * @param   ev                  non use
 * @param   ctx                 non use.
 *
 * @retval  EFI_SUCCESS         Function Success or un-necessary.
 * @retval  others              Status of function { }.
 */
VOID
EFIAPI
TPM20ResetShutdown(
    IN EFI_EVENT ev,
    IN VOID      *ctx )
{
    EFI_STATUS              Status;
    CHAR16                  CapsuleNameBuffer[30];
    EFI_PHYSICAL_ADDRESS    IoData=0;
    UINTN                   Size;
    VOID                    *DummyProtocol;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TPM20ResetShutdown(...)\n", __LINE__ ));

    do
    {
        Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Did not locate TPM 20 Device\n", __LINE__, Status ));
            break;
        }

        UnicodeSPrint (CapsuleNameBuffer, sizeof(CapsuleNameBuffer), L"%s", EFI_CAPSULE_VARIABLE_NAME);
        Size = sizeof(EFI_PHYSICAL_ADDRESS);
        Status = gRT->GetVariable ( CapsuleNameBuffer, &gEfiCapsuleVendorGuid,
                                    NULL,
                                    &Size,
                                    &IoData);
        if (!EFI_ERROR (Status))
        {
            Status = Tpm2Shutdown ( 0x0001 );   // TPM S3 Shutdonw (SaveState)
            DEBUG(( DEBUG_INFO, "[%d]: Tpm2Shutdown(SaveState) - %x\n", __LINE__, Status ));
        }
        else
        {
            Status = Tpm2Shutdown ( 0x0000 );   // TPM Normal Shutdonw (Clear)
            DEBUG(( DEBUG_INFO, "[%d]: Tpm2Shutdown(Clear) - %x\n", __LINE__, Status ));
        }

    } while (FALSE);

    return;

}

/**
 * The Callback function for hook Tpm20 Shutdown Function
 *
 * @retval  EFI_SUCCESS             Function Success.
 */
EFI_STATUS EFIAPI HookTcg2Tpm20ShutdownFunc(
)
{
    EFI_STATUS                                      Status = EFI_SUCCESS;
    STATIC BOOLEAN                                  ReturnMode = FALSE;
    EFI_HANDLE                                      Handle = NULL;
    STATIC EFI_EVENT                                AmiSystemResetEvent;
    static AMI_TCG2_DXE_FUNCTION_OVERRIDE_PROTOCOL  ResetCallBack;

    DEBUG(( DEBUG_INFO, "Enter HookTcg2Tpm20ShutdownFunc(...) - %r\n", Status ));

    do
    {
        Status = EFI_SUCCESS;

        if (TRUE == ReturnMode)
        {
            return EFI_SUCCESS;
        }

        ResetCallBack.Function = HookTcg2Tpm20ShutdownFunc;
        Status = gBS->InstallProtocolInterface (
                            &Handle,
                            &gTpm20ShutdownOverrideguid,
                            EFI_NATIVE_INTERFACE,
                            &ResetCallBack );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d] Fail on gBS->InstallProtocolInterface(gTpm20ShutdownOverrideguid) - %r\n", __LINE__, Status ));
            break;
        }

        ReturnMode = TRUE;

        Status = gBS->CreateEventEx(
                         EVT_NOTIFY_SIGNAL,
                         TPL_CALLBACK,
                         TPM20ResetShutdown,
                         NULL,
                         &gAmiResetSystemEventGuid,
                         &AmiSystemResetEvent );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d] Fail on gBS->CreateEventEx( TPM20ResetShutdown() ) - %r\n", __LINE__, Status ));
            break;
        }

    } while (FALSE);

    return Status;
}

/**
 * The Callback function for main function process on All Driver Connected.
 *
 * @param   ev                      Indicate the Event Handle
 * @param   ctx                     The callback context from ev register.
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function { ChkAndReportEsrt(), ChkAndProcCapsule() }.
 */
VOID EFIAPI OnBDSProcTpmFwUpd(
    IN EFI_EVENT    ev,
    IN VOID         *ctx)
{
    EFI_STATUS          Status = EFI_SUCCESS;

    DEBUG(( DEBUG_INFO, "[%d]: Enter OnBDSProcTpmFwUpd(...)\n", __LINE__ ));
    do
    {
        Status = ChkAndProcCapsule();
        if( !EFI_ERROR(Status) )
        {
            // Success and Reboot
            break;
        }

        DEBUG(( DEBUG_INFO, "ChkAndProcCapsule(...) - %r\n", Status ));

        Status = ChkAndReportEsrt();
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "Fail on ChkAndReportEsrt(...) - %r\n", Status ));
            break;
        }
    } while( FALSE );
    return;
}

/**
 * Register function callback for Re-construct and Re-publish TPM Esrt Table.
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of function { CreateEvent(), RegisterProtocolNotify() }.
 */
EFI_STATUS ConfigTpmEsrtFwUpd()
{
    EFI_STATUS          Status = EFI_SUCCESS;

    DEBUG(( DEBUG_INFO, "[%d]: Enter ConfigTpmEsrtFwUpd(...)\n", __LINE__));

    do
    {
        //
        Status = EFI_UNSUPPORTED;

        // Install CallBack to process the TPM USB Provision FWUpd
        {
            EFI_EVENT                   ProcTpmCapsuleEvent = NULL;
            static VOID                 *ProcFuncReg = NULL;
            EFI_GUID                    BdsConnectDriversProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;

            Status = gBS->CreateEvent( EVT_NOTIFY_SIGNAL,
                                       TPL_CALLBACK, OnBDSProcTpmFwUpd, NULL, &ProcTpmCapsuleEvent );
            if(!EFI_ERROR(Status))
            {
                Status = gBS->RegisterProtocolNotify( &BdsConnectDriversProtocolGuid, ProcTpmCapsuleEvent, &ProcFuncReg );
                if( EFI_ERROR(Status) )
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err RegisterProtocolNotify(BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID) - %r\n", __LINE__, Status));
                    break;
                }
            }
            else
            {
                DEBUG(( DEBUG_INFO, "[%d]: Err CreateEvent(ProcTpmCapsuleEvent) - %r\n", __LINE__, Status));
                break;
            }
        }

    } while(0);

    return Status;
}

/**
 * Check the support Capsule Guid
 *
 * @param   CapsuleGuid             Input checking Guid.
 *
 * @retval  EFI_SUCCESS             Identify success.
 * @retval  EFI_NOT_FOUND           Not Found
 */
EFI_STATUS
ChkSupportCapsuleGuid(
    EFI_GUID    *CapsuleGuid
)
{
    EFI_STATUS  Status;
    UINTN       Idx;

    Status = EFI_NOT_FOUND;

    for( Idx = 0; Idx < sizeof(gEstrSupportTbl)/sizeof(gEstrSupportTbl[0]); ++Idx )
    {
        if (CompareGuid (CapsuleGuid, gEstrSupportTbl[Idx]))
        {
            Status = EFI_SUCCESS;
            break;
        }
    }

    return Status;
}

/**
 * Debug Print Buffer
 *
 * @param   unBufSize   Input Buffer Size
 * @param   _buf        Input Buffer
 *
 */
VOID PrintBuf(
    UINTN           BufSize,
    CONST UINT8*    Buf
)
{
    UINTN   Idx;
    for( Idx = 0; Idx<BufSize; ++Idx )
    {
        if( Idx % 0x10 == 0 )
            DEBUG(( DEBUG_INFO, "\n" ));

        DEBUG(( DEBUG_INFO, " %02x", Buf[Idx] ));
    }

    DEBUG(( DEBUG_INFO, "\n" ));
}

EFI_STATUS  VerifyFwCapRSA(
    UINT8                   *FmCapImg,
    UINTN                   FmpCapImgSize
)
{
    EFI_STATUS              Status = EFI_NOT_FOUND;

    do
    {
        Status = AuthenticateFmpImage (
                    (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)FmCapImg,
                    FmpCapImgSize,
                    NULL,
                    0
                    );

        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Failed AuthenticateFmpImage(...) - %r\n", __LINE__, Status ));
        }
    } while (FALSE);

    return Status;
}

EFI_STATUS  ExtraBinAndFmpDrv(
    UINT8                   *FmCapImg,
    UINTN                   FmpCapImgSize,
    UINTN                   *FmpBinSize,
    UINT8                   **RetFmpBinBuffer,
    UINTN                   *FmpDrvSize,
    UINT8                   **RetFmpDrvBuffer
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  FmpHeaderSize = 0;
    VOID                    *FmpHeader = NULL;
    UINTN                   FmpPayloadSize = 0;
    UINTN                   Index;

    FMP_PAYLOAD_IMAGE_DESCRIPTOR_1  *PayloadImgDesc = NULL;


    do
    {
        UINT32  AllHeaderSize = 0;

        FmpHeader = GetFmpHeader ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)FmCapImg, FmpCapImgSize, &FmpPayloadSize );
        if (FmpHeader == NULL)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: ExtraBinAndFmpDrv() - GetFmpHeader failed.\n", __LINE__));
            Status = EFI_ABORTED;
            break;
        }

        Status = GetFmpPayloadHeaderSize (FmpHeader, FmpPayloadSize, &FmpHeaderSize);
        if (EFI_ERROR (Status))
        {
            DEBUG ((DEBUG_ERROR, "[%d]: ExtraBinAndFmpDrv() - GetFmpPayloadHeaderSize failed %r.\n", __LINE__, Status));
            break;
        }

        AllHeaderSize = GetAllHeaderSize ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)FmCapImg, FmpHeaderSize );
        if (AllHeaderSize == 0)
        {
            DEBUG ((DEBUG_ERROR, "[%d]: ExtraBinAndFmpDrv() - GetAllHeaderSize failed.\n", __LINE__));
            Status = EFI_ABORTED;
            break;
        }

        PayloadImgDesc = (FMP_PAYLOAD_IMAGE_DESCRIPTOR_1*)(((UINT8 *)FmCapImg) + AllHeaderSize);

        Status = EFI_NOT_FOUND;

        for (Index = 0; Index < PayloadImgDesc->PayLoadItemCount; ++Index)
        {
            if (PAY_LOAD_UEFI_FMP_DRV_ITEM_TYPE == PayloadImgDesc->ItemOffsetList[Index].ItemType)
            {
                *RetFmpDrvBuffer = (UINT8*)((UINTN)PayloadImgDesc + PayloadImgDesc->ItemOffsetList[Index].ItemOffset);
                *FmpDrvSize = (UINTN)PayloadImgDesc->ItemOffsetList[Index].ItemSize;
                Status = EFI_SUCCESS;
            }
            else if (PAY_LOAD_UEFI_FMP_BIN_ITEM_TYPE == PayloadImgDesc->ItemOffsetList[Index].ItemType)
            {
                *RetFmpBinBuffer = (UINT8*)((UINTN)PayloadImgDesc + PayloadImgDesc->ItemOffsetList[Index].ItemOffset);
                *FmpBinSize = (UINTN)PayloadImgDesc->ItemOffsetList[Index].ItemSize;
                Status = EFI_SUCCESS;
            }
        }
    } while (FALSE);

    return Status;
}

/**
 * Get the Windows display capsule.
 *
 * @param   OutCapsule          Return capsule of the windows display capsule.
 *
 * @retval  EFI_SUCCESS
 * @retval  EFI_NOT_FOUND       Did not found.
 */
EFI_STATUS GetWinOsScreenCapsule(
        W8_IMAGE_CAPSULE        **OutCapsule
)
{
    EFI_STATUS              Status = EFI_NOT_FOUND;
    VOID                    *HobStart = NULL;
    EFI_HOB_UEFI_CAPSULE    *Hob = NULL;
    EFI_CAPSULE_HEADER      *Capsule;
    UINT8                   CheckSum;
    UINTN                   Size;
    UINT8                   *Buffer;

    do
    {
        HobStart = GetHobList ();
        if (HobStart == NULL)
        {
            Status = EFI_NOT_FOUND;
            break;
        }

        do
        {
            Status = EFI_NOT_FOUND;
            Hob = (EFI_HOB_UEFI_CAPSULE *)GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
            if (Hob != NULL)
            {
                Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
                DEBUG(( DEBUG_INFO, "Check Capsule Guid - %g\n", &Capsule->CapsuleGuid ));
                if (0 == CompareMem (&Capsule->CapsuleGuid, &gWinOsScreenImageCapsuleGuid, sizeof(EFI_GUID)) )
                {
                    /*
                     * For Capsule check, at last, we might need to check the capsule image checksum
                     * */
                    Buffer = (UINT8*)Capsule;
                    Size = Capsule->CapsuleImageSize;
                    CheckSum = 0;
                    for (; Size > 0; --Size)
                    {
                        CheckSum += *(Buffer++);
                    }

                    if (0 == CheckSum)
                    {
                        *OutCapsule = (W8_IMAGE_CAPSULE*)Capsule;
                        Status = EFI_SUCCESS;
                        DEBUG(( DEBUG_INFO, "Success find windows image capsule\n" ));
                        break;
                    }
                }
                Hob = GET_NEXT_HOB (Hob);
            }
            HobStart = Hob;
        } while (HobStart != NULL);
    } while (FALSE);

    return Status;
}

/**
 * Check/Identify and process Capsule Data 2
 *
 * @param   Capsule             Capsule Header pointer.
 *
 * @retval  EFI_SUCCESS
 * @retval  others              Status of function { TpmFwUpdProc() }
 */
EFI_STATUS
ProcTpmCapsule(
    EFI_CAPSULE_HEADER      *Capsule
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           *Buffer = NULL;
    UINTN                           BufferSize;
    UINTN                           FmpBinSize;
    UINT8                           *FmpBin = NULL;
    UINTN                           FmpDrvSize;
    UINT8                           *FmpDrv = NULL;
    BOOLEAN                         ShowInfoDebug = TRUE;
    AMI_DIGITAL_SIGNATURE_PROTOCOL  *DigitalSigProtocol = NULL;
    W8_IMAGE_CAPSULE                *pWinImageCapsule = NULL;
#if defined(TPM_UPD_USE_AMI_REFLASH_PROTOCOL) && TPM_UPD_USE_AMI_REFLASH_PROTOCOL == 1
    UINT32                          BootFlow = BOOT_FLOW_CONDITION_OS_UPD_CAP;
    EFI_GUID                        GuidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    EFI_HANDLE                      Handle = NULL;
    EFI_GUID                        AmiReflashGuid = EFI_REFLASH_PROTOCOL_GUID;
#endif

    DEBUG(( DEBUG_INFO, "[%d]: Enter on ProcTpmCapsule(...)\n", __LINE__ ));

    do
    {
        Status = EFI_SUCCESS;
        Buffer = (UINT8 *) Capsule;
        Buffer += Capsule->HeaderSize;
        BufferSize = Capsule->CapsuleImageSize - Capsule->HeaderSize;

        DEBUG(( DEBUG_INFO, "Check Capsule Guid - %g\n", &Capsule->CapsuleGuid ));

        // Done SHA1 Data Buffer CheckSum Valid
        if (TRUE == ShowInfoDebug)
        {
            CONST UINT8 *Addr[1];
            UINTN       Len[1];

            Status = gBS->LocateProtocol(
                        &gAmiDigitalSignatureProtocolGuid, NULL, (VOID**)&DigitalSigProtocol
                        );

            if (!EFI_ERROR (Status) )
            {
                UINT8   Sha2Digest[SHA256_DIGEST_SIZE];

                Addr[0] = (UINT8*)Capsule;
                Len[0] = (UINTN)Capsule->CapsuleImageSize;

                Status = DigitalSigProtocol->Hash (
                                        DigitalSigProtocol,
                                        &gEfiHashAlgorithmSha256Guid,
                                        1, Addr, Len, (UINT8*)&Sha2Digest[0]
                                        );

                DEBUG ((DEBUG_INFO, "Capsule Image Digest, Size[%x]:", (UINTN)Capsule->CapsuleImageSize));
                PrintBuf (sizeof(Sha2Digest), Sha2Digest);
            }
        }

        Status = ChkSupportCapsuleGuid( &Capsule->CapsuleGuid );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not detect the support TPM Capsule - %r\n", __LINE__, Status ));
            break;
        }

        Status = VerifyFwCapRSA(
                            Buffer,
                            BufferSize
                        );
        if( EFI_ERROR (Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: fail on VerifyFwCapRSA(...) - %r\n", __LINE__, Status ));
            break;
        }

        Status = ExtraBinAndFmpDrv(
                            Buffer,
                            BufferSize,
                            &FmpBinSize,
                            &FmpBin,
                            &FmpDrvSize,
                            &FmpDrv
                        );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: fail on ExtraBinAndFmpDriver(...) - %r\n", __LINE__, Status ));
            break;
        }

        if (NULL == FmpBin || NULL == FmpDrv)
        {
            Status = EFI_NOT_FOUND;
            DEBUG(( DEBUG_ERROR, "[%d]: Update Driver and Update Bin loss one - %r\n", __LINE__, Status ));
            break;
        }

        if (NULL != FmpDrv)
        {
            Status = LoadTrustUefiFmpDrv (FmpDrv, FmpDrvSize);
            if (EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_ERROR, "[%d]: fail to LoadUefiFmpDrv (...) - %r\n", __LINE__, Status ));
                break;
            }
        }

        // Check does there have the Windows UI Capsule, .
        Status = GetWinOsScreenCapsule( &pWinImageCapsule );
        if (!EFI_ERROR (Status))
        {
#if defined(TPM_UPD_USE_AMI_REFLASH_PROTOCOL) && TPM_UPD_USE_AMI_REFLASH_PROTOCOL == 1
            gTpmFwUpdReFlashInst.pWinImageCapsule = pWinImageCapsule;
            gTpmFwUpdReFlashInst.TpmFwUpdReflashProtocol.CapUpdProgress = TpmFwUpdateSetupCallback;
            gTpmFwUpdReFlashInst.TpmFwUpdReflashProtocol.GetDisplayImage = GetDisplayImage;
            gTpmFwUpdReFlashInst.TpmUpdateImg = FmpBin;
            gTpmFwUpdReFlashInst.TpmUpdateImgSize = FmpBinSize;

            Status = gBS->InstallMultipleProtocolInterfaces (
                                      &Handle,
                                      &AmiReflashGuid,
                                      &gTpmFwUpdReFlashInst.TpmFwUpdReflashProtocol,
                                      NULL );
            if (!EFI_ERROR (Status))
            {
                // detect the windows capsule image, defer the TpmFwUpdProc(...) on TSE.
                DEBUG(( DEBUG_ERROR, "[%d]: Success install TPMFwUpdReflash Protocol - %r\n", __LINE__, Status ));
                Status = gRT->SetVariable(L"BootFlow", &GuidBootFlow, EFI_VARIABLE_BOOTSERVICE_ACCESS, sizeof(BootFlow), &BootFlow);
                DEBUG(( DEBUG_ERROR, "[%d]: SetVariable[BootFlow](%x) - %r\n", __LINE__, BootFlow, Status ));
                ASSERT_EFI_ERROR (Status);
                break;
            }
            else
            {
                DEBUG(( DEBUG_ERROR, "[%d]: fail to InstallProtocol (AmiReflashGuid) - %r\n", __LINE__, Status ));
            }
#endif
        }

        Status = TpmFwUpdProc( FmpBin, FmpBinSize );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: fail to TpmFwUpdProc (...) - %r\n", __LINE__, Status ));
            break;
        }
    } while( FALSE );

    if (NULL != FmpBin)
    {
        gBS->FreePool (FmpBin);
        FmpBin = NULL;
    }

    if (NULL != FmpDrv)
    {
        gBS->FreePool (FmpDrv);
        FmpDrv = NULL;
    }

    return  Status;
}

#if defined(TPM_UPD_USE_AMI_REFLASH_PROTOCOL) && TPM_UPD_USE_AMI_REFLASH_PROTOCOL == 1

EFI_STATUS EFIAPI TpmFwUpdateSetupCallback(
    EFI_REFLASH_PROTOCOL    *This
)
{
    EFI_STATUS          Status = EFI_INVALID_PARAMETER;

    DEBUG (( DEBUG_INFO, "[%d]: Enter TpmFwUpdateSetupCallback(...)\n", __LINE__ ));

    do
    {
        Status = TpmFwUpdProc( gTpmFwUpdReFlashInst.TpmUpdateImg, gTpmFwUpdReFlashInst.TpmUpdateImgSize );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: fail to TpmFwUpdProc (...) - %r\n", __LINE__, Status ));
            break;
        }
    } while (FALSE);

    return Status;
}

EFI_STATUS EFIAPI GetDisplayImage(
    EFI_REFLASH_PROTOCOL    *This,
    UINTN                   *CoordinateX,
    UINTN                   *CoordinateY,
    VOID                    **ImageAddress
)
{
    EFI_STATUS          Status = EFI_SUCCESS;

    DEBUG (( DEBUG_INFO, "[%d]: Enter GetDisplayImage(...)\n", __LINE__ ));

    do
    {
        if (NULL == CoordinateX || NULL == CoordinateY || NULL == ImageAddress)
        {
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        *CoordinateX = (UINTN)gTpmFwUpdReFlashInst.pWinImageCapsule->ImageOffsetX;
        *CoordinateY = (UINTN)gTpmFwUpdReFlashInst.pWinImageCapsule->ImageOffsetY;

        *ImageAddress = (VOID*)gTpmFwUpdReFlashInst.pWinImageCapsule->Image;
    } while (FALSE);

    return Status;
}
#endif

/**
 * Check/Identify and process Capsule Data 1 (framework)
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS
 * @retval  EFI_NOT_FOUND       Did not find Pei Hob List.
 * @retval  others              Status of function { ProcTpmCapsule() }
 */
EFI_STATUS
ChkAndProcCapsule(
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    VOID                    *HobStart = NULL;
    EFI_HOB_UEFI_CAPSULE    *Hob = NULL;
    EFI_CAPSULE_HEADER      *Capsule;

    DEBUG(( DEBUG_INFO, "[%d]: ChkAndProcCapsule(...)\n", __LINE__ ));

    do
    {
        HobStart = GetHobList ();
        if (HobStart == NULL)
        {
            Status = EFI_NOT_FOUND;
            break;
        }

        do
        {
            Status = EFI_NOT_FOUND;
            Hob = (EFI_HOB_UEFI_CAPSULE *)GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
            if (Hob != NULL)
            {
                Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
                Status = ProcTpmCapsule (Capsule );
                if (!EFI_ERROR (Status))
                {
                    // Success process the TPM capsule update.
                    break;
                }
                Hob = GET_NEXT_HOB (Hob);
            }
            HobStart = Hob;
        } while (HobStart != NULL);

    } while( FALSE );

    return Status;
}

/**
 * Update the Esrt Table
 *
 * @param   PtrEstr             The Update Esrt Table Entry
 *
 * @retval  EFI_SUCCESS
 * @retval  others              Status of function { ProcTpmCapsule() }
 */
EFI_STATUS  UpdateEsrtTbl(
    EFI_SYSTEM_RESOURCE_ENTRY       *PtrEstr
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ESRT_MANAGEMENT_PROTOCOL    *EsrtProtocol;
    EFI_SYSTEM_RESOURCE_ENTRY   TmpEsrtTbl;
    UINTN                       Idx = 0;

    do
    {
        Status = gBS->LocateProtocol( &gEsrtManagementProtocolGuid, NULL, (VOID**)&EsrtProtocol);
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on LocateProtocol gEsrtManagementProtocolGuid - %r\n", __LINE__, Status ));
            break;
        }

        for( Idx = 0; Idx < sizeof(gEstrSupportTbl)/sizeof(gEstrSupportTbl[0]); ++Idx )
        {
            Status = EsrtProtocol->GetEsrtEntry( gEstrSupportTbl[Idx], &TmpEsrtTbl );
            if( !EFI_ERROR(Status) )
            {
                Status = EsrtProtocol->UnRegisterEsrtEntry( gEstrSupportTbl[Idx] );
                if( EFI_ERROR(Status) )
                {
                    DEBUG(( DEBUG_INFO, "[%d]: No FwClass %g in ESRT - %r\n", __LINE__, Status, &PtrEstr->FwClass ));
                }
            }
        }

        Status = EsrtProtocol->RegisterEsrtEntry( PtrEstr );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on EsrtProtocol->RegisterEsrtEntry(...) - %r\n", __LINE__, Status ));
            break;
        }
    } while (FALSE);

    return Status;
}

/**
 * Uninstall the TPM ESRT Inner Install TPM FMP UEFI Driver.
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of function { gBS protocol interface }.
 */
EFI_STATUS
UninstallInnerTpmFmpDrv(
)
{
    EFI_STATUS                          Status;
    EFI_HANDLE                          LastInstTpmFmpHdl = NULL;
    UINT32                              Attribute = 0;
    UINTN                               Size = 0;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *FmpProtocol = NULL;

    do
    {
        Size = sizeof(LastInstTpmFmpHdl);
        Status = gRT->GetVariable ( TPM_FMP_LAST_INST_HANDLE_NAME, &gTpmFmpEsrtClassGuid,
                            &Attribute,
                            &Size,
                            &LastInstTpmFmpHdl);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on GetVariable[%S] - %r\n", __LINE__, TPM_FMP_LAST_INST_HANDLE_NAME, Status ));
            break;
        }

        Status = gBS->HandleProtocol (
                        LastInstTpmFmpHdl,
                        &gEfiFirmwareManagementProtocolGuid,
                        (VOID*)&FmpProtocol );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on HandleProtocol Inner TpmFmp  - %r\n", __LINE__, Status ));
            break;
        }

        Status = gBS->UninstallProtocolInterface(
                            LastInstTpmFmpHdl,
                            &gEfiFirmwareManagementProtocolGuid,
                            FmpProtocol
                            );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on UninstallProtocolInterface ()  - %r\n", __LINE__, Status ));
            break;
        }

        Status = gRT->SetVariable ( TPM_FMP_LAST_INST_HANDLE_NAME, &gTpmFmpEsrtClassGuid, 0, 0, NULL);
        if (EFI_ERROR (Status))
        {
            DEBUG (( DEBUG_ERROR, "[%d]: Error. SetVariable [%S] - %r\n", __LINE__, TPM_FMP_LAST_INST_HANDLE_NAME, Status));
            ASSERT_EFI_ERROR (Status);
        }
    } while (FALSE);

    return Status;
}

/**
 * function for Re-construct and Re-publish TPM Esrt Table.
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS         Function Success.
 * @retval  others              Status of function { LocateProtocol(), GetIfxTpmVersion(), GetNtcTpmVersion(), GetStTpmVersion(), UpdateEsrtTbl }.
 */
EFI_STATUS
ChkAndReportEsrt(
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    VOID                                *DummyProtocol;
    EFI_SYSTEM_RESOURCE_ENTRY           EsrtEntry;
    BOOLEAN                             IsTpm12 = FALSE;
    EFI_GUID                            InnerTpmFmpDrvGuid = TPM_INNER_FMP_DRV_GUID;

    EFI_FIRMWARE_IMAGE_DESCRIPTOR       *ImageInfo = NULL;
    UINTN                               ImageInfoSize = 0;
    UINT32                              DescriptorVersion = 0;
    UINT8                               DescriptorCount = 0;
    UINTN                               DescriptorSize = 0;
    UINT32                              PackageVersion = 0;
    CHAR16                              *PackageVersionName = NULL;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *FmpProtocol = NULL;
    UINTN                               HandleNum, Index;
    EFI_HANDLE                          *FmpHandleBuffer = NULL;

    DEBUG(( DEBUG_INFO, "[%d]: Enter ChkAndReportEsrt(...)\n", __LINE__ ));

    do
    {
        IsTpm12 = FALSE;
        Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
        if( EFI_ERROR(Status) )
        {
            Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Did not detect TPM Protocol(...) - %r\n", __LINE__, Status ));
                break;
            }
            else
            {
                IsTpm12 = FALSE;
            }
        }
        else
        {
            IsTpm12 = TRUE;
        }

        Status = LoadUefiDriverByGuid (&InnerTpmFmpDrvGuid);
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: failed, LoadUefiDriverByGuid(...) - %r\n", __LINE__, Status ));
            break;
        }

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &gEfiFirmwareManagementProtocolGuid,
                                NULL,
                                &HandleNum,
                                &FmpHandleBuffer  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Did not Locate any FMP protocol  - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            FmpHandleBuffer[Index],
                            &gEfiFirmwareManagementProtocolGuid,
                            (VOID*)&FmpProtocol );
            if( EFI_ERROR(Status) )
                continue;

            // Obtain size required for image info structure
            ImageInfoSize = 0;
            Status = FmpProtocol->GetImageInfo(FmpProtocol, &ImageInfoSize, NULL, NULL, NULL, NULL, NULL, NULL);
            if( EFI_BUFFER_TOO_SMALL != Status )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Failed to get require image info structure Size - %r\n", __LINE__, Status));
                DEBUG(( DEBUG_ERROR, "[%d]: Warring for Fmp->GetImageInfo(...) failed\n", __LINE__));
                break;
            }

            DEBUG(( DEBUG_INFO, "[%d]: Allocate require image info structure, Size: 0x%x\n", __LINE__, ImageInfoSize));
            Status = gBS->AllocatePool(
                                            EfiBootServicesData,
                                            EFI_SIZE_TO_PAGES(ImageInfoSize) *  EFI_PAGE_SIZE ,
                                            (VOID**)&ImageInfo );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Failed to allocate memory, Size : %x - %r\n", __LINE__, ImageInfoSize, Status));
                ASSERT_EFI_ERROR(Status);
                break;
            }

            gBS->SetMem(ImageInfo, ImageInfoSize, 0);

            Status = FmpProtocol->GetImageInfo(
                        FmpProtocol,
                        &ImageInfoSize,
                        ImageInfo,
                        &DescriptorVersion,
                        &DescriptorCount,
                        &DescriptorSize,
                        &PackageVersion,
                        &PackageVersionName
                    );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Fail on FmpProtocol->GetImageInfo - %r\n", __LINE__, Status));
//                ASSERT( !EFI_ERROR(Status) );
                break;
            }

            DEBUG(( DEBUG_ERROR, "[%d]: Current FMP GetImageInfo.ImageTypeId [%g]\n", __LINE__, ImageInfo->ImageTypeId));

            if (0 == CompareMem (&ImageInfo->ImageTypeId, &gTpmFmpEsrtClassGuid, sizeof(EFI_GUID)) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Success, Find the correspond FMP - %r\n", __LINE__, Status));
                break;
            }

            gBS->FreePool (ImageInfo);
            ImageInfo = NULL;
        }

        if( EFI_ERROR(Status) || HandleNum == Index)
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not find suitable FMP Protocol - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            Status = EFI_NOT_FOUND;
            break;
        }

        // The Low Byte 0x0000 ~ 0xFFFF are define by each capsule.
        EsrtEntry.CapsuleFlags = 0;
        EsrtEntry.FwType = ESRT_FW_TYPE_DEVICEFIRMWARE;
        CopyMem (&EsrtEntry.FwClass, &ImageInfo->ImageTypeId, sizeof(EsrtEntry.FwClass) );
        EsrtEntry.FwVersion = ImageInfo->Version;
        EsrtEntry.LastAttemptStatus = ImageInfo->LastAttemptStatus;
        EsrtEntry.LastAttemptVersion = ImageInfo->LastAttemptVersion;
//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update >>*
//-     EsrtEntry.LowestSupportedFwVersion  = ImageInfo->LowestSupportedImageVersion;
        EsrtEntry.LowestSupportedFwVersion  = ImageInfo->Version;
//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update <<*

        DEBUG(( DEBUG_INFO, "  FwClass                  [%g]\n", &EsrtEntry.FwClass));
        DEBUG(( DEBUG_INFO, "  FwVersion                [%08x]\n", EsrtEntry.FwVersion ));
        DEBUG(( DEBUG_INFO, "  FwType                   [%08x]\n", EsrtEntry.FwType ));
        DEBUG(( DEBUG_INFO, "  CapsuleFlags             [%08x]\n", EsrtEntry.CapsuleFlags ));
        DEBUG(( DEBUG_INFO, "  LastAttemptVersion       [%08x]\n", EsrtEntry.LastAttemptVersion ));
        DEBUG(( DEBUG_INFO, "  LowestSupportedFwVersion [%08x]\n", EsrtEntry.LowestSupportedFwVersion ));
        DEBUG(( DEBUG_INFO, "  LastAttemptStatus        [%08x]\n", EsrtEntry.LastAttemptStatus ));

        Status = UpdateEsrtTbl( &EsrtEntry );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Fail on UpdateEsrtTbl(..) - %r\n", __LINE__, Status ));
            break;
        }

        // Unistall the Inner TPM FMP driver
        Status = UninstallInnerTpmFmpDrv();
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Failed on UninstallInnerTpmFmpDrv() - %r\n", __LINE__, Status));
            break;
        }

    } while( FALSE );

    if( NULL != FmpHandleBuffer )
    {
        gBS->FreePool( FmpHandleBuffer );
        FmpHandleBuffer = NULL;
    }

    if( NULL != ImageInfo )
    {
        gBS->FreePool( ImageInfo );
        ImageInfo = NULL;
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
