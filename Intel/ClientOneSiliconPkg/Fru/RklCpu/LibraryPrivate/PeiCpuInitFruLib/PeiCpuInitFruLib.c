/** @file
  This file is the implementation for PeiCpuInitFru library.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2020 Intel Corporation.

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

@par Specification
**/

#include <Register/CommonMsr.h>
#include <CpuRegs.h>
#include <CpuPowerMgmt.h>
#include <Library/PeiCpuInitFruLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PcdLib.h>
#include <Library/CpuPlatformLib.h>
#include <Register/Cpuid.h>
#include <Library/CpuMailboxLib.h>
#include <Library/MsrFruLib.h>
#include <Library/PmcPrivateLib.h>
#include <ConfigBlock.h>
#include <ConfigBlock/CpuConfigLibPreMemConfig.h>

///
/// Structure for Early Power on Configuration (EPOC) for CML.
///
typedef union {
  struct {
    UINT32 Fclk      : 2;  ///< Bits 1:0 - 00 = normal operation, 01 = 1 GHz, 10 = 400 Mhz, 11 = Reserved
    UINT32 Reserved  : 30; ///< Bits 31:2 - Reserved
  } Bits;
  UINT32 Uint32;
} CPU_EPOC_SET;

///
/// Structure for CPU Strap settings
///
typedef struct {
  UINT32 HtDisabled              :  1; ///< Intel HT Technology Disable.
  UINT32 NumberOfActiveCores     :  4; ///< Number of Active Cores.
  UINT32 Bist                    :  1; ///< Built In Self Test (BIST) initiation.
  UINT32 FlexRatio               :  6; ///< Flex Ratio.
  UINT32 BootRatio               :  1; ///< Processor boot ratio; When set allows the processor to power up in maximum non-turbo ratio from the following boot.
  UINT32 JtagC10PowerGateDisable :  1; ///< JTAG Power gate disable.
  UINT32 Reserved2               : 18;
} CPU_STRAP_SET;

/**
  This function sends PECI related mailbox commands early in boot if needed

  @param[in] PeciSxReset   Enables a mailbox command to resolve rare PECI related Sx issues.
  @param[in] PeciC10Reset  Enables the mailbox command to resolve PECI reset issues during Pkg-C10 exit.

  @retval EFI_SUCCESS              - Function successfully executed.
  @retval Other                    - Error occurred during mailbox commands.
**/
EFI_STATUS
EFIAPI
PeiCpuPeciMailboxCommands (
  IN BOOLEAN PeciSxReset,
  IN BOOLEAN PeciC10Reset
  )
{
  EFI_STATUS      Status;
  UINT32          MailboxType;
  UINT32          MailboxCmd;
  UINT32          MailboxData;
  UINT32          MailboxStatus;

  MailboxType = MAILBOX_TYPE_VR_MSR;
  Status = EFI_SUCCESS;

  if (IsCmlCpu ()) {
    DEBUG ((DEBUG_INFO, "PeiCpuPeciMailboxCommands Start \n"));

    ///
    /// Send the PECI Sx command only if needed, otherwise, don't send any message
    ///
    if (PeciSxReset == TRUE) {
      MailboxCmd = MAILBOX_PECI_SX_RESET_CMD;
      MailboxData = 0;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (EFI_ERROR (Status) || (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS)) {
        DEBUG ((DEBUG_ERROR, "PECI: Error in PECI Sx command. EFI_STATUS = %X, MailboxStatus = %X\n", Status, MailboxStatus));
      } else {
        DEBUG ((DEBUG_INFO, "PECI: Peci Sx Status = 0x%x\n", MailboxStatus));
      }
    }

    ///
    /// Send the PECI C10 command only if needed, otherwise, don't send any message
    ///
    if (PeciC10Reset == TRUE) {
      MailboxCmd = MAILBOX_PECI_C10_RESET_CMD;
      MailboxData = 1;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (EFI_ERROR (Status) || (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS)) {
        DEBUG ((DEBUG_ERROR, "PECI: Error in PECI C10 command. EFI_STATUS = %X, MailboxStatus = %X\n", Status, MailboxStatus));
      } else {
        DEBUG ((DEBUG_INFO, "PECI: Peci C10 Status = 0x%x\n", MailboxStatus));
      }
    }
    return Status;
  } else {
    return Status;
  }
}

