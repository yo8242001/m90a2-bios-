/** @file
  SA PCIe Initialization Library header file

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
#ifndef _SA_PEG_LOW_LEVEL_H_
#define _SA_PEG_LOW_LEVEL_H_

#include <Library/SaPcieInitLib.h>
#include <Register/PchRegsHsio.h>
#include <Register/CpuPcieGen3Regs.h>
#include <CpuRegs.h>
#include <Library/CpuPlatformLib.h>
#include <Register/SaPcieDmiRegs.h>

#define LANE_STEP     0x10
#define BUNDLE_STEP   0x20

#define R_SA_MCHBAR_RESERVED_0_OFFSET              0x6800
#define R_SA_MCHBAR_RESERVED_1_OFFSET              0x7000
#define R_SA_MCHBAR_CRDTCTL0_OFFSET                0x7400
#define R_SA_MCHBAR_CRDTCTL1_OFFSET                0x7404
#define R_SA_MCHBAR_CRDTCTL2_OFFSET                0x7408
#define R_SA_MCHBAR_CRDTCTL3_OFFSET                0x740C
#define R_SA_MCHBAR_CRDTCTL4_OFFSET                0x7410
#define R_SA_MCHBAR_CRDTCTL5_OFFSET                0x7414
#define R_SA_MCHBAR_CRDTCTL6_OFFSET                0x7418
#define R_SA_MCHBAR_CRDTCTL7_OFFSET                0x741C
#define R_SA_MCHBAR_CRDTCTL8_OFFSET                0x7454
#define R_SA_MCHBAR_CRDTCTL9_OFFSET                0x7458
#define R_SA_MCHBAR_CRDTCTL10_OFFSET               0x745C
#define R_SA_MCHBAR_CRDTCTL11_OFFSET               0x7460
#define R_SA_MCHBAR_CRDTCTL12_OFFSET               0x746C
#define R_SA_MCHBAR_RESERVED_2_OFFSET              0x77FC

/**
Definition for SBI PID
The PCH_SBI_PID defines the PID for PCR MMIO programming and PCH SBI programming as well.
**/
#define PID_CNVI       0x73
#define PID_ICLK       0xAD
#define PID_OPIPHY     0xAC
#define PID_MODPHY0    0xAB
#define PID_MODPHY1    0xAA
#define PID_MODPHY2    0xA9
#define PID_MODPHY3    0xA8
#define PID_SD4MPHY    0xAE
#define PID_USB2       0xCA
#define PID_DMI        0x88
#define PID_PSTH       0x89
#define PID_SATA       0xD9
#define PID_DSP        0xD7
#define PID_ESPISPI    0x72
#define PID_FIA        0xCF
#define PID_SPF        0x85
#define PID_SPE        0x84
#define PID_SPD        0x83
#define PID_SPC        0x82
#define PID_SPB        0x81
#define PID_SPA        0x80
#define PID_PNCRA3     0xA5
#define PID_PNCRA2     0xA4
#define PID_PNCRA1     0xA3
#define PID_PNCRB      0xA2
#define PID_XHCI       0x70
#define PID_OTG        0x71
#define PID_SERIALIO   0xCB
#define PID_ISH        0xBE
#define PID_ISHBR      0xBF
#define PID_ADC_IEC    0xC8
#define PID_SDX        0x53
#define PID_EMMC       0x52
#define PID_UFSX1      0x51
#define PID_UFSX2      0x50
#define PID_LPC        0xC7
#define PID_SMB        0xC6
#define PID_P2S        0xC5
#define PID_ITSS       0xC4
#define PID_RTC_HOST   0xC3
#define PID_RTC_IEC    0xC2
#define PID_TRSB       0xDD
#define PID_GBE        0xDB
#define PID_P2D        0xA0
#define PID_ICC        0xDC
#define PID_MMP_UFSX1  0xB2
#define PID_MMP_UFSX2  0xB1
#define PID_PMC        0xCC
#define PID_PMCBR      0xCD
#define PID_TAP2IOSFSB 0xDF
#define PID_DCI        0xB8
#define PID_DFXAGG     0xB7
#define PID_CTB2       0x68
#define PID_CTB1       0x67
#define PID_CTB0       0x66
#define PID_NPK        0xB6
#define PID_FUSE       0xD5
#define PID_DRNG       0xD2
#define PID_FSPROX3    0x63
#define PID_FSPROX2    0x62
#define PID_FSPROX1    0x61
#define PID_FSPROX0    0x60
#define PID_PSF6       0x7F
#define PID_PSF7       0x7E
#define PID_PSF8       0x7D
#define PID_PSF5       0x8F
#define PID_PSF4       0xBD
#define PID_PSF3       0xBC
#define PID_PSF2       0xBB
#define PID_PSF1       0xBA
#define PID_GPIOCOM0   0x6E
#define PID_GPIOCOM1   0x6D
#define PID_GPIOCOM2   0x6C
#define PID_GPIOCOM3   0x6B
#define PID_GPIOCOM4   0x6A
#define PID_CSME15     0x9F
#define PID_CSME14     0x9E
#define PID_CSME13     0x9D
#define PID_CSME12     0x9C
#define PID_CSME11     0x9B
#define PID_CSME10     0x9A
#define PID_CSME9      0x99
#define PID_CSME8      0x98
#define PID_CSME7      0x97
#define PID_CSME6      0x96
#define PID_CSME5      0x95
#define PID_CSME4      0x94
#define PID_CSME3      0x93
#define PID_CSME2      0x92
#define PID_CSME1      0x91
#define PID_CSME0      0x90
#define PID_CSME_PSF   0x8F
#define PID_HOTHAM     0xB9
#define PID_CSMERTC    0x8E


