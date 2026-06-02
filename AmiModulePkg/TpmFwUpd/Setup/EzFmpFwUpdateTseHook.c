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

/** @file EzFmpFwUpdateTseHook.c
    The file main contain the TSE eLink function implementation.
**/

#include <AmiDxeLib.h>
#include <Token.h>
#include <Setup.h>
#include <Protocol/AMIPostMgr.h>
#include "AmiTsePkg/Core/em/AMITSE/Inc/variable.h"
#include "AmiTsePkg/Core/em/AMITSE/Inc/LogoLib.h"
#include "AmiTsePkg/Core/em/AMITSE/Inc/HiiLib.h"
#include "EzFmpFwUpdateAux.h"

static EFI_HANDLE   HdlProgressBar = NULL;

/**
 * Function for show message for Tse Setup progress bar or Console print progress bar
 *
 * @param   Percent         1..100 for the percent
 *
 * @retval  EFI_SUCCESS     Function Success.
 * @retval  others          Status of function { PostManagerDisplayProgress() }
 *
 */
EFI_STATUS EFIAPI ShowProgressStatus(
    CHAR16      *Title,
    CHAR16      *PercentMsg,
    UINTN       Percent
)
{
    static CHAR16       ProgressTitle[] = L"FW Update Progress";
    static CHAR16       ProgressMsg[] = L"Starting Flush ...";

    AMI_POST_MGR_KEY    OutKey;
    EFI_STATUS          Status;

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

        // AMI_PROGRESS_BOX_INIT
        if( NULL == HdlProgressBar)
        {
            Status = PostManagerDisplayProgress(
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

        // AMI_PROGRESS_BOX_UPDATE
        Status = PostManagerDisplayProgress(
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

        // AMI_PROGRESS_BOX_CLOSE
        if( 100 == Percent )
        {
            Status = PostManagerDisplayProgress(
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

/**
 * Function for show message for Tse Setup Msg Box or Console print Msg
 *
 * @param   Msg         the string point to the msg buffer
 *
 * @retval  EFI_SUCCESS Function Success.
 * @retval  others      Status of function { PostManagerDisplayMsgBox() }
 *
 */
EFI_STATUS EFIAPI ShowSetupMsgBox(
    CHAR16      *Msg,
    UINT8       *YesNoSel   // Yes/OK: 0, No/Cancel:1
)
{
    UINT8       IntYesNoSel;
    EFI_STATUS  Status;

    // AMI_PROGRESS_BOX_CLOSE
    if( HdlProgressBar != NULL )
    {
        Status = PostManagerDisplayProgress(
                        AMI_PROGRESS_BOX_CLOSE,
                        NULL,
                        NULL,
                        NULL,
                        0,
                        &HdlProgressBar,
                        NULL
                        );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err, Error PostManagerDisplayProgress( AMI_PROGRESS_BOX_CLOSE, ... ) - %r\n", __LINE__, Status));
//            break;
        }

        HdlProgressBar = NULL;
    }

    if( NULL == YesNoSel)
    {
        return PostManagerDisplayMsgBox( L"Message",Msg,MSGBOX_TYPE_OK,&IntYesNoSel);
    }

    return PostManagerDisplayMsgBox( L"Message",Msg,MSGBOX_TYPE_YESNO,YesNoSel);
}

/**
 * Function for process the Selection File from TSE BIOS Setup.
 *
 * @param   DevicePath          The selection File of the Device Path.
 * @param   FsHandle            The File System handle of the selection file.
 * @param   FileName            The selection File Name
 * @param   Context             The input protocol call back parameter.
 *
 * @retval  VOID
 */
VOID EFIAPI ProcessSelFile(
    IN  EFI_DEVICE_PATH_PROTOCOL    *DevicePath,
    IN  EFI_FILE_PROTOCOL           *FsHandle,
    IN  CHAR16                      *FileName,
    IN  VOID                        *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    EZ_FMP_SYNC_DATA_PROTOCOL       *EzFmpSyncDataProtocol;

    EFI_FILE_PROTOCOL               *TargetFile = NULL;
    EFI_GUID                        EfiFileInfoGuid = EFI_FILE_INFO_ID;
    EFI_FILE_INFO                   *FileInfo = NULL;
    UINTN                           FileInfoSize = 0;
    UINT8                           *ReadFileBuf = NULL;

    UINTN                           SetupVarSize = 0;
    SETUP_DATA                      *SetupData;

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdateTseHook[%d] Process Selet file.\n", __LINE__));

    Status = pBS->LocateProtocol (&EzFmpSyncDataGuid, NULL, (VOID**)&EzFmpSyncDataProtocol);
    DEBUG(( DEBUG_INFO, "LocateProtocol EzFmpSyncDataProtocol:[%r]\n", Status));
    ASSERT_EFI_ERROR(Status);

    SetupData = VarGetVariable( VARIABLE_ID_SETUP, &SetupVarSize );
    if( NULL != SetupData )
    {
        EzFmpSyncDataProtocol->ExtUsed.FmpUpdType = SetupData->EzFmpUpdDevType;
    }
    
    if( NULL != FsHandle )
    {
        Status = FsHandle->Open (
                                FsHandle,
                                &TargetFile,
                                FileName,
                                EFI_FILE_MODE_READ,
                                0 );
        ASSERT_EFI_ERROR(Status);

        FileInfoSize = sizeof(EFI_FILE_INFO) + 0x100;
        Status = pBS->AllocatePool(EfiBootServicesData,FileInfoSize ,(VOID**)&FileInfo);
        ASSERT_EFI_ERROR(Status);

        Status = TargetFile->GetInfo(
                                TargetFile,
                                &EfiFileInfoGuid,
                                &FileInfoSize,
                                FileInfo );
        ASSERT_EFI_ERROR(Status);

        DEBUG(( DEBUG_INFO, "Read File Size[%x]\n", FileInfo->FileSize));
        FileInfoSize = (UINTN)FileInfo->FileSize;

        Status = pBS->AllocatePool( EfiBootServicesData, FileInfoSize, (VOID*)&ReadFileBuf );
        ASSERT_EFI_ERROR(Status);

        Status = TargetFile->Read(
                                TargetFile,
                                &FileInfoSize,
                                ReadFileBuf );
        ASSERT_EFI_ERROR(Status);
        DEBUG(( DEBUG_INFO, "Read File[%S], Addr[%x], size[%x]\n",FileName, ReadFileBuf, FileInfoSize));

        Status = TargetFile->Close ( TargetFile );
        ASSERT_EFI_ERROR(Status);

        Status = EzFmpSyncDataProtocol->SetFmpFwUpdProc( ReadFileBuf, FileInfoSize );
        if( EFI_ERROR(Status) )
        {

        }

        // Here, we need to consider the ReadFileBuf is from FMP UEFI Driver or from FMP Binary files.
        // For FMP UEFI Driver, we should not Free the resource. becuase it will residence in Memory.
        if( En_EzFmpDrv == EzFmpSyncDataProtocol->ExtUsed.FmpBinOrDrv )
        {
        }
        else if( En_EzFmpBin == EzFmpSyncDataProtocol->ExtUsed.FmpBinOrDrv )
        {
            if( ReadFileBuf )
            {
                Status = pBS->FreePool(ReadFileBuf);
                ASSERT_EFI_ERROR(Status);
            }
        }

        Status = pBS->FreePool( FileInfo );
        ASSERT_EFI_ERROR(Status);
    }
    else
    {
        Status = EzFmpSyncDataProtocol->SetFmpFwUpdProc( NULL, 0 );
        if( EFI_ERROR(Status) )
        {
            // Keep Restore the Setup Data
        }
    }

    if( SetupData )
    {
        pBS->FreePool(SetupData);
        SetupData = NULL;
    }

    ReadFileBuf = NULL;
}

/**
 * Function for process "ProcessEnterSetupHook()" callback.
 *
 * @return  VOID
 */
VOID DecideEnterSetup(VOID)
{
    EFI_STATUS                          Status = EFI_SUCCESS;

    EFI_GUID                            EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    EZ_FMP_SYNC_DATA_PROTOCOL           *EzFmpSyncDataProtocol;
    
    DEBUG(( DEBUG_INFO, "Enter DecideEnterSetup(...)\n"));

    Status = pBS->LocateProtocol (&EzFmpSyncDataGuid, NULL, (VOID**)&EzFmpSyncDataProtocol);
    DEBUG(( DEBUG_INFO, "LocateProtocol EzFmpSyncDataProtocol:[%r]\n", Status));
    ASSERT_EFI_ERROR(Status);

    EzFmpSyncDataProtocol->ProcessFile = ProcessSelFile;
    EzFmpSyncDataProtocol->ShowSetupMsgBox = ShowSetupMsgBox;
    EzFmpSyncDataProtocol->ShowProgressStatus = ShowProgressStatus;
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
