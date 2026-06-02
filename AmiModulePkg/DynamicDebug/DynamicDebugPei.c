//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file DynamicDebugPei.c

    PEI Driver that provides AmiDebugPrintErrorLevel PPI Service
**/

#include <PiPei.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/HobLib.h>
#include <Ppi/AmiDebugPrintErrorLevelService.h>
#include "DynamicDebugPrivate.h"

#include "PeiModuleTable.c"

/**
  This function checks and fixes up the Dynamic Debug Database pointer after the services/data
  are migrated to permanent memory from Cache.

  @param This           Pointer to Ami Debug Print Error Level Service Ppi

  @retval EFI_STATUS    Returns error if database is corrupted after fixing up the pointer, else success
**/
EFI_STATUS
FixUpDynamicDatabasePointer (
  IN  AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI       *This
  )
{
    // Get pointer to Dynamic Database Private Structure
    DYNAMIC_DEBUG_DATABASE_PRIVATE      *DynamicDebugDatabasePrivate = DYNAMIC_DEBUG_DATABASE_PRIVATE_FROM_PPI(This);

    // Validate Signature
    if ( DynamicDebugDatabasePrivate->Header.Signature != DYNAMIC_DEBUG_SIGNATURE) {
        // After memory is discovered, DynamicDebug database pointer needs fix up.
        // If signature does not match, fix it up.
        DynamicDebugDatabasePrivate = GetDynamicDebugDatabaseHobData();
        // Validate Signature with fix up pointer
        if ( (DynamicDebugDatabasePrivate == NULL) || \
                (DynamicDebugDatabasePrivate->Header.Signature != DYNAMIC_DEBUG_SIGNATURE)) {
            ASSERT(0);
            return EFI_VOLUME_CORRUPTED;
        }

        // Update fixed up Database pointer
        DYNAMIC_DEBUG_DATABASE_PRIVATE_TO_PPI(This) = (UINTN)DynamicDebugDatabasePrivate;
    }

    return EFI_SUCCESS;
}

/**
  Calculate Size of the default File Guid Print Error Level PEI Table from Build generated File Guid Name Table Size

  @retval UINT32    Size of the default File Guid Print Error Level PEI Table
**/
UINT32
GetDefaultFileGuidPrintErrorLevelPeiTableSize (VOID)
{
    // PEI Table Size
    return (UINT32)(NumberofElementsInBuildToolGeneratedPeiModuleTable*sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE));
}

/**
  Calculate Size of the default File Guid Print Error Level DXE Table from Build generated File Guid Name Table Size

  @retval UINT32    Size of the default File Guid Print Error Level DXE Table
**/
UINT32
GetDefaultFileGuidPrintErrorLevelDxeTableSize (VOID)
{
    // PEI does not have Dxe table included
    // So return size as ZERO
    return 0;
}

/**
  Create Default File Guid Print Error Level PEI Table from Build generated File Guid Name Table

  @param  FileGuidPrintErrorLevelTable    Pointer to File Guid Print Error Level Table to be updated
**/
VOID
CreateDefaultFileGuidPrintErrorLevelPeiTable (
  IN  FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable
  )
{
    // Create PEI Table
    CreateDefaultFileGuidPrintErrorLevelTable (
        (FILE_GUID_NAME_TABLE*)BuildToolGeneratedPeiModuleTable,
        (UINT32)NumberofElementsInBuildToolGeneratedPeiModuleTable,
        FileGuidPrintErrorLevelTable );
}

/**
  Create Default File Guid Print Error Level DXE Table from Build generated File Guid Name Table

  @param  FileGuidPrintErrorLevelTable    Pointer to File Guid Print Error Level Table to be updated
**/
VOID
CreateDefaultFileGuidPrintErrorLevelDxeTable (
  IN  FILE_GUID_PRINT_ERROR_LEVEL_TABLE       *FileGuidPrintErrorLevelTable
  )
{
    // PEI does not have DXE table included 
    // ASSERT if function is called
    ASSERT(0);
}

