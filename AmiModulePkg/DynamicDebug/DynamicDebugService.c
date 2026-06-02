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

/** @file DynamicDebugService.c

    Common Service routines for both PEI and DXE Dynamic Debug modules implementation
**/

//----------------------------------------------------------------------

#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/HobLib.h>

#include "DynamicDebugPrivate.h"

static EFI_GUID gDynamicDebugDatabaseGuid = DYNAMIC_DEBUG_DATABASE_GUID;

/**
  Get pointer to the Dynamic Debug Database HOB data

  @retval Pointer to DYNAMIC_DEBUG_DATABASE HOB data configuration if successfully retried, else NULL
 */

DYNAMIC_DEBUG_DATABASE_PRIVATE*
GetDynamicDebugDatabaseHobData (VOID) {
    EFI_HOB_GUID_TYPE   *DynamicDebugGuidHob = GetFirstGuidHob(&gDynamicDebugDatabaseGuid);

    if (DynamicDebugGuidHob) {
        return GET_GUID_HOB_DATA (DynamicDebugGuidHob);
    } 

    return NULL;
}

/**
  This function compares both input Guids and returns key to use in Search algorithm

  @param Guid1      Pointer to Guid1.
  @param Guid2      Pointer to Guid2.

  @retval INT32     Returns ZERO, if both the guids are same, else difference of first different member of EFI_GUID structure
**/
INT32
CompareFileGuid (
  IN  CONST EFI_GUID *Guid1,
  IN  CONST EFI_GUID *Guid2
  )
{
    UINT8 i;

    if (Guid1->Data1 != Guid2->Data1) return (Guid1->Data1 < Guid2->Data1) ? -1 : 1;
    if (Guid1->Data2 != Guid2->Data2) return Guid1->Data2 - Guid2->Data2;
    if (Guid1->Data3 != Guid2->Data3) return Guid1->Data3 - Guid2->Data3;

    for (i = 0; i<8; i++) {
        if (Guid1->Data4[i] != Guid2->Data4[i]) return Guid1->Data4[i] - Guid2->Data4[i];
    }
    return 0;
}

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
  )
{
    INT32 Low = 0;
    INT32 High = (INT32)(NumberofTableEntries-1);

    while(Low<=High){
        INT32 i;
        INT32 CompareResult;

        i = (Low+High)/2;
        CompareResult = CompareFileGuid(&(FileGuidPrintErrorLevelTable[i].Guid),Guid);
        if ( CompareResult < 0 ) Low = i+1;
        else if ( CompareResult > 0 ) High = i-1;
        else {
            // LOAD_DEFAULT_IDENTIFICATION_VALUE is magic number to check if table is configured.
            // If it is configured, value found in table is returned.
            if (FileGuidPrintErrorLevelTable[i].PrintErrorLevel != LOAD_DEFAULT_IDENTIFICATION_VALUE) {
                *PrintErrorLevel = FileGuidPrintErrorLevelTable[i].PrintErrorLevel;
            } else {
                // If not configured, input PrintErrorLevel is returned with out modification.
                // And input Print Error Level value will be updated in the database.
                FileGuidPrintErrorLevelTable[i].PrintErrorLevel = *PrintErrorLevel;
            }
            return EFI_SUCCESS;
        }
    }
    return EFI_NOT_FOUND;
}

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
  )
{
    INT32 Low = 0;
    INT32 High = (INT32)(NumberofTableEntries-1);

    while(Low<=High){
        INT32 i;
        INT32 CompareResult;

        i = (Low+High)/2;
        CompareResult = CompareFileGuid(&(FileGuidPrintErrorLevelTable[i].Guid),Guid);
        if ( CompareResult < 0 ) Low = i+1;
        else if ( CompareResult > 0 ) High = i-1;
        else {
            // Update the Table with Input Print Error Level
            FileGuidPrintErrorLevelTable[i].PrintErrorLevel = PrintErrorLevel;
            return EFI_SUCCESS;
        }
    }
    return EFI_NOT_FOUND;
}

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
  )
{
    // Calculate File Guid Print Error Level Table Size
    UINT32  TableSize = NumberofTableEntries*sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE);

    // File Guid-Error Level table
    if (TableSize) {
        UINT32  Index = 0;
        // Go through Auto generated Module/File Guid Name table and create File Guid-Error Level table 
        for(Index=0; Index <NumberofTableEntries; Index++) {
            //Copy Guid
            CopyGuid (&(FileGuidPrintErrorLevelTable[Index].Guid), &(FileNameGuidTable[Index].Guid));
            // Assign default Print Error Level
            FileGuidPrintErrorLevelTable[Index].PrintErrorLevel = LOAD_DEFAULT_IDENTIFICATION_VALUE;
        }
    }
}

