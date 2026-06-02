/** @file
  JSL PCH SCS init.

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

#include <ScsSdController.h>
#include <Register/PchPcrRegs.h>
#include <Library/PchPciBdfLib.h>
#include <Library/PmcSocLib.h>
#include <Library/GpioNativePads.h>

#include "PchInitPei.h"

IOSF2OCP_PORT  mUfsPort = {
  PID_UFSX2,
  0
};

SCS_UFS_MMP  mUfsMmp = {
  PID_MMP_UFSX2,
  (BIT1 | BIT0)
};

/**
  Get the number of lanes that a given UFS controller may use.

  @return A number of available lanes.
**/
STATIC
UINT8
IclPchScsUfsGetNumOfAvailableLanes (
  VOID
  )
{
  UINT8  LaneIndex;
  UINT8  AvailableLanes;

  //
  // According to UFS 2.0 specification UFS can support up to 2 lanes.
  //
  AvailableLanes = 0;
  for (LaneIndex = 0; LaneIndex < 2; LaneIndex++) {
    if (PchFiaIsUfsLaneConnected (0, LaneIndex)) {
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
IclPchScsUfsDisable (
  IN SCS_UFS_HANDLE  *ScsUfsHandle
  )
{
  PsfDisableDevice (PsfScsUfsPort (0));
  PmcDisableScsUfs (0);
}

/**
  Called after disabling BAR1 in IOSF2OCP.

  @param[in] ScsUfsHandle  Handle
**/
VOID
IclPchScsUfsBar1Disable (
  IN SCS_UFS_HANDLE  *ScsUfsHandle
  )
{
  PsfDisableDeviceBar (PsfScsUfsPort (0), (BIT3 | BIT2));
}

/**
  Initializes UFS handle.

  @param[in]  SiPolicyPpi   SiPolicy
  @param[in]  ScsInfoHob    SCS info hob
  @param[out] ScsUfsHandle  initialized handle on output

  @retval EFI_SUCESS  Handle initialized
  @retval Others      Failed to initialize
**/
EFI_STATUS
IclPchScsInitUfsHandle (
  IN  SI_POLICY_PPI   *SiPolicyPpi,
  IN  SCS_INFO_HOB    *ScsInfoHob,
  OUT SCS_UFS_HANDLE  *ScsUfsHandle
  )
{
  EFI_STATUS       Status;
  UINT8            InterruptPin;
  UINT8            Irq;
  SCS_UFS_CONFIG   *UfsConfig;

  ZeroMem (ScsUfsHandle, sizeof (SCS_UFS_HANDLE));

  ScsUfsHandle->Controller.Iosf2OcpPort = &mUfsPort;
  ScsUfsHandle->Controller.Mmp = &mUfsMmp;
  ScsUfsHandle->Controller.PciCfgBase = ScsUfsPciCfgBase (0);
  ScsUfsHandle->Controller.MmioBase = PcdGet32 (PcdSiliconInitTempMemBaseAddr);

  ScsUfsHandle->SocConfig.IsBootMedium = FALSE;
  ScsUfsHandle->SocConfig.NumOfLanes = IclPchScsUfsGetNumOfAvailableLanes ();
  ItssGetDevIntConfig (
    SiPolicyPpi,
    ScsUfsDevNumber (0),
    ScsUfsFuncNumber (0),
    &InterruptPin,
    &Irq
    );
  ScsUfsHandle->SocConfig.IntPin = InterruptPin;
  ScsUfsHandle->SocConfig.Irq = Irq;

  Status = GetConfigBlock ((VOID*) SiPolicyPpi, &gUfsConfigGuid, (VOID*) &UfsConfig);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to locate UFS config block\n"));
    return EFI_NOT_FOUND;
  }

  ScsUfsHandle->Config = &UfsConfig->UfsControllerConfig[0];

  ScsUfsHandle->Callbacks.Disable = IclPchScsUfsDisable;
  ScsUfsHandle->Callbacks.Bar1Disable = IclPchScsUfsBar1Disable;

  ScsUfsHandle->UfsInfo = &ScsInfoHob->UfsInfo[0];
  return EFI_SUCCESS;
}

SCS_SD_DLL  mEmmcHcDll = {0x505, 0x0B0B, 0x1C292828, 0x1C0B5F32, 0x21808, 0x1818};
SCS_SD_CAPS mEmmcCaps = {0x3050EB1E, 0x40040C8};

IOSF2OCP_PORT  mEmmcPort = {
  PID_EMMC,
  0
};

IOSF2OCP_PORT  mJslEmmcPort = {
  PID_EMMC_V1_1,
  0
};

/**
  Called as a last step in eMMC controller disable flow.

  @param[in] ScsEmmcHandle  Handle
**/
VOID
IclPchScsEmmcDisable (
  IN SCS_EMMC_HANDLE  *ScsEmmcHandle
  )
{
  PsfDisableDevice (PsfScsEmmcPort ());
  PmcDisableScsEmmc ();
}

/**
  Called after disabling BAR1 in IOSF2OCP.

  @param[in] ScsEmmcHandle  Handle
**/
VOID
IclPchScsEmmcBar1Disable (
  IN SCS_EMMC_HANDLE  *ScsEmmcHandle
  )
{
  PsfDisableDeviceBar (PsfScsEmmcPort (), (BIT3 | BIT2));
}

/**
  Called after eMMC MMIO init with the intention to enable eMMC
  phy.

  @param[in] ScsEmmcHandle  Handle
**/
VOID
IclPchScsEmmcPhyEnable (
  IN SCS_EMMC_HANDLE  *ScsEmmcHandle
  )
{
  UINT8              Index;
  SCS_EMMC_CONFIG    *EmmcConfig;

  EmmcConfig = ScsEmmcHandle->Config;

  GpioSetNativePadByFunction (GPIO_FUNCTION_EMMC_CMD, EmmcConfig->GpioConfig.Cmd.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_EMMC_CMD, EmmcConfig->GpioConfig.Cmd.PinMux, EmmcConfig->GpioConfig.Cmd.PadTermination);
  for (Index = 0; Index < SCS_EMMC_MAX_DATA_GPIOS; Index++) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_EMMC_DATA (Index), EmmcConfig->GpioConfig.Data[Index].PinMux);
    GpioSetElectricalConfigByFunction (GPIO_FUNCTION_EMMC_DATA (Index), EmmcConfig->GpioConfig.Data[Index].PinMux, EmmcConfig->GpioConfig.Data[Index].PadTermination);
  }
  GpioSetNativePadByFunction (GPIO_FUNCTION_EMMC_RCLK, EmmcConfig->GpioConfig.Rclk.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_EMMC_RCLK, EmmcConfig->GpioConfig.Rclk.PinMux, EmmcConfig->GpioConfig.Rclk.PadTermination);
  GpioSetNativePadByFunction (GPIO_FUNCTION_EMMC_CLK, EmmcConfig->GpioConfig.Clk.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_EMMC_CLK, EmmcConfig->GpioConfig.Clk.PinMux, EmmcConfig->GpioConfig.Clk.PadTermination);
  GpioSetNativePadByFunction (GPIO_FUNCTION_EMMC_RESETB, EmmcConfig->GpioConfig.Resetb.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_EMMC_RESETB, EmmcConfig->GpioConfig.Resetb.PinMux, EmmcConfig->GpioConfig.Resetb.PadTermination);
}

