//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file AmiOemSetupValueHookPeiLibNull.c
    AmiOemSetupValueHookPeiLib library to update Setup Value during Pei.

**/

#include <Setup.h>
#include <CachedVariableLib.h>
#include <Library/DebugLib.h>

/**
    Ami Oem hook library to update Setup value during PreMem

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateSetupValuePreMem(
    VOID
)
{
/*
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
    EFI_STATUS  Status;
    UINTN       VariableSize= sizeof(SETUP_DATA);
        
    Status = GetCachedVariable(L"Setup", &EfiSetupGuid, &VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    //
    // Update Setup values
    //
       
    Status = SetCachedVariable(L"Setup", &EfiSetupGuid, VariableSize, &SetupDataPtrHob);
*/    
    return EFI_SUCCESS;
}

/**
    Ami Oem hook library to update Setup value during Pei

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateSetupValuePei(
    VOID
)
{
/*
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
    EFI_STATUS  Status;
    UINTN       VariableSize= sizeof(SETUP_DATA);
    
    Status = GetCachedVariable(L"Setup", &EfiSetupGuid, &VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    //
    // Update Setup values
    //
     
    Status = SetCachedVariable(L"Setup", &EfiSetupGuid, VariableSize, &SetupDataPtrHob);
*/    
    return EFI_SUCCESS;;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
