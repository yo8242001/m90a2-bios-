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
#include <AmiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/LEMPostFlagProtocol.h>


extern LEM_POST_FLAG_PROTOCOL *LibLocateLEMPostFlagProtocol();

/**
  Get LEMBootMode.
  It is instance used during POST phase.

  @return UINT32
**/
UINT32
GetLEMBootMode (
    VOID
)
{
    LEM_POST_FLAG_PROTOCOL          *LEMPostFlagProtocol = NULL;
    UINT32                          LEMBootMode = 0xFFFFFFFF;
    
    LEMPostFlagProtocol = LibLocateLEMPostFlagProtocol();
    if(LEMPostFlagProtocol == NULL) return LEMBootMode;
    
    POST_FLAG_READ_MARCO(LEMPostFlagProtocol, LEMBootMode, sizeof(UINT32), &LEMBootMode);
    
    return LEMBootMode ;
}

//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
/**
  Get LEMBootOnSccmPhyRestart.
  It is instance used during POST phase.

  @return UINT8
**/
UINT8
GetLEMBootOnSccmPhyRestart (
    VOID
)
{
    LEM_POST_FLAG_PROTOCOL          *LEMPostFlagProtocol = NULL;
    UINT8                           LEMBootOnSccmPhyRestart = 0;
    
    LEMPostFlagProtocol = LibLocateLEMPostFlagProtocol();
    if(LEMPostFlagProtocol == NULL) return LEMBootOnSccmPhyRestart;
    
    POST_FLAG_READ_MARCO(LEMPostFlagProtocol, LEMBootOnSccmPhyRestart, sizeof(UINT8), &LEMBootOnSccmPhyRestart);
    
    return LEMBootOnSccmPhyRestart ;
}
//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

/**
  Set SetLEMNECWlanPresent.
  It is instance used during POST phase.

  @return UINT8
**/
VOID
SetLEMNECWlanPresent (
    UINT8 LEMNECWlanPresent
)
{
    LEM_POST_FLAG_PROTOCOL          *LEMPostFlagProtocol = NULL;
    
    
    LEMPostFlagProtocol = LibLocateLEMPostFlagProtocol();
    if(LEMPostFlagProtocol == NULL) return;
    
    POST_FLAG_WRITE_MARCO(LEMPostFlagProtocol, LEMNECWlanPresent, sizeof(UINT8), &LEMNECWlanPresent);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][NECWlanInfo][PostFlag] SetLEMNECWlanPresent %x \n",LEMNECWlanPresent));
    
    return ;
}