/**
  Initializes eMMC handle.

  @param[in]  SiPolicyPpi      SiPolicy
  @param[in]  ScsInfoHob       SCS info hob
  @param[out] ScsEmmcHandle  initialized handle on output

  @retval EFI_SUCESS  Handle initialized
  @retval Others      Failed to initialize
**/
EFI_STATUS
IclPchScsInitEmmcHandle (
  IN  SI_POLICY_PPI    *SiPolicyPpi,
  IN  SCS_INFO_HOB     *ScsInfoHob,
  OUT SCS_EMMC_HANDLE  *ScsEmmcHandle
  )
{
  EFI_STATUS       Status;
  UINT8            InterruptPin;
  UINT8            Irq;
  SCS_EMMC_CONFIG  *EmmcConfig;

  ZeroMem (ScsEmmcHandle, sizeof (SCS_EMMC_HANDLE));

  if (IsJslPch ()) {
    ScsEmmcHandle->Controller.Iosf2OcpPort = &mJslEmmcPort;
  } else {
    ScsEmmcHandle->Controller.Iosf2OcpPort = &mEmmcPort;
  }
  ScsEmmcHandle->Controller.PciCfgBase = ScsEmmcPciCfgBase ();
  ScsEmmcHandle->Controller.MmioBase = PcdGet32 (PcdSiliconInitTempMemBaseAddr);

  CopyMem (&ScsEmmcHandle->SocConfig.Caps, &mEmmcCaps, sizeof (SCS_SD_CAPS));
  CopyMem (&ScsEmmcHandle->SocConfig.DefaultDll, &mEmmcHcDll, sizeof (SCS_SD_DLL));

  ItssGetDevIntConfig (
    SiPolicyPpi,
    ScsEmmcDevNumber (),
    ScsEmmcFuncNumber (),
    &InterruptPin,
    &Irq
    );
  ScsEmmcHandle->SocConfig.IntPin = InterruptPin;
  ScsEmmcHandle->SocConfig.Irq = Irq;

  Status = GetConfigBlock ((VOID*) SiPolicyPpi, &gEmmcConfigGuid, (VOID*) &EmmcConfig);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to locate eMMC config block\n"));
    return EFI_NOT_FOUND;
  }
  ScsEmmcHandle->Config = EmmcConfig;

  ScsEmmcHandle->Callbacks.Disable = IclPchScsEmmcDisable;
  ScsEmmcHandle->Callbacks.Bar1Disable = IclPchScsEmmcBar1Disable;
  ScsEmmcHandle->Callbacks.PhyEnable = IclPchScsEmmcPhyEnable;

  ScsEmmcHandle->EmmcInfo = &ScsInfoHob->EmmcInfo;
  return EFI_SUCCESS;
}

