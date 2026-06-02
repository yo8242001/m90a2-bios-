/** @file
  This file updates voltage regulator overrides and  programs Fivr Rfi settings.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2019 - 2020 Intel Corporation.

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

#include <Library/DebugLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/CpuMailboxLib.h>
#include <Library/ConfigBlockLib.h>
#include <Library/CpuPlatformLib.h>
#include <CpuAccess.h>
#include <Library/IoLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Ppi/SiPolicy.h>
#include <Register/Cpuid.h>
#include <Library/PeiPmcPrivateLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/VoltageRegulatorDomains.h>
#include <Library/VoltageRegulatorCommands.h>
#include <Library/PeiVrLib.h>
#include <Library/CpuInfoFruLib.h>

#define RICHTEK_VENDOR_ID 0x1E

GLOBAL_REMOVE_IF_UNREFERENCED CPU_VR_OVERRIDE_TABLE mCpuVrOverrideTable[] = {
///
/// Cpu Identifier                   IaIccMax GtIccMax SaIccMax  IaTdc     GtTdc   SaTdc   IaAcLL     IaDcLL      GtAcLL     GtDcLL      SaAcLL      SaDcLL
///                                   1/4A     1/4A     1/4A      1/8A    1/8A    1/8A    1/100 mOhm  1/100 mOhm  1/100 mOhm 1/100 mOhm  1/100 mOhm  1/100 mOhm
  { EnumCmlS35Watt22CpuId,            55*4,    35*4,    11*4,     25*8,    28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS58Watt22CpuId,            60*4,    35*4,    11*4,     38*8,    28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS35Watt42CpuId,            65*4,    35*4,    11*4,     42*8,    28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS65Watt42CpuId,           102*4,    35*4,    11*4,     68*8,    28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS35Watt62CpuId,           104*4,    35*4,    11*4,     74*8,    28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS65Watt62CpuId,           140*4,    35*4,    11*4,     104*8,   28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS80Watt62CpuId,           140*4,    35*4,    11*4,     104*8,   28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS125Watt62CpuId,          140*4,    35*4,    11*4,     132*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS35Watt82CpuId,           140*4,    35*4,    11*4,     100*8,   28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS65Watt82CpuId,           210*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS80Watt82CpuId,           210*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS125Watt82CpuId,          245*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS35Watt102CpuId,          140*4,    35*4,    11*4,     100*8,   28*8,  10*8,    170,       170,        400,       400,        1030,       1030},
  { EnumCmlS65Watt102CpuId,          210*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS80Watt102CpuId,          210*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumCmlS125Watt102CpuId,         245*4,    35*4,    11*4,     175*8,   28*8,  10*8,    110,       110,        400,       400,        1030,       1030},
  { EnumRklU15Watt61CpuId,            88*4,    35*4,    10*4,      64*8,   25*8,   8*5,    180,       180,        310,       310,        1030,       1030},
  { EnumRklS35Watt81CpuId,           140*4,    54*4,    22*4,     100*8,   46*8,  18*8,    170,       170,        400,       400,        1030,       1030},
  { EnumRklS65Watt81CpuId,           245*4,    54*4,    22*4,     175*8,   46*8,  18*8,    110,       110,        400,       400,        1030,       1030},
  { EnumRklS80Watt81CpuId,           245*4,    54*4,    22*4,     175*8,   46*8,  18*8,    110,       110,        400,       400,        1030,       1030},
  { EnumRklS125Watt81CpuId,          245*4,    55*4,    22*4,     185*8,   46*8,  18*8,    110,       110,        400,       400,        1030,       1030},
  { EnumRklS35Watt61CpuId,           105*4,    35*4,    22*4,      78*8,   29*8,  18*8,    170,       110,        400,       400,        1030,       1030},
  { EnumRklS65Watt61CpuId,           175*4,    54*4,    22*4,     117*8,   46*8,  18*8,    170,       110,        400,       400,        1030,       1030},
  { EnumRklS80Watt61CpuId,           175*4,    54*4,    22*4,     117*8,   46*8,  18*8,    170,       110,        400,       400,        1030,       1030},
  { EnumRklS125Watt61CpuId,          245*4,    55*4,    22*4,     185*8,   46*8,  18*8,    110,       110,        400,       400,        1030,       1030}
};

/**
  Updates the Vr Config block with Intel default override values if needed

  @param[in]  CpuPowerMgmtVrConfig       CPU Power Management VR Config Block
  @param[in]  SelectedCtdpLevel          Ctdp Level Selected in BIOS
  @param[out] OverrideIccMax             Override IccMax setting
  @param[out] OverrideTdcCurrentLimit    Override TdcCurrentLimit setting
  @param[out] OverrideTdcEnable          Override TdcEnable setting
  @param[out] OverrideAcLoadline         Override AcLoadline setting
  @param[out] OverrideDcLoadline         Override DcLoadline setting
**/
VOID
UpdateVrOverrides (
  IN  CPU_POWER_MGMT_VR_CONFIG *CpuPowerMgmtVrConfig,
  IN  UINT16                   SelectedCtdpLevel,
  OUT UINT16                   *OverrideIccMax,
  OUT UINT16                   *OverrideTdcCurrentLimit,
  OUT UINT8                    *OverrideTdcEnable,
  OUT UINT16                   *OverrideAcLoadline,
  OUT UINT16                   *OverrideDcLoadline
  )
{
  UINTN                       TableIndex;
  UINTN                       NoOfOverrides;
  CPU_VR_OVERRIDE_TABLE       *VrOverrideTable;
  CPU_IDENTIFIER              CpuIdentifier;
  CPU_SKU                     CpuSku;

  if ((CpuPowerMgmtVrConfig == NULL) || (OverrideIccMax == NULL) || (OverrideTdcCurrentLimit == NULL) ||
      (OverrideTdcEnable == NULL) || (OverrideAcLoadline == NULL) || (OverrideDcLoadline == NULL))
  {
    ASSERT (FALSE);
    return;
  }

  VrOverrideTable = mCpuVrOverrideTable;
  NoOfOverrides = 0;

  ///
  /// Get CpuIdentifier to identify which set of VR values we need to override
  ///
  DEBUG ((DEBUG_INFO, "VR: SelectedCtdpLevel = %X\n", SelectedCtdpLevel));
  CpuIdentifier = GetCpuIdentifierWithCtdp (SelectedCtdpLevel);
  DEBUG ((DEBUG_INFO, "VR: Cpu Identifier = %X\n", CpuIdentifier));
  if (CpuIdentifier == EnumUnknownCpuId) {
    DEBUG ((DEBUG_ERROR, "VR: Unknown Cpu Identifier, bypassing VR overrides.\n"));
    return;
  }

  ///
  /// Update Cpu Identifier based on VrPowerDeliveryDesign, Applicable to Desktop CPU's only
  ///
  CpuSku = GetCpuSku ();
  if ((CpuSku == EnumCpuHalo) || (CpuSku == EnumCpuTrad)) {
    if (CpuPowerMgmtVrConfig->VrPowerDeliveryDesign != 0) {
      ///
      /// This field is required to be non-zero.
      /// Used to communicate the power delivery design of the board.
      /// The VR override code traditionally looked at the CPU sku to determine the default VR
      /// override values. However, the RKL-S platforms require different VR values based on the
      /// board power delivery design. This is due to CPU socket compatibility across different board
      /// designs. Without this field populated, the system may experience VR OCP shutdowns, hangs,
      /// thermal and performance loss.
      ///
      CpuIdentifier = CpuPowerMgmtVrConfig->VrPowerDeliveryDesign;
    } else {
      DEBUG ((DEBUG_ERROR, "VR ERROR: VrPowerDeliveryDesign is missing! VR override values may cause system instability!\n"));
    }
  }

  ///
  /// Update the VR config block with the VR override table data..
  ///
  NoOfOverrides = (sizeof (mCpuVrOverrideTable)) / (sizeof (CPU_VR_OVERRIDE_TABLE));

  for (TableIndex = 0; TableIndex < NoOfOverrides; TableIndex++, VrOverrideTable++) {
    ///
    /// If Cpu Identifier matches, then update with overrides values
    ///
    if (VrOverrideTable->CpuIdentifier == CpuIdentifier) {
      ///
      /// ICC Max Overrides. Only override default if left at 0.
      ///
      if ((CpuPowerMgmtVrConfig->IccMax[CPU_VR_DOMAIN_IA] == 0) && (VrOverrideTable->IaIccMax != 0)) {
        OverrideIccMax[CPU_VR_DOMAIN_IA] = VrOverrideTable->IaIccMax;
      }
      if ((CpuPowerMgmtVrConfig->IccMax[CPU_VR_DOMAIN_GT] == 0) && (VrOverrideTable->GtIccMax != 0)) {
        OverrideIccMax[CPU_VR_DOMAIN_GT] = VrOverrideTable->GtIccMax;
      }
      if ((CpuPowerMgmtVrConfig->IccMax[CPU_VR_DOMAIN_SA] == 0) && (VrOverrideTable->SaIccMax != 0)) {
        OverrideIccMax[CPU_VR_DOMAIN_SA] = VrOverrideTable->SaIccMax;
      }

      ///
      /// VR TDC Overrides. Only override default if left at 0.
      ///
      if ((CpuPowerMgmtVrConfig->TdcCurrentLimit[CPU_VR_DOMAIN_IA] == 0) && (VrOverrideTable->IaTdclimit != 0)) {
        OverrideTdcCurrentLimit[CPU_VR_DOMAIN_IA] = VrOverrideTable->IaTdclimit;
        OverrideTdcEnable[CPU_VR_DOMAIN_IA] = 1;
      }
      if ((CpuPowerMgmtVrConfig->TdcCurrentLimit[CPU_VR_DOMAIN_GT] == 0) && (VrOverrideTable->GtTdclimit != 0)) {
        OverrideTdcCurrentLimit[CPU_VR_DOMAIN_GT] = VrOverrideTable->GtTdclimit;
        OverrideTdcEnable[CPU_VR_DOMAIN_GT] = 1;
      }
      if ((CpuPowerMgmtVrConfig->TdcCurrentLimit[CPU_VR_DOMAIN_SA] == 0) && (VrOverrideTable->SaTdclimit != 0)) {
        OverrideTdcCurrentLimit[CPU_VR_DOMAIN_SA] = VrOverrideTable->SaTdclimit;
        OverrideTdcEnable[CPU_VR_DOMAIN_SA] = 1;
      }

      ///
      /// AC/DC Loadlines. Only override default if left at 0.
      ///
      if ((CpuPowerMgmtVrConfig->AcLoadline[CPU_VR_DOMAIN_IA] == 0) && (VrOverrideTable->IaAcLoadLine != 0)) {
        OverrideAcLoadline[CPU_VR_DOMAIN_IA] = VrOverrideTable->IaAcLoadLine;
      }
      if ((CpuPowerMgmtVrConfig->DcLoadline[CPU_VR_DOMAIN_IA] == 0) && (VrOverrideTable->IaDcLoadLine != 0)) {
        OverrideDcLoadline[CPU_VR_DOMAIN_IA] = VrOverrideTable->IaDcLoadLine;
      }
      if ((CpuPowerMgmtVrConfig->AcLoadline[CPU_VR_DOMAIN_GT] == 0)  && (VrOverrideTable->GtAcLoadLine != 0)) {
        OverrideAcLoadline[CPU_VR_DOMAIN_GT] = VrOverrideTable->GtAcLoadLine;
      }
      if ((CpuPowerMgmtVrConfig->DcLoadline[CPU_VR_DOMAIN_GT] == 0) && (VrOverrideTable->GtDcLoadLine != 0)) {
        OverrideDcLoadline[CPU_VR_DOMAIN_GT] = VrOverrideTable->GtDcLoadLine;
      }
      if ((CpuPowerMgmtVrConfig->AcLoadline[CPU_VR_DOMAIN_SA] == 0) && (VrOverrideTable->SaAcLoadLine != 0)) {
        OverrideAcLoadline[CPU_VR_DOMAIN_SA] = VrOverrideTable->SaAcLoadLine;
      }
      if ((CpuPowerMgmtVrConfig->DcLoadline[CPU_VR_DOMAIN_SA] == 0) && (VrOverrideTable->SaDcLoadLine != 0)) {
        OverrideDcLoadline[CPU_VR_DOMAIN_SA] = VrOverrideTable->SaDcLoadLine;
      }

      ///
      /// Exit loop when the correct CPU overrides have been applied.
      ///
      break;
    }
  }
}


