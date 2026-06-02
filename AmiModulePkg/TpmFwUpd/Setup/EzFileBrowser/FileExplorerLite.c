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

/** @file FileExplorerLite.c
    The C source implementation of the EzFileExplorer Protocol.
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DevicePathLib.h>
#include "FileExplorerLite.h"
#include "FeLiteSupport.h"
#include "EzFeSetupBrowser.h"

#include <IndustryStandard/Pci22.h>
#include <IndustryStandard/Atapi.h>

#include <Protocol/PciIo.h>
#include <Protocol/DiskInfo.h>
#include <Protocol/BlockIo.h>
#include <Protocol/UsbIo.h>

/**
 * Structure that defines inner EFI_PE_PRIVATE_DATA structure.
 */
typedef struct _EFI_FE_PRIVATE_DATA {
    EFI_HANDLE                      Handle;
    EZ_FILE_EXPLORER_PROTOCOL       FeProtocol;
    EFI_FE_SEARCH_MASK              SearchFlag;
    CHAR16                          FilterMatchPattern[MAX_FILE_NAME_LENGTH];
}EFI_PE_PRIVATE_DATA;

EFI_GUID gEzFileExplorerGuid        = EZ_FILE_EXPLORER_PROTOCOL_GUID;

EFI_PE_PRIVATE_DATA                 *mEfiFePrivateData;

CHAR16 * EFIAPI LibDevicePathToStr (
    IN EFI_DEVICE_PATH_PROTOCOL     *DevPath
);

/**
  Entry point for the EzFileListEntry

  @param ImageHandle            Image handle of this driver.
  @param SystemTable            Global system service table.

  @return EFI_SUCCESS
 */
EFI_STATUS
EFIAPI
EzFileListEntry (
    IN EFI_HANDLE            ImageHandle,
    IN EFI_SYSTEM_TABLE      *SystemTable
)
{
    EFI_STATUS Status;

    Status = EzFeSetupBrowserPoint( ImageHandle, SystemTable );
    if( EFI_ERROR(Status) )
    {

    }

    mEfiFePrivateData = AllocateZeroPool (sizeof(EFI_PE_PRIVATE_DATA));
    if (mEfiFePrivateData == NULL)
    {
        DEBUG(( DEBUG_ERROR, "[%d]: EzFileListEntry(...) - %r", __LINE__, EFI_OUT_OF_RESOURCES ));
        return EFI_SUCCESS;
    }
    
    mEfiFePrivateData->SearchFlag = EfiFileNotFilter; // Search All files
    
    mEfiFePrivateData->FeProtocol.GetSystemFsInfo = EzFeGetSystemFsInfo;
    mEfiFePrivateData->FeProtocol.GetDirInfo =      EzFeGetDirInfo;
    mEfiFePrivateData->FeProtocol.SetFilter =       EzFeFilter;
    mEfiFePrivateData->FeProtocol.FreeResource =    EzFeFreeResource;
    
    mEfiFePrivateData->Handle = ImageHandle;
    Status = gBS->InstallMultipleProtocolInterfaces (
                              &(mEfiFePrivateData->Handle),
                              &gEzFileExplorerGuid,
                              &(mEfiFePrivateData->FeProtocol),
                              NULL
                              );
    if (EFI_ERROR (Status))
    {
        EzLibSafeFreePool (mEfiFePrivateData);
        return Status;
    }
    
    return EFI_SUCCESS;
}

/**
 * Get all file system information
 *
 * @param This              Pointer of EZ_FILE_EXPLORER_PROTOCOL.
 * @param SystemFsInfo      File system list
 * @param NumberOfFs        Number of FileSystem
 *
 * @retval EFI_SUCCESS              Get Information successfully
 * @retval EFI_INVALID_PARAMETER    SystemFsInfo is NULL
 */
