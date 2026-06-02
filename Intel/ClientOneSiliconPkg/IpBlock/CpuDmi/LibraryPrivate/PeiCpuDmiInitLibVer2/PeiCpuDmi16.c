/** @file
  This file contains functions for CPU DMI configuration for SIP16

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

@par Specification Reference:
**/

#include <Base.h>
#include <Uefi/UefiBaseType.h>
#include <IndustryStandard/Pci22.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/ConfigBlockLib.h>
#include <Library/PciSegmentLib.h>
#include <Ppi/SiPolicy.h>
#include <Library/CpuPlatformLib.h>
#include <Library/PeiCpuDmiInitLib.h>
#include <Register/CpuDmiRegs.h>
#include <Register/CpuDmi16Regs.h>
#include <CpuDmiPreMemConfig.h>
#include <Register/CpuPcieRegs.h>
#include <Library/CpuPcieInitCommon.h>
#include <Library/TimerLib.h>
#include <Library/CpuDmiInfoLib.h>
#include <Register/PchFiaRegs.h>
#include <CpuSbInfo.h>
#include <Library/CpuRegbarAccessLib.h>
#include <Library/PeiPchDmiLib.h>
#include <Library/PeiCpuDmiDekelInitLib.h>
#include <CpuDmiHob.h>

enum CPU_DMI_SPEED {
  CpuDmiGen1 = 1,
  CpuDmiGen2,
  CpuDmiGen3,
  CpuDmiGen4,
};

enum CPU_DMI_EQ_MODE {
  DmiEqDisabled,
  DmiFixedEq,
  DmiLinearEq,
};

  static CONST UINT16 DmiGen3DsPortPreset[] = {
    R_CPU_DMI16_L01EC,
    R_CPU_DMI16_L23EC,
    R_CPU_DMI16_L45EC,
    R_CPU_DMI16_L67EC
  };

  static CONST UINT16 DmiGen4DsPortPreset[] = {
    R_CPU_DMI16_PL16L01EC,
    R_CPU_DMI16_PL16L23EC,
    R_CPU_DMI16_PL16L45EC,
    R_CPU_DMI16_PL16L67EC
  };

/**
  This function performs basic DMI initialization.

  @param[in] DmiBar                 DmiBar
  @param[in] CpuDmiPreMemConfig     Instance of CPU_DMI_PREMEM_CONFIG
**/
STATIC
VOID
CpuDmiBasicInit (
  IN  UINT32                       DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig
  )
{
  UINT32                        Data32Or;
  UINT32                        Data32And;
  DMI_ASPM                      DmiAspm;

  Data32Or = 0;
  DmiAspm = CpuDmiPreMemConfig->DmiAspm;
  // Note : All registers in this API are not called out in BWG - check if this is required for CPU DMI
  //
  // Section 4.1 DownStream Port DMI specific in SIP16 Converged PCIe BWG 1.3 >>>
  //
  //
  // Set SERR,SEE# Enable
  //
  MmioAndThenOr32(
      DmiBar + PCI_COMMAND_OFFSET,
      ~0u,
      EFI_PCI_COMMAND_SERR | B_CPU_DMI16_CMD_SEE
      );

  //
  // Program the Capabilities Pointer
  //
    MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_CAPP,
    (UINT32)~B_CPU_DMI16_CAPP_PTR_MASK,
    V_CPU_DMI16_CAPP_PTR
    );

  /*
    Advanced Error Reporting
    1. Set Capability Version, Dxx:Fn +100h[19:16] = 1h
    2. Set Capability ID, Dxx:Fn +100h[15:0] = 0001h
  */
  MmioWrite32 (DmiBar + R_CPU_DMI_AECH, (UINT32) ((V_CPU_DMI_CV << N_CPU_DMI_EXCAP_CV) | V_CPU_DMI_EX_AEC_CID));
  /*
    Enable Secondary PCI Express Extended Capability
    1. Set Capability Version, 0xA30[19:16] = 1h
    2. Set Capability ID,  0xA30[15:0] = 0019h
  */
  MmioWrite32 (DmiBar + R_CPU_DMI_SPEECH, (UINT32) ((V_CPU_DMI_CV << N_CPU_DMI_EXCAP_CV) | V_CPU_DMI_EX_SPE_CID));
  /*
    Data Link Feature Extended Capability Header(DLFECH)
    1. Set Capability Version, 0xA90[19:16] = 1h
    2. Set Capability ID, 0xA90[15:0] = 0025h
  */
  MmioWrite32 (DmiBar + R_CPU_DMI_DLFECH, (UINT32) ((V_CPU_DMI_CV << N_CPU_DMI_EXCAP_CV) | V_CPU_DMI_EX_DLFECH_CID));
  //
  // Section 4.1 DownStream Port DMI specific in SIP16 Converged PCIe BWG 0.92 <<<
  //

  //
  // Section 4.3 Standard PCIe / Downstream Port DMI / RCiEP for 2LM Specific >>>
  //

  //
  // Enable Unsupported Request Reporting
  // Enable Fatal Error Reporting Enable
  // Enable Non-Fatal Error Reporting
  // Enable Correctable Error Reporting
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_DCTL,
    ~0u,
    (B_CPU_DMI16_DCTL_URE | B_CPU_DMI16_DCTL_FEE | B_CPU_DMI16_DCTL_NFE | B_CPU_DMI16_DCTL_CEE)
    );

  //
  // Program L0s Exit Latency to 100b = 512ns to less than 1us
  // Enable L0s and L1 substates
  // Program L1 Exit Latency to 100b = 8us to less than 16us
  //
   if (DmiAspm == DmiAspmL0sL1) {
    //
    // Enable L0s/L1 on DMI
    //
    Data32Or = V_CPU_DMI16_LCAP_APMS_L0S_L1;
  } else if (DmiAspm == DmiAspmL0s) {
    //
    // Enable L0s Entry only
    //
    Data32Or = V_CPU_DMI16_LCAP_APMS_L0S;

  } else if ((DmiAspm == DmiAspmAutoConfig) || (DmiAspm == DmiAspmL1)) {
    //
    // Enable L1 Entry only
    //
    Data32Or = V_CPU_DMI16_LCAP_APMS_L1;
  } else {
    //
    // ASPM Disabled
    //
    Data32Or  = V_CPU_DMI16_LCAP_APMS_DIS;
  }
  Data32Or = (Data32Or << N_CPU_DMI16_LCAP_APMS);
  Data32Or = Data32Or | (CpuDmiPreMemConfig->DmiAspmL1ExitLatency << N_CPU_DMI16_LCAP_EL1);
  DEBUG((DEBUG_INFO, "Basic init Data32 = %x\n", Data32Or));

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_LCAP,
    (UINT32)~(B_CPU_DMI16_LCAP_EL0 | B_CPU_DMI16_LCAP_APMS | B_CPU_DMI16_LCAP_EL1),
    Data32Or | (V_CPU_DMI16_LCAP_EL0_512NS_1US << N_CPU_DMI16_LCAP_EL0)
    );

  //
  // Clear No Soft Reset
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PMCS,
    (UINT32)~B_CPU_DMI16_PMCS_NSR,
    0u
    );

  //
  // Enable Poisoned TLP Non-Fatal Advisory Error
  // Enable Link Speed Training Policy
  // Set EOI Forwarding Disable
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_MPC2,
    (UINT32)~(B_CPU_DMI16_MPC2_PTNFAE | B_CPU_DMI16_MPC2_EOIFD),
    B_CPU_DMI16_MPC2_PTNFAE | B_CPU_DMI16_MPC2_EOIFD
    );

  //
  // Program Common Clock Exit Latency = 100b => 512ns to less than 1us
  // Enable MCTP Message Bus Number Check
  // Clear Invalid Receive Range Check
  // Set MCTP Support Enable
  // Set Bridge Type to 0x1
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_MPC,
    (UINT32)~(B_CPU_DMI16_MPC_CCEL | B_CPU_DMI16_MPC_MMBNCE | B_CPU_DMI16_MPC_IRRCE | B_CPU_DMI16_MPC_MCTPSE | B_CPU_DMI_MPC_BT),
    (V_CPU_DMI16_MPC_CCEL_512NS_1US << N_CPU_DMI16_MPC_CCEL) | B_CPU_DMI16_MPC_MMBNCE | B_CPU_DMI16_MPC_MCTPSE | B_CPU_DMI_MPC_BT);

  if(IsDmiGen4Supported ()){
    //
    // Enable Flow control during L1 entry to 0x1
    //
    MmioAndThenOr32 (
      DmiBar + R_CPU_DMI16_MPC,
      (UINT32)~0u,
      B_CPU_DMI16_MPC_FCDL1E
      );
  }
  //
  // Configure Transmit Datapath Flush Timer
  //  00b - Wait for 4 clocks prior to initiating rate or powerstate change.
  // Configure Transmit Configuration Change Wait Time
  //  00b - 128ns for GEN1 and GEN2 mode. 256ns for GEN3 mode.
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_PHYCTL2,
    (UINT8) ~(B_CPU_DMI16_PHYCTL2_TDFT | B_CPU_DMI16_PHYCTL2_TXCFGCHGWAIT),
    0
    );

  //
  // Configure IOSF Sideband Interface Idle Counter
  //  00b - Wait for 32 idle clocks before allowing trunk clock gating.
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_IOSFSBCS,
    (UINT8) ~(B_CPU_DMI16_IOSFSBCS_SIID),
    0
    );

  //
  // Enable Completion Time-Out Non-Fatal Advisory Error
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEDBG,
    ~0u,
    B_CPU_DMI16_PCIEDBG_CTONFAE
    );

  //
  // Enable ASPM Optionality Compliance
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_LCAP,
    (UINT32)~B_CPU_DMI16_LCAP_ASPMOC,
    B_CPU_DMI16_LCAP_ASPMOC
    );

  //
  // Disable PME Timeout (11b)
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIECFG2,
    (UINT32)~B_CPU_DMI16_PCIECFG2_PMET,
    (V_CPU_DMI16_PCIECFG2_PMET_DISABLE << N_CPU_DMI16_PCIECFG2_PMET)
    );

  //
  //Program PLL Wait to 00b
  //
  Data32And = (UINT32)~(B_CPU_DMI16_MPC2_PLLWAIT);
  MmioAnd32(DmiBar + R_PCIE_DCTL2, Data32And);

  //
  //Program PMETO Timeout Fix Disable to 00b
  //
  Data32And = (UINT32)~(B_CPU_DMI16_CTRL2_PMETOFD);
  MmioAnd32(DmiBar + R_CPU_DMI16_CTRL2, Data32And);
}
/**
  This function performs DMI FIA Configuration
**/
VOID
CpuDmiFiaFinalizeConfigurationAndLock(
  )
 {

    DEBUG ((DEBUG_INFO, "CpuDmiFiaFinalizeConfigurationAndLock \n"));
    //
    // Set PCR[FIA] + 0h bit [17, 16, 15] to [1, 1, 1]
    //
    CpuRegbarAndThenOr32 (
        CPU_SB_PID_DMI_FIA,
        R_PCH_FIA_PCR_CC,
        ~0u,
        B_PCH_FIA_PCR_CC_PTOCGE | B_PCH_FIA_PCR_CC_OSCDCGE | B_PCH_FIA_PCR_CC_SCPTCGE
        );
    DEBUG ((DEBUG_INFO, "Offset 0x00[CC] = 0x%x\n", CpuRegbarRead32 (CPU_SB_PID_DMI_FIA, R_PCH_FIA_PCR_CC)));

    //
    // Set PCR[FIA] + 20h bit [0, 1, 31] to [0, 0, 0]
    //
    CpuRegbarAndThenOr32 (
        CPU_SB_PID_DMI_FIA,
        R_PCH_FIA_PCR_PLLCTL,
        (UINT32)~(B_PCH_FIA_PCR_PLLCTL_CL0PLLFO | B_PCH_FIA_PCR_PLLCTL_CL1PLLFO | B_PCH_FIA_PCR_PLLCTL_PLLACBGD),
        0
        );
    DEBUG ((DEBUG_INFO, "Offset 0x20[PLLCTL] = 0x%x\n", CpuRegbarRead32 (CPU_SB_PID_DMI_FIA, R_PCH_FIA_PCR_PLLCTL)));

    //
    // Set PCR[FIA] + 40h bit [3] to [1]
    //
    CpuRegbarAndThenOr32 (
        CPU_SB_PID_DMI_FIA,
        R_PCH_FIA_PCR_PMC,
        ~0u,
        B_PCH_FIA_PCR_PMC_PRDPGE
        );
    DEBUG ((DEBUG_INFO, "Offset 0x40[PMC] = 0x%x\n", CpuRegbarRead32 (CPU_SB_PID_DMI_FIA, R_PCH_FIA_PCR_PMC)));

    //
    // Set PCR[FIA] + 48h bit [0] to [0]
    //
    CpuRegbarAndThenOr32 (
        CPU_SB_PID_DMI_FIA,
        R_PCH_FIA_PCR_PGCUC,
        (UINT32)~(B_PCH_FIA_PCR_PGCUC_ACC_CLKGATE_DISABLED),
        0
        );
    DEBUG ((DEBUG_INFO, "Offset 0x48[PGCUC] = 0x%x\n", CpuRegbarRead32 (CPU_SB_PID_DMI_FIA, R_PCH_FIA_PCR_PGCUC)));
}

/**
  Get max Dmi link speed supported

  @param[in] DmiBar          DmiBar
  @return    Max link speed
**/
UINT32
CpuDmiGetMaxLinkSpeed (
  IN  UINT32                       DmiBar
  )
{
  return MmioRead32 (DmiBar + R_CPU_DMI16_LCAP) & B_CPU_DMI16_LCAP_MLS;
}
/**
  Limit Link Speed Based on Policy

  @param[in] DmiBar                 DmiBar
  @param[in] CpuDmiPreMemConfig     Instance of CPU_DMI_PREMEM_CONFIG
**/
VOID
EFIAPI
DmiLimitLinkSpeed (
  IN  UINT32                       DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig
  )
{
  UINT32                             Data32Or;
  UINT32                             Data32And;
  //
  // Set speed capability in DmiBar
  //
  DEBUG ((DEBUG_INFO, "DmiLimitLinkSpeed \n"));
  Data32And = (~((UINT32)(B_CPU_DMI_MPC_PCIESD_MASK)));
  Data32Or = 0;
  DEBUG ((DEBUG_INFO, "DmiSpeed from policy = %x\n", CpuDmiPreMemConfig->DmiMaxLinkSpeed));
  switch (CpuDmiPreMemConfig->DmiMaxLinkSpeed) {
    case CpuDmiGen1:
      Data32Or |= (V_CPU_DMI_MPC_PCIESD_GEN1 << B_CPU_DMI_MPC_PCIESD_OFFSET);
      break;
    case CpuDmiGen2:
      Data32Or |= (V_CPU_DMI_MPC_PCIESD_GEN2 << B_CPU_DMI_MPC_PCIESD_OFFSET);
      break;
    case CpuDmiGen3:
      Data32Or |= (V_CPU_DMI_MPC_PCIESD_GEN3 << B_CPU_DMI_MPC_PCIESD_OFFSET);
      break;
    case CpuDmiGen4:
      Data32Or |= (V_CPU_DMI_MPC_PCIESD_GEN4 << B_CPU_DMI_MPC_PCIESD_OFFSET);
      break;
  }
  if (Data32Or != 0) {
    DEBUG ((DEBUG_INFO, "Dmi Link Speed is Limited to Gen%x based on policy!!!\n", CpuDmiPreMemConfig->DmiMaxLinkSpeed));
  }
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_MPC, Data32And, Data32Or);
}

