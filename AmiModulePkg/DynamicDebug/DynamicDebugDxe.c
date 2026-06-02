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

/** @file DynamicDebugDxe.c

    Dxe Driver that provides AmiDebugPrintErrorLevel Protocol Service
**/

#include <Uefi.h>
#include <Uefi/UefiBaseType.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Protocol/AmiDebugPrintErrorLevelService.h>
#include "DynamicDebugPrivate.h"

#include "PeiModuleTable.c"
#include "DxeModuleTable.c"

DYNAMIC_DEBUG_DATABASE          *gDynamicDebugDatabase = NULL;
DYNAMIC_DEBUG_DATABASE_PRIVATE  *gDynamicDebugDatabasePrivate = NULL;

AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL gDebugPrintServiceInstance;

/**
    This is notification callback for multiple events to sync the User config with current settings

  @param  Event    Event whose notification function is being invoked.
  @param  Context  pointer to the notification function's context.
**/
VOID 
SyncDynamicDebugUserConfig (
  IN EFI_EVENT Event, 
  IN VOID *Context
  )
{
    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Set Dynamic Database User Configuration
    SetDynamicDebugUserConfig (gDynamicDebugDatabase);

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return;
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
    // DXE Table Size
    return (UINT32)(NumberofElementsInBuildToolGeneratedDxeModuleTable*sizeof(FILE_GUID_PRINT_ERROR_LEVEL_TABLE));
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
    // Create DXE Table
    CreateDefaultFileGuidPrintErrorLevelTable (
        (FILE_GUID_NAME_TABLE*)BuildToolGeneratedDxeModuleTable,
        (UINT32)NumberofElementsInBuildToolGeneratedDxeModuleTable,
        FileGuidPrintErrorLevelTable );
}

/**
  Get configured Debug Print Error Level for a module from Database
  Checks user configuration:
      a) If Global error level is enabled, return Global Error Level
      b) Else if Phase error level is enabled, return Phase Error Level
      c) Else return Error level for module

  @param  This          Pointer to Ami Debug Print Error Level Service Protocol
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Pointer to return current Debug Print Error Level

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugGetPrintErrorLevelFromDatabase (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL  *This,
  IN      EFI_GUID                                      *ModuleGuid,
  IN OUT  UINT32                                        *ErrorLevel
  )
{
    EFI_STATUS                          Status;
    UINT32                              ModuleErrorLevel = *ErrorLevel;

    // Check Global Level support first
    if (gDynamicDebugDatabase->GlobalPrintSupport == DD_GLOBAL_LEVEL_VALUE) {
        // Update Global Level value
        *ErrorLevel = gDynamicDebugDatabase->GlobalPrintErrorLevel;
        return EFI_SUCCESS;
    } else if ( (gDynamicDebugDatabase->GlobalPrintSupport == DD_PHASE_LEVEL_VALUE) && 
                (gDynamicDebugDatabase->DxePrintSupport == DD_PHASE_LEVEL_VALUE) ) {
        // Update Phase Level value
        *ErrorLevel = gDynamicDebugDatabase->DxePrintErrorLevel;
        return EFI_SUCCESS;
    }

    // Check DXE Database for Module level
    Status = GetDebugPrintErrorLevelFromDatabase (
                DYNAMIC_DEBUG_DXE_TABLE(gDynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(gDynamicDebugDatabase), 
                ModuleGuid, &ModuleErrorLevel);
    if ( !EFI_ERROR(Status) ) {
        *ErrorLevel = ModuleErrorLevel;
        return Status;
    }

    return Status;

}

/**
  Set/Configure Debug Print Error Level for a module in Database

  @param  This          Pointer to Ami Debug Print Error Level Service Protocol
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Debug Print Error Level to be Set/Configured

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugSetPrintErrorLevelToDatabase (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL  *This,
  IN      EFI_GUID                                      *ModuleGuid,
  IN OUT  UINT32                                        ErrorLevel
  )
{

    // Set Debug Print Error Level to Database
    return SetDebugPrintErrorLevelToDatabase (
                DYNAMIC_DEBUG_DXE_TABLE(gDynamicDebugDatabase, FILE_GUID_PRINT_ERROR_LEVEL_TABLE),
                DYNAMIC_DEBUG_DXE_TABLE_ENTRIES(gDynamicDebugDatabase), 
                ModuleGuid, ErrorLevel);

}

/**
  Get configured Debug Print Error Level for a module

  @param  This          Pointer to Ami Debug Print Error Level Service Protocol
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Pointer to return current Debug Print Error Level

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugGetPrintErrorLevel (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL  *This,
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

  @param  This          Pointer to Ami Debug Print Error Level Service Protocol
  @param  ModuleGuid    Pointer to Module File Guid
  @param  ErrorLevel    Debug Print Error Level to be Set/Configured

  @retval EFI_STATUS    Returns Success if module is found in Database, else Not Found
**/
EFI_STATUS
DynamicDebugSetPrintErrorLevel (
  IN      AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL  *This,
  IN      EFI_GUID                                      *ModuleGuid,
  IN OUT  UINT32                                        ErrorLevel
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

    This is entry point of the DXE Driver that 
    1) Consumes Dynamic Debug Database HOB generated in PEI phase for PEI modules 
       and builds default database for DXE Phase from DXE auto generated files
    2) Retrieves User configuration settings and updates database
    3) Publishes AmiDebugPrintErrorLevel Protocol Service

    @param ImageHandle      Handle for the image of this driver
    @param SystemTable      Pointer to the EFI System Table

    @retval EFI_SUCCESS     Protocol successfully started and installed
    @retval Error           For non-successful case