EFI_STATUS
EFIAPI 
EzFeGetSystemFsInfo (
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN OUT  EZ_FE_LIST_ENTRY                    **SystemFsInfo, 
    OUT     UINTN                                 *NumberOfFs
)
{

    UINTN                     NoSimpleFsHandles;
    EFI_HANDLE                *SimpleFsHandle;
    EFI_HANDLE                *BlkIoHandle;
    EFI_BLOCK_IO_PROTOCOL     *BlkIo;
    UINTN                     NoBlkIoHandles;
    EFI_STATUS                Status;
    
    UINTN                     Index;
    
    EZ_FE_LIST_ENTRY         *MenuEntry;
    EZ_FE_LIST_ENTRY         *MenuEntryHeader;
    
    UINTN                     OptionNumber;
    
    NoSimpleFsHandles = 0;
    
    if (SystemFsInfo == NULL)
    {
        return EFI_INVALID_PARAMETER;
    }
  
    MenuEntryHeader = NULL;
  
    //
    // Locate Handles that support BlockIo protocol
    //
    Status = gBS->LocateHandleBuffer (
                      ByProtocol,
                      &gEfiBlockIoProtocolGuid,
                      NULL,
                      &NoBlkIoHandles,
                      &BlkIoHandle
                      );

    if (!EFI_ERROR (Status))
    {
        for (Index = 0; Index < NoBlkIoHandles; Index++)
        {
            Status = gBS->HandleProtocol (
                            BlkIoHandle[Index],
                            &gEfiBlockIoProtocolGuid,
                            (VOID**)&BlkIo
                            );
            ASSERT(!EFI_ERROR(Status));
            if (EFI_ERROR (Status)) {
                continue;
            }

            //
            // Issue a dummy read to trigger reinstall of BlockIo protocol for removable media
            //
            if (BlkIo->Media->RemovableMedia)
            {
                VOID    *Buffer;

                Buffer = AllocateZeroPool (BlkIo->Media->BlockSize);
                if (NULL == Buffer)
                {
                    EzLibSafeFreePool (BlkIoHandle);
                    return EFI_OUT_OF_RESOURCES;
                }
                BlkIo->ReadBlocks (
                        BlkIo,
                        BlkIo->Media->MediaId,
                        0,
                        BlkIo->Media->BlockSize,
                        Buffer
                        );
                EzLibSafeFreePool (Buffer);
                Buffer = NULL;
            }
        }
        EzLibSafeFreePool (BlkIoHandle);
    }
  
  
    OptionNumber = 0;
  
  
    //
    // Locate Handles that support Simple File System protocol
    //
    Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiSimpleFileSystemProtocolGuid,
                  NULL,
                  &NoSimpleFsHandles,
                  &SimpleFsHandle
                  );
    if (!EFI_ERROR (Status))
    {
        //
        // Find all the instances of the File System prototocol
        //
        for (Index = 0; Index < NoSimpleFsHandles; Index++)
        {
            EFI_DEVICE_PATH_PROTOCOL    *TempDevicePath;

            MenuEntry = AllocateZeroPool(sizeof(EZ_FE_LIST_ENTRY));
            if (NULL == MenuEntry)
            {
                EzLibSafeFreePool  (SimpleFsHandle);
                return EFI_OUT_OF_RESOURCES;
            }
            MenuEntry->Signature = FE_MENU_ENTRY_SIGNATURE;
            MenuEntry->FeItemInfo.IsDir  = TRUE;
            MenuEntry->FeItemInfo.IsRoot = TRUE;
            MenuEntry->FeItemInfo.FHandle   = EzLibOpenRoot (SimpleFsHandle[Index]);
            MenuEntry->FeItemInfo.FileName   = EzStrDuplicate (L"\\");
          
            TempDevicePath                   = DevicePathFromHandle (SimpleFsHandle[Index]);
            MenuEntry->FeItemInfo.DevicePath = DuplicateDevicePath (TempDevicePath);
          
          
            GetSystemFsMediaInfo (&MenuEntry->FeItemInfo, SimpleFsHandle[Index]);
            //
            // Add to List
            // 
            OptionNumber++;
            if (MenuEntryHeader == NULL)
            {
                MenuEntryHeader = MenuEntry;
                InitializeListHead (&MenuEntryHeader->Link);
            }
            else
            {
                InsertTailList (&MenuEntryHeader->Link, &MenuEntry->Link); 
            }
        }
    }

    if (NoSimpleFsHandles != 0)
    {
        EzLibSafeFreePool (SimpleFsHandle);
    }
   
    //
    // Remember how many file system options are here
    //
    *SystemFsInfo = MenuEntryHeader;
    *NumberOfFs   = OptionNumber;
    
    return EFI_SUCCESS;
}