/**
  Configure DMI clock gating.
  This function must be called before ASPM is enabled

  @param[in] DmiBar                 DmiBar
**/
STATIC
VOID
ConfigureCpuDmiClockGating (
  IN  UINT32                       DmiBar
  )
{
  //
  // Enable Dynamic Clock Gating on ISM Active
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_CCFG,
    ~0u,
    B_CPU_DMI16_CCFG_DCGEISMA
    );

  //
  // Enable below clock gating settings:
  // - Partition/Trunk Oscillator Clock Gate Enable
  // - Link CLKREQ Enable
  // - Backbone CLKREQ Enable
  // - Shared Resource Dynamic Backbone Clock Gate Enable
  // - Root Port Dynamic Link Clock Gate Enable
  // - Root Port Dynamic Backbone Clock Gate Enable
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_RPDCGEN,
    (UINT8)~0,
    (B_CPU_DMI16_PTOCGE | B_CPU_DMI16_LCLKREQEN | B_CPU_DMI16_BBCLKREQEN |
    B_CPU_DMI16_SRDBCGEN | B_CPU_DMI16_RPDLCGEN | B_CPU_DMI16_RPDBCGEN)
    );

  //
  // Enable Side Clock Partition/Trunk Clock Gating
  // Set IOSF Sideband Interface Idle Counter to 00b - Wait for
  // 32 idle clocks before allowing trunk clock gating.
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_IOSFSBCS,
    (UINT8)~B_CPU_DMI16_IOSFSBCS_SIID,
    B_CPU_DMI16_IOSFSBCS_SCPTCGE
    );

  //
  // Enable Sideband Endpoint Oscillator/Side Clock Gating
  //
  MmioAndThenOr16 (
    DmiBar + R_CPU_DMI16_RPPGEN,
    (UINT8)~0,
    B_CPU_DMI16_RPPGEN_SEOSCGE
    );

  //
  // Program OSC Clock Gate Hysteresis
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PME_CTL3,
    (UINT8)~B_CPU_DMI16_PME_CTL3_OSCCGH,
    (UINT32) (V_CPU_DMI16_PME_CTL3_OSCCGH_1US << B_CPU_DMI16_PME_CTL3_OSCCGH_OFFSET)
    );
}

/**
  Configure DMI link power management.
  This function must be called before ASPM is enabled

  @param[in] DmiBar                 DmiBar
**/
STATIC
VOID
ConfigureCpuDmiLinkPowerManagement (
  IN  UINT32                       DmiBar
  )
{
  //
  // Configure Gen1 and Gen2 Active State L0s Preparation Latency - time that link layer has to
  // indicate IDLE before the link initialization and control logic enters L0s
  // Set it to 0x14 clocks
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEL0SC,
    (UINT32)~(B_CPU_DMI16_PCIEL0SC_G2ASL0SPL | B_CPU_DMI16_PCIEL0SC_G1ASL0SPL),
    ((0x14 << N_CPU_DMI16_PCIEL0SC_G2ASL0SPL) |
    (0x14 << N_CPU_DMI16_PCIEL0SC_G1ASL0SPL))
    );

  //
  // Section 4.3 Standard PCIe / Downstream Port DMI / RCiEP for 2LM Specific >>>
  //

  //
  // Configure Gen1 and Gen2 Common Clock N_FTS
  // - 0x2C for GEN1
  // - 0x5B for GEN2
  // Configure Gen1 and Gen2 Unique Clock N_FTS
  // - 0x3F for GEN1
  // - 0x7E for GEN2
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIENFTS,
    (UINT32)~(B_CPU_DMI16_PCIENFTS_G2CCNFTS | B_CPU_DMI16_PCIENFTS_G1CCNFTS | B_CPU_DMI16_PCIENFTS_G2UCNFTS | B_CPU_DMI16_PCIENFTS_G1UCNFTS),
    ((0x5B << N_CPU_DMI16_PCIENFTS_G2CCNFTS) |
    (0x2C << N_CPU_DMI16_PCIENFTS_G1CCNFTS) |
    (0x7E << N_CPU_DMI16_PCIENFTS_G2UCNFTS) |
    (0x3F << N_CPU_DMI16_PCIENFTS_G1UCNFTS))
    );

  //
  // Configure Gen3 Unique Clock N_FTS to 0x40
  // Configure Gen3 Common Clock N_FTS to 0x2c
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_G3L0SCTL,
    (UINT32)~(B_CPU_DMI16_G3L0SCTL_G3UCNFTS | B_CPU_DMI16_G3L0SCTL_G3CCNFTS),
    ((0x40 << N_CPU_DMI16_G3L0SCTL_G3UCNFTS) |
    (0x2c << N_CPU_DMI16_G3L0SCTL_G3CCNFTS))
    );

  //
  // Configure Gen4 Unique Clock N_FTS to 0x80
  // Configure Gen4 Common Clock N_FTS to 0x5B
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_G4L0SCTL,
    (UINT32)~(B_CPU_DMI16_G4L0SCTL_G4UCNFTS_MASK | B_CPU_DMI16_G4L0SCTL_G4CCNFTS_MASK),
    ((V_CPU_DMI16_G4L0SCTL_G4UCNFTS << B_CPU_DMI16_G4L0SCTL_G4UCNFTS_OFFSET) |
    (V_CPU_DMI16_G4L0SCTL_G4CCNFTS << B_CPU_DMI16_G4L0SCTL_G4CCNFTS_OFFSET))
    );
  //
  // Configure L0s Exit Latency to 0x4 (512ns - < 1us) - CPU DPI DMI Value
  // Configure L1s Exit Latency to 0x4 (8us - 16us) - CPU DPI DMI Value
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI_PCR_LCAP,
    (UINT32) ~(B_CPU_DMI_PCR_LCAP_EL1 | B_CPU_DMI_PCR_LCAP_EL0),
    ((V_CPU_DMI_PCR_LCAP_EL1_8US_16US << N_CPU_DMI_PCR_LCAP_EL1) |
    (V_CPU_DMI_PCR_LCAP_EL0_256NS_512NS << N_CPU_DMI_PCR_LCAP_EL0))
    );
}

/**
  Configure DMI Squelch Power Management.

  @param[in] DmiBar                 DmiBar
**/
STATIC
VOID
ConfigureCpuDmiSquelchPowerManagement (
  IN  UINT32                       DmiBar
  )
{
  UINT32                        Data32And;

  //
  // Enable Squelch propagation control
  // Program Link Clock Domain Squelch Exit Debounce Timers to 0ns
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEDBG,
    (UINT32)~B_CPU_DMI16_PCIEDBG_LGCLKSQEXITDBTIMERS,
    (B_CPU_DMI16_PCIEDBG_SPCE | (V_CPU_DMI16_PCIEDBG_LGCLKSQEXITDBTIMERS_0ns << N_CPU_DMI16_PCIEDBG_LGCLKSQEXITDBTIMERS))
    );

  //
  // Disable Squelch polling
  //
  Data32And = (UINT32)~(B_CPU_DMI16_PWRCTL_RPL1SQPOL | B_CPU_DMI16_PWRCTL_RPDTSQPOL);
  if(IsDmiGen4Supported ()){
    Data32And = (UINT32)~(B_CPU_DMI16_PWRCTL_RPL1SQPOL | B_CPU_DMI16_PWRCTL_RPDTSQPOL | B_CPU_DMI16_PWRCTL_RSP);
  }
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PWRCTL,
    Data32And,
    0u
    );

  if(IsDmiGen4Supported ()){
  //
  // Disable Squelch Direction and Squelch Direction Override Enable
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_PHYCTL3,
    (UINT8) ~(B_CPU_DMI16_PHYCTL3_SQDIRCTRL | B_CPU_DMI16_PHYCTL3_SQDIROVREN),
    0
    );
  }
  //
  // Disable Squelch Off in L0
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PWRCTL,
    (UINT32)~(B_CPU_DMI16_PCIEDBG_SQOL0),
    0u
    );

  // Enable Low Bandwidth Squelch Settling Timer
  // For Gen4 clear this bit before enabling any of the squelch power management
  //
  Data32And = (UINT32)~B_CPU_DMI16_PCIECFG2_LBWSSTE;
  MmioAnd32 (DmiBar + R_CPU_DMI16_PCIECFG2, Data32And);

  if(!IsDmiGen4Supported ()){
    // Enable Low Bandwidth Squelch Settling Timer
    // Set this before enabling any of the squelch power management
    //
    MmioAndThenOr32 (
      DmiBar + R_CPU_DMI16_PCIECFG2,
      (UINT32)~0u,
      B_CPU_DMI16_PCIECFG2_LBWSSTE
      );
  }
  //
  // Program Un-Squelch Sampling Period
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIECFG2,
    (UINT32)~B_CPU_DMI16_PCIEDBG_USSP,
    (V_CPU_DMI16_PCIEDBG_USSP_32ns << N_CPU_DMI16_PCIEDBG_USSP)
    );

  //
  // Program Disabled, Detect, L23_Rdy State,Un-Configured Lane and Down - Configured Lane Squelch Disable = 1
  // Program L1 Full Squelch OFF Enable to 0
  //
  Data32And = (UINT32)~(B_CPU_DMI16_PCIEPMECTL_DLSULDLSD | B_CPU_DMI16_PCIEPMECTL_L1FSOE);
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEPMECTL,
    Data32And,
    (B_CPU_DMI16_PCIEPMECTL_DLSULPPGE | B_CPU_DMI16_PCIEPMECTL_DLSULDLSD)
    );
}

/**
  Configure DMI PLL Shutdown.

  @param[in] DmiBar                 DmiBar
**/
STATIC
VOID
ConfigureCpuDmiPllShutdown (
  IN  UINT32                       DmiBar
  )
{
  //
  // Enable PCI Express GEN2 and GEN3 PLL Off
  // If enabled and no devices require the use of the PXP PLL clock outputs,
  // the PXP PLL can be shutdown.
  //
  MmioAndThenOr8 (
    DmiBar + R_CPU_DMI16_PHYCTL2,
    (UINT8)~0,
    (B_CPU_DMI16_PHYCTL2_PXPG3PLLOFFEN | B_CPU_DMI16_PHYCTL2_PXPG2PLLOFFEN)
    );
}

/**
  Configure DMI Power Gating.
  This needs to done before enabling ASPM L1

  @param[in] DmiBar                 DmiBar
**/
STATIC
VOID
ConfigureCpuDmiPowerGating (
  IN  UINT32                       DmiBar
  )
{
  UINT32           Data32And;
  UINT32           Data32Or;
  UINT32           PmReqResTime;
  UINT32           PmReqClkWakCtl;
  //
  // Set Wake PLL On Detect mod-PHY Power Gating Exit Policy
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PWRCTL,
    (UINT32)~0u,
    (UINT32) (B_CPU_DMI16_PWRCTL_WPDMPGEP | B_CPU_DMI16_PWRCTL_DLP)
    );

  //
  // L1LOW LTR threshold latency value
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEPMECTL,
    (UINT32) ~B_CPU_DMI16_PCIEPMECTL_L1LTRTLV_MASK,
    (V_CPU_DMI16_PCIEPMECTL_L1LTRTLV << B_CPU_DMI16_PCIEPMECTL_L1LTRTLV_OFFSET)
    );
  DEBUG ((DEBUG_INFO, "R_CPU_DMI16_PCIEPMECTL after write = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_PCIEPMECTL)));

  //
  // Enable PHY Common Lane Power Gating
  // Enable Function Disable Controller Power Gating
  // Enable Disabled State Controller Power Gating
  // Enable L1 State Controller Power Gating
  // Enable Power Gating Entry Hysteresis
  // Enable Power Gating Exit Hysteresis
  //
  Data32And = ~(UINT32)(B_CPU_DMI16_PCIEPMECTL2_CPGENH_MASK |B_CPU_DMI16_PCIEPMECTL2_CPGEXH_MASK);
  Data32Or = B_CPU_DMI16_PCIEPMECTL2_PHYCLPGE | B_CPU_DMI16_PCIEPMECTL2_FDCPGE |
             B_CPU_DMI16_PCIEPMECTL2_DISSCPGE | B_CPU_DMI16_PCIEPMECTL2_L1SCPGE |
             (V_CPU_DMI16_PCIEPMECTL2_CPGENH << B_CPU_DMI16_PCIEPMECTL2_CPGENH_OFFSET) |
            (V_CPU_DMI16_PCIEPMECTL2_CPGEXH << B_CPU_DMI16_PCIEPMECTL2_CPGEXH_OFFSET);
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEPMECTL2,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_CPU_DMI16_PCIEPMECTL2 after write = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_PCIEPMECTL2)));

  //
  // Set PMC Request Enable
  // Clear Sleep Enable
  // Clear Hardware Autonomous Enable
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCE,
    (UINT32)~(B_CPU_DMI16_PCE_PMCRE | B_CPU_DMI16_PCE_SE | B_CPU_DMI16_PCE_HAE),
    B_CPU_DMI16_PCE_PMCRE
    );

  //
  // Enable L1.PG Auto Power Gate Enable
  // Set PM Request Controller Power Gating Exit Hysteresis = 5 us
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PME_CTL3,
    (UINT32)~(B_CPU_DMI16_PME_CTL3_L1PGAUTOPGEN | B_CPU_DMI16_PME_CTL3_PMREQCPGEXH),
    B_CPU_DMI16_PME_CTL3_L1PGAUTOPGEN | V_CPU_DMI16_PME_CTL3_PMREQCPGEXH
    );

  //
  // Program Bank Enable Pulse Width
  // Program Restore Enable Pulse Width
  // Program Entry and Exit Hysteresis
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_HWSNR,
    (UINT32)~(B_CPU_DMI16_HWSNR_BEPW | B_CPU_DMI16_HWSNR_REPW | B_CPU_DMI16_HWSNR_EEH),
    V_CPU_DMI16_HWSNR_BEPW_8CLKS | (V_CPU_DMI16_HWSNR_REPW_2CLKS << N_CPU_DMI16_HWSNR_REPW) | (V_CPU_DMI16_HWSNR_EEH_16CLKS << N_CPU_DMI16_HWSNR_EEH)
    );

  //
  // Program PM_REQ Block Response Time
  //
  PmReqResTime = (UINT32) V_CPU_DMI16_PGCTRL_PMREQBLKRSPT_10US;
  if(IsDmiGen4Supported ()){
    PmReqResTime = (UINT32) V_CPU_DMI16_PGCTRL_PMREQBLKRSPT_35US;
  }
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PGCTRL,
    (UINT32)~(B_CPU_DMI16_PGCTRL_PMREQBLKRSPT),
    PmReqResTime
    );

  //
  // Program PM_REQ Block Response Time
  // Program PM_REQ_Clock Wake Control = 0 (Disable Link Clock Domain, Prim Clock Domain and Side Clock Domain)
  //
  PmReqResTime = (UINT32) V_CPU_DMI16_ADVMCTRL_PMREQBLKPGRSPT_10US;
  PmReqClkWakCtl = (UINT32) V_CPU_DMI16_ADVMCTRL_PMREQCWC;
  if(IsDmiGen4Supported ()){
    PmReqResTime = (UINT32) V_CPU_DMI16_ADVMCTRL_PMREQBLKPGRSPT_35US;
  }
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_ADVMCTRL,
    (UINT32)~(B_CPU_DMI16_ADVMCTRL_PMREQBLKPGRSPT | B_CPU_DMI16_ADVMCTRL_PMREQCWC),
    (PmReqResTime << N_CPU_DMI16_ADVMCTRL_PMREQBLKPGRSPT) | (PmReqClkWakCtl << N_CPU_DMI16_ADVMCTRL_PMREQCWC)
    );
   DEBUG ((DEBUG_INFO, "R_CPU_DMI16_HWSNR367 after write = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_HWSNR367)));

  //
  // Enable L1 Power Gating LTR
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_HWSNR368,
    (UINT32)~(B_CPU_DMI16_HWSNR368_L1PGLTREN),
    (B_CPU_DMI16_HWSNR368_L1PGLTREN)
    );

  //
  // Clear Chassis PMC Save and Restore Enable
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEPMECTL2,
    (UINT32)~B_CPU_DMI16_PCIEPMECTL2_CPMCSRE,
    0u
    );

  //
  // Program CPG Wake Control = 8 us
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_ACRG3,
    (UINT32)~B_CPU_DMI16_ACRG3_CPGWAKECTRL,
    (V_CPU_DMI16_ACRG3_CPGWAKECTRL << N_CPU_DMI16_ACRG3_CPGWAKECTRL)
    );
}

