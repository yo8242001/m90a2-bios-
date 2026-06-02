/** @file
  Do Platform Stage System Agent initialization.

 @copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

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

#include <FspEas.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiSaPolicyLib.h>
#include <Library/FspCommonLib.h>
#include <Library/DebugLib.h>
#include <Library/CpuPlatformLib.h>
#include <FspmUpd.h>
#include <Library/PreSiliconEnvDetectLib.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/VtdInfoLib.h>
#include <HostBridgeConfig.h>
#include <CpuDmiPreMemConfig.h>
#include <CpuPcieHob.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/CpuPcieRpLib.h>

/**
  UpdatePeiSaPolicy performs SA PEI Policy initialization in pre-memory

  @param[in, out] SiPreMemPolicyPpi       SI_PREMEM_POLICY_PPI
  @param[in]      FspmUpd                 The pointer of FspmUpd

  @retval EFI_SUCCESS              The policy is installed and initialized.
**/
EFI_STATUS
FspUpdatePeiSaPolicyPreMem (
  IN OUT SI_PREMEM_POLICY_PPI       *SiPreMemPolicyPpi,
  IN     FSPM_UPD                   *FspmUpd
  )
{
  EFI_STATUS                    Status;
  SA_MISC_PEI_PREMEM_CONFIG     *MiscPeiPreMemConfig;
  MEMORY_CONFIG_NO_CRC          *MemConfigNoCrc;
  GRAPHICS_PEI_PREMEM_CONFIG    *GtPreMemConfig;
  VTD_CONFIG                    *Vtd;
  MEMORY_CONFIGURATION          *MemConfig;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PCIE_PEI_PREMEM_CONFIG        *PciePeiPreMemConfig;
  PCIE_PEI_PREMEM_CONFIG_GEN3   *PciePeiPreMemGen3Config;
  CPU_PCIE_RP_PREMEM_CONFIG     *CpuPcieRpPreMemConfig;
#endif
#if FixedPcdGetBool(PcdHgEnable) == 1
  HYBRID_GRAPHICS_CONFIG        *HgGpioData;
#endif
  OVERCLOCKING_PREMEM_CONFIG    *OcPreMemConfig;
  CPU_TRACE_HUB_PREMEM_CONFIG   *CpuTraceHubPreMemConfig;
  FSPM_UPD                      *FspmUpdDataPtr;
  UINT8                         Index;
  CPU_DMI_PREMEM_CONFIG         *CpuDmiPreMemConfig;
  HOST_BRIDGE_PREMEM_CONFIG     *HostBridgePreMemConfig;
  CPU_GENERATION                CpuGeneration;

  DEBUG ((DEBUG_INFO | DEBUG_INIT, "FSP UpdatePeiSaPolicyPreMem\n"));

  FspmUpdDataPtr = (FSPM_UPD *) GetFspMemoryInitUpdDataPointer ();
  CpuGeneration  = GetCpuGeneration();

  HostBridgePreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gHostBridgePeiPreMemConfigGuid, (VOID *) &HostBridgePreMemConfig);
  ASSERT_EFI_ERROR (Status);

  MiscPeiPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gSaMiscPeiPreMemConfigGuid, (VOID *) &MiscPeiPreMemConfig);
  ASSERT_EFI_ERROR (Status);

  GtPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gGraphicsPeiPreMemConfigGuid, (VOID *) &GtPreMemConfig);
  ASSERT_EFI_ERROR (Status);

  MemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gMemoryConfigGuid, (VOID *) &MemConfig);
  ASSERT_EFI_ERROR (Status);

  Vtd = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gVtdConfigGuid, (VOID *)&Vtd);
  ASSERT_EFI_ERROR (Status);

  MemConfigNoCrc = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gMemoryConfigNoCrcGuid, (VOID *) &MemConfigNoCrc);
  ASSERT_EFI_ERROR (Status);

  CpuDmiPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuDmiPreMemConfigGuid, (VOID *)&CpuDmiPreMemConfig);
  ASSERT_EFI_ERROR (Status);

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  PciePeiPreMemGen3Config = NULL;
  PciePeiPreMemConfig = NULL;
  CpuPcieRpPreMemConfig = NULL;
  if (IsCpuPcieGen3 ()) {
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gSaPciePeiPreMemConfigGuid, (VOID *) &PciePeiPreMemGen3Config);
    ASSERT_EFI_ERROR (Status);
  } else {
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuPciePeiPreMemConfigGuid, (VOID *) &PciePeiPreMemConfig);
    ASSERT_EFI_ERROR (Status);

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuPcieRpPrememConfigGuid, (VOID *) &CpuPcieRpPreMemConfig);
    ASSERT_EFI_ERROR (Status);
  }
#endif
#if FixedPcdGetBool(PcdHgEnable) == 1
  HgGpioData = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gHybridGraphicsConfigGuid, (VOID *) &HgGpioData);
  ASSERT_EFI_ERROR (Status);
