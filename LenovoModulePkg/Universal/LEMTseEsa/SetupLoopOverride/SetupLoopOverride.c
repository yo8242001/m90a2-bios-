//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Protocol\SetupLoopOverride\SetupLoopOverride.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Protocol\SetupLoopOverride\SetupLoopOverride.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
 
/**
    Name: SetupLoopOverride.c
 
    Description: 
    
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <SetupLoopOverrideHook.h>
#include <Library/DebugLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

extern BOOLEAN gEnterSetup;
extern BOOLEAN gLemEnterSetup; 
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   MainSetupLoopHook
    Description:Set OVERRIDE_MainSetupLoopHook to 1, if OEM wants to override the MainSetupLoopHook function from Board module.
   
    @param 
    
    @retval 
    
**/
#if (!(ESA_BINARY_SUPPORT && defined(ESA_TSE_FULL_SUPPORT )&& (ESA_TSE_FULL_SUPPORT ==0)) && !(defined(BUILD_FOR_ESA) && (ESA_TSE_FULL_SUPPORT == 1)))
#if defined OVERRIDE_MainSetupLoopHook &&(OVERRIDE_MainSetupLoopHook==1)
VOID LemPreSetupLoopHook();
EFI_STATUS MainSetupLoop( VOID );
VOID StopClickEvent(VOID);
EFI_STATUS MainSetupLoopHook( VOID )
{//EIP74591 : Modified MainSetupLoop as board module hook
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][TSE Mode] SetupLoopOverride.c MainSetupLoopHook entry \n"));
    
    // add a LEM hook before SetupLoop 
    LemPreSetupLoopHook();

    if(gLemEnterSetup == FALSE){
        gEnterSetup = FALSE;
        return EFI_SUCCESS;
    }
    
    StopClickEvent();//EIP 86253 : Mouse and SoftKbd does not work after displaying "No option to boot to" in POST
 
    return MainSetupLoop();
}
#endif
#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

