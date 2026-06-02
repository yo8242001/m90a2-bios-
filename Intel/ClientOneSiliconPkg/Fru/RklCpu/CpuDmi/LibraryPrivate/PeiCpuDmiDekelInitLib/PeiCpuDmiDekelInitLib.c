/** @file
  This file contains functions that initializes Dekel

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

#include <Library/PeiCpuPcieDekelInitLib.h>
#include <CpuSbInfo.h>
#include <Library/DebugLib.h>
#include <Library/PreSiliconEnvDetectLib.h>
#include <Library/CpuDmiInfoLib.h>
#include <Library/CpuPlatformLib.h>

/**
  Read DEKEL FW download status

  @param[in]  CpuSbDevicePid   CPU SB Device Port ID

  @retval     BOOLEAN          Fw Download Completed TRUE or FALSE
**/

BOOLEAN
EFIAPI
DmiDekelFwStatus (
  IN  CPU_SB_DEVICE_PID  CpuSbDevicePid
)
{
  ///
  ///
  if ((CpuRegbarRead32(CpuSbDevicePid, R_DEKEL_FW_STATUS) & (UINT32)BIT15) != BIT15) {
    if (!IsSimicsEnvironment()) {
      switch (CpuSbDevicePid) {
        case CPU_SB_PID_DEKEL_DMIIO:
          DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed for DMI PHY !!!\n"));
          ASSERT(FALSE);
          break;
        default:
          DEBUG ((DEBUG_ERROR, "ERROR: DEKEL FW download failed!!!\n"));
          break;
      }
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
DmiDekelInit (
  IN  CPU_SB_DEVICE_PID  CpuSbDevicePid
)
{
  UINT8     Index;

  DEBUG ((DEBUG_INFO, "DmiDekelInit \n"));

  if (GetCpuStepping () == EnumRklQ0) { // Check for RKLS B0 stepping
    for(Index = 0; Index < GetMaxDmiLanes (); Index++) {
      //
      //  Program data lane
      //
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_TX1_SPARE, 0x152E00);
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_L0S_CFG, 0xA73);
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_SQUELCH_CTRL, 0x3A0033E0);
    }
  } else {
    for (Index = 0; Index < GetMaxDmiLanes (); Index++) {
      //
      //  Program data lane
      //
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_REDO_RX_CALIB_EQ_TRAIN_OFFSET, 0x3200407);
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_L0S_CFG, 0xA73);
      CpuRegbarWrite32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_SQUELCH_CTRL_OFFSET, 0x3A0033E0);
    }
  }
  CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_ANA_DWORD0, 0x00001F71);
  CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_ANA_DWORD1, 0x800184C0);
  CpuRegbarWrite32 (CpuSbDevicePid, R_DEKEL_CMN_DIG_DWORD6, 0x00000001);

  for (Index = 0; Index < GetMaxDmiLanes (); Index++) {
    //
    //  Program data lane
    //
    if (GetCpuStepping () == EnumRklQ0) {
      DEBUG ((DEBUG_INFO, "Index = %x R_DEKEL_TX1_SPARE = %x \n",Index,(CpuRegbarRead32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_TX1_SPARE))));
    } else {
      DEBUG ((DEBUG_INFO, "Index = %x R_DEKEL_REDO_RX_CALIB_EQ_TRAIN_OFFSET = %x \n",Index,(CpuRegbarRead32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_REDO_RX_CALIB_EQ_TRAIN_OFFSET))));
    }
    DEBUG ((DEBUG_INFO, "Index = %x R_DEKEL_CDR_L0S_CFG = %x \n",Index,(CpuRegbarRead32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_CDR_L0S_CFG))));
    DEBUG ((DEBUG_INFO, "Index = %x R_DEKEL_SQUELCH_CTRL_OFFSET = %x \n",Index,(CpuRegbarRead32 (CpuSbDevicePid, Index * LANE_MULTIPLIER + R_DEKEL_SQUELCH_CTRL_OFFSET))));
  }
  
  // ------- PUT here)

  //DMI:

  CpuRegbarWrite32 (0x60, 0x1f00, 0x00001f71);

  CpuRegbarWrite32 (0x60, 0x1f04, 0x800184C0);

  CpuRegbarWrite32 (0x60, 0x0f18, 0x00000001);



  //PEG60:

  CpuRegbarWrite32 (0x55, 0x1f00, 0x00001f71);

  CpuRegbarWrite32 (0x55, 0x1f04, 0x800184C0);

  CpuRegbarWrite32 (0x55, 0x0f18, 0x00000001);



  //PEG10:

  CpuRegbarWrite32 (0x51, 0x1f00, 0x00001f71);

  CpuRegbarWrite32 (0x51, 0x1f04, 0x800184C0);

  CpuRegbarWrite32 (0x51, 0x0f18, 0x00000001);

  // --- receipt END.
}

/**
  Read DEKEL Firmware Version

  @param[in]  CpuSbDevicePid   CPU SB Device Port ID

  @retval     UINT32         Dekel Firmware Version
**/

UINT32
EFIAPI
DmiGetDekelFwVersion (
  IN  CPU_SB_DEVICE_PID  CpuSbDevicePid
)
{
  UINT32       DekelFwVersion;

  DekelFwVersion = CpuRegbarRead32(CpuSbDevicePid, R_DEKEL_FW_VERSION_OFFSET);
  DEBUG ((DEBUG_INFO, "DekelFwVersion %x\n", DekelFwVersion));
  return DekelFwVersion;
}
