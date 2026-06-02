//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <AmiDxeLib.h>
#include <BootState.h>
/**
    This function will clear BootState variable after flashing BIOS for Capsule and Recovery.
        
    @param  VOID
    
    @retval VOID
    
**/
VOID
ClearBootStateCapsuleRecovery(
    VOID
)
{
    //
	// Clear BootState Variable.
	//
    pRS->SetVariable(
                BOOT_STATE_VARIABLE_NAME,
                &gBootStateGuid,
                0,
                0,
                NULL );
    
}

