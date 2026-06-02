//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file LEMHddSecDynamicSetup.c
    HDD Security Setup Routines
    Use this hook to dynamically change HDD Security VFR data.

**/

#include <Token.h>
#include <AutoId.h>
#include <AmiDxeLib.h>
// Setup eModule Header
#include <Setup.h>
// For variable access
#include <Guid/GlobalVariable.h>
#include <Library/MemoryAllocationLib.h>
// For HII operations
#include <Library/HiiLib.h>
#include <Protocol/HiiString.h>
#include <Guid/MdeModuleHii.h>
#include <Library/AmiHiiUpdateLib.h>
// For HddSecurity data
#include <Protocol/PciIo.h>
#include <Protocol/BlockIo.h>
#include <HddSecurityCommon.h>
// For this Module

#include <AMIVfr.h>
#include <LEMHddSecurity.h>


extern BOOLEAN gBrowserCallbackEnabled;
EFI_GUID       gLEMHddSecurityLoadSetupDefaultsGuid = LEM_HDD_SECURITY_LOAD_SETUP_DEFAULTS_GUID;
EFI_EVENT      gLEMHddSecurityLoadSetupDefaultsEvent = NULL;

/**
    Procedure:  LEMHddSecurityLoadSetupDefaultsFunc
    Description: 
    
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval  
    
**/
VOID
LEMHddSecurityLoadSetupDefaultsFunc (
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    //pBS->CloseEvent(Event);
}
 
/**
    Procedure:  LEMHddSecurityLoadSetupDefaults
    Description: 
    
    @param[in]UINTN data 
    @param[in]VOID *defaults,
    
    @retval  
    
**/
VOID
LEMHddSecurityLoadSetupDefaults (
        VOID *defaults,
        UINTN data 
)
{
    EFI_STATUS                  Status;
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMHddSecurityLoadSetupDefaults org gBrowserCallbackEnabled = %x \n",tmpBrowserCallbackEnabled));
    
    if(gLEMHddSecurityLoadSetupDefaultsEvent == NULL) {
        
        Status = pBS->CreateEventEx(
                     EVT_NOTIFY_SIGNAL,
                     TPL_CALLBACK,
                     LEMHddSecurityLoadSetupDefaultsFunc,
                     NULL,
                     &gLEMHddSecurityLoadSetupDefaultsGuid,
                     &gLEMHddSecurityLoadSetupDefaultsEvent);
        ASSERT_EFI_ERROR(Status);
    }
    
    gBrowserCallbackEnabled = TRUE;
    pBS->SignalEvent(gLEMHddSecurityLoadSetupDefaultsEvent);
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    
    return;
}

//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************
