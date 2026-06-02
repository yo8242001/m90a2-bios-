//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file BiosGuardNvs.c
    BiosGuardNvs for Tool Interface

**/
#include <Token.h>
#include <Protocol/BiosGuardNvsArea.h>
#include <Protocol/AcpiTable.h>
#include <AcpiRes.h>
#include <BiosGuardNvs.h>
#include <Uefi/UefiBaseType.h>
#include <IndustryStandard/AcpiAml.h>
#include <CpuRegs.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Setup.h>
#include <SetupVariable.h>

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------

/**    
    This function is used to re-organize original Bios image.

    @param AMI_BIOS_GUARD_NVS_AREA - AMI_BIOS_GUARD_NVS_AREA point

    @retval VOID
**/
VOID
PlatformBiosGuardNvsUpdate (
    AMI_BIOS_GUARD_NVS_AREA  *AmiBiosGuardNvsArea
)
{
    EFI_STATUS                        Status;
    BIOSGUARD_NVS_AREA_PROTOCOL       *mBiosGuardNvsAreaProtocol = NULL;    
    UINTN                             VariableSize;
    CPU_SETUP                         CpuSetup;

    //
    // Locate CPU Global NVS
    //
    Status = gBS->LocateProtocol (&gBiosGuardNvsAreaProtocolGuid, NULL, (VOID **) &mBiosGuardNvsAreaProtocol);
    ASSERT_EFI_ERROR (Status);

    VariableSize = sizeof (CPU_SETUP);
    Status = gRT->GetVariable (
                      L"CpuSetup",
                      &gCpuSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      &CpuSetup
                      );
    ASSERT_EFI_ERROR (Status);
    
    AmiBiosGuardNvsArea->AmiBiosGuardMemAddress = mBiosGuardNvsAreaProtocol->Area->BiosGuardMemAddress;
    AmiBiosGuardNvsArea->AmiBiosGuardMemSize = mBiosGuardNvsAreaProtocol->Area->BiosGuardMemSize;
    AmiBiosGuardNvsArea->AmiBiosGuardIoTrapAddress = mBiosGuardNvsAreaProtocol->Area->BiosGuardIoTrapAddress;
    AmiBiosGuardNvsArea->AmiBiosGuardIoTrapLength = mBiosGuardNvsAreaProtocol->Area->BiosGuardIoTrapLength;
    // AmiBiosGuardNvsArea->AmiBiosGuardRecoveryAddress = (UINT32)ApRecoveryAddress;
    // AmiBiosGuardNvsArea->AmiBiosGuardRecoverySize = sizeof(AMI_BIOS_GUARD_NVS_AREA);
    AmiBiosGuardNvsArea->AmiBiosGuardFlashWearOutProtection = 0;
    
    if (CpuSetup.BiosGuardToolsInterface == 0) { // Flash wear out protection is enable
        AmiBiosGuardNvsArea->AmiBiosGuardFlashWearOutProtection = 1;
    }
    
    return;
}