#endif
  CpuTraceHubPreMemConfig = NULL;
  if (CpuGeneration != EnumCmlCpu) {
    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuTraceHubPreMemConfigGuid, (VOID *) &CpuTraceHubPreMemConfig);
    ASSERT_EFI_ERROR (Status);
  }

  OcPreMemConfig = NULL;
  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gOverclockingPreMemConfigGuid, (VOID *) &OcPreMemConfig);
  ASSERT_EFI_ERROR(Status);


  // Update ConfigBlock: MemConfigNoCrc
  //

  //
  // Update SpdData only if SpdAddressTable is zero for each DIMM slot
  //
  if (((VOID *)FspmUpd->FspmConfig.MemorySpdPtr00 != NULL) && (FspmUpd->FspmConfig.SpdAddressTable[0] == 0)) {
    CopyMem ((VOID *) MemConfigNoCrc->SpdData->SpdData[0][0], (VOID *)FspmUpd->FspmConfig.MemorySpdPtr00, FspmUpd->FspmConfig.MemorySpdDataLen);
  } else {
    ZeroMem ((VOID *)MemConfigNoCrc->SpdData->SpdData[0][0], sizeof(MEM_CFG_MAX_SPD_SIZE));
  }

  if (((VOID *)FspmUpd->FspmConfig.MemorySpdPtr01 != NULL) && (FspmUpd->FspmConfig.SpdAddressTable[1] == 0)) {
    CopyMem ((VOID *) MemConfigNoCrc->SpdData->SpdData[0][1], (VOID*)FspmUpd->FspmConfig.MemorySpdPtr01, FspmUpd->FspmConfig.MemorySpdDataLen);
  } else {
    ZeroMem ((VOID *)MemConfigNoCrc->SpdData->SpdData[0][1], sizeof(MEM_CFG_MAX_SPD_SIZE));
  }

  if (((VOID *)FspmUpd->FspmConfig.MemorySpdPtr10 != NULL) && (FspmUpd->FspmConfig.SpdAddressTable[2] == 0)) {
    CopyMem ((VOID *) MemConfigNoCrc->SpdData->SpdData[1][0], (VOID*)FspmUpd->FspmConfig.MemorySpdPtr10, FspmUpd->FspmConfig.MemorySpdDataLen);
  } else {
    ZeroMem ((VOID *)MemConfigNoCrc->SpdData->SpdData[1][0], sizeof(MEM_CFG_MAX_SPD_SIZE));
  }

  if (((VOID *)FspmUpd->FspmConfig.MemorySpdPtr11 != NULL) && (FspmUpd->FspmConfig.SpdAddressTable[3] == 0)) {
    CopyMem ((VOID *) MemConfigNoCrc->SpdData->SpdData[1][1], (VOID*)FspmUpd->FspmConfig.MemorySpdPtr11, FspmUpd->FspmConfig.MemorySpdDataLen);
  } else {
    ZeroMem ((VOID *) MemConfigNoCrc->SpdData->SpdData[1][1], sizeof(MEM_CFG_MAX_SPD_SIZE));
  }

  if (FspmUpd->FspmConfig.DqByteMapCh0 != NULL) {
    CopyMem ((VOID *) MemConfigNoCrc->DqByteMap->DqByteMap[0], &FspmUpd->FspmConfig.DqByteMapCh0[0], 12);
  }

  if (FspmUpd->FspmConfig.DqByteMapCh1 != NULL) {
    CopyMem ((VOID *) MemConfigNoCrc->DqByteMap->DqByteMap[1] , &FspmUpd->FspmConfig.DqByteMapCh1[0], 12);
  }

  if (FspmUpd->FspmConfig.DqsMapCpu2DramCh0 != NULL) {
    CopyMem ((VOID *) MemConfigNoCrc->DqsMap->DqsMapCpu2Dram[0], &FspmUpd->FspmConfig.DqsMapCpu2DramCh0[0], 8);
  }

  if (FspmUpd->FspmConfig.DqsMapCpu2DramCh1 != NULL) {
    CopyMem ((VOID *) MemConfigNoCrc->DqsMap->DqsMapCpu2Dram[1], &FspmUpd->FspmConfig.DqsMapCpu2DramCh1[0], 8);
  }

  if (FspmUpd->FspmConfig.RcompResistor != NULL) {
    CopyMem ((VOID *) &(MemConfigNoCrc->RcompData->RcompResistor[0]), (VOID *) &FspmUpd->FspmConfig.RcompResistor[0], 6);
  }

  if (FspmUpd->FspmConfig.RcompTarget != NULL) {
    CopyMem ((VOID *) &(MemConfigNoCrc->RcompData->RcompTarget[0]), (VOID *) &FspmUpd->FspmConfig.RcompTarget[0], 10);
  }

  MemConfigNoCrc->PlatformMemorySize = FspmUpd->FspmConfig.PlatformMemorySize;
  MemConfigNoCrc->SerialDebugLevel   = FspmUpd->FspmConfig.SerialDebugMrcLevel;
  MemConfigNoCrc->CleanMemory        = FspmUpd->FspmConfig.CleanMemory;
  MemConfigNoCrc->MemTestOnWarmBoot  = FspmUpd->FspmConfig.MemTestOnWarmBoot;

  //
  // Update ConfigBlock: MemConfig
  //
  MemConfig->DqPinsInterleaved      = FspmUpd->FspmConfig.DqPinsInterleaved;
  MemConfig->MrcFastBoot            = FspmUpd->FspmConfig.MrcFastBoot;
  MemConfig->SaGv                   = FspmUpd->FspmConfig.SaGv;
  DEBUG ((DEBUG_ERROR, "MemConfig->SaGv = %x\n", (UINT8) MemConfig->SaGv));

  MemConfig->DdrFreqLimit           = FspmUpd->FspmConfig.DdrFreqLimit;
  MemConfig->DisableDimmChannel[0]  = FspmUpd->FspmConfig.DisableDimmChannel0;
  MemConfig->DisableDimmChannel[1]  = FspmUpd->FspmConfig.DisableDimmChannel1;
  MemConfig->DdrSpeedControl        = FspmUpd->FspmConfig.DdrSpeedControl;
  MemConfig->SaGvLowGear2           = FspmUpd->FspmConfig.SaGvLowGear2;
  MemConfig->SaGvMidGear2           = FspmUpd->FspmConfig.SaGvMidGear2;
  MemConfig->SaGvHighGear2          = FspmUpd->FspmConfig.SaGvHighGear2;
  MemConfig->FreqSaGvLow            = FspmUpd->FspmConfig.FreqSaGvLow;
  MemConfig->FreqSaGvMid            = FspmUpd->FspmConfig.FreqSaGvMid;
  MemConfig->MrcTrainOnWarm         = FspmUpd->FspmConfig.MrcTrainOnWarm;
  MemConfig->SmramMask              = FspmUpd->FspmConfig.SmramMask;
  MemConfig->EnableCltm             = FspmUpd->FspmConfig.EnableCltm;
  MemConfig->EnableOltm             = FspmUpd->FspmConfig.EnableOltm;
  MemConfig->MrcSafeConfig          = FspmUpd->FspmConfig.MrcSafeConfig;
  MemConfig->Lp4DqsOscEn            = FspmUpd->FspmConfig.LpDdrDqDqsReTraining;
  MemConfig->TrainTrace             = FspmUpd->FspmConfig.TrainTrace;
  MemConfig->RmtPerTask             = FspmUpd->FspmConfig.RmtPerTask;
  MemConfig->ScramblerSupport       = FspmUpd->FspmConfig.ScramblerSupport;
  MemConfig->SafeMode               = FspmUpd->FspmConfig.SafeMode;
  MemConfig->Ddr4OneDpc             = FspmUpd->FspmConfig.Ddr4OneDpc;
  MemConfig->LowSupplyEnData        = FspmUpd->FspmConfig.LowSupplyEnData;
  MemConfig->LowSupplyEnCcc         = FspmUpd->FspmConfig.LowSupplyEnCcc;
  //
  // Enabling Probeless Trace will need to enable IED together
  //
  MemConfig->ProbelessTrace = FspmUpd->FspmConfig.ProbelessTrace;

  if (MiscPeiPreMemConfig != NULL) {
    MiscPeiPreMemConfig->UserBd = FspmUpd->FspmConfig.UserBd;
  }

  MemConfig->SpdProfileSelected      = FspmUpd->FspmConfig.SpdProfileSelected;
  MemConfig->RealtimeMemoryOC        = FspmUpd->FspmConfig.RealtimeMemoryOC;
  MemConfig->VddVoltage              = FspmUpd->FspmConfig.VddVoltage;
  MemConfig->RefClk                  = FspmUpd->FspmConfig.RefClk;
  MemConfig->Ratio                   = FspmUpd->FspmConfig.Ratio;
  MemConfig->tCL                     = FspmUpd->FspmConfig.tCL;
  MemConfig->tCWL                    = FspmUpd->FspmConfig.tCWL;
  MemConfig->tFAW                    = FspmUpd->FspmConfig.tFAW;
  MemConfig->tRAS                    = FspmUpd->FspmConfig.tRAS;
  MemConfig->tRCDtRP                 = FspmUpd->FspmConfig.tRCDtRP;
  MemConfig->tREFI                   = FspmUpd->FspmConfig.tREFI;
  MemConfig->tRFC                    = FspmUpd->FspmConfig.tRFC;
  MemConfig->tRRD                    = FspmUpd->FspmConfig.tRRD;
  MemConfig->tRTP                    = FspmUpd->FspmConfig.tRTP;
  MemConfig->tWR                     = FspmUpd->FspmConfig.tWR;
  MemConfig->tWTR                    = FspmUpd->FspmConfig.tWTR;
  MemConfig->NModeSupport            = FspmUpd->FspmConfig.NModeSupport;
  if (IsSimicsEnvironment()) {
    MemConfig->SimicsFlag = 1;
  } else {
    MemConfig->SimicsFlag = 0;
  }
  MemConfig->HobBufferSize           = FspmUpd->FspmConfig.HobBufferSize;

  MemConfig->ECT                     = FspmUpd->FspmConfig.ECT;
  MemConfig->SOT                     = FspmUpd->FspmConfig.SOT;
  MemConfig->ERDMPRTC2D              = FspmUpd->FspmConfig.ERDMPRTC2D;
  MemConfig->RDMPRT                  = FspmUpd->FspmConfig.RDMPRT;
  MemConfig->RCVET                   = FspmUpd->FspmConfig.RCVET;
  MemConfig->JWRL                    = FspmUpd->FspmConfig.JWRL;
  MemConfig->EWRTC2D                 = FspmUpd->FspmConfig.EWRTC2D;
  MemConfig->ERDTC2D                 = FspmUpd->FspmConfig.ERDTC2D;
  MemConfig->WRTC1D                  = FspmUpd->FspmConfig.WRTC1D;
  MemConfig->WRVC1D                  = FspmUpd->FspmConfig.WRVC1D;
  MemConfig->RDTC1D                  = FspmUpd->FspmConfig.RDTC1D;
  MemConfig->DIMMODTT                = FspmUpd->FspmConfig.DIMMODTT;
  MemConfig->DIMMRONT                = FspmUpd->FspmConfig.DIMMRONT;
  MemConfig->WRSRT                   = FspmUpd->FspmConfig.WRSRT;
  MemConfig->RDODTT                  = FspmUpd->FspmConfig.RDODTT;
  MemConfig->RDEQT                   = FspmUpd->FspmConfig.RDEQT;
  MemConfig->RDAPT                   = FspmUpd->FspmConfig.RDAPT;
  MemConfig->WRTC2D                  = FspmUpd->FspmConfig.WRTC2D;
  MemConfig->RDTC2D                  = FspmUpd->FspmConfig.RDTC2D;
  MemConfig->WRVC2D                  = FspmUpd->FspmConfig.WRVC2D;
  MemConfig->RDVC2D                  = FspmUpd->FspmConfig.RDVC2D;
  MemConfig->CMDVC                   = FspmUpd->FspmConfig.CMDVC;
  MemConfig->LCT                     = FspmUpd->FspmConfig.LCT;
  MemConfig->RTL                     = FspmUpd->FspmConfig.RTL;
  MemConfig->TAT                     = FspmUpd->FspmConfig.TAT;
  MemConfig->RCVENC1D                = FspmUpd->FspmConfig.RCVENC1D;
  MemConfig->RMT                     = FspmUpd->FspmConfig.RMT;
  MemConfig->RMTBIT                  = FspmUpd->FspmConfig.RMTBIT;
  MemConfig->MarginLimitCheck        = FspmUpd->FspmConfig.MarginLimitCheck;
  MemConfig->MarginLimitL2           = FspmUpd->FspmConfig.MarginLimitL2;
  MemConfig->MEMTST                  = FspmUpd->FspmConfig.MEMTST;
  MemConfig->ALIASCHK                = FspmUpd->FspmConfig.ALIASCHK;
  MemConfig->RMC                     = FspmUpd->FspmConfig.RMC;
  MemConfig->WRDSUDT                 = FspmUpd->FspmConfig.WRDSUDT;
  MemConfig->EccSupport              = FspmUpd->FspmConfig.EccSupport;
  MemConfig->RemapEnable             = FspmUpd->FspmConfig.RemapEnable;
  MemConfig->ScramblerSupport        = FspmUpd->FspmConfig.ScramblerSupport;
  MemConfig->MrcFastBoot             = FspmUpd->FspmConfig.MrcFastBoot;
  MemConfig->RankInterleave          = FspmUpd->FspmConfig.RankInterleave;
  MemConfig->EnhancedInterleave      = FspmUpd->FspmConfig.EnhancedInterleave;
  MemConfig->MemoryTrace             = FspmUpd->FspmConfig.MemoryTrace;
  MemConfig->ChHashEnable            = FspmUpd->FspmConfig.ChHashEnable;
  MemConfig->EnablePwrDn             = FspmUpd->FspmConfig.EnablePwrDn;
  MemConfig->EnablePwrDnLpddr        = FspmUpd->FspmConfig.EnablePwrDnLpddr;
  MemConfig->SrefCfgEna              = FspmUpd->FspmConfig.SrefCfgEna;
  MemConfig->ThrtCkeMinDefeatLpddr   = FspmUpd->FspmConfig.ThrtCkeMinDefeatLpddr;
  MemConfig->ThrtCkeMinDefeat        = FspmUpd->FspmConfig.ThrtCkeMinDefeat;
  MemConfig->ExitOnFailure           = FspmUpd->FspmConfig.ExitOnFailure;
  MemConfig->Ddr4DdpSharedClock      = FspmUpd->FspmConfig.Ddr4DdpSharedClock;
  MemConfig->SharedZqPin             = FspmUpd->FspmConfig.Ddr4DdpSharedZq;
  MemConfig->BClkFrequency           = FspmUpd->FspmConfig.BClkFrequency;
  MemConfig->ChHashInterleaveBit     = FspmUpd->FspmConfig.ChHashInterleaveBit;
  MemConfig->ChHashMask              = FspmUpd->FspmConfig.ChHashMask;
  MemConfig->ExtendedBankHashing     = FspmUpd->FspmConfig.ExtendedBankHashing;
  MemConfig->Idd3n                   = FspmUpd->FspmConfig.Idd3n;
  MemConfig->Idd3p                   = FspmUpd->FspmConfig.Idd3p;
  MemConfig->DCC                     = FspmUpd->FspmConfig.DCC;
  MemConfig->RDVC1D                  = FspmUpd->FspmConfig.RDVC1D;
  MemConfig->TXTCO                   = FspmUpd->FspmConfig.TXTCO;
  MemConfig->CLKTCO                  = FspmUpd->FspmConfig.CLKTCO;
  MemConfig->DIMMODTCA               = FspmUpd->FspmConfig.DIMMODTCA;
  MemConfig->TXTCODQS                = FspmUpd->FspmConfig.TXTCODQS;
  MemConfig->DQDFE                   = FspmUpd->FspmConfig.DQDFE;
  MemConfig->SOTC                    = FspmUpd->FspmConfig.SOTC;
  MemConfig->CMDSR                   = FspmUpd->FspmConfig.CMDSR;
  MemConfig->CMDDSEQ                 = FspmUpd->FspmConfig.CMDDSEQ;
  MemConfig->CMDNORM                 = FspmUpd->FspmConfig.CMDNORM;
  MemConfig->EWRDSEQ                 = FspmUpd->FspmConfig.EWRDSEQ;
  MemConfig->DdrThermalSensor        = FspmUpd->FspmConfig.DdrThermalSensor;
  MemConfig->EnableExtts             = FspmUpd->FspmConfig.EnableExtts;
  MemConfig->UserPowerWeightsEn      = FspmUpd->FspmConfig.UserPowerWeightsEn;
  MemConfig->CkeRankMapping          = FspmUpd->FspmConfig.CkeRankMapping;
  MemConfig->EnergyScaleFact         = FspmUpd->FspmConfig.EnergyScaleFact;
  MemConfig->RaplPwrFlCh1            = FspmUpd->FspmConfig.RaplPwrFlCh1;
  MemConfig->RaplPwrFlCh0            = FspmUpd->FspmConfig.RaplPwrFlCh0;
  MemConfig->RaplLim2Lock            = FspmUpd->FspmConfig.RaplLim2Lock;
  MemConfig->RaplLim2Ena             = FspmUpd->FspmConfig.RaplLim2Ena;
  MemConfig->RaplLim1Ena             = FspmUpd->FspmConfig.RaplLim1Ena;
  MemConfig->RaplLim2WindX           = FspmUpd->FspmConfig.RaplLim2WindX;
  MemConfig->RaplLim2WindY           = FspmUpd->FspmConfig.RaplLim2WindY;
  MemConfig->RaplLim1WindX           = FspmUpd->FspmConfig.RaplLim1WindX;
  MemConfig->RaplLim1WindY           = FspmUpd->FspmConfig.RaplLim1WindY;
  MemConfig->RaplLim2Pwr             = FspmUpd->FspmConfig.RaplLim2Pwr;
  MemConfig->RaplLim1Pwr             = FspmUpd->FspmConfig.RaplLim1Pwr;
  MemConfig->WarmThresholdCh0Dimm0   = FspmUpd->FspmConfig.WarmThresholdCh0Dimm0;
  MemConfig->WarmThresholdCh0Dimm1   = FspmUpd->FspmConfig.WarmThresholdCh0Dimm1;
  MemConfig->WarmThresholdCh1Dimm0   = FspmUpd->FspmConfig.WarmThresholdCh1Dimm0;
  MemConfig->WarmThresholdCh1Dimm1   = FspmUpd->FspmConfig.WarmThresholdCh1Dimm1;
  MemConfig->HotThresholdCh0Dimm0    = FspmUpd->FspmConfig.HotThresholdCh0Dimm0;
  MemConfig->HotThresholdCh0Dimm1    = FspmUpd->FspmConfig.HotThresholdCh0Dimm1;
  MemConfig->HotThresholdCh1Dimm0    = FspmUpd->FspmConfig.HotThresholdCh1Dimm0;
  MemConfig->HotThresholdCh1Dimm1    = FspmUpd->FspmConfig.HotThresholdCh1Dimm1;
  MemConfig->WarmBudgetCh0Dimm0      = FspmUpd->FspmConfig.WarmBudgetCh0Dimm0;
  MemConfig->WarmBudgetCh0Dimm1      = FspmUpd->FspmConfig.WarmBudgetCh0Dimm1;
  MemConfig->WarmBudgetCh1Dimm0      = FspmUpd->FspmConfig.WarmBudgetCh1Dimm0;
  MemConfig->WarmBudgetCh1Dimm1      = FspmUpd->FspmConfig.WarmBudgetCh1Dimm1;
  MemConfig->HotBudgetCh0Dimm0       = FspmUpd->FspmConfig.HotBudgetCh0Dimm0;
  MemConfig->HotBudgetCh0Dimm1       = FspmUpd->FspmConfig.HotBudgetCh0Dimm1;
  MemConfig->HotBudgetCh1Dimm0       = FspmUpd->FspmConfig.HotBudgetCh1Dimm0;
  MemConfig->HotBudgetCh1Dimm1       = FspmUpd->FspmConfig.HotBudgetCh1Dimm1;
  MemConfig->IdleEnergyCh0Dimm0      = FspmUpd->FspmConfig.IdleEnergyCh0Dimm0;
  MemConfig->IdleEnergyCh0Dimm1      = FspmUpd->FspmConfig.IdleEnergyCh0Dimm1;
  MemConfig->IdleEnergyCh1Dimm0      = FspmUpd->FspmConfig.IdleEnergyCh1Dimm0;
  MemConfig->IdleEnergyCh1Dimm1      = FspmUpd->FspmConfig.IdleEnergyCh1Dimm1;
  MemConfig->PdEnergyCh0Dimm0        = FspmUpd->FspmConfig.PdEnergyCh0Dimm0;
  MemConfig->PdEnergyCh0Dimm1        = FspmUpd->FspmConfig.PdEnergyCh0Dimm1;
  MemConfig->PdEnergyCh1Dimm0        = FspmUpd->FspmConfig.PdEnergyCh1Dimm0;
  MemConfig->PdEnergyCh1Dimm1        = FspmUpd->FspmConfig.PdEnergyCh1Dimm1;
  MemConfig->ActEnergyCh0Dimm0       = FspmUpd->FspmConfig.ActEnergyCh0Dimm0;
  MemConfig->ActEnergyCh0Dimm1       = FspmUpd->FspmConfig.ActEnergyCh0Dimm1;
  MemConfig->ActEnergyCh1Dimm0       = FspmUpd->FspmConfig.ActEnergyCh1Dimm0;
  MemConfig->ActEnergyCh1Dimm1       = FspmUpd->FspmConfig.ActEnergyCh1Dimm1;
  MemConfig->RdEnergyCh0Dimm0        = FspmUpd->FspmConfig.RdEnergyCh0Dimm0;
  MemConfig->RdEnergyCh0Dimm1        = FspmUpd->FspmConfig.RdEnergyCh0Dimm1;
  MemConfig->RdEnergyCh1Dimm0        = FspmUpd->FspmConfig.RdEnergyCh1Dimm0;
  MemConfig->RdEnergyCh1Dimm1        = FspmUpd->FspmConfig.RdEnergyCh1Dimm1;
  MemConfig->WrEnergyCh0Dimm0        = FspmUpd->FspmConfig.WrEnergyCh0Dimm0;
  MemConfig->WrEnergyCh0Dimm1        = FspmUpd->FspmConfig.WrEnergyCh0Dimm1;
  MemConfig->WrEnergyCh1Dimm0        = FspmUpd->FspmConfig.WrEnergyCh1Dimm0;
  MemConfig->WrEnergyCh1Dimm1        = FspmUpd->FspmConfig.WrEnergyCh1Dimm1;
  MemConfig->IsvtIoPort              = FspmUpd->FspmConfig.IsvtIoPort;
  MemConfig->TsodTcritMax            = FspmUpd->FspmConfig.TsodTcritMax;
  MemConfig->TsodEventMode           = FspmUpd->FspmConfig.TsodEventMode;
  MemConfig->TsodEventPolarity       = FspmUpd->FspmConfig.TsodEventPolarity;
  MemConfig->TsodCriticalEventOnly   = FspmUpd->FspmConfig.TsodCriticalEventOnly;
  MemConfig->TsodEventOutputControl  = FspmUpd->FspmConfig.TsodEventOutputControl;
  MemConfig->TsodAlarmwindowLockBit  = FspmUpd->FspmConfig.TsodAlarmwindowLockBit;
  MemConfig->TsodCriticaltripLockBit = FspmUpd->FspmConfig.TsodCriticaltripLockBit;
  MemConfig->TsodShutdownMode        = FspmUpd->FspmConfig.TsodShutdownMode;
  MemConfig->TsodThigMax             = FspmUpd->FspmConfig.TsodThigMax;
  MemConfig->TsodManualEnable        = FspmUpd->FspmConfig.TsodManualEnable;
  MemConfig->ForceOltmOrRefresh2x    = FspmUpd->FspmConfig.ForceOltmOrRefresh2x;
  MemConfig->ThrtCkeMinTmr           = FspmUpd->FspmConfig.ThrtCkeMinTmr;
  MemConfig->EnCmdRate               = FspmUpd->FspmConfig.EnCmdRate;
  MemConfig->Refresh2X               = FspmUpd->FspmConfig.Refresh2X;
  MemConfig->EpgEnable               = FspmUpd->FspmConfig.EpgEnable;
  MemConfig->UserThresholdEnable     = FspmUpd->FspmConfig.UserThresholdEnable;
  MemConfig->UserBudgetEnable        = FspmUpd->FspmConfig.UserBudgetEnable;
  MemConfig->PowerDownMode           = FspmUpd->FspmConfig.PowerDownMode;
  MemConfig->PwdwnIdleCounter        = FspmUpd->FspmConfig.PwdwnIdleCounter;
  MemConfig->CmdRanksTerminated      = FspmUpd->FspmConfig.CmdRanksTerminated;

  MemConfig->CaVrefConfig     = FspmUpd->FspmConfig.CaVrefConfig;
  MemConfig->DllBwEn0         = FspmUpd->FspmConfig.DllBwEn0;
  MemConfig->DllBwEn1         = FspmUpd->FspmConfig.DllBwEn1;
  MemConfig->DllBwEn2         = FspmUpd->FspmConfig.DllBwEn2;
  MemConfig->DllBwEn3         = FspmUpd->FspmConfig.DllBwEn3;
  MemConfig->RhPrevention     = FspmUpd->FspmConfig.RhPrevention;
  MemConfig->RhSolution       = FspmUpd->FspmConfig.RhSolution;
  MemConfig->RhActProbability = FspmUpd->FspmConfig.RhActProbability;

  if (Vtd != NULL) {
    Vtd->X2ApicOptOut = FspmUpd->FspmConfig.X2ApicOptOut;
    Vtd->DmaControlGuarantee = FspmUpd->FspmConfig.DmaControlGuarantee;
    for (Index = 0; Index < VTD_ENGINE_NUMBER; Index++) {
      Vtd->BaseAddress[Index] = FspmUpd->FspmConfig.VtdBaseAddress[Index];
    }
    Vtd->VtdDisable    = FspmUpd->FspmConfig.VtdDisable;
    Vtd->VtdIgdEnable  = FspmUpd->FspmConfig.VtdIgdEnable;
    Vtd->VtdIopEnable  = FspmUpd->FspmConfig.VtdIopEnable;
    Vtd->PreBootDmaMask = FspmUpd->FspmConfig.PreBootDmaMask;
    Vtd->DmaBufferSize = FspmUpd->FspmConfig.DmaBufferSize;
  }

  //
  // Update ConfigBlock:GtPreMemConfig
  //
  if (GtPreMemConfig != NULL) {
    GtPreMemConfig->IgdDvmt50PreAlloc = FspmUpd->FspmConfig.IgdDvmt50PreAlloc;
    GtPreMemConfig->InternalGraphics  = FspmUpd->FspmConfig.InternalGfx;
    GtPreMemConfig->ApertureSize      = FspmUpd->FspmConfig.ApertureSize;
    GtPreMemConfig->PrimaryDisplay    = FspmUpd->FspmConfig.PrimaryDisplay;
    GtPreMemConfig->GttMmAdr          = FspmUpd->FspmConfig.GttMmAdr;
    GtPreMemConfig->GmAdr64           = FspmUpd->FspmConfig.GmAdr64;
    GtPreMemConfig->GttSize           = FspmUpd->FspmConfig.GttSize;
    GtPreMemConfig->PsmiRegionSize    = FspmUpd->FspmConfig.PsmiRegionSize;
    GtPreMemConfig->DismSize          = FspmUpd->FspmConfig.DismSize;
    GtPreMemConfig->DfdRestoreEnable  = FspmUpd->FspmConfig.DfdRestoreEnable;
    GtPreMemConfig->GtPsmiSupport     = FspmUpd->FspmConfig.GtPsmiSupport;
    GtPreMemConfig->PanelPowerEnable  = FspmUpd->FspmConfig.PanelPowerEnable;
    GtPreMemConfig->DeltaT12PowerCycleDelay = FspmUpd->FspmConfig.DeltaT12PowerCycleDelay;

    GtPreMemConfig->DdiConfiguration.DdiPortAConfig = FspmUpd->FspmConfig.DdiPortAConfig;
    GtPreMemConfig->DdiConfiguration.DdiPortBConfig = FspmUpd->FspmConfig.DdiPortBConfig;
    GtPreMemConfig->DdiConfiguration.DdiPortAHpd = FspmUpd->FspmConfig.DdiPortAHpd;
    GtPreMemConfig->DdiConfiguration.DdiPortBHpd = FspmUpd->FspmConfig.DdiPortBHpd;
    GtPreMemConfig->DdiConfiguration.DdiPortCHpd = FspmUpd->FspmConfig.DdiPortCHpd;
    GtPreMemConfig->DdiConfiguration.DdiPort1Hpd = FspmUpd->FspmConfig.DdiPort1Hpd;
    GtPreMemConfig->DdiConfiguration.DdiPort2Hpd = FspmUpd->FspmConfig.DdiPort2Hpd;
    GtPreMemConfig->DdiConfiguration.DdiPort3Hpd = FspmUpd->FspmConfig.DdiPort3Hpd;
    GtPreMemConfig->DdiConfiguration.DdiPort4Hpd = FspmUpd->FspmConfig.DdiPort4Hpd;
    GtPreMemConfig->DdiConfiguration.DdiPortADdc = FspmUpd->FspmConfig.DdiPortADdc;
    GtPreMemConfig->DdiConfiguration.DdiPortBDdc = FspmUpd->FspmConfig.DdiPortBDdc;
    GtPreMemConfig->DdiConfiguration.DdiPortCDdc = FspmUpd->FspmConfig.DdiPortCDdc;
    GtPreMemConfig->DdiConfiguration.DdiPort1Ddc = FspmUpd->FspmConfig.DdiPort1Ddc;
    GtPreMemConfig->DdiConfiguration.DdiPort2Ddc = FspmUpd->FspmConfig.DdiPort2Ddc;
    GtPreMemConfig->DdiConfiguration.DdiPort3Ddc = FspmUpd->FspmConfig.DdiPort3Ddc;
    GtPreMemConfig->DdiConfiguration.DdiPort4Ddc = FspmUpd->FspmConfig.DdiPort4Ddc;
  }

