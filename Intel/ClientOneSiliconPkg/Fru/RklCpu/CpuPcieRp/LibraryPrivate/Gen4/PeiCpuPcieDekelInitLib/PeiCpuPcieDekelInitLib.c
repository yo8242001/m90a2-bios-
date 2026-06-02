/** @file
  This file contains functions that initializes Dekel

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

@par Specification Reference:
**/

#include <Library/PeiCpuPcieDekelInitLib.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <CpuSbInfo.h>
#include <Library/DebugLib.h>
#include <Library/PreSiliconEnvDetectLib.h>
#include <Library/CpuPlatformLib.h>

/**
  This function returns Dekel PID according to PCIe RootPort controller index

  @param[in]  RpIndex          The root port to be initialized (zero based).

  @retval CPU_SB_DEVICE_PID    Returns PID for SBI Access
**/
CPU_SB_DEVICE_PID
CpuPcieGetDekelSbPid (
  IN  UINT32   RpIndex
  )
{
  CPU_SB_DEVICE_PID  CpuSbDevicePid;

  switch(RpIndex){
    case 0:
      CpuSbDevicePid = (CPU_SB_DEVICE_PID)CPU_SB_PID_DEKEL_IO4;
      break;
    case 1:
    case 2:
    case 3:
      CpuSbDevicePid = (CPU_SB_DEVICE_PID)CPU_SB_PID_DEKEL_IO16;
      break;
    default:
      ASSERT(FALSE);
      CpuSbDevicePid = 0;
      break;
  }
  return CpuSbDevicePid;
}

/**
  Read DEKEL FW download status

  @param[in]  CpuSbDevicePid   CPU SB Device Port ID

  @retval     BOOLEAN          Fw Download Completed TRUE or FALSE
**/

BOOLEAN
EFIAPI
DekelFwStatus (
  IN  UINT32   RpIndex
)
{
  CPU_SB_DEVICE_PID  CpuSbDevicePid;

  CpuSbDevicePid = CpuPcieGetDekelSbPid (RpIndex);

  if ((CpuRegbarRead32(CpuSbDevicePid, R_DEKEL_FW_STATUS) & (UINT32)BIT15) != BIT15) {
    switch (CpuSbDevicePid) {
      case CPU_SB_PID_DEKEL_IO4:
        DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed for x4 controller (PEG 060) PHY !!!\n"));
        ASSERT(FALSE);
        break;
      case CPU_SB_PID_DEKEL_IO16:
        DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed for x16 controller PHY !!!\n"));
        ASSERT(FALSE);
        break;
      default:
        DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed!!!\n"));
        break;
    }
    return FALSE;
  }
  return TRUE;
}

/**
  Initialize the Dekel in PEI

  @param[in]  CpuSbDevicePid   CPU SB Device Port ID
**/

VOID
EFIAPI
DekelInit (
  IN  UINT32   RpIndex
  )
{
  if (!IsSimicsEnvironment ()) {
    UINT8     Index;
    UINT16    NumberOfLanes;
    CPU_SB_DEVICE_PID  CpuSbDevicePid;

    NumberOfLanes = 0;
    CpuSbDevicePid = CpuPcieGetDekelSbPid (RpIndex);

    if (CpuSbDevicePid == CPU_SB_PID_DEKEL_IO4) {
      NumberOfLanes = CPU_PCIE_x4_MAX_LANES;
    } else if (CpuSbDevicePid == CPU_SB_PID_DEKEL_IO16) {
      NumberOfLanes = CPU_PCIE_x16_MAX_LANES;
    }

    if (GetCpuStepping () == EnumRklQ0) { // Check for RKLS B0 stepping
      for(Index = 0; Index < NumberOfLanes; Index++) {
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CALIB_CFG4, 0x28141566);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_FAST_FLT_CFG, 0xDB41E1E);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_L0S_CFG, 0xA73);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_SAVE_RESTORE0, 0x276CDFFC);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CFG13, 0x2E0001E0);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CFG3, 0x25800A00);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_COARSE_CFG3, 0x433012C);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_SQUELCH_CTRL, 0x3A0033E0);
      }
    } else {
      for(Index = 0; Index < NumberOfLanes; Index++) {
        //
        // PMD ANA CSR registers
        //
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_REDO_RX_CALIB_EQ_TRAIN_OFFSET, 0x3200407);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_L0S_CFG, 0xA73);
        CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_SQUELCH_CTRL_OFFSET, 0x3A0033E0);
      }
    }
    CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_ANA_DWORD0, 0x00001F71);
    CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_ANA_DWORD1, 0x800184C0);
    CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_DIG_DWORD6, 0x00000001);
  }
}
/**
  Read DEKEL Firmware Version

  @param[in]  CpuSbDevicePid   CPU SB Device Port ID

  @retval     UINT32         Dekel Firmware Version
**/

UINT32
EFIAPI
GetDekelFwVersion (
  IN  UINT32   RpIndex
)
{
  UINT32             DekelFwVersion;
  CPU_SB_DEVICE_PID  CpuSbDevicePid;

  CpuSbDevicePid = CpuPcieGetDekelSbPid (RpIndex);
  DekelFwVersion = CpuRegbarRead32(CpuSbDevicePid, R_DEKEL_FW_VERSION_OFFSET);
  DEBUG ((DEBUG_INFO, "DekelFwVersion %x\n", DekelFwVersion));
  return DekelFwVersion;
}

/**
  Create Dekel Phy Port Map based on the Supported SKU

  @retval     UINT32         Dekel Port Map
**/

UINT32
EFIAPI
CpuPcieGetDekelPortMap (
  VOID
)
{
  UINT8                 DekelMap;

  DekelMap = 0;
  if (GetCpuFamily() == EnumCpuRklUltUlx) {
    DekelMap |= BIT0;
  }
  if (GetCpuFamily() == EnumCpuRklDtHalo) {
    DekelMap |= (BIT3 | BIT2 | BIT1 | BIT0);
  }
  return DekelMap;
}

/**
  Check Dekel Phy Controller is enabled

  @param[in]             None

  @retval   TRUE         If PCIe Gen 4 Disable fuse is zero and Pcie set up option is enabled.
  @retval   FALSE        If PCIe Gen 4 Disable fuse is non-zero or Pcie setup option is disabled.
**/

BOOLEAN
EFIAPI
IsDekelPhyCtrlEnabled (
  VOID
)
{
  return FALSE;
}
