/** @file
 Source code for the board SA configuration Pcd init functions in Pre-Memory init phase.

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include "BoardSaConfigPreMem.h"
#include <Library/CpuPlatformLib.h>
#include <Pins/GpioPinsVer2H.h>
#include <PlatformBoardId.h>
#include <Library/PreSiliconEnvDetectLib.h>
#include <PlatformBoardConfig.h>
#include <MrcInterface.h>

/**
  MRC configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval VOID
**/
VOID
RklSSaMiscConfigInit (
  VOID
  )
{
  PcdSet16S (PcdSaDdrFreqLimit, 0);
  return;
}

/**
  Board Memory Init related configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval VOID
**/
VOID
RklSMrcConfigInit (
  VOID
  )
{
  UINT16    BoardId;
  BoardId = PcdGet16 (PcdBoardId);

  // SPD Address Table
  switch (BoardId) {

    case BoardIdRklSUdimmAep:
    case BoardIdRklSSodimmRvp:
      PcdSet8S (PcdMrcSpdAddressTable0, 0xA0);
      PcdSet8S (PcdMrcSpdAddressTable2, 0xA4);
      break;

    // No LP boards so far - put here if needed
    // case xxx:
      // PcdSet8S (PcdMrcSpdAddressTable0, 0xA8);
      // PcdSet8S (PcdMrcSpdAddressTable1, 0x00);
      // PcdSet8S (PcdMrcSpdAddressTable2, 0xA8);
      // PcdSet8S (PcdMrcSpdAddressTable3, 0x00);

    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSOcUdimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
      // NO break;

    default:
      PcdSet8S (PcdMrcSpdAddressTable0, 0xA0);
      PcdSet8S (PcdMrcSpdAddressTable1, 0xA2);
      PcdSet8S (PcdMrcSpdAddressTable2, 0xA4);
      PcdSet8S (PcdMrcSpdAddressTable3, 0xA6);
      break;
  }

  // Setting the default DQ Byte Map. It may be overriden to board specific settings below.
  PcdSet32S (PcdMrcDqByteMap, (UINTN) DqByteMapRklS);
  PcdSet16S (PcdMrcDqByteMapSize, sizeof (DqByteMapRklS));

  if (IsCmlCpu ()) {
    // CML-S MRC expects the actual RCOMP values
    PcdSet32S (PcdMrcRcompResistor, (UINTN) RcompResistorRklSXComp);
    PcdSet32S (PcdMrcRcompTarget,   (UINTN) RcompTargetRklSXComp);
  } else {
    // RKL-S MRC will update RCOMP automatically
    PcdSet32S (PcdMrcRcompResistor, (UINTN) RklSRcompResistorZero);
    PcdSet32S (PcdMrcRcompTarget,   (UINTN) RcompTargetRklSZero);
  }

  PcdSetBoolS (PcdMrcDqPinsInterleavedControl, TRUE);

  // Default is IL
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
    case BoardIdRklSUdimmAep:
    case BoardIdRklSOcUdimmRvp:
      PcdSetBoolS (PcdMrcDqPinsInterleaved, TRUE);
      break;

    default:
      PcdSetBoolS (PcdMrcDqPinsInterleaved, FALSE);
      break;
  }

  // SPD is the same size for all boards (DDR4 / LPDDR4x)
  PcdSet16S (PcdMrcSpdDataSize, SPD_DATA_SIZE);

  // DqsMapCpu2Dram is the same size for all boards
  PcdSet16S (PcdMrcDqsMapCpu2DramSize, sizeof (DqsMapCpu2DramRklSDdr4Rvp));

  //
  // CA Vref routing: board-dependent
  // 0 - VREF_CA goes to both CH_A and CH_B (LPDDR3/DDR3L)
  // 1 - VREF_CA to CH_A, VREF_DQ_A to CH_B (should not be used)
  // 2 - VREF_CA to CH_A, VREF_DQ_B to CH_B (DDR4)
  //
  // Set it to 2 for all our DDR4 boards; it is ignored for LPDDR4
  //
  PcdSet8S (PcdMrcCaVrefConfig, 2);

  // Set MRC board type
  switch (BoardId) {
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSUdimmAep:
    case BoardIdRklSOcUdimmRvp:
      PcdSet8S (PcdSaMiscUserBd, btDesktop6Layer);
      break;

    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      PcdSet8S (PcdSaMiscUserBd, btDesktopSodimm);
      break;

    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
    default:
      PcdSet8S (PcdSaMiscUserBd, btDesktop4Layer);
      break;
  }

  return;
}

