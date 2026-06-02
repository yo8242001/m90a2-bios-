//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
AMI defined Protocol header file SoftKbd Restore Protocol 
**/

#ifndef __AMI_SOFTKBDRESTORE__H__
#define __AMI_SOFTKBDRESTORE__H__


#define EFI_SOFT_KBD_RESTORE_PROTOCOL_GUID \
    {0x890df583, 0xd14, 0x4c82, { 0x99, 0x6d, 0xe5, 0xea, 0xe8, 0xca, 0x90, 0x5e }}

typedef struct _SOFT_KBD_RESTORE_PROTOCOL SOFT_KBD_RESTORE_PROTOCOL;

/** 
  This function activate the event that would restore the Softkbd area
  in case if there is screen corruption.
**/
typedef EFI_STATUS (EFIAPI *EFI_SOFT_KBD_ACTIVATE)( 
  IN SOFT_KBD_RESTORE_PROTOCOL    *This
);

/** 
  This function Deactivate the event that would restore the Softkbd area
  in case if there is screen corruption.
**/
typedef EFI_STATUS (EFIAPI *EFI_SOFT_KBD_DEACTIVATE)( 
  IN SOFT_KBD_RESTORE_PROTOCOL    *This
);

struct _SOFT_KBD_RESTORE_PROTOCOL {
  EFI_SOFT_KBD_ACTIVATE             SoftKbdRestoreActivate;
  EFI_SOFT_KBD_DEACTIVATE           SoftKbdRestoreDeactivate;
  BOOLEAN                           ActivateStatus;
};

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