/**
  Load CPU power management basic Config block default for specific generation.

  @param[in, out] CpuPowerMgmtBasicConfig   Pointer to CPU_POWER_MGMT_BASIC_CONFIG instance

**/
VOID
EFIAPI
PeiCpuLoadPowerMgmtBasicConfigDefault (
  IN OUT CPU_POWER_MGMT_BASIC_CONFIG    *CpuPowerMgmtBasicConfig
  )
{
  MSR_TURBO_RATIO_LIMIT_REGISTER  MsrTurboRatioLimit;

  MsrTurboRatioLimit.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT);
  CpuPowerMgmtBasicConfig->OneCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo1Core;
  CpuPowerMgmtBasicConfig->TwoCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo2Core;
  CpuPowerMgmtBasicConfig->ThreeCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo3Core;
  CpuPowerMgmtBasicConfig->FourCoreRatioLimit  = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo4Core;
  CpuPowerMgmtBasicConfig->FiveCoreRatioLimit  = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo5Core;
  CpuPowerMgmtBasicConfig->SixCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo6Core;
  CpuPowerMgmtBasicConfig->SevenCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo7Core;
  CpuPowerMgmtBasicConfig->EightCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo8Core;
}

/**
  Set Turbo Ratio Limit for specific generation.

  @param[in] CpuPowerMgmtBasicConfig    Pointer to CPU_POWER_MGMT_BASIC_CONFIG instance

**/
VOID
EFIAPI
PeiCpuSetTurboRatioLimit (
  IN CPU_POWER_MGMT_BASIC_CONFIG        *CpuPowerMgmtBasicConfig
  )
{
  MSR_TURBO_RATIO_LIMIT_REGISTER        MsrTurboRatioLimit;
  MSR_TURBO_RATIO_LIMIT_CORES_REGISTER  MsrTurboRatioLimitCores;
  MSR_FLEX_RATIO_REGISTER               MsrFlexRatio;
  UINT8                                 OverclockingBins;
  UINT8                                 OneCoreRatioLimit;
  UINT8                                 TwoCoreRatioLimit;
  UINT8                                 ThreeCoreRatioLimit;
  UINT8                                 FourCoreRatioLimit;
  UINT8                                 FiveCoreRatioLimit;
  UINT8                                 SixCoreRatioLimit;
  UINT8                                 SevenCoreRatioLimit;
  UINT8                                 EightCoreRatioLimit;
  UINT8                                 MaxBusRatio;
  UINT8                                 CoreCount;
  BOOLEAN                               ValidRatioLimits;

  MsrFlexRatio.Uint64 = AsmReadMsr64 (MSR_FLEX_RATIO);
  OverclockingBins = (UINT8) MsrFlexRatio.Bits.OcBins;

  ///
  /// Read the turbo ratio limits
  ///
  MsrTurboRatioLimit.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT);
  OneCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo1Core;
  TwoCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo2Core;
  ThreeCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo3Core;
  FourCoreRatioLimit  = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo4Core;
  FiveCoreRatioLimit  = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo5Core;
  SixCoreRatioLimit   = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo6Core;
  SevenCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo7Core;
  EightCoreRatioLimit = (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo8Core;

  ///
  /// For Overclocking and locked parts, verify ratio overide is within the allowable limits
  /// Locked parts will have OverclockingBins value as 0 so the below condition will take care of locked parts also
  ///
  if (OverclockingBins < MAX_OVERCLOCKING_BINS) {
    if (!Is10CoreSku ()) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[0] > (OneCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->OneCoreRatioLimit = OneCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[1] > (TwoCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->TwoCoreRatioLimit = TwoCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[2] > (ThreeCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->ThreeCoreRatioLimit = ThreeCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[3] > (FourCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->FourCoreRatioLimit = FourCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[4] > (FiveCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->FiveCoreRatioLimit = FiveCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[5] > (SixCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->SixCoreRatioLimit = SixCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[6] > (SevenCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->SevenCoreRatioLimit = SevenCoreRatioLimit + OverclockingBins;
      }
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[7] > (EightCoreRatioLimit + OverclockingBins)) {
        CpuPowerMgmtBasicConfig->EightCoreRatioLimit = EightCoreRatioLimit + OverclockingBins;
      }
    }
  }
  ///
  /// Initialize turbo ratio limit MSR.
  /// Get the number of active cores and initialize the ratio limits only if they are available.
  ///
  GetEnabledCoreThreadCount (&CoreCount, NULL);

  MaxBusRatio = MsrGetMaxNonTurboRatio ();

  ValidRatioLimits = TRUE;

  if (CpuPowerMgmtBasicConfig->OneCoreRatioLimit < MaxBusRatio) {
    ValidRatioLimits = FALSE;
  }

  if (!Is10CoreSku ()) {
    if (CoreCount >= 2) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[0] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[1] ||
          CpuPowerMgmtBasicConfig->TwoCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 3) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[1] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[2] ||
          CpuPowerMgmtBasicConfig->ThreeCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 4) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[2] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[3] ||
          CpuPowerMgmtBasicConfig->FourCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 5) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[3] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[4] ||
          CpuPowerMgmtBasicConfig->FiveCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 6) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[4] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[5] ||
          CpuPowerMgmtBasicConfig->SixCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 7) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[5] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[6] ||
          CpuPowerMgmtBasicConfig->SevenCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
    if (CoreCount >= 8) {
      if (CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[6] < CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[7] ||
          CpuPowerMgmtBasicConfig->EightCoreRatioLimit < MaxBusRatio) {
        ValidRatioLimits = FALSE;
      }
    }
  }

  if (ValidRatioLimits) {
    MsrTurboRatioLimit.Bits.MaxTurbo1Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[0];
    if (CoreCount >= 2) {
      MsrTurboRatioLimit.Bits.MaxTurbo2Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[1];
    }
    if (CoreCount >= 3) {
      MsrTurboRatioLimit.Bits.MaxTurbo3Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[2];
    }
    if (CoreCount >= 4) {
      MsrTurboRatioLimit.Bits.MaxTurbo4Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[3];
    }
    if (CoreCount >= 5) {
      MsrTurboRatioLimit.Bits.MaxTurbo5Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[4];
    }
    if (CoreCount >= 6) {
      MsrTurboRatioLimit.Bits.MaxTurbo6Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[5];
    }
    if (CoreCount >= 7) {
      MsrTurboRatioLimit.Bits.MaxTurbo7Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[6];
    }
    if (CoreCount >= 8) {
      MsrTurboRatioLimit.Bits.MaxTurbo8Core = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitRatio[7];
    }
    AsmWriteMsr64 (MSR_TURBO_RATIO_LIMIT, MsrTurboRatioLimit.Uint64);
  }

  if (Is10CoreSku ()) {
    MsrTurboRatioLimitCores.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT_CORES);
    if (CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[0] != 0) {
      MsrTurboRatioLimitCores.Bits.Numcore0 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[0];
      MsrTurboRatioLimitCores.Bits.Numcore1 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[1];
      MsrTurboRatioLimitCores.Bits.Numcore2 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[2];
      MsrTurboRatioLimitCores.Bits.Numcore3 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[3];
      MsrTurboRatioLimitCores.Bits.Numcore4 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[4];
      MsrTurboRatioLimitCores.Bits.Numcore5 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[5];
      MsrTurboRatioLimitCores.Bits.Numcore6 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[6];
      MsrTurboRatioLimitCores.Bits.Numcore7 = (UINT8) CpuPowerMgmtBasicConfig->TurboRatioLimitNumCore[7];
    }
    AsmWriteMsr64 (MSR_TURBO_RATIO_LIMIT_CORES, MsrTurboRatioLimitCores.Uint64);
  }
}

