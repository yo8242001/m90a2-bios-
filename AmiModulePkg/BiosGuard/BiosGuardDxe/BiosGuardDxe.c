//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardDxe.c

**/
//*************************************************************************
#include <Base.h>
#include <Uefi.h>
#include <Token.h>
#include <PiDxe.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <AmiBiosGuard.h>

/**
    This function Check the capsule variable data.
    Then clear the Capsule Variable.

    @param VOID

    @retval Return Status 

**/
EFI_STATUS
BiosGuardClearCapsuleVariable (
  VOID
)
{
    EFI_STATUS                   Status;
    AMI_BIOS_GUARD_RECOVERY      *ApRecoveryAddress;
    UINTN                        BiosGuardCapsuleVarSize = sizeof(AMI_BIOS_GUARD_RECOVERY);
    EFI_GUID                     BiosGuardCapsuleVariableGuid = BIOS_GUARD_CAPSULE_VARIABLE_GUID;

    DEBUG ((DEBUG_INFO, "BiosGuardClearCapsuleVariable()\n"));
    
    ApRecoveryAddress = (AMI_BIOS_GUARD_RECOVERY*)AllocateZeroPool (sizeof(AMI_BIOS_GUARD_RECOVERY));
    if (ApRecoveryAddress == NULL) {
      DEBUG((DEBUG_ERROR, "Alloc AMI_BIOS_GUARD_RECOVERY fail.\n"));
      return EFI_OUT_OF_RESOURCES;
    }

    Status = gRT->SetVariable(L"BiosGuardCapsuleVariable",
                              &BiosGuardCapsuleVariableGuid,
                              (EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE),
                              BiosGuardCapsuleVarSize,
                              ApRecoveryAddress);
    ASSERT_EFI_ERROR (Status);
    FreePool (ApRecoveryAddress);

    return Status;
}

/**
    This function is the entry point for this BiosGuard DXE. 
    This function Check the capsule variable data.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status 

**/
EFI_STATUS
EFIAPI
BiosGuardDxeEntryPoint (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status;

    if (!AmiGetBiosGuard()){
        DEBUG ((DEBUG_INFO, "BIOS Guard is disabled or not supported \n"));
        return EFI_SUCCESS;
    }

    Status = BiosGuardClearCapsuleVariable();
    
    return Status;
}
