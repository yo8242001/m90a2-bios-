/** @file
Do Platform Stage System Agent initialization.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include "PeiSaPolicyUpdate.h"
#include "MemoryConfig.h"
#include <CpuRegs.h>
#include <Library/CpuPlatformLib.h>
#include <Library/HobLib.h>
#include <Library/SiPolicyLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PeiSaPolicyLib.h>
#include <Library/GpioLib.h>
#include <Library/MeFwStsLib.h>
#include <Library/VtdInfoLib.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Guid/AcpiVariable.h>
#include <Guid/MemoryTypeInformation.h>
#include <Guid/MemoryOverwriteControl.h>
#include <Guid/S3MemoryVariable.h>
#if FixedPcdGet8(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#else
#include <Ppi/FspmArchConfigPpi.h>
#endif
#include <CpuRegs.h>
#include <Setup.h>
#include <Platform.h>
#include <PlatformBoardConfig.h>
#include <HostBridgeConfig.h>
#include <PolicyUpdateMacro.h>
#include <CpuDmiPreMemConfig.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/CpuPcieRpLib.h>
#include <Library/CpuDmiInfoLib.h>
#include <Register/CommonMsr.h>
#include <Register/Cpuid.h>
#include <Library/ProcessorTraceMemoryAllocationLib.h>
// AMI_OVERRIDE_START >>> Move it from NbPei.c
#include <Library/PmcPrivateLib.h>
// AMI_OVERRIDE_END <<< Move it from NbPei.c

///
/// Memory Reserved should be between 125% to 150% of the Current required memory
/// otherwise BdsMisc.c would do a reset to make it 125% to avoid s4 resume issues.
///
GLOBAL_REMOVE_IF_UNREFERENCED EFI_MEMORY_TYPE_INFORMATION mDefaultMemoryTypeInformation[] = {
  { EfiACPIReclaimMemory,   FixedPcdGet32 (PcdPlatformEfiAcpiReclaimMemorySize) },  // ASL
  { EfiACPIMemoryNVS,       FixedPcdGet32 (PcdPlatformEfiAcpiNvsMemorySize) },      // ACPI NVS (including S3 related)
  { EfiReservedMemoryType,  FixedPcdGet32 (PcdPlatformEfiReservedMemorySize) },     // BIOS Reserved (including S3 related)
  { EfiRuntimeServicesData, FixedPcdGet32 (PcdPlatformEfiRtDataMemorySize) },       // Runtime Service Data
  { EfiRuntimeServicesCode, FixedPcdGet32 (PcdPlatformEfiRtCodeMemorySize) },       // Runtime Service Code
  { EfiMaxMemoryType, 0 }
};


/**
  UpdatePeiSaPolicyPreMem performs SA PEI Policy initialization

  @retval EFI_SUCCESS              The policy is installed and initialized.
**/
EFI_STATUS
EFIAPI
UpdatePeiSaPolicyPreMem (
  VOID
  )
{
  EFI_STATUS                                      Status;
  EFI_STATUS                                      Status2;
  EFI_STATUS                                      Status3;
  UINTN                                           Lane;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI                 *VariableServices;
  SI_SETUP                                        SiSetup;
  SETUP_DATA                                      SetupData;
  SA_SETUP                                        SaSetup;
  CPU_SETUP                                       CpuSetup;
  UINTN                                           VariableSize;
  SA_MEMORY_RCOMP                                 *RcompData;
  WDT_PPI                                         *gWdtPei;
  UINT8                                           WdtTimeout;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  UINT32                                          RpIndex;
#endif
  UINTN                                           Bundle;
  UINT32                                          RoundedBclkFreq;
  UINT8                                           Index;
// AMI_OVERRIDE_START >>> It will be initialization in NBPei.c
#if 0
  S3_MEMORY_VARIABLE                              S3MemVariable;
#endif
// AMI_OVERRIDE_END <<< It will be initialization in NBPei.c
  UINTN                                           DataSize;
  EFI_MEMORY_TYPE_INFORMATION                     MemoryData[EfiMaxMemoryType + 1];
  EFI_BOOT_MODE                                   BootMode;
  UINT8                                           MorControl;
  PCH_SETUP                                       PchSetup;
  UINT16                                          MmioSize;
  UINT32                                          TraceHubTotalMemSize;
  UINT64                                          PlatformMemorySize;
  UINT16                                          GtVoltageOverride;
  UINT16                                          GtExtraTurboVoltage;
  VOID                                            *MemorySavedData;
#if FixedPcdGetBool(PcdHgEnable) == 1
  HYBRID_GRAPHICS_CONFIG                          *HgGpioData;
#endif
  UINT32                                          RpEnabledMask;
#if FixedPcdGet8(PcdFspModeSelection) == 1
  VOID                                            *FspmUpd;
  // ICL
  VOID                                            *MemorySpdPtr00;
  VOID                                            *MemorySpdPtr10;
#else
  SI_PREMEM_POLICY_PPI                            *SiPreMemPolicyPpi;
  GRAPHICS_PEI_PREMEM_CONFIG                      *GtPreMemConfig;
  MEMORY_CONFIGURATION                            *MemConfig;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PCIE_PEI_PREMEM_CONFIG                          *PciePeiPreMemConfig;
#endif
  PCIE_PEI_PREMEM_CONFIG_GEN3                     *PciePeiPreMemGen3Config;
  OVERCLOCKING_PREMEM_CONFIG                      *OcPreMemConfig;
  SA_MISC_PEI_PREMEM_CONFIG                       *MiscPeiPreMemConfig;
  MEMORY_CONFIG_NO_CRC                            *MemConfigNoCrc;
  CPU_TRACE_HUB_PREMEM_CONFIG                     *CpuTraceHubPreMemConfig;
  VTD_CONFIG                                      *Vtd;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  CPU_PCIE_RP_PREMEM_CONFIG                       *CpuPcieRpPreMemConfig;
#endif
  CPU_DMI_PREMEM_CONFIG                           *CpuDmiPreMemConfig;
  HOST_BRIDGE_PREMEM_CONFIG                       *HostBridgePreMemConfig;
  EFI_PEI_PPI_DESCRIPTOR                          *FspmArchConfigPpiDesc;
  FSPM_ARCH_CONFIG_PPI                            *FspmArchConfigPpi;
#endif
  UINT16                                          AdjustedMmioSize;
  UINT8                                           SaDisplayConfigTable[16] = {0};
  EFI_BOOT_MODE                                   SysBootMode;
  CPU_GENERATION                                  CpuGeneration;
  UINT32                                          ProcessorTraceTotalMemSize;
  MSR_CORE_THREAD_COUNT_REGISTER                  MsrCoreThreadCount;
  CPUID_STRUCTURED_EXTENDED_FEATURE_FLAGS_EBX     Ebx;

  DEBUG ((DEBUG_INFO, "Update PeiSaPolicyUpdate Pre-Mem Start\n"));
  SysBootMode          = 0;
  RcompData            = NULL;
  PlatformMemorySize   = 0;
  TraceHubTotalMemSize = 0;
#if FixedPcdGetBool(PcdHgEnable) == 1
  HgGpioData           = NULL;
#endif
  RpEnabledMask        = 0;
#if FixedPcdGet8(PcdFspModeSelection) == 1
  FspmUpd              = NULL;
  // ICL ERB
  MemorySpdPtr10       = NULL;
  MemorySpdPtr00       = NULL;
#else
  SiPreMemPolicyPpi    = NULL;
  GtPreMemConfig       = NULL;
  MemConfig            = NULL;
  MemConfigNoCrc       = NULL;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PciePeiPreMemConfig  = NULL;
#endif
  PciePeiPreMemGen3Config = NULL;
  OcPreMemConfig       = NULL;
  MiscPeiPreMemConfig  = NULL;
  CpuTraceHubPreMemConfig = NULL;
  HostBridgePreMemConfig = NULL;
  FspmArchConfigPpi    = NULL;
#endif

  ProcessorTraceTotalMemSize = 0;

  AdjustedMmioSize = PcdGet16 (PcdSaMiscMmioSizeAdjustment);
  CpuGeneration    = GetCpuGeneration();

#if FixedPcdGet8(PcdFspModeSelection) == 1
  FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
  ASSERT (FspmUpd != NULL);
#else
  Status = PeiServicesLocatePpi (&gSiPreMemPolicyPpiGuid, 0, NULL, (VOID **) &SiPreMemPolicyPpi);
  ASSERT_EFI_ERROR (Status);

  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gHostBridgePeiPreMemConfigGuid, (VOID *) &HostBridgePreMemConfig);
  ASSERT_EFI_ERROR (Status);

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gSaMiscPeiPreMemConfigGuid, (VOID *) &MiscPeiPreMemConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gGraphicsPeiPreMemConfigGuid, (VOID *) &GtPreMemConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gMemoryConfigGuid, (VOID *) &MemConfig);
  ASSERT_EFI_ERROR(Status);

  if (IsCpuPcieGen3 ()) {
    Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gSaPciePeiPreMemConfigGuid, (VOID *)&PciePeiPreMemGen3Config);
    ASSERT_EFI_ERROR(Status);
  } else {
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
    Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gCpuPciePeiPreMemConfigGuid, (VOID *)&PciePeiPreMemConfig);
    ASSERT_EFI_ERROR(Status);
