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

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/

#include <Ppi/SiPolicy.h>
#include <Library/DebugLib.h>
#include <FspEas.h>
#include <Library/PeiSaPolicyLib.h>
#include <Library/FspCommonLib.h>
#include <Library/DebugLib.h>
#include <FspsUpd.h>
#include <TcssInfo.h>
#include <VmdPeiConfig.h>
#include <CpuPcieConfigGen3.h>
#include <CpuPcieConfig.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/CpuPcieRpLib.h>
#include <Library/GraphicsInfoFruLib.h>
#include <PciePeiConfig.h>
#include <Library/CpuPlatformLib.h>

/**
  Update Fusa policies.

  @param[in out] SiPolicy  Pointer to SI_POLICY_PPI
  @param[in] FspsUpd   Pointer to FSPS_UPD
**/
STATIC
VOID
FspUpdateFusaPolicy (
  IN OUT SI_POLICY_PPI  *SiPolicy,
  IN FSPS_UPD       *FspsUpd
  )
{
#if FixedPcdGet8(PcdEmbeddedEnable) == 0x1
  FUSA_CONFIG       *FusaConfig;
  EFI_STATUS        Status;

  Status = GetConfigBlock ((VOID *) SiPolicy, &gFusaConfigGuid, (VOID *) &FusaConfig);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return;
  }

  FusaConfig->DisplayFusaConfigEnable = FspsUpd->FspsConfig.DisplayFusaConfigEnable;
  FusaConfig->GraphicFusaConfigEnable = FspsUpd->FspsConfig.GraphicFusaConfigEnable;
  FusaConfig->OpioFusaConfigEnable    = FspsUpd->FspsConfig.OpioFusaConfigEnable;
#endif
}

/**
  UpdatePeiSaPolicy performs SA PEI Policy initialization

  @param[in out] SiPolicyPpi       SI_POLICY PPI
  @param[in]     FspsUpd           The pointer of FspsUpd

  @retval EFI_SUCCESS              The policy is installed and initialized.
**/
EFI_STATUS
FspUpdatePeiSaPolicy(
IN OUT SI_POLICY_PPI       *SiPolicyPpi,
IN     FSPS_UPD            *FspsUpd
)
{
  EFI_STATUS                    Status;
  FSP_S_CONFIG                  *FspsConfig;
  HOST_BRIDGE_PEI_CONFIG        *HostBridgePeiConfig;
  GRAPHICS_PEI_CONFIG           *GtConfig;
  GNA_CONFIG                    *GnaConfig;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PCIE_PEI_CONFIG               *PciePeiConfig;
  UINT8                         Index;
  CPU_PCIE_CONFIG               *CpuPcieRpConfig;
  UINT8                         RpIndex;
  UINTN                         MaxPcieRootPorts;
#endif
  VMD_PEI_CONFIG                *VmdPeiConfig;
  BOOLEAN                       GraphicsGen9Enable;
  CPU_GENERATION                CpuGeneration;

  CpuGeneration = GetCpuGeneration();

  DEBUG((DEBUG_INFO | DEBUG_INIT, "FSP UpdatePeiSaPolicy\n"));

  // Use direct pointers below, to reduce debug build code size
  FspsConfig = &FspsUpd->FspsConfig;
  FspsConfig = &FspsUpd->FspsConfig;
  GraphicsGen9Enable = IsGraphicsGen9();


  HostBridgePeiConfig = NULL;
  Status = GetConfigBlock((VOID *)SiPolicyPpi, &gHostBridgePeiConfigGuid, (VOID *)&HostBridgePeiConfig);
  ASSERT_EFI_ERROR(Status);

  GtConfig = NULL;
  Status = GetConfigBlock((VOID *)SiPolicyPpi, &gGraphicsPeiConfigGuid, (VOID *)&GtConfig);
  ASSERT_EFI_ERROR(Status);

  GnaConfig = NULL;
  Status = GetConfigBlock((VOID *)SiPolicyPpi, &gGnaConfigGuid, (VOID *)&GnaConfig);
  ASSERT_EFI_ERROR(Status);

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PciePeiConfig = NULL;
  CpuPcieRpConfig = NULL;
  if (IsCpuPcieGen3 ()) {
    Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gSaPciePeiConfigGuid, (VOID *) &PciePeiConfig);
    ASSERT_EFI_ERROR (Status);
  } else {
    Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gCpuPcieRpConfigGuid, (VOID *) &CpuPcieRpConfig);
    ASSERT_EFI_ERROR (Status);
  }
