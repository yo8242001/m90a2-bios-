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
#include <Library/DebugLib.h>
#include <Token.h>
#include <Protocol/AdapterInformation.h>
#include <Protocol/FirmwareVolume2.h>
#include <Library/DevicePathLib.h>
#include <Protocol/AMIPostMgr.h>
#include "EzFmpFwUpdateAux.h"

#define LOCAL_STR_BUFFER_LEN    0x100

CHAR16  gErrStr[LOCAL_STR_BUFFER_LEN];
BOOLEAN gInitPostScreen = FALSE;

/**
 * Function get the internal string buffer
 *
 * @retval CHAR16*      return the internal string buffer
 */
CHAR16* GetErrStrBuf()
{
    return gErrStr;
}

/**
 * Function for clear con-out string.
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of gST->ConOut->ClearScreen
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
 * @retval  EFI_SUCCESS
 * @retval  others      Status of gST->ConOut->ClearScreen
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
 * Function for Initial the Input Key TimeOut Timer
 *
 * @param   Event               Input Event Handle.
 * @param   Context             The Callback extra Context Data
 *
 * @return  VOID
 *
 */
VOID EFIAPI
InputTimeOutCallBack (
    IN  EFI_EVENT    Event,
    IN  VOID         *Context
)
{
    DEBUG(( DEBUG_INFO, "[%d]: Enter InputTimeOutCallBack(...)\n", __LINE__ ));
    *(BOOLEAN*)Context = TRUE;
    return;
}

/**
 * Function for Initial the Input Key TimeOut Timer
 *
 * @param   bInitialize         TRUE: Initial Timer Event, FALSE: Close Timer Event
 * @param   pTimeOut            Time Out Indicate falg.
 *
 * @retval  EFI_SUCCESS
 * @retval  others              Status of { CloseEvent, SetTimer, CloseEvent } function.
 *
 */