#endif
  }

#if FixedPcdGetBool(PcdHgEnable) == 1
  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gHybridGraphicsConfigGuid, (VOID *) &HgGpioData);
  ASSERT_EFI_ERROR(Status);
#endif
  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gMemoryConfigNoCrcGuid, (VOID *) &MemConfigNoCrc);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuTraceHubPreMemConfigGuid, (VOID *) &CpuTraceHubPreMemConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gOverclockingPreMemConfigGuid, (VOID *) &OcPreMemConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gVtdConfigGuid, (VOID *)&Vtd);
  ASSERT_EFI_ERROR(Status);

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (!IsCpuPcieGen3 ()) {
    Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gCpuPcieRpPrememConfigGuid, (VOID *)&CpuPcieRpPreMemConfig);
    ASSERT_EFI_ERROR(Status);
  }
#endif

  CpuDmiPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuDmiPreMemConfigGuid, (VOID *)&CpuDmiPreMemConfig);
  ASSERT_EFI_ERROR (Status);
#endif

#if FixedPcdGet8(PcdFspModeSelection) == 0
  RcompData = MemConfigNoCrc->RcompData;
#endif

  //
  // Locate system configuration variable
  //
  Status = PeiServicesLocatePpi(
             &gEfiPeiReadOnlyVariable2PpiGuid, // GUID
             0,                                // INSTANCE
             NULL,                             // EFI_PEI_PPI_DESCRIPTOR
             (VOID **) &VariableServices       // PPI
             );
  ASSERT_EFI_ERROR(Status);

  Status = PeiServicesGetBootMode (&BootMode);
  ASSERT_EFI_ERROR (Status);

  //
  // Initialize S3 Data variable (S3DataPtr)
  //
  VariableSize = 0;
  MemorySavedData = NULL;
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"MemoryConfig",
                               &gMemoryConfigVariableGuid,
                               NULL,
                               &VariableSize,
                               MemorySavedData
                               );
  if (Status == EFI_BUFFER_TOO_SMALL) {
    MemorySavedData = AllocateZeroPool (VariableSize);
    ASSERT (MemorySavedData != NULL);

    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"MemoryConfig",
                                 &gMemoryConfigVariableGuid,
                                 NULL,
                                 &VariableSize,
                                 MemorySavedData
                                 );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Fail to retrieve Variable: MemoryConfig, Status = %r\n", Status));
      ASSERT_EFI_ERROR (Status);
    }
  }
// AMI_OVERRIDE_START >>> Move it from NbPei.c
  else {
    DEBUG((DEBUG_INFO, "Clear DISB\n"));
    PmcClearDramInitScratchpad ();
  }
// AMI_OVERRIDE_END <<< Move it from NbPei.c

#if FixedPcdGet8(PcdFspModeSelection) == 0
  FspmArchConfigPpi = (FSPM_ARCH_CONFIG_PPI *) AllocateZeroPool (sizeof (FSPM_ARCH_CONFIG_PPI));
  if (FspmArchConfigPpi == NULL) {
    ASSERT (FALSE);
    return EFI_OUT_OF_RESOURCES;
  }
  FspmArchConfigPpi->Revision     = 1;
  FspmArchConfigPpi->NvsBufferPtr = MemorySavedData;
  MiscPeiPreMemConfig->S3DataPtr  = MemorySavedData;

  FspmArchConfigPpiDesc = (EFI_PEI_PPI_DESCRIPTOR *) AllocateZeroPool (sizeof (EFI_PEI_PPI_DESCRIPTOR));
  if (FspmArchConfigPpiDesc == NULL) {
    ASSERT (FALSE);
    return EFI_OUT_OF_RESOURCES;
  }
  FspmArchConfigPpiDesc->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
  FspmArchConfigPpiDesc->Guid  = &gFspmArchConfigPpiGuid;
  FspmArchConfigPpiDesc->Ppi   = FspmArchConfigPpi;

  //
  // Install FSP-M Arch Config PPI
  //
  Status = PeiServicesInstallPpi (FspmArchConfigPpiDesc);
  ASSERT_EFI_ERROR (Status);

#else
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmArchUpd.NvsBufferPtr, MiscPeiPreMemConfig->S3DataPtr, MemorySavedData);
#endif



// AMI_OVERRIDE_START >>> It will be initialization in NBPei.c
#if 0
  //
  // Get S3 Memory Variable
  //
  VariableSize = sizeof (S3_MEMORY_VARIABLE);
  Status = VariableServices->GetVariable(
                               VariableServices,
                               S3_MEMORY_VARIABLE_NAME,
                               &gS3MemoryVariableGuid,
                               NULL,
                               &VariableSize,
                               &S3MemVariable
                               );
  if (Status == EFI_SUCCESS) {
#if FixedPcdGet8(PcdFspModeSelection) == 0
    MiscPeiPreMemConfig->AcpiReservedMemoryBase = S3MemVariable.AcpiReservedMemoryBase;
    MiscPeiPreMemConfig->AcpiReservedMemorySize = S3MemVariable.AcpiReservedMemorySize;
    MiscPeiPreMemConfig->SystemMemoryLength     = S3MemVariable.SystemMemoryLength;
#endif
  }
#endif
// AMI_OVERRIDE_END <<< It will be initialization in NBPei.c

// AMI_OVERRIDE_START >>> depend on token PttHciSmm_SUPPORT
#if PttHciSmm_SUPPORT
  VariableSize = sizeof (MorControl);
  Status = VariableServices->GetVariable(
                               VariableServices,
                               MEMORY_OVERWRITE_REQUEST_VARIABLE_NAME,
                               &gEfiMemoryOverwriteControlDataGuid,
                               NULL,
                               &VariableSize,
                               &MorControl
                               );
#else
  Status = EFI_NOT_FOUND;
#endif
// AMI_OVERRIDE_END <<< depend on token PttHciSmm_SUPPORT
  if (EFI_ERROR (Status)) {
    MorControl = 0;
  }

  //
  // Get System configuration variables
  //
  VariableSize = sizeof (SI_SETUP);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"SiSetup",
                               &gSiSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &SiSetup
                               );

  VariableSize = sizeof (SETUP_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               PLATFORM_SETUP_VARIABLE_NAME,
                               &gSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &SetupData
                               );
  ASSERT_EFI_ERROR(Status);

  VariableSize = sizeof (SA_SETUP);
  Status2 = VariableServices->GetVariable (
                                VariableServices,
                                L"SaSetup",
                                &gSaSetupVariableGuid,
                                NULL,
                                &VariableSize,
                                &SaSetup
                                );
  ASSERT_EFI_ERROR(Status2);

  VariableSize = sizeof (CPU_SETUP);
  Status3 = VariableServices->GetVariable (
                                VariableServices,
                                L"CpuSetup",
                                &gCpuSetupVariableGuid,
                                NULL,
                                &VariableSize,
                                &CpuSetup
                                );
  ASSERT_EFI_ERROR(Status3);

  VariableSize = sizeof (PCH_SETUP);
  VariableServices->GetVariable (
                      VariableServices,
                      L"PchSetup",
                      &gPchSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      &PchSetup
                      );

  //
  // Adjust MMIO size for TBT
  //
  for (Index = 0; Index < DTBT_CONTROLLER_SUPPORTED; Index++) {
    if (SetupData.DTbtController[Index] == 1) {
      AdjustedMmioSize += SetupData.DTbtPcieMemRsvd[Index];
    }
  }
  PcdSet16S (PcdSaMiscMmioSizeAdjustment, AdjustedMmioSize);

  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.UserBd,     MiscPeiPreMemConfig->UserBd,      2); // It's a 6L Desktop board by default (btDesktop6Layer)
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CridEnable, MiscPeiPreMemConfig->CridEnable,  SaSetup.CridEnable);

#if (FixedPcdGetBool(PcdFspWrapperEnable) == 1) && (FixedPcdGet8(PcdFspModeSelection) == 0)
  MiscPeiPreMemConfig->TxtImplemented = 0;
#endif

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (!IsCpuPcieGen3 ()) {

    for (RpIndex = 0; RpIndex < GetMaxCpuPciePortNum (); RpIndex++) {
      UPDATE_POLICY (((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpPcieSpeed[RpIndex], CpuPcieRpPreMemConfig->PcieSpeed[RpIndex], SaSetup.PcieRootPortSpeed[RpIndex]);
      UPDATE_POLICY (((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpCdrRelock[RpIndex], CpuPcieRpPreMemConfig->CdrRelock[RpIndex], SaSetup.PcieRootPortCdrRelock[RpIndex]);
      if (SaSetup.PcieRootPortEn[RpIndex]) {
        RpEnabledMask |= (UINT32)(1 << RpIndex);
      }
      else {
        RpEnabledMask &= ~(UINT32)(1 << RpIndex);
      }
    }
    UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpLinkDownGpios, CpuPcieRpPreMemConfig->LinkDownGpios, SaSetup.PcieRootPortLinkDownGpios);
    if (SaSetup.PcieComplianceTestMode == 1) {
      DEBUG ((DEBUG_INFO , "Compliance Test Mode is enabled!!! Disabling PCI Express ClockReqMsgEnable\n"));
      UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpClockReqMsgEnable, CpuPcieRpPreMemConfig->ClkReqMsgEnable, 0);
    } else {
      UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpClockReqMsgEnable, CpuPcieRpPreMemConfig->ClkReqMsgEnable, SaSetup.PcieRootPortClockReqMsgEnable);
    }
    UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.CpuPcieRpEnableMask, CpuPcieRpPreMemConfig->RpEnabledMask, RpEnabledMask);
  }
