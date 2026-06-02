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

#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PrintLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Token.h>
#include <Protocol/FirmwareVolume2.h>
#include <Protocol/AMIPostMgr.h>
#include "TpmEsrtFmpUpd.h"

/**
 * Debug Use, Print the internal buffer message.
 *
 * @param   BufSize     Buffer size
 * @param   Buffer      Buffer
 *
 */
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
    SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);
    SetMem(&LineBuf[0], sizeof(LineBuf), 0);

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
            SetMem(&LineBuf2[0], sizeof(LineBuf2), 0);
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
EFI_STATUS EFIAPI TpmSubmitCommand(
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
        PrintBuf( SwapBytes32(pTpmCommonHdr->ParamSize), InCmdBuf );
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
        PrintBuf( SwapBytes32(pTpmCommonHdr->ParamSize), OutResBuf );
    }
#endif

    return Status;
}

/**
 * Send Shutdown command to TPM2.
 *
 * @param   ShutdownType        TPM_SU_CLEAR(0) or TPM_SU_STATE(1).
 *
 * @retval  EFI_SUCCESS         Operation completed successfully.
 * @retval  EFI_DEVICE_ERROR    Unexpected device behavior.
**/
EFI_STATUS EFIAPI Tpm2Shutdown (
    UINT16      ShutdownType
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT8           Tpm20ShutdownCmd[] = {
                                0x80, 0x01,
                                0x00, 0x00, 0x00, 0x0c,
                                0x00, 0x00, 0x01, 0x45,
                                0x00, 0x00              // SU_CLEAR
                                };
    UINT8           Recv[0x10];
    UINT32          TmpVal;

    do
    {
        if ( 1 == ShutdownType)
        {
            Tpm20ShutdownCmd[11] = 0x01;
        }

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_1) command to TPM2.0
        Status =  TpmSubmitCommand(sizeof(Tpm20ShutdownCmd), Tpm20ShutdownCmd, &TmpVal, Recv );
        if (EFI_ERROR (Status))
        {
            break;
        }

    } while (FALSE);

    return Status;
}


/**
 * Function for clear con-out string.
 *
 * @retval  others      Status of gST->ConOut->ClearScreen()
 *
 */
EFI_STATUS ClearScreen()
{
    EFI_STATUS  Status;

    Status = gST->ConOut->ClearScreen( gST->ConOut );

    return Status;
}

/**
 * Function for print the con-out string.
 *
 * @param   String      the print string
 *
 * @retval  others      Status of gST->ConOut->OutputString()
 *
 */
EFI_STATUS  PString(CHAR16* String)
{
    EFI_STATUS  Status;
    DEBUG(( DEBUG_INFO, "%S", String));

    Status =  gST->ConOut->OutputString ( gST->ConOut, String);

    return Status;
}

/**
 * Function for show message for Tse Setup progress bar or Console print progress bar
 *
 * @param   Percent         1..100 for the percent
 *
 * @retval  EFI_SUCCESS     Function Success.
 * @retval  others          Status of function { PostManagerDisplayProgress() }
 *
 */