EFI_STATUS InitialInputKeyTimer(
    IN BOOLEAN      Initialize,
    IN BOOLEAN      *TimeOut,
    IN UINTN        TimeOutDuration
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    static EFI_EVENT    TimeOutEvent = NULL;

    if( TRUE == Initialize )
    {
        do
        {
            if( 0 == TimeOutDuration )
            {
                break;
            }

            *TimeOut = FALSE;
            TimeOutEvent = NULL;
            Status = gBS->CreateEvent(
                            EVT_TIMER|EVT_NOTIFY_SIGNAL,
                            TPL_NOTIFY,
                            InputTimeOutCallBack,
                            TimeOut,
                            &TimeOutEvent
                            );
            if( EFI_ERROR(Status) )
            {
                DEBUG ((DEBUG_ERROR, "  [%d]: Error for CreateEvent(InputTimeCheckCallBack) - %r\n", __LINE__, Status ));
                ASSERT_EFI_ERROR( Status );
                break;
            }

            Status = gBS->SetTimer( TimeOutEvent, TimerRelative, TimeOutDuration);
            if( EFI_ERROR(Status) )
            {
                DEBUG ((DEBUG_ERROR, "  [%d]: Error for gBS->SetTimer( TimerRelative, ...) - %r\n", __LINE__, Status ));
                break;
            }
        } while( FALSE );
    }
    // Close Event
    else
    {
        if( TimeOutEvent )
        {
            // Make sure the Timer have been release
            Status = gBS->SetTimer( TimeOutEvent, TimerCancel, 0);
            if( EFI_ERROR(Status) )
            {
                DEBUG ((DEBUG_ERROR, "  [%d]: Error for gBS->SetTimer( TimerCancel, ...) - %r\n", __LINE__, Status ));
            }
            Status = gBS->CloseEvent( TimeOutEvent );
            TimeOutEvent = NULL;
        }
    }

    if( EFI_ERROR(Status) )
    {
        DEBUG ((DEBUG_INFO, "  [%d]: Error for InitialInputKeyTimer(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function for Get Console Input Key
 *
 * @param   Key                 Console Input Key
 * @param   TimeOutDuration     TimeOut duration
 *
 * @retval  EFI_SUCCESS         Success
 * @retval  EFI_TIMEOUT         TimeOut
 * @retval  others              Status of function Set { InitialInputKeyTimer(), ReadKeyStroke() }
 *
 */
EFI_STATUS  GetInputKey( EFI_INPUT_KEY* Key, UINTN TimeOutDuration )
{
//    UINTN               EventIndex;
    EFI_STATUS          Status;
    static BOOLEAN      TimeOut =FALSE;

    if( EFI_ERROR( InitialInputKeyTimer(TRUE, &TimeOut, TimeOutDuration)) )
    {
        // Do something...
    }

    do
    {
        if( TRUE == TimeOut )
        {
            Status = EFI_TIMEOUT;
            break;
        }
//        gBS->WaitForEvent (1, &gST->ConIn->WaitForKey, &EventIndex);
        Status = gST->ConIn->ReadKeyStroke (gST->ConIn, Key);
    } while( EFI_ERROR(Status) );

    if( EFI_ERROR( InitialInputKeyTimer( FALSE, 0, 0)) )
    {
        // Do something...
    }

    return Status;
}

/**
 * Function for Identify Yes/No Key Input
 *
 * @param   Key         Console Input Key
 *
 * @retval  EFI_SUCCESS Success
 * @retval  others      Status of function { GetInputKey() }
 *
 */
EFI_STATUS GetYesNoKey(
    EFI_INPUT_KEY   *Key
)
{
    EFI_STATUS      Status;

    do
    {
        UINTN   TimeOutDuration = 300 * 1000 * 1000; // 300 Sec.

        Status = GetInputKey( Key, TimeOutDuration );
        if( EFI_ERROR(Status) )
        {
            return Status;
        }

        if( (Key->UnicodeChar == 'N') ||
            (Key->UnicodeChar == 'n') ||
            (Key->UnicodeChar == 'Y') ||
            (Key->UnicodeChar == 'y') )
        {
            break;
        }
    }
    while( 1 );

    return EFI_SUCCESS;
}

/**
 * Function for show message for Tse Setup Msg Box or Console print Msg
 *
 * @param   Msg         the string point to the msg buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  others      Status of function { ShowSetupMsgBox(), GetYesNoKey() }
 *
 */
EFI_STATUS EFIAPI ShowSetupMsgBox(
    CHAR16  *Msg,
    UINT8   *YesNoSel
)
{
    EFI_STATUS          Status;
//    UINT8               u8IntYesNoSel;
    EFI_INPUT_KEY       Key;

    EFI_GUID                    EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    EZ_FMP_SYNC_DATA_PROTOCOL   *EzFmpSyncDataProtocol;

    Status = gBS->LocateProtocol (&EzFmpSyncDataGuid, NULL, (VOID**)&EzFmpSyncDataProtocol);
    if( !EFI_ERROR(Status) )
    {
        if( EzFmpSyncDataProtocol->ShowSetupMsgBox )
            return (*EzFmpSyncDataProtocol->ShowSetupMsgBox)( Msg, YesNoSel );
    }

    if( FALSE == gInitPostScreen )
    {
        ClearScreen();
        PString( L"\n\r");
        gInitPostScreen = TRUE;
    }

    Status = PString( Msg );

    if( NULL != YesNoSel)
    {
        PString( L" (y/n) ?\n\r");
        Status = GetYesNoKey( &Key );
        if( !EFI_ERROR(Status) )
        {
            if( 'N' == Key.UnicodeChar || 'n' == Key.UnicodeChar )
            {
                *YesNoSel = MSGBOX_CANCEL;
            }
            else
            {
                *YesNoSel = MSGBOX_OK;
            }
        }
        else
        {
            if( EFI_TIMEOUT == Status)
            {
                Status = EFI_SUCCESS;
            }
            *YesNoSel = MSGBOX_CANCEL;
        }
    }
    else
    {
    }

    return Status;
}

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
    CHAR16      *Title,
    CHAR16      *PercentMsg,
    UINTN       Percent
)
{
    static BOOLEAN      Starting = FALSE;
    EFI_STATUS          Status;

    static CHAR16       ProgressTitle[] = L"Device Update Progress";
    static CHAR16       ProgressMsg[] = L"Starting Flush ...";

    EFI_GUID                    EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    EZ_FMP_SYNC_DATA_PROTOCOL   *EzFmpSyncDataProtocol;

    Title = (NULL == Title) ? ProgressTitle : Title;
    PercentMsg = (NULL == PercentMsg) ? ProgressMsg : PercentMsg;


    Status = gBS->LocateProtocol (&EzFmpSyncDataGuid, NULL, (VOID**)&EzFmpSyncDataProtocol);
    if( !EFI_ERROR(Status) )
    {
        if( EzFmpSyncDataProtocol->ShowProgressStatus )
            return (*EzFmpSyncDataProtocol->ShowProgressStatus)(Title, PercentMsg, Percent);
    }

    if( FALSE == gInitPostScreen )
    {
        ClearScreen();
        PString( L"\n\r");
        gInitPostScreen = TRUE;
    }

    if( FALSE == Starting )
    {
        Status = PString( L"Starting flash\n\r");
        Starting = TRUE;
        return Status;
    }

    Status = PString( L".");

    if( 100 == Percent )
    {
        Starting = FALSE;
        Status = PString( L"\n\rFinish\n\r");
    }

    return Status;
}

/**
 * Function for FMP FW update callback progress function
 *
 * @retval  others      Status of function { ShowProgressStatus() }
 */
EFI_STATUS
EFIAPI
ShowUpdateProgressCallBack(
    UINTN   Completion
)
{
    EFI_STATUS      Status;

    DEBUG(( DEBUG_INFO, "    CallBack Progress [%x]\n", Completion));

    Status = ShowProgressStatus( NULL, NULL, Completion );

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
EFI_STATUS  LoadUefiFmpDrv( UINT8* ImageBuf, UINTN ImageSize )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    MEMMAP_DEVICE_PATH              MemMapNode;
    EFI_HANDLE                      FmpImageHandle;
    UINTN                           ExitDataSize = 0;

    DEBUG(( DEBUG_INFO, "[%d]: Load the UEFI Driver\n", __LINE__));

    do
    {
        EFI_DEVICE_PATH_PROTOCOL    *DriverDevicePath;

        SetDevicePathNodeLength (&MemMapNode.Header, sizeof (MemMapNode));
        MemMapNode.Header.Type     = HARDWARE_DEVICE_PATH;
        MemMapNode.Header.SubType  = HW_MEMMAP_DP;
        MemMapNode.MemoryType      = EfiBootServicesCode;
        MemMapNode.StartingAddress = (EFI_PHYSICAL_ADDRESS)(UINTN)ImageBuf;
        MemMapNode.EndingAddress   = (EFI_PHYSICAL_ADDRESS)(UINTN)( ImageBuf + ImageSize );
        DriverDevicePath = AppendDevicePathNode (NULL, &MemMapNode.Header);
        if (DriverDevicePath == NULL)
        {
            Status = EFI_OUT_OF_RESOURCES;
            break;
        }

        Status = gBS->LoadImage(
                        FALSE,
                        gImageHandle,
                        DriverDevicePath,
                        ImageBuf,
                        ImageSize,
                        &FmpImageHandle
                        );
        DEBUG(( DEBUG_INFO, "  [%d]: LoadImage[FMP FFS] - %r\n", __LINE__, Status ));
        if (EFI_ERROR(Status))
        {
            break;
        }

        Status = gBS->StartImage(
                        FmpImageHandle,
                        &ExitDataSize,
                        NULL
                        );
        DEBUG ((DEBUG_INFO, "  [%d]: StartImage[FMP FFS] - %r\n", __LINE__, Status ));
        if (EFI_ERROR(Status))
        {
            break;
        }
    }while( 0 );

    if( EFI_ERROR (Status) )
    {
    }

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
 * @retval  Status      Status of function { GetFfsByGuid(), LoadUefiFmpDrv() }
 */
EFI_STATUS  LoadDriverByGuid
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

    if( FfsFile )
    {
        gBS->FreePool( FfsFile );
        FfsFile = NULL;
    }

    if( TempDevicePath )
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
