/** @file
  TGL PCH SCS init.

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

#include <Register/PchPcrRegs.h>
#include <Library/PchPciBdfLib.h>
#include <Library/PmcSocLib.h>
#include "PchInitPei.h"

IOSF2OCP_PORT  mUfs0Port = {
  PID_UFSX2,
  0
};

IOSF2OCP_PORT  mUfs1Port = {
  PID_UFSX2,
  1
};

SCS_UFS_MMP  mUfs0Mmp = {
  PID_MMP_UFSX2A,
  (BIT1 | BIT0)
};

SCS_UFS_MMP mUfs1Mmp = {
  PID_MMP_UFSX2B,
  (BIT1 | BIT0)
};

/**
  Get the number of lanes that a given UFS controller may use.

  @param[in] UfsIndex  Index of the UFS

  @return A number of available lanes.
**/
STATIC
UINT8
TglPchScsUfsGetNumOfAvailableLanes (
  IN UINT32  UfsIndex
  )
{
  UINT8  LaneIndex;
  UINT8  AvailableLanes;

  //
  // According to UFS 2.0 specification UFS can support up to 2 lanes.
  //
  AvailableLanes = 0;
  for (LaneIndex = 0; LaneIndex < 2; LaneIndex++) {
    if (PchFiaIsUfsLaneConnected (UfsIndex, LaneIndex)) {
      AvailableLanes++;
    } else {
      break;
    }
  }

  return AvailableLanes;
}

/**
  Called as a last step in UFS controller disable flow.

  @param[in] ScsUfsHandle  Handle
**/
VOID
TglPchScsUfsDisable (
  IN SCS_UFS_HANDLE *ScsUfsHandle
  )
{
  //
  // NOTE: IOSF2OCP controller index just happens to match the PSF and PMC controller index. In general they do not
  // have to be the same.
  //
  PsfDisableDevice (PsfScsUfsPort (ScsUfsHandle->Controller.Iosf2OcpPort->ControllerIndex));
  PmcDisableScsUfs (ScsUfsHandle->Controller.Iosf2OcpPort->ControllerIndex);
}

/**
  Called after disabling BAR1 in IOSF2OCP.

  @param[in] ScsUfsHandle  Handle
**/
VOID
TglPchScsUfsBar1Disable (
  IN SCS_UFS_HANDLE  *ScsUfsHandle
  )
{
  //
  // NOTE: IOSF2OCP controller index just happens to match the PSF controller index. In general they do not
  // have to be the same.
  //
  PsfDisableDeviceBar (PsfScsUfsPort (ScsUfsHandle->Controller.Iosf2OcpPort->ControllerIndex), (BIT3 | BIT2));
}

/**
  Initializes UFS handle.

  @param[in]  UfsIndex             Index of the UFS
  @param[in]  SiPolicyPpi          SiPolicy
  @param[in]  ScsInfoHob           SCS info hob
  @param[in]  UfsControllerConfig  Pointer to UFS controller platform config
  @param[out] ScsUfsHandle         Initialized handle on output

  @retval EFI_SUCESS  Handle initialized
  @retval Others      Failed to initialize
**/
EFI_STATUS
TglPchScsInitUfsHandle (
  IN  UINT8                      UfsIndex,
  IN  SI_POLICY_PPI              *SiPolicyPpi,
  IN  SCS_INFO_HOB               *ScsInfoHob,
  IN  SCS_UFS_CONTROLLER_CONFIG  *UfsControllerConfig,
  OUT SCS_UFS_HANDLE             *ScsUfsHandle
  )
{
  UINT8            InterruptPin;
  UINT8            Irq;

  if (UfsIndex == 0) {
    ScsUfsHandle->Controller.Iosf2OcpPort = &mUfs0Port;
    ScsUfsHandle->Controller.Mmp = &mUfs0Mmp;
  } else if (UfsIndex == 1) {
    ScsUfsHandle->Controller.Iosf2OcpPort = &mUfs1Port;
    ScsUfsHandle->Controller.Mmp = &mUfs1Mmp;
  } else {
    return EFI_INVALID_PARAMETER;
  }
  ScsUfsHandle->Controller.PciCfgBase = ScsUfsPciCfgBase (UfsIndex);
  ScsUfsHandle->Controller.MmioBase = PcdGet32 (PcdSiliconInitTempMemBaseAddr);

  ScsUfsHandle->SocConfig.IsBootMedium = FALSE;
  ScsUfsHandle->SocConfig.NumOfLanes = TglPchScsUfsGetNumOfAvailableLanes (UfsIndex);
  ItssGetDevIntConfig (
    SiPolicyPpi,
    ScsUfsDevNumber (UfsIndex),
    ScsUfsFuncNumber (UfsIndex),
    &InterruptPin,
    &Irq
    );
  ScsUfsHandle->SocConfig.IntPin = InterruptPin;
  ScsUfsHandle->SocConfig.Irq = Irq;

  ScsUfsHandle->Config = UfsControllerConfig;

  ScsUfsHandle->Callbacks.Disable = TglPchScsUfsDisable;
  ScsUfsHandle->Callbacks.Bar1Disable = TglPchScsUfsBar1Disable;

  ScsUfsHandle->UfsInfo = &ScsInfoHob->UfsInfo[UfsIndex];
  return EFI_SUCCESS;
}