EFI_STATUS EFIAPI ShowTseProgressStatus(
    CHAR16      *Title,
    CHAR16      *PercentMsg,
    UINTN       Percent
)
{
    static CHAR16       ProgressTitle[] = L"TPM Update Progress";
    static CHAR16       ProgressMsg[] = L"Starting Flush ...";

    AMI_POST_MANAGER_PROTOCOL   *AmiPostMgr = NULL;
    AMI_POST_MGR_KEY            OutKey;
    EFI_STATUS                  Status;
    EFI_GUID                    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    static EFI_HANDLE           HdlProgressBar = NULL;

    do
    {
        if (NULL == Title)
        {
            Title = ProgressTitle;
        }
        if (NULL == PercentMsg)
        {
            PercentMsg = ProgressMsg;
        }

        Status = gBS->LocateProtocol( &AmiPostManagerProtocolGuid, NULL,
                                      (VOID**)&AmiPostMgr );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: fail to locate protocol AmiPostManagerProtocolGuid[%g] - %r\n", __LINE__, &AmiPostManagerProtocolGuid, Status ));
            break;
        }

        // AMI_PROGRESS_BOX_INIT
        if( NULL == HdlProgressBar)
        {
            Status = AmiPostMgr->DisplayProgress(
                        AMI_PROGRESS_BOX_INIT,
                        Title,
                        NULL,
                        NULL,
                        Percent,
                        &HdlProgressBar,
                        &OutKey
                        );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err, Error PostManagerDisplayProgress( AMI_PROGRESS_BOX_INIT, ... ) - %r\n", __LINE__, Status));
                break;
            }
        }

        if( NULL == HdlProgressBar )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err, Error PostManagerDisplayProgress Handle\n", __LINE__));
            Status = EFI_NOT_READY;
            break;
        }

        if ( Percent < 100)
        {
            // AMI_PROGRESS_BOX_UPDATE
            Status = AmiPostMgr->DisplayProgress(
                            AMI_PROGRESS_BOX_UPDATE,
                            Title,
                            PercentMsg,
                            NULL,
                            Percent,
                            &HdlProgressBar,
                            &OutKey
                            );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err, Error PostManagerDisplayProgress( AMI_PROGRESS_BOX_UPDATE, ... ) - %r\n", __LINE__, Status));
                break;
            }
        }
        // AMI_PROGRESS_BOX_CLOSE, Percent >= 100
        else
        {
            Status = AmiPostMgr->DisplayProgress(
                            AMI_PROGRESS_BOX_CLOSE,
                            Title,
                            NULL,
                            NULL,
                            0,
                            &HdlProgressBar,
                            &OutKey
                            );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err, Error PostManagerDisplayProgress( AMI_PROGRESS_BOX_CLOSE, ... ) - %r\n", __LINE__, Status));
                break;
            }

            HdlProgressBar = NULL;
        }
    } while( 0 );

    return Status;
}

CONST CHAR16        gStrProgressFmp[] = L"\rStarting TPM Flush [%d]";

/**
 * Function for show message for Tse Setup progress bar or Console print progress bar
 *
 * @param   Percent     1..100 for the percent
 *
 * @retval  EFI_SUCCESS
 * @retval  others      Status of function { EzFmpSyncDataProtocol.ShowProgressStatus(), PString() }
 *
 */
EFI_STATUS EFIAPI ShowProgressStatus(
    UINTN       Percent
)
{
    static BOOLEAN      InitPostScreen = TRUE;          // Currnet, default is not clear screen
    EFI_STATUS          Status = EFI_NOT_FOUND;
    CHAR16              StrProgressMsg[sizeof(gStrProgressFmp) + 3];       // 3 for it will be 100, max will be 255(0xFF)

    do
    {
#if defined(TPM_UPD_USE_AMI_TSE_POSTMGR) && TPM_UPD_USE_AMI_TSE_POSTMGR == 1
        Status = ShowTseProgressStatus (NULL, NULL, Percent);
        if (!EFI_ERROR (Status))
        {
            break;
        }
#endif

        if( FALSE == InitPostScreen)
        {
            ClearScreen();
            PString( L"\n\r");
            InitPostScreen = TRUE;
        }

        UnicodeSPrint( StrProgressMsg, sizeof(StrProgressMsg), gStrProgressFmp, Percent & 0xFF );
        Status = PString( StrProgressMsg );

        if (100 == Percent)
        {
            PString( L"\n\r");
        }
    } while (FALSE);

    return Status;
}

typedef struct {
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH   File;
  EFI_DEVICE_PATH_PROTOCOL            End;
} FV_FILEPATH_DEVICE_PATH;

/**
 * Function for load UEFI driver by GUID
 *
 * @param   DrvGuid     The UEFI driver GUID
 *
 * @retval  EFI_SUCCESS
 * @retval  Status      Status of function { gBS of function return }
 */
