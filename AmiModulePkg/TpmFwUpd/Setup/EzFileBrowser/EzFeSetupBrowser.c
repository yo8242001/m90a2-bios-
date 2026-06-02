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
//**********************************************************************l

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DevicePathLib.h>
#include <Token.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AMIPostMgr.h>
#include "FileExplorerLite.h"
#include "EzFeSetupBrowser.h"

#define TSE_MAX_DISP_STRLEN 90

VOID                        *gHiiHandle;

EZ_FE_LIST_ENTRY            *gCurrentDir = NULL;
EZ_FE_LIST_ENTRY            *gNewDir;
UINTN                       gCurNumberOFS;
CHAR16                      *gStrTokRefTable = NULL;
UINT16                      gCurSelFsIdx;

EZ_FILE_EXPLORER_PROTOCOL   *gFileExplorer;

EZ_FE_LIST_ENTRY            *gEfiFileList = NULL;

//
// The define of the initial protocol vlaue.
//
EZ_FILE_BROWSER_SETUP_PROTOCOL     EzFileBrowserSetupProtocol =
{
    { 0 },                      // FeitemPrivate
    SetupSelFileCallBackFunc,   // SetupItemCallBackFunc
    SetProcFileCallBackFuncFunc,  // SetCallBackSelFunc
    NULL,                       // pTseHiiAddString
    SetProcFileSuffixFilter,    // SetSuffixFilterFunc
};

/**
 * Function for refresh device to re-connect all block IO.
 *
 * @retval  VOID
 */
VOID RefreshDevice(
    VOID
    )
{
/*
    EFI_STATUS                            Status;
    UINTN                                 HandleCount;
    EFI_HANDLE                            *HandleBuffer;
    UINTN                                 Index;
    EFI_BLOCK_IO_PROTOCOL                 *BlkIo;
    VOID                                  *Buffer;

    return;

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d],,,Enter RefreshDevice(...)\n", __LINE__));
    HandleBuffer = NULL;
    HandleCount = 0;

    Status = gBS->LocateHandleBuffer(
            ByProtocol,
            &gEfiBlockIoProtocolGuid,
            NULL,
            &HandleCount,
            &HandleBuffer
            );
    //
    // If don't find any Block/IO protocol assume no Device. Need for media
    // free system
    //
    if(HandleCount == 0)
    {
        return;
    }

    for(Index = 0; Index < HandleCount; Index++)
    {
        Status = gBS->HandleProtocol(
                        HandleBuffer[Index],
                        &gEfiBlockIoProtocolGuid,
                        (VOID**)&BlkIo
                        );
        if(EFI_ERROR(Status))
        {
            continue;
        }
        Buffer = AllocateZeroPool(BlkIo->Media->BlockSize);
        if(NULL == Buffer)
        {
            return ;
        }
        BlkIo->ReadBlocks(
                BlkIo,
                BlkIo->Media->MediaId,
                0,
                BlkIo->Media->BlockSize,
                Buffer
                );

        if(NULL != Buffer)
            gBS->FreePool(Buffer);
        gBS->DisconnectController(HandleBuffer[Index], NULL, NULL);
        Status = gBS->ConnectController(HandleBuffer[Index], NULL, NULL, TRUE);
    }

    if(NULL != HandleBuffer)
        gBS->FreePool(HandleBuffer);
*/
}

/**
 * Function for refresh device to re-connect all block IO.
 *
 * @param   FsDir       Pointer to EZ_FE_LIST_ENTRY
 * @param   SelIdx      Index of FsDir.
 *
 * @retval  EZ_FE_LIST_ENTRY
 *
 */
EZ_FE_LIST_ENTRY* GetFsItemByIdx(
    IN EZ_FE_LIST_ENTRY* FsDir,
    IN UINT16 SelIdx
)
{
    UINT16 Idx = 0;
    for( Idx=0; Idx<SelIdx; ++Idx)
    {
        FsDir = OUTTER(FsDir->Link.ForwardLink, Link, EZ_FE_LIST_ENTRY);
    }
    return FsDir;
}

/**
 * Draw No Media Pop Message
 *
 */