#endif

  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdAddressTable[0], MiscPeiPreMemConfig->SpdAddressTable[0], PcdGet8 (PcdMrcSpdAddressTable0));
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdAddressTable[1], MiscPeiPreMemConfig->SpdAddressTable[1], PcdGet8 (PcdMrcSpdAddressTable1));
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdAddressTable[2], MiscPeiPreMemConfig->SpdAddressTable[2], PcdGet8 (PcdMrcSpdAddressTable2));
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdAddressTable[3], MiscPeiPreMemConfig->SpdAddressTable[3], PcdGet8 (PcdMrcSpdAddressTable3));

  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CaVrefConfig, MemConfig->CaVrefConfig, PcdGet8 (PcdMrcCaVrefConfig));

#if FixedPcdGet8(PcdFspModeSelection) == 1
  MemorySpdPtr00 = AllocateZeroPool (SPD_DATA_SIZE);
  ASSERT (MemorySpdPtr00 != NULL);
  MemorySpdPtr10 = AllocateZeroPool (SPD_DATA_SIZE);
  ASSERT (MemorySpdPtr10 != NULL);
  ((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr00 = (UINT32) MemorySpdPtr00;
  ((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr10 = (UINT32) MemorySpdPtr10;
#endif

  if (PcdGet32 (PcdMrcRcompResistor)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.RcompResistor, (VOID *)RcompData->RcompResistor, (VOID *)(UINTN)PcdGet32 (PcdMrcRcompResistor), sizeof (UINT16) * SA_MRC_MAX_RCOMP);
  }
  if (PcdGet32 (PcdMrcRcompTarget)) {
#if FixedPcdGetBool(PcdMrcRocketLake) == 1
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.RcompTarget, (VOID *)RcompData->RcompTarget, (VOID *)(UINTN)PcdGet32 (PcdMrcRcompTarget), sizeof (UINT16) * SA_MRC_MAX_RCOMP_TARGETS);
#else
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.RcompTarget, (VOID *)RcompData->RcompTarget, (VOID *)(UINTN)PcdGet32 (PcdMrcRcompTarget), sizeof (UINT16) * MRC_MAX_RCOMP_TARGETS);
#endif
  }

  if (PcdGet32 (PcdMrcDqByteMap)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.DqByteMapCh0, (VOID *)MemConfigNoCrc->DqByteMap, (VOID *)(UINTN)PcdGet32 (PcdMrcDqByteMap), sizeof (UINT8) * SA_MC_MAX_CHANNELS * SA_MRC_ITERATION_MAX * 2);
  }
  if (PcdGet32 (PcdMrcDqsMapCpu2Dram)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.DqsMapCpu2DramCh0, (VOID *)MemConfigNoCrc->DqsMap, (VOID *)(UINTN)PcdGet32 (PcdMrcDqsMapCpu2Dram), sizeof (UINT8) * SA_MC_MAX_CHANNELS * SA_MC_MAX_BYTES_NO_ECC);
  }
  if (PcdGetBool (PcdMrcDqPinsInterleavedControl)) {
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DqPinsInterleaved, MemConfig->DqPinsInterleaved, PcdGetBool (PcdMrcDqPinsInterleaved));
  }
  if (PcdGet32 (PcdMrcSpdData)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr00, (VOID *)MemConfigNoCrc->SpdData->SpdData[0][0], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), SPD_DATA_SIZE);
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr10, (VOID *)MemConfigNoCrc->SpdData->SpdData[1][0], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), SPD_DATA_SIZE);
  }



  if (!EFI_ERROR(Status2)) {
    //
    // Get the Platform Configuration from SetupData
    //
#if FixedPcdGet8(PcdFspModeSelection) == 0
    HostBridgePreMemConfig->MchBar   = (UINTN) PcdGet64 (PcdMchBaseAddress);
    HostBridgePreMemConfig->DmiBar   = (UINTN) PcdGet64 (PcdDmiBaseAddress);
    HostBridgePreMemConfig->EpBar    = (UINTN) PcdGet64 (PcdEpBaseAddress);
    HostBridgePreMemConfig->EdramBar = (UINTN) PcdGet64 (PcdEdramBaseAddress);
    MiscPeiPreMemConfig->SmbusBar    = (UINTN) PcdGet16 (PcdSmbusBaseAddress);
#endif
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsegSize,           MiscPeiPreMemConfig->TsegSize,           PcdGet32 (PcdTsegSize));
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.UserBd,             MiscPeiPreMemConfig->UserBd,             PcdGet8 (PcdSaMiscUserBd));
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MmioSizeAdjustment, HostBridgePreMemConfig->MmioSizeAdjustment, PcdGet16 (PcdSaMiscMmioSizeAdjustment));
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CkeRankMapping, MemConfig->CkeRankMapping, 0xAA);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnableAbove4GBMmio, HostBridgePreMemConfig->EnableAbove4GBMmio, SaSetup.EnableAbove4GBMmio);

    //
    // Initialize the Graphics configuration
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IgdDvmt50PreAlloc,          GtPreMemConfig->IgdDvmt50PreAlloc,             SaSetup.IgdDvmt50PreAlloc);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.InternalGfx,                GtPreMemConfig->InternalGraphics,              SaSetup.InternalGraphics);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PrimaryDisplay,             GtPreMemConfig->PrimaryDisplay,                SaSetup.PrimaryDisplay);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ApertureSize,               GtPreMemConfig->ApertureSize,                  SaSetup.ApertureSize);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GttSize,                    GtPreMemConfig->GttSize,                       SaSetup.GTTSize);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GmAdr64,                    GtPreMemConfig->GmAdr64,                       (UINTN)PcdGet64(PcdGmAdrAddress));

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GttMmAdr,                   GtPreMemConfig->GttMmAdr,                      (UINTN)PcdGet64(PcdGttMmAddress));
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PsmiRegionSize,             GtPreMemConfig->PsmiRegionSize,                SaSetup.GtPsmiRegionSize);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DismSize,                   GtPreMemConfig->DismSize,                      SaSetup.DismSize);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DfdRestoreEnable,           GtPreMemConfig->DfdRestoreEnable,              SaSetup.DfdRestoreEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtPsmiSupport,              GtPreMemConfig->GtPsmiSupport,                 SaSetup.GtPsmiSupport);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DeltaT12PowerCycleDelay,    GtPreMemConfig->DeltaT12PowerCycleDelay,       0x0);

    //
    // Display DDI Initialization ( default Native GPIO as per board during AUTO case)
    //
    CopyMem (SaDisplayConfigTable, (VOID *) (UINTN) PcdGet32 (PcdSaDisplayConfigTable), (UINTN)PcdGet16 (PcdSaDisplayConfigTableSize));
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortAConfig,          GtPreMemConfig->DdiConfiguration.DdiPortAConfig,       SaDisplayConfigTable[0]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortBConfig,          GtPreMemConfig->DdiConfiguration.DdiPortBConfig,       SaDisplayConfigTable[1]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortAHpd,             GtPreMemConfig->DdiConfiguration.DdiPortAHpd,          SaDisplayConfigTable[2]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortBHpd,             GtPreMemConfig->DdiConfiguration.DdiPortBHpd,          SaDisplayConfigTable[3]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortCHpd,             GtPreMemConfig->DdiConfiguration.DdiPortCHpd,          SaDisplayConfigTable[4]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort1Hpd,             GtPreMemConfig->DdiConfiguration.DdiPort1Hpd,          SaDisplayConfigTable[5]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort2Hpd,             GtPreMemConfig->DdiConfiguration.DdiPort2Hpd,          SaDisplayConfigTable[6]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort3Hpd,             GtPreMemConfig->DdiConfiguration.DdiPort3Hpd,          SaDisplayConfigTable[7]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort4Hpd,             GtPreMemConfig->DdiConfiguration.DdiPort4Hpd,          SaDisplayConfigTable[8]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortADdc,             GtPreMemConfig->DdiConfiguration.DdiPortADdc,          SaDisplayConfigTable[9]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortBDdc,             GtPreMemConfig->DdiConfiguration.DdiPortBDdc,          SaDisplayConfigTable[10]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPortCDdc,             GtPreMemConfig->DdiConfiguration.DdiPortCDdc,          SaDisplayConfigTable[11]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort1Ddc,             GtPreMemConfig->DdiConfiguration.DdiPort1Ddc,          SaDisplayConfigTable[12]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort2Ddc,             GtPreMemConfig->DdiConfiguration.DdiPort2Ddc,          SaDisplayConfigTable[13]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort3Ddc,             GtPreMemConfig->DdiConfiguration.DdiPort3Ddc,          SaDisplayConfigTable[14]);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdiPort4Ddc,             GtPreMemConfig->DdiConfiguration.DdiPort4Ddc,          SaDisplayConfigTable[15]);


    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiDeEmphasis,              CpuDmiPreMemConfig->DmiDeEmphasis,            SaSetup.DmiDeEmphasis);
    if (IsCpuPcieGen3 ()) {
      UPDATE_POLICY(((FSPM_UPD *) FspmUpd)->FspmConfig.InitPcieAspmAfterOprom, PciePeiPreMemGen3Config->InitPcieAspmAfterOprom, SaSetup.InitAspmAfterOprom);
      UPDATE_POLICY(((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3ProgramStaticEq, PciePeiPreMemGen3Config->DmiGen3ProgramStaticEq, SaSetup.DmiGen3ProgramStaticEq);
    } else {
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
      UPDATE_POLICY(((FSPM_UPD *) FspmUpd)->FspmConfig.InitPcieAspmAfterOprom, PciePeiPreMemConfig->InitPcieAspmAfterOprom, SaSetup.InitAspmAfterOprom);
#endif
      UPDATE_POLICY(((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3ProgramStaticEq, CpuDmiPreMemConfig->DmiGen3ProgramStaticEq, SaSetup.DmiGen3ProgramStaticEq);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiAspm,                    CpuDmiPreMemConfig->DmiAspm,                  SaSetup.DmiAspm);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiAspmCtrl,                CpuDmiPreMemConfig->DmiAspmCtrl,              SaSetup.DmiAspmCtrl);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiAspmL1ExitLatency,       CpuDmiPreMemConfig->DmiAspmL1ExitLatency,     SaSetup.DmiAspmL1ExitLatency);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiCdrRelock,               CpuDmiPreMemConfig->DmiCdrRelock,             SaSetup.DmiCdrRelock);
    }
    for (Lane = 0; Lane < GetMaxDmiLanes(); Lane++) {
      if (IsCpuPcieGen3 ()) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3RootPortPreset[Lane], PciePeiPreMemGen3Config->DmiGen3RootPortPreset[Lane], SaSetup.DmiGen3RootPortPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3EndPointPreset[Lane], PciePeiPreMemGen3Config->DmiGen3EndPointPreset[Lane], SaSetup.DmiGen3EndPointPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3EndPointHint[Lane],   PciePeiPreMemGen3Config->DmiGen3EndPointHint[Lane],   SaSetup.DmiGen3EndPointHint[Lane]);
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3RootPortPreset[Lane], CpuDmiPreMemConfig->DmiGen3RootPortPreset[Lane], SaSetup.DmiGen3RootPortPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3EndPointPreset[Lane], CpuDmiPreMemConfig->DmiGen3EndPointPreset[Lane], SaSetup.DmiGen3EndPointPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3EndPointHint[Lane],   CpuDmiPreMemConfig->DmiGen3EndPointHint[Lane],   SaSetup.DmiGen3EndPointHint[Lane]);
      }
    }
    for (Bundle = 0; Bundle < GetMaxDmiBundles(); Bundle++) {
      if (IsCpuPcieGen3 ()) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3RxCtlePeaking[Bundle], PciePeiPreMemGen3Config->DmiGen3RxCtlePeaking[Bundle], SaSetup.DmiGen3RxCtlePeaking[Bundle]);
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmiGen3RxCtlePeaking[Bundle], CpuDmiPreMemConfig->DmiGen3RxCtlePeaking[Bundle], SaSetup.DmiGen3RxCtlePeaking[Bundle]);
      }
    }

    //
    // Pcie Gen3
    //
    if (IsCpuPcieGen3 ()) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg0PowerDownUnusedLanes, PciePeiPreMemGen3Config->Peg0PowerDownUnusedLanes, SaSetup.Peg0PowerDownUnusedLanes);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg1PowerDownUnusedLanes, PciePeiPreMemGen3Config->Peg1PowerDownUnusedLanes, SaSetup.Peg1PowerDownUnusedLanes);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg2PowerDownUnusedLanes, PciePeiPreMemGen3Config->Peg2PowerDownUnusedLanes, SaSetup.Peg2PowerDownUnusedLanes);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg3PowerDownUnusedLanes, PciePeiPreMemGen3Config->Peg3PowerDownUnusedLanes, SaSetup.Peg3PowerDownUnusedLanes);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg0Enable,               PciePeiPreMemGen3Config->Peg0Enable,               SaSetup.Peg0Enable);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg1Enable,               PciePeiPreMemGen3Config->Peg1Enable,               SaSetup.Peg1Enable);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg2Enable,               PciePeiPreMemGen3Config->Peg2Enable,               SaSetup.Peg2Enable);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg3Enable,               PciePeiPreMemGen3Config->Peg3Enable,               SaSetup.Peg3Enable);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg0MaxLinkSpeed,         PciePeiPreMemGen3Config->Peg0MaxLinkSpeed,         SaSetup.Gen3Peg0MaxLinkSpeed);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg1MaxLinkSpeed,         PciePeiPreMemGen3Config->Peg1MaxLinkSpeed,         SaSetup.Gen3Peg1MaxLinkSpeed);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg2MaxLinkSpeed,         PciePeiPreMemGen3Config->Peg2MaxLinkSpeed,         SaSetup.Gen3Peg2MaxLinkSpeed);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg3MaxLinkSpeed,         PciePeiPreMemGen3Config->Peg3MaxLinkSpeed,         SaSetup.Gen3Peg3MaxLinkSpeed);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg0MaxLinkWidth,         PciePeiPreMemGen3Config->Peg0MaxLinkWidth,         SaSetup.Gen3Peg0MaxLinkWidth);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg1MaxLinkWidth,         PciePeiPreMemGen3Config->Peg1MaxLinkWidth,         SaSetup.Gen3Peg1MaxLinkWidth);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg2MaxLinkWidth,         PciePeiPreMemGen3Config->Peg2MaxLinkWidth,         SaSetup.Gen3Peg2MaxLinkWidth);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Peg3MaxLinkWidth,         PciePeiPreMemGen3Config->Peg3MaxLinkWidth,         SaSetup.Gen3Peg3MaxLinkWidth);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3ProgramStaticEq,   PciePeiPreMemGen3Config->PegGen3ProgramStaticEq,   SaSetup.PegGen3ProgramStaticEq);

      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3RxCtleOverride,    PciePeiPreMemGen3Config->PegGen3RxCtleOverride, (SaSetup.Peg0Gen3RxCtleOverride) | (SaSetup.Peg1Gen3RxCtleOverride << 1) | (SaSetup.Peg2Gen3RxCtleOverride << 2) | (SaSetup.Peg3Gen3RxCtleOverride << 3) | (SaSetup.DmiGen3RxCtleOverride << 4));
      for (Lane = 0; Lane < GetMaxDmiLanes(); Lane++) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3RootPortPreset[Lane],  PciePeiPreMemGen3Config->PegGen3RootPortPreset[Lane], SaSetup.PegGen3RootPortPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3EndPointPreset[Lane],  PciePeiPreMemGen3Config->PegGen3EndPointPreset[Lane], SaSetup.PegGen3EndPointPreset[Lane]);
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3EndPointHint[Lane],    PciePeiPreMemGen3Config->PegGen3EndPointHint[Lane],   SaSetup.PegGen3EndPointHint[Lane]);
      }
      for (Bundle = 0; Bundle < GetMaxDmiBundles(); Bundle++) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PegGen3RxCtlePeaking[Bundle],   PciePeiPreMemGen3Config->PegGen3RxCtlePeaking[Bundle], SaSetup.PegGen3RxCtlePeaking[Bundle]);
      }
    }

    //
    // External Graphics card scan option.
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SkipExtGfxScan,           MiscPeiPreMemConfig->SkipExtGfxScan,           SaSetup.SkipExtGfxScan);