/**
 * Get all file system information
 *
 * @param This          Pointer of EZ_FILE_EXPLORER_PROTOCOL.
 * @param FileContext   File context
 * @param DirInfo       returned Dir information
 * @param NumberOfEntry     Number of Entry at DirInfo List
 *
 * @retval EFI_SUCCESS              Get Information successfully
 * @retval EFI_INVALID_PARAMETER    DirInfo is NULL or MaskFlag is invalid or FHand is invalid
 */
EFI_STATUS
EFIAPI 
EzFeGetDirInfo (
    IN EZ_FILE_EXPLORER_PROTOCOL                * This,
    IN EZ_FE_ITEM_INFO                          * FileContext,
    IN OUT  EZ_FE_LIST_ENTRY                   ** DirInfoList,
    OUT  UINTN                                    *NumberOfEntry
)
{
    EFI_FILE_PROTOCOL           *NewDir;
    EFI_FILE_PROTOCOL           *Dir;
    EFI_FILE_INFO             *DirInfo;
    UINTN                     BufferSize;
    UINTN                     DirBufferSize;
    UINTN                     Pass;
    EFI_STATUS                Status;
    UINTN                     OptionNumber;
    EZ_FE_LIST_ENTRY         *MenuEntry;
    EZ_FE_LIST_ENTRY         *MenuEntryHeader;

    CHAR16                    *CmpPtr1;
    CHAR16                    *CmpPtr2;
  
    UINTN                   Idx, Idx2;
    UINTN                   CmdShortLen, CmdLongLen;
    BOOLEAN                 PatternMatch = FALSE;
    UINTN                   AuxStrLen = 0;
  
    Dir             = FileContext->FHandle;
    OptionNumber    = 0;
    MenuEntryHeader = NULL;
    //
    // Open current directory to get files from it
    //
    Status = Dir->Open (
                          Dir,
                          &NewDir,
                          FileContext->FileName,
                          EFI_FILE_READ_ONLY,
                          0
                          );
    if (!FileContext->IsRoot)
    {
        Dir->Close (Dir);
    }

    if (EFI_ERROR (Status))
    {
        return Status;
    }

    DirInfo = EzLibFileInfo (NewDir);
    if (!DirInfo)
    {
        return EFI_NOT_FOUND;
    }

    if (!(DirInfo->Attribute & EFI_FILE_DIRECTORY))
    {
        EzLibSafeFreePool(DirInfo);
        return EFI_INVALID_PARAMETER;
    }

    EzLibSafeFreePool(DirInfo);
    DirBufferSize = sizeof (EFI_FILE_INFO) + 0x8000;
    DirInfo       = AllocateZeroPool (DirBufferSize);
    if (!DirInfo)
    {
        return EFI_OUT_OF_RESOURCES;
    }

    //
    // Get all files in current directory
    // Pass 1 to get Directories
    // Pass 2 to get files that are EFI images
    //
    for (Pass = 1; Pass <= 2; Pass++)
    {
        NewDir->SetPosition (NewDir, 0);
        for (;;)
        {
            BufferSize  = DirBufferSize;
            Status      = NewDir->Read (NewDir, &BufferSize, DirInfo);
            if (EFI_ERROR (Status) || BufferSize == 0)
            {
                break;
            }

            if ((DirInfo->Attribute & EFI_FILE_DIRECTORY && Pass == 2) ||
                (!(DirInfo->Attribute & EFI_FILE_DIRECTORY) && Pass == 1)
            )
            {
                //
                // Pass 1 is for Directories
                // Pass 2 is for file names
                //
                continue;
            }
// Check for Filter File system +>
            if ((mEfiFePrivateData->SearchFlag & EfiFileMaskPattern) == EfiFileMaskPattern && 
                !(DirInfo->Attribute & EFI_FILE_DIRECTORY) )
            {
                CmdLongLen = StrLen (DirInfo->FileName);
                CmdShortLen = StrLen (mEfiFePrivateData->FilterMatchPattern);
                AuxStrLen = 0;
                if(mEfiFePrivateData->SearchFlag & EfiFileSuffixAux)
                {
                    AuxStrLen = 1;
                }
                PatternMatch = FALSE;
                if( CmdLongLen > CmdShortLen )
                {
                    CmpPtr1 = DirInfo->FileName;
                    CmpPtr2 = mEfiFePrivateData->FilterMatchPattern;
                    for( Idx=0; Idx<CmdLongLen && !PatternMatch; ++Idx, ++CmpPtr1)
                    {
                        for( Idx2=0; Idx2<(CmdShortLen+AuxStrLen); ++Idx2)
                        {
                            if (ToUpper (*(CmpPtr1+Idx2)) != ToUpper (*(CmpPtr2+Idx2)) )
                                break;
                        }
                        if( Idx2 == (CmdShortLen+AuxStrLen) )
                            PatternMatch = TRUE;
                    }      
                }
                if( !PatternMatch )
                {
                    continue;      
                }
            }
        
// <+
            MenuEntry = AllocateZeroPool (sizeof(EZ_FE_LIST_ENTRY));
            if (NULL == MenuEntry)
            {
                return EFI_OUT_OF_RESOURCES;
            }
            MenuEntry->Signature = FE_MENU_ENTRY_SIGNATURE;
            MenuEntry->FeItemInfo.IsDir  = (BOOLEAN) ((DirInfo->Attribute & EFI_FILE_DIRECTORY) == EFI_FILE_DIRECTORY);
            MenuEntry->FeItemInfo.IsRoot = FALSE;
            MenuEntry->FeItemInfo.FHandle    = NewDir;
            MenuEntry->FeItemInfo.FileName = FeAppendFileName (
                                                          FileContext->FileName,
                                                          DirInfo->FileName
                                                          );
            MenuEntry->FeItemInfo.ShortFileName = EzStrDuplicate (
                                                          DirInfo->FileName
                                                          );
            MenuEntry->FeItemInfo.DevicePath = FileDevicePath (
                                                           MenuEntry->FeItemInfo.FHandle,
                                                           MenuEntry->FeItemInfo.FileName
                                                           );

            //
            // Add to List
            // 
            OptionNumber++;
            if (MenuEntryHeader == NULL)
            {
                MenuEntryHeader = MenuEntry;
                InitializeListHead (&MenuEntryHeader->Link);
            }
            else
            {
                InsertTailList (&MenuEntryHeader->Link, &MenuEntry->Link); 
            }
        }
    }

    *NumberOfEntry = OptionNumber;
    *DirInfoList   = MenuEntryHeader;
    EzLibSafeFreePool (DirInfo);
  
    return EFI_SUCCESS;
}