EFI_STATUS  LoadUefiDriverByGuid
(
    EFI_GUID    *DrvGuid
)
{
    EFI_STATUS                      Status;
    UINT8                           *FfsFile;
    UINTN                           FfsSize;
    UINTN                           NumHandles;
    EFI_HANDLE                      *HandleBuffer;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    UINTN                           Index1;
    UINT32                          AuthStat;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL        *TempDevicePath;
    FV_FILEPATH_DEVICE_PATH         FvDevicePath;
    EFI_HANDLE                      FmpImageHandle = NULL;
    UINTN                           ExitDataSize = 0;

    DEBUG(( DEBUG_INFO, "[%d]: Load the FFS DRIVER by GUID from ROM\n", __LINE__));

    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiFirmwareVolume2ProtocolGuid,NULL,&NumHandles,&HandleBuffer);
    if (EFI_ERROR(Status)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Can not locate gEfiFVProtocolGuid - %r\n", __LINE__, Status));
        return Status;
    }

    TempDevicePath = NULL;
    do
    {
        for (Index1 = 0; Index1 < NumHandles; ++Index1)
        {
            Status = gBS->HandleProtocol( HandleBuffer[Index1], &gEfiFirmwareVolume2ProtocolGuid, (VOID**)&FwVol);
            if (EFI_ERROR(Status))
            {
                continue;
            }

            FfsFile = NULL;
            Status     = FwVol->ReadSection(
                FwVol,
                DrvGuid,
                EFI_SECTION_PE32,
                0,
                (VOID**)&FfsFile,
                &FfsSize,
                &AuthStat
                );

            if( !EFI_ERROR(Status))
            {
                DEBUG(( DEBUG_INFO, "[%d]: -- Find Match Ffs Guid --\n", __LINE__));
                gBS->FreePool( FfsFile );
                FfsFile = NULL;
                break;
            }
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: -- Did not find the FFS - %r\n", __LINE__, Status));
            break;
        }

        DevicePath = NULL;
        Status = gBS->HandleProtocol (
                      HandleBuffer[Index1],
                      &gEfiDevicePathProtocolGuid,
                      (VOID**)&DevicePath
                      );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for Locate DevicePath - %r\n", __LINE__, Status));
            break;
        }

        EfiInitializeFwVolDevicepathNode (&FvDevicePath.File, DrvGuid);
        SetDevicePathEndNode (&FvDevicePath.End);

        TempDevicePath = AppendDevicePath (
                                DevicePath,
                                (EFI_DEVICE_PATH_PROTOCOL *)&FvDevicePath
                                );

        Status = gBS->LoadImage(
                        FALSE,
                        gImageHandle,
                        TempDevicePath,
                        NULL,
                        0,
                        &FmpImageHandle
                        );

        if( EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for LoadImage(...) - %r\n", __LINE__, Status));
            break;
        }

        Status = gBS->StartImage(
                        FmpImageHandle,
                        &ExitDataSize,
                        NULL
                        );
        if (EFI_ERROR(Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for StartImage(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    if( TempDevicePath != NULL )
    {
        gBS->FreePool( TempDevicePath );
        TempDevicePath = NULL;
    }

    if( NULL != HandleBuffer )
    {
        gBS->FreePool( HandleBuffer );
        HandleBuffer = NULL;
    }

    return Status;
}

/**
 * Function for load UEFI driver from exist Image Buffer
 *
 * @param   ImageBuf        Point to the Image buffer
 * @param   ImageSize       Indicate the Image buffer size.
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of function { LoadImage(), StartImage() }
 */
EFI_STATUS  LoadTrustUefiFmpDrv(
    UINT8*      ImageBuf,
    UINTN       ImageSize
)
{
    EFI_STATUS                      Status;
    UINT8                           *FfsFile;
    UINTN                           FfsSize;
    UINTN                           NumHandles;
    EFI_HANDLE                      *HandleBuffer;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FwVol;
    UINTN                           Index1;
    UINT32                          AuthStat;
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL        *TempDevicePath;
    FV_FILEPATH_DEVICE_PATH         FvDevicePath;
    EFI_HANDLE                      FmpImageHandle = NULL;
    UINTN                           ExitDataSize = 0;

    DEBUG(( DEBUG_INFO, "[%d]: Load the FFS DRIVER by GUID from ROM\n", __LINE__));

    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiFirmwareVolume2ProtocolGuid,NULL,&NumHandles,&HandleBuffer);
    if (EFI_ERROR(Status)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Can not locate gEfiFVProtocolGuid - %r\n", __LINE__, Status));
        return Status;
    }

    TempDevicePath = NULL;
    do
    {
        for (Index1 = 0; Index1 < NumHandles; ++Index1)
        {
            Status = gBS->HandleProtocol( HandleBuffer[Index1], &gEfiFirmwareVolume2ProtocolGuid, (VOID**)&FwVol);
            if (EFI_ERROR(Status))
            {
                continue;
            }

            FfsFile = NULL;
            Status     = FwVol->ReadSection(
                FwVol,
                &gEfiCallerIdGuid,
                EFI_SECTION_PE32,
                0,
                (VOID**)&FfsFile,
                &FfsSize,
                &AuthStat
                );

            if( !EFI_ERROR(Status))
            {
                DEBUG(( DEBUG_INFO, "[%d]: -- Find Match Ffs Guid --\n", __LINE__));
                gBS->FreePool( FfsFile );
                FfsFile = NULL;
                break;
            }
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: -- Did not find the FFS - %r\n", __LINE__, Status));
            break;
        }

        DevicePath = NULL;
        Status = gBS->HandleProtocol (
                      HandleBuffer[Index1],
                      &gEfiDevicePathProtocolGuid,
                      (VOID**)&DevicePath
                      );
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for Locate DevicePath - %r\n", __LINE__, Status));
            break;
        }

        EfiInitializeFwVolDevicepathNode (&FvDevicePath.File, &gEfiCallerIdGuid);
        SetDevicePathEndNode (&FvDevicePath.End);

        TempDevicePath = AppendDevicePath (
                                DevicePath,
                                (EFI_DEVICE_PATH_PROTOCOL *)&FvDevicePath
                                );

        Status = gBS->LoadImage(
                        FALSE,
                        gImageHandle,
                        TempDevicePath,
                        ImageBuf,
                        ImageSize,
                        &FmpImageHandle
                        );

        if( EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for LoadImage(...) - %r\n", __LINE__, Status));
            break;
        }

        Status = gBS->StartImage(
                        FmpImageHandle,
                        &ExitDataSize,
                        NULL
                        );
        if (EFI_ERROR(Status))
        {
            DEBUG(( DEBUG_INFO, "[%d]: Error for StartImage(...) - %r\n", __LINE__, Status));
            break;
        }

    } while (FALSE);

    if( TempDevicePath != NULL )
    {
        gBS->FreePool( TempDevicePath );
        TempDevicePath = NULL;
    }

    if( NULL != HandleBuffer )
    {
        gBS->FreePool( HandleBuffer );
        HandleBuffer = NULL;
    }

    return Status;
}

