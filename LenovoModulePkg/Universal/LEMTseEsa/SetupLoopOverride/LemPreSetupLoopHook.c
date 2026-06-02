//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <SetupLoopOverrideHook.h>
#include <Library/DebugLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef VOID (PRE_SETUPLOOP_FUNCTION)(VOID);
extern PRE_SETUPLOOP_FUNCTION LEM_PRE_SETUPLOOP_ELIST EndOfLenovoPreSetupLoopHookList;
PRE_SETUPLOOP_FUNCTION*  PreSetupLoopEListFunction[] = {LEM_PRE_SETUPLOOP_ELIST NULL};

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#if defined OVERRIDE_MainSetupLoopHook &&(OVERRIDE_MainSetupLoopHook == 1)
BOOLEAN  gLemEnterSetup = TRUE;   
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
    Procedure:   LemPreSetupLoopHook
    Description: LEM before enter setup ,include TSE and ESA 

    @param 
    
    @retval 
    
**/
VOID LemPreSetupLoopHook()
{
    UINT32 i;
    for(i = 0; PreSetupLoopEListFunction[i] != NULL; i++){
        PreSetupLoopEListFunction[i]();
    }
}
