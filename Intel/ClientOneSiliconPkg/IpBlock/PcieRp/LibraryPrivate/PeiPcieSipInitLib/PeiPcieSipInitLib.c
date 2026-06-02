/** @file
  This file contains common initialization code for PCIe SIP controller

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

@par Specification Reference:
**/

#include <Library/PeiPcieSipInitLib.h>
#include <Library/DebugLib.h>

#include <Register/PcieSipRegs.h>
#include <Register/PchPcieRpRegs.h>
#include <PcieRegs.h>

/**
  Configure single LTR subtraction register based on the
  configuration.

  @param[in] RpDev                 Pointer to the root port device
  @param[in] LtrSubRegisterOffset  Offset of the particular LTR subtraction register
  @param[in] LtrSubConfig          Pointer to LTR subtraction configuration
**/
VOID
PcieSipConfigureLtrSubtractionSingle (
  IN PCIE_ROOT_PORT_DEV      *RpDev,
  IN UINT32                  LtrSubRegisterOffset,
  IN LTR_SUBTRACTION_CONFIG  *LtrSubConfig
  )
{
  UINT32  Data32And;
  UINT32  Data32Or;

  if (LtrSubConfig->NoSnoopEnable) {
    Data32And = ~(B_PCIE_CFG_LTRSUB_LTRNSLSUBEN |
                  B_PCIE_CFG_LTRSUB_LTRNSLSSUBV_MASK |
                  B_PCIE_CFG_LTRSUB_LTRNSLSUBV_MASK);

    Data32Or =  (B_PCIE_CFG_LTRSUB_LTRNSLSUBEN |
                 (LtrSubConfig->NoSnoopScale << N_PCIE_CFG_LTRSUB_LTRNSLSSUBV) |
                 (LtrSubConfig->NoSnoopValue << N_PCIE_CFG_LTRSUB_LTRNSLSUBV));

    RpDev->PciCfgAccess.AndThenOr32 (
      RpDev,
      LtrSubRegisterOffset,
      Data32And,
      Data32Or
      );
  }

  if (LtrSubConfig->SnoopEnable) {
    Data32And = (UINT32) ~(B_PCIE_CFG_LTRSUB_LTRSLSUBEN |
                           B_PCIE_CFG_LTRSUB_LTRSLSSUBV_MASK |
                           B_PCIE_CFG_LTRSUB_LTRSLSUBV_MASK);

    Data32Or = (B_PCIE_CFG_LTRSUB_LTRSLSUBEN |
                (LtrSubConfig->SnoopScale << N_PCIE_CFG_LTRSUB_LTRSLSSUBV) |
                (LtrSubConfig->SnoopValue << N_PCIE_CFG_LTRSUB_LTRSLSUBV));

    RpDev->PciCfgAccess.AndThenOr32 (
      RpDev,
      LtrSubRegisterOffset,
      Data32And,
      Data32Or
      );
  }
}

/**
  Configure all LTR subtraction registers according to configuration

  @param[in] RpDev  Pointer to the root port device
  @param[in] L1StandardConfig  Pointer to L1Standard LTR subtraction config
  @param[in] L1p1Config        Pointer to L1.1 LTR subtraction config
  @param[in] L1p2Config        Pointer to L1.2 LTR subtraction config
**/
VOID
PcieSipConfigureLtrSubstraction (
  IN PCIE_ROOT_PORT_DEV      *RpDev,
  IN LTR_SUBTRACTION_CONFIG  *L1StandardConfig,
  IN LTR_SUBTRACTION_CONFIG  *L1p1Config,
  IN LTR_SUBTRACTION_CONFIG  *L1p2Config
  )
{
  if (RpDev->SipVersion < PcieSip16) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support LTR subtraction\n", PcieSip16));
    return;
  }

  PcieSipConfigureLtrSubtractionSingle (RpDev, R_PCIE_CFG_LTRSUBL1STD, L1StandardConfig);
  PcieSipConfigureLtrSubtractionSingle (RpDev, R_PCIE_CFG_LTRSUBL11, L1p1Config);
  PcieSipConfigureLtrSubtractionSingle (RpDev, R_PCIE_CFG_LTRSUBL12, L1p2Config);
}