/**
  Programs the FIVR RFI settings based on XTAL clock frequency.

  @param[IN] CpuPowerMgmtVrConfig  - CPU Power Management VR Config Block
**/
VOID
UpdateFivrRfiSettings (
  IN CPU_POWER_MGMT_VR_CONFIG *CpuPowerMgmtVrConfig
  )
{
  UINTN                       MchBar;
  UINT32                      RfiData;
  UINT32                      RegEcx;
  UINT16                      RfiValue;
  UINT16                      DoubledValue;
  UINT8                       RfiLowBits;
  UINT8                       RfiHighByte;
  UINT8                       LowOffset;
  UINT8                       HighOffset;
  UINT32                      RfiMask;
  UINT32                      SpreadSpectrumData;

  MchBar = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, R_SA_MCHBAR)) & ~BIT0;
  //
  // FIVR Spread Spectrum is programmed for PCH FIVR (PMC IPC) only and not for CPU FIVR (MMIO).
  //
  SpreadSpectrumData = 0;
  if (CpuPowerMgmtVrConfig->FivrSpectrumEnable != 0) {
    switch (CpuPowerMgmtVrConfig->FivrSpreadSpectrum) {
      case 3:
      case 8:
      case 18:
      case 28:
      case 34:
      case 39:
      case 44:
        DEBUG ((DEBUG_INFO, "EncodedSpectrum - %x\n", CpuPowerMgmtVrConfig->FivrSpreadSpectrum));
        SpreadSpectrumData |= (CpuPowerMgmtVrConfig->FivrSpreadSpectrum | B_SPREAD_SPECTRUM_ENABLE);
        break;
      default:
        DEBUG ((DEBUG_ERROR, "Unexpected Fivr Spread Spectrum value \n"));
      return;
    }
  }

  //
  // Update PCH FIVR RFI setting based on RFIControl0/EMIControl0
  // via PMC command.
  //
  PmcConfigureFivrEmiControl0 (SpreadSpectrumData);

  if (CpuPowerMgmtVrConfig->FivrRfiFrequency != 0) {
    RfiData = MmioRead32 (MchBar + R_RFI_CONTROL_0_0_0_MCHBAR_PCU);
    ///
    /// Determine XTAL clock frequency
    ///
    AsmCpuid(CPUID_TIME_STAMP_COUNTER, NULL, NULL, &RegEcx, NULL);

    ///
    /// RfiValue = Policy->RfiFreq * 100KHz * (128/ClockInKhz).
    ///
    if (RegEcx == CLOCK_FREQUENCY_19MHz) {
      //
      // RfiValue = Config->RfiFreq * 12800 / 19200.
      // RfiValue = Config->RfiFreq * 2 / 3.
      // Round to nearest by doubling before dividing by 3, then add 1 to the result and divide by 2.
      //
      DoubledValue = (CpuPowerMgmtVrConfig->FivrRfiFrequency * 4) / 3;
      RfiValue = (DoubledValue + 1) / 2;
      //
      // Set offsets and mask based on clock.
      //
      LowOffset = N_RFI_FREQ_LO_PF1_OFFSET;
      HighOffset = N_RFI_FREQ_HI_PF1_OFFSET;
      RfiMask = B_RFI_FREQ_PF1_MASK;
    } else if(RegEcx == CLOCK_FREQUENCY_24MHz) {
      //
      // RfiValue = Config->RfiFreq * 12800 / 24000.
      // RfiValue = Config->RfiFreq * 8 / 15.
      // Round to nearest by doubling before dividing by 15, then add 1 to the result and divide by 2.
      //
      DoubledValue = (CpuPowerMgmtVrConfig->FivrRfiFrequency * 16) / 15;
      RfiValue = (DoubledValue + 1) / 2;

      //
      // Set offsets and mask based on clock.
      //
      LowOffset = N_RFI_FREQ_LO_PF1_OFFSET;
      HighOffset = N_RFI_FREQ_HI_PF1_OFFSET;
      RfiMask = B_RFI_FREQ_PF1_MASK;
    } else {
      DEBUG ((DEBUG_ERROR, "Unexpected Clock Frequency! RegEcx: %d\n", RegEcx));
      return;
    }

    if (RfiValue > V_MAX_RFI_VALUE) {
      RfiValue = V_MAX_RFI_VALUE;
    }

    RfiData = (RfiData & ~RfiMask);
    RfiLowBits = (RfiValue & (BIT2 | BIT1 | BIT0));
    RfiHighByte = (UINT8) (RfiValue >> 3);
    RfiData = RfiData | (UINT32) (RfiLowBits << LowOffset);
    RfiData = RfiData | (UINT32) (RfiHighByte << HighOffset);

    //
    // Update PCH FIVR RFI setting based on RFIControl0/EMIControl0
    // via PMC command.
    //
    PmcConfigureFivrRfiControl0 (RfiData);
  }
}


