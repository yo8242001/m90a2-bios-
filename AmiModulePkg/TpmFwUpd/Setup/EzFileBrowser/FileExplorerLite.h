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

/** @file FileExplorerLite.h

  Easy File browser for getting file system protocol.
**/

#ifndef _EZ_FILE_EXPLORER_LITE_H_
#define _EZ_FILE_EXPLORER_LITE_H_

#include "EzFileExplorer.h"

EFI_STATUS
EFIAPI 
EzFeGetSystemFsInfo (
    IN      EZ_FILE_EXPLORER_PROTOCOL           * This,
    IN OUT  EZ_FE_LIST_ENTRY                    **SystemFsInfo,
    OUT     UINTN                                 *NumberOfFs
);

EFI_STATUS
EFIAPI 
EzFeGetDirInfo (
    IN EZ_FILE_EXPLORER_PROTOCOL                * This,
    IN EZ_FE_ITEM_INFO                          * FileContext,
    IN OUT  EZ_FE_LIST_ENTRY                    ** DirInfoList,
    OUT  UINTN                                  * NumberOfEntry
);

EFI_STATUS
EFIAPI 
EzFeFilter (
    IN EZ_FILE_EXPLORER_PROTOCOL                * This,
    IN EFI_FE_SEARCH_MASK                       Flag,
    IN CHAR16                                   *PatternFilter
);

EFI_STATUS
EFIAPI
EzFeFreeResource (
    IN EZ_FILE_EXPLORER_PROTOCOL                * This,
    IN OUT  EZ_FE_LIST_ENTRY                    ** ResourceInfo
);

EFI_STATUS
GetSystemFsMediaInfo (
    IN EZ_FE_ITEM_INFO                          * FileContext,
    EFI_HANDLE                                     SimpleFsHandle
);
  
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