/**
  Configures PTM settings on the PCIe controller.

  @param[in] RpDev      Pointer to the root port device
  @param[in] PtmConfig  Pointer to the PTM configuration structure
**/
VOID
PcieSipConfigurePtm (
  IN PCIE_ROOT_PORT_DEV  *RpDev,
  IN PTM_CONFIGURATION   *PtmConfig
  )
{
  UINT32  PtmRegisterOffset;
  UINT32  PsdRegIndex;
  UINT32  MaxPsdReg;

  if (RpDev == NULL || PtmConfig == NULL) {
    DEBUG ((DEBUG_ERROR, "RpDev or PtmConfig can't be NULL\n"));
    return;
  }

  if (RpDev->SipVersion < PcieSip14) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support PTM configuration\n", PcieSip14));
    return;
  }

  //
  // This function can be called when root port 0 has already been hidden. Because of that all accesses done by this function
  // have to be done through sideband access.
  //
  if (RpDev->SipVersion >= PcieSip17) {
    //
    // SIP 17 has moved all PTM registers into RCRB.
    //
    for (PsdRegIndex = 0; PsdRegIndex < MAX_PTM_STAGE_DELAY_CONFIG_REGS_SIP17; PsdRegIndex++) {
      RpDev->PciSbiMsgMemAccess.Write32 (
        RpDev,
        R_PCIE_RCRB_CFG_PTMPSDC1 + (4 * PsdRegIndex),
        PtmConfig->PtmPipeStageDelay[PsdRegIndex]
        );
    }
  } else {
    if (RpDev->SipVersion == PcieSip16) {
      MaxPsdReg = MAX_PTM_STAGE_DELAY_CONFIG_REGS_SIP16;
    } else {
      MaxPsdReg = MAX_PTM_STAGE_DELAY_CONFIG_REGS_SIP14;
    }

    for (PsdRegIndex = 0; PsdRegIndex < MaxPsdReg; PsdRegIndex++) {
      if (PsdRegIndex < 5) {
        PtmRegisterOffset = R_PCIE_CFG_PTMPSDC1 + (4 * PsdRegIndex);
      } else if (PsdRegIndex < 8) {
        PtmRegisterOffset = R_PCIE_CFG_PTMPSDC6 + ((PsdRegIndex - 6) * PsdRegIndex);
      } else {
        PtmRegisterOffset = R_PCIE_CFG_PTMPSDC9 + ((PsdRegIndex - 9) * PsdRegIndex);
      }

      RpDev->PciSbiMsgCfgAccess.Write32 (
        RpDev,
        PtmRegisterOffset,
        PtmConfig->PtmPipeStageDelay[PsdRegIndex]
        );
    }
  }

  RpDev->PciSbiMsgCfgAccess.Write32 (
    RpDev,
    R_PCIE_CFG_PTMECFG,
    PtmConfig->PtmConfig
    );
}

/**
  Enables retimer presence and two retimers presence detect on supported
  SIP versions.

  @param[in] RpDev  Pointer to the root port device
**/
VOID
PcieSipConfigureRetimerSupport (
  IN PCIE_ROOT_PORT_DEV  *RpDev
  )
{
  if (RpDev->SipVersion < PcieSip16) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support retimer presence detect\n", PcieSip16));
    return;
  }

  RpDev->PciCfgAccess.Or32 (
    RpDev,
    R_PCIE_CFG_LCAP2,
    (UINT32) (B_PCIE_LCAP2_TRPDS | B_PCIE_LCAP2_RPDS)
    );
}

