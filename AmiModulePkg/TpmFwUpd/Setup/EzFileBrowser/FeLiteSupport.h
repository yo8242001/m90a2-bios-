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

/** @file FeLiteSupport.h

  Easy File browser for getting file system protocol.
**/

#ifndef _FILE_EXPLORER_LITE_SUPPORT_H_
#define _FILE_EXPLORER_LITE_SUPPORT_H_

#include "EzFileExplorer.h"

/**
 * EzLibSafeFreePool
 *
 * @param Buffer            Pointer of Memory allocated.
 *
 */
VOID
EzLibSafeFreePool (
    IN  VOID             *Buffer
);

/**
 *  Duplicate the string
 *
 * @param Src               Original string
 *
 * @return CHAR16*
 *      Allocate a new string of the input original string
 */
CHAR16 *
EzStrDuplicate (
    IN CHAR16   *Src
);

/**
 * Function gets the file information from an open file descriptor, and stores it
 * in a buffer allocated from pool.
 *
 * @param Fhand             A file handle
 *
 * @return EFI_FILE_INFO*   A pointer to a buffer with file information or NULL is returned
 */
EFI_FILE_INFO *
EzLibFileInfo (
    EFI_FILE_PROTOCOL       *FHand
);
  
CHAR16 *
FeAppendFileName (
    IN  CHAR16  *Str1,
    IN  CHAR16  *Str2
);

BOOLEAN
EzGrowBuffer (
    IN OUT EFI_STATUS   *Status,
    IN OUT VOID         **Buffer,
    IN UINTN            BufferSize
);

EFI_FILE_PROTOCOL*
EzLibOpenRoot (
    IN EFI_HANDLE                   DeviceHandle
);

EFI_STATUS
SwapByteOrder16 (
    VOID    *Src,
    VOID    *Dest,
    UINTN   Len
);

CHAR16
ToUpper (
  CHAR16  a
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
