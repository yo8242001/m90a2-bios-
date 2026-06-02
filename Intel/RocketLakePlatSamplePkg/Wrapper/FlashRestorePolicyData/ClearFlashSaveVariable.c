//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <AmiFlashRestorePolicyData.h>

/**
    This function clear the FlashRestoreSetupPolicyVar variable.

    @retval EFI_SUCCESS
    
**/
EFI_STATUS
EFIAPI
ClearFlashSaveVarEntry (
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS Status  = EFI_SUCCESS;
    UINTN  VarSize = sizeof(FLASH_RESTORE_SETUP_POLICY);
    FLASH_RESTORE_SETUP_POLICY   FlashRestoreSetupPolicy;
    UINT32                     Attribute = 0;

    InitAmiLib( ImageHandle, SystemTable );
    
    Status = pRS->GetVariable(
                    FlashRestoreSetupPolicyName,
                    &gFlashRestoreSetupPolicyGuid,
                    &Attribute,
                    &VarSize,
                    &FlashRestoreSetupPolicy
                  );
    if(!EFI_ERROR(Status)){
        //Clear Variable
        Status = pRS->SetVariable(
                FlashRestoreSetupPolicyName,
                &gFlashRestoreSetupPolicyGuid,
                Attribute,
                0,
                &FlashRestoreSetupPolicy
              );
    }    

    return EFI_SUCCESS;
}