#if FixedPcdGetBool(PcdHgEnable) == 1
  if (HgGpioData != NULL) {
    HgGpioData->RootPortIndex                         = FspmUpd->FspmConfig.RootPortIndex;
    HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.ExpanderNo   = (UINT8) FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[0];
    HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.Active       = (UINT8) FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[1];
    HgGpioData->CpuPcie0Rtd3Gpio.HoldRst.GpioNo       = FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[4];
    HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.ExpanderNo = (UINT8) FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[8];
    HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.Active     = (UINT8) FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[9];
    HgGpioData->CpuPcie0Rtd3Gpio.PwrEnable.GpioNo     = FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[12];
    HgGpioData->CpuPcie0Rtd3Gpio.GpioSupport          = (UINT8) FspmUpd->FspmConfig.CpuPcie0Rtd3Gpio[20];
    HgGpioData->HgDelayAfterPwrEn                    = FspmUpd->FspmConfig.HgDelayAfterPwrEn;
    HgGpioData->HgDelayAfterHoldReset                = FspmUpd->FspmConfig.HgDelayAfterHoldReset;
    // Initialize the Hybrid Graphics Configuration
    //
    if (GtPreMemConfig != NULL) {
      if (GtPreMemConfig->PrimaryDisplay == 4) {
        ///
        /// In Hybrid Gfx mode PCIe needs to be always enabled and IGFX must be set as Primary Display.
        ///
        HgGpioData->HgMode = 2;
        HgGpioData->HgSubSystemId = 0x2112;
        GtPreMemConfig->PrimaryDisplay = 0;
      } else if (GtPreMemConfig->PrimaryDisplay == 0) {
        ///
        /// In IGFX only mode mode set Hybrid Gfx mode as Disabled
        ///
        HgGpioData->HgMode = 0;
        HgGpioData->HgSubSystemId = 0x2212;
      } else {
        ///
        /// In PEG/PCI/Auto mode set Hybrid Gfx mode as dGPU
        ///
        HgGpioData->HgMode = 3;
        HgGpioData->HgSubSystemId = 0x2212;
      }
    }
  }
