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

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include "FeLiteSupport.h"

/**
 * EzLibSafeFreePool
 *
 * @param Buffer            Pointer of Memory allocated.
 *
 */
VOID
EzLibSafeFreePool(
    IN  VOID            *Buffer
)
{
    if (Buffer != NULL)
    {
        gBS->FreePool (Buffer);
    }
}

/**
 *  Helper function called as part of the code needed
 *  to allocate the proper sized buffer for various
 *  EFI interfaces.
 *
 * @param Status            Current status
 * @param Buffer            Current allocated buffer, or NULL
 * @param BufferSize        Current buffer size needed
 *
 * @retval TRUE             if the buffer was reallocated and the caller should try the API again.
 */
BOOLEAN
EzGrowBuffer(
    IN OUT EFI_STATUS   *Status,
    IN OUT VOID         **Buffer,
    IN UINTN            BufferSize
)
{
    BOOLEAN TryAgain;
    
    //
    // If this is an initial request, buffer will be null with a new buffer size
    //
    if (!*Buffer && BufferSize)
    {
        *Status = EFI_BUFFER_TOO_SMALL;
    }
    //
    // If the status code is "buffer too small", resize the buffer
    //
    TryAgain = FALSE;
    if (*Status == EFI_BUFFER_TOO_SMALL)
    {
        EzLibSafeFreePool (*Buffer);

        *Buffer = AllocateZeroPool (BufferSize);

        if (*Buffer)
        {
            TryAgain = TRUE;
        }
        else
        {
            *Status = EFI_OUT_OF_RESOURCES;
        }
    }
    //
    // If there's an error, free the buffer
    //
    if (!TryAgain && EFI_ERROR (*Status) && *Buffer)
    {
        EzLibSafeFreePool (*Buffer);
        *Buffer = NULL;
    }
    
    return TryAgain;
}

/**
 *  Append file name to existing file name.
 *
 * @param Str1              existing file name
 * @param Str2              file name to be appended
 *
 * @return CHAR16*
 *      Allocate a new string to hold the appended result.
 *      Caller is responsible to free the returned string.
 */
CHAR16 *
FeAppendFileName (
    IN  CHAR16  *Str1,
    IN  CHAR16  *Str2
)
{
    UINTN   Size1;
    UINTN   Size2;
    UINTN   MaxLen;
    CHAR16  *Str;
    CHAR16  *TmpStr;
    CHAR16  *Ptr;
    CHAR16  *LastSlash;

    Size1 = StrSize( Str1 );
    Size2 = StrSize( Str2 );

    MaxLen = (Size1 + Size2 + sizeof(CHAR16)) / sizeof(CHAR16);
    Str   = AllocateZeroPool( Size1 + Size2 + sizeof (CHAR16) );
//    ASSERT (Str != NULL);
    if( NULL == Str )
    {
        ASSERT_EFI_ERROR( EFI_BUFFER_TOO_SMALL );
    }

    TmpStr = AllocateZeroPool( Size1 + Size2 + sizeof (CHAR16) );
    if( TmpStr == NULL )
    {
        ASSERT_EFI_ERROR( EFI_BUFFER_TOO_SMALL );
    }

    StrCpyS( Str, MaxLen, Str1 );
    if (!((*Str == '\\') && (*(Str + 1) == 0))) {
        StrCatS( Str, MaxLen, L"\\" );
    }

    StrCatS( Str, MaxLen, Str2 );

    Ptr       = Str;
    LastSlash = Str;
    while (*Ptr != 0)
    {
        if (*Ptr == '\\' && *(Ptr + 1) == '.' && *(Ptr + 2) == '.' && *(Ptr + 3) != 0)
        {
            //
            // Convert \Name\..\ to \
            // DO NOT convert the .. if it is at the end of the string. This will
            // break the .. behavior in changing directories.
            //
            StrCpyS( TmpStr, MaxLen, Ptr + 3 );
            StrCpyS( LastSlash, MaxLen - ((UINTN)LastSlash - (UINTN)Str) / sizeof(CHAR16), TmpStr );
            Ptr = LastSlash;
        }
        else if (*Ptr == '\\' && *(Ptr + 1) == '.' && *(Ptr + 2) == '\\')
        {
            //
            // Convert a \.\ to a \
            //
            StrCpyS( TmpStr, MaxLen, Ptr + 2 );
            StrCpyS( Ptr, MaxLen - ((UINTN)Ptr - (UINTN)Str) / sizeof(CHAR16), TmpStr );
            Ptr = LastSlash;
        }
        else if (*Ptr == '\\')
        {
            LastSlash = Ptr;
        }

        Ptr++;
    }

    FreePool( TmpStr );

    return Str;
}

