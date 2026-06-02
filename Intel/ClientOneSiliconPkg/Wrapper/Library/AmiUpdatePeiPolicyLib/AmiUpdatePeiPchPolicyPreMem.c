//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdatePeiPchPolicy.c
    This file provides services for PCH policy update in PEI PreMem phase.

**/

#include <Efi.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Library/AmiOemUpdatePeiPolicyLib.h>
#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
#include "Setup.h"
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/PchPciBdfLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/PmcPrivateLib.h>
#endif
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#endif

#if FixedPcdGetBool(PcdSmbusArpSupport) == 0x1
#include <Library/BaseMemoryLib.h>

UINT8 gAmiSmBusPlatformReservedAddress[] = {
    NB_DIMM0_SMBUS_ADDRESS,
    NB_DIMM1_SMBUS_ADDRESS,
    NB_DIMM2_SMBUS_ADDRESS,
    NB_DIMM3_SMBUS_ADDRESS
};

/**
  Update Smbus pre mem policies.

  @param[in] SiPreMemPolicy Pointer to SI_PREMEM_POLICY_PPI
  @param[in] FspsUpm        Pointer to FSPM_UPD
**/
VOID
AmiUpdateSmbusPreMemPolicy(
    IN  SI_PREMEM_POLICY_PPI     *SiPreMemPolicy
)
{
    UINT8                           *SmBusReservedTable;
    UINT8                           SmBusReservedNum;
    PCH_SMBUS_PREMEM_CONFIG         *SmbusPreMemConfig;
    EFI_STATUS                      Status;

    Status = GetConfigBlock((VOID *) SiPreMemPolicy, &gSmbusPreMemConfigGuid, (VOID *) &SmbusPreMemConfig);
    ASSERT_EFI_ERROR(Status);

    if (EFI_ERROR (Status)) {
        return;
    }
    DEBUG((DEBUG_INFO, "AmiUpdateSmbusPreMemPolicy\n"));

    SmbusPreMemConfig->ArpEnable = TRUE;

    SmBusReservedTable = gAmiSmBusPlatformReservedAddress;
    SmBusReservedNum = sizeof(gAmiSmBusPlatformReservedAddress);

    CopyMem(SmbusPreMemConfig->RsvdSmbusAddressTable, SmBusReservedTable, SmBusReservedNum);
}
#endif

#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
VOID
EFIAPI
LegacyOpRomWA (
    IN CONST EFI_PEI_SERVICES     **PeiServices
    )
{
    EFI_STATUS                       Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVariable2;
    SETUP_DATA                       SetupData;
    UINTN                            VariableSize;
    UINT64                           TraceHubBaseAddress;

    Status = (*PeiServices)->LocatePpi (
                               PeiServices,
                               &gEfiPeiReadOnlyVariable2PpiGuid,
                               0,
                               NULL,
                               (VOID **)&ReadOnlyVariable2
                               );
    ASSERT_EFI_ERROR (Status);

    VariableSize = sizeof(SETUP_DATA);

    Status = ReadOnlyVariable2->GetVariable (
                                  ReadOnlyVariable2,
                                  L"Setup",
                                  &gSetupVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  &SetupData
                                  );
    if (EFI_ERROR(Status)) return;

    if (SetupData.CsmSupport == 1) {
      //
      // Check if Trace Hub Device is present
      //
      TraceHubBaseAddress = PchTraceHubPciCfgBase ();

      if (PciSegmentRead16 (TraceHubBaseAddress) == 0xFFFF) {
        DEBUG ((DEBUG_INFO, "Fore to disable PG of TH.\n"));
        //
        // We are here assuming TH is in PG state
        // Noted: Trace hub PG state preserves until G3 / global reset.
        // RC would call PchTraceHubPowerGateNotifyCallback to disable TraceHub
        //
        PmcEnableTraceHub ();
      }
    }
}
#endif

/**
    Ami override policy function.

    @param PeiServices pointer to PEI services
    @param SiPreMemPolicyPpi pointer to SiPreMem Pet policy

    @retval EFI_STATUS Return EFI status.
**/