#endif

  if (HostBridgePreMemConfig != NULL) {
    HostBridgePreMemConfig->MmioSizeAdjustment = FspmUpd->FspmConfig.MmioSizeAdjustment;
    HostBridgePreMemConfig->MmioSize = FspmUpd->FspmConfig.MmioSize;
    HostBridgePreMemConfig->EnableAbove4GBMmio = FspmUpd->FspmConfig.EnableAbove4GBMmio;
  }

  //
  // Update ConfigBlock: MiscPeiPreMemConfig
  //
  if (MiscPeiPreMemConfig != NULL) {
    ZeroMem((VOID *)MiscPeiPreMemConfig->SpdAddressTable, sizeof(MiscPeiPreMemConfig->SpdAddressTable));
    MiscPeiPreMemConfig->TsegSize = FspmUpd->FspmConfig.TsegSize;
    MiscPeiPreMemConfig->S3DataPtr = FspmUpdDataPtr->FspmArchUpd.NvsBufferPtr;
    MiscPeiPreMemConfig->TxtImplemented = 0; // Currently TXT is not ready for FSP Wrapper. MiscPeiPreMemConfig->TxtImplemented = FspmUpd->TxtImplemented;
    MiscPeiPreMemConfig->CridEnable = FspmUpd->FspmConfig.CridEnable;
    MiscPeiPreMemConfig->SkipExtGfxScan = FspmUpd->FspmConfig.SkipExtGfxScan;
    MiscPeiPreMemConfig->BdatEnable = FspmUpd->FspmConfig.BdatEnable;
    MiscPeiPreMemConfig->BdatTestType = FspmUpd->FspmConfig.BdatTestType;
    MiscPeiPreMemConfig->LockPTMregs = FspmUpd->FspmConfig.LockPTMregs;

    for (Index = 0; Index < MEM_CFG_MAX_SOCKETS; Index++) {
      if (FspmUpd->FspmConfig.SpdAddressTable[Index] != 0) {
        MiscPeiPreMemConfig->SpdAddressTable[Index] = FspmUpd->FspmConfig.SpdAddressTable[Index];
      }
    }

  }

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (IsCpuPcieGen3 ()) {
    if (PciePeiPreMemGen3Config != NULL) {
      PciePeiPreMemGen3Config->DmiGen3ProgramStaticEq = FspmUpd->FspmConfig.DmiGen3ProgramStaticEq;
      PciePeiPreMemGen3Config->Peg0Enable = FspmUpd->FspmConfig.Peg0Enable;
      PciePeiPreMemGen3Config->Peg1Enable = FspmUpd->FspmConfig.Peg1Enable;
      PciePeiPreMemGen3Config->Peg2Enable = FspmUpd->FspmConfig.Peg2Enable;
      PciePeiPreMemGen3Config->Peg3Enable = FspmUpd->FspmConfig.Peg3Enable;
      PciePeiPreMemGen3Config->Peg0MaxLinkSpeed = FspmUpd->FspmConfig.Peg0MaxLinkSpeed;
      PciePeiPreMemGen3Config->Peg1MaxLinkSpeed = FspmUpd->FspmConfig.Peg1MaxLinkSpeed;
      PciePeiPreMemGen3Config->Peg2MaxLinkSpeed = FspmUpd->FspmConfig.Peg2MaxLinkSpeed;
      PciePeiPreMemGen3Config->Peg3MaxLinkSpeed = FspmUpd->FspmConfig.Peg3MaxLinkSpeed;
      PciePeiPreMemGen3Config->Peg0MaxLinkWidth = FspmUpd->FspmConfig.Peg0MaxLinkWidth;
      PciePeiPreMemGen3Config->Peg1MaxLinkWidth = FspmUpd->FspmConfig.Peg1MaxLinkWidth;
      PciePeiPreMemGen3Config->Peg2MaxLinkWidth = FspmUpd->FspmConfig.Peg2MaxLinkWidth;
      PciePeiPreMemGen3Config->Peg3MaxLinkWidth = FspmUpd->FspmConfig.Peg3MaxLinkWidth;
      PciePeiPreMemGen3Config->Peg0PowerDownUnusedLanes = FspmUpd->FspmConfig.Peg0PowerDownUnusedLanes;
      PciePeiPreMemGen3Config->Peg1PowerDownUnusedLanes = FspmUpd->FspmConfig.Peg1PowerDownUnusedLanes;
      PciePeiPreMemGen3Config->Peg2PowerDownUnusedLanes = FspmUpd->FspmConfig.Peg2PowerDownUnusedLanes;
      PciePeiPreMemGen3Config->Peg3PowerDownUnusedLanes = FspmUpd->FspmConfig.Peg3PowerDownUnusedLanes;
      PciePeiPreMemGen3Config->InitPcieAspmAfterOprom = FspmUpd->FspmConfig.InitPcieAspmAfterOprom;
      PciePeiPreMemGen3Config->PegDisableSpreadSpectrumClocking = FspmUpd->FspmConfig.PegDisableSpreadSpectrumClocking;
      for (Index = 0; Index < SA_DMI_MAX_LANE_VER1; Index++) {
        PciePeiPreMemGen3Config->DmiGen3RootPortPreset[Index] = FspmUpd->FspmConfig.DmiGen3RootPortPreset[Index];
        PciePeiPreMemGen3Config->DmiGen3EndPointPreset[Index] = FspmUpd->FspmConfig.DmiGen3EndPointPreset[Index];
        PciePeiPreMemGen3Config->DmiGen3EndPointHint[Index] = FspmUpd->FspmConfig.DmiGen3EndPointHint[Index];
      }
      for (Index = 0; Index < SA_DMI_MAX_BUNDLE_VER1; Index++) {
        PciePeiPreMemGen3Config->DmiGen3RxCtlePeaking[Index] = FspmUpd->FspmConfig.DmiGen3RxCtlePeaking[Index];
      }
      for (Index = 0; Index < SA_PEG_MAX_BUNDLE_GEN3; Index++) {
        PciePeiPreMemGen3Config->PegGen3RxCtlePeaking[Index] = FspmUpd->FspmConfig.PegGen3RxCtlePeaking[Index];
      }
      PciePeiPreMemGen3Config->PegDataPtr = (VOID *)FspmUpd->FspmConfig.PegDataPtr;
      CopyMem(&PciePeiPreMemGen3Config->PegGpioData, (VOID *)FspmUpd->FspmConfig.PegGpioData, sizeof(PEG_GPIO_DATA));
      PciePeiPreMemGen3Config->DmiDeEmphasis = FspmUpd->FspmConfig.DmiDeEmphasis;

      for (Index = 0; Index < SA_PEG_MAX_FUN_GEN3; Index++) {
        PciePeiPreMemGen3Config->PegRootPortHPE[Index] = FspmUpd->FspmConfig.PegRootPortHPE[Index];
      }
      PciePeiPreMemGen3Config->DmiMaxLinkSpeed = FspmUpd->FspmConfig.DmiMaxLinkSpeed;
      PciePeiPreMemGen3Config->DmiGen3EqPh2Enable = FspmUpd->FspmConfig.DmiGen3EqPh2Enable;
      PciePeiPreMemGen3Config->DmiGen3EqPh3Method = FspmUpd->FspmConfig.DmiGen3EqPh3Method;
      PciePeiPreMemGen3Config->Peg0Gen3EqPh2Enable = FspmUpd->FspmConfig.Peg0Gen3EqPh2Enable;
      PciePeiPreMemGen3Config->Peg1Gen3EqPh2Enable = FspmUpd->FspmConfig.Peg1Gen3EqPh2Enable;
      PciePeiPreMemGen3Config->Peg2Gen3EqPh2Enable = FspmUpd->FspmConfig.Peg2Gen3EqPh2Enable;
      PciePeiPreMemGen3Config->Peg3Gen3EqPh2Enable = FspmUpd->FspmConfig.Peg3Gen3EqPh2Enable;
      PciePeiPreMemGen3Config->Peg0Gen3EqPh3Method = FspmUpd->FspmConfig.Peg0Gen3EqPh3Method;
      PciePeiPreMemGen3Config->Peg1Gen3EqPh3Method = FspmUpd->FspmConfig.Peg1Gen3EqPh3Method;
      PciePeiPreMemGen3Config->Peg2Gen3EqPh3Method = FspmUpd->FspmConfig.Peg2Gen3EqPh3Method;
      PciePeiPreMemGen3Config->Peg3Gen3EqPh3Method = FspmUpd->FspmConfig.Peg3Gen3EqPh3Method;
      PciePeiPreMemGen3Config->PegGen3ProgramStaticEq = FspmUpd->FspmConfig.PegGen3ProgramStaticEq;
      PciePeiPreMemGen3Config->Gen3SwEqAlwaysAttempt = FspmUpd->FspmConfig.Gen3SwEqAlwaysAttempt;
      PciePeiPreMemGen3Config->Gen3SwEqNumberOfPresets = FspmUpd->FspmConfig.Gen3SwEqNumberOfPresets;
      PciePeiPreMemGen3Config->Gen3SwEqEnableVocTest = FspmUpd->FspmConfig.Gen3SwEqEnableVocTest;
      PciePeiPreMemGen3Config->PegRxCemTestingMode = FspmUpd->FspmConfig.PegRxCemTestingMode;
      PciePeiPreMemGen3Config->PegRxCemLoopbackLane = FspmUpd->FspmConfig.PegRxCemLoopbackLane;
      PciePeiPreMemGen3Config->PegGenerateBdatMarginTable = FspmUpd->FspmConfig.PegGenerateBdatMarginTable;
      PciePeiPreMemGen3Config->PegRxCemNonProtocolAwareness = FspmUpd->FspmConfig.PegRxCemNonProtocolAwareness;
      PciePeiPreMemGen3Config->PegGen3RxCtleOverride = FspmUpd->FspmConfig.PegGen3RxCtleOverride;
      for (Index = 0; Index < SA_PEG_MAX_LANE_GEN3; Index++) {
        PciePeiPreMemGen3Config->PegGen3RootPortPreset[Index] = FspmUpd->FspmConfig.PegGen3RootPortPreset[Index];
        PciePeiPreMemGen3Config->PegGen3EndPointPreset[Index] = FspmUpd->FspmConfig.PegGen3EndPointPreset[Index];
        PciePeiPreMemGen3Config->PegGen3EndPointHint[Index] = FspmUpd->FspmConfig.PegGen3EndPointHint[Index];
      }
      PciePeiPreMemGen3Config->Gen3SwEqJitterDwellTime = FspmUpd->FspmConfig.Gen3SwEqJitterDwellTime;
      PciePeiPreMemGen3Config->Gen3SwEqJitterErrorTarget = FspmUpd->FspmConfig.Gen3SwEqJitterErrorTarget;
      PciePeiPreMemGen3Config->Gen3SwEqVocDwellTime = FspmUpd->FspmConfig.Gen3SwEqVocDwellTime;
      PciePeiPreMemGen3Config->Gen3SwEqVocErrorTarget = FspmUpd->FspmConfig.Gen3SwEqVocErrorTarget;

    }
  } else {
    if (PciePeiPreMemConfig != NULL) {
      CpuDmiPreMemConfig->DmiGen3ProgramStaticEq = FspmUpd->FspmConfig.DmiGen3ProgramStaticEq;
      CpuDmiPreMemConfig->DmiAspm = FspmUpd->FspmConfig.DmiAspm;
      CpuDmiPreMemConfig->DmiAspmCtrl = FspmUpd->FspmConfig.DmiAspmCtrl;
      CpuDmiPreMemConfig->DmiAspmL1ExitLatency = FspmUpd->FspmConfig.DmiAspmL1ExitLatency;
      CpuDmiPreMemConfig->Gen3EqPhase23Bypass = FspmUpd->FspmConfig.Gen3EqPhase23Bypass;
      CpuDmiPreMemConfig->Gen3EqPhase3Bypass = FspmUpd->FspmConfig.Gen3EqPhase3Bypass;
      CpuDmiPreMemConfig->Gen3LtcoEnable = FspmUpd->FspmConfig.Gen3LtcoEnable;
      CpuDmiPreMemConfig->Gen3RtcoRtpoEnable = FspmUpd->FspmConfig.Gen3RtcoRtpoEnable;
      CpuDmiPreMemConfig->DmiGen3DsPresetEnable = FspmUpd->FspmConfig.DmiGen3DsPresetEnable;
      CpuDmiPreMemConfig->DmiGen3UsPresetEnable = FspmUpd->FspmConfig.DmiGen3UsPresetEnable;
      CpuDmiPreMemConfig->DmiHweq = FspmUpd->FspmConfig.DmiHweq;
      CpuDmiPreMemConfig->DmiCdrRelock = FspmUpd->FspmConfig.DmiCdrRelock;
      PciePeiPreMemConfig->InitPcieAspmAfterOprom = FspmUpd->FspmConfig.InitPcieAspmAfterOprom;
      for (Index = 0; Index < SA_DMI_MAX_LANE; Index++) {
        CpuDmiPreMemConfig->DmiGen3RootPortPreset[Index] = FspmUpd->FspmConfig.DmiGen3RootPortPreset[Index];
        CpuDmiPreMemConfig->DmiGen3EndPointPreset[Index] = FspmUpd->FspmConfig.DmiGen3EndPointPreset[Index];
        CpuDmiPreMemConfig->DmiGen3EndPointHint[Index] = FspmUpd->FspmConfig.DmiGen3EndPointHint[Index];
        CpuDmiPreMemConfig->DmiGen3DsPortRxPreset[Index] = FspmUpd->FspmConfig.DmiGen3DsPortRxPreset[Index];
        CpuDmiPreMemConfig->DmiGen3DsPortTxPreset[Index] = FspmUpd->FspmConfig.DmiGen3DsPortTxPreset[Index];
        CpuDmiPreMemConfig->DmiGen3UsPortRxPreset[Index] = FspmUpd->FspmConfig.DmiGen3UsPortRxPreset[Index];
        CpuDmiPreMemConfig->DmiGen3UsPortTxPreset[Index] = FspmUpd->FspmConfig.DmiGen3UsPortTxPreset[Index];
        CpuDmiPreMemConfig->DmiGen3Ltcpre[Index] = FspmUpd->FspmConfig.DmiGen3Ltcpre[Index];
        CpuDmiPreMemConfig->DmiGen3Ltcpo[Index] = FspmUpd->FspmConfig.DmiGen3Ltcpo[Index];
        CpuDmiPreMemConfig->DmiHwEqGen3CoeffList[Index].Cm = FspmUpd->FspmConfig.CpuDmiHwEqGen3CoeffListCm[Index];
        CpuDmiPreMemConfig->DmiHwEqGen3CoeffList[Index].Cp = FspmUpd->FspmConfig.CpuDmiHwEqGen3CoeffListCp[Index];
      }
      for (Index = 0; Index < SA_DMI_MAX_BUNDLE; Index++) {
        CpuDmiPreMemConfig->DmiGen3RxCtlePeaking[Index] = FspmUpd->FspmConfig.DmiGen3RxCtlePeaking[Index];
      }

      CpuDmiPreMemConfig->DmiDeEmphasis = FspmUpd->FspmConfig.DmiDeEmphasis;
      CpuDmiPreMemConfig->DmiMaxLinkSpeed = FspmUpd->FspmConfig.DmiMaxLinkSpeed;
      CpuDmiPreMemConfig->DmiGen3EqPh2Enable = FspmUpd->FspmConfig.DmiGen3EqPh2Enable;
      CpuDmiPreMemConfig->DmiGen3EqPh3Method = FspmUpd->FspmConfig.DmiGen3EqPh3Method;

    }
  }
