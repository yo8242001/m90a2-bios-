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
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/SmmPowerButtonDispatch2.h>
#include <Protocol/SmmVariable.h>
#include <Library/SmmServicesTableLib.h>
#include <Protocol/AmiSmiFlash.h>
#include <Protocol/SmiFlash.h>
#include <BootState.h>

/**
    This function will clear BootState variable after flashing BIOS.
    
    @param  SwSmiNum
    @param  Buffer
    
    @retval VOID
    
**/
VOID
ClearBootStateVariableAfterFlash(
    IN UINT8  SwSmiNum,
    IN UINT64 Buffer )
{

    EFI_STATUS                   Status;
    
    EFI_SMM_VARIABLE_PROTOCOL    *SmmVariable;
      
    if (SwSmiNum == AMI_SMI_FLASH_DISABLE_FLASH_SMI){
        
        Status = gSmst->SmmLocateProtocol(&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
        
        if (!EFI_ERROR(Status)) {
            //
            // Clear BootState Variable.
            //
            SmmVariable->SmmSetVariable(                  
                     BOOT_STATE_VARIABLE_NAME,
                     &gBootStateGuid,
                     0,
                     0,
                     NULL
                     );            
        } else {
            DEBUG ((EFI_D_ERROR, "LocateProtocol SmmVariableProtocol Status - %r\n", Status));
        }
        
    } 
}

