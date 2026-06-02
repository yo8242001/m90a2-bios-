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

/** @file LEMPostFlagLibPei.c
    This file contains implementation of LEM Post Flag Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Pei.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Ppi\LEMPostFlagPpi.h>


/**
  Locate LEMPostFlagProtocol.

  @return VOID
**/
LEM_POST_FLAG_PPI *LibLocateLEMPostFlagPpi(){
    EFI_STATUS Status;
    CONST EFI_PEI_SERVICES  **PeiServices = NULL;
    LEM_POST_FLAG_PPI *LEMPostFlagPpi = NULL;
    
    PeiServices = GetPeiServicesTablePointer();
    if (PeiServices == NULL){
        return NULL;
    }
    
    Status = (*PeiServices)->LocatePpi(
            PeiServices,
            &gEfiLemPostFlagPpiGuid,
            0,
            NULL,
            &LEMPostFlagPpi
           );
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] Lib Locate LEMPostFlagPpi %r \n",Status));
    ASSERT_EFI_ERROR(Status); 
    if (EFI_ERROR(Status)) return NULL;
    return LEMPostFlagPpi;
}

/**
  Get LEMBootMode.
  It is instance used during POST phase.

  @return UINT32
**/
VOID
SetLEMBootMode (
    UINT32 LEMBootMode
)
{
    LEM_POST_FLAG_PPI *LEMPostFlagPpi = NULL;
    
    LEMPostFlagPpi = LibLocateLEMPostFlagPpi();
    if(LEMPostFlagPpi == NULL) return ;
    
    POST_FLAG_WRITE_MARCO(LEMPostFlagPpi, LEMBootMode, sizeof(UINT32), &LEMBootMode);
    
    return ;
}

/**
  Set LEMBootOnSccmPhyRestart.
  It is instance used during POST phase.

  @return UINT8
**/
VOID
SetLEMBootOnSccmPhyRestart (
    UINT8 LEMBootOnSccmPhyRestart
)
{
    LEM_POST_FLAG_PPI          *LEMPostFlagPpi = NULL;
    
    LEMPostFlagPpi = LibLocateLEMPostFlagPpi();
    if(LEMPostFlagPpi == NULL) return ;
    
    POST_FLAG_WRITE_MARCO(LEMPostFlagPpi, LEMBootOnSccmPhyRestart, sizeof(UINT8), &LEMBootOnSccmPhyRestart);
    
    return ;
}