SCS_SD_DLL mSdCardDll = {0x0505, 0x0A12, 0x28292929, 0x3F0A4848, 0x2182F, 0x0};
SCS_SD_CAPS mSdCardCaps = {0x1050E75C, 0x40000C8};

IOSF2OCP_PORT  mSdCardPort = {
  PID_SDX,
  0
};

/**
  Called as a last step in SD card controller disable flow.

  @param[in] ScsSdCardHandle  Handle
**/
VOID
IclPchScsSdCardDisable (
  IN SCS_SDCARD_HANDLE  *ScsSdCardHandle
  )
{
  PsfDisableDevice (PsfScsSdCardPort ());
  PmcDisableScsSdCard ();
}

/**
  Called after disabling BAR1 in IOSF2OCP.

  @param[in] ScsSdCardHandle  Handle
**/
VOID
IclPchScsSdCardBar1Disable (
  IN SCS_SDCARD_HANDLE  *ScsSdCardHandle
  )
{
  PsfDisableDeviceBar (PsfScsSdCardPort (), (BIT3 | BIT2));
}

/**
  Called after SD card MMIO init with the intention to enable SD card
  phy.

  @param[in] ScsSdCardHandle  Handle
**/
VOID
IclPchScsSdCardPhyEnable (
  IN SCS_SDCARD_HANDLE  *ScsSdCardHandle
  )
{
  UINT8              Index;
  SCS_SDCARD_CONFIG  *SdCardConfig;

  SdCardConfig = ScsSdCardHandle->Config;

  GpioSetNativePadByFunction (GPIO_FUNCTION_SD_PWR_EN_B, SdCardConfig->GpioConfig.PowerEnable.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_PWR_EN_B, SdCardConfig->GpioConfig.PowerEnable.PinMux, SdCardConfig->GpioConfig.PowerEnable.PadTermination);
  GpioSetNativePadByFunction (GPIO_FUNCTION_SD_CMD, SdCardConfig->GpioConfig.Cmd.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_CMD, SdCardConfig->GpioConfig.Cmd.PinMux, SdCardConfig->GpioConfig.Cmd.PadTermination);
  for (Index = 0; Index < SCS_SDCARD_MAX_DATA_GPIOS; Index++) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_SD_DATA (Index), SdCardConfig->GpioConfig.Data[Index].PinMux);
    GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_DATA (Index), SdCardConfig->GpioConfig.Data[Index].PinMux, SdCardConfig->GpioConfig.Data[Index].PadTermination);
  }
  GpioSetNativePadByFunction (GPIO_FUNCTION_SD_CDB, SdCardConfig->GpioConfig.Cdb.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_CDB, SdCardConfig->GpioConfig.Cdb.PinMux, SdCardConfig->GpioConfig.Cdb.PadTermination);
  GpioSetNativePadByFunction (GPIO_FUNCTION_SD_CLK, SdCardConfig->GpioConfig.Clk.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_CLK, SdCardConfig->GpioConfig.Clk.PinMux, SdCardConfig->GpioConfig.Clk.PadTermination);
  GpioSetNativePadByFunction (GPIO_FUNCTION_SD_WP, SdCardConfig->GpioConfig.Wp.PinMux);
  GpioSetElectricalConfigByFunction (GPIO_FUNCTION_SD_WP, SdCardConfig->GpioConfig.Wp.PinMux, SdCardConfig->GpioConfig.Wp.PadTermination);
  GpioEnableScsSdCardDetect ();
}