typedef struct {
  UINT32 RegOffset;
  UINT32 Value;
} CREDIT_CONTROL_INIT_ENTRY;

///
///

/**
  Invert the lane if LaneReversal bit is set based on PEG X16 width for PEG0 or PEGX4 for PEG3

  @param[in]  PegDev              - Device Number
  @param[in]  Lane                - Lane to potentially invert
  @param[in]  LaneReversal        - LaneReversal bit

  @retval     Lane number compensated for LaneReversal
**/
UINT8
ReverseLane (
  IN  UINT8 PegDev,
  IN  UINT8 Lane,
  IN  UINT8 LaneReversal
  );

/**
  Translate an array of lane numbers in to an array of bundle numbers

  @param[in]  LaneList            - Lanes to translate to bundles
  @param[in]  LaneListLength      - Length of LaneList array
  @param[out] BundleList          - Resulting array of bundle numbers
  @param[out] BundleListLength    - Length of BundleList array
**/
VOID
GetBundleList (
  IN  UINT8 *LaneList,
  IN  UINT8 LaneListLength,
  OUT UINT8 *BundleList,
  OUT UINT8 *BundleListLength
  );

/**
  Set Load Bus

  @param[in] DmiBar        - DMIBAR address
  @param[in] Dev           - Device Number
  @param[in] Lane          - Number of Lane
  @param[in] LoadSel       - Load selection value
  @param[in] LoadData      - Load Data
**/
VOID
SetLoadBus (
  IN UINT32 DmiBar,
  IN UINTN  Dev,
  IN UINTN  Lane,
  IN UINT32 LoadSel,
  IN UINT32 LoadData
  );

/**
  Get monitor bus from the lane selected

  @param[in] DmiBar        - DMIBAR address
  @param[in] Dev           - Device number
  @param[in] Lane          - Number of Lane
  @param[in] LoadSel       - Load selection value

  @retval UINT32 - Load bus address
**/
UINT32
GetMonBus (
  IN UINT32 DmiBar,
  IN UINTN  Dev,
  IN UINTN  Lane,
  IN UINT32 LoadSel
  );

/**
  Determine if all enabled PEG root ports are present in the given list of ports

  @param[in]  This                        - Low level function table
  @param[in]  PciePorts                   - PCIe Root Ports
  @param[in]  PciePortsLength             - Length of the PciePorts array

  @retval TRUE  - All enabled root ports are present
  @retval FALSE - Some or all of the enabled root ports are missing
**/
BOOLEAN
AllRootPortsSpecified (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  PCIE_PORT_INFO                    *PciePorts,
  IN  UINT8                             PciePortsLength
  );

///
///

/**
  Get Full Swing value for EndPoint Transmitter

  @param[in]  This                        - Low level function table
  @param[in]  PegDev                      - Device Number
  @param[in]  Lane                        - Physical Lane Number
  @param[out] FullSwing                   - Full Swing value
**/
VOID
EFIAPI
GetLinkPartnerFullSwing (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  UINT8                             PegDev,
  IN  UINT8                             Lane,
  OUT UINT8                             *FullSwing
  );

/**
  Sets the Phase 3 Hijack Equalization Coefficients

  @param[in]  This                        - Low level function table
  @param[in]  PegDev                      - Device Number
  @param[in]  Lane                        - Physical Lane Number
  @param[in]  PreCursor                   - Computed Pre-Cursor
  @param[in]  Cursor                      - Computed Cursor
  @param[in]  PostCursor                  - Computed Post-Cursor
**/
VOID
EFIAPI
SetPartnerTxCoefficients (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  UINT8                             PegDev,
  IN  UINT8                             Lane,
  IN  UINT8                             *PreCursor,
  IN  UINT8                             *Cursor,
  IN  UINT8                             *PostCursor
  );

///
///

/**
  Recovers a link width downgrade back to the original width.  Generally this
  doesn't need to be called directly since EnsureLinkIsHealthy() checks link
  width in addition to other link health checks.

  @param[in]  This               - Low level function table
  @param[in]  PciePort           - PCIe Root Port
  @param[in]  OriginalLinkWidth  - Original Link Width

  @retval EFI_SUCCESS            - Link is running at the correct width
  @retval EFI_DEVICE_ERROR       - Unable to correct link width downgrade
  @retval EFI_TIMEOUT            - Link did not successfully retrain
**/
EFI_STATUS
EFIAPI
RecoverLinkWidth (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  PCIE_PORT_INFO                    *PciePort,
  IN  UINT8                             OriginalLinkWidth
  );