/**
  Compare the hyper threading setup option against the CPU strap setting
  and in case of mismatch request a reset.

  @param[in] CpuStrapSetData           - The current strap setting data.
  @param[in] HyperThreading            - hyper threading setting from BIOS Setup option.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
**/
CPU_RESET_TYPE
PeiCpuStrapHtEnableDisable (
  IN VOID              *CpuStrapSetData,
  IN UINT8             HyperThreading
  )
{
  CPU_STRAP_SET      *CpuStrapSet;
  CPU_RESET_TYPE     ResetType;
  UINT16             TotalThreadsPerCore;
  EFI_CPUID_REGISTER Cpuid0B;

  ZeroMem (&Cpuid0B, sizeof(Cpuid0B));
  ResetType   = NO_RESET;
  CpuStrapSet = (CPU_STRAP_SET *) CpuStrapSetData;

  ///
  /// Read CPUID(0xB) with ECX=0 for number of logical processors per Core.
  /// This value does NOT change based on Intel HT Technology disable and core disables.
  ///
  Cpuid0B.RegEcx = 0;
  AsmCpuidEx (CPUID_EXTENDED_TOPOLOGY, 0, NULL, &Cpuid0B.RegEbx, NULL, NULL);
  TotalThreadsPerCore = (UINT16) Cpuid0B.RegEbx;

  if (TotalThreadsPerCore > 1) {
    ///
    /// HT is supported
    ///
    DEBUG ((DEBUG_INFO, "HT is supported\n"));
    ///
    /// Check if the configuration of HT matches the BIOS Setup option.
    ///
    if (CpuStrapSet->HtDisabled == HyperThreading) {
      ///
      /// HT configuration doesn't match BIOS Setup option; update the Strap Set Data and Issue a Warm reset
      ///
      DEBUG ((DEBUG_INFO, "HT configuration doesn't match the setup value\n"));
      CpuStrapSet->HtDisabled = !(HyperThreading);
      ResetType |= COLD_RESET;
    }
  } else {
    ///
    /// HT is not supported by default fusing.
    ///
    DEBUG ((DEBUG_WARN, "HT is NOT supported\n"));
    CpuStrapSet->HtDisabled = 1;
  }

  return ResetType;
}

