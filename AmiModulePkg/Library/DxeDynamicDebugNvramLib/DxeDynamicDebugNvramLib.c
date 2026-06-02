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

/** @file
  DXE instance of the DynamicDebugConfigInterfaceLib library class.

  This library instance uses Nvram to save/retrieve user configuration.
**/

#include <Include/DynamicDebugSetup.h>
#include <Library/MemoryAllocationLib.h>

#include <Library/DebugLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

static EFI_GUID gDynamicDebugDatabaseGuid = DYNAMIC_DEBUG_DATABASE_GUID;
UINT32 gAttributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS;

/**
  Set the Dynamic Debug User configuration

  @retval EFI_STATUS Success for successful User configuration setting, else error.
 */
EFI_STATUS
SetDynamicDebugUserConfig (
  IN  DYNAMIC_DEBUG_DATABASE    *DynamicDebugUserConfig
  )
{

    DEBUG ((DEBUG_INFO,"%a ..\n", __FUNCTION__));

    // Set DynamicDebug Nvram Variable
    return gRT->SetVariable (
                    DYNAMIC_DEBUG_VARIABEL_NAME,
                    &gDynamicDebugDatabaseGuid,
                    gAttributes,
                    DynamicDebugUserConfig->Length,
                    DynamicDebugUserConfig );
}

/**
  Get/Retrieve the Dynamic Debug User configuration

  @retval Pointer to DYNAMIC_DEBUG_DATABASE User configuration if successfully retried, else NULL
 */
DYNAMIC_DEBUG_DATABASE*
GetDynamicDebugUserConfig (VOID)
{
    EFI_STATUS                          Status;
    UINTN                               Size;
    DYNAMIC_DEBUG_DATABASE              *DynamicDebugConfigData =  NULL;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Get DynamicDebug Nvram Variable
    Size = 0;
    Status = gRT->GetVariable (
                DYNAMIC_DEBUG_VARIABEL_NAME,
                &gDynamicDebugDatabaseGuid,
                NULL,
                &Size,
                NULL );
    DEBUG ((DEBUG_INFO, " gRT->GetVariable status %r Size: %x \n", Status, Size));

    // Since the Nvram variable is used in Vfr/Sd files, 
    // AMI BIOS creates default variable with default size of DYNAMIC_DEBUG_DATABASE.
    // The proper Nvram variable will contain module entries along with default size
    // If the size is equal to DYNAMIC_DEBUG_DATABASE, it's a false positive so ignore it.
    if ( (Status == EFI_BUFFER_TOO_SMALL) &&\
            (Size != sizeof(DYNAMIC_DEBUG_DATABASE)) ) {

        // Allocate memory for Dynamic Debug Nvram Data
        DynamicDebugConfigData = (DYNAMIC_DEBUG_DATABASE*)AllocateZeroPool (Size);
        if (DynamicDebugConfigData == NULL) {
            DEBUG ((DEBUG_ERROR, "Failed to allocate memory for DynamicDebugConfigData! \n"));
            return NULL;
        }

        // Get DynamicDebug Nvram Variable
        Status = gRT->GetVariable (
                    DYNAMIC_DEBUG_VARIABEL_NAME,
                    &gDynamicDebugDatabaseGuid,
                    &gAttributes,
                    &Size,
                    DynamicDebugConfigData );
        DEBUG ((DEBUG_INFO, " gRT->GetVariable status %r Size: %x \n", Status, Size));
        if (EFI_ERROR (Status)) {
            // Free the allocated memory for Nvram data
            FreePool(DynamicDebugConfigData);
            return NULL;
        }
    }

    DEBUG ((DEBUG_INFO,"%a Exiting..\n", __FUNCTION__));

    return DynamicDebugConfigData;
}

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