/**
 *  Set the Filter of system get files
 *
 * @param This              Pointer of EZ_FILE_EXPLORER_PROTOCOL.
 * @param Flag              A pointer to EFI_FE_SEARCH_MASK enum.
 * @param PatternFilter     String for filtering pattern match.
 *
 * @retval EFI_SUCCESS      Function Success.
 * @return others           fail with function.
 */
EFI_STATUS
EFIAPI 
EzFeFilter (
  IN EZ_FILE_EXPLORER_PROTOCOL                  *This,
  IN EFI_FE_SEARCH_MASK                         Flag,
  IN CHAR16                                     *PatternFilter
)
{
    if( Flag == EfiFileNotFilter)
    {
        mEfiFePrivateData->SearchFlag = EfiFileNotFilter;
        return EFI_SUCCESS;
    }

    if ((Flag & EfiFileMaskPattern) == EfiFileMaskPattern)
    {
        if (StrSize (PatternFilter) <= MAX_FILE_EXTENED_NAME_LENGTH)
        {
            mEfiFePrivateData->SearchFlag |= EfiFileMaskPattern;
            StrnCpyS(
                mEfiFePrivateData->FilterMatchPattern,
                MAX_FILE_NAME_LENGTH,
                PatternFilter,
                MAX_FILE_EXTENED_NAME_LENGTH );
        }
    }

    if ((Flag & EfiFileSuffixAux) == EfiFileSuffixAux)
    {
        mEfiFePrivateData->SearchFlag |= EfiFileSuffixAux;
    }

    return EFI_SUCCESS;
}