/**
  This function configures ASPM on DMI

  @param[in] DmiBar                 DmiBar
  @param[in] CpuDmiPreMemConfig     Instance of CPU_DMI_PREMEM_CONFIG
**/
STATIC
VOID
ConfigureCpuDmiAspm (
  IN  UINT32                       DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig
  )
{
  UINT16                        Data16And;
  UINT16                        Data16Or;
  UINT32                        Data32And;
  UINT32                        Data32Or;
  DMI_ASPM                      DmiAspmCtrl;

  //
  // Enable DMI ASPM
  //
  DmiAspmCtrl = CpuDmiPreMemConfig->DmiAspmCtrl;

  Data32And = (UINT32)~(B_CPU_DMI16_G4L0SCTL_G4ASL0SPL_MASK | B_CPU_DMI16_G4L0SCTL_G4L0SICL_MASK);
  Data32Or  = (UINT32)(V_CPU_DMI16_G4L0SCTL_G4ASL0SPL << B_CPU_DMI16_G4L0SCTL_G4ASL0SPL_OFFSET | V_CPU_DMI16_G4L0SCTL_G4L0SIC << B_CPU_DMI16_G4L0SCTL_G4L0SICL_OFFSET);
  //
  // Program Gen4 Active State L0s Preparation Latency
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_G4L0SCTL,
    Data32And,
    Data32Or
    );

  Data32And = (UINT32)~B_CPU_DMI16_G3L0SCTL_G3ASL0SPL;
  Data32Or  = (UINT32)(0x28 << N_CPU_DMI16_G3L0SCTL_G3ASL0SPL);
  //
  // Program Gen3 Active State L0s Preparation Latency
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_G3L0SCTL,
    Data32And,
    Data32Or
    );

  Data32And = (UINT32)~B_CPU_DMI16_PCIEL0SC_G2ASL0SPL;
  Data32Or  = (UINT32)(0x14 << N_CPU_DMI16_PCIEL0SC_G2ASL0SPL);
  //
  // Program Gen2 Active State L0s Preparation Latency
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEL0SC,
    Data32And,
    Data32Or
    );

  Data32And = (UINT32)~B_CPU_DMI16_PCIEL0SC_G1ASL0SPL;
  Data32Or  = (UINT32)(0x14 << N_CPU_DMI16_PCIEL0SC_G1ASL0SPL);
  //
  // Program Gen1 Active State L0s Preparation Latency
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_PCIEL0SC,
    Data32And,
    Data32Or
    );

  Data16And = (UINT16)~B_CPU_DMI16_LCTL_ASPM;

  if ((DmiAspmCtrl == DmiAspmAutoConfig) || (DmiAspmCtrl == DmiAspmL0sL1)) {
    //
    // Enable L0s/L1 on DMI
    //
    Data16Or = V_CPU_DMI16_LCTL_ASPM_L0SL1;
  } else if (DmiAspmCtrl == DmiAspmL0s) {
    //
    // Enable L0s Entry only
    //
    Data16Or = V_CPU_DMI16_LCTL_ASPM_L0S;

  } else if (DmiAspmCtrl == DmiAspmL1) {
    //
    // Enable L1 Entry only
    //
    Data16Or = V_CPU_DMI16_LCTL_ASPM_L1;
  } else {
    //
    // ASPM Disabled
    //
    Data16Or  = V_CPU_DMI16_LCTL_ASPM_DIS;
  }

  //
  // Configue DMI ASPM
  //
  MmioAndThenOr16 (
    DmiBar + R_CPU_DMI16_LCTL,
    Data16And,
    Data16Or
    );

}