**/
EFI_STATUS
DynamicDebugDxeInit (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable )
{
    EFI_STATUS                  Status;
    EFI_HANDLE                  NewHandle = NULL;
    DYNAMIC_DEBUG_DATABASE      *DynamicDebugUserConfig =  NULL;
    VOID                        *DynamicDebugSyncEventRegId = NULL;
    EFI_EVENT                   DynamicDebugSyncEvent = NULL;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Get Dynamic Debug User Configuration
    DynamicDebugUserConfig = GetDynamicDebugUserConfig();

    // Build Dynamic Debug Database
    // In DXE, use IsPeiPhase flag as FALSE
    gDynamicDebugDatabasePrivate = BuildDynamicDebugDatabase (DynamicDebugUserConfig, FALSE);

    if (gDynamicDebugDatabasePrivate == NULL) {
        DEBUG ((DEBUG_ERROR, "Failed to create Dynamic debug database.. exiting ! \n"));
        return EFI_OUT_OF_RESOURCES;
    }
    DEBUG ((DEBUG_INFO, "gDynamicDebugDatabasePrivate: %p ! \n", gDynamicDebugDatabasePrivate));

    gDynamicDebugDatabase = DYNAMIC_DEBUG_DATABASE_FROM_PRIVATE(gDynamicDebugDatabasePrivate);
    DEBUG ((DEBUG_INFO, "gDynamicDebugDatabase: %p ! \n", gDynamicDebugDatabase));

    // Update APIs
    gDebugPrintServiceInstance.GetPrintErrorLevel = DynamicDebugGetPrintErrorLevel;
    gDebugPrintServiceInstance.SetPrintErrorLevel = DynamicDebugSetPrintErrorLevel;

    // Install AmiDebugPrintErrorLevelService protocol
    Status = gBS->InstallProtocolInterface (
                &NewHandle,
                &gAmiDebugPrintErrorLevelServiceProtocolGuid,
                EFI_NATIVE_INTERFACE,
                &gDebugPrintServiceInstance);
    DEBUG ((DEBUG_INFO, "InstallProtocolInterface... Status: %r \n", Status));
    if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "Failed to Install AmiDebugPrintErrorLevelService Protocol! \n"));
        return Status;
    }

    // Register Protocol notification for BdsConnectDrivers Protocol
    // First time it gets synced on registration and 
    // then 2nd time after protocol is available
    EfiCreateProtocolNotifyEvent (
      &gAmiBdsConnectDriversProtocolGuid,
      TPL_CALLBACK,
      SyncDynamicDebugUserConfig,
      NULL,
      &DynamicDebugSyncEventRegId );

    // Register Event for Setup enter GUID
    EfiNamedEventListen (
      &gAmiTseSetupEnterGuid,
      TPL_CALLBACK,
      SyncDynamicDebugUserConfig,
      NULL,
      NULL);

    // Register event for Readytoboot
    EfiCreateEventReadyToBootEx (
      TPL_NOTIFY,
      SyncDynamicDebugUserConfig,
      NULL,
      &DynamicDebugSyncEvent );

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