/**
 *  Free all the resource that allocated for system Fs /Dir information
 *
 * @param This              Pointer of EZ_FILE_EXPLORER_PROTOCOL.
 * @param ResourceInfo      Resource List
 *
 * @retval EFI_SUCCESS      Function Success.
 * @return others           fail with function.
 */
EFI_STATUS
EFIAPI
EzFeFreeResource (
    IN EZ_FILE_EXPLORER_PROTOCOL                * This,
    IN OUT  EZ_FE_LIST_ENTRY                   ** ResourceInfo
)
{
    EZ_FE_LIST_ENTRY  *FeEntry;
    EFI_LIST_ENTRY     *List;
    EFI_LIST_ENTRY     *TList;

    if ((ResourceInfo == NULL) || (*ResourceInfo == NULL))
    {
        return EFI_SUCCESS;
    }

    List = &((*ResourceInfo)->Link);
    TList = List->ForwardLink;
    while ((TList != NULL) && (TList != List))
    {
        FeEntry = CR(TList, EZ_FE_LIST_ENTRY, Link, FE_MENU_ENTRY_SIGNATURE);
        EzLibSafeFreePool(FeEntry->FeItemInfo.DevicePath);
        EzLibSafeFreePool(FeEntry->FeItemInfo.FileName);
        EzLibSafeFreePool(FeEntry->FeItemInfo.ShortFileName);  // Chk+
        EzLibSafeFreePool(FeEntry->FeItemInfo.StrManufacturer);// Chk+
        EzLibSafeFreePool(FeEntry->FeItemInfo.StrProduct);     // Chk+
        EzLibSafeFreePool(FeEntry->FeItemInfo.StrDevicePath);  // Chk+
//        EzLibSafeFreePool(FeEntry->FeItemInfo.Info);
        TList = TList->ForwardLink;
        EzLibSafeFreePool(FeEntry);
    }

    FeEntry = CR(List, EZ_FE_LIST_ENTRY, Link, FE_MENU_ENTRY_SIGNATURE);
    EzLibSafeFreePool(FeEntry->FeItemInfo.DevicePath);
    EzLibSafeFreePool(FeEntry->FeItemInfo.FileName);
    EzLibSafeFreePool(FeEntry->FeItemInfo.ShortFileName);
    EzLibSafeFreePool(FeEntry->FeItemInfo.StrManufacturer);
    EzLibSafeFreePool(FeEntry->FeItemInfo.StrProduct);
    EzLibSafeFreePool(FeEntry->FeItemInfo.StrDevicePath);      // Chk+
//    EzLibSafeFreePool(FeEntry->FeItemInfo.Info);
    EzLibSafeFreePool(FeEntry);

    *ResourceInfo = NULL;

    return EFI_SUCCESS;
}  

/**
 * Get the Media Info from File System
 *
 * @param This              Pointer of EZ_FILE_EXPLORER_PROTOCOL.
 * @param EFI_HANDLE        Point to the File Sytem Handle
 *
 * @retval EFI_SUCCESS      Function Success.
 * @return others           fail with function Set { HandleProtocol(), LocateDevicePath(), {EFI_PCI_IO_PROTOCOL}, {EFI_USB_IO_PROTOCOL}, {EFI_BLOCK_IO_PROTOCOL} }.
 */