/**
  Configure 10-Bit Tag

  @param[in] RpDev               Pointer to the root port device
  @param[in] CompleterSupported  If TRUE it indicates 10-Bit Tag Completer is supported.
  @param[in] RequesterSupported  If TRUE it indicates 10-Bit Tag Requester is supported.

**/
VOID
PcieSipConfigure10BitTag (
  IN PCIE_ROOT_PORT_DEV      *RpDev,
  IN BOOLEAN                 CompleterSupported,
  IN BOOLEAN                 RequesterSupported
  )
{
  if (RpDev->SipVersion < PcieSip16) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support 10-bit tag\n", PcieSip16));
    return;
  }

  if (CompleterSupported == FALSE) {
    //
    // Program 10-Bit Tag Completer Supported PX10BTCS = 0x0
    //
    RpDev->PciCfgAccess.And32 (RpDev, R_PCIE_CFG_DCAP2, (UINT32)~B_PCIE_DCAP2_PX10BTCS);
  } else {
    //
    // Program 10-Bit Tag Completer Supported PX10BTCS = 0x1
    //
    RpDev->PciCfgAccess.Or32 (RpDev, R_PCIE_CFG_DCAP2, B_PCIE_DCAP2_PX10BTCS);
  }

  if (RequesterSupported == FALSE) {
    //
    // Program 10-Bit Tag Requester Enable PX10BTRE = 0x0
    // Program 10-Bit Tag Requester Supported PX10BTRS = 0x0
    //
    RpDev->PciCfgAccess.And32 (RpDev, R_PCIE_CFG_DCTL2, (UINT32)~B_PCIE_DCTL2_PX10BTRE);
    RpDev->PciCfgAccess.And32 (RpDev, R_PCIE_CFG_DCAP2, (UINT32)~B_PCIE_DCAP2_PX10BTRS);
  } else {
    //
    // Program 10-Bit Tag Requester Enable PX10BTRE = 0x1
    // Program 10-Bit Tag Requester Supported PX10BTRS = 0x1
    //
    RpDev->PciCfgAccess.Or32 (RpDev, R_PCIE_CFG_DCTL2, B_PCIE_DCTL2_PX10BTRE);
    RpDev->PciCfgAccess.Or32 (RpDev, R_PCIE_CFG_DCAP2, B_PCIE_DCAP2_PX10BTRS);
  }

  //
  // Program Fabric 10-bit Tag Support Enable F10BTSE = 0x0
  //
  RpDev->PciCfgAccess.And32 (RpDev, R_PCIE_ADVMCTRL, (UINT32)~B_PCIE_ADVMCTRL_F10BTSE);
}

/**
  Configure Peer Disable

  @param[in] RpDev               Pointer to the root port device
  @param[in] CfgReads            TRUE/FALSE, enable/disable forwarding of Upstream Posted Memory Reads
  @param[in] CfgWrites           TRUE/FALSE, enable/disable forwarding of Upstream Posted Memory Writes
**/
VOID
PcieSipConfigurePeerDisable (
  IN PCIE_ROOT_PORT_DEV      *RpDev,
  IN BOOLEAN                 CfgReads,
  IN BOOLEAN                 CfgWrites
  )
{
  UINT32  Data32And;
  UINT32  Data32Or;

  Data32And = 0;
  Data32Or = 0;

  if (RpDev->SipVersion < PcieSip16) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support Peer Disable\n", PcieSip16));
    return;
  }

  Data32And &= (UINT32) ~((B_PCIE_CFG_CCFG_UPMWPD) | (B_PCIE_CFG_CCFG_UMRPD));
  if (CfgReads) {
    Data32Or |=(UINT32) (B_PCIE_CFG_CCFG_UMRPD);
  }
  if (CfgWrites) {
    Data32Or |= (UINT32) (B_PCIE_CFG_CCFG_UPMWPD);
  }

  RpDev->PciCfgAccess.AndThenOr32 (
    RpDev,
    R_PCIE_CFG_CCFG,
    Data32And,
    Data32Or
    );
}

/**
  Configure PCIe Completion Coalescing

  @param[in] RpDev               Pointer to the root port device
**/
VOID
PcieConfigureCoalescing (
  IN  PCIE_ROOT_PORT_DEV    *RpDev
  )
{
  UINT32    Data32And;

  if (RpDev->SipVersion < PcieSip16) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support Completion Coalescing\n", PcieSip16));
    return;
  }

  Data32And = (RpDev->PciCfgAccess.Read32 (RpDev, R_PCIE_CFG_COCTL) &
              ~(UINT32)(B_PCIE_CFG_COCTL_PWCE | B_PCIE_CFG_COCTL_DDCE |
                        B_PCIE_CFG_COCTL_CT_MASK | B_PCIE_CFG_COCTL_CTE |
                        B_PCIE_CFG_COCTL_ROAOP | B_PCIE_CFG_COCTL_PCLM_MASK |
                        B_PCIE_CFG_COCTL_NPCLM_MASK));

  RpDev->PciCfgAccess.And32 (RpDev, R_PCIE_CFG_COCTL, Data32And);
  DEBUG((DEBUG_INFO, "COCTL = %x\n", RpDev->PciCfgAccess.Read32 (RpDev, R_PCIE_CFG_COCTL)));
  return;
}

