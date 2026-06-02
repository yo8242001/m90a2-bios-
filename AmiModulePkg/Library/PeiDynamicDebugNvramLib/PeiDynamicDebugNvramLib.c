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
  PEI instance of the DynamicDebugConfigInterfaceLib library class.

  This library instance uses Nvram to save/retrieve user configuration.
**/

#include <Include/DynamicDebugSetup.h>
#include <Library/MemoryAllocationLib.h>

#include <Library/DebugLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/ReadOnlyVariable2.h>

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
    // Nvram variable cannot be set in Pei Phase
    // So return Unsupported
    return EFI_UNSUPPORTED;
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
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *PeiVariable;

    DEBUG ((DEBUG_INFO,"%a Entered..\n", __FUNCTION__));

    // Locate the Read only Variable Ppi to Get Nvram Variable
    Status = PeiServicesLocatePpi (
               &gEfiPeiReadOnlyVariable2PpiGuid,
               0,
               NULL,
               (VOID **)&PeiVariable );
    DEBUG ((DEBUG_INFO, " gEfiPeiReadOnlyVariable2PpiGuid status %r\n", Status));
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR (Status)) {
        return NULL;
    }

    // Get DynamicDebug Nvram Variable
    Size = 0;
    Status = PeiVariable->GetVariable (
                PeiVariable,
                DYNAMIC_DEBUG_VARIABEL_NAME,
                &gDynamicDebugDatabaseGuid,
                NULL,
                &Size,
                NULL );
    DEBUG ((DEBUG_INFO, " PeiVariable->GetVariable status %r Size: %x \n", Status, Size));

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
        Status = PeiVariable->GetVariable (
                    PeiVariable,
                    DYNAMIC_DEBUG_VARIABEL_NAME,
                    &gDynamicDebugDatabaseGuid,
                    NULL,
                    &Size,
                    DynamicDebugConfigData );
        DEBUG ((DEBUG_INFO, " PeiVariable->GetVariable status %r Size: %x \n", Status, Size));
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
