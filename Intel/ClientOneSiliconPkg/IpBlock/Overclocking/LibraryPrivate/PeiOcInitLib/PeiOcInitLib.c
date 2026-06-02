/** @file
  Overclocking early post initializations.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2018 - 2021 Intel Corporation.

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

#include <Uefi.h>
#include <Library/CpuCommonLib.h>
#include <Library/PeiOcLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/CpuMailboxLib.h>
#include <Library/ConfigBlockLib.h>
#include <Library/PostCodeLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/PeiMeLib.h>
#include <CpuAccess.h>
#include <Library/VoltageRegulatorCommands.h>
#include <Register/CommonMsr.h>
#include <Library/BaseOcFruLib.h>
#include <Ppi/Wdt.h>

STATIC CPU_RESET_TYPE               mResetType                  = NO_RESET;

//
// PVD Ratio Threshold definitions
//
#define PVD_RATIO_THRESHOLD_MIN               1
#define PVD_RATIO_THRESHOLD_MAX               40


/**
  Initializes Ring related overclocking settings.

  @param[in] OverClockingConfig      Pointer to CPU Overclocking Policy instance

  @retval EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
CpuOcInitRingSettings (
  IN OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig
  )
{
  EFI_STATUS              Status;
  UINT32                  LibStatus;
  UINT32                  MailboxData;
  UINT32                  CurrentRingDownBin;

  ///
  /// Program Ring Downbin feature if needed
  ///
  Status = MailboxRead(MAILBOX_TYPE_OC, OC_LIB_CMD_GET_MISC_TURBO_CONTROL, &MailboxData, &LibStatus);
  if ((Status == EFI_SUCCESS) && (LibStatus == PCODE_MAILBOX_CC_SUCCESS)) {
    ///
    /// Ring Downbin mailbox command uses reverse encoding. 0 - Enable Ring Downbin, 1 - Disable Ring Downbin
    ///
    CurrentRingDownBin = (~MailboxData & MISC_TURBO_RING_DOWNBIN_MASK) >> MISC_TURBO_RING_DOWNBIN_OFFSET;
    if (OverClockingConfig->RingDownBin != CurrentRingDownBin) {
      DEBUG ((DEBUG_INFO, "(OC) Updating Ring Downbin = %X\n", OverClockingConfig->RingDownBin));
      MailboxData = (~OverClockingConfig->RingDownBin << MISC_TURBO_RING_DOWNBIN_OFFSET) & MISC_TURBO_RING_DOWNBIN_MASK;
      MailboxWrite(MAILBOX_TYPE_OC, OC_LIB_CMD_SET_MISC_TURBO_CONTROL, MailboxData, &LibStatus);
      if (LibStatus != EFI_SUCCESS) {
        DEBUG ((DEBUG_INFO, "(OC) Ring Downbin message failed, mailbox status = %X\n", LibStatus));
      }
    }
  }

  return Status;
}

/**
  Initializes IA/Core related overclocking settings.

  @param[in] OverClockingConfig      Pointer to CPU Overclocking Policy instance
  @param[out] ResetType              Pointer to CPU reset type to indicate which reset should be performed

  @retval EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
CpuOcInitCoreSettings(
  IN OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig,
  OUT CPU_RESET_TYPE *ResetType
  )
{
  EFI_STATUS          Status;
  AVX_RATIO_ITEM      CurrentAvxRatioOffset;
  AVX_RATIO_ITEM      RequestedAvxRatioOffset;
  UINT32              CurrentPllOffset;
  UINT32              RequestedPllOffset;
  UINT32              MailboxReadCommand;
  UINT32              MailboxWriteCommand;
  UINT32              MailboxData;
  UINT32              MailboxStatus;
  UINT32              CurrentTjMaxOffset;
  UINT32              RequestedTjMaxOffset;
  UINT32              MiscGlobalConfigData;
  UINT8               DomainId;
  UINT16              CurrentPerCoreHtDisMask;
  UINT16              RequestedPerCoreHtDisMask;
  UINT8               CoreIndex;
  UINT16              NumberOfActiveCores;
  MSR_CORE_THREAD_COUNT_REGISTER MsrCoreThreadCountReg;
  UINT32              TempData;
  UINT8               Avx2Voltage;
  UINT8               Avx512Voltage;
  UINT8               MailboxParamOffset;

  NumberOfActiveCores = 0;

  ///
  /// Configure the Pll Voltage offsets for each CPU domain
  ///

  //
  // Initialize
  //
  RequestedPllOffset  = 0x00;
  MailboxReadCommand  = 0x00;
  MailboxWriteCommand = 0x00;

  for (DomainId = OC_LIB_DOMAIN_ID_IA_CORE; DomainId <= OC_LIB_DOMAIN_ID_MEMORY_CONTROLLER; DomainId++ ) {
    ///
    /// Get Voltage PLL Offset mailbox command
    ///
    OcGetVoltagePllOffsetCmd (&MailboxParamOffset, &MailboxReadCommand, &MailboxWriteCommand);

    switch (DomainId) {
      case OC_LIB_DOMAIN_ID_IA_CORE:
        RequestedPllOffset = OverClockingConfig->CorePllVoltageOffset;
        MailboxReadCommand = MailboxReadCommand | (OC_LIB_DOMAIN_ID_IA_CORE << MailboxParamOffset);
        MailboxWriteCommand = MailboxWriteCommand | (OC_LIB_DOMAIN_ID_IA_CORE << MailboxParamOffset);
      break;

      case OC_LIB_DOMAIN_ID_GT:
        RequestedPllOffset = OverClockingConfig->GtPllVoltageOffset;
        MailboxReadCommand = MailboxReadCommand | (OC_LIB_DOMAIN_ID_GT << MailboxParamOffset);
        MailboxWriteCommand = MailboxWriteCommand | (OC_LIB_DOMAIN_ID_GT << MailboxParamOffset);
      break;

      case OC_LIB_DOMAIN_ID_RING:
        RequestedPllOffset = OverClockingConfig->RingPllVoltageOffset;
        MailboxReadCommand = MailboxReadCommand | (OC_LIB_DOMAIN_ID_RING << MailboxParamOffset);
        MailboxWriteCommand = MailboxWriteCommand | (OC_LIB_DOMAIN_ID_RING << MailboxParamOffset);
      break;

      case OC_LIB_DOMAIN_ID_SYSTEM_AGENT:
        RequestedPllOffset = OverClockingConfig->SaPllVoltageOffset;
        MailboxReadCommand = MailboxReadCommand | (OC_LIB_DOMAIN_ID_SYSTEM_AGENT << MailboxParamOffset);
        MailboxWriteCommand = MailboxWriteCommand | (OC_LIB_DOMAIN_ID_SYSTEM_AGENT << MailboxParamOffset);
      break;

      case OC_LIB_DOMAIN_ID_MEMORY_CONTROLLER:
        RequestedPllOffset = OverClockingConfig->McPllVoltageOffset;
        MailboxReadCommand = MailboxReadCommand | (OC_LIB_DOMAIN_ID_MEMORY_CONTROLLER << MailboxParamOffset);
        MailboxWriteCommand = MailboxWriteCommand | (OC_LIB_DOMAIN_ID_MEMORY_CONTROLLER << MailboxParamOffset);
      break;

      default:
      break;
    }

    ///
    /// Read the current PLL voltage offset
    ///
    MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, &CurrentPllOffset, &MailboxStatus);
    if (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS) {
      ///
      /// If needed, write the new PLL voltage offset
      ///
      if (RequestedPllOffset != CurrentPllOffset) {
        DEBUG ((DEBUG_INFO, "(OC) Current Pll offset for domain %d  = %X\n", DomainId, CurrentPllOffset));
        DEBUG ((DEBUG_INFO, "(OC) Requested Pll offset for domain %d = %X\n",DomainId, RequestedPllOffset));
        MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, RequestedPllOffset, &MailboxStatus);
        if (MailboxStatus != EFI_SUCCESS) {
          DEBUG ((DEBUG_INFO, "(OC) Pll message failed for Domain %d, mailbox status = %X\n", DomainId, MailboxStatus));
        } else {
          *ResetType |= WARM_RESET;
        }
      }
    }
  }

  ///
  /// Get the current AVX ratio from OC mailbox
  ///
  Status = GetAvxRatioOffset (&CurrentAvxRatioOffset, &MailboxStatus);
  if (MailboxStatus == OC_LIB_COMPLETION_CODE_SUCCESS) {
    DEBUG ((DEBUG_INFO, "(OC) Current AVX2 Ratio Offset   = %X\n", CurrentAvxRatioOffset.Avx2Ratio));
    DEBUG ((DEBUG_INFO, "(OC) Current AVX3 Ratio Offset   = %X\n", CurrentAvxRatioOffset.Avx3Ratio));
    DEBUG ((DEBUG_INFO, "(OC) Requested AVX2 Ratio Offset = %X\n", OverClockingConfig->Avx2RatioOffset));
    DEBUG ((DEBUG_INFO, "(OC) Requested AVX3 Ratio Offset = %X\n", OverClockingConfig->Avx3RatioOffset));
    RequestedAvxRatioOffset.Avx2Ratio = (UINT8) OverClockingConfig->Avx2RatioOffset;
    RequestedAvxRatioOffset.Avx3Ratio = (UINT8) OverClockingConfig->Avx3RatioOffset;

    if (CompareMem ((VOID *) &RequestedAvxRatioOffset,(VOID *) &CurrentAvxRatioOffset, sizeof (AVX_RATIO_ITEM))) {
      ///
      /// Set the requested AVX ratio to OC mailbox
      ///
      Status = SetAvxRatioOffset (RequestedAvxRatioOffset, &MailboxStatus);
      if ((Status != EFI_SUCCESS) || (MailboxStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
        DEBUG ((DEBUG_ERROR, "(OC) Set AVX ratio offset failed. EFI Status = %X, Library Status = %X\n", Status, MailboxStatus));
      }
    }
  } else {
    DEBUG ((DEBUG_INFO, "(OC) Get AVX Ratio offset failed. EFI Status = %X, Library Status = %X\n", Status, MailboxStatus));
  }

  ///
  ///  Avx Voltage Guardband Scaling
  ///
  if (IsAvxVoltageGuardBandSupport()) {
    if (OverClockingConfig->Avx2VoltageScaleFactor != 0 || OverClockingConfig->Avx512VoltageScaleFactor != 0) {
      ///
      ///  Mailbox Format for AVX Voltage Scaling Command:
      ///  [15:8] Avx512 Voltage Guardband Scale Factor in U1.7 format
      ///  [7:0]  Avx2 Voltage Guardband Scale Factor in U1.7 format
      ///
      Avx2Voltage = OverClockingConfig->Avx2VoltageScaleFactor;
      if (Avx2Voltage > AVX_VOLTAGE_SCALING_MAX) {
        Avx2Voltage = AVX_VOLTAGE_SCALING_MAX;
      }
      TempData = (UINT32) (((Avx2Voltage * 128) + 50 ) / 100);
      MailboxData = TempData;

      Avx512Voltage = OverClockingConfig->Avx512VoltageScaleFactor;
      if (Avx512Voltage > AVX_VOLTAGE_SCALING_MAX) {
        Avx512Voltage = AVX_VOLTAGE_SCALING_MAX;
      }
      TempData = (UINT32) (((Avx512Voltage * 128) + 50 ) / 100);
      MailboxData |= TempData << AVX512_VOLTAGE_SCALING_OFFSET;

      Status = MailboxWrite (MAILBOX_TYPE_OC, OC_LIB_CMD_SET_AVX_VOLTAGE_GUARDBAND, MailboxData, &MailboxStatus);
      if ((Status != EFI_SUCCESS) || (MailboxStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
        DEBUG ((DEBUG_ERROR, "OC: Error Writing Avx Voltage Guardband Scaling. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
    }
  }

  ///
  /// Read the current TjMax Offset
  ///
  CurrentTjMaxOffset = 0;
  MailboxReadCommand = 0;
  MailboxWriteCommand = 0;
  ///
  /// Get Tjmax Offset mailbox command
  ///
  OcGetTjMaxOffsetCmd (&MailboxReadCommand, &MailboxWriteCommand);
  MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, &CurrentTjMaxOffset, &MailboxStatus);
  if (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS) {
    RequestedTjMaxOffset = (UINT8) OverClockingConfig->TjMaxOffset;
    //
    // If needed, write the new TjMax Offset. 0 indicates no offset / keep hardware defaults.
    //
    if ((RequestedTjMaxOffset) && (RequestedTjMaxOffset != CurrentTjMaxOffset)) {
      DEBUG ((DEBUG_INFO, "(OC) Current TjMax Offset  = %X\n", CurrentTjMaxOffset));
      DEBUG ((DEBUG_INFO, "(OC) Requested TjMax Offset  = %X\n", RequestedTjMaxOffset));

      //
      // Check if TjMax Offset is within acceptable range of 10 to 63.
      //
      if ((RequestedTjMaxOffset >= 10) && (RequestedTjMaxOffset <= 63)) {
        MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, RequestedTjMaxOffset, &MailboxStatus);
        if (MailboxStatus != EFI_SUCCESS) {
          DEBUG((DEBUG_ERROR, "(OC) Failed to change TjMax Offset to %X, mailbox status = %X\n", RequestedTjMaxOffset, MailboxStatus));
        } else {
          *ResetType |= WARM_RESET;
        }
      } else {
        DEBUG ((DEBUG_INFO, "(OC) Requested TjMax Offset is out of range and will not be applied. Valid Range 10 to 63.\n"));
      }
    }
  }

  ///
  /// Fivr options are reverse encoded in the config block defintion
  /// We need to convert to the mailbox format before writing
  ///
  MiscGlobalConfigData = (UINT32) (((OverClockingConfig->BclkAdaptiveVoltage << MISC_GLOBAL_BCLK_ADAPTIVE_OFFSET) |
                                    (OverClockingConfig->CoreVfConfigScope << MISC_GLOBAL_PER_CORE_VOLTAGE_OFFSET) |
                                    ((~OverClockingConfig->FivrEfficiency & BIT0) << MISC_GLOBAL_FIVR_EFFICIENCY_OFFSET) |
                                    (~OverClockingConfig->FivrFaults & BIT0)) & MISC_GLOBAL_CFG_COMMAND_MASK);

  DEBUG ((DEBUG_INFO, "(OC) Set Misc Global Config = %X\n", MiscGlobalConfigData));
  Status = MailboxWrite (MAILBOX_TYPE_OC, OC_LIB_CMD_SET_MISC_GLOBAL_CONFIG, MiscGlobalConfigData, &MailboxStatus);
  if ((Status != EFI_SUCCESS) || (MailboxStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
    DEBUG ((DEBUG_ERROR, "(OC) Set Misc Global Config Failed. EFI Status = %X, Library Status = %X\n", Status, MailboxStatus));
  }

  ///
  /// Configurate Misc. Turbo Control:
  /// - Thermal Velocity Boost (TVB) features
  /// - VmaxStress feature
  ///
  Status = MailboxRead (MAILBOX_TYPE_OC, OC_LIB_CMD_GET_MISC_TURBO_CONTROL, &MailboxData, &MailboxStatus);
  if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
  DEBUG ((DEBUG_INFO, "(OC) Current Misc. Turbo Control OCMB 0x18 = %X\n", MailboxData));
    ///
    /// Bit[3:2] - TVB Ratio Clipping and TVB Voltage Optimization programming.
    /// Bit[4] - Disable to set 1 and frequency will noy be clipped if that effective max-voltage on the slicon is too high.
    ///          Enable to set 0 and frequency may be clipped if that effective max-voltage on the slicon is too high. (default)
    /// Note: Mailbox encoding is reversed,0 = enable, 1 = disable.
    ///
    if ((((MailboxData & MISC_TURBO_TVB_RATIO_MASK) >> MISC_TURBO_TVB_RATIO_OFFSET) == OverClockingConfig->TvbRatioClipping) ||
        (((MailboxData & MISC_TURBO_TVB_VOLTAGE_MASK) >> MISC_TURBO_TVB_VOLTAGE_OFFSET) == OverClockingConfig->TvbVoltageOptimization) ||
        (((MailboxData & MISC_VMAX_STRESS_MASK) >> MISC_VMAX_STRESS_OFFSET) == OverClockingConfig->VmaxStress)) {
      MailboxData = (UINT32) ((MailboxData & MISC_TURBO_RING_DOWNBIN_MASK) |
                              (((~OverClockingConfig->TvbRatioClipping << MISC_TURBO_TVB_RATIO_OFFSET) & MISC_TURBO_TVB_RATIO_MASK) |
                              ((~OverClockingConfig->TvbVoltageOptimization << MISC_TURBO_TVB_VOLTAGE_OFFSET) & MISC_TURBO_TVB_VOLTAGE_MASK) |
                              ((~OverClockingConfig->VmaxStress << MISC_VMAX_STRESS_OFFSET) & MISC_VMAX_STRESS_MASK)));
      DEBUG ((DEBUG_INFO, "(OC) Updating Thermal Velocity Boost settings, RatioClipping = %X, VoltageOptimization = %X\n", OverClockingConfig->TvbRatioClipping, OverClockingConfig->TvbVoltageOptimization));
      DEBUG ((DEBUG_INFO, "(OC) Updating VmaxStress = %X\n", OverClockingConfig->VmaxStress));
      MailboxWrite (MAILBOX_TYPE_OC, OC_LIB_CMD_SET_MISC_TURBO_CONTROL, MailboxData, &MailboxStatus);
      if (MailboxStatus != EFI_SUCCESS) {
        DEBUG ((DEBUG_INFO, "(OC) Thermal Velocity Boost message failed, mailbox status = %X\n", MailboxStatus));
      }
    }
  }

  ///
  /// Check Program Per-Core HT Disable mask supported or not
  ///
  if (IsPerCoreHtDisableSupport ()) {
    CurrentPerCoreHtDisMask = 0;
    MailboxReadCommand = 0;
    MailboxWriteCommand = 0;
    ///
    /// Get PerCore HT Disable mailbox command
    ///
    OcGetPerCoreHtDisableCmd (&MailboxReadCommand, &MailboxWriteCommand);
    MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, (UINT32*) &CurrentPerCoreHtDisMask, &MailboxStatus);
    if (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS) {
      RequestedPerCoreHtDisMask = OverClockingConfig->PerCoreHtDisable;
      ///
      /// If needed, write the new per core HT disable mask
      ///
      if (RequestedPerCoreHtDisMask != CurrentPerCoreHtDisMask) {
        DEBUG ((DEBUG_INFO, "(OC) Current per-core HT Disable mask = %X\n", CurrentPerCoreHtDisMask));
        DEBUG ((DEBUG_INFO, "(OC) Requested per-core HT Disable mask = %X\n", RequestedPerCoreHtDisMask));
        MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, (UINT32) RequestedPerCoreHtDisMask, &MailboxStatus);
        if (MailboxStatus != EFI_SUCCESS) {
          DEBUG ((DEBUG_ERROR, "(OC) Per-core HT Disable command failed, mailbox status = %X\n", MailboxStatus));
        } else {
          ///
          /// We need to determine the reset type.
          /// If Disabling a core, warm reset is required
          /// If Enabling a core, a cold reset is required
          /// We will default to warm reset and check for the cold reset condition
          ///
          *ResetType |= WARM_RESET;

          //
          // Read MSR for Active Core and Thread Count.
          //
          MsrCoreThreadCountReg.Uint64 = AsmReadMsr64 (MSR_CORE_THREAD_COUNT);
          NumberOfActiveCores  = (UINT16) MsrCoreThreadCountReg.Bits.Corecount;

          ///
          /// Check if a core HT is being enabled
          ///
          for (CoreIndex = 0 ; CoreIndex < NumberOfActiveCores; CoreIndex++) {
            if ( ((CurrentPerCoreHtDisMask >> CoreIndex) & BIT0) == 1 &&
                 ((RequestedPerCoreHtDisMask >> CoreIndex) & BIT0) == 0) {
              DEBUG ((DEBUG_INFO, "(OC) Cold Reset required for Per-core HT enable flow\n"));
              *ResetType |= COLD_RESET;
            }
          }
        }
      }
    }
  }
  //
  // Programming of Core Ratio Extension Mode as per user selection
  //
  if (IsCoreRatioExtModeSupported ()) {
    MailboxReadCommand  = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_READ_OC_PERSISTENT_OVERRIDES << 8);
    MailboxWriteCommand = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_WRITE_OC_PERSISTENT_OVERRIDES << 8);

    Status = MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, &MailboxData, &MailboxStatus);
    if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
      //
      // Check the status of FULL_RANGE_MULTIPLIER_UNLOCK_EN bit
      //
      if (OverClockingConfig->CoreRatioExtensionMode != (MailboxData & FULL_RANGE_MULTIPLIER_UNLOCK_EN_BIT)) {
        DEBUG ((DEBUG_INFO, "(OC) Modifying Core Ratio Extension Mode bit as per the policy \n"));
        MailboxData ^= FULL_RANGE_MULTIPLIER_UNLOCK_EN_BIT;
        Status = MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, MailboxData, &MailboxStatus);
        if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
          // Request will take effect after warm reset.
          DEBUG ((DEBUG_INFO, "(OC) Issuing Warm Reset for the Mode change\n"));
          *ResetType |= WARM_RESET;
        } else {
          DEBUG ((DEBUG_ERROR, "(OC) Mailbox write command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
        }
      }
    } else {
      DEBUG ((DEBUG_ERROR, "(OC) Mailbox Read command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
    }
  }
  return Status;
}

/**
  Initializes CPU domain voltage settings for overclocking.

  @param[in] OverClockingConfig      Pointer to CPU Overclocking Policy instance

  @retval EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
CpuOcInitVoltageSettings (
  IN OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig
  )
{
  EFI_STATUS              Status;
  OC_CAPABILITIES_ITEM    OcCaps;
  VOLTAGE_FREQUENCY_ITEM  CurrentVfItem;
  VOLTAGE_FREQUENCY_ITEM  RequestedVfItem;
  UINT32                  LibStatus;
  UINT8                   DomainId;
  UINT8                   MinDomainId;
  UINT8                   MaxDomainId;
  UINT8                   VfPointIndex;
  UINT8                   CoreVfPointCount;
  WDT_PPI                 *WdtPei;
  UINT8                   RingVfPointCount;

  MinDomainId = OC_LIB_DOMAIN_ID_DDR;
  MaxDomainId = OC_LIB_DOMAIN_ID_L2_ATOM;
  Status = EFI_SUCCESS;
  VfPointIndex = 0;
  CoreVfPointCount = 0;
  RingVfPointCount = 0;
  WdtPei = NULL;

  DEBUG((DEBUG_INFO, "(OC) CpuOcInitVoltageSettings Start \n"));
  ///
  /// We will loop on the CPU domains to manage the voltage/frequency settings
  ///
  for (DomainId = MinDomainId; DomainId < MaxDomainId; DomainId++) {
    ///
    /// Only IA_CORE and RING is valid for CPU Core
    ///
    if ((DomainId == OC_LIB_DOMAIN_ID_IA_CORE) || (DomainId == OC_LIB_DOMAIN_ID_RING) || (DomainId == OC_LIB_DOMAIN_ID_L2_ATOM)) {
      ///
      /// Get OC Capabilities of the domain
      ///
      ZeroMem (&OcCaps, sizeof (OcCaps));
      OcCaps.DomainId = DomainId;
      Status = GetOcCapabilities (&OcCaps, &LibStatus);
      if (LibStatus == OC_LIB_COMPLETION_CODE_SUCCESS) {
        ///
        /// If any OC is supported on this domain, then proceed
        ///
        if (OcCaps.RatioOcSupported || OcCaps.VoltageOverridesSupported || OcCaps.VoltageOffsetSupported) {
          //
          // Locate WDT_PPI (ICC WDT PPI)
          //
          Status = PeiServicesLocatePpi (
                     &gWdtPpiGuid,
                     0,
                     NULL,
                     (VOID **) &WdtPei
                     );
          if (EFI_ERROR (Status)) {
            return Status;
          }

          ///
          /// Need to populate the user requested settings from the Policy
          /// to determine if OC changes are desired.
          ///
          if ((DomainId == OC_LIB_DOMAIN_ID_IA_CORE || DomainId == OC_LIB_DOMAIN_ID_RING) && OcCaps.RatioOcSupported == TRUE) {
            ZeroMem (&CurrentVfItem, sizeof (CurrentVfItem));
            CurrentVfItem.DomainId = DomainId;
            ///
            /// Initialize the supported VfPointCount & each VF point ratio.
            ///
            for (VfPointIndex = 0; VfPointIndex < CPU_OC_MAX_VF_POINTS; VfPointIndex++) {
              CurrentVfItem.VfSettings.VfPointIndex = VfPointIndex + 1;
              Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
              if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
                break;
              }
              if (DomainId == OC_LIB_DOMAIN_ID_IA_CORE) {
                CoreVfPointCount++;
                ///
                /// Initialize each supported VF point ratio.
                ///
                OverClockingConfig->CoreVfPointRatio[VfPointIndex] = CurrentVfItem.VfSettings.MaxOcRatio;
              } else if (DomainId == OC_LIB_DOMAIN_ID_RING) {
                RingVfPointCount++;
                ///
                /// Initialize each supported VF point ratio.
                ///
                OverClockingConfig->RingVfPointRatio[VfPointIndex] = CurrentVfItem.VfSettings.MaxOcRatio;
              }
            }
            DEBUG ((DEBUG_INFO, "(OC) Core VF Point Count = %d\n", CoreVfPointCount));
            OverClockingConfig->CoreVfPointCount = CoreVfPointCount;

            DEBUG ((DEBUG_INFO, "(OC) Ring VF Point Count = %d\n", RingVfPointCount));
            OverClockingConfig->RingVfPointCount = RingVfPointCount;
          }

          ///
          /// Populate the user requested VfSettings struct
          ///
          ZeroMem (&CurrentVfItem, sizeof (CurrentVfItem));
          CurrentVfItem.DomainId = DomainId;
          ZeroMem (&RequestedVfItem, sizeof (RequestedVfItem));
          RequestedVfItem.DomainId = DomainId;

          if (DomainId == OC_LIB_DOMAIN_ID_IA_CORE) {
            RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OverClockingConfig->CoreVoltageMode;
            if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->CoreVoltageAdaptive;
            } else {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->CoreVoltageOverride;
            }

            if (OverClockingConfig->CoreVfPointOffsetMode == 0 && OverClockingConfig->CoreVfConfigScope == 0) {
              ///
              /// Get a copy of the current domain VfSettings from the Mailbox Library
              ///
              CurrentVfItem.VfSettings.VfPointIndex = 0;
              Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
              if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
                continue;
              }
              RequestedVfItem.VfSettings.MaxOcRatio    = (UINT8) OverClockingConfig->CoreMaxOcRatio;
              RequestedVfItem.VfSettings.VfPointIndex  = 0;
              RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->CoreVoltageOffset;

              Status = UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, WdtPei);
            } else if (OverClockingConfig->CoreVfPointOffsetMode == 1) {
              ASSERT (OverClockingConfig->CoreVfPointCount <= CPU_OC_MAX_VF_POINTS);
              for (VfPointIndex = 0; VfPointIndex < OverClockingConfig->CoreVfPointCount; VfPointIndex++) {
                ///
                /// Get a copy of the current domain VfSettings for each Vf point from the Mailbox Library
                ///
                CurrentVfItem.VfSettings.VfPointIndex = VfPointIndex + 1;
                Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
                if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
                  continue;
                }

                RequestedVfItem.VfSettings.MaxOcRatio    = CurrentVfItem.VfSettings.MaxOcRatio; ///< For info purpose, not change the current ratio.
                RequestedVfItem.VfSettings.VfPointIndex  = VfPointIndex + 1; ///< Update the VF Point Index.
                RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->CoreVfPointOffset[VfPointIndex]; ///< Update the VF point offset.

                Status = UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, WdtPei);
              }
            }
          } else if (DomainId == OC_LIB_DOMAIN_ID_RING) {
            RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OverClockingConfig->RingVoltageMode;
            if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->RingVoltageAdaptive;
            } else {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->RingVoltageOverride;
            }

            if (OverClockingConfig->RingVfPointOffsetMode == 0) {
              ///
              /// Get a copy of the current domain VfSettings from the Mailbox Library
              ///
              CurrentVfItem.VfSettings.VfPointIndex = 0;
              Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
              if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
                continue;
              }
              RequestedVfItem.VfSettings.MaxOcRatio = (UINT8) OverClockingConfig->RingMaxOcRatio;
              RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->RingVoltageOffset;
              RequestedVfItem.VfSettings.VfPointIndex  = 0;

              Status = UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, WdtPei);
            } else if (OverClockingConfig->RingVfPointOffsetMode == 1) {
              ASSERT (OverClockingConfig->RingVfPointCount <= CPU_OC_MAX_VF_POINTS);
              for (VfPointIndex = 0; VfPointIndex < OverClockingConfig->RingVfPointCount; VfPointIndex++) {
                ///
                /// Get a copy of the current domain VfSettings for each Vf point from the Mailbox Library
                ///
                CurrentVfItem.VfSettings.VfPointIndex = VfPointIndex + 1;
                Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
                if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
                  continue;
                }
                RequestedVfItem.VfSettings.MaxOcRatio    = CurrentVfItem.VfSettings.MaxOcRatio; ///< For info purpose, not change the current ratio.
                RequestedVfItem.VfSettings.VfPointIndex  = VfPointIndex + 1; ///< Update the VF Point Index.
                RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->RingVfPointOffset[VfPointIndex]; ///< Update the VF point offset.

                Status = UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, WdtPei);
              }
            }
          } else if (IsAtomCoreOcSupport () && DomainId == OC_LIB_DOMAIN_ID_L2_ATOM) {
            ///
            /// Get a copy of the current domain VfSettings from the Mailbox Library
            ///
            CurrentVfItem.VfSettings.VfPointIndex = 0;
            Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
            if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
              continue;
            }

            RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OverClockingConfig->AtomVoltageMode;
            if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->AtomVoltageAdaptive;
            } else {
              RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->AtomVoltageOverride;
            }

            RequestedVfItem.VfSettings.MaxOcRatio = (UINT8) OverClockingConfig->AtomMaxOcRatio;
            RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->AtomVoltageOffset;

            Status = UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, WdtPei);
          }
        }
      } else {
        DEBUG ((DEBUG_ERROR, "(OC) GetOcCapabilities message failed. Library Status = %X, Domain = %X\n", LibStatus, DomainId));
      }
    }
  }
  return Status;
}

/**
  Initializes PVD Ratio Threshold for all domains.

  @param[in] OverClockingConfig      Pointer to CPU Overclocking Policy instance
  @param[out] ResetType              Pointer to CPU reset type to indicate which reset should be performed

  @retval EFI_SUCCESS
  @retval EFI_INVALID_PARAMETER      If user input if out of range.
**/
EFI_STATUS
EFIAPI
PvdRatioInit (
  IN OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig,
  OUT CPU_RESET_TYPE *ResetType
  )
{
  EFI_STATUS          Status;
  UINT32              MailboxReadCommand;
  UINT32              MailboxWriteCommand;
  UINT32              MailboxData;
  UINT32              MailboxStatus;

  DEBUG ((DEBUG_INFO, "(OC) PvdRatioInit \n"));

  if (OverClockingConfig->PvdRatioThreshold == 0) {
    DEBUG ((DEBUG_INFO, "(OC) Auto/HW Default mode is selected for the Pvd Ratio Threshold \n"));
    return EFI_SUCCESS;
  }
  if ((OverClockingConfig->PvdRatioThreshold < PVD_RATIO_THRESHOLD_MIN) && (OverClockingConfig->PvdRatioThreshold > PVD_RATIO_THRESHOLD_MAX)) {
    DEBUG ((DEBUG_ERROR, "(OC) Invalid input for Pvd Ratio Threshold, Valid Range is 1 to 40.\n"));
    return EFI_INVALID_PARAMETER;
  }
  MailboxReadCommand  = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_READ_PVD_RATIO_THRESHOLD_OVERRIDE << 8);
  MailboxWriteCommand = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_WRITE_PVD_RATIO_THRESHOLD_OVERRIDE << 8);

  Status = MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, &MailboxData, &MailboxStatus);
  if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
    //
    // Check the current value of threshold
    //
    DEBUG ((DEBUG_INFO, "(OC) Current PVD Ratio Threshold value is %d \n", (MailboxData & PVD_RATIO_THRESHOLD_MASK)));
    if (OverClockingConfig->PvdRatioThreshold != (MailboxData & PVD_RATIO_THRESHOLD_MASK)) {
      DEBUG ((DEBUG_INFO, "(OC) Modifying PVD Ratio Threshold value as per the policy \n"));
      MailboxData = (UINT32) OverClockingConfig->PvdRatioThreshold;
      Status = MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, MailboxData, &MailboxStatus);
      if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
        // Request will take effect after warm reset.
        DEBUG ((DEBUG_INFO, "(OC) Issuing Warm Reset for the PVD Ratio change\n"));
        *ResetType |= WARM_RESET;
      } else {
        DEBUG ((DEBUG_ERROR, "(OC) Mailbox write command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
      }
    }
  } else {
    DEBUG ((DEBUG_ERROR, "(OC) Mailbox Read command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
  }
  return Status;
}

/**
  Initializes PLL Max Banding Ratio for IA domain.

  @param[in]  OverClockingConfig     Pointer to CPU Overclocking Policy instance
  @param[out] ResetType              Pointer to CPU reset type to indicate which reset should be performed

  @retval EFI_SUCCESS
  @retval EFI_INVALID_PARAMETER      If user input if out of range.
**/
EFI_STATUS
EFIAPI
PllMaxBandingRatioInit (
  IN OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig,
  OUT CPU_RESET_TYPE *ResetType
  )
{
  EFI_STATUS          Status;
  UINT32              MailboxReadCommand;
  UINT32              MailboxWriteCommand;
  UINT32              MailboxData;
  UINT32              MailboxStatus;

  DEBUG ((DEBUG_INFO, "(OC) PLL Max Banding Ratio Init \n"));

  if (OverClockingConfig->PllMaxBandingRatio == 0) {
    DEBUG ((DEBUG_INFO, "(OC) Auto/HW Default mode is selected for the PLL Max Banding Ratio \n"));
    return EFI_SUCCESS;
  }
  if ((OverClockingConfig->PllMaxBandingRatio < PLL_MAX_BANDING_RATIO_MINIMUM) && (OverClockingConfig->PllMaxBandingRatio > PLL_MAX_BANDING_RATIO_MAXIMUM)) {
    DEBUG ((DEBUG_ERROR, "(OC) Invalid input for PLL Max Banding Ratio, Valid Range is 1 to 120.\n"));
    return EFI_INVALID_PARAMETER;
  }
  MailboxReadCommand  = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_READ_PLL_MAX_BANDING_RATIO_OVERRIDE << 8);
  MailboxWriteCommand = MAILBOX_BIOS_CMD_OC_INTERFACE | (BIOS_OC_INTERFACE_SUBCMD_WRITE_PLL_MAX_BANDING_RATIO_OVERRIDE << 8);

  Status = MailboxRead (MAILBOX_TYPE_PCODE, MailboxReadCommand, &MailboxData, &MailboxStatus);
  if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
    //
    // Check the current PLL Max banding ratio value
    //
    DEBUG ((DEBUG_INFO, "(OC) Current PLL Max Banding Ratio value is %d \n", (MailboxData & PLL_MAX_BANDING_RATIO_MASK)));
    if (OverClockingConfig->PllMaxBandingRatio != (MailboxData & PLL_MAX_BANDING_RATIO_MASK)) {
      DEBUG ((DEBUG_INFO, "(OC) Modifying PLL Max Banding Ratio value as per the policy \n"));
      MailboxData = (UINT32) OverClockingConfig->PllMaxBandingRatio;
      Status = MailboxWrite (MAILBOX_TYPE_PCODE, MailboxWriteCommand, MailboxData, &MailboxStatus);
      if ((Status == EFI_SUCCESS) && (MailboxStatus == PCODE_MAILBOX_CC_SUCCESS)) {
        DEBUG ((DEBUG_INFO, "(OC) Issuing Warm Reset for the PLL Max Banding Ratio\n"));
        *ResetType |= WARM_RESET;
      } else {
        DEBUG ((DEBUG_ERROR, "(OC) Mailbox write command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
      }
    }
  } else {
    DEBUG ((DEBUG_ERROR, "(OC) Mailbox Read command failed. MailboxStatus = %x, Mailbox command return status %x \n", MailboxStatus, Status));
  }
  return Status;
}

/**
  Initializes pre-memory Overclocking settings in the processor.

  @param[in] OverclockingtConfig      Pointer to Policy protocol instance

  @retval EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
CpuOcInitPreMem (
  IN SI_PREMEM_POLICY_PPI *SiPreMemPolicyPpi
  )
{
  EFI_STATUS    Status;
  OVERCLOCKING_PREMEM_CONFIG *OverClockingConfig;
  CPU_RESET_TYPE             ResetType;

  DEBUG((DEBUG_INFO, "(OC) CpuOcInitPreMem Start \n"));
  PostCode (0xC26);

  ResetType = NO_RESET;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gOverclockingPreMemConfigGuid, (VOID *) &OverClockingConfig);
  ASSERT_EFI_ERROR (Status);

  ///
  /// Check for Overclocking support
  ///
  if (OverClockingConfig->OcSupport == 0) {
    DEBUG ((DEBUG_INFO, "(OC) Overclocking is disabled. Bypassing CPU core overclocking flow.\n"));
    return EFI_SUCCESS;
  }

  ///
  /// Configure Ring related settings
  ///
  Status = CpuOcInitRingSettings (OverClockingConfig);

  ///
  /// Configure Core related settings
  ///
  if (IsPllMaxBandingRatioSupported ()) {
    Status = PllMaxBandingRatioInit (OverClockingConfig, &ResetType);
  }

  ///
  /// Configure Core related settings
  ///
  Status = CpuOcInitCoreSettings (OverClockingConfig, &ResetType);

  ///
  /// Configure OC voltage settings
  ///
  Status = CpuOcInitVoltageSettings (OverClockingConfig);

  ///
  /// Configure PVD Ratio Threshold for all domains
  ///
  if (IsPvdRatioThresholdSupported ()) {
    Status = PvdRatioInit (OverClockingConfig, &ResetType);
  }

  ///
  /// Perform reset if required by oc programming flows
  ///
  if (ResetType != NO_RESET) {
    DEBUG ((DEBUG_INFO, "(OC) Perform Reset, type = %X\n", ResetType));
    DEBUG ((DEBUG_INFO, "CpuOcInit Reset \n"));
    PostCode (0xC27);
    PerformWarmOrColdReset (ResetType);
  }

  DEBUG((DEBUG_INFO, "CpuOcInitPreMem End\n"));
  return Status;
}

/**
  Per-Core Voltage & Frequency Settings.

  @param[in] Buffer - A pointer to a buffer used to OC premem config data.
**/
STATIC
VOID
PerCoreVoltageFrequencySetting (
  IN VOID  *Buffer
  )
{
  OVERCLOCKING_PREMEM_CONFIG   *OverClockingConfig;
  VOLTAGE_FREQUENCY_ITEM       CurrentVfItem;
  VOLTAGE_FREQUENCY_ITEM       RequestedVfItem;
  EFI_STATUS                   Status;
  UINT32                       LibStatus;
  STATIC UINT8                 CoreIndex = 0;

  OverClockingConfig = (OVERCLOCKING_PREMEM_CONFIG *) Buffer;

  if (IsSecondaryThread ()) {
    return;
  }

  //
  // Get the current Voltage & Frequency item.
  //
  ZeroMem (&CurrentVfItem, sizeof (CurrentVfItem));
  CurrentVfItem.DomainId = OC_LIB_DOMAIN_ID_IA_CORE;
  CurrentVfItem.VfSettings.VfPointIndex = 0;
  Status = GetVoltageFrequencyItem (&CurrentVfItem, &LibStatus);
  if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
    goto ON_EXIT;
  }

  //
  // Skip the duplicated setting.
  //
  if (CurrentVfItem.VfSettings.VoltageOffset == OverClockingConfig->PerCoreVoltageOffset1[CoreIndex]) {
    goto ON_EXIT;
  }

  //
  // Populate the user requested Voltage & Frequency item.
  //
  ZeroMem (&RequestedVfItem, sizeof (RequestedVfItem));
  RequestedVfItem.DomainId = OC_LIB_DOMAIN_ID_IA_CORE;
  RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OverClockingConfig->CoreVoltageMode;
  if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
    RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->CoreVoltageAdaptive;
  } else {
    RequestedVfItem.VfSettings.VoltageTarget = OverClockingConfig->CoreVoltageOverride;
  }
  RequestedVfItem.VfSettings.MaxOcRatio    = (UINT8) OverClockingConfig->CoreMaxOcRatio;
  RequestedVfItem.VfSettings.VfPointIndex  = 0;
  RequestedVfItem.VfSettings.VoltageOffset = OverClockingConfig->PerCoreVoltageOffset1[CoreIndex];

  //
  // Update existing OC Voltage & Frequency item to the requested OC configuration.
  //
  if (IsBsp ()) {
    DEBUG ((DEBUG_INFO, "(OC) Update Per-Core Voltage & Frequency offset...\n"));
  }

  UpdateVoltageFrequencyItem (&CurrentVfItem, &RequestedVfItem, NULL);

  //
  // The setting data will be lost during COLD_RESET.
  // So, here, WARM_RESET for the update of Voltage & Frequency to take effect.
  //
  mResetType |= WARM_RESET;