/**
  Configure Pcie Squelch Power Management.

  @param[in] RpDev  Pointer to the root port device.

**/
VOID
ConfigurePcieSquelchPowerManagement (
  IN PCIE_ROOT_PORT_DEV      *RpDev
  )
{
  UINT32  Data32And;
  UINT32  Data32Or;

  //
  // Enable Squelch propagation control
  // Program Link Clock Domain Squelch Exit Debounce Timers to 0ns
  //
  Data32And = (UINT32)~(B_PCIE_PCIEDBG_SPCE | B_PCIE_PCIEDBG_LGCLKSQEXITDBTIMERS);
  Data32Or = (V_PCIE_PCIEDBG_LGCLKSQEXITDBTIMERS_0NS << N_PCIE_PCIEDBG_LGCLKSQEXITDBTIMERS_OFFSET);
  if (RpDev->SipVersion < PcieSip17) {
    Data32Or |= B_PCIE_PCIEDBG_SPCE;
  }
  RpDev->PciCfgAccess.AndThenOr32 (
                          RpDev,
                          R_PCIE_PCIEDBG,
                          Data32And,
                          Data32Or
                          );

  //
  // Disable RxElecIdle Sampling Policy (RSP) and Root Port Detect Squelch Polling
  // and program the Root Port L1 Squelch Polling.
  //
  Data32And = (UINT32)~(B_PCIE_PWRCTL_RSP | B_PCIE_PWRCTL_RPL1SQPOL | B_PCIE_PWRCTL_RPDTSQPOL);
  Data32Or = 0;
  if (RpDev->SipVersion < PcieSip16) {
    Data32Or |= B_PCIE_PWRCTL_RPL1SQPOL;
  }
  RpDev->PciCfgAccess.AndThenOr32 (
                          RpDev,
                          R_PCIE_PWRCTL,
                          Data32And,
                          Data32Or
                          );

  //
  // Configure Squelch Direction settings
  //
  RpDev->PciCfgAccess.And8 (
                          RpDev,
                          R_PCIE_PHYCTL3,
                          (UINT8)~(B_PCIE_PHYCTL3_SQDIROVREN | B_PCIE_PHYCTL3_SQDIRCTRL)
                          );

  //
  // Disable Squelch Off in L0
  //
  RpDev->PciCfgAccess.And32 (
                          RpDev,
                          R_PCIE_PCIEDBG,
                          (UINT32)~B_PCIE_PCIEDBG_SQOL0
                          );

  //
  // Enable Low Bandwidth Squelch Settling Timer
  // Set this before enabling any of the squelch power management
  //
  RpDev->PciCfgAccess.Or32 (
                          RpDev,
                          R_PCIE_PCIECFG2,
                          B_PCIE_PCIECFG2_LBWSSTE
                          );

  //
  // Program Un-Squelch Sampling Period
  //
  Data32And = (UINT32)~B_PCIE_PCIEDBG_USSP;
  if (RpDev->SipVersion < PcieSip17) {
    Data32Or = (V_PCIE_PCIEDBG_USSP_32NS << N_PCIE_PCIEDBG_USSP_OFFSET);
  } else {
    Data32Or = (V_PCIE_PCIEDBG_USSP_16NS << N_PCIE_PCIEDBG_USSP_OFFSET);
  }
  RpDev->PciCfgAccess.AndThenOr32 (
                          RpDev,
                          R_PCIE_PCIEDBG,
                          Data32And,
                          Data32Or
                          );
}