/**
  Initializes TGL PCH SCS subsytem.

  @param[in] SiPolicy                 The SI Policy PPI instance
**/
VOID
ScsInit (
  IN SI_POLICY_PPI  *SiPolicy
  )
{
  SCS_UFS_HANDLE             ScsUfsHandle;
  UINT8                      UfsIndex;
  UINT8                      TempUfsIndex;
  UINT32                     MaxUfsNum;
  VOID                       *HobPointer;
  SCS_INFO_HOB               ScsInfoHob;
  EFI_STATUS                 Status;
  SCS_UFS_CONFIG             *UfsConfig;

  DEBUG ((DEBUG_INFO, "ScsInit(): Start\n"));

  //
  // Initialize IOSF2OCP bridge power gating. On TGL there is only
  // one IOSF2OCP bridge.
  //
  Iosf2OcpConfigurePowerAndClockGating (PID_UFSX2, 0x509980F);
  Iosf2OcpEnableSnoopedTransactions (PID_UFSX2);

  ZeroMem (&ScsInfoHob, sizeof (SCS_INFO_HOB));

  Status = GetConfigBlock ((VOID*) SiPolicy, &gUfsConfigGuid, (VOID*) &UfsConfig);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to locate UFS config block\n"));
    return;
  }

  MaxUfsNum = PchGetMaxUfsNum ();
  for (UfsIndex = 0; UfsIndex < MaxUfsNum; UfsIndex++) {
    //
    // ADP-P has only one UFS controller - the one that has been
    // treated as UFS controller 1 on TGP-Lp. To account for that
    // change we switch the index here. Note that the switch shouldn't
    // affect platform configuration indexing and that is why we use
    // UfsIndex to access correct UfsControllerConfig.
    //
    if (IsAdlPch () && IsPchP () && UfsIndex == 0) {
      TempUfsIndex = 1;
    } else {
      TempUfsIndex = UfsIndex;
    }
    //
    // If UFS is not supported by PMC just continue.
    // PSF access to the device has already been disabled in pre-mem.
    //
    if (!PmcIsScsUfsSupported (TempUfsIndex)) {
      continue;
    }
    Status = TglPchScsInitUfsHandle (TempUfsIndex, SiPolicy, &ScsInfoHob, &UfsConfig->UfsControllerConfig[UfsIndex], &ScsUfsHandle);
    if (!EFI_ERROR (Status)) {
      ScsUfsInit (&ScsUfsHandle);
    }
  }

  HobPointer = BuildGuidDataHob (
                 &gScsInfoHobGuid,
                 &ScsInfoHob,
                 sizeof (SCS_INFO_HOB)
                 );
  ASSERT (HobPointer != NULL);

  DEBUG ((DEBUG_INFO, "ScsInit(): Finished\n"));
}

/**
  Disable SCS devices before anyone has chance to do invalid access to them.
**/
VOID
ScsEarlyDisable (
  VOID
  )
{
  UINT8  Index;
  UINT8  UfsIndex;

  for (Index = 0; Index < PchGetMaxUfsNum (); Index++) {
    //
    // ADP-P has only one UFS controller - the one that has been
    // treated as UFS controller 1 on TGP-Lp. To account for that
    // change we switch the index here.
    //
    if (IsAdlPch () && IsPchP () && Index == 0) {
      UfsIndex = 1;
    } else {
      UfsIndex = Index;
    }
    if (!PmcIsScsUfsSupported (UfsIndex)) {
      DEBUG ((DEBUG_INFO, "SCS UFS[%d] Fuse disabled - performing PSF disable\n", UfsIndex));
      PsfDisableDevice (PsfScsUfsPort (UfsIndex));
    }
  }
}

