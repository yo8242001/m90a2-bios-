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

/** @file LEMPostFlagLibDxe.c
    This file contains implementation of LEM Post Flag Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

extern  EFI_GUID    gLenovoGlobalVariableGuid;
#define LEMPerDisCptInRomVarName L"LEMPerDisCptInRomVar"

/**
  Get PerDisCptInRom.
  It is instance used during POST phase.
  
  @param  uCmdSize,   The Input command buffer size
  @return UINT8
      1 - perdiscpt in rom; 0 - not perdiscpt in rom
**/
UINT8
GetPerDisCptInRom (
    VOID
)
{
    EFI_STATUS                      Status ;
    UINTN                           VarSize = sizeof(UINT8);
    UINT8                           PerDisCptInRom = 0;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "  GetPerDisCptInRom entry \n"));
    
#if defined LenovoComputraceefiInstnats && LenovoComputraceefiInstnats
#else
    LEM_DEBUG ((DEBUG_VERBOSE, "  computrace module be disabled or efiinstnats.efi not include \n"));
    return 1;   //perdiscpt in rom
#endif
    
    if(gST == NULL) return PerDisCptInRom;
    
    Status = gST->RuntimeServices->GetVariable( LEMPerDisCptInRomVarName,
                                       &gLenovoGlobalVariableGuid,
                                       NULL,
                                       &VarSize,
                                       &PerDisCptInRom
                                   );
    
    return PerDisCptInRom ;
}

/**
  Set PerDisCptInRom.
  It is instance used during POST phase.
  
  @param UINT8 PerDisCptInRom
    1 - perdiscpt in rom; 0 - not perdiscpt in rom
  
  @return VOID
**/
VOID
SetPerDisCptInRom (
    IN UINT8 PerDisCptInRom
)
{
    EFI_STATUS                      Status ;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "SetPerDisCptInRom entry, PerDisCptInRom %x \n",PerDisCptInRom));
    if(gST == NULL) return;
    
    Status = gST->RuntimeServices->SetVariable( LEMPerDisCptInRomVarName,
                                       &gLenovoGlobalVariableGuid,
#if defined LEM_REFLASH_KEEP_PERDISCPT_SUPPORT && LEM_REFLASH_KEEP_PERDISCPT_SUPPORT
                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
#else
                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
#endif
                                       sizeof(UINT8),
                                       &PerDisCptInRom
                                   );
    
    return ;
}