/**
  Compare the number of active cores setup option against the CPU strap setting
  and in case of mismatch request a reset.

  @param[in] CpuStrapSetData      - The current strap setting.
  @param[in] ActiveCoreCount      - Active big core count.
  @param[in] ActiveSmallCoreCount - Active small core count.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
  @retval COLD_RESET        - Update requires a cold reset.
**/
CPU_RESET_TYPE
PeiCpuStrapSetActiveCores (
  IN VOID              *CpuStrapSetData,
  IN UINT8             ActiveCoreCount,
  IN UINT8             ActiveSmallCoreCount
  )
{
  CPU_STRAP_SET                   *CpuStrapSet;
  CPU_RESET_TYPE                  ResetType;
  MSR_CORE_THREAD_COUNT_REGISTER  MsrCoreThreadCount;
  UINT32                          NumberOfActiveCores;
  UINT32                          NumberOfActiveThreads;

  ResetType   = NO_RESET;
  CpuStrapSet = (CPU_STRAP_SET *) CpuStrapSetData;

  /* CORE_THREAD_COUNT - msr 0x35
     Symbol      Name        MSB:LSB  Description
     CoreCount   CoreCount   31:16    The Core Count reflects the enabled cores based
                                      on the above thread count and the value of threads_
                                      available (to determine if HT is on) at reset time.

     ThreadCount ThreadCount 15:0     The Thread Count reflects the enabled threads based
                                      on the factory-configured thread count and the value
                                      of the PCH Soft Reset Data register for Client processors
                                      at reset time.

     Read MSR for Active Core and Thread Count.
  */
  MsrCoreThreadCount.Uint64 = AsmReadMsr64 (MSR_CORE_THREAD_COUNT);
  NumberOfActiveCores       = MsrCoreThreadCount.Bits.Corecount;
  NumberOfActiveThreads     = MsrCoreThreadCount.Bits.Threadcount;

  DEBUG ((DEBUG_INFO, "Number of Active Cores / Threads = 0x%x / 0x%x\n", NumberOfActiveCores, NumberOfActiveThreads));

  //
  // Mapping {ALL} into {0} before CPU strap setting since the pCode default value is {0}.
  //
  if (ActiveCoreCount == GetCpuNumberofCores () || ActiveCoreCount == 0xFF) {
    ActiveCoreCount = 0;
  }

  ///
  /// Check if the configuration of "Active Core" matches the BIOS Setup option.
  ///
  if (CpuStrapSet->NumberOfActiveCores != ActiveCoreCount) {
    DEBUG ((
      DEBUG_INFO,
      "NumberOfActiveCores doesn't match the value from Setup = %x / %x\n",
      CpuStrapSet->NumberOfActiveCores,
      ActiveCoreCount
      ));
    CpuStrapSet->NumberOfActiveCores = ActiveCoreCount;
    ResetType |= COLD_RESET;
  }

  return ResetType;
}