/**
  Board SA related GPIO configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval VOID
**/
VOID
RklSSaGpioConfigInit (
  VOID
  )
{
  UINT16    BoardId;
  BoardId = PcdGet16 (PcdBoardId);

  switch (BoardId) {
    //
    // @todo: RKLS boards need to update the PEG RTD3 GPIOs
    //
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      PcdSet8S  (PcdRootPortIndex, 0xFF);
      PcdSet8S  (PcdPcieSlot1GpioSupport, PchGpio);
      PcdSet8S  (PcdPcieSlot1HoldRstExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1HoldRstGpioNo, GPIO_VER2_H_GPP_E4);
      PcdSet8S  (PcdPcieSlot1PwrEnableExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSetBoolS (PcdPcieSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      //
      // Configure CPU M.2 SSD GPIO PCDs
      //
      PcdSet32S(PcdPcieSsd2PwrEnableGpioNo, GPIO_VER2_H_GPP_H16);
      PcdSet32S(PcdPcieSsd2RstGpioNo, GPIO_VER2_H_GPP_F18);
      PcdSetBoolS(PcdPcieSsd2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS(PcdPcieSsd2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG10
      //
      PcdSet32S (PcdPegSlot1WakeGpioPin, GPIO_VER2_H_GPP_E4);
      PcdSet32S (PcdPegSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSet32S (PcdPegSlot1RstGpioNo, GPIO_VER2_H_GPP_E2);
      PcdSetBoolS (PcdPegSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot1RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG11
      //
      PcdSet32S (PcdPegSlot2WakeGpioPin, GPIO_VER2_H_GPP_H5);
      PcdSet32S (PcdPegSlot2PwrEnableGpioNo, GPIO_VER2_H_GPP_F3);
      PcdSet32S (PcdPegSlot2RstGpioNo, GPIO_VER2_H_GPP_F4);
      PcdSetBoolS (PcdPegSlot2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG12
      //
      PcdSet32S (PcdPegSlot3WakeGpioPin, GPIO_VER2_H_GPP_F0);
      PcdSet32S (PcdPegSlot3PwrEnableGpioNo, GPIO_VER2_H_GPP_E5);
      PcdSet32S (PcdPegSlot3RstGpioNo, GPIO_VER2_H_GPP_E0);
      PcdSetBoolS (PcdPegSlot3PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot3RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      break;

    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet8S  (PcdRootPortIndex, 0xFF);
      PcdSet8S  (PcdPcieSlot1GpioSupport, PchGpio);
      PcdSet8S  (PcdPcieSlot1HoldRstExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1HoldRstGpioNo, GPIO_VER2_H_GPP_E4);
      PcdSet8S  (PcdPcieSlot1PwrEnableExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSetBoolS (PcdPcieSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      //
      // Configure CPU M.2 SSD GPIO PCDs
      //
      PcdSet32S(PcdPcieSsd2PwrEnableGpioNo, GPIO_VER2_H_GPP_H16);
      PcdSet32S(PcdPcieSsd2RstGpioNo, GPIO_VER2_H_GPP_F18);
      PcdSetBoolS(PcdPcieSsd2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS(PcdPcieSsd2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG10
      //
      PcdSet32S (PcdPegSlot1WakeGpioPin, GPIO_VER2_H_GPP_E4);
      PcdSet32S (PcdPegSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSet32S (PcdPegSlot1RstGpioNo, GPIO_VER2_H_GPP_E2);
      PcdSetBoolS (PcdPegSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot1RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG11
      //
      PcdSet32S (PcdPegSlot2WakeGpioPin, GPIO_VER2_H_GPP_F0);
      PcdSet32S (PcdPegSlot2PwrEnableGpioNo, GPIO_VER2_H_GPP_E5);
      PcdSet32S (PcdPegSlot2RstGpioNo, GPIO_VER2_H_GPP_E0);
      PcdSetBoolS (PcdPegSlot2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG12
      //
      PcdSet32S (PcdPegSlot3WakeGpioPin, GPIO_VER2_H_GPP_H5);
      PcdSet32S (PcdPegSlot3PwrEnableGpioNo, GPIO_VER2_H_GPP_F3);
      PcdSet32S (PcdPegSlot3RstGpioNo, GPIO_VER2_H_GPP_F4);
      PcdSetBoolS (PcdPegSlot3PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot3RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      break;

    case BoardIdRklSUdimmAep:
      PcdSet8S (PcdRootPortIndex, 0xFF);
      PcdSet8S (PcdPcieSlot1GpioSupport, PchGpio);
      PcdSet8S (PcdPcieSlot1HoldRstExpanderNo, 0);
      PcdSet8S (PcdPcieSlot1PwrEnableExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSetBoolS (PcdPcieSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSet32S (PcdPcieSlot1HoldRstGpioNo, GPIO_VER2_H_GPP_E2);
      PcdSetBoolS (PcdPcieSlot1HoldRstGpioPolarity, PIN_GPIO_ACTIVE_LOW);

      //
      // Configure CPU M.2 SSD GPIO PCDs
      //
      PcdSet32S (PcdPcieSsd2PwrEnableGpioNo, GPIO_VER2_H_GPP_H16);
      PcdSet32S (PcdPcieSsd2RstGpioNo, GPIO_VER2_H_GPP_F18);
      PcdSetBoolS (PcdPcieSsd2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPcieSsd2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      //
      // For PEG10
      //
      PcdSet32S (PcdPegSlot1WakeGpioPin, GPIO_VER2_H_GPP_E4);
      PcdSet32S (PcdPegSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_E1);
      PcdSet32S (PcdPegSlot1RstGpioNo, GPIO_VER2_H_GPP_E2);
      PcdSetBoolS (PcdPegSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPegSlot1RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);

      // No PEG11
      // No PEG12
      break;

    case BoardIdRklSOcUdimmRvp:
    default:
      PcdSet8S  (PcdRootPortIndex, 0xFF);
      PcdSet8S  (PcdPcieSlot1GpioSupport, NotSupported);
      PcdSet8S  (PcdPcieSlot1HoldRstExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1HoldRstGpioNo, 0);
      PcdSetBoolS (PcdPcieSlot1HoldRstGpioPolarity, FALSE);
      PcdSet8S  (PcdPcieSlot1PwrEnableExpanderNo, 0);
      PcdSet32S (PcdPcieSlot1PwrEnableGpioNo, 0);
      PcdSetBoolS (PcdPcieSlot1PwrEnableGpioPolarity, FALSE);
      break;
  }

  //
  // PCIE RTD3 GPIO
  //

  return;
}

/**
  SA Display DDI configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval     VOID
**/
VOID
RklSSaDisplayConfigInit (
  VOID
  )
{
  UINT16    BoardId;
  UINT16    FabId;
  BoardId = PcdGet16(PcdBoardId);
  FabId = PcdGet16(PcdBoardRev);

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet32S (PcdSaDisplayConfigTable, (UINTN) mRklSUdimmRowDisplayDdiConfig);
      PcdSet16S (PcdSaDisplayConfigTableSize, sizeof (mRklSUdimmRowDisplayDdiConfig));
      break;
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      PcdSet32S (PcdSaDisplayConfigTable, (UINTN) mRklSSodimmRowDisplayDdiConfig);
      PcdSet16S (PcdSaDisplayConfigTableSize, sizeof (mRklSSodimmRowDisplayDdiConfig));
      break;
    case BoardIdRklSUdimmAep:
      PcdSet32S (PcdSaDisplayConfigTable, (UINTN)mRklSUdimmAepRowDisplayDdiConfig);
      PcdSet16S (PcdSaDisplayConfigTableSize, sizeof(mRklSUdimmAepRowDisplayDdiConfig));
      break;
    case BoardIdRklSOcUdimmRvp:
      if (FabId == FabIdRklSOcUdimmRvpRev3) {
        PcdSet32S (PcdSaDisplayConfigTable, (UINTN)mRklSOcUdimmFab3RowDisplayDdiConfig);
        PcdSet16S (PcdSaDisplayConfigTableSize, sizeof(mRklSOcUdimmFab3RowDisplayDdiConfig));
      } else {
        PcdSet32S (PcdSaDisplayConfigTable, (UINTN)mRklSOcUdimmRowDisplayDdiConfig);
        PcdSet16S (PcdSaDisplayConfigTableSize, sizeof(mRklSOcUdimmRowDisplayDdiConfig));
      }
      break;

    default:
      break;
  }
  return;
}

/**
  Board USB related configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval VOID
**/
VOID
RklSSaUsbConfigInit (
  VOID
  )
{
  PcdSet8S (PcdCpuUsb30PortEnable, 0);
  return;
}