/**
  This function Validates User config database, checks for compatibility and updates current Database with User configuration

  @param DynamicDebugDatabasePrivate    Pointer to Dynamic Debug Database Private Structure
  @param DynamicDebugUserConfig         Pointer to Dynamic Debug User configuration Database

  @retval EFI_STATUS                    Returns Success
**/
EFI_STATUS
MapDynamicDebugUserConfigToDatabase (
  IN  DYNAMIC_DEBUG_DATABASE_PRIVATE    *DynamicDebugDatabasePrivate,
  IN  DYNAMIC_DEBUG_DATABASE            *DynamicDebugUserConfig
  ) 
{
    EFI_STATUS                          Status;
    UINT32                              TableIndex;
    DYNAMIC_DEBUG_DATABASE_HEADER       *DynamicDebugDatabaseHeader = DYNAMIC_DEBUG_DATABASE_HEADER_FROM_PRIVATE(DynamicDebugDatabasePrivate);
    DYNAMIC_DEBUG_DATABASE              *DynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate);
    FILE_GUID_PRINT_ERROR_LEVEL_TABLE   *FileGuidPrintErrorLevelTable = NULL;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // If the User Config data is not available, then return.
    if (DynamicDebugUserConfig == NULL) {
        DEBUG ((DEBUG_INFO, "DynamicDebugUserConfig is NULL... return !\n"));
        return EFI_SUCCESS;
    }

    // Check for User Config compatibility by checking Version
    if (DynamicDebugUserConfig->Version != DynamicDebugDatabase->Version) {
        DEBUG ((DEBUG_ERROR, "DynamicDebugUserConfig is not compatible... return !\n"));
        return EFI_UNSUPPORTED;
    }

    // Check for UserConfig Sync flag
    // If it is already Synced, no need to sync with User config again.
    // Check for both PEI and DXE sync flags
    if (DynamicDebugDatabaseHeader->IsPeiUserConfigSynced && \
            DynamicDebugDatabaseHeader->IsDxeUserConfigSynced) {
        DEBUG ((DEBUG_INFO, "DynamicDebugData is already Synced with User configuration... return...!!!\n"));
        return EFI_SUCCESS;
    }

    // If PEI config is not already Synced, Sync it now.
    if (DynamicDebugDatabaseHeader->IsPeiUserConfigSynced == FALSE) {
        DEBUG ((DEBUG_INFO, "DynamicDebugData is NOT Synced with User configuration... Sync Pei Database...!!!\n"));

        // Update Sync flag
        DynamicDebugDatabaseHeader->IsPeiUserConfigSynced = TRUE;

        // Fill Global and Phase level values
        DynamicDebugDatabase->GlobalPrintSupport = DynamicDebugUserConfig->GlobalPrintSupport;
        DynamicDebugDatabase->GlobalPrintErrorLevel = DynamicDebugUserConfig->GlobalPrintErrorLevel;
    
        DynamicDebugDatabase->PeiPrintSupport = DynamicDebugUserConfig->PeiPrintSupport;
        DynamicDebugDatabase->PeiPrintErrorLevel = DynamicDebugUserConfig->PeiPrintErrorLevel;
        DynamicDebugDatabase->PeiModuleView = DynamicDebugUserConfig->PeiModuleView;
    
        DynamicDebugDatabase->DxePrintSupport = DynamicDebugUserConfig->DxePrintSupport;
        DynamicDebugDatabase->DxePrintErrorLevel = DynamicDebugUserConfig->DxePrintErrorLevel;
        DynamicDebugDatabase->DxeModuleView = DynamicDebugUserConfig->DxeModuleView;
    
        // Update PEI table with User Config data
        TableIndex=0;
        while (TableIndex < DynamicDebugUserConfig->PeiTableEntries) {
            FileGuidPrintErrorLevelTable = DYNAMIC_DEBUG_PEI_TABLE(DynamicDebugUserConfig, FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
            Status = SetDebugPrintErrorLevelToDatabase (
                            DYNAMIC_DEBUG_PEI_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                            DYNAMIC_DEBUG_PEI_TABLE_ENTRIES(DynamicDebugDatabase),
                            &(FileGuidPrintErrorLevelTable[TableIndex].Guid), 
                            FileGuidPrintErrorLevelTable[TableIndex].PrintErrorLevel);
    
            //Increase Table Index
            TableIndex++;
        }

    } else {
        DEBUG ((DEBUG_INFO, "DynamicDebugData Pei Database is already Synced...!!!\n"));
    }

    // If DXE config is not already Synced, Sync it now.
    // DXE table is special case, check for DXE entries also to Sync it
    if ( (DynamicDebugDatabaseHeader->IsDxeUserConfigSynced == FALSE) && \
            DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(DynamicDebugDatabase) ) {
        DEBUG ((DEBUG_INFO, "DynamicDebugData DXE database is NOT Synced with User configuration... Sync DXE Database...!!!\n"));

        // Update Sync flag
        DynamicDebugDatabaseHeader->IsDxeUserConfigSynced = TRUE;

        // Update DXE table with User Config data
        TableIndex=0;
        while (TableIndex < DynamicDebugUserConfig->DxeTableEntries) {
            FileGuidPrintErrorLevelTable = DYNAMIC_DEBUG_DXE_TABLE(DynamicDebugUserConfig, FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
            Status = SetDebugPrintErrorLevelToDatabase (
                            DYNAMIC_DEBUG_DXE_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                            DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(DynamicDebugDatabase),
                            &(FileGuidPrintErrorLevelTable[TableIndex].Guid), 
                            FileGuidPrintErrorLevelTable[TableIndex].PrintErrorLevel);
    
            //Increase Table Index
            TableIndex++;
        }
    }

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return EFI_SUCCESS;
}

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
  )
{
    DYNAMIC_DEBUG_DATABASE_PRIVATE          *DynamicDebugDatabasePrivate =  NULL;
    DYNAMIC_DEBUG_DATABASE_PRIVATE          *DynamicDebugDatabaseHobPrivate =  NULL;
    DYNAMIC_DEBUG_DATABASE_HEADER           *DynamicDebugDatabaseHeader =  NULL;
    DYNAMIC_DEBUG_DATABASE                  *DynamicDebugHobDatabase = NULL;
    DYNAMIC_DEBUG_DATABASE                  *DynamicDebugDatabase =  NULL;
    BOOLEAN                                 IsValidHobFound = FALSE;
    UINT32                                  DatabaseSize;
    UINT32                                  PrivateLength = 0;
    FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable = NULL;
    UINT32                                  SizeofPeiTable = 0;
    UINT32                                  SizeofDxeTable = 0;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Get PEI and DXE Tables with Size
    SizeofPeiTable = GetDefaultFileGuidPrintErrorLevelPeiTableSize ();
    SizeofDxeTable = GetDefaultFileGuidPrintErrorLevelDxeTableSize ();

    // Private Length includes
    // 1. Default Private Structure Size
    // 2. Build Generated PEI Table Size
    // 3. Build Generated DXE Table Size
    PrivateLength = sizeof(DYNAMIC_DEBUG_DATABASE_PRIVATE)+ SizeofPeiTable+ SizeofDxeTable;

    // IsPeiPhase flag is TRUE for PEI and FALSE for DXE phase
    if (IsPeiPhase) {

        // Create Hob in PEI phase
        DynamicDebugDatabasePrivate = BuildGuidHob (
                                          &gDynamicDebugDatabaseGuid,
                                          PrivateLength );
        if (DynamicDebugDatabasePrivate == NULL) {
            DEBUG ((DEBUG_ERROR, "Failed to allocate memory for DynamicDebugDatabasePrivate! \n"));
            return NULL;
        }

        // Clear the memory allocated
        ZeroMem (DynamicDebugDatabasePrivate, PrivateLength);

    } else {
        // Locate Hob and use in DXE phase
        DynamicDebugDatabaseHobPrivate = GetDynamicDebugDatabaseHobData();

        // Validate PEI Hob
        if ( (DynamicDebugDatabaseHobPrivate != NULL) && \
                (DynamicDebugDatabaseHobPrivate->Header.Signature == DYNAMIC_DEBUG_SIGNATURE)) {
            // Valid Hob is found
            IsValidHobFound = TRUE;

            // Update Private Length
            PrivateLength = DynamicDebugDatabaseHobPrivate->Header.PrivateLength;

            // Hob Data contains only PEI Table size so add DXE size to it
            PrivateLength += SizeofDxeTable;
        }

        // We are in Dxe
        // Allocate memory for Dynamic Debug Database Private structure
        //
        DynamicDebugDatabasePrivate = (DYNAMIC_DEBUG_DATABASE_PRIVATE*)AllocateZeroPool (PrivateLength);
        if (DynamicDebugDatabasePrivate == NULL) {
            DEBUG ((DEBUG_ERROR, "Failed to allocate memory for DynamicDebugDatabasePrivate! \n"));
            return NULL;
        }
    }

    // Get Pointer to Dynamic Debug Header and Database
    DynamicDebugDatabaseHeader = DYNAMIC_DEBUG_DATABASE_HEADER_FROM_PRIVATE(DynamicDebugDatabasePrivate);
    DynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate);

    // Get DatbaseSize from Private Length
    DatabaseSize = DYNAMIC_DEBUG_DATABASE_SIZE_FROM_PRIVATE_LENGTH(PrivateLength);

    DEBUG ((DEBUG_INFO, "IsValidHobFound: %x \n", IsValidHobFound));

    // Based on Hob, fill Database
    if (IsValidHobFound) {
        //Copy the HobData into Allocated memory
        DEBUG ((DEBUG_INFO, "Create Database from Hob Data... \n"));
        CopyMem(DynamicDebugDatabasePrivate, DynamicDebugDatabaseHobPrivate, DynamicDebugDatabaseHobPrivate->Header.PrivateLength);
    } else {
        //Construct Database from Build generated files for only PEI Table
        DEBUG ((DEBUG_INFO, "Create Database from Build generated files... \n"));

        // Fill Data base Header
        DynamicDebugDatabaseHeader->Signature = DYNAMIC_DEBUG_SIGNATURE;
        DynamicDebugDatabaseHeader->IsPeiUserConfigSynced = FALSE;
        DynamicDebugDatabaseHeader->IsDxeUserConfigSynced = FALSE;

        // Fill Data base Structure
        DynamicDebugDatabase->Version = DYNAMIC_DEBUG_DATABASE_TABLE_VERSION;

        // Fill Global and Phase level defaults
        DynamicDebugDatabase->GlobalPrintSupport = DEFAULT_GLOBAL_PRINT_SUPPORT_VALUE;
        DynamicDebugDatabase->GlobalPrintErrorLevel = DEFAULT_GLOBAL_ERROR_LEVEL_VALUE;

        DynamicDebugDatabase->PeiPrintSupport = DEFAULT_PEI_PRINT_SUPPORT_VALUE;
        DynamicDebugDatabase->PeiPrintErrorLevel = DEFAULT_PEI_ERROR_LEVEL_VALUE;
        DynamicDebugDatabase->PeiModuleView = DEFAULT_PEI_MODULE_VIEW_VALUE;

        DynamicDebugDatabase->DxePrintSupport = DEFAULT_DXE_PRINT_SUPPORT_VALUE;
        DynamicDebugDatabase->DxePrintErrorLevel = DEFAULT_DXE_ERROR_LEVEL_VALUE;
        DynamicDebugDatabase->DxeModuleView = DEFAULT_DXE_MODULE_VIEW_VALUE;

        // Fill PEI Table
        DynamicDebugDatabase->PeiTableOffset = sizeof(DYNAMIC_DEBUG_DATABASE);
        DynamicDebugDatabase->PeiTableEntries = SizeofPeiTable/sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
        // Copy PEI table
        FileGuidPrintErrorLevelTable = DYNAMIC_DEBUG_PEI_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
        CreateDefaultFileGuidPrintErrorLevelPeiTable (FileGuidPrintErrorLevelTable);

        // Fill DXE Table Offset and make entries as ZERO, it will be updated later
        DynamicDebugDatabase->DxeTableOffset = DynamicDebugDatabase->PeiTableOffset+SizeofPeiTable;
        DynamicDebugDatabase->DxeTableEntries = 0;
    }

    //Update database DXE Table if available
    if (SizeofDxeTable) {
        // Fill DXE Table Entries
        DynamicDebugDatabase->DxeTableEntries = SizeofDxeTable/sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
        // Copy DXE table
        FileGuidPrintErrorLevelTable = DYNAMIC_DEBUG_DXE_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE);
        CreateDefaultFileGuidPrintErrorLevelDxeTable (FileGuidPrintErrorLevelTable);
    }

    // Update Lengths of the Database and Private structure
    DynamicDebugDatabaseHeader->PrivateLength = PrivateLength;
    DynamicDebugDatabase->Length = DatabaseSize;

    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->GlobalPrintSupport: %x DynamicDebugDatabase->GlobalPrintSupport: %x \n", DynamicDebugDatabase->GlobalPrintSupport, DynamicDebugDatabase->GlobalPrintErrorLevel));
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->PeiPrintSupport: %x DynamicDebugDatabase->PeiPrintErrorLevel: %x \n", DynamicDebugDatabase->PeiPrintSupport, DynamicDebugDatabase->PeiPrintErrorLevel));
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->DxePrintSupport: %x DynamicDebugDatabase->GlobalPrintSupport: %x \n", DynamicDebugDatabase->GlobalPrintSupport, DynamicDebugDatabase->DxePrintSupport));

    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->PeiTableOffset: %x DynamicDebugDatabase->PeiTableEntries: %x\n", DynamicDebugDatabase->PeiTableOffset, DynamicDebugDatabase->PeiTableEntries));
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->DxeTableOffset: %x DynamicDebugDatabase->DxeTableEntries: %x\n", DynamicDebugDatabase->DxeTableOffset, DynamicDebugDatabase->DxeTableEntries));

    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->Length: %x \n", DynamicDebugDatabase->Length));
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->PeiTableOffset: %x DynamicDebugDatabase->PeiTableEntries: %x\n", DynamicDebugDatabase->PeiTableOffset, DynamicDebugDatabase->PeiTableEntries));
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase->DxeTableOffset: %x DynamicDebugDatabase->DxeTableEntries: %x\n", DynamicDebugDatabase->DxeTableOffset, DynamicDebugDatabase->DxeTableEntries));

    // Update Database with User Config data
    MapDynamicDebugUserConfigToDatabase (DynamicDebugDatabasePrivate, DynamicDebugUserConfig);

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return DynamicDebugDatabasePrivate;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