/**
  Configure DMI Coalescing
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiCoalescing (
  IN  UINT32       DmiBar
  )
{
  UINT32     Data32Or;
  UINT32     Data32And;

  //
  // Section 4.25 DownStream Port DMI specific in SIP16 Converged PCIe BWG 1.3 >>>
  //
  DEBUG((DEBUG_INFO, "COCTL DMI= %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_COCTL)));
  Data32And = ~(UINT32)(B_CPU_DMI16_COCTL_CT_MASK | B_CPU_DMI16_COCTL_ROAOP | B_CPU_DMI16_COCTL_PCLM_MASK | B_CPU_DMI16_COCTL_NPCLM_MASK);
  Data32Or = B_CPU_DMI16_COCTL_PWCE | B_CPU_DMI16_COCTL_DDCE | B_CPU_DMI16_COCTL_ROAOP | (3 << B_CPU_DMI16_COCTL_CT_OFFSET) |
               B_CPU_DMI16_COCTL_CTE | (V_CPU_DMI16_COCTL_PCLM << B_CPU_DMI16_COCTL_PCLM_OFFSET) | (V_CPU_DMI16_COCTL_NPCLM << B_CPU_DMI16_COCTL_NPCLM_OFFSET);
  if (IsDmiGen4Supported ()) {
    Data32Or = B_CPU_DMI16_COCTL_PWCE | B_CPU_DMI16_COCTL_DDCE | B_CPU_DMI16_COCTL_ROAOP | (3 << B_CPU_DMI16_COCTL_CT_OFFSET) |
                B_CPU_DMI16_COCTL_CTE | (V_CPU_DMI16_COCTL_PCLM << B_CPU_DMI16_COCTL_PCLM_OFFSET) | (V_CPU_DMI16_COCTL_NPCLM << B_CPU_DMI16_COCTL_NPCLM_OFFSET);
  }

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_COCTL,
    Data32And,
    Data32Or
    );
  DEBUG((DEBUG_INFO, "COCTL DMI= %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_COCTL)));

  ///
  /// Chain Bit Generation Mode(CBGM)
  ///
  Data32And = ~(UINT32)B_PCIE_ACRG3_CBGM;
  Data32Or  = B_PCIE_ACRG3_CBGM;
  MmioAndThenOr32 (
    DmiBar + R_PCIE_ACRG3,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_PCIE_ACRG3 DMI= %x\n", MmioRead32 (DmiBar + R_PCIE_ACRG3)));

  ///
  /// Disable CCBE
  ///
  Data32And = ~(UINT32)B_PCIE_ADVMCTRL_CCBE;
  MmioAnd32 (
    DmiBar + R_PCIE_ADVMCTRL,
    Data32And
    );
}
/**
  Configure DMI Atomics
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiAtomics (
  IN  UINT32       DmiBar
  )
{
  UINT32     Data32And;

  //
  // Section 4.28 DownStream Port DMI specific in SIP16 Converged PCIe BWG 0.93 >>>
  //

  Data32And = (UINT32)~(B_PCIE_DCAP2_AC64BS | B_PCIE_DCAP2_AC32BS | B_PCIE_DCAP2_ARS);
  MmioAnd32(DmiBar + R_PCIE_DCAP2, Data32And);
  DEBUG((DEBUG_INFO, "R_PCIE_DCAP2 DMI after programming Atomics and 10-Bit Requester Supported = %x\n", MmioRead32 (DmiBar + R_PCIE_DCAP2)));


  Data32And = (UINT32)~(B_PCIE_DCTL2_AEB | B_PCIE_DCTL2_ARE);
  MmioAnd32(DmiBar + R_PCIE_DCTL2, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_DCTL2 DMI after programming Atomics = %x\n", MmioRead32 (DmiBar + R_PCIE_DCTL2)));

}

/**
  Configure DMI Server Error Reporting Mode

 @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiSerm (
  IN  UINT32       DmiBar
  )
{
  UINT32     Data32And;

  //
  // Section 4.19 DownStream Port DMI specific in SIP16 Converged PCIe BWG 0.93 >>>
  //
  Data32And = (UINT32)~B_PCIE_STRPFUSECFG_SERM;
  MmioAnd32 (DmiBar + R_PCIE_STRPFUSECFG, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_STRPFUSECFG DMI after programming SERM = %x\n", MmioRead32 (DmiBar + R_PCIE_STRPFUSECFG)));
}

/**
  Configure DMI SMI/SCI

 @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiSmiSci (
  IN  UINT32       DmiBar
  )
{
  UINT32     Data32And;

  //
  // Section 4.17 DownStream Port DMI specific in SIP16 Converged PCIe BWG 0.93 >>>
  //

  Data32And = (UINT32)~B_PCIE_MPC_PMME;
  MmioAnd32 (DmiBar + R_PCIE_MPC, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_MPC DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_MPC)));

  Data32And = (UINT32)~(B_PCIE_EQCFG1_LERSMIE | B_PCIE_EQCFG1_LERSCIE);
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_EQCFG1 DMI = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_EQCFG1)));
}

/**
  Configure DMI Replay Timer
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiReplayTimer (
  IN  UINT32          DmiBar
  )
{
  UINT32    Data32Or;
  UINT32    Data32And;

  //
  // Section 4.15 DownStream Port DMI specific in SIP16 Converged PCIe BWG 1.2 >>>
  //
  Data32And = ~(UINT32)(B_PCIE_PCIERTP1_G2X1_MASK | B_PCIE_PCIERTP1_G2X2_MASK | B_PCIE_PCIERTP1_G2X4_MASK |
                        B_PCIE_PCIERTP1_G1X1_MASK | B_PCIE_PCIERTP1_G1X2_MASK | B_PCIE_PCIERTP1_G1X4_MASK);
  Data32Or = (0xB << B_PCIE_PCIERTP1_G2X1_OFFSET) | (0x7 << B_PCIE_PCIERTP1_G2X2_OFFSET) | (0x5 << B_PCIE_PCIERTP1_G2X4_OFFSET) |
             (0xF << B_PCIE_PCIERTP1_G1X1_OFFSET) | (0xA << B_PCIE_PCIERTP1_G1X2_OFFSET) | (0x7);
  MmioAndThenOr32 (
    DmiBar + R_PCIE_PCIERTP1,
    Data32And,
    Data32Or
    );
  DEBUG((DEBUG_INFO, "PCIERTP1 DMI= %x\n", MmioRead32 (DmiBar + R_PCIE_PCIERTP1)));

  Data32And = (UINT32)~(B_PCIE_PCIERTP2_G3X1_MASK | B_PCIE_PCIERTP2_G3X2_MASK | B_PCIE_PCIERTP2_G3X4_MASK);
  Data32Or = (0xC << B_PCIE_PCIERTP2_G3X1_OFFSET) | (0x9 << B_PCIE_PCIERTP2_G3X2_OFFSET) | (0x7 << B_PCIE_PCIERTP2_G3X4_OFFSET);
  MmioAndThenOr32 (
    DmiBar + R_PCIE_PCIERTP2,
    Data32And,
    Data32Or
    );
  DEBUG((DEBUG_INFO, "PCIERTP2 DMI= %x\n", MmioRead32 (DmiBar + R_PCIE_PCIERTP2)));

  Data32And = (UINT32)~(B_PCIE_PCIERTP3_G3X8_MASK | B_PCIE_PCIERTP3_G2X8_MASK | B_PCIE_PCIERTP3_G1X8_MASK);
  Data32Or = (0x9 << B_PCIE_PCIERTP3_G3X8_OFFSET) | (0x7 << B_PCIE_PCIERTP3_G2X8_OFFSET) | (0x5 << B_PCIE_PCIERTP3_G1X8_OFFSET);
  MmioAndThenOr32 (
    DmiBar + R_PCIE_PCIERTP3,
    Data32And,
    Data32Or
    );
  DEBUG((DEBUG_INFO, "PCIERTP3 DMI= %x\n", MmioRead32 (DmiBar + R_PCIE_PCIERTP3)));

  if(IsDmiGen4Supported ()){
    //
    // Enable Simplified Replay Timer to 0x1
    //
    Data32Or = (UINT32) B_CPU_DMI_ACGR3S2_SRT;
    MmioOr32 (DmiBar + R_CPU_DMI_ACGR3S2, Data32Or);
    DEBUG ((DEBUG_INFO, "R_CPU_DMI_ACGR3S2 DMI after setting = %x\n", MmioRead32 (DmiBar + R_CPU_DMI_ACGR3S2)));
  }
}

/**
  Configure DMI Design Specific Configuration
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiDesignSpecificConfiguration (
  IN  UINT32       DmiBar
  )
{
  UINT32    Data32And;
  UINT32    Data32Or;

  //
  // Section 4.16 DownStream Port DMI specific in SIP16 Converged PCIe BWG 1.3 >>>
  //

  Data32And = (UINT32) ~B_PCIE_PCIECFG2_RLLG3R;
  MmioAnd32 (DmiBar + R_PCIE_PCIECFG2, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_PCIECFG2 DMI after setting = %x\n", MmioRead32 (DmiBar + R_PCIE_PCIECFG2)));

  Data32And = (UINT32)~(B_PCIE_DC_DCT0C |B_PCIE_DC_COM);
  MmioAnd32 (DmiBar + R_PCIE_DC, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_DC after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_DC)));

  Data32And = (UINT32)~(B_PCIE_PCIEALC_SSRLD | B_PCIE_PCIEALC_SSRRS);
  MmioAnd32 (DmiBar + R_PCIE_PCIEALC, Data32And);

  //cpu.dmi.cfg.dc.dct1c = 0x0
  Data32And = (UINT32)~(B_PCIE_DC_DCT1C);
  MmioAnd32(DmiBar + R_PCIE_DC, Data32And);

  //cpu.dmi.cfg.ipcs.imps = 0x7
  Data32And = (UINT32)~(B_PCIE_IPCS_IMPS_MASK);
  Data32Or = (V_PCIE_IPCS_IMPS << B_PCIE_IPCS_IMPS_OFFSET);
  MmioAndThenOr32 (DmiBar + R_PCIE_IPCS, Data32And, Data32Or);

  //cpu.dmi.cfg.ccfg.uprd = 0x0
  //cpu.dmi.cfg.ccfg.upsd = 0x0
  //cpu.dmi.cfg.ccfg.unrs = 0x7
  //cpu.dmi.cfg.ccfg.uprs = 0x7
  Data32And = (UINT32) ~(B_PCIE_CCFG_UNRD_MASK | B_PCIE_CCFG_UPSD | B_PCIE_CCFG_UNRS_MASK | B_PCIE_CCFG_UPRS_MASK);
  Data32Or = (UINT32)(V_PCIE_CCFG_UNRS_64B << B_PCIE_CCFG_UNRS_OFFSET) | (UINT32)(V_PCIE_CCFG_UPRS_64B << B_PCIE_CCFG_UPRS_OFFSET);
  MmioAndThenOr32 (DmiBar + R_PCIE_CCFG, Data32And, Data32Or);
  DEBUG ((DEBUG_INFO, "R_PCIE_CCFG after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_CCFG)));

  Data32And = (UINT32)~(B_PCIE_ACRG3_RRXDME | B_PCIE_ACRG3_ADESKEW_DIS);
  MmioAnd32 (DmiBar + R_PCIE_ACRG3, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_ACRG3 after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_ACRG3)));

  Data32And = (UINT32)~B_PCIE_PWRCTL_DARECE;
  MmioAnd32 (DmiBar + R_PCIE_PWRCTL, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_PWRCTL after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_PWRCTL)));

  if(IsDmiGen4Supported ()){
    //
    // Enable Logical Idle framing Error Check Filter to 0x1
    //
    MmioAndThenOr32 (
      DmiBar + R_CPU_DMI16_PWRCTL,
      (UINT32)~0u,
      B_CPU_DMI16_PWRCTL_LIFECF
      );
  }

  Data32And = (UINT32)~B_PCIE_PCIEDBG_LDSWQRP;
  MmioAnd32 (DmiBar + R_PCIE_PCIEDBG, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_PCIEDBG after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_PCIEDBG)));

  Data32And = (UINT32)~(B_PCIE_ADVMCTRL_ACCRM | B_PCIE_ADVMCTRL_RXL0DC | B_PCIE_ADVMCTRL_RRLLCL | B_PCIE_ADVMCTRL_RLLG12R);
  Data32Or = (UINT32)(B_PCIE_ADVMCTRL_INRXL0CTRL | B_PCIE_ADVMCTRL_EIOSDISDS | B_PCIE_ADVMCTRL_EIOSMASKRX | B_PCIE_ADVMCTRL_G3STFER | (0x6 << B_PCIE_ADVMCTRL_PMREQCWC_OFFSET));
  MmioAndThenOr32 (
    DmiBar + R_PCIE_ADVMCTRL,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_PCIE_ADVMCTRL after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_ADVMCTRL)));

}

/**
  Configure DMI Enabling
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiEnabling (
  IN  UINT32       DmiBar
  )
{
  UINT32    Data32And;

  //
  // Section 4.26 DownStream Port DMI specific in SIP16 Converged PCIe BWG 0.93 >>>
  //
  Data32And = (UINT32)~(B_PCIE_PCIEALC_BLKPAPC | B_PCIE_PCIEALC_BLKDQDA | B_PCIE_PCIEALC_BLKDQDASD);
  MmioAnd32 (DmiBar + R_PCIE_PCIEALC, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_PCIEALC after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_PCIEALC)));
}

/**
  Configure DMI 10 Bit Tag and Scaled Flow Control 
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmi10BitTagAndScaledFlowControl (
  IN  UINT32       DmiBar
  )
{
  //
  // 4.32 10 Bit Tag and Scaled Flow Control DMI specific in SIP16 Converged PCIe BWG 0.93 >>>
  //
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_DCAP2,
    (UINT32) ~(B_CPU_DMI16_DCAP2_PX10BTRS | B_CPU_DMI16_DCAP2_PX10BTCS),
    0
    );
  //
  // Program Fabric 10-bit Tag Support Enable (F10BTSE) 0x5BC[24] = 0x0
  //
  MmioAnd32 (DmiBar + R_PCIE_ADVMCTRL, (UINT32) ~B_PCIE_ADVMCTRL_F10BTSE);
  //
  //  Program the Scaled flow control 0xA94[0] to 1
  //
  MmioOr32 (DmiBar + R_CPU_DMI16_DLFCAP, (UINT32)B_CPU_DMI16_DLFCAP_LSFCS);
}
/**
  Configure CPU DMI Rx margin
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiRxMarginProgramming (
  IN  UINT32       DmiBar
  )
{
  UINT32    Data32And;
  UINT32    Data32Or;
  //
  // Rx margin programming as per BWG
  //
  /// Program R_CPU_DMI16_RXMC1[C90]
  /// Set C90[26:31] MSRVS to 0x19
  /// Set C90[20:25] MSRTS to 0x63
  /// Set C90[13:14] TMSLOP to 0x1
  /// Set C90[11:12] VMSLOP to 0x1
  /// Set C90[9] MSRM to 0x0
  /// Set C90[4:8] MMNOLS to 0x1
  /// Set C90[3] MVS to 0x0
  /// Set C90[2] MILRTS to 0x1
  /// Set C90[2] MIUDVMS to 0x0
  /// Set C90[2] MIESS to 0x0
  ///
  Data32And = (UINT32) ~(B_CPU_DMI16_RXMC1_MMNOLS_MASK | B_CPU_DMI16_RXMC1_VMSLOP_MASK | B_CPU_DMI16_RXMC1_TMSLOP_MASK | B_CPU_DMI16_RXMC1_MSRTS_MASK | B_CPU_DMI16_RXMC1_MSRVS_MASK | B_CPU_DMI16_RXMC1_MSRM | B_CPU_DMI16_RXMC1_MVS | B_CPU_DMI16_RXMC1_MILRTS | B_CPU_DMI16_RXMC1_MIUDVMS | B_CPU_DMI16_RXMC1_MIESS);
  Data32Or = ((V_CPU_DMI16_RXMC1_MMNOLS << B_CPU_DMI16_RXMC1_MMNOLS_OFFSET) | (V_CPU_DMI16_RXMC1_VMSLOP << B_CPU_DMI16_RXMC1_VMSLOP_OFFSET) | (V_CPU_DMI16_RXMC1_TMSLOP << B_CPU_DMI16_RXMC1_TMSLOP_OFFSET) | (V_CPU_DMI16_RXMC1_MSRTS << B_CPU_DMI16_RXMC1_MSRTS_OFFSET) | (V_CPU_DMI16_RXMC1_MSRVS << B_CPU_DMI16_RXMC1_MSRVS_OFFSET));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_RXMC1, Data32And, Data32Or);
  DEBUG((DEBUG_INFO, "RXMC1 : %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_RXMC1)));
  ///
  /// Program R_CPU_DMI16_RXMC2[C94]
  /// Set C94[19:24] MNOTSS to 0x20
  /// Set C94[18:13] MMTOS to 0x28
  /// Set C94[12:6] MNOVSS to 0x28
  /// Set C94[5:0] MMVOS to 0x0
  ///
  Data32And = (UINT32) ~(B_CPU_DMI16_RXMC2_MNOTSS_MASK | B_CPU_DMI16_RXMC2_MMTOS_MASK | B_CPU_DMI16_RXMC2_MNOVSS_MASK | B_CPU_DMI16_RXMC2_MMVOS_MASK);
  Data32Or = ((V_CPU_DMI16_RXMC2_MNOTSS << B_CPU_DMI16_RXMC2_MNOTSS_OFFSET) | (V_CPU_DMI16_RXMC2_MMTOS << B_CPU_DMI16_RXMC2_MMTOS_OFFSET) | (V_CPU_DMI16_RXMC2_MNOVSS << B_CPU_DMI16_RXMC2_MNOVSS_OFFSET) | (V_CPU_DMI16_RXMC2_MMVOS << B_CPU_DMI16_RXMC2_MMVOS_OFFSET));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_RXMC2, Data32And, Data32Or);
  DEBUG((DEBUG_INFO, "RXMC2 : %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_RXMC2)));
}

/**
  Configure CPU DMI Phy Recal Request
  @param[in] DmiBar         Dmi Base Address
**/
VOID
ConfigureCpuDmiPhyRecalRequest (
  IN  UINT32       DmiBar
  )
{
  UINT32    Data32And;
  UINT32    Data32Or;

  Data32And = (UINT32) ~(B_CPU_DMI16_MPC2_ORCE_MASK);
  Data32Or = (UINT32)((V_CPU_DMI16_MPC2_ORCE << B_CPU_DMI16_MPC2_ORCE_OFFSET));
  MmioAndThenOr32 (DmiBar +  R_CPU_DMI16_MPC2, Data32And, Data32Or);
  DEBUG ((DEBUG_INFO, "R_CPU_DMI16_MPC2 after setting = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_MPC2)));

}

/**
  Configure DMI MultiVC support
  @param[in] DmiBar                 DmiBar
  @param[in] CpuDmiPreMemConfig     Instance of CPU_DMI_PREMEM_CONFIG
**/
VOID
ConfigureCpuDmiMultiVC (
  IN  UINT32                       DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig
  )
{
  UINT32    Data32Or;
  UINT32    Data32And;

  //
  // Section 4.31 DownStream Port DMI specific in SIP16 Converged PCIe BWG 1.3 >>>
  //
  Data32And = (UINT32)~B_PCIE_PVCCR1_EVCC_MASK;
  Data32Or = (UINT32)(V_PCIE_PVCCR1_EVCC_3_VC << B_PCIE_PVCCR1_EVCC_OFFSET);
  MmioAndThenOr32 (
    DmiBar + R_PCIE_PVCCR1,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_PCIE_PVCCR1 after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_PVCCR1)));

  Data32And = (UINT32)~B_PCIE_V0VCRC_MTS_MASK;
  MmioAnd32 (DmiBar + R_PCIE_V0VCRC, Data32And);
  DEBUG ((DEBUG_INFO, "R_PCIE_V0VCRC after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_V0VCRC)));


  Data32And = (UINT32)~(B_PCIE_VC0CTL_TVM_MASK | V_CPU_DMI_V0CTL_ETVM_MASK);
  Data32Or = (UINT32)(0x3E << B_PCIE_VC0CTL_TVM_OFFSET);
  MmioAndThenOr32 (DmiBar + R_PCIE_VC0CTL, Data32And, Data32Or);
  DEBUG ((DEBUG_INFO, "R_PCIE_VC0CTL after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_VC0CTL)));

  Data32And = (UINT32)~(B_PCIE_VC1CTL_TVM_MASK | B_PCIE_VC1CTL_ID_MASK | B_PCIE_VC1CTL_EN_OFFSET | B_PCIE_VC1CTL_ETVM_MASK);
  Data32Or = (UINT32)((B_PCIE_VC1CTL_TVM | V_PCIE_VC1CTL_ID_ONE << B_PCIE_VC1CTL_ID_OFFSET)
      | B_PCIE_VC1CTL_EN);
  MmioAndThenOr32 (
    DmiBar + R_PCIE_VC1CTL,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_PCIE_VC1CTL after setting DMI = %x\n", MmioRead32 (DmiBar + R_PCIE_VC1CTL)));

  Data32And = (UINT32)~(B_CPU_DMI16_VMCTL_TVM_MASK | B_CPU_DMI16_VMCTL_ID_MASK | B_CPU_DMI16_VMCTL_EN_MASK | B_CPU_DMI16_VMCTL_ETVM_MASK);
  Data32Or  = (UINT32)(B_CPU_DMI16_VMCTL_TVM | (V_CPU_DMI16_VMCTL_ID_TWO << B_CPU_DMI16_VMCTL_ID_OFFSET) | B_CPU_DMI16_VMCTL_EN);

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_VMCTL,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "DmiBar + R_CPU_DMI16_VMCTL = %x \n", MmioRead32 (DmiBar + R_CPU_DMI16_VMCTL)));
}

/*
  Program registers for Elastic Buffer

  @param[in] DmiBar                 Cpu DmiBar
*/
VOID
EFIAPI
CpuDmiElasticBufferProgramming (
  IN  UINT32       DmiBar
)
{
  UINT32  Data32Or;
  UINT32  Data32And;
  DEBUG((DEBUG_INFO, "Cpu Dmi ElasticBufferProgramming Start"));

  Data32And = (UINT32)~(B_CPU_DMI_ACGR3S2_G1EBM | B_CPU_DMI_ACGR3S2_G2EBM | B_CPU_DMI_ACGR3S2_G3EBM | B_CPU_DMI_ACGR3S2_G4EBM);
  Data32Or = (UINT32)(B_CPU_DMI_ACGR3S2_G1EBM | B_CPU_DMI_ACGR3S2_G2EBM);

  MmioAndThenOr32(DmiBar + R_CPU_DMI_ACGR3S2, Data32And, Data32Or);
  DEBUG((DEBUG_INFO, "Cpu Dmi ElasticBufferProgramming End"));
  DEBUG ((DEBUG_INFO, "R_CPU_DMI_ACGR3S after setting = %x \n", MmioRead32 (DmiBar + R_CPU_DMI_ACGR3S2)));
}

VOID
CpuDmiGen3PresetToCoeff (
  IN  UINT32       DmiBar
  )
{
  //
  // Before training to GEN3 Configure Lane0 P0-P10 Preset Coefficient mapping based on recommendation for CPU DMI
  //
  DEBUG ((DEBUG_INFO, "CpuDmiGen3PresetToCoeff!\n"));
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P0P1PCM, 0x009CC023);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P1P2P3PCM, 0x29280948);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P3P4PCM, 0x2F000180);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P5P6PCM, 0x06A4016A);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P6P7P8PCM, 0x23285800);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P8P9PCM, 0x00227186);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0P10PCM, 0x0000F020);
  MmioWrite32 (DmiBar + R_CPU_DMI16_L0LFFS, 0x00002F0F);
}
/**
  Set Gen3 coefficient list entry.

  @param[in] DmiBar      DmiBar
  @param[in] ListEntry   ListEntry (0-9)
  @param[in] Cm          C-1
  @param[in] Cp          C+1
**/
VOID
CpuDmiSetGen3Presets (
  IN  UINT32 DmiBar,
  IN  UINT32 ListEntry,
  IN  UINT32 Cm,
  IN  UINT32 Cp
  )
{
  UINT32  PreReg;
  UINT32  PostReg;
  UINT32  PreField;
  UINT32  PostField;
  UINT32  Data32And;
  UINT32  Data32Or;

  DEBUG ((DEBUG_VERBOSE, "CpuDmiSetGen3Presets Start!\n"));

  ASSERT (ListEntry < 14);
  ASSERT ((Cm & ~0x3F) == 0);
  ASSERT ((Cp & ~0x3F) == 0);
  ///
  /// CPU DMI has 7 pairs of coefficients Cm (Co-efficient minus) and Cp (Co-efficient Plus) which is stored in RTPCL registers.
  /// Each of this is stored in 5 bitfields in RTPCL and is covered in 4 registers.
  ///
  PreReg    = ((ListEntry * 2)) / 5;
  PreField  = ((ListEntry * 2)) % 5;
  PostReg   = ((ListEntry * 2) + 1) / 5;
  PostField = ((ListEntry * 2) + 1) % 5;

  ASSERT (PreReg  < 4);
  ASSERT (PostReg < 4);

  Data32And = (UINT32) ~(0x3F << (6 * PreField));
  Data32Or  = (Cm << (6 * PreField));
  ASSERT ((Data32And & Data32Or) == 0);
  MmioAndThenOr32 (DmiBar + R_CPU_DMI_RTPCL1 + (PreReg  * 4), Data32And, Data32Or);

  DEBUG ((DEBUG_INFO, "ListEntry = %x offset = %x R_CPU_DMI_RTPCL1 = %x\n",ListEntry,
  (DmiBar + R_CPU_DMI_RTPCL1 + (PreReg * 4)), MmioRead32(DmiBar + R_CPU_DMI_RTPCL1 + (PreReg * 4))));

  Data32And = (UINT32) ~(0x3F << (6 * PostField));
  Data32Or  = (Cp << (6 * PostField));
  ASSERT ((Data32And & Data32Or) == 0);
  MmioAndThenOr32 (DmiBar + R_CPU_DMI_RTPCL1 + (PostReg * 4), Data32And, Data32Or);
  DEBUG ((DEBUG_INFO, "ListEntry = %x offset = %x R_CPU_DMI_RTPCL1 = %x\n",ListEntry,
  (DmiBar + R_CPU_DMI_RTPCL1 + (PostReg * 4)), MmioRead32(DmiBar + R_CPU_DMI_RTPCL1 + (PostReg * 4))));

  DEBUG ((DEBUG_VERBOSE, "CpuDmiSetGen3Presets End!\n"));
}