/**
  This function sets a GPIO to a particular level.

  @param[in] This                - Low level function table
  @param[in] GpioNumber          - PCH GPIO Pad
  @param[in] Level               - 0 = Low, 1 = High

  @retval EFI_SUCCESS            - GPIO set successfully
  @retval EFI_UNSUPPORTED        - GPIO is not supported
  @retval EFI_INVALID_PARAMETER  - GPIO pin number is invalid
**/
EFI_STATUS
EFIAPI
SetPchGpio (
  IN PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN GPIO_PAD                          GpioPad,
  IN UINT8                             Level
  );

///
///

/**
  Wait until link is up.

  @param[in]  This                        - Low level function table
  @param[in]  PciePort                    - PCIe Root Port

  @retval EFI_SUCCESS     - Completed successfully before timeout
  @retval EFI_TIMEOUT     - Timed out
**/
EFI_STATUS
EFIAPI
SklWaitForL0 (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  PCIE_PORT_INFO                    *PciePort
  );

/**
  Resets the endpoint connected to the given root port by directly pulsing the
  PERST# signal

  @param[in]  This                        - Low level function table
  @param[in]  PciePort                    - PCIe Root Port
  @param[in]  InputParameters             - SW EQ Input Parameters

  @retval EFI_SUCCESS            - Pulsed PERST# and retrained link successfully
  @retval EFI_UNSUPPORTED        - Didn't assert GPIO
  @retval EFI_INVALID_PARAMETER  - Didn't assert GPIO
  @retval EFI_TIMEOUT            - Link did not train after pulsing PERST#
**/
EFI_STATUS
EFIAPI
SklResetEndpointPerst (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  PCIE_PORT_INFO                    *PciePort,
  IN  PCIE_SWEQ_INPUT_PARAMETERS        *InputParameters
  );

///
///
/**
  Open port for monitor

  @param[in]  This                          - Low level function table

  @retval Monitor Port
**/
UINT32
EFIAPI
SklOpenMonitor (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This
  );

/**
  Close port for monitor

  @param[in]  This                          - Low level function table
  @param[in]  MonitorPort                   - Monitor Port
**/
VOID
EFIAPI
SklCloseMonitor (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN UINT32                             MonitorPort
  );

/**
  Get Current Error Count

  @param[in]  This                          - Low level function table
  @param[in]  MonitorPort                   - Monitor Port
  @param[in]  PciePort                      - PCIe Root Port
**/
UINT32
EFIAPI
SklSaPcieGetErrorCount (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  UINT32                            MonitorPort,
  IN  PCIE_PORT_INFO                    *PciePort
  );

/**
  Clear Current Error Count for all Root Ports

  @param[in]  This                          - Low level function table
  @param[in]  MonitorPort                   - Monitor Port
**/
VOID
EFIAPI
SklSaPcieClearErrorCount (
  IN  PCIE_SI_LOW_LEVEL_FUNCTION_CALLS  *This,
  IN  UINT32                            MonitorPort
  );

///
///

/**
  This function gets the low level functions for the SA PCIe interface

  @param[in]  PCIE_PEI_PREMEM_CONFIG_GEN3      - PciePeiPreMemConfig
  @param[out] SaPcieLowLevelFunctionCalls - Table of function calls for SA PEG

  @retval EFI_SUCCESS - Table of function calls returned successfully
**/
EFI_STATUS
GetSklPegLowLevelFunctionCalls (
  IN       PCIE_PEI_PREMEM_CONFIG_GEN3             *PciePeiPreMemConfig,
  OUT      PCIE_SI_LOW_LEVEL_FUNCTION_CALLS   *SaPcieLowLevelFunctionCalls
  );

/**
  This function gets the private data for the SA PCIe low level functions

  @param[in]  PCIE_PEI_PREMEM_CONFIG_GEN3   - PciePeiPreMemConfig
  @param[in]  SA_MISC_PEI_CONFIG       - MISC config block from SA Policy PPI
  @param[out] SaPciePrivateData        - Table of function calls for SA PEG

  @retval EFI_SUCCESS - Table of function calls returned successfully
**/
EFI_STATUS
GetSklPegPrivateData (
  IN       PCIE_PEI_PREMEM_CONFIG_GEN3             *PciePeiPreMemConfig,
  IN       HOST_BRIDGE_PREMEM_CONFIG          *HostBridgePreMemConfig,
  OUT      SA_PCIE_PRIVATE_FUNCTION_CALLS     *SaPciePrivateData
  );

/**
  Returns the number of DMI bundles for current CPU

  @retval UINT8
**/
UINT8
GetMaxPegBundles (
  );

#endif  ///< _SA_PEG_LOW_LEVEL_H_