VOID DrawNoMediaMenu(
    VOID
)
{
    EFI_STATUS                  Status;
    static EFI_STRING_ID        MenuToken = 0;
    AMI_POST_MANAGER_PROTOCOL   *AmiPostMgr = NULL;
    UINT16                      SelItemIdx = 0;
    POSTMENU_TEMPLATE           ReturnMenuItem = { 0, { { 0, 0 }, 0 }, NULL, NULL, AMI_POSTMENU_ATTRIB_FOCUS };

    Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&AmiPostMgr);
    ASSERT_EFI_ERROR(Status);

    if( 0 == MenuToken)
    {
        MenuToken = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"Warning: No Media Device");
        ASSERT_EFI_ERROR ( MenuToken != 0 ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    }

    // Construct the Return Item in Index 0
    gStrTokRefTable[0] = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"        Return Boot Menu      ");
    ReturnMenuItem.ItemToken = gStrTokRefTable[0];
    //
    Status = AmiPostMgr->DisplayPostMenu(
                                    gHiiHandle,
                                    MenuToken,
                                    0,
                                    &ReturnMenuItem,
                                    1,
                                    &SelItemIdx);
    DEBUG(( DEBUG_INFO, "\tDisplayPostMenu(...):[%r].\n\tRetSelIdx[%d]\n", Status, SelItemIdx));
    if( EFI_ABORTED == Status )
    {
        return;
    }
    else
        ASSERT_EFI_ERROR(Status);

}

/**
 * Function for Get Last Node from Device Path
 *
 * @param   DevicePath      Pointer to EFI_DEVICE_PATH_PROTOCOL DevicePath Node structure.
 *
 * @retval  VOID*           Return the Last DevicePathNode.
 *
 */
VOID* DevicePathGetLastNode(
    IN EFI_DEVICE_PATH_PROTOCOL *DevicePath
)
{
    EFI_DEVICE_PATH_PROTOCOL    *Dp=NULL;
//---------------------------------
    if(!DevicePath)return Dp;
    for( ; !IsDevicePathEndType(DevicePath); DevicePath=NextDevicePathNode(DevicePath)) Dp = DevicePath;
    return  Dp;
}

/**
 * Function for Draw Setup Popup item for file system.
 *
 * @param   FsDir      Pointer to EZ_FE_LIST_ENTRY file system
 *
 * @retval  UINT16      Return User index selected from Setup Popup.
 *
 */