VOID
AmiUpdatePeiPchPolicyPreMemInit(
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicyPpi
)
{
    // cppcheck-suppress unreadVariable
    VOID                                 *FspmUpd = NULL;
#if USB_3_DEBUG_SUPPORT == 1
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    EFI_STATUS                           Status;
#endif
    SI_PREMEM_CONFIG                     *SiPreMemConfig;
    CPU_TRACE_HUB_PREMEM_CONFIG          *CpuTraceHubPreMemConfig;
    PCH_DCI_PREMEM_CONFIG                *DciPreMemConfig;
    PCH_TRACE_HUB_PREMEM_CONFIG          *PchTraceHubPreMemConfig;
#endif

#if USB_3_DEBUG_SUPPORT == 1
    SiPreMemConfig                     = NULL;
    CpuTraceHubPreMemConfig            = NULL;
    DciPreMemConfig                    = NULL;
    PchTraceHubPreMemConfig            = NULL;
#endif

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#else
#if USB_3_DEBUG_SUPPORT == 1
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gSiPreMemConfigGuid, (VOID *) &SiPreMemConfig);
    ASSERT_EFI_ERROR (Status);
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuTraceHubPreMemConfigGuid, (VOID *) &CpuTraceHubPreMemConfig);
    ASSERT_EFI_ERROR (Status);
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gDciPreMemConfigGuid, (VOID *) &DciPreMemConfig);
    ASSERT_EFI_ERROR (Status);
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gPchTraceHubPreMemConfigGuid, (VOID *) &PchTraceHubPreMemConfig);
    ASSERT_EFI_ERROR (Status);
#endif
#endif

#if USB_3_DEBUG_SUPPORT == 1
    //
    // Override following policy for AMI debugger (Copy from PlatformDebugConsentEnablePreMem)
    //
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PlatformDebugConsent, SiPreMemConfig->PlatformDebugConsent, ProbeTypeManual);
    //
    // Common settings for PDC enabled/disabled
    //
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMemReg0Size, CpuTraceHubPreMemConfig->TraceHub.MemReg0Size, TraceBuffer8M);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMemReg1Size, CpuTraceHubPreMemConfig->TraceHub.MemReg1Size, TraceBuffer8M);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PchTraceHubMemReg0Size, PchTraceHubPreMemConfig->TraceHub.MemReg0Size, TraceBuffer8M);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PchTraceHubMemReg1Size, PchTraceHubPreMemConfig->TraceHub.MemReg1Size, TraceBuffer8M);
    //
    // Common settings for PDC enabled
    //
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DciEn, DciPreMemConfig->DciEn, TRUE);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMode, CpuTraceHubPreMemConfig->TraceHub.EnableMode, TraceHubModeHostDebugger);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PchTraceHubMode, PchTraceHubPreMemConfig->TraceHub.EnableMode, TraceHubModeHostDebugger);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DciEn, DciPreMemConfig->DciEn, FALSE);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DciDbcMode, DciPreMemConfig->DciDbcMode, DciDbcDisabled);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMode, CpuTraceHubPreMemConfig->TraceHub.EnableMode, TraceHubModeDisabled);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PchTraceHubMode, PchTraceHubPreMemConfig->TraceHub.EnableMode, TraceHubModeDisabled);
#endif

#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
    LegacyOpRomWA (PeiServices);  // EIP#582322
#endif
}

/**
    AmiUpdatePeiPchPolicyPreMem

    @param PchPolicy
    @retval EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
AmiUpdatePeiPchPolicyPreMem(
    IN OUT SI_PREMEM_POLICY_PPI         *SiPreMemPolicyPpi
)
{
    CONST EFI_PEI_SERVICES  **PeiServices;
    EFI_STATUS              Status;
    UINT16                  BoardId;
    VOID                    *FspmUpd = NULL;

    DEBUG ((DEBUG_INFO, "AmiUpdatePeiPchPolicyPreMem() - Start\n"));
#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#endif

    PeiServices = GetPeiServicesTablePointer();

    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR (Status);

    AmiUpdatePeiPchPolicyPreMemInit(PeiServices, SiPreMemPolicyPpi);

#if FixedPcdGetBool(PcdSmbusArpSupport) == 0x1
    AmiUpdateSmbusPreMemPolicy(SiPreMemPolicyPpi);
#endif

    AmiOemUpdatePeiPchPolicyPreMem(PeiServices, SiPreMemPolicyPpi, FspmUpd, BoardId);

    DEBUG ((DEBUG_INFO, "AmiUpdatePeiPchPolicyPreMem() - End\n"));

    return EFI_SUCCESS;
}