#if FixedPcdGetBool(PcdHgEnable) == 1
    //
    // SaRtd3Pcie GPIO configuration
    //
    if (SaSetup.PcieCardSelect != 2) {
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.RootPortIndex,       HgGpioData->RootPortIndex,                        PcdGet8 (PcdRootPortIndex));
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[0],  HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.ExpanderNo,   PcdGet8 (PcdPcieSlot1HoldRstExpanderNo));
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[1],  HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.Active,       PcdGetBool (PcdPcieSlot1HoldRstGpioPolarity));
      UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[4],  HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.GpioNo,       PcdGet32 (PcdPcieSlot1HoldRstGpioNo));
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[8],  HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.ExpanderNo, PcdGet8 (PcdPcieSlot1PwrEnableExpanderNo));
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[9],  HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.Active,     PcdGetBool (PcdPcieSlot1PwrEnableGpioPolarity));
      UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[12], HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.GpioNo,     PcdGet32 (PcdPcieSlot1PwrEnableGpioNo));
      UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[20], HgGpioData->CpuPcie0Rtd3Gpio.GpioSupport,          PcdGet8 (PcdPcieSlot1GpioSupport));
    }

    ///
    /// For Elk-Creek card, invert the Power enable signal
    ///
    if (SaSetup.PcieCardSelect == 0) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcie0Rtd3Gpio[9],  HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.Active, !(HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.Active));
    }
    //
    // Initialize the Hybrid Graphics Configuration
    //
    if (SaSetup.PrimaryDisplay == 4) {
      ///
      /// In Hybrid Gfx mode PCIe needs to be always enabled and IGFX must be set as Primary Display.
      ///
// AMI_OVERRIDE_START >>> Disable this PCD due to we also need this value in api mode     
//#if FixedPcdGet8(PcdFspModeSelection) == 0
      HgGpioData->HgMode = 2;  //HgModeMuxless
      HgGpioData->HgSubSystemId = 0x2112;
//      GtPreMemConfig->PrimaryDisplay = 0;
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PrimaryDisplay, GtPreMemConfig->PrimaryDisplay, 0);
//#endif
// AMI_OVERRIDE_END <<< Disable this PCD due to we also need this value in api mode     
    } else if ((SaSetup.PrimaryDisplay == 1) || (SaSetup.PrimaryDisplay == 2) || (SaSetup.PrimaryDisplay == 3)) {
      ///
      /// In PEG or PCI or Auto mode set Hybrid Gfx mode as dGPU
      ///
// AMI_OVERRIDE_START >>> Disable this PCD due to we also need this value in api mode     
//#if FixedPcdGet8(PcdFspModeSelection) == 0
      HgGpioData->HgMode = 3;  //HgModeDgpu
      HgGpioData->HgSubSystemId = 0x2212;
//#endif
// AMI_OVERRIDE_END <<< Disable this PCD due to we also need this value in api mode     
    } else if (SaSetup.PrimaryDisplay == 0) {
      ///
      /// In IGFX only mode mode set Hybrid Gfx mode as Disabled
      ///
// AMI_OVERRIDE_START >>> Disable this PCD due to we also need this value in api mode     
//#if FixedPcdGet8(PcdFspModeSelection) == 0
      HgGpioData->HgMode = 0;  //HgModeDisabled
      HgGpioData->HgSubSystemId = 0x2212;
//#endif
// AMI_OVERRIDE_END <<< Disable this PCD due to we also need this value in api mode 
    }

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HgDelayAfterPwrEn,     HgGpioData->HgDelayAfterPwrEn,     SaSetup.DelayAfterPwrEn);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HgDelayAfterHoldReset, HgGpioData->HgDelayAfterHoldReset, SaSetup.DelayAfterHoldReset);
#endif

    ///
    /// Initialize the VTD Configuration
    ///
    if (SaSetup.EnableVtd == 0) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdDisable,   Vtd->VtdDisable,   1);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.X2ApicOptOut, Vtd->X2ApicOptOut, 1);
      for (Index = 0; Index < GetMaxVtdEngineNumber(); Index++) {
        UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.VtdBaseAddress[Index], Vtd->BaseAddress[Index], 0);
      }
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PreBootDmaMask, Vtd->PreBootDmaMask, 0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmaBufferSize, Vtd->DmaBufferSize, 0);
    } else {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdDisable,   Vtd->VtdDisable,   0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.X2ApicOptOut, Vtd->X2ApicOptOut, SaSetup.X2ApicOptOut);
      for (Index = 0; Index < GetMaxVtdEngineNumber(); Index++) {
        UPDATE_POLICY(((FSPM_UPD *)FspmUpd)->FspmConfig.VtdBaseAddress[Index], Vtd->BaseAddress[Index], GetVtdBaseAddress (Index));
      }
      if ((SetupData.ControlIommu) != 0) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PreBootDmaMask, Vtd->PreBootDmaMask, 1);
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PreBootDmaMask, Vtd->PreBootDmaMask, 0);
      }

      PeiServicesGetBootMode (&SysBootMode);
      if (SysBootMode == BOOT_ON_S3_RESUME) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmaBufferSize, Vtd->DmaBufferSize, PcdGet32 (PcdVTdPeiDmaBufferSizeS3));
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmaBufferSize, Vtd->DmaBufferSize, PcdGet32 (PcdVTdPeiDmaBufferSize));
      }
    }
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DmaControlGuarantee, Vtd->DmaControlGuarantee, SaSetup.DmaControlGuarantee);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdIgdEnable, Vtd->VtdIgdEnable, SaSetup.VtdIgdEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdIopEnable, Vtd->VtdIopEnable, SaSetup.VtdIopEnable);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HobBufferSize,         MemConfig->HobBufferSize,      SaSetup.HobBufferSize);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EccSupport,            MemConfig->EccSupport,         SaSetup.EccSupport);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaGv,                  MemConfig->SaGv,               SaSetup.SaGv);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.FreqSaGvLow,           MemConfig->FreqSaGvLow,        SaSetup.FreqSaGvLow);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.FreqSaGvMid,           MemConfig->FreqSaGvMid,        SaSetup.FreqSaGvMid);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdrSpeedControl,       MemConfig->DdrSpeedControl,    SaSetup.DdrSpeedControl);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaGvLowGear2,          MemConfig->SaGvLowGear2,       SaSetup.SaGvLowGear2);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaGvMidGear2,          MemConfig->SaGvMidGear2,       SaSetup.SaGvMidGear2);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaGvHighGear2,         MemConfig->SaGvHighGear2,      SaSetup.SaGvHighGear2);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EpgEnable,             MemConfig->EpgEnable,          SaSetup.EpgEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Idd3n,                 MemConfig->Idd3n,              SaSetup.Idd3n);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Idd3p,                 MemConfig->Idd3p,              SaSetup.Idd3p);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdProfileSelected,    MemConfig->SpdProfileSelected, (CpuSetup.OverclockingSupport == 0) ? 0 : SaSetup.SpdProfileSelected);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RealtimeMemoryOC,      MemConfig->RealtimeMemoryOC,   SaSetup.RealtimeMemoryOC);

    //
    // If user custom profile is selected, we will send the setup values to the MRC.
    // The setup values will be the current memory settings plus user override values.
    // If any other profile is selected or a WDT timeout has occured, we zero out
    // the settings just to be safe.
    //
    gWdtPei = NULL;
    Status = PeiServicesLocatePpi(
               &gWdtPpiGuid,
               0,
               NULL,
               (VOID **) &gWdtPei
               );
    if (gWdtPei != NULL) {
      WdtTimeout = gWdtPei->CheckStatus();
    } else {
      WdtTimeout = FALSE;
    }

    if ((SaSetup.SpdProfileSelected == UserDefined) && (WdtTimeout == FALSE)) {
      //
      // If USER custom profile is selected, we will start the WDT.
      //
      if (gWdtPei != NULL) {
        Status = gWdtPei->ReloadAndStart(WDT_TIMEOUT);
      }

      //
      // Read DDR RefClk setting selected in Bios setup, 0 for 133MHz and 1 for 100MHz.
      //
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VddVoltage,   MemConfig->VddVoltage,          SaSetup.MemoryVoltage); // Vddq in [mV], 0 = platform default.
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RefClk,       MemConfig->RefClk,              SaSetup.DdrRefClk);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Ratio,        MemConfig->Ratio,               SaSetup.DdrRatio);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tCL,          MemConfig->tCL,                 SaSetup.tCL);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tCWL,         MemConfig->tCWL,                SaSetup.tCWL);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tFAW,         MemConfig->tFAW,                SaSetup.tFAW);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRAS,         MemConfig->tRAS,                SaSetup.tRAS);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRCDtRP,      MemConfig->tRCDtRP,             SaSetup.tRCDtRP);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tREFI,        MemConfig->tREFI,               SaSetup.tREFI);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRFC,         MemConfig->tRFC,                SaSetup.tRFC);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRRD,         MemConfig->tRRD,                SaSetup.tRRD);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRTP,         MemConfig->tRTP,                SaSetup.tRTP);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tWR,          MemConfig->tWR,                 SaSetup.tWR);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tWTR,         MemConfig->tWTR,                SaSetup.tWTR);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.NModeSupport, MemConfig->NModeSupport,        SaSetup.NModeSupport);
    } else {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VddVoltage,   MemConfig->VddVoltage,          0); // Use platform default as the safe value.
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Ratio,        MemConfig->Ratio,               0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tCL,          MemConfig->tCL,                 0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tCWL,         MemConfig->tCWL,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tFAW,         MemConfig->tFAW,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRAS,         MemConfig->tRAS,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRCDtRP,      MemConfig->tRCDtRP,             0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tREFI,        MemConfig->tREFI,               0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRFC,         MemConfig->tRFC,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRRD,         MemConfig->tRRD,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tRTP,         MemConfig->tRTP,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tWR,          MemConfig->tWR,                 0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.tWTR,         MemConfig->tWTR,                0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.NModeSupport, MemConfig->NModeSupport,        0);
    }
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RemapEnable,      MemConfig->RemapEnable,      SaSetup.RemapEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MrcFastBoot,      MemConfig->MrcFastBoot,      SaSetup.MrcFastBoot);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PowerDownMode,            MemConfig->PowerDownMode,         SaSetup.PowerDownMode);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PwdwnIdleCounter,         MemConfig->PwdwnIdleCounter,      SaSetup.PwdwnIdleCounter);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ScramblerSupport,         MemConfig->ScramblerSupport,      SaSetup.ScramblerSupport);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TrainTrace,               MemConfig->TrainTrace,            SaSetup.TrainTrace);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RmtPerTask,               MemConfig->RmtPerTask,            SaSetup.RmtPerTask);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MrcTrainOnWarm,   MemConfig->MrcTrainOnWarm,   SaSetup.MrcTrainOnWarm);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.LowSupplyEnData,  MemConfig->LowSupplyEnData,  SaSetup.LowSupplyEnData);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.LowSupplyEnCcc,   MemConfig->LowSupplyEnCcc,   SaSetup.LowSupplyEnCcc);

    DEBUG_CODE (
      DEBUG_CONFIG_DATA DebugConfigData;

      VariableSize = sizeof (DEBUG_CONFIG_DATA);
      Status = VariableServices->GetVariable (
                                   VariableServices,
                                   L"DebugConfigData",
                                   &gDebugConfigVariableGuid,
                                   NULL,
                                   &VariableSize,
                                   &DebugConfigData
                                   );
      ASSERT_EFI_ERROR (Status);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SerialDebugMrcLevel, MemConfigNoCrc->SerialDebugLevel, DebugConfigData.SerialDebugMrcLevel);
    );
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ECT,                   MemConfig->ECT,                 SaSetup.ECT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SOT,                   MemConfig->SOT,                 SaSetup.SOT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ERDMPRTC2D,            MemConfig->ERDMPRTC2D,          SaSetup.ERDMPRTC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDMPRT,                MemConfig->RDMPRT,              SaSetup.RDMPRT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RCVET,                 MemConfig->RCVET,               SaSetup.RCVET);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.JWRL,                  MemConfig->JWRL,                SaSetup.JWRL);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EWRTC2D,               MemConfig->EWRTC2D,             SaSetup.EWRTC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ERDTC2D,               MemConfig->ERDTC2D,             SaSetup.ERDTC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRTC1D,                MemConfig->WRTC1D,              SaSetup.WRTC1D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRVC1D,                MemConfig->WRVC1D,              SaSetup.WRVC1D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDTC1D,                MemConfig->RDTC1D,              SaSetup.RDTC1D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DIMMODTT,              MemConfig->DIMMODTT,            SaSetup.DIMMODTT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DIMMRONT,              MemConfig->DIMMRONT,            SaSetup.DIMMRONT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRSRT,                 MemConfig->WRSRT,               SaSetup.WRSRT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDODTT,                MemConfig->RDODTT,              SaSetup.RDODTT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDEQT,                 MemConfig->RDEQT,               SaSetup.RDEQT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDAPT,                 MemConfig->RDAPT,               SaSetup.RDAPT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRTC2D,                MemConfig->WRTC2D,              SaSetup.WRTC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDTC2D,                MemConfig->RDTC2D,              SaSetup.RDTC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRVC2D,                MemConfig->WRVC2D,              SaSetup.WRVC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDVC2D,                MemConfig->RDVC2D,              SaSetup.RDVC2D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CMDVC,                 MemConfig->CMDVC,               SaSetup.CMDVC);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.LCT,                   MemConfig->LCT,                 SaSetup.LCT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RTL,                   MemConfig->RTL,                 SaSetup.RTL);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TAT,                   MemConfig->TAT,                 SaSetup.TAT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RCVENC1D,              MemConfig->RCVENC1D,            SaSetup.RCVENC1D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RMT,                   MemConfig->RMT,                 SaSetup.RMT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RMTBIT,                MemConfig->RMTBIT,              SaSetup.RMTBIT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MarginLimitCheck,      MemConfig->MarginLimitCheck,    SaSetup.MarginLimitCheck);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MarginLimitL2,         MemConfig->MarginLimitL2,       SaSetup.MarginLimitL2);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MEMTST,                MemConfig->MEMTST,              SaSetup.MEMTST);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ALIASCHK,              MemConfig->ALIASCHK,            SaSetup.ALIASCHK);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RMC,                   MemConfig->RMC,                 SaSetup.RMC);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRDSUDT,               MemConfig->WRDSUDT,             SaSetup.WRDSUDT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WRDSEQT,               MemConfig->WRDSEQT,             SaSetup.WRDSEQT);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CMDSR,                 MemConfig->CMDSR,               SaSetup.CMDSR);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CMDDSEQ,               MemConfig->CMDDSEQ,             SaSetup.CMDDSEQ);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CMDNORM,               MemConfig->CMDNORM,             SaSetup.CMDNORM);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EWRDSEQ,               MemConfig->EWRDSEQ,             SaSetup.EWRDSEQ);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RDVC1D,                MemConfig->RDVC1D,              SaSetup.RDVC1D);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DIMMODTCA,             MemConfig->DIMMODTCA,           SaSetup.DIMMODTCA);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DCC,                   MemConfig->DCC,                 SaSetup.DCC);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DQDFE,                 MemConfig->DQDFE,               SaSetup.DQDFE);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Lp4DqsOscEn,           MemConfig->Lp4DqsOscEn,         SaSetup.Lp4DqsOscEn);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MrcSafeConfig,         MemConfig->MrcSafeConfig,       SaSetup.MrcSafeConfig);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SafeMode,              MemConfig->SafeMode,            SaSetup.SafeMode);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Ddr4OneDpc,            MemConfig->Ddr4OneDpc,          SaSetup.Ddr4OneDpc);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ExitOnFailure,         MemConfig->ExitOnFailure,       SaSetup.ExitOnFailure);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RhPrevention,          MemConfig->RhPrevention,        SaSetup.RhPrevention);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RhSolution,            MemConfig->RhSolution,          SaSetup.RhSolution);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RhActProbability,      MemConfig->RhActProbability,    SaSetup.RhActProbability);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ChHashEnable,          MemConfig->ChHashEnable,        SaSetup.ChHashEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ChHashMask,            MemConfig->ChHashMask,          SaSetup.ChHashMask);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ChHashInterleaveBit,   MemConfig->ChHashInterleaveBit, SaSetup.ChHashInterleaveBit);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ExtendedBankHashing,   MemConfig->ExtendedBankHashing, SaSetup.ExtendedBankHashing);