UINT16 DrawFsPage(
    IN  EZ_FE_LIST_ENTRY *FsDir
)
{
    EZ_FE_LIST_ENTRY        *FsInfoList = FsDir;
    static EFI_STRING_ID    MenuToken = 0;
    CHAR16                  *DisplayString;
    HARDDRIVE_DEVICE_PATH   *HardDriveNode;
    EFI_STATUS              Status;
    UINTN                   Idx;
    AMI_POST_MANAGER_PROTOCOL   *AmiPostMgr = NULL;
    UINT16                  SelItemIdx = 0;
    POSTMENU_TEMPLATE       *PostMenu = NULL;
    POSTMENU_TEMPLATE       ReturnMenuItem = { 0, { { 0, 0 }, 0 }, NULL, NULL, AMI_POSTMENU_ATTRIB_FOCUS };

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d]: Enter DrawFsPage(...)\n", __LINE__));

    DisplayString = AllocateZeroPool(0x100);
    ASSERT_EFI_ERROR(DisplayString != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    PostMenu = AllocateZeroPool((gCurNumberOFS+1)*sizeof(POSTMENU_TEMPLATE));
    ASSERT_EFI_ERROR(PostMenu != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&AmiPostMgr);
    ASSERT_EFI_ERROR(Status);
    if( 0 == MenuToken)
    {
        MenuToken = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"Select Media Driver");
        ASSERT_EFI_ERROR (MenuToken != 0 ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    }

    for(    Idx=0;
            Idx<gCurNumberOFS;
            ++Idx, FsInfoList = OUTTER(FsInfoList->Link.ForwardLink, Link, EZ_FE_LIST_ENTRY) )
    {

        if (FsInfoList->FeItemInfo.StrManufacturer == NULL)
        {
            if( FsInfoList->FeItemInfo.StrDevicePath != NULL && StrLen( FsInfoList->FeItemInfo.StrDevicePath ) )
            {
                UnicodeSPrint ( DisplayString, 0x100, L"%s", FsInfoList->FeItemInfo.StrDevicePath );
            }
            else
            {
                UnicodeSPrint ( DisplayString, 0x100, L"Unknow Media");
            }
        }
        else
        {
            if (FsInfoList->FeItemInfo.MediaType == FE_MEDIA_HARDDISK )
            {
                HardDriveNode = (HARDDRIVE_DEVICE_PATH *)DevicePathGetLastNode(
                                                            FsInfoList->FeItemInfo.DevicePath);
                UnicodeSPrint ( DisplayString, 0x100, L"%s - Partition %d",
                             FsInfoList->FeItemInfo.StrManufacturer,
                             (UINT32)(HardDriveNode->PartitionNumber) );
            }
            else if (FsInfoList->FeItemInfo.MediaType == FE_MEDIA_FLOPPY)
            {
                UnicodeSPrint ( DisplayString, 0x100, L"%s ", L"Floppy"  );
            }
            else if (FsInfoList->FeItemInfo.MediaType == FE_MEDIA_USB)
            {
                UnicodeSPrint ( DisplayString, 0x100, L"USB: %s %s", FsInfoList->FeItemInfo.StrManufacturer, FsInfoList->FeItemInfo.StrProduct );
            }
            else if (FsInfoList->FeItemInfo.MediaType == FE_MEDIA_EMBED_NETWORK){
                UnicodeSPrint ( DisplayString, 0x100, L"Network: %s ",
                             FsInfoList->FeItemInfo.StrManufacturer);
            }
            else if ((FsInfoList->FeItemInfo.MediaType == FE_MEDIA_CDROM) ||
                     (FsInfoList->FeItemInfo.MediaType == FE_MEDIA_CDROM_CDFS))
            {
                UnicodeSPrint ( DisplayString, 0x100, L"ATAPI: %s", FsInfoList->FeItemInfo.StrManufacturer );
            }
            else
            {
                UnicodeSPrint ( DisplayString, 0x100, L"Unknow Media");
            }
        }
        // Fix for TSE String too long to be reboot
        if( StrLen(DisplayString) > TSE_MAX_DISP_STRLEN)
        {
            CHAR16                  *tempString;
            tempString = AllocateZeroPool(0x100);
            ASSERT_EFI_ERROR (tempString != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );

            UnicodeSPrint ( tempString, 0x100, L".. %s", DisplayString+(StrLen(DisplayString)-TSE_MAX_DISP_STRLEN+4) );
            gBS->CopyMem( DisplayString, tempString, 0x100);
            DisplayString[TSE_MAX_DISP_STRLEN] = 0;
            gBS->FreePool(tempString);
        }
        gStrTokRefTable[Idx+1] = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, DisplayString);
    }

    // Construct the Return Item in Index 0
    gStrTokRefTable[0] = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"Return Boot Menu");

    ReturnMenuItem.ItemToken = gStrTokRefTable[0];
    gBS->CopyMem(&PostMenu[0], &ReturnMenuItem, sizeof(POSTMENU_TEMPLATE) );
    // Init PostMunu Item Attribute
    for(Idx=0; Idx<gCurNumberOFS; Idx++)
    {
        PostMenu[Idx+1].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
        PostMenu[Idx+1].ItemToken = gStrTokRefTable[Idx+1];
    }
    //
    Status = AmiPostMgr->DisplayPostMenu(
                                    gHiiHandle,
                                    MenuToken,
                                    0,
                                    PostMenu,
                                    (UINT16)(gCurNumberOFS+1),
                                    &SelItemIdx);
    DEBUG(( DEBUG_INFO, "\tDisplayPostMenu(...):[%r].\n\tRetSelIdx[%d]\n", Status, SelItemIdx));
    if( EFI_ABORTED == Status )
    {
        SelItemIdx = 0;
        DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d]: User Press Escape\n", __LINE__));
    }
    else
    {
        ASSERT_EFI_ERROR(Status);
    }

    gBS->FreePool(DisplayString);
    gBS->FreePool(PostMenu);

    return SelItemIdx;
}

/**
 * Function for Draw Setup Popup item for direction file system.
 *
 * @param   FsDir   Pointer to EZ_FE_LIST_ENTRY direction file system
 *
 * @retval  UINT16  Return User index selected from Setup Popup.
 *
 */