/**
  Initializes Sd card handle.

  @param[in]  SiPolicyPpi      SiPolicy
  @param[in]  ScsInfoHob       SCS info hob
  @param[out] ScsSdCardHandle  initialized handle on output

  @retval EFI_SUCESS  Handle initialized
  @retval Others      Failed to initialize
**/
STATIC
EFI_STATUS
IclPchScsInitSdCardHandle (
  IN  SI_POLICY_PPI      *SiPolicyPpi,
  IN  SCS_INFO_HOB       *ScsInfoHob,
  OUT SCS_SDCARD_HANDLE  *ScsSdCardHandle
  )
{
  EFI_STATUS         Status;
  UINT8              InterruptPin;
  UINT8              Irq;
  SCS_SDCARD_CONFIG  *SdCardConfig;

  ZeroMem (ScsSdCardHandle, sizeof (SCS_SDCARD_HANDLE));

  ScsSdCardHandle->Controller.Iosf2OcpPort = &mSdCardPort;
  ScsSdCardHandle->Controller.PciCfgBase = ScsSdCardPciCfgBase ();
  ScsSdCardHandle->Controller.MmioBase = PcdGet32 (PcdSiliconInitTempMemBaseAddr);

  CopyMem (&ScsSdCardHandle->SocConfig.Caps, &mSdCardCaps, sizeof (SCS_SD_CAPS));
  CopyMem (&ScsSdCardHandle->SocConfig.DefaultDll, &mSdCardDll, sizeof (SCS_SD_DLL));

  ItssGetDevIntConfig (
    SiPolicyPpi,
    ScsSdCardDevNumber (),
    ScsSdCardFuncNumber (),
    &InterruptPin,
    &Irq
    );
  ScsSdCardHandle->SocConfig.IntPin = InterruptPin;
  ScsSdCardHandle->SocConfig.Irq = Irq;

  Status = GetConfigBlock ((VOID*) SiPolicyPpi, &gSdCardConfigGuid, (VOID*) &SdCardConfig);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to locate SD card config block\n"));
    return EFI_NOT_FOUND;
  }
  ScsSdCardHandle->Config = SdCardConfig;

  ScsSdCardHandle->Callbacks.Disable = IclPchScsSdCardDisable;
  ScsSdCardHandle->Callbacks.Bar1Disable = IclPchScsSdCardBar1Disable;
  ScsSdCardHandle->Callbacks.PhyEnable = IclPchScsSdCardPhyEnable;

  ScsSdCardHandle->SdCardInfo = &ScsInfoHob->SdCardInfo;
  return EFI_SUCCESS;
}