#if FixedPcdGetBool(PcdMrcRocketLake) == 0
#if FixedPcdGet8(PcdFspModeSelection) == 0
    MemConfig->Vc1ReadMeter = SaSetup.Vc1ReadMeter;
#endif
#endif

#if FixedPcdGetBool(PcdUpServerEnable) == 1
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.UserThresholdEnable,     MemConfig->UserThresholdEnable,     SaSetup.UserThresholdEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.UserBudgetEnable,        MemConfig->UserBudgetEnable,        SaSetup.UserBudgetEnable);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodTcritMax,            MemConfig->TsodTcritMax,            SaSetup.TsodTcritMax);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodEventMode,           MemConfig->TsodEventMode,           SaSetup.TsodEventMode);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodEventPolarity,       MemConfig->TsodEventPolarity,       SaSetup.TsodEventPolarity);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodCriticalEventOnly,   MemConfig->TsodCriticalEventOnly,   SaSetup.TsodCriticalEventOnly);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodEventOutputControl,  MemConfig->TsodEventOutputControl,  SaSetup.TsodEventOutputControl);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodAlarmwindowLockBit,  MemConfig->TsodAlarmwindowLockBit,  SaSetup.TsodAlarmwindowLockBit);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodCriticaltripLockBit, MemConfig->TsodCriticaltripLockBit, SaSetup.TsodCriticaltripLockBit);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodShutdownMode,        MemConfig->TsodShutdownMode,        SaSetup.TsodShutdownMode);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodThigMax,             MemConfig->TsodThigMax,             SaSetup.TsodThigMax);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.TsodManualEnable,        MemConfig->TsodManualEnable,        SaSetup.TsodManualEnable);
#endif
    //
    // Thermal Options
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnableExtts,              MemConfig->EnableExtts,           SaSetup.EnableExtts);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnableCltm,               MemConfig->EnableCltm,            SaSetup.EnableCltm);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnableOltm,               MemConfig->EnableOltm,            SaSetup.EnableOltm);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnablePwrDn,              MemConfig->EnablePwrDn,           SaSetup.EnablePwrDn);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnablePwrDnLpddr,         MemConfig->EnablePwrDnLpddr,      SaSetup.EnablePwrDnLpddr);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.Refresh2X,                MemConfig->Refresh2X,             SaSetup.Refresh2X);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdrThermalSensor,         MemConfig->DdrThermalSensor,      SaSetup.DdrThermalSensor);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.UserPowerWeightsEn,       MemConfig->UserPowerWeightsEn,    SaSetup.UserPowerWeightsEn);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.EnergyScaleFact,          MemConfig->EnergyScaleFact,       SaSetup.EnergyScaleFact);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplPwrFlCh1,             MemConfig->RaplPwrFlCh1,          SaSetup.RaplPwrFlCh1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplPwrFlCh0,             MemConfig->RaplPwrFlCh0,          SaSetup.RaplPwrFlCh0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim2Lock,             MemConfig->RaplLim2Lock,          SaSetup.RaplLim2Lock);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim2WindX,            MemConfig->RaplLim2WindX,         SaSetup.RaplLim2WindX);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim2WindY,            MemConfig->RaplLim2WindY,         SaSetup.RaplLim2WindY);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim2Ena,              MemConfig->RaplLim2Ena,           SaSetup.RaplLim2Ena);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim2Pwr,              MemConfig->RaplLim2Pwr,           SaSetup.RaplLim2Pwr);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim1WindX,            MemConfig->RaplLim1WindX,         SaSetup.RaplLim1WindX);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim1WindY,            MemConfig->RaplLim1WindY,         SaSetup.RaplLim1WindY);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim1Ena,              MemConfig->RaplLim1Ena,           SaSetup.RaplLim1Ena);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RaplLim1Pwr,              MemConfig->RaplLim1Pwr,           SaSetup.RaplLim1Pwr);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmThresholdCh0Dimm0,    MemConfig->WarmThresholdCh0Dimm0, SaSetup.WarmThresholdCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmThresholdCh0Dimm1,    MemConfig->WarmThresholdCh0Dimm1, SaSetup.WarmThresholdCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmThresholdCh1Dimm0,    MemConfig->WarmThresholdCh1Dimm0, SaSetup.WarmThresholdCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmThresholdCh1Dimm1,    MemConfig->WarmThresholdCh1Dimm1, SaSetup.WarmThresholdCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotThresholdCh0Dimm0,     MemConfig->HotThresholdCh0Dimm0,  SaSetup.HotThresholdCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotThresholdCh0Dimm1,     MemConfig->HotThresholdCh0Dimm1,  SaSetup.HotThresholdCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotThresholdCh1Dimm0,     MemConfig->HotThresholdCh1Dimm0,  SaSetup.HotThresholdCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotThresholdCh1Dimm1,     MemConfig->HotThresholdCh1Dimm1,  SaSetup.HotThresholdCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmBudgetCh0Dimm0,       MemConfig->WarmBudgetCh0Dimm0,    SaSetup.WarmBudgetCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmBudgetCh0Dimm1,       MemConfig->WarmBudgetCh0Dimm1,    SaSetup.WarmBudgetCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmBudgetCh1Dimm0,       MemConfig->WarmBudgetCh1Dimm0,    SaSetup.WarmBudgetCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WarmBudgetCh1Dimm1,       MemConfig->WarmBudgetCh1Dimm1,    SaSetup.WarmBudgetCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotBudgetCh0Dimm0,        MemConfig->HotBudgetCh0Dimm0,     SaSetup.HotBudgetCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotBudgetCh0Dimm1,        MemConfig->HotBudgetCh0Dimm1,     SaSetup.HotBudgetCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotBudgetCh1Dimm0,        MemConfig->HotBudgetCh1Dimm0,     SaSetup.HotBudgetCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.HotBudgetCh1Dimm1,        MemConfig->HotBudgetCh1Dimm1,     SaSetup.HotBudgetCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IdleEnergyCh0Dimm1,       MemConfig->IdleEnergyCh0Dimm1,    SaSetup.IdleEnergyCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IdleEnergyCh0Dimm0,       MemConfig->IdleEnergyCh0Dimm0,    SaSetup.IdleEnergyCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PdEnergyCh0Dimm1,         MemConfig->PdEnergyCh0Dimm1,      SaSetup.PdEnergyCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PdEnergyCh0Dimm0,         MemConfig->PdEnergyCh0Dimm0,      SaSetup.PdEnergyCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ActEnergyCh0Dimm1,        MemConfig->ActEnergyCh0Dimm1,     SaSetup.ActEnergyCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ActEnergyCh0Dimm0,        MemConfig->ActEnergyCh0Dimm0,     SaSetup.ActEnergyCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RdEnergyCh0Dimm1,         MemConfig->RdEnergyCh0Dimm1,      SaSetup.RdEnergyCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RdEnergyCh0Dimm0,         MemConfig->RdEnergyCh0Dimm0,      SaSetup.RdEnergyCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WrEnergyCh0Dimm1,         MemConfig->WrEnergyCh0Dimm1,      SaSetup.WrEnergyCh0Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WrEnergyCh0Dimm0,         MemConfig->WrEnergyCh0Dimm0,      SaSetup.WrEnergyCh0Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IdleEnergyCh1Dimm1,       MemConfig->IdleEnergyCh1Dimm1,    SaSetup.IdleEnergyCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IdleEnergyCh1Dimm0,       MemConfig->IdleEnergyCh1Dimm0,    SaSetup.IdleEnergyCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PdEnergyCh1Dimm1,         MemConfig->PdEnergyCh1Dimm1,      SaSetup.PdEnergyCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PdEnergyCh1Dimm0,         MemConfig->PdEnergyCh1Dimm0,      SaSetup.PdEnergyCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ActEnergyCh1Dimm1,        MemConfig->ActEnergyCh1Dimm1,     SaSetup.ActEnergyCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ActEnergyCh1Dimm0,        MemConfig->ActEnergyCh1Dimm0,     SaSetup.ActEnergyCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RdEnergyCh1Dimm1,         MemConfig->RdEnergyCh1Dimm1,      SaSetup.RdEnergyCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RdEnergyCh1Dimm0,         MemConfig->RdEnergyCh1Dimm0,      SaSetup.RdEnergyCh1Dimm0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WrEnergyCh1Dimm1,         MemConfig->WrEnergyCh1Dimm1,      SaSetup.WrEnergyCh1Dimm1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.WrEnergyCh1Dimm0,         MemConfig->WrEnergyCh1Dimm0,      SaSetup.WrEnergyCh1Dimm0);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SrefCfgEna,               MemConfig->SrefCfgEna,            SaSetup.SrefCfgEna);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ThrtCkeMinDefeat,         MemConfig->ThrtCkeMinDefeat,      SaSetup.ThrtCkeMinDefeat);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ThrtCkeMinTmr,            MemConfig->ThrtCkeMinTmr,         SaSetup.ThrtCkeMinTmr);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.ThrtCkeMinDefeatLpddr,    MemConfig->ThrtCkeMinDefeatLpddr, SaSetup.ThrtCkeMinDefeatLpddr);