/**
  Configure DMI Hweq
  @param[in] DmiBar                 DmiBar
  @param[in] CpuDmiPreMemConfig     Instance of CPU_DMI_PREMEM_CONFIG
**/
VOID
ConfigureCpuDmiGen3HwEq (
  IN  UINT32                       DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig,
  IN  UINT8                        DmiEqMode
  )
{
  UINT32           Data32And;
  UINT32           Data32Or;
  UINTN            LaneIndex;
  UINT32           LaneRegisterIndex;
  UINT32           LaneIndexInsideRegister;
  UINT8            Gen3NumberOfPresetCoeffList;
  UINT8            CpuDmiGen3PresetCoeffSelection;
  UINT8            Gen3PcetTimer;
  UINT8            Gen3TsLockTimer;
  UINT32           PreCursorReg;
  UINT32           PreCursorField;
  UINT32           PostCursorReg;
  UINT32           PostCursorField;
  UINT32           PreCursor;
  UINT32           PostCursor;

  LaneIndex                      = 0;
  LaneRegisterIndex              = 0;
  LaneIndexInsideRegister        = 0;
  CpuDmiGen3PresetCoeffSelection = 0;
  Gen3PcetTimer                  = 0;
  Gen3TsLockTimer                = 0;
  PreCursorReg                   = 0;
  PreCursorField                 = 0;
  PostCursorReg                  = 0;
  PostCursorField                = 0;
  PreCursor                      = 0;
  PostCursor                     = 0;
  //
  // Step1:Program all the preset-coeff mapping registers
  //
  CpuDmiGen3PresetToCoeff(DmiBar);

  //
  // Step3:Program RTPCL1.PCM = 0 to enable Preset mode - Gen3 Preset/Coefficient Mode Selection
  //
  CpuDmiGen3PresetCoeffSelection = CpuDmiPreMemConfig->Gen3RtcoRtpoEnable;
  DEBUG ((DEBUG_INFO, "Gen3 Preset/Coefficient Mode Selection %x\n", CpuDmiGen3PresetCoeffSelection));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI_RTPCL1, (UINT32)~(B_CPU_DMI_RTPCL1_PCM), (CpuDmiGen3PresetCoeffSelection << B_CPU_DMI_RTPCL1_PCM_OFFSET));
  // LTCO enable
  DEBUG ((DEBUG_INFO, "Gen3 Gen3LtcoEnable %x\n", CpuDmiPreMemConfig->Gen3LtcoEnable));
  if (CpuDmiPreMemConfig->Gen3LtcoEnable == 1) {
    for (LaneIndex = 0; LaneIndex < 4 ; LaneIndex ++) {
      PreCursor  = CpuDmiPreMemConfig->DmiGen3Ltcpre[LaneIndex];
      PostCursor = CpuDmiPreMemConfig->DmiGen3Ltcpo[LaneIndex];

      ASSERT ((PreCursor & ~0x3F) == 0);
      ASSERT ((PostCursor & ~0x3F) == 0);
      //
      // Each of the local transmitter override registers
      // holds configuration fields for 2 lanes.
      // The layout of the register is as follows
      // lower lane pre-cursor value
      // lower lane post-cursor value
      // upper lane pre-cursor value
      // upper lane post-cursor value
      // lower lane local transmitter override enable
      // upper lane local transmitter override enable
      // Cursor values fields are 6 bits wide.
      //
      LaneRegisterIndex = LaneIndex / 2;
      LaneIndexInsideRegister = LaneIndex % 2;
      MmioOr32 (
        DmiBar + R_CPU_DMI16_LTCO1 + (4 * LaneRegisterIndex),
        B_CPU_DMI16_L0246TCOE << LaneIndexInsideRegister
        );
      //
      // We program the LTCXX register in 2 writes since according to PCIe BWG
      // the pre and post cursor values must be valid at the time of setting the
      // override enable bits.
      //
      PreCursorReg    = (LaneIndex * 2) / 4;
      PreCursorField  = (LaneIndex * 2) % 4;
      PostCursorReg   = ((LaneIndex * 2) + 1) / 4;
      PostCursorField = ((LaneIndex * 2) + 1) % 4;

      DEBUG ((DEBUG_INFO, "Gen3 Offset = %x LaneIndex = %d PreCursor = %d\n",(DmiBar + R_CPU_DMI16_LTCO1), LaneIndex, PreCursor));
      Data32And = (UINT32) ~(0x3F << (6 * PreCursorField));
      Data32Or  = (PreCursor << (6 * PreCursorField));
      ASSERT ((Data32And & Data32Or) == 0);
      MmioAndThenOr32 (DmiBar + R_CPU_DMI16_LTCO1 + (PreCursorReg * 4), Data32And, Data32Or);

      DEBUG ((DEBUG_INFO, "Gen3 Offset = %x LaneIndex = %d PostCursor = %d\n",(DmiBar + R_CPU_DMI16_LTCO1), LaneIndex, PostCursor));
      Data32And = (UINT32) ~(0x3F << (6 * PostCursorField));
      Data32Or  = (PostCursor << (6 * PostCursorField));
      ASSERT ((Data32And & Data32Or) == 0);
      MmioAndThenOr32 (DmiBar + R_CPU_DMI16_LTCO1 + (PostCursorReg * 4), Data32And, Data32Or);
      DEBUG ((DEBUG_INFO, "LTCO1: %x\n", MmioRead32(DmiBar + R_CPU_DMI16_LTCO1)));
    }
    //
    // for ltco34
    //
    for (LaneIndex = 0; LaneIndex < 4 ; LaneIndex ++) {
      PreCursor = CpuDmiPreMemConfig->DmiGen3Ltcpre[LaneIndex];
      PostCursor = CpuDmiPreMemConfig->DmiGen3Ltcpo[LaneIndex];
      ASSERT ((PreCursor & ~0x3F) == 0);
      ASSERT ((PostCursor & ~0x3F) == 0);
      //
      // Each of the local transmitter override registers
      // holds configuration fields for 2 lanes.
      // The layout of the register is as follows
      // lower lane pre-cursor value
      // lower lane post-cursor value
      // upper lane pre-cursor value
      // upper lane post-cursor value
      // lower lane local transmitter override enable
      // upper lane local transmitter override enable
      // Cursor values fields are 6 bits wide.
      //
      LaneRegisterIndex = LaneIndex / 2;
      LaneIndexInsideRegister = LaneIndex % 2;
      MmioOr32 (
        DmiBar + R_CPU_DMI16_LTCO3 + (4 * LaneRegisterIndex),
        B_CPU_DMI16_L0246TCOE << LaneIndexInsideRegister
        );
      //
      // We program the LTCXX register in 2 writes since according to PCIe BWG
      // the pre and post cursor values must be valid at the time of setting the
      // override enable bits.
      //
      PreCursorReg    = (LaneIndex * 2) / 4;
      PreCursorField  = (LaneIndex * 2) % 4;
      PostCursorReg   = ((LaneIndex * 2) + 1) / 4;
      PostCursorField = ((LaneIndex * 2) + 1) % 4;

      DEBUG ((DEBUG_INFO, "Gen3 Offset = %x LaneIndex = %d PreCursor = %d\n",(DmiBar + R_CPU_DMI16_LTCO3), LaneIndex, PreCursor));
      Data32And = (UINT32) ~(0x3F << (6 * PreCursorField));
      Data32Or  = (PreCursor << (6 * PreCursorField));
      ASSERT ((Data32And & Data32Or) == 0);
      MmioAndThenOr32 (DmiBar + R_CPU_DMI16_LTCO3 + (PreCursorReg * 4), Data32And, Data32Or);

      DEBUG ((DEBUG_INFO, "Gen3 Offset = %x LaneIndex = %d PostCursor = %d\n",(DmiBar + R_CPU_DMI16_LTCO3), LaneIndex, PostCursor));
      Data32And = (UINT32) ~(0x3F << (6 * PostCursorField));
      Data32Or  = (PostCursor << (6 * PostCursorField));
      ASSERT ((Data32And & Data32Or) == 0);
      MmioAndThenOr32 (DmiBar + R_CPU_DMI16_LTCO3 + (PostCursorReg * 4), Data32And, Data32Or);
      DEBUG ((DEBUG_INFO, "LTCO3: %x\n", MmioRead32(DmiBar + R_CPU_DMI16_LTCO3)));
    }
  }
  //
  //Step4:Program the Presets
  //
  for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex ++) {
    CpuDmiSetGen3Presets (
      DmiBar,
      LaneIndex,
      CpuDmiPreMemConfig->DmiHwEqGen3CoeffList[LaneIndex].Cm,
      CpuDmiPreMemConfig->DmiHwEqGen3CoeffList[LaneIndex].Cp
      );
  }
  //
  // Step5:Program EQCFG1.LEB to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~(B_CPU_DMI16_EQCFG1_LEB));
  //
  // Step6:Program EQCFG1.LEP23B to 0 so that Phase 2 and Phase 3 EQ is not bypass
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)~(B_CPU_DMI16_EQCFG1_LEP23B));

  if (CpuDmiPreMemConfig->Gen3EqPhase23Bypass == 0) {
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)~(B_CPU_DMI16_EQCFG1_LEP23B));
  } else {
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)(B_CPU_DMI16_EQCFG1_LEP23B));
  }

  //
  // Step7:Program EQCFG1.LEP3B to 0 so that Phase 3 EQ is not bypass
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)~(B_CPU_DMI16_EQCFG1_LEP3B));

  if (CpuDmiPreMemConfig->Gen3EqPhase3Bypass == 0) {
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)~(B_CPU_DMI16_EQCFG1_LEP3B));
  } else {
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG1,  (UINT32)(B_CPU_DMI16_EQCFG1_LEP3B));
  }

  //
  // Step8:Program EQCFG1 RTLEPCEB to 1 enable Hardware Search Algorithm
  //
  MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)B_CPU_DMI16_EQCFG1_RTLEPCEB);
  //
  // Step9:Program EQCFG1.RTPCOE to 1 enable Hardware Search Algorithm
  //
  MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)B_CPU_DMI16_EQCFG1_RTPCOE);
  //
  // Step10:Clear EQCFG1.HPCMQE to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~B_CPU_DMI16_EQCFG1_HPCMQE);
  //
  // Step11:Rx wait time for each new eq should be configured to 1us
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~B_CPU_DMI16_EQCFG1_RWTNEVE_MASK, (UINT32)V_CPU_DMI16_EQCFG1_RWTNEVE_1US << B_CPU_DMI16_EQCFG1_RWTNEVE_OFFSET);
  //
  // Step12: For Linear Mode, BIOS needs to program the EQCFG1.MFLNTL to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~B_CPU_DMI16_EQCFG1_MFLNTL);
  //
  // Step13: Program EQCFG4.PX8GTSWLPCE to 3 as per post silicon charecterization - Gen3 TS Lock Timer
  //
  Gen3TsLockTimer = 3;
  DEBUG ((DEBUG_INFO, "Gen3 TS Lock Timer = %d\n", Gen3TsLockTimer));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX8GTSWLPCE_MASK , (Gen3TsLockTimer << B_CPU_DMI16_EQCFG4_PX8GTSWLPCE_OFFSET));
  //
  // Step14: Program EQCFG1.TUPP to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~B_CPU_DMI16_EQCFG1_TUPP);
  //
  // Step15: Program EQCFG1.RUPP to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~B_CPU_DMI16_EQCFG1_RUPP);
  //
  // Step16: BIOS would program the Receiver Eye Margin Error Threshold and Multiplier to 4 errors; in
  // which the EQCFG2.REWMETM would be set to 00b and EQCFG2.REWMET would be set
  //  to 10h
  //
  Data32And = (UINT32)~(B_CPU_DMI16_EQCFG2_REWMETM |
                         B_CPU_DMI16_EQCFG2_REWMET);
  Data32Or = (0 << B_CPU_DMI16_EQCFG2_REWMETM_OFFSET) | 0x02; // REWMET = 2 (4 errors)
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG2, Data32And, Data32Or);
  //
  // Step17,18: Program EQCFG2.NTIC,EQCFG2.EMD  to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG2, (UINT32)~(B_CPU_DMI16_EQCFG2_NTIC | B_CPU_DMI16_EQCFG2_EMD));
  //
  // Step19: Program EQCFG2.PECT as below - Gen3 PCET Timer
  //
  Gen3PcetTimer = 4;
  DEBUG ((DEBUG_INFO, "Gen3 PCET timeout = %d ms\n",Gen3PcetTimer));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG2, (UINT32)~(B_CPU_DMI16_EQCFG2_PCET), (Gen3PcetTimer << B_CPU_DMI16_EQCFG2_PCET_OFFSET));
  //
  // Step20: Program EQCFG2.HAPCSB as below and clear HAPCCPIE - Gen3 Number of Preset/Coefficient List
  //
  Gen3NumberOfPresetCoeffList = 3;
  DEBUG ((DEBUG_INFO, "Number Of Preset/Coefficient List = %d\n", Gen3NumberOfPresetCoeffList));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG2, (UINT32)~B_CPU_DMI16_EQCFG2_HAPCSB, Gen3NumberOfPresetCoeffList << B_CPU_DMI16_EQCFG2_HAPCSB_OFFSET);
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~(B_CPU_DMI16_EQCFG1_HAPCCPIE));
  //
  // Step21,22: Program EQCFG2.NTEME and EQCFG2.MPEME to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG2, (UINT32)~(B_CPU_DMI16_EQCFG2_NTEME | B_CPU_DMI16_EQCFG2_MPEME));
  //
  // Step23,24: Program EQCFG1.MEQSMMFLNTL and EQCFG1.MFLNTL to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG1, (UINT32)~(B_CPU_DMI16_EQCFG1_MEQSMMFLNTL | B_CPU_DMI16_EQCFG1_MFLNTL));
  //
  // Step25: Program EQCFG1.REIC - value TBD in BWG - @TODO follow up with Arch to get the value and program it here
  //

  //
  // Step26: Program the HAEQ.HAPCCPI 0 to allow 1 iteration of Recovery.Equalization entry
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_HAEQ, (UINT32)~B_CPU_DMI16_HAEQ_HAPCCPI, 0 << B_CPU_DMI16_HAEQ_HAPCCPI_OFFSET);
  //
  // Step27-31: Program HAEQ.FOMEM to 0 | HAEQ.MACFOMC to 0 | HAEQ.SL to 0 | HAEQ.DL to 0xE | HAEQ.SFOMFM to 0
  //
  Data32And = (UINT32)~(B_CPU_DMI16_HAEQ_FOMEM |
                        B_CPU_DMI16_HAEQ_MACFOMC |
                        B_CPU_DMI16_HAEQ_SL |
                        B_CPU_DMI16_HAEQ_DL |
                        B_CPU_DMI16_HAEQ_SFOMFM);

  Data32Or = (0xE << B_CPU_DMI16_HAEQ_DL_OFFSET);
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_HAEQ, Data32And, Data32Or);
  //
  // Step32: Program the following register for the Downstream Port Transmitter Preset value to P7
  //
  DEBUG ((DEBUG_INFO, "Preset Programming = %x \n"));
  for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex +=2) {
  Data32And = (UINT32) ~(B_CPU_DMI16_L01EC_DPL0246TP_MASK | B_CPU_DMI16_L01EC_DPL0246RPH_MASK | B_CPU_DMI16_L01EC_DPL1357TP_MASK | B_CPU_DMI16_L01EC_DPL1357RPH_MASK);
  Data32Or = ((CpuDmiPreMemConfig->DmiGen3DsPortTxPreset[LaneIndex] << B_CPU_DMI16_L01EC_DPL0246TP_OFFSET) |
              (CpuDmiPreMemConfig->DmiGen3DsPortRxPreset[LaneIndex] << B_CPU_DMI16_L01EC_DPL0246RPH_OFFSET) |
              (CpuDmiPreMemConfig->DmiGen3DsPortTxPreset[LaneIndex + 1] << B_CPU_DMI16_L01EC_DPL1357TP_OFFSET) |
              (CpuDmiPreMemConfig->DmiGen3DsPortRxPreset[LaneIndex + 1] << B_CPU_DMI16_L01EC_DPL1357RPH_OFFSET));
  MmioAndThenOr32 (DmiBar + DmiGen3DsPortPreset[LaneIndex/2], Data32And, Data32Or);

  DEBUG ((DEBUG_INFO, "LaneIndex = %x offset = %x value = %x\n",LaneIndex, (DmiBar + DmiGen3DsPortPreset[LaneIndex/2]), MmioRead32 (DmiBar + DmiGen3DsPortPreset[LaneIndex/2])));
  }
  for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex +=2) {
    Data32And = (UINT32) ~(B_CPU_DMI16_L01EC_UPL0246TP_MASK | B_CPU_DMI16_L01EC_UPL0246RPH_MASK | B_CPU_DMI16_L01EC_UPL1357TP_MASK | B_CPU_DMI16_L01EC_UPL1357RPH_MASK);
    Data32Or = ((CpuDmiPreMemConfig->DmiGen3UsPortTxPreset[LaneIndex] << B_CPU_DMI16_L01EC_UPL0246TP_OFFSET) |
                (CpuDmiPreMemConfig->DmiGen3UsPortRxPreset[LaneIndex] << B_CPU_DMI16_L01EC_UPL0246RPH_OFFSET) |
                (CpuDmiPreMemConfig->DmiGen3UsPortTxPreset[LaneIndex + 1] << B_CPU_DMI16_L01EC_UPL1357TP_OFFSET) |
                (CpuDmiPreMemConfig->DmiGen3UsPortRxPreset[LaneIndex + 1] << B_CPU_DMI16_L01EC_UPL1357RPH_OFFSET));
    MmioAndThenOr32 (DmiBar + DmiGen3DsPortPreset[LaneIndex/2], Data32And, Data32Or);

  DEBUG ((DEBUG_INFO, "LaneIndex = %x offset = %x value = %x\n",LaneIndex, (DmiBar + DmiGen3DsPortPreset[LaneIndex/2]), MmioRead32 (DmiBar + DmiGen3DsPortPreset[LaneIndex/2])));
  }
}