/**
  Initializes Iosf2Ocp bridges.
**/
VOID
IclPchIosf2OcpInitializeBridges (
  )
{
  //
  // On ICL SCS has 3 bridges. One with SdCard controller,
  // one with eMMC and one with UFS.
  //
  Iosf2OcpConfigurePowerAndClockGating (mSdCardPort.BridgePortId, 0x81DE17);
  Iosf2OcpEnableSnoopedTransactions (mSdCardPort.BridgePortId);

  if (IsJslPch ()) {
    Iosf2OcpConfigurePowerAndClockGating (mJslEmmcPort.BridgePortId, 0x1D847);
    Iosf2OcpEnableSnoopedTransactions (mJslEmmcPort.BridgePortId);
  } else {
    if (IsPchLp ()) {
      Iosf2OcpConfigurePowerAndClockGating (mEmmcPort.BridgePortId, 0x1D847);
      Iosf2OcpEnableSnoopedTransactions (mEmmcPort.BridgePortId);
    }
  }

  if (IsPchLp () || IsPchN ()) {
    Iosf2OcpConfigurePowerAndClockGating (mUfsPort.BridgePortId, 0xDFF80F);
    Iosf2OcpEnableSnoopedTransactions (mUfsPort.BridgePortId);
  }
}

/**
  Initializes JSL PCH SCS subsytem.

  @param[in] SiPolicyPpi  SI policy PPI.
**/
VOID
ScsInit (
  IN SI_POLICY_PPI  *SiPolicyPpi
  )
{
  VOID               *HobPointer;
  SCS_INFO_HOB       ScsInfoHob;
  SCS_SDCARD_HANDLE  ScsSdCardHandle;
  SCS_EMMC_HANDLE    ScsEmmcHandle;
  SCS_UFS_HANDLE     ScsUfsHandle;
  EFI_STATUS         Status;

  DEBUG ((DEBUG_INFO, "ScsInit(): Start\n"));
  IclPchIosf2OcpInitializeBridges ();

  ZeroMem (&ScsInfoHob, sizeof (SCS_INFO_HOB));

  //
  // If SdCard is not supported by PMC skip whole SD card init.
  // PSF access to the device has already been disabled in pre-mem.
  //
  if (IsPchSdCardSupported () && PmcIsScsSdCardSupported ()) {
    Status = IclPchScsInitSdCardHandle (SiPolicyPpi, &ScsInfoHob, &ScsSdCardHandle);
    if (!EFI_ERROR (Status)) {
      ScsSdCardInit (&ScsSdCardHandle);
    }
  }

  //
  // If eMMC is not supported by PMC skip whole eMMC init.
  // PSF access to the device has already been disabled in pre-mem.
  //
  if (IsPchEmmcSupported () && PmcIsScsEmmcSupported ()) {
    Status = IclPchScsInitEmmcHandle (SiPolicyPpi, &ScsInfoHob, &ScsEmmcHandle);
    if (!EFI_ERROR (Status)) {
      ScsEmmcInit (&ScsEmmcHandle);
    }
  }

  //
  // If UFS is not supported by PMC skip whole UFS init.
  // PSF access to the device has already been disabled in pre-mem.
  //
  if (PmcIsScsUfsSupported (0)) {
    Status = IclPchScsInitUfsHandle (SiPolicyPpi, &ScsInfoHob, &ScsUfsHandle);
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

  if (IsPchEmmcSupported () && !PmcIsScsEmmcSupported ()) {
    DEBUG ((DEBUG_INFO, "SCS eMMC Fuse disabled - performing PSF disable\n"));
    PsfDisableDevice (PsfScsEmmcPort ());
  }

  if (IsPchSdCardSupported () && !PmcIsScsSdCardSupported ()) {
    DEBUG ((DEBUG_INFO, "SCS SD Card Fuse disabled - performing PSF disable\n"));
    PsfDisableDevice (PsfScsSdCardPort ());
  }

  for (Index = 0; Index < PchGetMaxUfsNum (); Index++) {
    if (!PmcIsScsUfsSupported (Index)) {
      DEBUG ((DEBUG_INFO, "SCS UFS[%d] Fuse disabled - performing PSF disable\n", Index));
      PsfDisableDevice (PsfScsUfsPort (Index));
    }
  }
}