ON_EXIT:
  CoreIndex ++;
  return;
}

/**
  Initializes post-memory Overclocking settings in the processor.

  @param[in] PeiServices              Pointer to PEI Services Table
  @param[in] OverclockingtConfig      Pointer to Policy protocol instance
  @param[in] MpServicesPpi            Pointer to this instance of the MpServices.

  @retval EFI_SUCCESS
**/
EFI_STATUS
EFIAPI
CpuOcInitPostMem (
  IN CONST EFI_PEI_SERVICES       **PeiServices,
  IN OVERCLOCKING_PREMEM_CONFIG   *OverClockingConfig,
  IN EFI_PEI_MP_SERVICES_PPI      *MpServicesPpi
  )
{
  EFI_STATUS                   Status;
  OC_CAPABILITIES_ITEM         OcCaps;
  UINT32                       LibStatus;
  UINT32                       MiscGlobalConfigData;

  Status = EFI_SUCCESS;

  DEBUG((DEBUG_INFO, "(OC) CpuOcInitPostMem Start \n"));
  if (OverClockingConfig == NULL || MpServicesPpi == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  //
  // Per CPU Core OC V/F adjustment if OC is supported and in Legacy Mode.
  //
  if (OverClockingConfig->OcSupport == 1 && OverClockingConfig->CoreVfPointOffsetMode == 0 && OverClockingConfig->CoreVfConfigScope == 1) {
    ZeroMem (&OcCaps, sizeof (OcCaps));
    OcCaps.DomainId = OC_LIB_DOMAIN_ID_IA_CORE;
    GetOcCapabilities (&OcCaps, &LibStatus);
    if (LibStatus == OC_LIB_COMPLETION_CODE_SUCCESS && (OcCaps.RatioOcSupported || OcCaps.VoltageOverridesSupported || OcCaps.VoltageOffsetSupported)) {
      mResetType = NO_RESET;

      ///
      /// Program MISC CONFIG (commands 0x14 and 0x15) to allow per-core V/F setting.
      ///
      Status = MailboxRead (MAILBOX_TYPE_OC, OC_LIB_CMD_GET_MISC_GLOBAL_CONFIG, &MiscGlobalConfigData, &LibStatus);
      if ((Status == EFI_SUCCESS) && (LibStatus == PCODE_MAILBOX_CC_SUCCESS) && ((MiscGlobalConfigData & MISC_GLOBAL_PER_CORE_VOLTAGE_MASK) >> MISC_GLOBAL_PER_CORE_VOLTAGE_OFFSET) == 0) {
        MiscGlobalConfigData |= (UINT32) (OverClockingConfig->CoreVfConfigScope << MISC_GLOBAL_PER_CORE_VOLTAGE_OFFSET);
        MailboxWrite (MAILBOX_TYPE_OC, OC_LIB_CMD_SET_MISC_GLOBAL_CONFIG, MiscGlobalConfigData, &LibStatus);
        if (LibStatus != PCODE_MAILBOX_CC_SUCCESS) {
          DEBUG ((DEBUG_INFO, "(OC) Update MISC CONFIG setting failed, mailbox status = %X\n", LibStatus));
          return EFI_NOT_READY;
        }
      }

      //
      // Per-core V/F setting via MP service.
      //
      PerCoreVoltageFrequencySetting (OverClockingConfig);
      MpServicesPpi->StartupAllAPs (
                        PeiServices,
                        MpServicesPpi,
                        (EFI_AP_PROCEDURE) PerCoreVoltageFrequencySetting,
                        TRUE,
                        0,
                        OverClockingConfig
                        );
      if (mResetType != NO_RESET) {
        DEBUG ((DEBUG_INFO, "(OC) Reset for per-core OC V/F adjustment...\n"));
        PerformWarmOrColdReset (mResetType);
      }
    }
  }

  return Status;
}
/**
  This function will perform the BCLK warm reset overclocking flow.

  @param[in] VOID

  @retval EFI_SUCCESS          Function successfully executed.

  Appropriate failure code on error.
**/
EFI_STATUS
EFIAPI
PerformBclkOcFlow (
  VOID
  )
{
  EFI_STATUS        Status;
  WDT_PPI           *WdtPei;
  UINT8             WarmResetRequired;
  UINT8             WdtTimeout;

  Status = EFI_SUCCESS;
  WarmResetRequired = FALSE;
  WdtTimeout = FALSE;

  //
  // Locate WDT_PPI (ICC WDT PPI)
  //
  Status = PeiServicesLocatePpi (
             &gWdtPpiGuid,
             0,
             NULL,
             (VOID **) &WdtPei
             );
  ASSERT_EFI_ERROR (Status);

  //
  // Check for WDT timeout on previous boot
  //
  WdtTimeout = WdtPei->CheckStatus();

  //
  // If no WDT timeout, ramp BCLK, otherwise, continue boot to recover.
  //
  if (WdtTimeout == FALSE) {

    Status = PeiHeciIccBclkMsg (&WarmResetRequired);
    if (EFI_ERROR (Status)) {
      DEBUG((DEBUG_WARN, "(ICC) PeiHeciIccBclkMsg failed with Status = %X\n", Status));
      return Status;
    }
    DEBUG((DEBUG_INFO, "(ICC) PerformBclkOcFlow start.\n"));

    if (WarmResetRequired == 1) {
      DEBUG((DEBUG_INFO, "(ICC) ME FW acknowledged BCLK Ramp reset is required.\n"));

      //
      // Start the Watchdog Timer
      //
      Status = WdtPei->ReloadAndStart (60);
      ASSERT_EFI_ERROR (Status);

      //
      // Warm reset is required for BCLK frequency changes. The BCLK frequency
      // is ramped while the CPU is in reset.
      //
      DEBUG ((DEBUG_INFO, "(ICC) Performing Warm Reset for BCLK frequency change.\n"));
      WdtPei->AllowKnownReset ();
      (*GetPeiServicesTablePointer ())->ResetSystem2 (EfiResetWarm, EFI_SUCCESS, 0, NULL);
    }
  }

  DEBUG((DEBUG_INFO, "(ICC) No BCLK warm reset required.\n"));
  return Status;
}

/**
  Initializes Overclocking settings in the processor.

  @param[in]  OVERCLOCKING_PREMEM_CONFIG  OcConfig

  @retval EFI_SUCCESS
**/
EFI_STATUS
SaOcInit (
  IN   OVERCLOCKING_PREMEM_CONFIG  *OcConfig
  )
{
  EFI_STATUS    Status;
  OC_CAPABILITIES_ITEM OcCaps;
  VOLTAGE_FREQUENCY_ITEM CurrentVfItem;
  VOLTAGE_FREQUENCY_ITEM RequestedVfItem;
  UINT32      LibStatus;
  UINT8       DomainId;
  BOOLEAN     VfUpdateNeeded;
  WDT_PPI     *gWdtPei;
  UINT32      CurrentRealtimeMemory;
  UINT32      MailboxType;
  UINT32      MailboxReadCommand;
  UINT32      MailboxWriteCommand;
  UINT32      MailboxData;

  LibStatus = 0;
  VfUpdateNeeded = FALSE;
  MailboxData = 0;

  DEBUG((DEBUG_INFO, "(OC) SaOcInit Start \n"));

  if (OcConfig->OcSupport == FALSE) {
    ///
    /// Overclocking is disabled
    ///
    DEBUG ((DEBUG_INFO, "(OC) Overclocking is disabled. Bypassing SA overclocking flow.\n"));
    return EFI_SUCCESS;
  }

  Status = EFI_SUCCESS;
  ZeroMem (&CurrentVfItem,sizeof (CurrentVfItem));
  ZeroMem (&RequestedVfItem,sizeof (RequestedVfItem));

  //
  // Locate WDT_PPI (ICC WDT PPI)
  //
  Status = PeiServicesLocatePpi (
             &gWdtPpiGuid,
             0,
             NULL,
             (VOID **) &gWdtPei
             );
  ASSERT_EFI_ERROR (Status);

  ///
  /// Update Realtime Memory Timings if needed
  ///
  CurrentRealtimeMemory = 0;
  DEBUG ((DEBUG_INFO, "(OC) Requested Realtime Memory Timing = %X\n", OcConfig->RealtimeMemoryTiming));
  OcGetRealtimeMemoryTimingCmd (&MailboxType, &MailboxReadCommand, &MailboxWriteCommand);
  MailboxRead (MailboxType, MailboxReadCommand, &CurrentRealtimeMemory, &LibStatus);
  if (MailboxType == MAILBOX_TYPE_OC) {
    if (OcConfig->RealtimeMemoryTiming != CurrentRealtimeMemory) {
      DEBUG ((DEBUG_INFO, "(OC) Current Realtime Memory Timing = %X\n", CurrentRealtimeMemory));
      MailboxWrite (MailboxType, MailboxWriteCommand, OcConfig->RealtimeMemoryTiming, &LibStatus);
      if (LibStatus != EFI_SUCCESS) {
        DEBUG ((DEBUG_INFO, "(OC) Set Realtime Memory Timing Status failed, mailbox status = %X\n", LibStatus));
      }
    }
  } else {
    if (OcConfig->RealtimeMemoryTiming != ((CurrentRealtimeMemory & OC_MISC_CFG_MEM_REALTIME_CHG_MASK) >> 1)) {
      MailboxData = CurrentRealtimeMemory;
      DEBUG ((DEBUG_INFO, "(PCODE OC) Current Realtime Memory Timing = %X\n", CurrentRealtimeMemory));
      MailboxData &= (UINT32)~OC_MISC_CFG_MEM_REALTIME_CHG_MASK;
      MailboxData |= (OcConfig->RealtimeMemoryTiming << 1);
      MailboxWrite (MailboxType, MailboxWriteCommand, MailboxData, &LibStatus);
      if (LibStatus != EFI_SUCCESS) {
        DEBUG ((DEBUG_INFO, "(PCODE OC) Set Realtime Memory Timing Status failed, mailbox status = %X\n", LibStatus));
      }
    }
  }

  ///
  /// We will loop on the CPU domains to manage the voltage/frequency settings
  ///
  for (DomainId = OC_LIB_DOMAIN_ID_GT; DomainId <= OC_LIB_DOMAIN_ID_SYSTEM_AGENT; DomainId++) {
    ///
    /// Only GT, Uncore, IOA, and IOD are valid for System Agent
    ///
    if (DomainId != OC_LIB_DOMAIN_ID_RING) {
      ///
      /// Get OC Capabilities of the domain
      ///
      ZeroMem (&OcCaps,sizeof (OcCaps));
      OcCaps.DomainId = DomainId;
      Status = GetOcCapabilities (&OcCaps,&LibStatus);

      if (LibStatus == OC_LIB_COMPLETION_CODE_SUCCESS) {
        ///
        /// If any OC is supported on this domain, then proceed
        ///
        if (OcCaps.RatioOcSupported || OcCaps.VoltageOverridesSupported || OcCaps.VoltageOffsetSupported) {
          ///
          /// Need to populate the user requested settings from the policy
          /// to determine if OC changes are desired.
          ///
          ZeroMem (&CurrentVfItem,sizeof (CurrentVfItem));
          CurrentVfItem.DomainId = DomainId;

          ///
          /// Get a copy of the current domain VfSettings from the Mailbox Library
          ///
          Status = GetVoltageFrequencyItem (&CurrentVfItem,&LibStatus);
          if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
            continue;
          }

          ///
          /// Populate the user requested VfSettings struct
          ///
          ZeroMem (&RequestedVfItem,sizeof (RequestedVfItem));
          RequestedVfItem.DomainId = DomainId;
          switch (DomainId) {
            case OC_LIB_DOMAIN_ID_GT:
              RequestedVfItem.VfSettings.MaxOcRatio = (UINT8) OcConfig->GtMaxOcRatio;

              ///
              /// VoltageTarget has 2 uses and we need to update the target based
              /// on the voltagemode requested
              ///
              RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OcConfig->GtVoltageMode;
              if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
                RequestedVfItem.VfSettings.VoltageTarget = OcConfig->GtExtraTurboVoltage;
              }
              else {
                RequestedVfItem.VfSettings.VoltageTarget = OcConfig->GtVoltageOverride;
              }
              RequestedVfItem.VfSettings.VoltageOffset = OcConfig->GtVoltageOffset;
              break;

            case OC_LIB_DOMAIN_ID_SYSTEM_AGENT:
              ///
              /// VoltageTarget has 2 uses and we need to update the target based
              /// on the voltagemode requested
              ///
              RequestedVfItem.VfSettings.VoltageTargetMode = (UINT8) OcConfig->SaVoltageMode;
              if (RequestedVfItem.VfSettings.VoltageTargetMode == OC_LIB_OFFSET_ADAPTIVE) {
                RequestedVfItem.VfSettings.VoltageTarget = OcConfig->SaExtraTurboVoltage;
              } else {
                RequestedVfItem.VfSettings.VoltageTarget = OcConfig->SaVoltageOverride;
              }
              RequestedVfItem.VfSettings.VoltageOffset = OcConfig->SaVoltageOffset;
              break;
          }
          VfUpdateNeeded = (BOOLEAN) CompareMem ((VOID*)&RequestedVfItem,(VOID*)&CurrentVfItem,sizeof (VOLTAGE_FREQUENCY_ITEM));

          if (VfUpdateNeeded) {
            VfUpdateNeeded = FALSE;

            ///
            /// Arm watchdog timer for OC changes
            ///
            Status = gWdtPei->ReloadAndStart (WDT_TIMEOUT_BETWEEN_PEI_DXE);

            ///
            /// Need to update the requested voltage/frequency values
            ///
            DEBUG ((DEBUG_INFO, "(OC) Set Voltage Frequency for Domain = %X\n", DomainId));
            DEBUG ((DEBUG_INFO, "(OC) RequestedVfItem.VfSettings.MaxOcRatio     = %X\n", RequestedVfItem.VfSettings.MaxOcRatio));
            DEBUG ((DEBUG_INFO, "(OC) RequestedVfItem.VfSettings.TargetMode     = %X\n", RequestedVfItem.VfSettings.VoltageTargetMode));
            DEBUG ((DEBUG_INFO, "(OC) RequestedVfItem.VfSettings.VoltageTarget  = %X\n", RequestedVfItem.VfSettings.VoltageTarget));
            DEBUG ((DEBUG_INFO, "(OC) RequestedVfItem.VfSettings.VoltageOffset  = %X\n", RequestedVfItem.VfSettings.VoltageOffset));
            DEBUG ((DEBUG_INFO, "(OC) CurrentVfItem.VfSettings.MaxOcRatio       = %X\n", CurrentVfItem.VfSettings.MaxOcRatio));
            DEBUG ((DEBUG_INFO, "(OC) CurrentVfItem.VfSettings.TargetMode       = %X\n", CurrentVfItem.VfSettings.VoltageTargetMode));
            DEBUG ((DEBUG_INFO, "(OC) CurrentVfItem.VfSettings.VoltageTarget    = %X\n", CurrentVfItem.VfSettings.VoltageTarget));
            DEBUG ((DEBUG_INFO, "(OC) CurrentVfItem.VfSettings.VoltageOffset    = %X\n", CurrentVfItem.VfSettings.VoltageOffset));

            Status = SetVoltageFrequencyItem (RequestedVfItem,&LibStatus);
            if ((Status != EFI_SUCCESS) || (LibStatus != OC_LIB_COMPLETION_CODE_SUCCESS)) {
              DEBUG ((DEBUG_WARN, "(OC) Set Voltage Frequency failed. EFI Status = %X, Library Status = %X\n", Status, LibStatus));
            } else {
              //
              // Warm reset is required for Uncore voltage change. New voltage will be applied in reset.
              //
              (*GetPeiServicesTablePointer ())->ResetSystem2 (EfiResetWarm, EFI_SUCCESS, 0, NULL);
            }
          }
        }
        else {
          DEBUG ((DEBUG_INFO, "(OC) No OC support for this Domain = %X\n", DomainId));
        }
      }
      else {
        DEBUG ((DEBUG_WARN, "(OC) GetOcCapabilities message failed. Library Status = %X, Domain = %X\n", LibStatus, DomainId));
      }
    }
  }

  Status = PerformBclkOcFlow();
  DEBUG((DEBUG_INFO, "(ICC) PerformBclkOcFlow status = %X.\n", Status));

  return Status;
}