VOID
CpuDmiGen4PresetToCoeff (
  IN  UINT32       DmiBar
  )
{
  //
  // Before training to GEN4 Configure 16.0 GT/s P0-P10 Preset Coefficient mapping based on recommendation for CPU DMI
  //
  DEBUG ((DEBUG_INFO, "CpuDmiGen4PresetToCoeff!\n"));

  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP0P1PCM, 0x009CC023);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP1P2P3PCM, 0X29280948);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP3P4PCM, 0X2F000180);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP5P6PCM, 0X06A4016A);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP6P7P8PCM, 0X23285800);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP8P9PCM, 0X00227186);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GP10PCM, 0X0000F020);
  MmioWrite32 (DmiBar + R_CPU_DMI16_PX16GLFFS, 0X00002F0F);
}
/**
  Set Gen4 coefficient list entry.

  @param[in] DmiBar      DmiBar
  @param[in] ListEntry   ListEntry (0-9)
  @param[in] Cm          C-1
  @param[in] Cp          C+1
**/
VOID
CpuDmiSetGen4Presets (
  IN  UINT32 DmiBar,
  IN  UINT32 ListEntry,
  IN  UINT32 Cm,
  IN  UINT32 Cp
  )
{
  UINT32  PreReg;
  UINT32  PostReg;
  UINT32  PreField;
  UINT32  PostField;
  UINT32  Data32And;
  UINT32  Data32Or;

  DEBUG ((DEBUG_VERBOSE, "CpuDmiSetGen4Presets Start!\n"));

  ASSERT (ListEntry < 20);
  ASSERT ((Cm & ~0x3F) == 0);
  ASSERT ((Cp & ~0x3F) == 0);
  ///
  /// CPU DMI has 10 pairs of coefficients Cm (Co-efficient minus) and Cp (Co-efficient Plus) which is stored in PX16GRTPCL registers.
  /// Each of this is stored in 5 bitfields in PX16GRTPCL and is covered in 7 registers.
  ///
  PreReg    = ((ListEntry * 2)) / 5;
  PreField  = ((ListEntry * 2)) % 5;
  PostReg   = ((ListEntry * 2) + 1) / 5;
  PostField = ((ListEntry * 2) + 1) % 5;

  ASSERT (PreReg  < 7);
  ASSERT (PostReg < 7);

  Data32And = (UINT32) ~(0x3F << (6 * PreField));
  Data32Or  = (Cm << (6 * PreField));
  ASSERT ((Data32And & Data32Or) == 0);
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PreReg  * 4), Data32And, Data32Or);

  DEBUG ((DEBUG_INFO, "ListEntry = %x offset = %x R_CPU_DMI16_PX16GRTPCL1 = %x\n",ListEntry,
  (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PreReg * 4)), MmioRead32(DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PreReg * 4))));

  Data32And = (UINT32) ~(0x3F << (6 * PostField));
  Data32Or  = (Cp << (6 * PostField));
  ASSERT ((Data32And & Data32Or) == 0);
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PostReg * 4), Data32And, Data32Or);

  DEBUG ((DEBUG_INFO, "ListEntry = %x offset = %x R_CPU_DMI16_PX16GRTPCL1 = %x\n",ListEntry,
  (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PostReg * 4)), MmioRead32(DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PostReg * 4))));

  DEBUG ((DEBUG_VERBOSE, "CpuDmiSetGen4Presets End!\n"));
}

/**
  Configure DMI Hweq
  @param[in] DmiBar                     Dmi Base Address
  @param[in] CPU_DMI_PREMEM_CONFIG      Dmi config block
**/
VOID
ConfigureCpuDmiGen4HwEq (
  IN  UINT32                        DmiBar,
  IN  CPU_DMI_PREMEM_CONFIG        *CpuDmiPreMemConfig,
  IN  UINT8                        DmiEqMode
  )
{
  UINT32           Data32And;
  UINT32           Data32Or;
  UINTN            LaneIndex;
  UINT32           LaneRegisterIndex;
  UINT32           LaneIndexInsideRegister;
  UINT8            Gen4NumberOfPresetCoeffList;
  UINT8            CpuDmiGen4PresetCoeffSelection;
  UINT8            Gen4PcetTimer;
  UINT8            Gen4TsLockTimer;

  DEBUG ((DEBUG_INFO, "CpuDmiGen4HardwareEq Start!\n"));

  LaneIndex                      = 0;
  LaneRegisterIndex              = 0;
  LaneIndexInsideRegister        = 0;
  CpuDmiGen4PresetCoeffSelection = 0;
  Gen4PcetTimer                  = 0;
  Gen4TsLockTimer                = 0;
  //
  //
  // Step1:Program all the preset-coeff mapping registers
  //
  CpuDmiGen4PresetToCoeff(DmiBar);

  //
  // Step3:Program RTPCL1.PCM = 0 to enable Preset mode - Gen4 Preset/Coefficient Mode Selection
  //
  CpuDmiGen4PresetCoeffSelection = CpuDmiPreMemConfig->Gen4RtcoRtpoEnable;
  DEBUG ((DEBUG_INFO, "Gen4 Preset/Coefficient Mode Selection %x\n", CpuDmiGen4PresetCoeffSelection));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_PX16GRTPCL1, (UINT32)~(B_CPU_DMI16_PX16GRTPCL1_PCM), (CpuDmiGen4PresetCoeffSelection << B_CPU_DMI16_PX16GRTPCL1_PCM_OFFSET));
  // LTCO enable
  if (CpuDmiPreMemConfig->Gen4LtcoEnable == 1) {
    for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex ++) {
      ASSERT ((CpuDmiPreMemConfig->DmiGen4Ltcpre[LaneIndex] & ~0x3F) == 0);
      ASSERT ((CpuDmiPreMemConfig->DmiGen4Ltcpo[LaneIndex] & ~0x3F) == 0);
      //
      // Each of the local transmitter override registers
      // holds configuration fields for 2 lanes.
      // The layout of the register is as follows
      // lower lane pre-cursor value
      // lower lane post-cursor value
      // upper lane pre-cursor value
      // upper lane post-cursor value
      // lower lane local transmitter override enable
      // upper lane local transmitter override enable
      // Cursor values fields are 6 bits wide.
      //
      LaneRegisterIndex = LaneIndex / 2;
      LaneIndexInsideRegister = LaneIndex % 2;
      //
      // We program the LTCXX register in 2 writes since according to PCIe BWG
      // the pre and post cursor values must be valid at the time of setting the
      // override enable bits.
      //
      MmioAndThenOr32 (
        DmiBar + R_CPU_DMI16_PX16GLTCO1 + (4 * LaneRegisterIndex),
        (UINT32) ~((0x3F << (6 * LaneIndexInsideRegister)) | (0x3F << (12 * LaneIndexInsideRegister))),
        (CpuDmiPreMemConfig->DmiGen4Ltcpre[LaneIndex] << (6 * LaneIndexInsideRegister) | (CpuDmiPreMemConfig->DmiGen4Ltcpo[LaneIndex] << (12 * LaneIndexInsideRegister)))
        );

      MmioOr32 (
        DmiBar + R_CPU_DMI16_PX16GLTCO1 + (4 * LaneRegisterIndex),
        B_CPU_DMI16_PX16GLTCO1_L0246TCOE << LaneIndexInsideRegister
        );
      }
    }

  //
  // Step4:Program the Presets
  //
  for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex ++) {
    CpuDmiSetGen4Presets (
      DmiBar,
      LaneIndex,
      CpuDmiPreMemConfig->DmiHwEqGen4CoeffList[LaneIndex].Cm,
      CpuDmiPreMemConfig->DmiHwEqGen4CoeffList[LaneIndex].Cp
      );
  }
  //
  // Step5:Program EQCFG4.PX16GLEP23B to 0 so that Phase 2 and Phase 3 EQ is not bypass
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GLEP23B));

  if (CpuDmiPreMemConfig->Gen4EqPhase23Bypass == 0) {
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GLEP23B));
  } else {
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)(B_CPU_DMI16_EQCFG4_PX16GLEP23B));
  }

  //
  // Step6:Program EQCFG4.PX16GLEP3B to 0 so that Phase 3 EQ is not bypass
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GLEP3B));

  if (CpuDmiPreMemConfig->Gen4EqPhase3Bypass == 0) {
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GLEP3B));
  } else {
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG4,  (UINT32)(B_CPU_DMI16_EQCFG4_PX16GLEP3B));
  }
  if (DmiEqMode == DmiLinearEq) {
    //
    // Step8:Program EQCFG1 RTLEPCEB to 1 enable Hardware Search Algorithm
    //
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)B_CPU_DMI16_EQCFG4_PX16GLEPCEB);
    //
    // Step9:Program EQCFG1.RTPCOE to 1 enable Hardware Search Algorithm
    //
    MmioOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)B_CPU_DMI16_EQCFG4_PX16GRTPCOE);
  } else {
    //
    // Step7:Program EQCFG4.PX16GRTLEPCEB to 0 to enable HWEQ
    //
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GLEPCEB);
    //
    // Step8:Program EQCFG4.PX16GRTPCOE to 0 enable Hardware Search Algorithm
    //
    MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GRTPCOE);
  }
  //
  // Step9,10:Rx wait time for each new eq should be configured to 1us
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GRWTNEVE_MASK, (UINT32)V_CPU_DMI16_EQCFG4_PX16GRWTNEVE_1US << B_CPU_DMI16_EQCFG4_PX16GRWTNEVE_OFFSET);
  //
  // Step11: For Linear Mode, BIOS needs to program the EQCFG4.PX16GMFLNTL to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GMFLNTL);
  //
  // Step12: Program EQCFG4.PX16GTSWLPCE to 0 // Program it to 4 (5us) as per post silicon recommendation - Gen4 TS Lock Timer
  //
  Gen4TsLockTimer = 4;
  DEBUG((DEBUG_INFO, "Gen4 TS Lock Timer = %d \n", Gen4TsLockTimer));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GTSWLPCE_MASK, (Gen4TsLockTimer << B_CPU_DMI16_EQCFG4_PX16GTSWLPCE_OFFSET));
  // Step13:Rx wait time for each new eq should be configured to 3us
  //
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GRWTNEVE_MASK, ((UINT32)V_CPU_DMI16_EQCFG4_PX16GRWTNEVE_3US << B_CPU_DMI16_EQCFG4_PX16GRWTNEVE_OFFSET));
  //
  // Step14: Program the HAEQ.HAPCCPI 0 to allow 1 iteration of Recovery.Equalization entry
  // @ TODO : Follow up with IP team on the value
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~B_CPU_DMI16_EQCFG4_PX16GHAPCCPI_MASK, 2 << B_CPU_DMI16_EQCFG4_PX16GHAPCCPI_OFFSET);
  //
  // Step15: Program EQCFG5.HAPCSB as below and clear HAPCCPIE
  //
  Gen4NumberOfPresetCoeffList = 3;
  DEBUG((DEBUG_INFO, "Gen4 Number of Preset/Coefficient = %d\n", Gen4NumberOfPresetCoeffList));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG5, (UINT32)~B_CPU_DMI16_EQCFG5_HAPCSB_MASK, Gen4NumberOfPresetCoeffList << B_CPU_DMI16_EQCFG5_HAPCSB_OFFSET);
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GHAPCCPIE));
  //
  // Step16,17: Program EQCFG4.PX16GMEQSMMFLNTL and EQCFG4.PX16GMFLNTL to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GMEQSMMFLNTL | B_CPU_DMI16_EQCFG4_PX16GMFLNTL));
  //
  // Step18: Program EQCFG4.PX16GREIC to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG4, (UINT32)~(B_CPU_DMI16_EQCFG4_PX16GREIC));
  //
  // Step19,20: Program EQCFG5.NTIC,EQCFG5.EMD to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG5, (UINT32)~(B_CPU_DMI16_EQCFG5_NTIC_MASK | B_CPU_DMI16_EQCFG5_EMD));
  //
  // Step21: Program EQCFG2.PECT as below - Gen4 PCET Timer
  //
  Gen4PcetTimer = 4;
  DEBUG ((DEBUG_INFO, "Gen4 PCET timeout = %d ms\n",Gen4PcetTimer));
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_EQCFG5, (UINT32)~(B_CPU_DMI16_EQCFG5_PCET_MASK), (Gen4PcetTimer << B_CPU_DMI16_EQCFG5_PCET_OFFSET));
  //
  // Step22,23: Program EQCFG5.NTEME and EQCFG5.MPEME to 0
  //
  MmioAnd32 (DmiBar + R_CPU_DMI16_EQCFG5, (UINT32)~(B_CPU_DMI16_EQCFG5_NTEME | B_CPU_DMI16_EQCFG5_MPEME));
  //
  // Step24: Program the following register for the Downstream Port Transmitter Preset value to P7
  //
  if(CpuDmiPreMemConfig->DmiGen4DsPresetEnable == 1) {
    for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex +=2) {
    Data32And = (UINT32) ~(B_CPU_DMI16_PL16L01EC_DP16L0246TP_MASK | B_CPU_DMI16_PL16L01EC_DP16L1357TP_MASK);
    Data32Or = ((CpuDmiPreMemConfig->DmiGen4DsPortTxPreset[LaneIndex] << B_CPU_DMI16_PL16L01EC_DP16L0246TP_OFFSET) |
                (CpuDmiPreMemConfig->DmiGen4DsPortTxPreset[LaneIndex + 1] << B_CPU_DMI16_PL16L01EC_DP16L1357TP_OFFSET));
    MmioAndThenOr32 (DmiBar + DmiGen4DsPortPreset[LaneIndex/2], Data32And, Data32Or);
  }
  }
  if(CpuDmiPreMemConfig->DmiGen4UsPresetEnable == 1) {
    for (LaneIndex = 0; LaneIndex < GetMaxDmiLanes(); LaneIndex +=2) {
      Data32And = (UINT32) ~(B_CPU_DMI16_PL16L01EC_UP16L0246TP_MASK | B_CPU_DMI16_PL16L01EC_UP16L1357TP_MASK);
      Data32Or = ((CpuDmiPreMemConfig->DmiGen4UsPortTxPreset[LaneIndex] << B_CPU_DMI16_PL16L01EC_UP16L0246TP_OFFSET) |
                  (CpuDmiPreMemConfig->DmiGen4UsPortTxPreset[LaneIndex + 1] << B_CPU_DMI16_PL16L01EC_UP16L1357TP_OFFSET));
      MmioAndThenOr32 (DmiBar + DmiGen4DsPortPreset[LaneIndex/2], Data32And, Data32Or);
    }
  }
  DEBUG ((DEBUG_INFO, "CpuDmiGen4HardwareEq End!\n"));
}