#if FixedPcdGet8(PcdFspModeSelection) == 0
    MemConfig->ThrtCkeMinTmrLpddr = SaSetup.ThrtCkeMinTmrLpddr;
#endif

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DisableDimmChannel0, MemConfig->DisableDimmChannel[0], SaSetup.DisableDimmChannel0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DisableDimmChannel1, MemConfig->DisableDimmChannel[1], SaSetup.DisableDimmChannel1);

    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DllBwEn0, MemConfig->DllBwEn0, SaSetup.DllBwEn0);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DllBwEn1, MemConfig->DllBwEn1, SaSetup.DllBwEn1);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DllBwEn2, MemConfig->DllBwEn2, SaSetup.DllBwEn2);
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DllBwEn3, MemConfig->DllBwEn3, SaSetup.DllBwEn3);

#if FixedPcdGet8(PcdFspModeSelection) == 0
    MemConfig->RetrainOnFastFail = SaSetup.RetrainOnFastFail;
#endif
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IsvtIoPort, MemConfig->IsvtIoPort, 0x99);

    //
    // Setup BCLK value is in 10kHz units. Convert to Hertz for MRC to use. We need to round
    // the BCLK value to the nearest coarse BCLK freq.
    //
    RoundedBclkFreq = SaSetup.BclkFrequency * 10000;
    if (RoundedBclkFreq > BCLK_MAX) {
      RoundedBclkFreq = BCLK_MAX;
    } else if (RoundedBclkFreq < BCLK_100) {
      RoundedBclkFreq = BCLK_100;
    }

    if ((RoundedBclkFreq % BCLK_GRANULARITY) != 0) {
      RoundedBclkFreq += (BCLK_GRANULARITY - (RoundedBclkFreq % BCLK_GRANULARITY));
    }
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BClkFrequency, MemConfig->BClkFrequency, RoundedBclkFreq);

    //
    // DDR Frequency Limit (0 = Auto)
    // The values must match the definitions in IcelakeSiliconPkg\SystemAgent\MemoryInit\Include\MrcInterface.h
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DdrFreqLimit, MemConfig->DdrFreqLimit, SaSetup.DdrFreqLimit);

    //
    // Update MemTestOnWarmBoot variable. Default is run BaseMemoryTest on warm boot.
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MemTestOnWarmBoot, MemConfigNoCrc->MemTestOnWarmBoot, SaSetup.MemTestOnWarmBoot);

    //
    // Update CleanMemory variable from Memory overwrite request value. Ignore if we are performing capsule update.
    //
    if ((BootMode != BOOT_ON_FLASH_UPDATE) && (BootMode != BOOT_ON_S3_RESUME)) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CleanMemory, MemConfigNoCrc->CleanMemory, (BOOLEAN)(MorControl & MOR_CLEAR_MEMORY_BIT_MASK));
    }

    //
    // Based on BIOS setup to determine maximum top of memory size below 4G, and reserved for MMIO
    //
    switch (SaSetup.MaxTolud) {
      case MAX_TOLUD_DYNAMIC:
        MmioSize = 0x0;
        break;
      case MAX_TOLUD_1G:
        MmioSize = 0xC00;
        break;
      case MAX_TOLUD_1_25G:
        MmioSize = 0xB00;
        break;
      case MAX_TOLUD_1_5G:
        MmioSize = 0xA00;
        break;
      case MAX_TOLUD_1_75G:
        MmioSize = 0x900;
        break;
      case MAX_TOLUD_2G:
        MmioSize = 0x800;
        break;
      case MAX_TOLUD_2_25G:
        MmioSize = 0x700;
        break;
      case MAX_TOLUD_2_5G:
        MmioSize = 0x600;
        break;
      case MAX_TOLUD_2_75G:
        MmioSize = 0x500;
        break;
      default:
      case MAX_TOLUD_3G:
        MmioSize = 0x400;
        break;
      case MAX_TOLUD_3_25G:
        MmioSize = 0x300;
        break;
      case MAX_TOLUD_3_5G:
        MmioSize = 0x200;
        break;
    }
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MmioSize, HostBridgePreMemConfig->MmioSize, MmioSize);
    if (CpuGeneration != EnumCmlCpu) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMode,        CpuTraceHubPreMemConfig->TraceHub.EnableMode,         SaSetup.CpuTraceHubMode);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMemReg0Size, CpuTraceHubPreMemConfig->TraceHub.MemReg0Size, SaSetup.CpuTraceHubMemReg0Size);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMemReg1Size, CpuTraceHubPreMemConfig->TraceHub.MemReg1Size, SaSetup.CpuTraceHubMemReg1Size);
      //
      // When DCD bit is set, the CPU Trace Hub Mem Buffer Size 1 is hidden,
      // the expectation is MSC1BAR and MSC1SIZE should 0x0.
      //
      if (IsCpuDebugDisabled ()) {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CpuTraceHubMemReg1Size, CpuTraceHubPreMemConfig->TraceHub.MemReg1Size, 0);
      }
    }
  }

