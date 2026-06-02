//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file LEMPostErrorLibDxe.c
    This file contains implementation of LEM Post Error Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

extern  EFI_GUID    gLenovoGlobalVariableGuid;

/**
  Log SysPwdInvalidError.
  It is instance used during POST phase.

  @return VOID
**/
VOID
LEMLogPswInvalidError (
    VOID
)
{
    EFI_STATUS                      Status ;
    UINT8                           SysPwdInvalidError = 1;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "LEMLogPswInvalidError entry \n"));
    if(gST == NULL) return;
    
    Status = gST->RuntimeServices->SetVariable(L"SysPwdInvalidError",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(UINT8),
                     &SysPwdInvalidError
                     );
    
    LEM_DEBUG (( DEBUG_INFO ,"LEMLogPswInvalidError %r \n" ,Status )) ;
    return ;
}