/**
  Lock SRL bits
  @param[in] DmiBar                 DmiBar
**/
VOID
CpuDmiSetSecuredRegisterLock (
  IN  UINT32                       DmiBar
  )
{
  UINT32                                Data32Or;
  UINT32                                Data32And;

  DEBUG ((DEBUG_INFO, "CpuDmiSetSecuredRegisterLock () Start!\n"));

    Data32And = (UINT32)~B_SA_SPX_PCR_PCD_SRL;
    Data32Or = (UINT32) B_SA_SPX_PCR_PCD_SRL;
    MmioAndThenOr32 (DmiBar +  R_SA_SPX_PCR_SRL, Data32And, Data32Or);
    ///Secure Register Lock (SRL) 0xC8C[0]: 0
    ///Secure Equalization Register Lock (SERL) 0XC8C[8]: 1
    ///Device ID Override Lock (DIDOVR_LOCK) 0xC8C[24]: 1
    Data32And = (UINT32)~(B_CPU_DMI16_LPCR_SRL);
    Data32Or = (B_CPU_DMI16_LPCR_SERL | B_CPU_DMI16_LPCR_DIDOVR_LOCK);
    MmioAndThenOr32(DmiBar + R_CPU_DMI16_LPCR, Data32And, Data32Or);
    DEBUG ((DEBUG_VERBOSE, "R_CPU_DMI16_LPCR after setting SRL = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_LPCR)));
  //
  // Check if SRL bit actually got programmed. If not, then it means some code accessed MPC register earlier and locked it
  //

  //ASSERT((MmioRead32(DmiBar + R_CPU_DMI16_LPCR) & B_CPU_DMI16_LPCR_SRL) == B_CPU_DMI16_LPCR_SRL);

  DEBUG ((DEBUG_INFO, "CpuDmiSetSecuredRegisterLock () End!\n"));
}


/**
  This function performs configuration of DMI VC Rx flow control.

  @param[in] DmiBar                 DmiBar
**/
VOID
ConfigureCPuDmiVcRxFlowControl (
  IN  UINT32                       DmiBar
  )
{
  UINT32                        Data32Or;
  UINT32                        Data32And;

  Data32And = (UINT32)~(B_CPU_DMI16_RXQC_VMRQPCOC_MASK | B_CPU_DMI16_RXQC_V1RQPCOC_MASK | B_CPU_DMI16_RXQC_V0RQPCOC_MASK);
  Data32Or = (UINT32)((V_CPU_DMI16_RXQC_VMRQPCOC << B_CPU_DMI16_RXQC_VMRQPCOC_OFFSET) | (V_CPU_DMI16_RXQC_V1RQPCOC << B_CPU_DMI16_RXQC_V1RQPCOC_OFFSET) | (V_CPU_DMI16_RXQC_V0RQPCOC << B_CPU_DMI16_RXQC_V0RQPCOC_OFFSET));
  if ((GetCpuStepping () != EnumRklA0)) {
    Data32And &= (UINT32)~(B_CPU_DMI16_RXQC_VMRQNPCOC_MASK | B_CPU_DMI16_RXQC_V1RQNPCOC_MASK | B_CPU_DMI16_RXQC_V0RQNPCOC_MASK);
    Data32Or |= (UINT32)((V_CPU_DMI16_RXQC_VMRQNPCOC << B_CPU_DMI16_RXQC_VMRQNPCOC_OFFSET) | (V_CPU_DMI16_RXQC_V1RQNPCOC << B_CPU_DMI16_RXQC_V1RQNPCOC_OFFSET) | (V_CPU_DMI16_RXQC_V0RQNPCOC << B_CPU_DMI16_RXQC_V0RQNPCOC_OFFSET));
  }
  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_RXQC,
    Data32And,
    Data32Or
    );
  DEBUG ((DEBUG_INFO, "R_CPU_DMI16_RXQC after write = %x\n", MmioRead32 (DmiBar + R_CPU_DMI16_RXQC)));
}

/**
  Dump CPU DMI Gen3 HW EQ Registers.
  @param[in] DmiBar       Dmi base address
**/
VOID
CpuDmiGen3DumpHwEqRegs (
  UINT32 DmiBar
  )
{
  DEBUG ((DEBUG_VERBOSE, "EQCFG1: 0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_EQCFG1)));
  DEBUG ((DEBUG_VERBOSE, "EQCFG2: 0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_EQCFG2)));
  DEBUG ((DEBUG_VERBOSE, "HAEQ:   0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_HAEQ)));
  DEBUG ((DEBUG_VERBOSE, "L01EC:  0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_L01EC)));
  DEBUG ((DEBUG_VERBOSE, "L23EC:  0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_L23EC)));
}

/**
  Dump CPU DMI Gen4 HW EQ Registers.
  @param[in] DmiBar       Dmi base address
**/
VOID
CpuDmiGen4DumpHwEqRegs (
  UINT32 DmiBar
  )
{
  DEBUG ((DEBUG_VERBOSE, "EQCFG4: 0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_EQCFG4)));
  DEBUG ((DEBUG_VERBOSE, "EQCFG5: 0x%08x\n", MmioRead32 (DmiBar + R_CPU_DMI16_EQCFG5)));
  DEBUG ((DEBUG_VERBOSE, "PL16L01EC:  0x%08x\n", MmioRead16 (DmiBar + R_CPU_DMI16_PL16L01EC)));
  DEBUG ((DEBUG_VERBOSE, "PL16L23EC:  0x%08x\n", MmioRead16 (DmiBar + R_CPU_DMI16_PL16L23EC)));
}

/**
  Get Monitor value for CPU DMI

  @param[in] DmiBar      Dmi base address
  @param[in] ListEntry   ListEntry (0-5)
  @param[in] CpuDmiSpeed Current Dmi link Speed

  @return    Monitor value
**/
UINT32
CpuDmiGetMonitor (
  UINT32 DmiBar,
  UINT32 DmiLaneIndex,
  UINT8  CpuDmiSpeed
  )
{
  UINT32  ReturnValue;
  DEBUG ((DEBUG_VERBOSE, "CpuDmiGetMonitor\n"));
  ReturnValue = 0;
  if (CpuDmiSpeed == V_CPU_DMI16_LCAP_MLS_GEN3) {
    MmioAndThenOr32 (DmiBar + R_CPU_DMI16_MM, (UINT32)~B_CPU_DMI16_MM_MSS_MASK, (UINT32)0x0F);
  } else if (CpuDmiSpeed > V_CPU_DMI16_LCAP_MLS_GEN3) {
    MmioAndThenOr32 (DmiBar + R_CPU_DMI16_MM, (UINT32)~B_CPU_DMI16_MM_MSS_MASK, (UINT32)0x10);
  }
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_CDM, (UINT32)~B_CPU_DMI16_CDM_MSS_MASK, (UINT32)DmiLaneIndex);
  ReturnValue = MmioRead32 (DmiBar + R_CPU_DMI16_MM) >> B_CPU_DMI16_MM_MSST_OFFSET;
  return ReturnValue;
}

/**
  Dump HW EQ Coefficients for Gen3.

  @param[in] DmiBar      Dmi base address
  @param[in] ListEntry   ListEntry (0-7)
**/

VOID
CpuDmiDumpHwEqGen3 (
  UINT32 DmiBar,
  UINT32 ListEntry
  )
{
  UINT32        PreReg;
  UINT32        PostReg;
  UINT32        PreField;
  UINT32        PostField;
  UINT32        Data32And;
  UINT32        Cm;
  UINT32        Cp;
  CPU_DMI_HOB  *HobPtr;

  DEBUG ((DEBUG_VERBOSE, "CpuDmiDumpHwEqGen3 Start!\n"));
  //
  // Build CPU DMI HOB
  //
  HobPtr = BuildGuidHob (
    &gCpuDmiHobGuid,
    sizeof(CPU_DMI_HOB)
    );
  ASSERT (ListEntry < 14);

  ///
  /// CPU DMI has 7 pairs of coefficients Cm (Co-efficient minus) and Cp (Co-efficient Plus) which is stored in RTPCL registers.
  /// Each of this is stored in 5 bitfields in RTPCL and is covered in 4 registers.
  ///
  PreReg    = ((ListEntry * 2)) / 5;
  PreField  = ((ListEntry * 2)) % 5;
  PostReg   = ((ListEntry * 2) + 1) / 5;
  PostField = ((ListEntry * 2) + 1) % 5;

  ASSERT (PreReg  < 4);
  ASSERT (PostReg < 4);

  Data32And = (UINT32) (0x3F << (6 * PreField));
  Cm = MmioRead32 (DmiBar + R_CPU_DMI_RTPCL1 + (PreReg * 4));
  Cm &= Data32And;
  Cm = (UINT8) (Cm >> (6 * PreField));

  Data32And = (UINT32) (0x3F << (6 * PostField));
  Cp = MmioRead32 (DmiBar + R_CPU_DMI_RTPCL1 + (PostReg * 4));
  Cp &= Data32And;
  Cp = (UINT8) (Cp >> (6 * PostField));

  if (HobPtr) {
    HobPtr->CmGen3[ListEntry] = (UINT8)Cm;
    HobPtr->CpGen3[ListEntry] = (UINT8)Cp;
  } else {
    ASSERT (HobPtr != NULL);
  }
}

/**
  Dump HW EQ Coefficients for Gen4.

  @param[in] DmiBar      Dmi base address
  @param[in] ListEntry   ListEntry (0-7)
**/

VOID
CpuDmiDumpHwEqGen4 (
  UINT32 DmiBar,
  UINT32 ListEntry
  )
{
  UINT32       PreReg;
  UINT32       PostReg;
  UINT32       PreField;
  UINT32       PostField;
  UINT32       Data32And;
  UINT32       Cm;
  UINT32       Cp;
  CPU_DMI_HOB  *HobPtr;

  DEBUG ((DEBUG_VERBOSE, "CpuDmiDumpHwEqGen4 Start!\n"));
  //
  // Build CPU DMI HOB
  //
  HobPtr = BuildGuidHob (
    &gCpuDmiHobGuid,
    sizeof(CPU_DMI_HOB)
    );
  ASSERT (ListEntry < 14);

  ///
  /// CPU DMI has 7 pairs of coefficients Cm (Co-efficient minus) and Cp (Co-efficient Plus) which is stored in RTPCL registers.
  /// Each of this is stored in 5 bitfields in RTPCL and is covered in 4 registers.
  ///
  PreReg    = ((ListEntry * 2)) / 5;
  PreField  = ((ListEntry * 2)) % 5;
  PostReg   = ((ListEntry * 2) + 1) / 5;
  PostField = ((ListEntry * 2) + 1) % 5;

  ASSERT (PreReg  < 4);
  ASSERT (PostReg < 4);

  Data32And = (UINT32) (0x3F << (6 * PreField));
  Cm = MmioRead32 (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PreReg * 4));
  Cm &= Data32And;
  Cm = (UINT8) (Cm >> (6 * PreField));

  Data32And = (UINT32) (0x3F << (6 * PostField));
  Cp = MmioRead32 (DmiBar + R_CPU_DMI16_PX16GRTPCL1 + (PostReg * 4));
  Cp &= Data32And;
  Cp = (UINT8) (Cp >> (6 * PostField));

  if (HobPtr) {
    HobPtr->CmGen4[ListEntry] = (UINT8)Cm;
    HobPtr->CpGen4[ListEntry] = (UINT8)Cp;
  } else {
    ASSERT (HobPtr != NULL);
  }

  DEBUG ((DEBUG_VERBOSE, "CpuDmiDumpHwEqGen4 End!\n"));
}

/**
  Dump HW EQ Coefficients for Gen3.

  @param[in] DmiBar       Dmi base address
  @param[in] DmiLaneIndex Dmi Lane Index
  @param[in] CpuDmiSpeed  Current Dmi Link Speed
**/

VOID
CpuDmiHwEqDumpBestCoeffs (
  UINT32 DmiBar,
  UINT32 DmiLaneIndex,
  UINT8  CpuDmiSpeed
  )
{
  UINT32       Value;
  CPU_DMI_HOB  *CpuDmiInfoHob;

  Value = CpuDmiGetMonitor (DmiBar, DmiLaneIndex, CpuDmiSpeed);
  DEBUG ((DEBUG_INFO, "MM.MSS value: 0x%08x\n", Value));
  CpuDmiInfoHob = (CPU_DMI_HOB *)GetFirstGuidHob (&gCpuDmiHobGuid);

  if (CpuDmiSpeed == V_CPU_DMI16_LCAP_MLS_GEN3) {
    DEBUG ((DEBUG_INFO, "Lane %x Best Coeffiecient: (0x%x, 0x%x)\n", DmiLaneIndex, CpuDmiInfoHob->CmGen3[DmiLaneIndex], CpuDmiInfoHob->CmGen3[DmiLaneIndex]));
  } else if (CpuDmiSpeed > V_CPU_DMI16_LCAP_MLS_GEN3) {
    DEBUG ((DEBUG_INFO, "Lane %x Best Coeffiecient: (0x%x, 0x%x)\n", DmiLaneIndex, CpuDmiInfoHob->CmGen4[DmiLaneIndex], CpuDmiInfoHob->CmGen4[DmiLaneIndex]));
  }
}

/**
  This function configures DMI SIP16.
**/
VOID
CpuDmiInit (
VOID
  )
{
  DEBUG ((DEBUG_INFO, "CpuDmiInit Start\n"));
  UINT64                  McD0BaseAddress;
  UINT32                  DmiBar;
  EFI_STATUS              Status;
  SI_PREMEM_POLICY_PPI    *SiPreMemPolicyPpi;
  CPU_DMI_PREMEM_CONFIG   *CpuDmiPreMemConfig;
  UINT8                   Index;

  SiPreMemPolicyPpi       = NULL;

  //
  // Read DmiBar and pass it to all APIs
  //
  McD0BaseAddress = PCI_SEGMENT_LIB_ADDRESS(SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, 0);
  DmiBar = (UINT32)PciSegmentRead32(McD0BaseAddress + R_SA_DMIBAR) &~(1 << N_SA_DMIBAR_DMIBAREN_OFFSET);
  DEBUG ((DEBUG_INFO, "DmiBar = %x \n",DmiBar));

  Status = PeiServicesLocatePpi (
             &gSiPreMemPolicyPpiGuid,
             0,
             NULL,
             (VOID **)&SiPreMemPolicyPpi
             );
  ASSERT_EFI_ERROR (Status);

  CpuDmiPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuDmiPreMemConfigGuid, (VOID *)&CpuDmiPreMemConfig);
  ASSERT_EFI_ERROR (Status);
  DmiDekelInit (CPU_SB_PID_DEKEL_DMIIO);
  if (CpuDmiPreMemConfig->DmiCdrRelock) {
    for(Index = 0; Index < GetMaxDmiLanes (); Index++) {
      CpuRegbarAndThenOr32 ((CPU_SB_DEVICE_PID)CPU_SB_PID_DEKEL_DMIIO, (Index * LANE_MULTIPLIER) + R_DEKEL_CMN_LANE_OFFSET, (UINT32)~(B_DEKEL_CMN_LANE_CDR_RELOCK), (V_DEKEL_CMN_LANE_CDR_RELOCK << B_DEKEL_CMN_LANE_CDR_RELOCK_OFFSET));
    }
  } else {
    for(Index = 0; Index < GetMaxDmiLanes (); Index++) {
      CpuRegbarAnd32 ((CPU_SB_DEVICE_PID)CPU_SB_PID_DEKEL_DMIIO, (Index * LANE_MULTIPLIER) + R_DEKEL_CMN_LANE_OFFSET, (UINT32)~(B_DEKEL_CMN_LANE_CDR_RELOCK));
    }
  }
  CpuDmiBasicInit (DmiBar, CpuDmiPreMemConfig);
  CpuDmiElasticBufferProgramming (DmiBar);
  CpuDmiFiaFinalizeConfigurationAndLock ();
  DmiLimitLinkSpeed (DmiBar, CpuDmiPreMemConfig);
  ConfigureCpuDmiClockGating (DmiBar);
  ConfigureCpuDmiLinkPowerManagement (DmiBar);
  ConfigureCpuDmiSquelchPowerManagement (DmiBar);
  ConfigureCpuDmiPllShutdown (DmiBar);
  ConfigureCpuDmiPowerGating (DmiBar);
  ConfigureCpuDmiCoalescing (DmiBar);
  ConfigureCpuDmiAtomics (DmiBar);
  ConfigureCpuDmiSerm (DmiBar);
  ConfigureCpuDmiSmiSci (DmiBar);
  ConfigureCpuDmiReplayTimer (DmiBar);
  ConfigureCpuDmiDesignSpecificConfiguration (DmiBar);
  ConfigureCpuDmiEnabling (DmiBar);
  ConfigureCpuDmiMultiVC (DmiBar, CpuDmiPreMemConfig);
  ConfigureCPuDmiVcRxFlowControl(DmiBar);
  if(IsDmiGen4Supported ()){
    ConfigureCpuDmi10BitTagAndScaledFlowControl (DmiBar);
    ConfigureCpuDmiRxMarginProgramming(DmiBar);
    ConfigureCpuDmiPhyRecalRequest(DmiBar);
  }
  CpuDmi16EnablePcieRelaxedOrder (DmiBar);
  CpuDmi16EnablePcieLegacyInterrupt (DmiBar);
}

/**
  Initiate Speed Change for DMI SIP16
**/
EFI_STATUS
CpuDmi16SpeedChange (
VOID
  )
{
  UINT64                        McD0BaseAddress;
  UINT32                        DmiBar;
  EFI_STATUS                    Status;
  SI_PREMEM_POLICY_PPI          *SiPreMemPolicyPpi;
  CPU_DMI_PREMEM_CONFIG         *CpuDmiPreMemConfig;
  UINT16                        Index;
  EFI_BOOT_MODE                 BootMode;
  UINT8                         Tls;
  UINT8                         DmiEqMode;

  SiPreMemPolicyPpi       = NULL;
  Index                   = 0;
  //
  // Read DmiBar and pass it to all APIs
  //
  DEBUG ((DEBUG_INFO, "CpuDmi16SpeedChange"));
  McD0BaseAddress = PCI_SEGMENT_LIB_ADDRESS(SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, 0);
  DmiBar = (UINT32)PciSegmentRead32(McD0BaseAddress + R_SA_DMIBAR) &~(1 << N_SA_DMIBAR_DMIBAREN_OFFSET);
  DEBUG ((DEBUG_INFO, "DmiBar = %x \n",DmiBar));

  Status = PeiServicesLocatePpi (
             &gSiPreMemPolicyPpiGuid,
             0,
             NULL,
             (VOID **)&SiPreMemPolicyPpi
             );
  ASSERT_EFI_ERROR (Status);

  CpuDmiPreMemConfig = NULL;
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuDmiPreMemConfigGuid, (VOID *)&CpuDmiPreMemConfig);
  ASSERT_EFI_ERROR (Status);

  Status = PeiServicesGetBootMode (&BootMode);

  if (CpuDmiPreMemConfig->DmiMaxLinkSpeed < V_CPU_DMI16_LCAP_MLS_GEN3) {
    //
    // Program LCTL2.TLS
    //
    MmioAndThenOr16 (DmiBar + R_CPU_DMI16_LCTL2, (UINT16)~B_CPU_DMI16_LCTL2_TLS, (UINT16) CpuDmiPreMemConfig->DmiMaxLinkSpeed);
  }

  MmioOr32 (
    DmiBar + R_CPU_DMI_AECR1G3,
    (UINT32)(B_CPU_DMI_AECR1G3_DTCGCM)
    );
  if (CpuDmiPreMemConfig->DmiMaxLinkSpeed == V_CPU_DMI16_LCAP_MLS_GEN1) {
    DEBUG ((DEBUG_INFO, "Speed is set to GEN1 by policy \n"));
    return EFI_UNSUPPORTED;
  }
  if ((DmiDekelFwStatus(CPU_SB_PID_DEKEL_DMIIO) == FALSE)) {
    DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed for DMI PHY !!!\n"));
    return EFI_UNSUPPORTED;
  }
  //
  // Program EQ registers
  //
  if ((CpuDmiPreMemConfig->DmiHweq >= 1) && (CpuDmiPreMemConfig->DmiMaxLinkSpeed >= V_CPU_DMI16_LCAP_MLS_GEN3)) {
    if ((BootMode == BOOT_WITH_FULL_CONFIGURATION) && (IsDmiGen4Supported ())) {
      DmiEqMode = DmiLinearEq;
    } else {
      DmiEqMode = DmiFixedEq;
    }
    //
    // Program PCH TLS to 0x3
    //
    Tls = 0x3;
    PchDmiSetTargetLinkSpeed ((UINT8) Tls);
    DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
    DEBUG ((DEBUG_VERBOSE, "Dumping Registers before Gen3 HW Equalization\n"));
    CpuDmiGen3DumpHwEqRegs (DmiBar);
    DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
    ConfigureCpuDmiGen3HwEq (DmiBar, CpuDmiPreMemConfig, DmiEqMode);
    //
    // Program LCTL2.TLS
    //
    MmioAndThenOr16 (DmiBar + R_CPU_DMI16_LCTL2, (UINT16)~B_CPU_DMI16_LCTL2_TLS, (UINT16) Tls);
    DEBUG((DEBUG_INFO,"TLS = %x",(MmioRead16 (DmiBar + R_CPU_DMI16_LCTL2))));
    DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
    DEBUG ((DEBUG_VERBOSE, "Dumping Registers after Gen3 HW Equalization\n"));
    CpuDmiGen3DumpHwEqRegs (DmiBar);
    DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
    for (Index = 0; Index < GetMaxDmiLanes(); ++Index) {
      CpuDmiDumpHwEqGen3 (DmiBar, Index);
    }
    DEBUG ((DEBUG_INFO, "Programming link retrain"));
    MmioAndThenOr16 (
    DmiBar + R_CPU_DMI16_LCTL,
    (UINT16)~(B_CPU_DMI16_LCTL_RL),
    B_CPU_DMI16_LCTL_RL
    );
    while(((MmioRead16 (DmiBar + R_CPU_DMI16_LSTS)) & ((UINT16) B_CPU_DMI16_LSTS_LT_OFFSET)) != 0);
    DEBUG ((DEBUG_INFO, "Dmi R_CPU_DMI16_LSTS = %x \n",(MmioRead16 (DmiBar + R_CPU_DMI16_LSTS))));
    //
    // Loop for 5ms to check for current link speed
    //
    for (Index = 0; Index < 50 ; Index++) {
      if (((MmioRead16 (DmiBar + R_CPU_DMI16_LSTS)) & 0x0F) == ((UINT16) CpuDmiPreMemConfig->DmiMaxLinkSpeed)) {
        break;
      }
      MicroSecondDelay (100);
    }
    DEBUG ((DEBUG_INFO, "Dmi CLS = %x \n",(MmioRead16 (DmiBar + R_CPU_DMI16_LSTS))));
    if(IsDmiGen4Supported ()) {
      if(CpuDmiPreMemConfig->DmiMaxLinkSpeed == V_CPU_DMI16_LCAP_MLS_GEN4){
        DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
        DEBUG ((DEBUG_VERBOSE, "Dumping Registers before Gen4 HW Equalization\n"));
        CpuDmiGen4DumpHwEqRegs (DmiBar);
        DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
        MmioOr32 (DmiBar + R_CPU_DMI16_LCTL3, B_CPU_DMI16_LCTL3_PE);
        ConfigureCpuDmiGen4HwEq (DmiBar, CpuDmiPreMemConfig, DmiEqMode);
        DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
        DEBUG ((DEBUG_VERBOSE, "Dumping Registers after Gen4 HW Equalization\n"));
        CpuDmiGen4DumpHwEqRegs (DmiBar);
        DEBUG ((DEBUG_VERBOSE, "*****************************************\n"));
        for (Index = 0; Index < GetMaxDmiLanes(); ++Index) {
          CpuDmiDumpHwEqGen4 (DmiBar, Index);
        }
      }
    }
  }
  ConfigureCpuDmiAspm (DmiBar, CpuDmiPreMemConfig);

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI16_MPC2,
    (UINT32)~(B_CPU_DMI16_MPC2_LSTP),
    B_CPU_DMI16_MPC2_LSTP
    );
  DEBUG ((DEBUG_INFO, "Dmi R_CPU_DMI16_MPC2 = %x \n",(MmioRead32 (DmiBar + R_CPU_DMI16_MPC2))));

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI_ACGR3S2,
    (UINT32)~(0xF),
    (V_CPU_DMI_ACGR3S2_LSTPTLS << B_CPU_DMI_ACGR3S2_LSTPTLS_OFFSET)
    );
  DEBUG ((DEBUG_INFO, "Dmi R_CPU_DMI_ACGR3S2 = %x \n",(MmioRead32 (DmiBar + R_CPU_DMI_ACGR3S2))));

  MmioAndThenOr32 (
    DmiBar + R_CPU_DMI_AECR1G3,
    (UINT32)~(B_CPU_DMI_AECR1G3_TPSE),
    (UINT32)(B_CPU_DMI_AECR1G3_DTCGCM)
    );
  DEBUG ((DEBUG_INFO, "Dmi R_CPU_DMI_AECR1G3 = %x \n",(MmioRead32 (DmiBar + R_CPU_DMI_AECR1G3))));
  DEBUG ((DEBUG_INFO, "CpuDmiGetMaxLinkSpeed = %x \n",CpuDmiGetMaxLinkSpeed (DmiBar)));
  if (CpuDmiGetMaxLinkSpeed (DmiBar) >= V_CPU_DMI16_LCAP_MLS_GEN2) {
    DEBUG ((DEBUG_INFO, "Dmi is capable of higher speed, so retrain the link"));

    MmioAndThenOr16 (
    DmiBar + R_CPU_DMI16_LCTL,
    (UINT16)~(B_CPU_DMI16_LCTL_RL),
    B_CPU_DMI16_LCTL_RL
    );
    //
    // Loop for 5ms to check for current link speed
    //
    for (Index = 0; Index < 50 ; Index++) {
      if (((MmioRead16 (DmiBar + R_CPU_DMI16_LSTS)) & 0x0F) == ((UINT16) CpuDmiPreMemConfig->DmiMaxLinkSpeed)) {
        break;
      }
      MicroSecondDelay (100);
    }
    DEBUG ((DEBUG_INFO, "Dmi CLS = %x \n",(MmioRead16 (DmiBar + R_CPU_DMI16_LSTS))));
  }
  DEBUG ((DEBUG_INFO, "Dmi R_CPU_DMI16_LCTL3 = %x \n",(MmioRead32 (DmiBar + R_CPU_DMI16_LCTL3))));

  //
  // Lock SRL bits after function remapping
  //
  DEBUG((DEBUG_INFO, "Lock the registers\n"));
  CpuDmiSetSecuredRegisterLock (DmiBar);

  return EFI_SUCCESS;
}

/**
  Enable Relaxed Order for DMI SIP16
  @param[in] DmiBar                 DmiBar

**/
VOID
CpuDmi16EnablePcieRelaxedOrder (
  IN  UINT32                       DmiBar
  )
{
  //
  // Enable Forced Relaxed Ordering to always allow downstream completions to pass posted writes.
  // Set Completion Relaxed Ordering Attribute Override Value
  // and Completion Relaxed Ordering Attribute Override Enable
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI16_PCIECFG2, ~0u, (B_CPU_DMI16_PCIECFG2_CROAOV | B_CPU_DMI16_PCIECFG2_CROAOE));
}

/**
  Enable Legacy Interrupt for DMI SIP16

  @param[in] DmiBar                 DmiBar

**/
VOID
CpuDmi16EnablePcieLegacyInterrupt (
  IN  UINT32                       DmiBar
  )
{
  //
  // BIOS programs this field to 0001b
  //
  MmioAndThenOr32 (DmiBar + R_CPU_DMI_STRPFUSECFG, (UINT32) ~B_CPU_DMI_STRPFUSECFG_PXIP_MASK, (UINT32) BIT24);
}