EFI_STATUS
GetSystemFsMediaInfo (
    IN EZ_FE_ITEM_INFO                          * FileContext,
    EFI_HANDLE                                  SimpleFsHandle
)
/*
  Get system Media Information
*/  
{
    EFI_STATUS                  Status;

    EFI_PCI_IO_PROTOCOL         *PciIo;
    PCI_TYPE00                  Pci;
    EFI_HANDLE                  PciHandle;

    EFI_HANDLE                  UsbIoHandle;
    EFI_USB_IO_PROTOCOL         *UsbIo;
    EFI_USB_DEVICE_DESCRIPTOR   UsbDeviceDescriptor;
    UINT16                      *LangIDTable;
    UINT16                      LangTableSize;
    CHAR16                      *TempStr16;
    CHAR16                      *StrDPath = NULL;
  
  
    EFI_DISK_INFO_PROTOCOL      *DiskInfoIo;
    ATA5_IDENTIFY_DATA          IndentifyInfo;
    UINT32                      IndentifyInfoSize;
    EFI_HANDLE                  DiskIoInfoHandle;

    ATAPI_INQUIRY_DATA          InquiryData;
    UINT32                      InquiryDataSize;


    EFI_DEVICE_PATH_PROTOCOL    *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL    *TempDevicePath;
    VOID                        *SaveDp;

    //
    // First Get the device path of SimpleFileSystem protocol handle
    //
    DevicePath = NULL;
    Status = gBS->HandleProtocol (
                  SimpleFsHandle,
                  &gEfiDevicePathProtocolGuid,
                  (VOID**)&DevicePath
                  );
    if (EFI_ERROR (Status))
    {
        return Status;
    }
  
    TempDevicePath = DuplicateDevicePath (DevicePath);
    SaveDp = TempDevicePath;
    StrDPath = ConvertDevicePathToText( TempDevicePath, TRUE, TRUE );
  
    //
    // Locate PCI IO protocol handle that best match the Device path
    //
    Status = gBS->LocateDevicePath (
                 &gEfiPciIoProtocolGuid,
                 &TempDevicePath,
                 &PciHandle
                 );
    if (EFI_ERROR (Status))
    {
        EzLibSafeFreePool(SaveDp);     // Chk+
        EzLibSafeFreePool(StrDPath);   // Chk+
        return Status;
    }
  
    Status = gBS->HandleProtocol (
                 PciHandle, 
                 &gEfiPciIoProtocolGuid, 
                 (VOID**)&PciIo);

    if (EFI_ERROR (Status))
    {
        EzLibSafeFreePool(SaveDp);     // Chk +
        EzLibSafeFreePool(StrDPath);   // Chk +
        return Status;
    }
  
    Status = PciIo->Pci.Read (
                    PciIo,
                    EfiPciIoWidthUint32,
                    0,
                    sizeof(Pci) / sizeof(UINT32),
                    &Pci);

    if (EFI_ERROR (Status))
    {
        EzLibSafeFreePool(SaveDp);     // Chk +
        EzLibSafeFreePool(StrDPath);   // Chk +
        return Status;
    }
  
    EzLibSafeFreePool (SaveDp);
    FileContext->MediaType = 0;         // Chk +
  
    if ((Pci.Hdr.ClassCode[2] == PCI_CLASS_SERIAL) && (Pci.Hdr.ClassCode[1] == PCI_CLASS_SERIAL_USB) )
    {
     
        TempDevicePath = DuplicateDevicePath (DevicePath);
        SaveDp = TempDevicePath;

        //
        // Locate USB IO protocol handle that best match the Device path
        //
        Status = gBS->LocateDevicePath (
                    &gEfiUsbIoProtocolGuid,
                    &TempDevicePath,
                    &UsbIoHandle
                    );
        if (EFI_ERROR (Status))
        {
            EzLibSafeFreePool(SaveDp);     // Chk+
            EzLibSafeFreePool(StrDPath);   // Chk+
            return Status;
        }
        EzLibSafeFreePool (SaveDp);

        //
        // If USB, try to locate USB IO to get device description
        // 
        Status = gBS->HandleProtocol (
                      UsbIoHandle,
                      &gEfiUsbIoProtocolGuid,
                      (VOID**)&UsbIo
                      );
         
        if (EFI_ERROR (Status))
        {
            return Status;;
        }
        UsbIo->UsbGetDeviceDescriptor (
                                UsbIo,
                                &UsbDeviceDescriptor
                                );
        UsbIo->UsbGetSupportedLanguages (
                                UsbIo,
                                &LangIDTable,
                                &LangTableSize
                                );
        //
        // Manufacture Str
        // 
        TempStr16 = NULL;
        UsbIo->UsbGetStringDescriptor (
                                UsbIo,
                                LangIDTable[0],
                                UsbDeviceDescriptor.StrManufacturer,
                                &TempStr16
                                );
        FileContext->StrManufacturer = TempStr16;
        //
        // Product Str
        //
        TempStr16 = NULL;
        UsbIo->UsbGetStringDescriptor (
                                UsbIo,
                                LangIDTable[0],
                                UsbDeviceDescriptor.StrProduct,
                                &TempStr16
                                );
        FileContext->StrProduct = TempStr16;
        FileContext->MediaType = FE_MEDIA_USB;
    }
    else if  ((Pci.Hdr.ClassCode[2] == PCI_CLASS_MASS_STORAGE))
    {
        TempDevicePath = DuplicateDevicePath (DevicePath);
        SaveDp = TempDevicePath;

        //
        // Locate Disk Info IO protocol handle that best match the Device path
        //
        Status = gBS->LocateDevicePath (
                        &gEfiDiskInfoProtocolGuid,
                        &TempDevicePath,
                        &DiskIoInfoHandle
                        );
        if (EFI_ERROR (Status))
        {
            EzLibSafeFreePool(SaveDp);     // Chk+
            EzLibSafeFreePool(StrDPath);   // Chk+
            return Status;
        }
        EzLibSafeFreePool (SaveDp);

        Status = gBS->HandleProtocol (
                        DiskIoInfoHandle,
                        &gEfiDiskInfoProtocolGuid,
                        (VOID**)&DiskInfoIo
                        );

        if (EFI_ERROR (Status))
        {
            return Status;
        }
        //
        // If IDE
        //
        // Now the Core 4640 support the AHCI Mode to Identify HardDriver Identify
        if (Pci.Hdr.ClassCode[1] == PCI_CLASS_MASS_STORAGE_IDE || Pci.Hdr.ClassCode[1] == 0x06)
        {
            //
            // Get Interface
            //
            InquiryDataSize = sizeof (ATAPI_INQUIRY_DATA);
            Status = DiskInfoIo->Inquiry (
                        DiskInfoIo,
                        &InquiryData,
                        &InquiryDataSize
                        );
            if (EFI_ERROR (Status))
            {
                FileContext->MediaType = FE_MEDIA_HARDDISK;
            }
            else
            {
                if((InquiryData.peripheral_type & 0x1F) == 0x05)
                {
                    FileContext->MediaType = FE_MEDIA_CDROM;
                }
            }
     
            IndentifyInfoSize = sizeof(ATA5_IDENTIFY_DATA);
            DiskInfoIo->Identify (
                        DiskInfoIo,
                        &IndentifyInfo,
                        &IndentifyInfoSize
                        );

            FileContext->StrManufacturer = AllocateZeroPool(0x60);
            SwapByteOrder16 (IndentifyInfo.ModelName, IndentifyInfo.ModelName, 40);
            IndentifyInfo.ModelName[39] = 0x00; // make sure the last char is zero
            AsciiStrToUnicodeStrS( IndentifyInfo.ModelName, FileContext->StrManufacturer, 0x60 );
        }
    }
    // Chk +>
    FileContext->StrDevicePath = StrDPath;
    // <+ Chk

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