/**
 * The function that process TPM Device Update Process
 *
 * @param   ImageBuf                Pointer of Setup file browser choose file data buffer
 * @param   ImageSize               File data buffer size
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function {  }
 */
EFI_STATUS EFIAPI TpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;

    EFI_GUID                            FmpGuid = EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GUID;
    EFI_FIRMWARE_IMAGE_DESCRIPTOR       *ImageInfo = NULL;
    UINTN                               ImageInfoSize = 0;
    UINT32                              DescriptorVersion = 0;
    UINT8                               DescriptorCount = 0;
    UINTN                               DescriptorSize = 0;
    UINT32                              PackageVersion = 0;
    CHAR16                              *PackageVersionName = NULL;
    CHAR16                              *StrAbortReason = NULL;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *FmpProtocol = NULL;
    UINTN                               HandleNum, Index;
    EFI_HANDLE                          *FmpHandleBuffer = NULL;
    UINT32                              CheckImgFlag = (UINT32)-1;


    DEBUG(( DEBUG_INFO, "[%d]: Enter TpmFwUpdProc(...)\n", __LINE__));

    do
    {
        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &FmpGuid,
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
                            &FmpGuid,
                            (VOID*)&FmpProtocol );
            if( EFI_ERROR(Status) )
                continue;

            // Obtain size required for image info structure
            ImageInfoSize = 0;
            Status = FmpProtocol->GetImageInfo(FmpProtocol, &ImageInfoSize, NULL, NULL, NULL, NULL, NULL, NULL);
            if( EFI_BUFFER_TOO_SMALL != Status )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Warning. Failed to get require image info structure Size - %r\n", __LINE__, Status));