/**
  Get configured Debug Print Error Level for a module from Database
  Checks user configuration:
      a) If Global error level is enabled, return Global Error Level
      b) Else if Phase error level is enabled, return Phase Error Level
      c) Else return Error level for module

  @param  This          Pointer to Ami Debug Print Error Level Service Ppi
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Pointer to return current Debug Print Error Level

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugGetPrintErrorLevelFromDatabase (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI       *This,
  IN      EFI_GUID                                      *ModuleGuid,
  IN OUT  UINT32                                        *ErrorLevel
  )
{
    DYNAMIC_DEBUG_DATABASE_PRIVATE      *DynamicDebugDatabasePrivate = NULL;
    DYNAMIC_DEBUG_DATABASE              *DynamicDebugDatabase = NULL;
    EFI_STATUS                          Status;
    UINT32                              ModuleErrorLevel = *ErrorLevel;

    // Perform Fix Up if needed
    Status = FixUpDynamicDatabasePointer (This);
    ASSERT(!EFI_ERROR(Status));
    if (EFI_ERROR(Status)) {
        return Status;
    }

    // Get pointer to Dynamic Database Private Structure
    DynamicDebugDatabasePrivate = DYNAMIC_DEBUG_DATABASE_PRIVATE_FROM_PPI(This);

    // Get Pointer to Dynamic Debug Database
    DynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate);

    // Check Global Level support first
    if (DynamicDebugDatabase->GlobalPrintSupport == DD_GLOBAL_LEVEL_VALUE) {
        // Update Global Level value
        *ErrorLevel = DynamicDebugDatabase->GlobalPrintErrorLevel;
        return EFI_SUCCESS;
    } else if ( (DynamicDebugDatabase->GlobalPrintSupport == DD_PHASE_LEVEL_VALUE) && 
                (DynamicDebugDatabase->PeiPrintSupport == DD_PHASE_LEVEL_VALUE) ) {
        // Update Phase Level value
        *ErrorLevel = DynamicDebugDatabase->PeiPrintErrorLevel;
        return EFI_SUCCESS;
    }

    // Check PEI Database for Module level
    Status = GetDebugPrintErrorLevelFromDatabase (
                DYNAMIC_DEBUG_PEI_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                DYNAMIC_DEBUG_PEI_TABLE_ENTRIES(DynamicDebugDatabase), 
                ModuleGuid, &ModuleErrorLevel);
    if ( !EFI_ERROR(Status) ) {
        *ErrorLevel = ModuleErrorLevel;
        return Status;
    }

    return Status;

}

/**
  Set/Configure Debug Print Error Level for a module in Database

  @param  This          Pointer to Ami Debug Print Error Level Service Ppi
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Debug Print Error Level to be Set/Configured

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugSetPrintErrorLevelToDatabase (
  IN  AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI       *This,
  IN  EFI_GUID                                      *ModuleGuid,
  IN  UINT32                                        ErrorLevel
  )
{
    DYNAMIC_DEBUG_DATABASE_PRIVATE      *DynamicDebugDatabasePrivate = NULL;
    DYNAMIC_DEBUG_DATABASE              *DynamicDebugDatabase = NULL;
    EFI_STATUS                          Status;

    // Perform Fix Up
    Status = FixUpDynamicDatabasePointer (This);
    ASSERT(!EFI_ERROR(Status));
    if (EFI_ERROR(Status)) {
        return Status;
    }

    // Get pointer to Dynamic Database Private Structure
    DynamicDebugDatabasePrivate =  DYNAMIC_DEBUG_DATABASE_PRIVATE_FROM_PPI(This);

    // Get Pointer to Dynamic Debug Database
    DynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate);

    // Set Debug Print Error Level to Database
    return SetDebugPrintErrorLevelToDatabase (
                DYNAMIC_DEBUG_PEI_TABLE(DynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                DYNAMIC_DEBUG_PEI_TABLE_ENTRIES(DynamicDebugDatabase), 
                ModuleGuid, ErrorLevel);

}

/**
  Get configured Debug Print Error Level for a module

  @param  This          Pointer to Ami Debug Print Error Level Service Ppi
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Pointer to return current Debug Print Error Level

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugGetPrintErrorLevel (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI       *This,
  IN      EFI_GUID                                      *ModuleGuid,
  IN OUT  UINT32                                        *ErrorLevel
  )
{
    // Validate Input parameters
    if ( (This == NULL) || (ModuleGuid == NULL) || (ErrorLevel == NULL) ) {
        return EFI_INVALID_PARAMETER;
    }

    // Get Debug Print Error Level from Database
    return DynamicDebugGetPrintErrorLevelFromDatabase (This, ModuleGuid, ErrorLevel);
}

/**
  Set/Configure Debug Print Error Level for a module

  @param  This          Pointer to Ami Debug Print Error Level Service Ppi
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Debug Print Error Level to be Set/Configured

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugSetPrintErrorLevel (
  IN  AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI       *This,
  IN  EFI_GUID                                      *ModuleGuid,
  IN  UINT32                                        ErrorLevel
  )
{

    // Validate Input parameters
    if ( (This == NULL) || (ModuleGuid == NULL) ) {
        return EFI_INVALID_PARAMETER;
    }

    // Set Debug Print Error Level to Database
    return DynamicDebugSetPrintErrorLevelToDatabase (This, ModuleGuid, ErrorLevel);

}

/**

    This is entry point of the PEI Driver that 
    1) Builds default Dynamic Debug database for PEI Phase as HOB from PEI auto generated file
    2) Retrieves User configuration settings and updates database
    3) Publishes AmiDebugPrintErrorLevel PPI Service

    @param FileHandle    Pointer to image file handle.
    @param PeiServices   Pointer to the PEI Core data Structure

    @return EFI_STATUS  Status of Driver execution
    @retval EFI_SUCCESS Successful driver initialization
**/
EFI_STATUS
DynamicDebugPeiInit (
  IN EFI_PEI_FILE_HANDLE     FileHandle,
  IN CONST EFI_PEI_SERVICES  **PeiServices )
{
    EFI_STATUS                                  Status;
    DYNAMIC_DEBUG_DATABASE                      *DynamicDebugUserConfig =  NULL;
    DYNAMIC_DEBUG_DATABASE_PRIVATE              *DynamicDebugDatabasePrivate =  NULL;
    DYNAMIC_DEBUG_DATABASE                      *DynamicDebugDatabase =  NULL;
    UINTN                                       Size;
    AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI     *DebugPrintServiceInstance;
    EFI_PEI_PPI_DESCRIPTOR                      *PpiDesc;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Get Dynamic Debug User Configuration
    DynamicDebugUserConfig = GetDynamicDebugUserConfig();

    // Build Dynamic Debug Database
    // In PEI, use IsPeiPhase flag as TRUE
    DynamicDebugDatabasePrivate = BuildDynamicDebugDatabase (DynamicDebugUserConfig, TRUE);
    if (DynamicDebugDatabasePrivate == NULL) {
        DEBUG ((DEBUG_ERROR, "Failed to create Dynamic debug database.. exiting ! \n"));
        return EFI_OUT_OF_RESOURCES;
    }
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabasePrivate: %p ! \n", DynamicDebugDatabasePrivate));

    DynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(DynamicDebugDatabasePrivate);
    DEBUG ((DEBUG_INFO, "DynamicDebugDatabase: %p ! \n", DynamicDebugDatabase));

    // Allocate descriptor and PPI structures as these are dynamically updated
    // Size contains PPI size + Pointer to Database(size of UINTN)
    Size = sizeof (AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI) + sizeof(UINTN);
    DebugPrintServiceInstance = (AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI *) AllocateZeroPool (Size);
    if (DebugPrintServiceInstance == NULL) {
        DEBUG ((DEBUG_ERROR, "Failed to allocate memory for DebugPrintServiceInstance! \n"));
        return EFI_OUT_OF_RESOURCES;
    }

    // Update APIs
    DebugPrintServiceInstance->GetPrintErrorLevel   = DynamicDebugGetPrintErrorLevel;
    DebugPrintServiceInstance->SetPrintErrorLevel   = DynamicDebugSetPrintErrorLevel;

    // Update Database pointer
    DYNAMIC_DEBUG_DATABASE_PRIVATE_TO_PPI(DebugPrintServiceInstance) = (UINTN)DynamicDebugDatabasePrivate;
    DEBUG ((DEBUG_INFO, "Pointer from Instance: %p ! \n", DYNAMIC_DEBUG_DATABASE_PRIVATE_FROM_PPI(DebugPrintServiceInstance)));

    // PPI Descriptor
    PpiDesc = (EFI_PEI_PPI_DESCRIPTOR *) AllocateZeroPool (sizeof (EFI_PEI_PPI_DESCRIPTOR));
    if (PpiDesc == NULL) {
        DEBUG ((DEBUG_ERROR, "Failed to allocate memory for PpiDesc! \n"));
        FreePool(DebugPrintServiceInstance);
        return EFI_OUT_OF_RESOURCES;
    }

    // Update Ppi descriptor
    PpiDesc->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    PpiDesc->Guid  = &gAmiDebugPrintErrorLevelServicePpiGuid;
    PpiDesc->Ppi   = DebugPrintServiceInstance;

    // Install the AmiDebugPrintErrorLevelService PPI
    Status = (*PeiServices)->InstallPpi (
                PeiServices,
                PpiDesc );
    DEBUG ((DEBUG_INFO, " (*PeiServices)->InstallPpi Status: %r \n", Status));
    if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "Failed to Install AmiDebugPrintErrorLevelService PPI! \n"));
        return Status;
    }

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return EFI_SUCCESS;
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
