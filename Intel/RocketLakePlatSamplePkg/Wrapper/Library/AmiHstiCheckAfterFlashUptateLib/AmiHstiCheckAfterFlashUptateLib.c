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
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/SmmVariable.h>
#include <PlatformConfigurationChangeVariable.h>

/**
    This function will change PLATFORM_CONFIGURATION_CHANGE to SETUP_OPTION_CHANGE 
    after flash update without update NVRAM.    

    @retval VOID
    
**/
VOID HstiCheckAfterFlashUpdate (VOID)
{
    EFI_STATUS                  Status;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable;
    UINT32                      VarAttributes;    
    UINTN                       VarSize;
    CONFIGURATION_CHANGE        ConfigChanged;

    Status = gSmst->SmmLocateProtocol(
                 &gEfiSmmVariableProtocolGuid,
                 NULL,
                 (VOID**)&SmmVariable
             );
    if ( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
        return;
    }    
    
    VarAttributes = 0;
    VarSize       = sizeof(CONFIGURATION_CHANGE);
    
    Status = SmmVariable->SmmGetVariable (
                      PLATFORM_CONFIGURATION_CHANGE,
                      &gPlatformConfigChangeGuid,
                      &VarAttributes,
                      &VarSize,
                      &ConfigChanged
                      );
    if (!EFI_ERROR(Status)) {

        ConfigChanged.ConfigChangeType = SETUP_OPTION_CHANGE;
        VarAttributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS;
        
        SmmVariable->SmmSetVariable (
                  PLATFORM_CONFIGURATION_CHANGE,
                  &gPlatformConfigChangeGuid,
                  VarAttributes,
                  VarSize,
                  &ConfigChanged
                  );
    }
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
