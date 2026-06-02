//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file SokftRestoreDeativateHook.c

**/

//---------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Protocol/SoftKbdRestoreProtocols.h>

//---------------------------------------------------------------------------

extern EFI_BOOT_SERVICES *pBS;
/**@internal
    AfterEfiBootLaunchHook eLink function.If any application 
    activated the event, this hook will stop the event while 
    returning from shell.
				
    @param VOID

    @retval VOID
   @endinternal     
**/
VOID SokftRestoreDeativateHook(VOID) { 

    EFI_GUID                        SoftKbdRestoreGuid = EFI_SOFT_KBD_RESTORE_PROTOCOL_GUID;
    SOFT_KBD_RESTORE_PROTOCOL       *SoftKbdRestoreProtocol = NULL;
    EFI_STATUS              Status;

     Status=pBS->LocateProtocol(
                    &SoftKbdRestoreGuid,
                    NULL,
                    (VOID**) &SoftKbdRestoreProtocol);
     ASSERT_EFI_ERROR(Status);

    if(SoftKbdRestoreProtocol->ActivateStatus) {
        SoftKbdRestoreProtocol->SoftKbdRestoreDeactivate(SoftKbdRestoreProtocol);
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