/**
  Get Vr topologies which contain generation specific Vr address and bit which represents Svid Enabled/Disabled. Transferred as parameter from Fru to IP block.

  @param[IN,OUT] - VrDomainTopology - It takes VR_DOMAIN_TOPOLOGY as parameter and returns same which contains VR address and Svid Enable/Disabled.
**/
VOID
GetCpuVrTopology (
  IN OUT VR_DOMAIN_TOPOLOGY *VrDomainTopology
  )
{
  EFI_STATUS                  Status;
  UINT32                      MailboxStatus;
  UINT32                      MailboxType;
  VR_TOPOLOGY_DATA            VrTopology;
  UINTN                       VrIndex;

  ///
  /// CPU VR MSR mailbox
  ///
  MailboxType = MAILBOX_TYPE_VR_MSR;
  VrTopology.VrTopology = 0;

  ///
  /// Get CPU VR topology
  ///
  DEBUG ((DEBUG_INFO, "(MAILBOX) Mailbox Read Command = READ_VR_STRAP_CONFIG_CMD\n"));
  Status = MailboxRead (MailboxType, READ_VR_STRAP_CONFIG_CMD, (UINT32*)&VrTopology.VrTopology, &MailboxStatus);
  if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
    DEBUG ((DEBUG_ERROR, "VR: Error Reading VR topology. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
  }

  ///
  /// Print VR Topology data
  ///
  DEBUG ((DEBUG_INFO, "VR: VrTopology data = 0x%x\n", VrTopology.VrTopology));
  DEBUG ((DEBUG_INFO, "    VR Type 0 = SVID, VR Type 1 = non-SVID\n"));
  DEBUG ((DEBUG_INFO, "    SA VR Address    = 0x%x\n", VrTopology.Fields.VrSaAddress));
  DEBUG ((DEBUG_INFO, "    SA VR Type       = 0x%x\n", VrTopology.Fields.VrSaSvidType));
  DEBUG ((DEBUG_INFO, "    IA VR Address    = 0x%x\n", VrTopology.Fields.VrIaAddress));
  DEBUG ((DEBUG_INFO, "    IA VR Type       = 0x%x\n", VrTopology.Fields.VrIaSvidType));
  DEBUG ((DEBUG_INFO, "    Ring VR Address  = 0x%x\n", VrTopology.Fields.VrRingAddress));
  DEBUG ((DEBUG_INFO, "    Ring VR Type     = 0x%x\n", VrTopology.Fields.VrRingSvidType));
  DEBUG ((DEBUG_INFO, "    GT VR Address    = 0x%x\n", VrTopology.Fields.VrGtAddress));
  DEBUG ((DEBUG_INFO, "    GT VR Type       = 0x%x\n", VrTopology.Fields.VrGtSvidType));

  for (VrIndex = CPU_VR_DOMAIN_IA; VrIndex <= CPU_VR_DOMAIN_SA; VrIndex++) {
    switch (VrIndex) {

      case CPU_VR_DOMAIN_SA:
        VrDomainTopology->VrAddress[VrIndex] = (UINT8) VrTopology.Fields.VrSaAddress;
        VrDomainTopology->SvidEnabled[VrIndex] = (UINT8) (~VrTopology.Fields.VrSaSvidType) & BIT0;
        break;

      case CPU_VR_DOMAIN_IA:
        VrDomainTopology->VrAddress[VrIndex] = (UINT8) VrTopology.Fields.VrIaAddress;
        VrDomainTopology->SvidEnabled[VrIndex] = (UINT8) (((~VrTopology.Fields.VrIaSvidType) & BIT0));
        break;

      case CPU_VR_DOMAIN_GT:
        VrDomainTopology->VrAddress[VrIndex] = (UINT8) VrTopology.Fields.VrGtAddress;
        VrDomainTopology->SvidEnabled[VrIndex] = (UINT8) (((~VrTopology.Fields.VrGtSvidType) & BIT0));
        break;

      default:
        VrDomainTopology->VrAddress[VrIndex] = 0;
        VrDomainTopology->SvidEnabled[VrIndex] = 0;
        break;
    }
  }
  VrDomainTopology->MinVrIndex = MIN_VR_INDEX;
  VrDomainTopology->MaxVrIndex = 0x3; // VR domains used are SA ,IA ,GT.
}

/**
  Returns the maximum number of voltage regulator domains.

  @retval Maximum Number of VR Domains
**/
UINT16
GetMaxNumVrsFru (
  VOID
  )
{
  return 4;
}

/**
  This function uses mailbox communication to control settled time of Richtek VR which is enabled for
  VccSA to meet IMVP8 VR settled time.

  @param[IN] - VrIndex - It represent VR domains like SA,IA,RING,GT.
**/
VOID
VrSettledTimerRt (
  IN UINTN VrIndex
  )
{
  EFI_STATUS                  Status;
  UINT32                      MailboxData;
  UINT32                      MailboxCmd;
  UINT32                      MailboxStatus;
  UINT32                      MailboxType;
  UINT32                      VendorId;
  UINT32                      ProdId;
  UINT32                      ProdRev;

  if (VrIndex == CPU_VR_DOMAIN_SA) {
    ///
    /// CPU VR MSR mailbox
    ///
    MailboxType = MAILBOX_TYPE_VR_MSR;

    //
    // Bios reads VccSA VR Vendor ID , PROD_ID and PROD_REV.
    //
    MailboxCmd = READ_VR_VENDOR_ID_CMD;
    MailboxData = GET_SVID_REG0 + CPU_VR_DOMAIN_SA;
    Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
    if (EFI_ERROR (Status) || (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS)) {
      DEBUG ((DEBUG_ERROR, "Mailbox Command reading VCCSA Vendor ID failed. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      return;
    }
    VendorId = MailboxData;
    DEBUG ((DEBUG_INFO, "VCCSA Vendor ID is = %x\n", VendorId));

    MailboxCmd = READ_VR_VENDOR_ID_CMD;
    MailboxData = GET_SVID_REG1 + CPU_VR_DOMAIN_SA;
    Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
    if (EFI_ERROR (Status) || (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS)) {
      DEBUG ((DEBUG_ERROR, "Mailbox Command reading VCCSA Production ID failed. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      return;
    }
    ProdId = MailboxData;
    DEBUG ((DEBUG_INFO, "VCCSA Production ID is = %x\n", ProdId));


    MailboxCmd = READ_VR_VENDOR_ID_CMD;
    MailboxData = GET_SVID_REG2 + CPU_VR_DOMAIN_SA;
    Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
    if (EFI_ERROR (Status) || (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS)) {
      DEBUG ((DEBUG_ERROR, "Mailbox Command reading VCCSA Production revesion failed. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      return;
    }
    ProdRev = MailboxData;
    DEBUG ((DEBUG_INFO, "VCCSA Production Revision is = %x\n", ProdRev));

    if (VendorId == RICHTEK_VENDOR_ID && ProdId == 1 && ProdRev == 0) {
      ///
      /// -Disable VccSA fast slew rate.
      ///
      MailboxData = 0x1;
      MailboxCmd = WRITE_SVID_SET_DISABLE_FAST_PKGC_RAMP_CMD;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error disabling VccSA fast slew rate. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }

      ///
      /// Set VccSA slow slew rate to fast/4.
      ///
      MailboxData = 0x01;
      MailboxCmd = WRITE_SVID_SET_VR_SLEW_RATE_CMD;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Writing VccSA slow slew rate to fast/4. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }

      ///
      /// Set settled time to 3usec.
      ///
      MailboxData = SVID_SETTLED_TIME_3US;
      MailboxCmd = VR_SET_SVID_SETTLED_TIME_CMD;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Writing Settled time for VCC SA. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
    } else {
      ///
      /// Set settled time to 1usec.
      ///
      MailboxData = SVID_SETTLED_TIME_1US;
      MailboxCmd = VR_SET_SVID_SETTLED_TIME_CMD;
      Status = MailboxWrite (MailboxType, MailboxCmd, MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Writing Settled time for VCC SA. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
    }
  } else {
    // This is needed only for Richtek VCCSA.
    return;
  }
}

/**
  This function return whether Unlimited ICCMAX supported.

  @retval TRUE  - Unlimited ICCMAX supported.
  @retval FALSE - Unlimited ICCMAX unsupported.
**/
BOOLEAN
IsUnlimitedIccMaxSupport (
  VOID
  )
{
  if (IsCmlCpu ()) {
    ///
    /// CML doesn't support
    ///
    return FALSE;
  } else {
    return TRUE;
  }
}

/**
  This function return Unlimited ICCMAX OC mailbox command.

  @param[out]  ReadCommand   Unlimited ICCMAX OC Read Command
  @param[out]  WriteCommand  Unlimited ICCMAX OC Write Command
**/
VOID
VrGetUnlimitedIccMaxCmd (
  OUT UINT32 *ReadCommand,
  OUT UINT32 *WriteCommand
  )
{
  if (IsCmlCpu ()) {
    ///
    /// Return 0 as CML doesn't support.
    ///
    *ReadCommand  = 0;
    *WriteCommand = 0;
  } else {
    ///
    /// RKL OC mailbox 0x16/0x17
    ///
    *ReadCommand  = (UINT32) 0x00000016;
    *WriteCommand = (UINT32) 0x00000017;
  }
}