//                ASSERT_EFI_ERROR(Status);
                continue;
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
                if (NULL != ImageInfo)
                {
                    gBS->FreePool (ImageInfo);
                    ImageInfo = NULL;
                }
                continue;
            }

            DEBUG(( DEBUG_INFO, "[%d]: Current FMP ImageTypeId [%g]\n", __LINE__, &ImageInfo->ImageTypeId));
            DEBUG(( DEBUG_INFO, "[%d]: Hope GUID [%g]\n", __LINE__, &gTpmFmpEsrtClassGuid));

            if (0 == CompareMem (&ImageInfo->ImageTypeId, &gTpmFmpEsrtClassGuid, sizeof(EFI_GUID)) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Success, Find the correspond FMP - %r\n", __LINE__, Status));
                break;
            }

            if (NULL != ImageInfo)
            {
                gBS->FreePool (ImageInfo);
                ImageInfo = NULL;
            }
        }

        if( EFI_ERROR(Status) || HandleNum == Index)
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not find suitable FMP Protocol - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            Status = EFI_NOT_FOUND;
            break;
        }


        // Check for doing some GetImageInfo
        if (NULL != ImageInfo)
        {
            DEBUG(( DEBUG_INFO, "    ImageInfoSize              [%08x]\n", ImageInfoSize));
            DEBUG(( DEBUG_INFO, "    ImageInfo:"));

            PrintBufMixChar( ImageInfoSize, (UINT8*)ImageInfo );
            DEBUG(( DEBUG_INFO, "  ImageIndex                   [%08x]\n", (UINTN)ImageInfo->ImageIndex ));
            DEBUG(( DEBUG_INFO, "  ImageId                      [%08x]\n", (UINTN)ImageInfo->ImageId ));
            DEBUG(( DEBUG_INFO, "  ImageIdName - %S\n", ImageInfo->ImageIdName ));
            DEBUG(( DEBUG_INFO, "  Version                      [%08x]\n", (UINTN)ImageInfo->Version ));
            DEBUG(( DEBUG_INFO, "  VersionName - %S\n", ImageInfo->VersionName ));
            DEBUG(( DEBUG_INFO, "  Size                         [%08x]\n", (UINTN)ImageInfo->Size ));
            DEBUG(( DEBUG_INFO, "  AttributesSupported          [%08x]\n", (UINTN)ImageInfo->AttributesSupported ));
            DEBUG(( DEBUG_INFO, "  AttributesSetting            [%08x]\n", (UINTN)ImageInfo->AttributesSetting ));
            DEBUG(( DEBUG_INFO, "  Compatibilities              [%08x]\n", (UINTN)ImageInfo->Compatibilities ));
            DEBUG(( DEBUG_INFO, "  LowestSupportedImageVersion  [%08x]\n", (UINTN)ImageInfo->LowestSupportedImageVersion ));

            DEBUG(( DEBUG_INFO, "    DescriptorVersion          [%08x]\n", DescriptorVersion));
            DEBUG(( DEBUG_INFO, "    DescriptorCount            [%08x]\n", DescriptorCount));
            DEBUG(( DEBUG_INFO, "    DescriptorSize             [%08x]\n", DescriptorSize));
            DEBUG(( DEBUG_INFO, "    PackageVersion             [%08x]\n", PackageVersion));
            DEBUG(( DEBUG_INFO, "    PackageVersionName: %S\n", PackageVersionName));

            if( NULL != PackageVersionName)
            {
                gBS->FreePool( PackageVersionName );
                PackageVersionName = NULL;
            }
        }

        Status = FmpProtocol->CheckImage(
                                            FmpProtocol,
                                            1,
                                            ImageBuf,
                                            ImageSize,
                                            &CheckImgFlag);
        DEBUG(( DEBUG_INFO, "[%d]: FmpProtocol->CheckImage(...), CheckImgFlag[%x] - %r\n", __LINE__, CheckImgFlag, Status));
        if( !EFI_ERROR(Status) )
        {
            // Find the actual FmpProtocol instance, Check the firmware update flag
            if ((CheckImgFlag & IMAGE_UPDATABLE_VALID) != IMAGE_UPDATABLE_VALID)
            {
                // If did not found the Image Update available, find the next.
                Status = EFI_NOT_FOUND;
            }

        }

        // Check the Image Status is Success
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: The binary is not Identify by FmpProtocol->CheckImage(...) - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            break;
        }

        Status = FmpProtocol->SetImage(
                    FmpProtocol,
                    1,
                    ImageBuf,
                    ImageSize,
                    NULL,
                    &ShowProgressStatus,
                    &StrAbortReason
                );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. SetImage. - %r\n", __LINE__, Status));

            if( NULL != StrAbortReason)
            {
                DEBUG(( DEBUG_ERROR, "[%d]: FMP Inner AbortReason - %S\n", __LINE__, StrAbortReason));
            }
            break;
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: SetImage. - %r\n", __LINE__, Status));
        }

        if (ImageInfo->AttributesSetting & IMAGE_ATTRIBUTE_RESET_REQUIRED)
        {
            // In general, we will according the Image attribute do the system reset.
            // For some special case or OEM feature, we need to defer the feature later.
#if !(defined(TPM_UPD_DEFER_RESETSYSTEM) && TPM_UPD_DEFER_RESETSYSTEM == 1)
            gRT->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
            Status = EFI_NO_RESPONSE;
#endif
        }

    }while(0);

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