/**
  Compare the BIST setup option against the CPU strap setting
  and in case of mismatch request a reset.

  @param[in] CpuStrapSetData    - The current strap setting.
  @param[in] BistOnReset        - BistOnReset CPU Test Config Policy.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
**/
CPU_RESET_TYPE
PeiCpuStrapBistEnableDisable (
  IN VOID              *CpuStrapSetData,
  IN UINT8             BistOnReset
  )
{
  CPU_STRAP_SET     *CpuStrapSet;

  CpuStrapSet = (CPU_STRAP_SET *) CpuStrapSetData;

  if (CpuStrapSet->Bist == BistOnReset) {
    return NO_RESET;
  } else {
    CpuStrapSet->Bist = BistOnReset;
    DEBUG ((DEBUG_INFO, "BIST configuration doesn't match the setup value\n"));
    return WARM_RESET;
  }
}

/**
  Compare the flex multiplier setup options against the CPU strap settings
  and in case of mismatch request a reset.

  @param[in] CpuStrapSetData    - The current strap setting.
  @param[in] CpuRatio           - CpuRatio CPU policy.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
**/
CPU_RESET_TYPE
PeiCpuStrapProgramFlexMultiplier (
  IN VOID                        *CpuStrapSetData,
  IN UINT8                       CpuRatio
  )
{
  CPU_STRAP_SET             *CpuStrapSet;
  MSR_FLEX_RATIO_REGISTER   MsrFlexRatio;
  CPU_RESET_TYPE            ResetType;

  ResetType     = NO_RESET;
  CpuStrapSet   = (CPU_STRAP_SET *) CpuStrapSetData;

  DEBUG ((DEBUG_INFO, "Ratio from Policy is 0x%X\n", CpuRatio));

  ///
  /// Read and save current Flex Ratio data; disregard enable bit (MSR 194h [15:8])
  ///
  MsrFlexRatio.Uint64 = AsmReadMsr64 (MSR_FLEX_RATIO);
  DEBUG ((DEBUG_INFO, "Current Flex Ratio from MSR is 0x%X\n", MsrFlexRatio.Bits.FlexRatio));
  DEBUG ((DEBUG_INFO, "Current Flex Ratio from CPU Strap: 0x%X\n", CpuStrapSet->FlexRatio));
  ///
  /// Check and set Flex Ratio to requested ratio if possible
  ///
  if (CpuRatio == CpuStrapSet->FlexRatio) {
    ///
    /// Do nothing, ratio is already set to requested value and enabled
    ///
    DEBUG ((DEBUG_INFO, "No need to set Flex Ratio.\n"));
  } else {
    ///
    /// Set Flex Ratio to user selected value
    ///
    MsrFlexRatio.Bits.FlexRatio = CpuRatio;
    MsrFlexRatio.Bits.Enable = 1;
    AsmWriteMsr64 (MSR_FLEX_RATIO, MsrFlexRatio.Uint64);

    ///
    /// Set Soft Reset Data for Flex Ratio
    ///
    CpuStrapSet->FlexRatio = CpuRatio;

    ///
    /// Set RESET flag
    ///
    DEBUG ((DEBUG_INFO, "Setting Flex Ratio to 0x%X\n", CpuStrapSet->FlexRatio));
    ResetType = WARM_RESET;
  }

  return ResetType;
}

