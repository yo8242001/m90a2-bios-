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
  @brief Dynamic Debug Private Header file.

  The file contains definitions of Dynamic debug database Header and Private structure,
  macros and prototypes for internal functions.
**/

#ifndef _DYNAMIC_DEBUG_PRIVATE_H_
#define _DYNAMIC_DEBUG_PRIVATE_H_

#include "Token.h"
#include <Include/DynamicDebugDatabase.h>
#include "FileGuidNameErrorLevelTableHeader.h"

// Dynamic Debug Database Header definition
typedef struct {
    // Dynamic Debug Signature
    UINT32                  Signature;
    // Length of Dynamic Debug Database Private Structure
    UINT32                  PrivateLength;
    // Flag denotes whether PEI User configuration is already Synced or not
    BOOLEAN                 IsPeiUserConfigSynced;
    // Flag denotes whether DXE User configuration is already Synced or not
    BOOLEAN                 IsDxeUserConfigSynced;
    // Reserved flag
    UINT8                   Reserved1[2];
} DYNAMIC_DEBUG_DATABASE_HEADER;

// Dynamic Debug Database Private Structure definition
// It contains Header and dynamically created Database
typedef struct {
    DYNAMIC_DEBUG_DATABASE_HEADER   Header;
    DYNAMIC_DEBUG_DATABASE          Database;
} DYNAMIC_DEBUG_DATABASE_PRIVATE;

// Macro definitions
#define DYNAMIC_DEBUG_DATABASE_SIZE_FROM_PRIVATE_LENGTH(PrivateLength) \
        (PrivateLength-sizeof(DYNAMIC_DEBUG_DATABASE_HEADER))

#define DYNAMIC_DEBUG_DATABASE_PRIVATE_LENGTH_FROM_DATABASE_SIZE(DatabaseSize) \
        (DatabaseSize+sizeof(DYNAMIC_DEBUG_DATABASE_HEADER))

#define DYNAMIC_DEBUG_DATABASE_HEADER_FROM_PRIVATE(DynamicDebugDatabasePrivate) \
        (DYNAMIC_DEBUG_DATABASE_HEADER*)(&(DynamicDebugDatabasePrivate->Header))

#define DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate) \
        (DYNAMIC_DEBUG_DATABASE*)(&(DynamicDebugDatabasePrivate->Database))

#define DYNAMIC_DEBUG_DATABASE_PRIVATE_FROM_PPI(This) \
        (DYNAMIC_DEBUG_DATABASE_PRIVATE*)*(UINTN*)((UINT8*)This+sizeof(AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI))

#define DYNAMIC_DEBUG_DATABASE_PRIVATE_TO_PPI(This) \
        *(UINTN*)((UINT8*)This+sizeof(AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI))

#define DYNAMIC_DEBUG_PEI_TABLE(DatabasePtr, Type) \
        (Type*)((UINT8*)DatabasePtr+DatabasePtr->PeiTableOffset)

#define DYNAMIC_DEBUG_PEI_TABLE_ENTRIES(DatabasePtr) (DatabasePtr->PeiTableEntries)

#define DYNAMIC_DEBUG_DXE_TABLE(DatabasePtr, Type) \
        (Type*)((UINT8*)DatabasePtr+DatabasePtr->DxeTableOffset)

#define DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(DatabasePtr) (DatabasePtr->DxeTableEntries)

// Prototypes for internal functions
/**
  This function compares both input Guids and returns key to use in Search algorithm

  @param Guid1      Pointer to Guid1.
  @param Guid2      Pointer to Guid2.

  @retval INT32     Returns ZERO, if both the Guids are same, else difference of first different member of EFI_GUID structure
**/
INT32
CompareFileGuid (
  IN  CONST EFI_GUID *Guid1,
  IN  CONST EFI_GUID *Guid2
  );

/**
  This function searches file Guid in the table provided and returns Error Level if Guid is found in the table.

  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
  @param NumberofTableEntries           Number of entries in FileGuidPrintErrorLevelTable
  @param Guid                           File Guid to be searched in the table provided
  @param PrintErrorLevel                Pointer to update current Debug Print Error Level

  @retval EFI_STATUS                    Returns Success if Guid is found in Database, else Not Found
**/
EFI_STATUS
GetDebugPrintErrorLevelFromDatabase (
  IN        FILE_GUID_PRINT_ERROR_LEVEL_TABLE   *FileGuidPrintErrorLevelTable, 
  IN        UINT32                              NumberofTableEntries, 
  IN CONST  EFI_GUID                            *Guid, 
  IN OUT    UINT32                              *PrintErrorLevel
  );

