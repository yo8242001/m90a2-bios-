//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************


/** @file DisableSmmWheaErrorLogLib.c
    Function to Disable the SmmWhea error logging

**/

//---------------------------------------------------------------------------

/** Section added for disabling the SmmWhea error logging support.
	This function disable the SmmWhea error logging feature before flash update occurs.
	Hence the user can't log any error after the flash update until reboot.
 **/
#include <Whea/SmmWhea/SmmWheaInit.h>


VOID DisableSmmWheaErrorLog (VOID)
{
    EFI_STATUS                      Status;
    EFI_WHEA_PROTOCOL		        *SmmWheaProtocol = NULL;
    EFI_HANDLE                      *HandleBuffer = NULL;
    UINTN                           HandleBufferSize = 0;
    UINTN                           HandleCount = 0;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *SwDispatch = NULL;

    //
    // Locating the SmmWheaProtocol.
    //
    Status = gSmst->SmmLocateProtocol (
                &gEfiSmmWheaProtocolGuid,
                NULL,
                &SmmWheaProtocol );
    
    if (!EFI_ERROR(Status)) {
        //
        // Collect all Whea Interface handles.
        //
	    Status = gSmst->SmmLocateHandle(
	            ByProtocol, 
	            &gEfiSmmWheaProtocolGuid,
                NULL,
                &HandleBufferSize, 
                HandleBuffer );
	    
	    if(EFI_ERROR(Status)) {
	        if(Status == EFI_BUFFER_TOO_SMALL) {
	            //
	            // Allocate memory for Handle Buffer.
	            //
	            Status = gSmst->SmmAllocatePool(
	                    EfiRuntimeServicesCode,
	                    HandleBufferSize,
	                    (VOID**)&HandleBuffer );
	            if( EFI_ERROR(Status) ) {
	                ASSERT(FALSE);
	                return ;
	            }
	            
	            Status = gSmst->SmmLocateHandle( 
	                    ByProtocol, 
	                    &gEfiSmmWheaProtocolGuid,
	                    NULL,
	                    &HandleBufferSize, 
	                    HandleBuffer );
	            
	            if (EFI_ERROR(Status)) {
	                if (HandleBuffer != NULL) {
	                    gSmst->SmmFreePool(HandleBuffer);
	                }
	                return;
	            }
	        }
	        else
	            return;
	    }
	    
	    HandleCount = HandleBufferSize/sizeof(EFI_HANDLE);
	    
	    while(HandleCount > 0){
	        Status = gSmst->SmmHandleProtocol(
	                (WHEA_INTERFACE*)(HandleBuffer[HandleCount-1]),
	                &gEfiSmmWheaProtocolGuid,
                    (VOID*)&SmmWheaProtocol );
	        
	        if( !EFI_ERROR(Status) ) {
	            //
	            // Uninstall the SmmWheaProtocol as it should not be used further to write the WHEA BLOCK
	            //
	            Status = gSmst->SmmUninstallProtocolInterface(HandleBuffer[HandleCount-1], &gEfiSmmWheaProtocolGuid, SmmWheaProtocol);
	            DEBUG ((EFI_D_ERROR, "Whea Protocol(gEfiSmmWheaProtocolGuid) Uninstall Status: %r\n", Status));
	        }
	        HandleCount--;
	    }
	    //
	    // Free HandleBuffer memory
	    //
	    if( HandleBuffer ) {
	        gSmst->SmmFreePool(HandleBuffer);
	    }
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
