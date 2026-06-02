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

/** @file
  @brief File Guid Name Error Level Table Header file.

  The file contains definitions of File Guid Name Error Level Table structures.
**/

#ifndef __FILE_GUID_NAME_ERRORLEVEL_TABLE_HEADER__H__
#define __FILE_GUID_NAME_ERRORLEVEL_TABLE_HEADER__H__

#include <Uefi/UefiBaseType.h>

typedef struct{
  EFI_GUID      Guid;
  UINT32        PrintErrorLevel;
} FILE_GUID_PRINT_ERROR_LEVEL_TABLE;

typedef struct{
  EFI_GUID      Guid;
  CHAR8         *Name;
} FILE_GUID_NAME_TABLE;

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
//**********************************************************************