UINT16 DrawDirPage(
    IN  EZ_FE_LIST_ENTRY *FsDir
)
{
    CHAR16                  *DisplayString;
    EZ_FE_LIST_ENTRY        *FsInfoList = FsDir;
    EFI_STRING_ID           Token;
    static EFI_STRING_ID    MenuToken = 0;
    EFI_STATUS              Status;
    UINTN                   Idx;
    AMI_POST_MANAGER_PROTOCOL   *AmiPostMgr = NULL;
    UINT16                  SelItemIdx = 0;
    POSTMENU_TEMPLATE       *PostMenu = NULL;
    POSTMENU_TEMPLATE       ReturnMenuItem = { 0, { { 0, 0 }, 0 }, NULL, NULL, AMI_POSTMENU_ATTRIB_FOCUS };

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d]: Enter DrawDirPage(...)\n", __LINE__));

    DisplayString = AllocateZeroPool(0x100);
    ASSERT_EFI_ERROR ( DisplayString != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );

    PostMenu = AllocateZeroPool((gCurNumberOFS+1)*sizeof(POSTMENU_TEMPLATE));
    ASSERT_EFI_ERROR ( PostMenu != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );

    Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&AmiPostMgr);
    ASSERT_EFI_ERROR(Status);

    if( 0 == MenuToken)
    {
        MenuToken = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"Select Media File");
        ASSERT_EFI_ERROR ( MenuToken != 0 ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    }

    for(
        Idx=0;
        Idx < gCurNumberOFS;
        ++Idx, FsInfoList = OUTTER(FsInfoList->Link.ForwardLink, Link, EZ_FE_LIST_ENTRY) )
    {
        Token = gStrTokRefTable[Idx+1];

        if (FsInfoList->FeItemInfo.IsDir)
        {
            UnicodeSPrint ( DisplayString, 0x100, L"<%s>", FsInfoList->FeItemInfo.ShortFileName );
        }
        else
        {
            UnicodeSPrint(DisplayString, 0x100, L"%s", FsInfoList->FeItemInfo.ShortFileName);
        }

        if( StrLen(DisplayString) > TSE_MAX_DISP_STRLEN)
        {
            CHAR16                  *tempString;
            tempString = AllocateZeroPool(0x100);
            ASSERT_EFI_ERROR ( tempString != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
            UnicodeSPrint ( tempString, 0x100, L".. %s", DisplayString+(StrLen(DisplayString)-TSE_MAX_DISP_STRLEN+4) );
            gBS->CopyMem( DisplayString, tempString, 0x100);
            DisplayString[TSE_MAX_DISP_STRLEN] = 0;
            gBS->FreePool(tempString);
        }
        Token = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, DisplayString);
        gStrTokRefTable[Idx+1] = Token;
    }
    // Construct the Return Item in Index 0
    gStrTokRefTable[0] = (*EzFileBrowserSetupProtocol.pTseHiiAddString)(gHiiHandle, L"Return Boot Menu");
    ReturnMenuItem.ItemToken = gStrTokRefTable[0];

    gBS->CopyMem(&PostMenu[0], &ReturnMenuItem, sizeof(POSTMENU_TEMPLATE) );

    // Init PostMunu Item Attribute
    for(Idx=0; Idx<gCurNumberOFS; Idx++)
    {
        PostMenu[Idx+1].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
        PostMenu[Idx+1].ItemToken = gStrTokRefTable[Idx+1];
    }

    //
    Status = AmiPostMgr->DisplayPostMenu(
                                    gHiiHandle,
                                    MenuToken,
                                    0,
                                    PostMenu,
                                    (UINT16)(gCurNumberOFS+1),
                                    &SelItemIdx);
    DEBUG(( DEBUG_INFO, "\tDisplayPostMenu(...):[%r].\n\tRetSelIdx[%d]\n", Status, SelItemIdx));
    if( EFI_ABORTED == Status )
    {
        SelItemIdx = 0;
        DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d]: User Press Escape\n", __LINE__));
    }
    else
    {
        ASSERT_EFI_ERROR(Status);
    }

    gBS->FreePool(PostMenu);
    gBS->FreePool(DisplayString);

    return SelItemIdx;
}

/**
 * Function for duplication String.
 *
 * @param   Src     Pointer to wide-string
 *
 * @retval  CHAR16* Allocate new memory buffer the same as Source String.
 *
 */