#endif

  if (CpuTraceHubPreMemConfig != NULL) {
    CpuTraceHubPreMemConfig->TraceHub.EnableMode = FspmUpd->FspmConfig.CpuTraceHubMode;
    CpuTraceHubPreMemConfig->TraceHub.MemReg0Size = FspmUpd->FspmConfig.CpuTraceHubMemReg0Size;
    CpuTraceHubPreMemConfig->TraceHub.MemReg1Size = FspmUpd->FspmConfig.CpuTraceHubMemReg1Size;
  }



  //
  // Initialize the Overclocking Configuration
  //
  if (OcPreMemConfig != NULL) {
    OcPreMemConfig->OcSupport = FspmUpd->FspmConfig.SaOcSupport;
    OcPreMemConfig->GtVoltageMode = FspmUpd->FspmConfig.GtVoltageMode;
    OcPreMemConfig->GtMaxOcRatio = FspmUpd->FspmConfig.GtMaxOcRatio;
    OcPreMemConfig->GtVoltageOffset = FspmUpd->FspmConfig.GtVoltageOffset;
    OcPreMemConfig->GtVoltageOverride = FspmUpd->FspmConfig.GtVoltageOverride;
    OcPreMemConfig->GtExtraTurboVoltage = FspmUpd->FspmConfig.GtExtraTurboVoltage;
    OcPreMemConfig->SaVoltageOffset = FspmUpd->FspmConfig.SaVoltageOffset;
    OcPreMemConfig->RealtimeMemoryTiming = FspmUpd->FspmConfig.RealtimeMemoryTiming;
  }


#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (!IsCpuPcieGen3 ()) {
    if (CpuPcieRpPreMemConfig != NULL) {
      CpuPcieRpPreMemConfig->RpEnabledMask = FspmUpd->FspmConfig.CpuPcieRpEnableMask;
      CpuPcieRpPreMemConfig->LinkDownGpios = FspmUpd->FspmConfig.CpuPcieRpLinkDownGpios;
      CpuPcieRpPreMemConfig->ClkReqMsgEnable = FspmUpd->FspmConfig.CpuPcieRpClockReqMsgEnable;
      for (Index = 0; Index < GetMaxCpuPciePortNum (); Index++) {
        CpuPcieRpPreMemConfig->PcieSpeed[Index] = FspmUpd->FspmConfig.CpuPcieRpPcieSpeed[Index];
        CpuPcieRpPreMemConfig->CdrRelock[Index] = FspmUpd->FspmConfig.CpuPcieRpCdrRelock[Index];
      }
    }
  }
#endif
  return EFI_SUCCESS;
}