#if FixedPcdGet8(PcdFspModeSelection) == 0
  //
  // mutiplied by 2 for adding aligned memory (overhead) for natural alignment.
  // please refer to InternalAllocateAlignedPages (), the overhead will be free when creating memory map, it won't waste
  //
  TraceHubTotalMemSize = 2 * TraceHubCalculateTotalBufferSize (
                               SiSetup.PlatformDebugConsent,
                               SaSetup.CpuTraceHubMode,
                               SaSetup.CpuTraceHubMemReg0Size,
                               SaSetup.CpuTraceHubMemReg1Size,
                               PchSetup.PchTraceHubMode,
                               PchSetup.PchTraceHubMemReg0Size,
                               PchSetup.PchTraceHubMemReg1Size
                               );
#endif

  DataSize = sizeof (MemoryData);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               EFI_MEMORY_TYPE_INFORMATION_VARIABLE_NAME,
                               &gEfiMemoryTypeInformationGuid,
                               NULL,
                               &DataSize,
                               &MemoryData
                               );
  ///
  /// Accumulate maximum amount of memory needed
  ///
#if FixedPcdGet8(PcdFspModeSelection) == 1
  PlatformMemorySize = ((FSPM_UPD *) FspmUpd)->FspmConfig.PlatformMemorySize;