#endif

  VmdPeiConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gVmdPeiConfigGuid, (VOID *) &VmdPeiConfig);
  // No ASSERT because a config block is not installed when PeiVmdPolicyLibNull is used

  if (HostBridgePeiConfig != NULL) {
    HostBridgePeiConfig->Device4Enable    = FspsConfig->Device4Enable;
    if (CpuGeneration == EnumCmlCpu) {
      HostBridgePeiConfig->ChapDeviceEnable = FspsConfig->ChapDeviceEnable;
    }
    HostBridgePeiConfig->SkipPamLock      = FspsConfig->SkipPamLock;
    HostBridgePeiConfig->EdramTestMode    = FspsConfig->EdramTestMode;
  }


  if (GtConfig != NULL) {
    GtConfig->GraphicsConfigPtr   = (VOID *) FspsConfig->GraphicsConfigPtr;
    GtConfig->LogoPtr             = (VOID *) FspsConfig->LogoPtr;
    GtConfig->LogoSize            = FspsConfig->LogoSize;
    GtConfig->PavpEnable          = FspsConfig->PavpEnable;
    GtConfig->CdClock             = FspsConfig->CdClock;
    GtConfig->PeiGraphicsPeimInit = FspsConfig->PeiGraphicsPeimInit;
    GtConfig->RenderStandby       = FspsConfig->RenderStandby;
    GtConfig->PmSupport           = FspsConfig->PmSupport;
    GtConfig->CdynmaxClampEnable  = FspsConfig->CdynmaxClampEnable;
    GtConfig->GtFreqMax           = FspsConfig->GtFreqMax;
    GtConfig->DisableTurboGt      = FspsConfig->DisableTurboGt;
    GtConfig->SkipCdClockInit     = FspsConfig->SkipCdClockInit;
    GtConfig->RC1pFreqEnable    = FspsConfig->RC1pFreqEnable;
    if (GraphicsGen9Enable) {
      GtConfig->ProgramGtChickenBits = FspsConfig->ProgramGtChickenBits;
    }
    GtConfig->LogoPixelHeight     = FspsConfig->LogoPixelHeight;
    GtConfig->LogoPixelWidth      = FspsConfig->LogoPixelWidth;
    GtConfig->BltBufferAddress    = (VOID*) FspsConfig->BltBufferAddress;
    DEBUG ((DEBUG_INFO | DEBUG_INIT, "GtConfig->GraphicsConfigPtr from FSP UpdatePeiSaPolicy: 0x%x\n", GtConfig->GraphicsConfigPtr));
    DEBUG ((DEBUG_INFO | DEBUG_INIT, "GtConfig->LogoPtr: 0x%x \n", GtConfig->LogoPtr ));
    DEBUG ((DEBUG_INFO | DEBUG_INIT, "GtConfig->LogoSize: 0x%x \n", GtConfig->LogoSize));
    DEBUG ((DEBUG_INFO | DEBUG_INIT, "GtConfig->LogoPixelHeight: 0x%x \n", GtConfig->LogoPixelHeight ));
    DEBUG ((DEBUG_INFO | DEBUG_INIT, "GtConfig->LogoPixelWidth: 0x%x \n", GtConfig->LogoPixelWidth));


  }

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (IsCpuPcieGen3 ()) {
    if (PciePeiConfig != NULL) {
      PciePeiConfig->DmiAspm    = FspsUpd->FspsConfig.DmiAspm;
      PciePeiConfig->DmiExtSync = FspsUpd->FspsConfig.DmiExtSync;
      PciePeiConfig->DmiIot     = FspsUpd->FspsConfig.DmiIot;
      for (Index = 0; Index < SA_PEG_MAX_FUN_GEN3; Index++) {
        PciePeiConfig->PegDeEmphasis[Index]          = FspsUpd->FspsConfig.PegDeEmphasis[Index];
        PciePeiConfig->PegSlotPowerLimitValue[Index] = FspsUpd->FspsConfig.PegSlotPowerLimitValue[Index];
        PciePeiConfig->PegSlotPowerLimitScale[Index] = FspsUpd->FspsConfig.PegSlotPowerLimitScale[Index];
        PciePeiConfig->PegPhysicalSlotNumber[Index]  = FspsUpd->FspsConfig.PegPhysicalSlotNumber[Index];
        PciePeiConfig->PegMaxPayload[Index]          = FspsUpd->FspsConfig.PegMaxPayload[Index];
      }

    }
  } else {
    //
    // Update PCIE RP RootPort policies
    //
    if (CpuPcieRpConfig != NULL) {
      MaxPcieRootPorts = GetMaxCpuPciePortNum ();
      for (RpIndex = 0; RpIndex < MaxPcieRootPorts; RpIndex++) {
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.HotPlug = FspsConfig->CpuPcieRpHotPlug[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PmSci = FspsConfig->CpuPcieRpPmSci[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.TransmitterHalfSwing = FspsConfig->CpuPcieRpTransmitterHalfSwing[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.AdvancedErrorReporting = FspsConfig->CpuPcieRpAdvancedErrorReporting[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.UnsupportedRequestReport = FspsConfig->CpuPcieRpUnsupportedRequestReport[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.FatalErrorReport = FspsConfig->CpuPcieRpFatalErrorReport[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.NoFatalErrorReport = FspsConfig->CpuPcieRpNoFatalErrorReport[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.CorrectableErrorReport = FspsConfig->CpuPcieRpCorrectableErrorReport[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.SystemErrorOnFatalError = FspsConfig->CpuPcieRpSystemErrorOnFatalError[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.SystemErrorOnNonFatalError = FspsConfig->CpuPcieRpSystemErrorOnNonFatalError[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.SystemErrorOnCorrectableError = FspsConfig->CpuPcieRpSystemErrorOnCorrectableError[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.MaxPayload = FspsConfig->CpuPcieRpMaxPayload[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.DpcEnabled = FspsConfig->CpuPcieRpDpcEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].VcEnabled = FspsConfig->CpuPcieRpVcEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].MultiVcEnabled = FspsConfig->CpuPcieRpMultiVcEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PeerToPeer = FspsConfig->CpuPcieRpPeerToPeerMode[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].FomsCp = FspsConfig->CpuPcieFomsCp[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.RpDpcExtensionsEnabled = FspsConfig->CpuPcieRpDpcExtensionsEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PtmEnabled = FspsConfig->CpuPcieRpPtmEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.Gen3EqPh3Method = FspsConfig->CpuPcieRpGen3EqPh3Method[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PhysicalSlotNumber = FspsConfig->CpuPcieRpPhysicalSlotNumber[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.SlotImplemented = FspsConfig->CpuPcieRpSlotImplemented[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.Aspm = FspsConfig->CpuPcieRpAspm[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.L1Substates = FspsConfig->CpuPcieRpL1Substates[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.LtrEnable = FspsConfig->CpuPcieRpLtrEnable[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.LtrConfigLock = FspsConfig->CpuPcieRpLtrConfigLock[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.AcsEnabled = FspsConfig->CpuPcieRpAcsEnabled[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.DetectTimeoutMs = FspsConfig->CpuPcieRpDetectTimeoutMs[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.EnableCpm = FspsConfig->CpuPcieRpEnableCpm[RpIndex];

        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.LtrMaxSnoopLatency = FspsConfig->CpuPcieRpLtrMaxSnoopLatency[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.LtrMaxNoSnoopLatency = FspsConfig->CpuPcieRpLtrMaxNoSnoopLatency[RpIndex];

        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.SnoopLatencyOverrideMode = FspsConfig->CpuPcieRpSnoopLatencyOverrideMode[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.SnoopLatencyOverrideMultiplier = FspsConfig->CpuPcieRpSnoopLatencyOverrideMultiplier[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.SnoopLatencyOverrideValue = FspsConfig->CpuPcieRpSnoopLatencyOverrideValue[RpIndex];

        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.NonSnoopLatencyOverrideMode = FspsConfig->CpuPcieRpNonSnoopLatencyOverrideMode[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.NonSnoopLatencyOverrideMultiplier = FspsConfig->CpuPcieRpNonSnoopLatencyOverrideMultiplier[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].PcieRpCommonConfig.PcieRpLtrConfig.NonSnoopLatencyOverrideValue = FspsConfig->PcieRpNonSnoopLatencyOverrideValue[RpIndex];

        CpuPcieRpConfig->RootPort[RpIndex].Gen3Uptp = FspsConfig->CpuPcieRpGen3Uptp[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].Gen3Dptp = FspsConfig->CpuPcieRpGen3Dptp[RpIndex];

        CpuPcieRpConfig->RootPort[RpIndex].Gen4Uptp = FspsConfig->CpuPcieRpGen4Uptp[RpIndex];
        CpuPcieRpConfig->RootPort[RpIndex].Gen4Dptp = FspsConfig->CpuPcieRpGen4Dptp[RpIndex];
        //
        // Update PCIE RP EqPh3LaneParam policies
        //
        CpuPcieRpConfig->EqPh3LaneParam[RpIndex].Cm = FspsConfig->CpuPcieEqPh3LaneParamCm[RpIndex];
        CpuPcieRpConfig->EqPh3LaneParam[RpIndex].Cp = FspsConfig->CpuPcieEqPh3LaneParamCp[RpIndex];
      }

      //
      // Update PCIE RP policies
      //
      CpuPcieRpConfig->Serl = FspsConfig->CpuPcieSerl;
      CpuPcieRpConfig->FiaProgramming = FspsConfig->CpuPcieFiaProgramming;
      CpuPcieRpConfig->ClockGating = FspsConfig->CpuPcieClockGating;
      CpuPcieRpConfig->PowerGating = FspsConfig->CpuPciePowerGating;
      CpuPcieRpConfig->PcieCommonConfig.ComplianceTestMode = FspsConfig->CpuPcieComplianceTestMode;
      CpuPcieRpConfig->PcieCommonConfig.RpFunctionSwap = FspsConfig->CpuPcieRpFunctionSwap;
      CpuPcieRpConfig->PcieDeviceOverrideTablePtr = FspsConfig->CpuPcieDeviceOverrideTablePtr;
      CpuPcieRpConfig->SlotSelection = FspsConfig->CpuPcieSlotSelection;
    }
  }

#endif
  if (GnaConfig != NULL) {
    GnaConfig->GnaEnable = FspsConfig->GnaEnable;
  }

  //
  // VMD configuration
  //
  if (VmdPeiConfig != NULL) {
    VmdPeiConfig->VmdEnable       = FspsConfig->VmdEnable;
    VmdPeiConfig->VmdPortAEnable  = FspsConfig->VmdPortA;
    VmdPeiConfig->VmdPortBEnable  = FspsConfig->VmdPortB;
    VmdPeiConfig->VmdPortCEnable  = FspsConfig->VmdPortC;
    VmdPeiConfig->VmdPortDEnable  = FspsConfig->VmdPortD;
    VmdPeiConfig->VmdCfgBarSize   = FspsConfig->VmdCfgBarSize;
    VmdPeiConfig->VmdCfgBarAttr   = FspsConfig->VmdCfgBarAttr;
    VmdPeiConfig->VmdMemBarSize1  = FspsConfig->VmdMemBarSize1;
    VmdPeiConfig->VmdMemBar1Attr  = FspsConfig->VmdMemBar1Attr;
    VmdPeiConfig->VmdMemBarSize2  = FspsConfig->VmdMemBarSize2;
    VmdPeiConfig->VmdMemBar2Attr  = FspsConfig->VmdMemBar2Attr;
  }

//
  // Fusa configuration
  //
  FspUpdateFusaPolicy (SiPolicyPpi, FspsUpd);
  return EFI_SUCCESS;
}