/**
  Compare the boot frequency setup option against the boot ratio strap setting
  and in case of mismatch request a reset.

  @param[in] CpuStrapSetData    - The current strap setting.
  @param[in] BootFrequency      - BootFrequency CPU policy.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
**/
CPU_RESET_TYPE
PeiCpuStrapBootRatioEnableDisable (
  IN VOID                *CpuStrapSetData,
  IN UINT8               BootFrequency
  )
{
  CPU_STRAP_SET       *CpuStrapSet;
  CPU_RESET_TYPE      ResetType;

  ResetType   = NO_RESET;
  CpuStrapSet = (CPU_STRAP_SET *) CpuStrapSetData;

  ///
  /// Check if the configuration of BootRatio from Bit12 of strap setting is not aligned with the BootFrequency setup option.
  ///
  if (((CpuStrapSet->BootRatio == 1) && (BootFrequency == 0)) ||
      ((CpuStrapSet->BootRatio == 0) && (BootFrequency > 0))) {
    DEBUG ((
      DEBUG_INFO,
      "Boot Ratio strap setting of %x does not match the BootFrequency policy %x\n",
      CpuStrapSet->BootRatio,
      BootFrequency
      ));
    if (BootFrequency > 0) {
      CpuStrapSet->BootRatio = 1;
    } else {
      CpuStrapSet->BootRatio = 0;
    }
    ResetType |= WARM_RESET;
  }

  return ResetType;
}

/**
  Compare the JTAG power gate setup option against the CPU strap setting
  and in case of mismatch request a reset.

  @param[in] CpuStrapSet    - The current strap setting.
  @param[in] JtagC10PowerGateDisable - JtagC10PowerGateDisable CPU policy.

  @retval NO_RESET          - No reset is needed.
  @retval WARM_RESET        - Update requires a warm reset.
**/
CPU_RESET_TYPE
PeiCpuStrapJtagPowerGateEnableDisable (
  IN VOID                    *CpuStrapSetData,
  IN UINT8                   JtagC10PowerGateDisable
  )
{
  CPU_STRAP_SET       *CpuStrapSet;
  CPU_RESET_TYPE      ResetType;

  ResetType   = NO_RESET;
  CpuStrapSet = (CPU_STRAP_SET *) CpuStrapSetData;

  ///
  /// Check if the configuration of "JtagC10PowerGateDisable" from Bit13 of strap setting matches the BIOS Setup option.
  ///
  if (CpuStrapSet->JtagC10PowerGateDisable != JtagC10PowerGateDisable) {
    DEBUG ((
      DEBUG_INFO,
      "JtagC10PowerGateDisable strap setting doesn't match the value from Setup = %x / %x\n",
      CpuStrapSet->JtagC10PowerGateDisable,
      JtagC10PowerGateDisable
      ));
    CpuStrapSet->JtagC10PowerGateDisable = JtagC10PowerGateDisable;
    ResetType |= WARM_RESET;
  }

  return ResetType;
}

/**
  This function is to set the CPU Epoc on early phase and return the reset type.

  @param[in]  CpuConfigData  CPU Configuration

  @retval NO_RESET          - No reset is needed.
  @retval COLD_RESET        - Update requires a cold reset.
**/
CPU_RESET_TYPE
PeiCpuEarlyEpocSet (
  IN VOID *CpuConfigData
  )
{
#if FixedPcdGetBool (PcdResiliencyEnable) == 0
  CPU_GENERATION               CpuGeneration;
  CPU_EPOC_SET                 CpuEpocSet;
  UINT32                       CpuEpocData;

  CpuEpocSet.Uint32 = 0;
  CpuEpocData       = 0;

  CpuGeneration = GetCpuGeneration ();

  if (CpuGeneration == EnumCmlCpu) {
    //
    // Early Power On Configuration for CML.
    //
    DEBUG ((DEBUG_INFO, "Set Early Power On Configuration\n"));

    CpuEpocData = PmcGetCpuEpoc ();
    if (CpuEpocData == 0xFFFFFFFF) {
      DEBUG ((DEBUG_ERROR, "Cpu Epoc returned invalid data.\n"));
      return NO_RESET;
    }

    CpuEpocSet.Bits.Fclk = ((CPU_CONFIG_LIB_PREMEM_CONFIG *) CpuConfigData)->FClkFrequency;
    CpuEpocData = CpuEpocData & 0x3;

    if (CpuEpocData != CpuEpocSet.Uint32) {
      DEBUG ((DEBUG_INFO, "Current EPOC Data = 0x%04X\n", CpuEpocData));
      CpuEpocData = CpuEpocSet.Uint32;
      DEBUG ((DEBUG_INFO, "Set EPOC Data = 0x%04X\n", CpuEpocData));
      PmcSetCpuEpoc ((PmcGetCpuEpoc () & ~0x3) | (CpuEpocData & 0x3));
      return COLD_RESET;
    } else {
      DEBUG ((DEBUG_INFO, "Skip EPOC Configuration.\n"));
    }
  }
#endif

  return NO_RESET;
}

