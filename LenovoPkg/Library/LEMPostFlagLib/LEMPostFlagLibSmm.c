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

/** @file LEMPostFlagLibSmm.c
    This file contains implementation of LEM Post Flag Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Protocol/LEMPostFlagProtocol.h>


/**
  Locate LEMPostFlagProtocol.

  @return VOID
**/
LEM_POST_FLAG_PROTOCOL *LibLocateLEMPostFlagProtocol(){
    EFI_STATUS Status;
    LEM_POST_FLAG_PROTOCOL *LEMPostFlagProtocol = NULL;
    
    
    Status = gSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, (VOID**)&LEMPostFlagProtocol);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] Lib Locate LEMPostFlagProtocol %r \n",Status));
    ASSERT_EFI_ERROR(Status); 
    if (EFI_ERROR(Status)) return NULL;
    return LEMPostFlagProtocol;
}
