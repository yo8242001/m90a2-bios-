//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardPeiApRecoveryCapsuleLib.c
    This file is used for BIOS Guard flash tool executed "/recovery" and "/capsule".

**/

#include "BiosGuardPeiApRecoveryCapsuleLib.h"

/**
    This function will Override the SiPrememPolicy data.
    @param **PeiServices - Pointer to the PEI services table
    @param *NotifyDescriptor
    @param *InvokePpi

    @retval EFI_STATUS -
**/
EFI_STATUS
EFIAPI
BiosGuardSiPreMemPolicyOverride (
    IN EFI_PEI_SERVICES                   **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR          *NotifyDescriptor,
    IN VOID                               *InvokePpi
)
{
    EFI_STATUS                          Status;
    SI_PREMEM_POLICY_PPI                *SiPreMemPolicyPpi = NULL;
    CPU_SECURITY_PREMEM_CONFIG          *CpuSecurityPreMemConfig = NULL;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVariable;
    EFI_BOOT_MODE                       BootMode;
    CPU_SETUP                           CpuSetup;
    UINT32                              WarmResetFlag = 0;
    UINTN                               VariableSize = sizeof(CPU_SETUP);
    EFI_GUID                            WarmResetGuid = {0xb8cafa84, 0x4593, 0x4aa9, {0xae, 0xf7, 0x8e, 0x68, 0x6e, 0xb0, 0x73, 0x20}};
    EFI_GUID                            BiosGuardCapsuleVariableGuid = BIOS_GUARD_CAPSULE_VARIABLE_GUID;
    AMI_BIOS_GUARD_RECOVERY             ApRecoveryAddress;
    VOID                                *FspmUpd = NULL;

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#else
    Status = PeiServicesLocatePpi (&gSiPreMemPolicyPpiGuid, 0, NULL, (VOID **)&SiPreMemPolicyPpi);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuSecurityPreMemConfigGuid, (VOID *) &CpuSecurityPreMemConfig);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }
#endif

    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }

    Status = ReadOnlyVariable->GetVariable ( ReadOnlyVariable, L"CpuSetup", &gCpuSetupVariableGuid, NULL, &VariableSize, &CpuSetup);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }

    if (CpuSetup.BiosGuardToolsInterface == 0) { // Flash wear out protection enable
        (*PeiServices)->GetBootMode( PeiServices, &BootMode );

        if (BootMode == BOOT_ON_S3_RESUME) {
            VariableSize = sizeof(WarmResetFlag);
            Status = ReadOnlyVariable->GetVariable( ReadOnlyVariable, \
                                                    L"SbWarmResetVar", \
                                                    &WarmResetGuid, \
                                                    NULL, \
                                                    &VariableSize, \
                                                    &WarmResetFlag );

            if ((!EFI_ERROR(Status)) && (WarmResetFlag == 'IsWR')) {
                DEBUG((DEBUG_INFO, "Disable FlashWearOutProtection for capsule update\n"));
                // cppcheck-suppress nullPointer
                UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BiosGuardToolsInterface, CpuSecurityPreMemConfig->BiosGuardToolsInterface, CPU_FEATURE_ENABLE);
            }
        }

        VariableSize = sizeof(AMI_BIOS_GUARD_RECOVERY);
        Status = ReadOnlyVariable->GetVariable (
                     ReadOnlyVariable,
                     L"BiosGuardCapsuleVariable",
                     &BiosGuardCapsuleVariableGuid,
                     NULL,
                     &VariableSize,
                     &ApRecoveryAddress
                 );
        if (!EFI_ERROR(Status)) {
            // Check if in BGT Capsule/Recovery flow
            if( ApRecoveryAddress.ReoveryMode & 0x03 ) {
                DEBUG((DEBUG_INFO, "Disable FlashWearOutProtection for BGT capsule/recovery flow\n"));
                UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BiosGuardToolsInterface, CpuSecurityPreMemConfig->BiosGuardToolsInterface, CPU_FEATURE_ENABLE);
            }
        }
    }

    return EFI_SUCCESS;
}

/**
    This function is used Notify the BiosGuardSiPremempolicy override.
    @param  EFI_PEI_SERVICES - PeiServices point.
    @retval EFI_STATUS       -
**/
EFI_STATUS
EFIAPI
PlatformBiosGuardPeiApRecoveryCapsule (
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS Status;
    Status = PeiServicesNotifyPpi(BiosGuardSiPreMemPolicyOverrideNotifyList);
    return Status;
}

/**
    This function is used to Reset the TXE.
    @param  VOID
    @retval VOID
**/
VOID
ResetForHECI()
{
    DEBUG((DEBUG_INFO, "BIOSGUARD : HECI interface not work if S3 resume path, so generate a Soft Reset to re-activate HECI.\n"));
    // Clear Wake Status (WAK_STS) and Sleep Type (SLP_TYP)
    IoWrite16( PM_BASE_ADDRESS + R_ACPI_IO_PM1_STS, B_ACPI_IO_PM1_STS_WAK );
    IoWrite16( PM_BASE_ADDRESS + R_ACPI_IO_PM1_CNT, \
        (IoRead16( PM_BASE_ADDRESS + R_ACPI_IO_PM1_CNT ) & ~B_ACPI_IO_PM1_CNT_SLP_TYP) );
    // Since, HECI interface not work if S3 resume path, to generate a Soft Reset
    // to re-activate HECI.
    IoWrite8( R_PCH_IO_RST_CNT, V_PCH_IO_RST_CNT_HARDSTARTSTATE );
    IoWrite8( R_PCH_IO_RST_CNT, V_PCH_IO_RST_CNT_HARDRESET );

}

/**
  This function gets bios guard variable to initialize PcdAmiBiosGuard

  @param  VOID

  @retval VOID

**/
VOID
EFIAPI
PlatformInitPcdAmiBiosGuard (
    VOID
    )
{
    PcdSet8S (PcdAmiBiosGuard,  PcdGetBool (PcdBiosGuardEnable));
}