/**
  Return Total Memory Encryption (TME) default policy setting

  @retval Total Memory Encryption (TME) default policy setting
**/
UINT32
PeiCpuTmeDefaultSetting (
  VOID
  )
{
  return 0;
}

/**
  Disable or enable CPU Crashlog dump feature by Mailbox.

  @param[in] BOOLEAN      Policy for CrashLog
**/
VOID
PeiCpuCrashLogMailboxEnable (
  IN  BOOLEAN  CrashLogEnable
  )
{
  UINT32       CurrentValue;
  UINT32       ExpectedValue;
  UINT32       MailboxCmd;
  UINT32       MailboxStatus;
  EFI_STATUS   Status;

  if (IsRklCpu ()) {
    MailboxCmd = MAILBOX_BIOS_CMD_CRASHLOG_CONFIG_CMD | (MAILBOX_BIOS_CRASHLOG_DUMP_DISABLE_SUBCOMMAND << 8);
    MailboxRead (MAILBOX_TYPE_PCODE, MailboxCmd, &CurrentValue, &MailboxStatus);
    ExpectedValue = CurrentValue;

    if (CrashLogEnable) {
      ExpectedValue &= (UINT32) ~B_CRASHLOG_DUMP_DISABLE;
    } else {
      ExpectedValue |= (UINT32) B_CRASHLOG_DUMP_DISABLE;
    }

    if (CurrentValue != ExpectedValue) {
      //
      // Mailbox value does not match policy.
      // Write Mailbox with the expected value.
      //
      Status = MailboxWrite (MAILBOX_TYPE_PCODE, MailboxCmd, ExpectedValue, &MailboxStatus);
      DEBUG ((DEBUG_INFO, "CpuCrashLogEnable: EFI_STATUS = %r\n", Status));
    }
    DEBUG ((DEBUG_INFO, "CpuCrashLogEnable: Mailbox Status = %X\n", MailboxStatus));
  }
}

/**
  Initialize the Core CLOS for LLC Cache QOS mask.

**/
VOID
PeiCpuInitCoreClos (
  VOID
  )
{
  return;
}

/**
  This function check if PRMRR enable before initializing PRMRR and Initialize set core and uncore PRMRR on remaining cores

  @param[in]      IsBspInt      Check to see if the executing thread is BSP
  @param[in]      PrmrrSize     PRMRR Size
  @param[in]      PrmrrBase     Base address of PRMRR range. Must be naturaly aligned
**/
VOID
PeiCpuInitPrmrr (
  IN  BOOLEAN IsBspInt,
  IN  UINT32  PrmrrSize,
  IN  UINT64  PrmrrBase
  )
{
  if (IsCmlCpu ()) {
    ///
    /// Initialize Core PRMRRs.
    ///
    if (IsBspInt) {
      DEBUG ((DEBUG_INFO, "Initialize Core PRMRRs\n"));
    }
    InitializeCorePrmrr (IsBspInt);
  } else {
    ///
    /// Initialize Core PRMRRs only on remaining Cores.
    ///
    if (!IsBspInt) {
      SetCorePrmrr (PrmrrBase, PrmrrSize);
    }
  }
}