/**
 *  Duplicate the string
 *
 * @param Src           Original string
 *
 * @return CHAR16*      Allocate a new string of the input original string
 *
 */
CHAR16 *
EzStrDuplicate (
    IN CHAR16   *Src
)
{
    CHAR16  *Dest;
    UINTN   Size;

    Size  = StrSize (Src);
    Dest  = AllocateZeroPool (Size);
//    ASSERT (Dest != NULL);
    ASSERT_EFI_ERROR( NULL==Dest ? EFI_BUFFER_TOO_SMALL : EFI_SUCCESS );
    if (Dest)
    {
        gBS->CopyMem (Dest, Src, Size);
    }

    return Dest;
}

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
)
{
    EFI_STATUS    Status;
    EFI_FILE_INFO *Buffer;
    UINTN         BufferSize;

    //
    // Initialize for GrowBuffer loop
    //
    Buffer      = NULL;
    BufferSize  = SIZE_OF_EFI_FILE_INFO + 200;

    //
    // Call the real function
    //
    while (EzGrowBuffer(&Status, (VOID **) &Buffer, BufferSize))
    {
        Status = FHand->GetInfo (
                          FHand,
                          &gEfiFileInfoGuid,
                          &BufferSize,
                          Buffer
                          );
    }

    return Buffer;
}

/**
 * Function opens and returns a file handle to the root directory of a volume.
 *
 * @param DeviceHandle              A handle for a device
 *
 * @return EFI_FILE_PROTOCOL*       A valid file handle or NULL is returned
 */
EFI_FILE_PROTOCOL*
EzLibOpenRoot (
    EFI_HANDLE                  DeviceHandle
)
{
    EFI_STATUS                      Status;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Volume;
    EFI_FILE_PROTOCOL               *File;

    File = NULL;

    //
    // File the file system interface to the device
    //
    Status = gBS->HandleProtocol (
                  DeviceHandle,
                  &gEfiSimpleFileSystemProtocolGuid,
                  (VOID *) &Volume
                  );

    //
    // Open the root directory of the volume
    //
    if (!EFI_ERROR (Status)) {
    Status = Volume->OpenVolume (
                      Volume,
                      &File
                      );
    }
    //
    // Done
    //
    return EFI_ERROR (Status) ? NULL : File;
}

EFI_STATUS
SwapByteOrder16 (
    VOID   * Src,
    VOID   * Dest,
    UINTN    Len
)
{
    UINTN   Index;
    UINT8   *Ptr1;
    UINT8   *Ptr2;

    Ptr1 = Src;
    Ptr2 = Dest;

    for (Index=0; Index < Len; Index += 2)
    {
        UINT8   Temp;

        Temp            = Ptr1[Index + 1];
        Ptr2[Index+1]   = Ptr1[Index];
        Ptr2[Index]     = Temp;
    }

    return EFI_SUCCESS;
}  

CHAR16
ToUpper (
    CHAR16  a
)
{
    if ('a' <= a && a <= 'z')
    {
        return (CHAR16) (a - 0x20);
    }
    else
    {
        return a;
    }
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
