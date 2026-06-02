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

/** @file EzFileExplorer.h

  Easy File browser for getting file system protocol.
**/

#ifndef __EFI_FILE_EXPLORER__H__
#define __EFI_FILE_EXPLORER__H__

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/DevicePath.h>
#include <Guid/FileInfo.h>
#include <Protocol/SimpleFileSystem.h>

//EFI_FORWARD_DECLARATION (EZ_FILE_EXPLORER_PROTOCOL);
typedef struct _EZ_FILE_EXPLORER_PROTOCOL EZ_FILE_EXPLORER_PROTOCOL;

// The Guid can depend on different AP use.
#define EZ_FILE_EXPLORER_PROTOCOL_GUID \
  { 0xc450ba0a, 0x8a5a,  0x42cd, 0xa8, 0xa7, 0x7e, 0xd7, 0xbd, 0x0, 0x6d,0x3 }
// {C450BA0A-8A5A-42CD-A8A7-7ED7BD006D03}

#define FE_MENU_ENTRY_SIGNATURE         'EzFE'  // File Explorer Signature

#define MAX_FILE_NAME_LENGTH            0x60
#define MAX_FILE_EXTENED_NAME_LENGTH    0x10



#define FE_MEDIA_FLOPPY        0x01
#define FE_MEDIA_HARDDISK      0x02
#define FE_MEDIA_CDROM         0x03
#define FE_MEDIA_PCMCIA        0x04
#define FE_MEDIA_USB           0x05
#define FE_MEDIA_EMBED_NETWORK 0x06
#define FE_MEDIA_CDROM_CDFS    0x07   // Special type, for CDFS
#define FE_MEDIA_UNKNOW_PCI    0x08

/**
 * Define the enum type for Get File List filter
 */
typedef enum {
    EfiFileNotFilter            = 0x00,
    EfiFileMaskPattern          = 0x100,
    EfiFileSuffixAux            = 0x200
} EFI_FE_SEARCH_MASK;

typedef enum {
    EfiFeDir            = 0x01,
    EfiFeFile           = 0x02
} EFI_FE_ENTRY_TYPE;

/**
 * File system item (File or Directory) information structure
 */
typedef struct _EZ_FE_ITEM_INFO {
    EFI_DEVICE_PATH_PROTOCOL          *DevicePath;// Device path
    EFI_FILE_PROTOCOL                 *FHandle;
    UINT16                            *FileName;  // Readable File Name, Full path File name
    UINT16                            *ShortFileName;  // Readable File Name
    UINT16                            *StrManufacturer;
    UINT16                            *StrProduct;
    UINT16                            *StrDevicePath;
    UINT16                            MediaType;
    BOOLEAN                           IsRoot;    // Root
    BOOLEAN                           IsDir;     // Directory
}EZ_FE_ITEM_INFO;

/**
 * File system information link list structure.
 */
typedef LIST_ENTRY EFI_LIST_ENTRY;
typedef struct _EZ_FE_LIST_ENTRY {
    UINTN                 Signature;
    EFI_LIST_ENTRY        Link;
    EZ_FE_ITEM_INFO       FeItemInfo;
}EZ_FE_LIST_ENTRY;

/**
  Get all file system information

  @param This              Pointer of EZ_FILE_EXPLORER_PROTOCOL.
  @param SystemFsInfo      File system list
  @param NumberOfFs        Number of FileSystem

  @retval EFI_SUCCESS              Get Information successfully
  @retval EFI_INVALID_PARAMETER    SystemFsInfo is NULL
 */
typedef
EFI_STATUS
(EFIAPI *EZ_FILE_EXPLORER_GET_SYSTEM_FS_INFO) (
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN OUT  EZ_FE_LIST_ENTRY                    **SystemFsInfo,
    OUT     UINTN                               *NumberOfFs
); 

/**
  Get all file system information

  @param This               Pointer of EZ_FILE_EXPLORER_PROTOCOL.
  @param FileContext        File context
  @param DirInfo            returned Dir information
  @param NumberOfEntry      Number of Entry at DirInfo List

  @retval EFI_SUCCESS              Get Information successfully
  @retval EFI_INVALID_PARAMETER    DirInfo is NULL or MaskFlag is invalid or FHand is invalid
 */
typedef
EFI_STATUS
(EFIAPI *EZ_FILE_EXPLORER_GET_DIR_INFO)(
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN      EZ_FE_ITEM_INFO                     * FileContext,
    IN OUT  EZ_FE_LIST_ENTRY                    ** DirInfo,
    OUT     UINTN                               * NumberOfEntry
);

/**
   Set the Filter of system get files

  @param This               Pointer of EZ_FILE_EXPLORER_PROTOCOL.
  @param Flag               A pointer to EFI_FE_SEARCH_MASK enum.
  @param PatternFilter      String for filtering pattern match.

  @retval EFI_SUCCESS       Function Success.
  @return others            Fail with function.
 */
typedef
EFI_STATUS
(EFIAPI *EZ_FILE_EXPLORER_SET_FILTER) (
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN      EFI_FE_SEARCH_MASK                  Flag,
    IN      CHAR16                              *PatternFilter
);

/**
   Free all the resource that allocated for system Fs /Dir information

  @param This               Pointer of EZ_FILE_EXPLORER_PROTOCOL.
  @param ResourceInfo       Resource List

  @retval EFI_SUCCESS      Function Success.
  @return others           Fail with function.
 */
typedef
EFI_STATUS
(EFIAPI * EZ_FILE_EXPLORER_FREE_RESOURCE)(
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN OUT  EZ_FE_LIST_ENTRY                    ** ResourceInfo
);
  

/**
 * File Browser Protocol defined
 */
typedef struct _EZ_FILE_EXPLORER_PROTOCOL {
    EZ_FILE_EXPLORER_GET_SYSTEM_FS_INFO         GetSystemFsInfo;
    EZ_FILE_EXPLORER_GET_DIR_INFO               GetDirInfo;
    EZ_FILE_EXPLORER_SET_FILTER                 SetFilter;
    EZ_FILE_EXPLORER_FREE_RESOURCE              FreeResource;
} EZ_FILE_EXPLORER_PROTOCOL;


extern EFI_GUID gEzFileExplorerGuid;

#endif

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