CHAR16 *StrDup (
    IN CHAR16   *Src
)
{
  CHAR16  *Dest;
  UINTN   Size;

  Size  = (StrLen (Src) + 1) * sizeof(CHAR16);
  Dest  = AllocateZeroPool (Size);
  ASSERT_EFI_ERROR ( Dest != NULL ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
  if (Dest)
  {
      gBS->CopyMem (Dest, Src, Size);
  }

  return Dest;
}

/**
 * Function for Copy EZ_FE_ITEM_INFO structure, it will allocate the new buffer from the Source.
 *
 * @param   Dest    Pointer to destination buffer
 * @param   Sec     The source EZ_FE_ITEM_INFO structure pointer.
 *
 * @retval  VOID
 *
 */
VOID FE_ITEM_Copy(
    OUT EZ_FE_ITEM_INFO     *Dest,
    IN EZ_FE_ITEM_INFO      *Src
)
{
    gBS->CopyMem(Dest, Src, sizeof(EZ_FE_ITEM_INFO));
    Dest->DevicePath = DuplicateDevicePath(Src->DevicePath);
    Dest->FileName = StrDup(Src->FileName);
    Dest->ShortFileName= StrDup(Src->FileName);
}

/**
 * Function for TSE Setup Interactive call bcak function.
 *
 * @param   This            EZ_FILE_BROWSER_SETUP_PROTOCOL this pointer.
 * @param   CallBackFunc    After choose file, the callback function.
 * @retval  EFI_SUCCESS     Success.
 *
 */
EFI_STATUS
EFIAPI
SetProcFileCallBackFuncFunc(
    EZ_FILE_BROWSER_SETUP_PROTOCOL          *This,
    EZ_FB_PROCESS_SELECT_FILE_FUNC          CallBackFunc,
    VOID                                    *CallBackContext
)
{
    EFI_STATUS      Status = EFI_SUCCESS;

    This->FeitemPrivate.CallBackContext = CallBackContext;
    This->FeitemPrivate.ProcSelFileFunc = CallBackFunc;

    return Status;
}


/**
 * Function for TSE Setup file browser filter function.
 *
 * @param   This                    EZ_FILE_BROWSER_SETUP_PROTOCOL this pointer.
 * @param   SuffixFilter            Suffix Filter String
 * @retval  EFI_SUCCESS             Success.
 * @retval  EFI_BUFFER_TOO_SMALL    SuffixFilter is too long
 *
 */
EFI_STATUS
EFIAPI
SetProcFileSuffixFilter(
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL      *This,
    IN  CHAR16                              *SuffixFilter
)
{
    if (sizeof(This->FeitemPrivate.SuffixFilter) > StrSize(SuffixFilter))
    {
        StrCpyS( This->FeitemPrivate.SuffixFilter, FE_SUFFIX_FILTER_SIZE, SuffixFilter );
    }
    else
        return EFI_BUFFER_TOO_SMALL;

    return EFI_SUCCESS;
}

/**
 * Function for TSE Setup Interactive call bcak function.
 *
 * @param   This        EZ_FILE_BROWSER_SETUP_PROTOCOL this pointer
 * @return  VOID
 *
 */
VOID EFIAPI SetupSelFileCallBackFunc(
    EZ_FILE_BROWSER_SETUP_PROTOCOL   *This
)
{
    EFI_STATUS              Status;
    UINTN                   NumberOfFs;
    EFI_GUID                FileExplorerProtocolGuid = EZ_FILE_EXPLORER_PROTOCOL_GUID;
    UINT16                  FSSel = 0;
    EZ_FE_LIST_ENTRY        *FsSelItem = NULL;

    Status = gBS->LocateProtocol(&FileExplorerProtocolGuid, NULL, (VOID**)&gFileExplorer);
    DEBUG(( DEBUG_INFO, "EzFmpFwUpdate[%d] Locate FileExplorerProtocol - %r\n", __LINE__, Status));
    if( EFI_ERROR(Status))
    {
        // Create an Popup Warning Message
        DrawNoMediaMenu();
        return;
    }

    // Reset All Device
    RefreshDevice();

    // Initial File System List
    if(gCurrentDir)
    {
        Status = gFileExplorer->FreeResource(gFileExplorer, &gCurrentDir);
        ASSERT_EFI_ERROR(Status);
        gCurrentDir = NULL;
    }

    // Get FS information
    gFileExplorer->GetSystemFsInfo (
                                gFileExplorer,
                                &gCurrentDir,
                                &NumberOfFs
                               );
    if(NumberOfFs == 0)
    {
        DEBUG( ( DEBUG_INFO,"EzFmpFwUpdate GetSystemFsInfo NumberOfFs:[0]\n") );
        DrawNoMediaMenu();
        return;
    }
    else
    {
        // Check the file system count can't lager the MAX_HII_ADDSTRTOK_COUNT.
        // If this happen, should make the MAX_HII_ADDSTRTOK_COUNT be large.
        DEBUG(( DEBUG_INFO, "\tNumberOfFs[%d]\n", NumberOfFs));
        ASSERT_EFI_ERROR ( NumberOfFs < MAX_HII_ADDSTRTOK_COUNT ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
    }
    gCurNumberOFS = NumberOfFs;

    FSSel = DrawFsPage(gCurrentDir);
    if( 0 == FSSel )
        return;

    // Record the Current Select Index of FileSystem Handle
    gCurSelFsIdx = FSSel-1;
#if SET_FILE_FILTER == 0
     gFileExplorer->SetFilter (
                                gFileExplorer,
                                EfiFileNotFilter,
                                NULL
                                );
#else
     gFileExplorer->SetFilter (
                             gFileExplorer,
                             EfiFileMaskPattern | EfiFileSuffixAux,
                             This->FeitemPrivate.SuffixFilter
                             );
#endif
    do
    {
        // Get the Sel FileSystem Entry
        FsSelItem = GetFsItemByIdx( gCurrentDir, FSSel-1);
        if( FsSelItem->FeItemInfo.IsDir )
        {
            // Get FS information
            gFileExplorer->GetDirInfo (
                            gFileExplorer,
                            &(FsSelItem->FeItemInfo),
                            &gNewDir,
                            &NumberOfFs
                            );
            if(NumberOfFs == 0)
            {
                ASSERT_EFI_ERROR( NumberOfFs ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
                return;
            }
            else
            {
                // Check the file system count can't lager the MAX_HII_ADDSTRTOK_COUNT.
                // If this happen, should make the MAX_HII_ADDSTRTOK_COUNT be large.
                DEBUG(( DEBUG_INFO, "\tNumberOfFs[%d]\n", NumberOfFs));
                ASSERT_EFI_ERROR( NumberOfFs < MAX_HII_ADDSTRTOK_COUNT ? EFI_SUCCESS : EFI_INVALID_PARAMETER );
            }
            gFileExplorer->FreeResource(gFileExplorer, &gCurrentDir);
            gCurrentDir = gNewDir;
            gCurNumberOFS = NumberOfFs;
        }
        else
        {
            if( This->FeitemPrivate.ProcSelFileFunc )
            {
                This->FeitemPrivate.ProcSelFileFunc(
                                        FsSelItem->FeItemInfo.DevicePath,
                                        FsSelItem->FeItemInfo.FHandle,
                                        FsSelItem->FeItemInfo.FileName,
                                        This->FeitemPrivate.CallBackContext
                                        );
            }
            else
            {
                DEBUG(( DEBUG_INFO, "[%d]: Did not set the ProcSelFileFunc(...)\n", __LINE__));
            }
            break;
        }
        FSSel = DrawDirPage(gCurrentDir);
    } while( 0 != FSSel);

    return;
}

/**
 * Entry Point for File Browser
 *
 * @param   ImageHandle
 * @param   SystemTable
 *
 * @retval  EFI_SUCCESS
 *
 */
EFI_STATUS EFIAPI EzFeSetupBrowserPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_GUID        SetupDataSyncGuid = EZ_FILE_BROWSER_SETUP_PROTOCOL_GUID;

    EzFileBrowserSetupProtocol.FeitemPrivate.gHiiHandle       = &gHiiHandle;
    EzFileBrowserSetupProtocol.FeitemPrivate.ppStrTokTable    = &gStrTokRefTable;

    Status = gBS->InstallMultipleProtocolInterfaces(
                    &ImageHandle,
                    &SetupDataSyncGuid,
                    &EzFileBrowserSetupProtocol,
                    NULL);
    DEBUG((DEBUG_INFO, "EzFmpFwUpdate.c[%d]: Install Protocol EzFileBrowserSetupProtocol- %r\n", __LINE__, Status));
    ASSERT_EFI_ERROR(Status);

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
//**********************************************************************l