/**
  This function searches file Guid in the table provided and sets Error Level if Guid is found in the table.

  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
  @param NumberofTableEntries           Number of entries in FileGuidPrintErrorLevelTable
  @param Guid                           File Guid to be searched in the table provided
  @param PrintErrorLevel                Debug Print Error Level to be Set/Configured

  @retval EFI_STATUS                    Returns Success if Guid is found in Database, else Not Found
**/
EFI_STATUS
SetDebugPrintErrorLevelToDatabase (
  IN        FILE_GUID_PRINT_ERROR_LEVEL_TABLE   *FileGuidPrintErrorLevelTable, 
  IN        UINT32                              NumberofTableEntries, 
  IN CONST  EFI_GUID                            *Guid, 
  IN        UINT32                              PrintErrorLevel
  );

/**
  This function Builds Dynamic Debug database from Build generated tables and maps user configuration to created database

  @param DynamicDebugUserConfig         Pointer to Dynamic Debug User configuration Database
  @param IsPeiPhase                     Flag to determine if Phase of execution is PEI

  @retval DynamicDebugDatabasePrivate    Pointer to Dynamic Debug Database Private Structure
**/
DYNAMIC_DEBUG_DATABASE_PRIVATE*
BuildDynamicDebugDatabase (
  IN  DYNAMIC_DEBUG_DATABASE    *DynamicDebugUserConfig,
  IN  BOOLEAN                   IsPeiPhase
  );

/**
  Set the Dynamic Debug User configuration

  @retval EFI_STATUS Success for successful User configuration setting, else error.
 */
EFI_STATUS
SetDynamicDebugUserConfig (
  IN  DYNAMIC_DEBUG_DATABASE    *DynamicDebugUserConfig
  );

/**
  Get/Retrieve the Dynamic Debug User configuration

  @retval Pointer to DYNAMIC_DEBUG_DATABASE User configuration if sucessfully retried, else NULL
 */
DYNAMIC_DEBUG_DATABASE*
GetDynamicDebugUserConfig (VOID);

/**
  Get pointer to the Dynamic Debug Database HOB data

  @retval Pointer to DYNAMIC_DEBUG_DATABASE HOB data configuration if successfully retried, else NULL
 */

DYNAMIC_DEBUG_DATABASE_PRIVATE*
GetDynamicDebugDatabaseHobData (VOID);

/**
  Calculate Size of the default File Guid Print Error Level PEI Table from Build generated File Guid Name Table Size

  @retval UINT32    Size of the default File Guid Print Error Level PEI Table
**/
UINT32
GetDefaultFileGuidPrintErrorLevelPeiTableSize (VOID);

/**
  Calculate Size of the default File Guid Print Error Level DXE Table from Build generated File Guid Name Table Size

  @retval UINT32    Size of the default File Guid Print Error Level DXE Table
**/
UINT32
GetDefaultFileGuidPrintErrorLevelDxeTableSize (VOID);

/**
  Create Default File Guid Print Error Level PEI Table from Build generated File Guid Name Table

  @param  FileGuidPrintErrorLevelTable    Pointer to File Guid Print Error Level Table to be updated
**/
VOID
CreateDefaultFileGuidPrintErrorLevelPeiTable (
  IN  FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable
  );

/**
  Create Default File Guid Print Error Level DXE Table from Build generated File Guid Name Table

  @param  FileGuidPrintErrorLevelTable    Pointer to File Guid Print Error Level Table to be updated
**/
VOID
CreateDefaultFileGuidPrintErrorLevelDxeTable (
  IN  FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable
  );

/**
  Creates Default File Guid Print Error Level Table from File Guid Name Table
    1) Copy the File Guid in the Table
    2) Fill the default Print Error Level Mask for each File Guid

  @param FileNameGuidTable              Pointer to File Guid Name Table.
  @param NumberofTableEntries           Number of entries in FileNameGuidTable
  @param FileGuidPrintErrorLevelTable   Pointer to File Guid PrintErrorLevel Table.
**/
VOID
CreateDefaultFileGuidPrintErrorLevelTable (
  IN  CONST FILE_GUID_NAME_TABLE                *FileNameGuidTable,
  IN        UINT32                              NumberofTableEntries,
  IN        FILE_GUID_PRINT_ERROR_LEVEL_TABLE   *FileGuidPrintErrorLevelTable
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
//**********************************************************************