/**
  Configures the dynamic clock gating

  @param[in] RpDev               Pointer to the root port device
**/
VOID
ConfigureDynamicClockGating (
  IN  PCIE_ROOT_PORT_DEV    *RpDev
)
{
  UINT32  DataOr32;

  if (RpDev->SipVersion < PcieSip17) {
    DEBUG ((DEBUG_WARN, "PCIe SIP < %d does not support Dynamic clock gating\n", PcieSip16));
    return;
  }

  //
  // BWG recommended values for  SIP17 are programmed here
  // Section 4.4.3 Clock Gating
  // To enable the Unit Level Dynamic Clock Gating, BIOS is required to set the enable bits in DCGM1, 2, 3, 4 before setting any bits in DCGEN1, 2, 3, 4
  //
  DataOr32 = (B_PCIE_RCRB_DCGM1_PXTTSULDCGM | B_PCIE_RCRB_DCGM1_PXTTULDCGM | B_PCIE_RCRB_DCGM1_PXTRSULDCGM | \
              B_PCIE_RCRB_DCGM1_PXTRULDCGM | B_PCIE_RCRB_DCGM1_PXLSULDCGM | B_PCIE_RCRB_DCGM1_PXLIULDCGM | \
              B_PCIE_RCRB_DCGM1_PXLTULDCGM | B_PCIE_RCRB_DCGM1_PXLRULDCGM | B_PCIE_RCRB_DCGM1_PXCULDCGM | \
              B_PCIE_RCRB_DCGM1_PXKGULDCGM);
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGM1,
          DataOr32
          );

  DataOr32 = (B_PCIE_RCRB_DCGM2_PXFRULDCGM | B_PCIE_RCRB_DCGM2_PXFTULDCGM | B_PCIE_RCRB_DCGM2_PXPBULDCGM | \
              B_PCIE_RCRB_DCGM2_PXPSULDCGM | B_PCIE_RCRB_DCGM2_PXPIULDCGM);
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGM2,
          DataOr32
          );

  DataOr32 = (B_PCIE_RCRB_DCGM3_PXTTSUPDCGM | B_PCIE_RCRB_DCGM3_PXTTUPDCGM | B_PCIE_RCRB_DCGM3_PXTOUPDCGM | \
              B_PCIE_RCRB_DCGM3_PXTRSUPDCGM | B_PCIE_RCRB_DCGM3_PXTRUPDCGM | B_PCIE_RCRB_DCGM3_PXLIUPDCGM | \
              B_PCIE_RCRB_DCGM3_PXLTUPDCGM | B_PCIE_RCRB_DCGM3_PXLRUPDCGM | B_PCIE_RCRB_DCGM3_PXSRUSSNRDCGM | \
              B_PCIE_RCRB_DCGM3_PXCUPSNRDCGM | B_PCIE_RCRB_DCGM3_PXCUPSRCDCGM | B_PCIE_RCRB_DCGM3_PXCUPDCGM | \
              B_PCIE_RCRB_DCGM3_PXBUPDCGM | B_PCIE_RCRB_DCGM3_PXEUPDCGM);
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGM3,
          DataOr32
          );

  DataOr32 = (B_PCIE_RCRB_DCGEN1_PXTTSULDCGEN | B_PCIE_RCRB_DCGEN1_PXTTULDCGEN |  B_PCIE_RCRB_DCGEN1_PXTRSULDCGEN | \
              B_PCIE_RCRB_DCGEN1_PXTRULDCGEN | B_PCIE_RCRB_DCGEN1_PXLSULDCGEN | B_PCIE_RCRB_DCGEN1_PXLIULDCGEN | \
              B_PCIE_RCRB_DCGEN1_PXLTULDCGEN | B_PCIE_RCRB_DCGEN1_PXLRULDCGEN | B_PCIE_RCRB_DCGEN1_PXCULDCGEN | \
              B_PCIE_RCRB_DCGEN1_PXKGULDCGEN);
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGEN1,
          DataOr32
          );

  DataOr32 = (B_PCIE_RCRB_DCGEN2_PXFRULDCGEN | B_PCIE_RCRB_DCGEN2_PXFTULDCGEN | B_PCIE_RCRB_DCGEN2_PXPBULDCGEN | \
              B_PCIE_RCRB_DCGEN2_PXPSULDCGEN | B_PCIE_RCRB_DCGEN2_PXPIULDCGEN );
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGEN2,
          DataOr32
          );

  DataOr32 = (B_PCIE_RCRB_DCGEN3_PXTTSUPDCGEN | B_PCIE_RCRB_DCGEN3_PXTTUPDCGEN | B_PCIE_RCRB_DCGEN3_PXTOUPDCGEN | \
              B_PCIE_RCRB_DCGEN3_PXTRSUPDCGEN | B_PCIE_RCRB_DCGEN3_PXTRUPDCGEN | B_PCIE_RCRB_DCGEN3_PXLIUPDCGEN | \
              B_PCIE_RCRB_DCGEN3_PXLTUPDCGEN | B_PCIE_RCRB_DCGEN3_PXLRUPDCGEN | B_PCIE_RCRB_DCGEN3_PXCUPSRCDCGEN | \
              B_PCIE_RCRB_DCGEN3_PXCUPSNRDCGEN | B_PCIE_RCRB_DCGEN3_PXSRUSSNRDCGEN | B_PCIE_RCRB_DCGEN3_PXCUPDCGEN | \
              B_PCIE_RCRB_DCGEN3_PXBUPDCGEN | B_PCIE_RCRB_DCGEN3_PXEUPDCGEN);
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_DCGEN3,
          DataOr32
          );

  DataOr32 = B_PCIE_RCRB_IPCLKCTR_PXDCGE;
  RpDev->PciSbiMsgMemAccess.Or32 (
          RpDev,
          R_PCIE_RCRB_IPCLKCTR,
          DataOr32
          );
}