#else
  PlatformMemorySize = MemConfigNoCrc->PlatformMemorySize;
#endif
  AsmCpuidEx (CPUID_STRUCTURED_EXTENDED_FEATURE_FLAGS, 0, NULL, &Ebx.Uint32, NULL, NULL);
  if ((Ebx.Bits.IntelProcessorTrace == 1) && (CpuSetup.ProcessorTraceMemSize < EnumProcessorTraceMemDisable)) {
    ///
    /// Get the total number of enabled processor threads.
    /// Read MSR 0x35 to get the max enabled number of cores/threads.
    ///
    MsrCoreThreadCount.Uint64 = AsmReadMsr64 (MSR_CORE_THREAD_COUNT);

    //
    // Multiply by number of threads. Adding one more (+1) to the multiplier for adding aligned memory (overhead) for natural alignment.
    //
    ProcessorTraceTotalMemSize = (SIZE_4KB << CpuSetup.ProcessorTraceMemSize) * (MsrCoreThreadCount.Bits.Threadcount + 1);
    }
  if (EFI_ERROR (Status)) {
// AMI_OVERRIDE_START >>> Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
#if 0
    if (BootMode == BOOT_IN_RECOVERY_MODE) {
      PlatformMemorySize = PEI_RECOVERY_MIN_MEMORY_SIZE;
    } else {
#endif
// AMI_OVERRIDE_END <<< Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
      ///
      /// Use default value to avoid memory fragment. Plus tracehub memory if required.
      /// OS boot/installation fails if there is not enough continuous memory available
      ///
      PlatformMemorySize = PEI_MIN_MEMORY_SIZE + TraceHubTotalMemSize + ProcessorTraceTotalMemSize;
      DataSize = sizeof (mDefaultMemoryTypeInformation);
      CopyMem (MemoryData, mDefaultMemoryTypeInformation, DataSize);
// AMI_OVERRIDE_START >>> Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
#if 0
    }
#endif
// AMI_OVERRIDE_END <<< Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
  } else {
    ///
    /// Start with at least PEI_MIN_MEMORY_SIZE of memory for the DXE Core and the DXE Stack
    ///
    PlatformMemorySize = PEI_MIN_MEMORY_SIZE + TraceHubTotalMemSize + ProcessorTraceTotalMemSize;
  }
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PlatformMemorySize, MemConfigNoCrc->PlatformMemorySize, PlatformMemorySize);

// AMI_OVERRIDE_START >>> Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
#if 0
  if (BootMode != BOOT_IN_RECOVERY_MODE) {
#else
  if (1) {
#endif
// AMI_OVERRIDE_END <<< Since AMI recovery goes to DXE, PlatformMemorySize should include all of memory type.
    for (Index = 0; Index < DataSize / sizeof (EFI_MEMORY_TYPE_INFORMATION); Index++) {
      PlatformMemorySize += MemoryData[Index].NumberOfPages * EFI_PAGE_SIZE;
    }
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PlatformMemorySize, MemConfigNoCrc->PlatformMemorySize, PlatformMemorySize);
    //
    // Initialize the Overclocking Configuration
    //
    UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.OcSupport, OcPreMemConfig->OcSupport, CpuSetup.OverclockingSupport);

#if FixedPcdGet8(PcdFspModeSelection) == 1
    if (((FSPM_UPD *) FspmUpd)->FspmConfig.OcSupport && (WdtTimeout == FALSE)) {
#else
    if (OcPreMemConfig->OcSupport && (WdtTimeout == FALSE)) {
#endif
      //
      // SA Domain
      //
      if (SaSetup.UncoreVoltageOffsetPrefix == 1) {
        //
        // Offset is negative, need to convert
        //
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaVoltageOffset, OcPreMemConfig->SaVoltageOffset, (INT16)(~SaSetup.UncoreVoltageOffset + 1));
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaVoltageOffset, OcPreMemConfig->SaVoltageOffset, SaSetup.UncoreVoltageOffset);
      }

      //
      // GT Domain
      //
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtMaxOcRatio , OcPreMemConfig->GtMaxOcRatio,  SaSetup.GtMaxOcRatio);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageMode, OcPreMemConfig->GtVoltageMode, SaSetup.GtVoltageMode);

#if FixedPcdGet8(PcdFspModeSelection) == 1
      if (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageMode == OC_LIB_OFFSET_ADAPTIVE) {
#else
      if (OcPreMemConfig->GtVoltageMode == OC_LIB_OFFSET_ADAPTIVE) {
#endif
        GtVoltageOverride   = 0;
        GtExtraTurboVoltage = SaSetup.GtExtraTurboVoltage;
#if FixedPcdGet8(PcdFspModeSelection) == 1
      } else if (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageMode == OC_LIB_OFFSET_OVERRIDE) {
#else
      } else if (OcPreMemConfig->GtVoltageMode == OC_LIB_OFFSET_OVERRIDE) {
#endif
        GtVoltageOverride   = SaSetup.GtVoltageOverride;
        GtExtraTurboVoltage = 0;
      } else {
        GtVoltageOverride   = 0;
        GtExtraTurboVoltage = 0;
      }
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageOverride,   OcPreMemConfig->GtVoltageOverride,   GtVoltageOverride);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtExtraTurboVoltage, OcPreMemConfig->GtExtraTurboVoltage, GtExtraTurboVoltage);

      if (SaSetup.GtVoltageOffsetPrefix == 1) {
        //
        // Offset is negative, need to convert
        //
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageOffset, OcPreMemConfig->GtVoltageOffset, (INT16)(~SaSetup.GtVoltageOffset + 1));
      } else {
        UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageOffset, OcPreMemConfig->GtVoltageOffset, SaSetup.GtVoltageOffset);
      }
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RealtimeMemoryTiming, OcPreMemConfig->RealtimeMemoryTiming, SaSetup.RealtimeMemoryTiming);
    } else {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.OcSupport,            OcPreMemConfig->OcSupport,            0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtMaxOcRatio,         OcPreMemConfig->GtMaxOcRatio,         0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageMode,        OcPreMemConfig->GtVoltageMode,        0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageOverride,    OcPreMemConfig->GtVoltageOverride,    0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtExtraTurboVoltage,  OcPreMemConfig->GtExtraTurboVoltage,  0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.GtVoltageOffset,      OcPreMemConfig->GtVoltageOffset,      0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaVoltageOffset,      OcPreMemConfig->SaVoltageOffset,      0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.RealtimeMemoryTiming, OcPreMemConfig->RealtimeMemoryTiming, 0);
    }

    ///
    /// Build the GUID'd HOB for DXE
    ///
    BuildGuidDataHob (
      &gEfiMemoryTypeInformationGuid,
      MemoryData,
      DataSize
      );
  }

  return EFI_SUCCESS;
}