/**
  Get max link width.

  @param[in] RpDev  Pointer to the root port device
  @retval           Max link width, 0 when failed
**/
UINT8
PcieSipGetMaxLinkWidth (
  IN PCIE_ROOT_PORT_DEV    *RpDev
  )
{
  UINT8  LinkWidth;

  LinkWidth = (UINT8) ((RpDev->PciCfgAccess.Read32 (RpDev, R_PCIE_CFG_LCAP) & B_PCIE_LCAP_MLW) >> N_PCIE_LCAP_MLW);
  if (LinkWidth != 0xFF) {
    return LinkWidth;
  } else {
    DEBUG ((DEBUG_ERROR, "Incorrect Link Width = %d\n", LinkWidth));
    return 0;
  }
}

/**
  Get PCIe port number for enabled port.
  @param[in] RpDev  Pointer to the root port device

  @retval Root Port number (1 based)
**/
UINT32
PcieSipGetPortNum (
  IN     PCIE_ROOT_PORT_DEV  *RpDev
  )
{
  return RpDev->PciCfgAccess.Read32 (RpDev, R_PCIE_CFG_LCAP) >> N_PCIE_CFG_LCAP_PN;
}

/**
  Get the negotiated link width

  @param[in] RpDev  Pointer to the root port device

  @return negotiated link width
**/
UINT8
PcieSipGetNegotiatedLinkWidth (
  PCIE_ROOT_PORT_DEV  *RpDev
  )
{
  return (UINT8) ((RpDev->PciCfgAccess.Read16 (RpDev, R_PCIE_CFG_LSTS) & B_PCIE_LSTS_NLW) >> N_PCIE_LSTS_NLW);
}

/**
  Configure Pcie Phy Configuration.
  This function has to be executed before
  start of equalization.

  @param[in] RpDev  Pointer to the root port device.

**/
VOID
ConfigurePcieSipPhyInit (
  IN PCIE_ROOT_PORT_DEV      *RpDev
  )
{
  UINT32  Data32And;
  UINT32  Data32Or;

  if (RpDev->SipVersion < PcieSip17) {
    DEBUG ((DEBUG_WARN, "For PCIe SIP < %d Phy programming not applicable\n", PcieSip16));
    return;
  }

  Data32Or  = (UINT32) B_PCIE_CFG_CONTROL2_PMETOFD;
  RpDev->PciCfgAccess.Or32 (RpDev, R_PCIE_CFG_CONTROL2, Data32Or);

  Data32And = (UINT32) ~(B_PCIE_RCRB_LPHYCP1_RXADPSVH | B_PCIE_RCRB_LPHYCP1_RXADPRECE);
  Data32Or  = (UINT32) (B_PCIE_RCRB_LPHYCP1_PIPEMBIP | B_PCIE_RCRB_LPHYCP1_BPRXSTNDBYHSRECAL |
                        B_PCIE_RCRB_LPHYCP1_RXEQFNEVC | B_PCIE_RCRB_LPHYCP1_RXADPHM);
  RpDev->PciSbiMsgMemAccess.AndThenOr32 (RpDev, R_PCIE_RCRB_LPHYCP1, Data32And, Data32Or);

  Data32Or  = (UINT32) B_PCIE_RCRB_LPHYCP4_PLLBUSDRC;
  RpDev->PciSbiMsgMemAccess.Or32 (RpDev, R_PCIE_RCRB_LPHYCP4, Data32Or);
}
