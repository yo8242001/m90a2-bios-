/** @file
  This file implements WDT timer clear and Setup features.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2011 - 2020 Intel Corporation.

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

#include <Base.h>
#include <Uefi.h>
#include "DxeOverClock.h"
#include <IccSetupData.h>
#include <Register/CommonMsr.h>
#include <CpuRegs.h>
#include <CoreBiosMsg.h>
#include <Library/DxeMeLib.h>
#include <Library/BaseMemoryLib.h>
#include <SetupVariable.h>

GLOBAL_REMOVE_IF_UNREFERENCED SA_SETUP                  mSaSetup;
GLOBAL_REMOVE_IF_UNREFERENCED CPU_SETUP                 mCpuSetup;
GLOBAL_REMOVE_IF_UNREFERENCED SETUP_DATA                mSetupData;

GLOBAL_REMOVE_IF_UNREFERENCED UINT32                    gSetupVariableAttributes;
GLOBAL_REMOVE_IF_UNREFERENCED UINT32                    gCpuSetupVariableAttributes;
GLOBAL_REMOVE_IF_UNREFERENCED UINT32                    gSaSetupVariableAttributes;
GLOBAL_REMOVE_IF_UNREFERENCED WDT_PROTOCOL              *gWdtDxe;
GLOBAL_REMOVE_IF_UNREFERENCED UINT8                     gWdtTimeOut = 0;

/**
  This function is the entry point for this DXE. It programs the
  Overclocking Setup variables, if it differs from actual value programmed.
  And also it notifies a function before OS and whenever BIOS Setup gets control.

  @param[in] ImageHandle          Image handle of this driver.
  @param[in] SystemTable          Pointer to the EFI System Table.

  @retval EFI_SUCCESS             Initialization complete.
  @retval EFI_UNSUPPORTED         The chipset is unsupported by this driver.
  @retval EFI_OUT_OF_RESOURCES    Do not have enough resources to initialize the driver.
  @retval EFI_DEVICE_ERROR        Device error, driver exits abnormally.
**/
EFI_STATUS
EFIAPI
DxeOverClockEntry (
  IN  EFI_HANDLE         ImageHandle,
  IN  EFI_SYSTEM_TABLE   *SystemTable
  )
{
  EFI_STATUS                Status;
  EFI_HANDLE                Handle;
  MEM_INFO_PROTOCOL         *MemInfoHobProtocol;
  UINTN                     VariableSize;
  EFI_EVENT                 gMemoryUpdateEvent;
  VOID*                     gMemoryUpdateRegistration;

  DEBUG ((DEBUG_INFO, "DxeOverClockEntry entrypoint.\n"));
  
  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &gCpuSetupVariableAttributes,
                  &VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR (Status)) { // If GetVariable fails, return EFI_SUCCESS asuming OC is Disabled.
    DEBUG ((DEBUG_ERROR, "Get CpuSetup Variable fail! Status = %r\n", Status));
    return EFI_SUCCESS;
  }

  //
  // If Overclocking is disabled, return
  //
  if (mCpuSetup.OverclockingSupport == 0) {
    DEBUG ((DEBUG_INFO, "mCpuSetup.OverclockingSupport == 0\n"));
    return EFI_SUCCESS;
  }

  VariableSize = sizeof (SA_SETUP);
  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &gSaSetupVariableAttributes,
                  &VariableSize,
                  &mSaSetup
                  );
  if (EFI_ERROR (Status)) { // If GetVariable fails, return EFI_SUCCESS asuming OC is Disabled.
    DEBUG ((DEBUG_ERROR, "Get SaSetup Variable fail! Status = %r\n", Status));
    return EFI_SUCCESS;
  }

  VariableSize = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  &gSetupVariableAttributes,
                  &VariableSize,
                  &mSetupData
                  );
  if (EFI_ERROR (Status)) { // If GetVariable fails, return EFI_SUCCESS asuming OC is Disabled.
    DEBUG ((DEBUG_ERROR, "Get Setup Variable fail! Status = %r\n", Status));
    return EFI_SUCCESS;
  }

  Status = gBS->LocateProtocol(&gMemInfoProtocolGuid, NULL, (VOID **) &MemInfoHobProtocol);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "Warning:MemInfoHobProtocol not installed, registering callback\n"));
    //
    // Update Memory timing Setup variables with the current MRC configured values
    //
    Status = gBS->CreateEvent (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    GetCurrentMrcSettingsAndInitOcDefaults,
                    NULL,
                    &gMemoryUpdateEvent
                    );
    ASSERT_EFI_ERROR (Status);

    Status = gBS->RegisterProtocolNotify (
                    &gMemInfoProtocolGuid,
                    gMemoryUpdateEvent,
                    &gMemoryUpdateRegistration
                    );
    ASSERT_EFI_ERROR (Status);
  } else {
    DEBUG ((DEBUG_INFO, "Found MemInfoHobProtocol .. \n"));
    GetCurrentMrcSettingsAndInitOcDefaults (NULL, NULL);
  }

  Handle = NULL;
  Status = gBS->InstallMultipleProtocolInterfaces (
                  &Handle,
                  &gOverClockProtocolGuid,
                  NULL,
                  NULL
                  );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  Status = gBS->LocateProtocol (
                  &gWdtProtocolGuid,
                  NULL,
                  (VOID **) &gWdtDxe
                  );
  ASSERT_EFI_ERROR (Status);

  gWdtTimeOut = gWdtDxe->CheckStatus ();

  if (gWdtTimeOut || (mSetupData.PlatformUnstable == 1)) {
    DEBUG ((DEBUG_WARN, "Warning: OverclockDxe WDT Timeout Detected. Reseting settings to default\n"));
    RestoreDefaultHWValues ();
  } else {
    //
    // Update BCLK Settings
    //
    BclkSettings ();
  }

  // Disable OC WDT
  gWdtDxe->Disable();
  
  return EFI_SUCCESS;
}

/**
  Updates memory timing setup variable with current MRC settings and then calls InitOCDefaultValues().

  @param[in] Event    - EFI callback parameter, not used here
  @param[in] Context  - EFI callback parameter, not used here
**/
VOID
EFIAPI
GetCurrentMrcSettingsAndInitOcDefaults (
  IN  EFI_EVENT   Event,
  IN  VOID        *Context
  )
{
  EFI_STATUS                Status;
  MEM_INFO_PROTOCOL         *MemInfoHobProtocol;
  MEMORY_INFO_DATA          *MemInfoData;
  MEMORY_TIMING             *MemoryTiming;

  DEBUG ((DEBUG_INFO, "In GetCurrentMrcSettingsAndInitOcDefaults.\n"));

  Status = gBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, (VOID **) &MemInfoHobProtocol);
  if (!EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "Found Mem Info Hob, updating setup.\n"));
    MemInfoData              = &MemInfoHobProtocol->MemInfoData;
    MemoryTiming             = &MemInfoData->Timing[MemInfoData->Profile];
    mSaSetup.tCL             = (UINT8) MemoryTiming->tCL;
    mSaSetup.tCWL            = (UINT8) MemoryTiming->tCWL;
    mSaSetup.tFAW            = MemoryTiming->tFAW;
    mSaSetup.tRAS            = MemoryTiming->tRAS;
    mSaSetup.tRCDtRP         = (UINT8) MemoryTiming->tRCDtRP;
    mSaSetup.tREFI           = MemoryTiming->tREFI;
    mSaSetup.tRFC            = MemoryTiming->tRFC;
    mSaSetup.tRRD            = (UINT8) MemoryTiming->tRRD;
    mSaSetup.tRTP            = (UINT8) MemoryTiming->tRTP;
    mSaSetup.tWR             = (UINT8) MemoryTiming->tWR;
    mSaSetup.tWTR            = (UINT8) MemoryTiming->tWTR;
    mSaSetup.NModeSupport    = (UINT8) MemoryTiming->NMode;
    mSaSetup.DdrRefClk       = MemInfoData->RefClk;
    mSaSetup.DdrRatio        = MemInfoData->Ratio;

    mSaSetup.MemoryVoltage   = MemInfoData->VddVoltage[MemInfoData->Profile];

    DEBUG ((DEBUG_INFO, "tCL %d\n tRCD/tRP %d\n tRAS %d\n tRFC %d\n tWTR %d\n tRTP %d\n tWR %d\n tRRD %d\n tFAW %d\n",
            mSaSetup.tCL,
            mSaSetup.tRCDtRP,
            mSaSetup.tRAS,
            mSaSetup.tRFC,
            mSaSetup.tWTR,
            mSaSetup.tRTP,
            mSaSetup.tWR,
            mSaSetup.tRRD,
            mSaSetup.tFAW));
  }

  //
  // Initalize OC defaults
  //
  Status = InitOCDefaultValues ();
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "InitOCDefaultValues()! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }
}

/**
  Get current CPU BCLK settings and update setup variable

**/
VOID
BclkSettings (
  VOID
  )
{
  EFI_STATUS                       Status;
  UINTN                            VariableSize;
  ICC_CLOCK_SETTINGS               BclkSettings;

  VariableSize = sizeof (SA_SETUP);
  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &gSaSetupVariableAttributes,
                  &VariableSize,
                  &mSaSetup
                  );
				  
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "Get SaSetup variable FAIL with gSaSetupVariableGuid in BclkSettings() ! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }

  //
  //  Get Clock 2 Settings
  //
  SetMem (&BclkSettings, sizeof (ICC_CLOCK_SETTINGS), 0);

  BclkSettings.ReqClock = CLOCK1;
  Status = HeciGetIccClockSettings (&BclkSettings);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "ERROR:OverClocLibDxe Get Clock Settings messge failed, clock 2. Status = %r\n", Status));
    return;
  } else{
      DEBUG ((DEBUG_INFO, "INFO:OverClockLibDxe current BCLK frequency  = %dkHz\n", BclkSettings.Freq / 1000));
      mSaSetup.BclkFrequency = BclkSettings.Freq / 10000;
  }

/* Intel XTU ended support of Intel XTU BIOS Interface control so we don't need this
  if (mSaSetup.BclkOverride) {
    BclkSettings.Freq = mSaSetup.BclkFrequency * 10000;
    DEBUG ((DEBUG_INFO, "INFO:OverClocLibDxe new BCLK frequency  = %dkHz\n", BclkSettings.Freq / 1000));
    BclkSettings.ReqClock = CLOCK1;
    BclkSettings.CurrentFlags.Flags.Type = 0;
    BclkSettings.CurrentFlags.Flags.ForcePowerFlow = 1;
    BclkSettings.UserFreq = mSaSetup.BclkFrequency * 10000;

    Status = HeciSetIccClockSettings (&BclkSettings);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "ERROR:OverClocLibDxe failed to SetClockSettings, Status = %r\n", Status));
      goto ICC_SHUTDOWN;
    }
    //
    // if Bclk was successfully modified, change the way this function ends
    //
    BclkModified = TRUE;
  }
*/

  Status = gRT->SetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  gSaSetupVariableAttributes,
                  VariableSize,
                  &mSaSetup
                  );
				  
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "Set SaSetup variable FAIL with gSaSetupVariableGuid in BclkSettings() ! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }
}

/**
  Initialize OC default setup variables.

  @retval EFI_SUCCESS         - The function completed successfully.
**/
EFI_STATUS
InitOCDefaultValues (
  VOID
  )
{
  UINT16                            Power;
  UINT16                            Current;
  UINT8                             FusedP0Ratio;
  UINT16                            PowerLimit1;
  UINT16                            PowerLimit2;
  UINT8                             PowerLimit1Time;
  MSR_UNCORE_RATIO_LIMIT_REGISTER   MsrUncoreRatioLimit;
  UINT8                             Index;
  EFI_STATUS                        Status;

  //
  // Store the Factory configured values if IsOcDefaultsInitalized == 0.
  // IsOcDefaultsInitalized will be 0 :
  //    1. During first boot
  //    2. If User goes into BIOS setup and selects: Restore Defaults
  //
  if (mSetupData.IsOcDefaultsInitalized == 0) {

    mSetupData.IsOcDefaultsInitalized = 1;
    mSetupData.PlatformUnstable = 0;

    //Store the Factory Configured (default) Non-Turbo Mode Values.
    mCpuSetup.FlexRatioOverrideDefault = MaxNonTurboRatio_Factoryvalue();
    mCpuSetup.CpuRatio = mCpuSetup.FlexRatioOverrideDefault;

    mCpuSetup.TurboModeDefault = 1;
    mCpuSetup.EnableGvDefault = 1;

    mCpuSetup.OverclockingLockDefault = 0;

    //
    // Store the Factory Configured (default) MaxEfficiency Ratio Values.
    //
    mCpuSetup.MaxEfficiencyRatio = MaxEfficiencyRatio_factory ();
    mCpuSetup.MaxNonTurboRatio = MaxNonTurboRatio_Factoryvalue ();

    //Store the Factory Configured (default) Turbo Ratio Values.
    ReadTurboValues (
      &Power,
      &Current,
      mCpuSetup.RatioLimitRatioDefault,
      &PowerLimit1,
      &PowerLimit2,
      &PowerLimit1Time
      );

    mCpuSetup.PowerLimit1            = PowerLimit1 * 125;
    mCpuSetup.PowerLimit1Default     = mCpuSetup.PowerLimit1;
    mCpuSetup.PowerLimit1Time        = PowerLimit1Time;
    mCpuSetup.PowerLimit2Power       = PowerLimit2 * 125;
    mCpuSetup.PowerLimit2Default     = mCpuSetup.PowerLimit2Power;
    mCpuSetup.PowerLimit1TimeDefault = PowerLimit1Time;

    FusedP0Ratio = MaxTurboRatio_Factoryvalue();
    if ((FusedP0Ratio != 0) && (FusedP0Ratio >= mCpuSetup.RatioLimitRatioDefault[1])) {
      mCpuSetup.RatioLimitRatioDefault[0] = FusedP0Ratio;
    }

    mCpuSetup.OverclockingLock = 0;

    //
    // Save the current frequency and memory timing as safe settings.
    //
    mSaSetup.DdrRefClkDefault = mSaSetup.DdrRefClk;
    mSaSetup.DdrRatioDefault  = mSaSetup.DdrRatio;
    mSaSetup.tCLDefault       = mSaSetup.tCL;
    mSaSetup.tCWLDefault      = mSaSetup.tCWL;
    mSaSetup.tFAWDefault      = mSaSetup.tFAW;
    mSaSetup.tRASDefault      = mSaSetup.tRAS;
    mSaSetup.tRCDtRPDefault   = mSaSetup.tRCDtRP;
    mSaSetup.tREFIDefault     = mSaSetup.tREFI;
    mSaSetup.tRFCDefault      = mSaSetup.tRFC;
    mSaSetup.tRRDDefault      = mSaSetup.tRRD;
    mSaSetup.tRTPDefault      = mSaSetup.tRTP;
    mSaSetup.tWRDefault       = mSaSetup.tWR;
    mSaSetup.tWTRDefault      = mSaSetup.tWTR;
    //
    // Default N-mode is AUTO
    //
    mSaSetup.NModeDefault = mSaSetup.NModeSupport;

    mSaSetup.MemoryVoltageDefault = 0;  // Platform default, no override

    //
    // Save boot up OC values as safe settings
    //
    mCpuSetup.CoreMaxOcRatioDefault            = mCpuSetup.CoreMaxOcRatio;
    mCpuSetup.CoreVoltageModeDefault           = mCpuSetup.CoreVoltageMode;
    mCpuSetup.CoreVoltageOverrideDefault       = mCpuSetup.CoreVoltageOverride;
    mCpuSetup.CoreVfPointOffsetModeDefault     = mCpuSetup.CoreVfPointOffsetMode;
    mCpuSetup.CoreVfPointCountDefault          = mCpuSetup.CoreVfPointCount;
    mCpuSetup.CoreVoltageOffsetDefault         = mCpuSetup.CoreVoltageOffset;
    mCpuSetup.CoreVoltageOffsetPrefixDefault   = mCpuSetup.CoreVoltageOffsetPrefix;
    mCpuSetup.CoreExtraTurboVoltageDefault     = mCpuSetup.CoreExtraTurboVoltage;
    mCpuSetup.RingMaxOcRatioDefault            = mCpuSetup.RingMaxOcRatio;
    mCpuSetup.RingVoltageModeDefault           = mCpuSetup.RingVoltageMode;
    mCpuSetup.RingVoltageOverrideDefault       = mCpuSetup.RingVoltageOverride;
    mCpuSetup.RingVoltageOffsetDefault         = mCpuSetup.RingVoltageOffset;
    mCpuSetup.RingVoltageOffsetPrefixDefault   = mCpuSetup.RingVoltageOffsetPrefix;
    mCpuSetup.RingExtraTurboVoltageDefault     = mCpuSetup.RingExtraTurboVoltage;
    mCpuSetup.Avx2RatioOffsetDefault           = mCpuSetup.Avx2RatioOffset;
    mCpuSetup.RingVfPointOffsetModeDefault     = mCpuSetup.RingVfPointOffsetMode;
    mCpuSetup.RingVfPointCountDefault          = mCpuSetup.RingVfPointCount;

    for (Index = 0; Index < MAX_NUM_VR_INDEX; Index++) {
      mCpuSetup.IccMaxDefault1[Index]           = mCpuSetup.IccMax1[Index];
    }

    for (Index = 0; Index < CPU_OC_MAX_VF_POINTS; Index++) {
      mCpuSetup.CoreVfPointOffsetDefault[Index]       = mCpuSetup.CoreVfPointOffset[Index];
      mCpuSetup.CoreVfPointOffsetPrefixDefault[Index] = mCpuSetup.CoreVfPointOffsetPrefix[Index];
      mCpuSetup.RingVfPointOffsetDefault[Index]       = mCpuSetup.RingVfPointOffset[Index];
      mCpuSetup.RingVfPointOffsetPrefixDefault[Index] = mCpuSetup.RingVfPointOffsetPrefix[Index];
    }

    //
    // Ring Ratio default is stored in Ring Ratio MSR
    //
    MsrUncoreRatioLimit.Uint64 = AsmReadMsr64 (MSR_UNCORE_RATIO_LIMIT);
    mCpuSetup.MaxRingRatioLimitDefault        = (UINT8) MsrUncoreRatioLimit.Bits.MaxClrRatio;
    mCpuSetup.MinRingRatioLimitDefault        = (UINT8) MsrUncoreRatioLimit.Bits.MinClrRatio;
    mSaSetup.UncoreVoltageOffsetDefault       = mSaSetup.UncoreVoltageOffset;
    mSaSetup.UncoreVoltageOffsetPrefixDefault = mSaSetup.UncoreVoltageOffsetPrefix;
    mSaSetup.GtMaxOcRatioDefault              = mSaSetup.GtMaxOcRatio;
    mSaSetup.GtVoltageModeDefault             = mSaSetup.GtVoltageMode;
    mSaSetup.GtVoltageOffsetDefault           = mSaSetup.GtVoltageOffset;
    mSaSetup.GtVoltageOffsetPrefixDefault     = mSaSetup.GtVoltageOffsetPrefix;
    mSaSetup.GtVoltageOverrideDefault         = mSaSetup.GtVoltageOverride;
    mSaSetup.GtExtraTurboVoltageDefault       = mSaSetup.GtExtraTurboVoltage;
    mSaSetup.GtusMaxOcRatioDefault            = mSaSetup.GtusMaxOcRatio;
    mSaSetup.GtusVoltageModeDefault           = mSaSetup.GtusVoltageMode;
    mSaSetup.GtusVoltageOffsetDefault         = mSaSetup.GtusVoltageOffset;
    mSaSetup.GtusVoltageOffsetPrefixDefault   = mSaSetup.GtusVoltageOffsetPrefix;
    mSaSetup.GtusVoltageOverrideDefault       = mSaSetup.GtusVoltageOverride;
    mSaSetup.GtusExtraTurboVoltageDefault     = mSaSetup.GtusExtraTurboVoltage;

    mSaSetup.BclkFrequency = 10000;
    //
    // Update the setup data variables to save the default values
    //
    Status =  gRT->SetVariable (
                     L"CpuSetup",
                     &gCpuSetupVariableGuid,
                     gCpuSetupVariableAttributes,
                     sizeof (CPU_SETUP),
                     &mCpuSetup
                     );
    if (EFI_ERROR(Status)){
      DEBUG ((DEBUG_ERROR, "Set CpuSetup variable FAIL with gCpuSetupVariableGuid in InitOCDefaultValues() ! Status = %r\n", Status));
      ASSERT_EFI_ERROR (Status);	
    }
	
    Status =  gRT->SetVariable (
                     L"SaSetup",
                     &gSaSetupVariableGuid,
                     gSaSetupVariableAttributes,
                     sizeof (SA_SETUP),
                     &mSaSetup
                     );
    if (EFI_ERROR(Status)){
      DEBUG ((DEBUG_ERROR, "Set SaSetup variable FAIL with gSaSetupVariableGuid in InitOCDefaultValues() ! Status = %r\n", Status));
      ASSERT_EFI_ERROR (Status);	
    }
	
    Status =  gRT->SetVariable (
                     L"Setup",
                     &gSetupVariableGuid,
                     gSetupVariableAttributes,
                     sizeof (SETUP_DATA),
                     &mSetupData
                     );
    if (EFI_ERROR(Status)){
      DEBUG ((DEBUG_ERROR, "Set Setup variable FAIL with gSetupVariableGuid in InitOCDefaultValues() ! Status = %r\n", Status));
      ASSERT_EFI_ERROR (Status);	
    }		   
  }

  return EFI_SUCCESS;
}


/**
  ReStore the Factory Configured Default Values to Setup. This routine
  should be called if a particular setup change causes hang.

  @retval EFI_SUCCESS         - The function completed successfully.
**/
EFI_STATUS
RestoreDefaultHWValues (
  VOID
  )
{
  EFI_STATUS            Status;
  UINTN                 VariableSize;
  UINT8                 Index;

  mSetupData.IsOcDefaultsInitalized = 1;
  mSetupData.PlatformUnstable = 0;

  mSaSetup.BclkOverride = DISABLE_SUPPORT;
  mSaSetup.BclkFrequency = 10000; // @todo: Read current settings and store here.

  //Store the Factory Configured (default) Non-Turbo Mode Values.
  mCpuSetup.CpuRatio  = mCpuSetup.FlexRatioOverrideDefault;

  mCpuSetup.TurboMode = mCpuSetup.TurboModeDefault;
  mCpuSetup.EnableGv  = mCpuSetup.EnableGvDefault;

  //Store the Factory Configured (default) MaxEfficiency Ratio Values.
  mCpuSetup.MaxEfficiencyRatio = MaxEfficiencyRatio_factory ();
  mCpuSetup.MaxNonTurboRatio = MaxNonTurboRatio_Factoryvalue ();

  mSaSetup.MemoryVoltage  = mSaSetup.MemoryVoltageDefault;
  mSaSetup.DdrRefClk      = mSaSetup.DdrRefClkDefault;
  mSaSetup.DdrRatio       = mSaSetup.DdrRatioDefault;

  // Get the setup default of tCL, tRCD/tRP, tRAS, tWR, tRFC, tRRD, tWTR, tRTP & tFAW.
  mSaSetup.tCL      = mSaSetup.tCLDefault;
  mSaSetup.tCWL     = mSaSetup.tCWLDefault;
  mSaSetup.tFAW     = mSaSetup.tFAWDefault;
  mSaSetup.tRAS     = mSaSetup.tRASDefault;
  mSaSetup.tRCDtRP  = mSaSetup.tRCDtRPDefault;
  mSaSetup.tREFI    = mSaSetup.tREFIDefault;
  mSaSetup.tRFC     = mSaSetup.tRFCDefault;
  mSaSetup.tRRD     = mSaSetup.tRRDDefault;
  mSaSetup.tRTP     = mSaSetup.tRTPDefault;
  mSaSetup.tWR      = mSaSetup.tWRDefault;
  mSaSetup.tWTR     = mSaSetup.tWTRDefault;

  mSaSetup.NModeSupport = mSaSetup.NModeDefault;
  mSaSetup.SpdProfileSelected = 0;

  for (Index = 0; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
    mCpuSetup.RatioLimitRatio[Index] = mCpuSetup.RatioLimitRatioDefault[Index];
  }

  mCpuSetup.PowerLimit2Power = mCpuSetup.PowerLimit2Default;
  mCpuSetup.PowerLimit1      = mCpuSetup.PowerLimit1Default;
  mCpuSetup.LongDurationPwrLimitOverride = 0;

  mCpuSetup.OverclockingLock = mCpuSetup.OverclockingLockDefault;

  //
  // Restore default FIVR settings
  //
  mCpuSetup.CoreMaxOcRatio            = mCpuSetup.CoreMaxOcRatioDefault;
  mCpuSetup.CoreVoltageMode           = mCpuSetup.CoreVoltageModeDefault;
  mCpuSetup.CoreVoltageOverride       = mCpuSetup.CoreVoltageOverrideDefault;
  mCpuSetup.CoreVfPointOffsetMode     = mCpuSetup.CoreVfPointOffsetModeDefault;
  mCpuSetup.CoreVfPointCount          = mCpuSetup.CoreVfPointCountDefault;
  mCpuSetup.CoreVoltageOffset         = mCpuSetup.CoreVoltageOffsetDefault;
  mCpuSetup.CoreVoltageOffsetPrefix   = mCpuSetup.CoreVoltageOffsetPrefixDefault;
  mCpuSetup.CoreExtraTurboVoltage     = mCpuSetup.CoreExtraTurboVoltageDefault;
  mCpuSetup.MaxRingRatioLimit         = mCpuSetup.MaxRingRatioLimitDefault;
  mCpuSetup.MinRingRatioLimit         = mCpuSetup.MinRingRatioLimitDefault;
  mSaSetup.UncoreVoltageOffset        = mSaSetup.UncoreVoltageOffsetDefault;
  mSaSetup.UncoreVoltageOffsetPrefix  = mSaSetup.UncoreVoltageOffsetPrefixDefault;
  mSaSetup.GtMaxOcRatio               = mSaSetup.GtMaxOcRatioDefault;
  mSaSetup.GtVoltageMode              = mSaSetup.GtVoltageModeDefault;
  mSaSetup.GtVoltageOffset            = mSaSetup.GtVoltageOffsetDefault;
  mSaSetup.GtVoltageOffsetPrefix      = mSaSetup.GtVoltageOffsetPrefixDefault;
  mSaSetup.GtVoltageOverride          = mSaSetup.GtVoltageOverrideDefault;
  mSaSetup.GtExtraTurboVoltage        = mSaSetup.GtExtraTurboVoltageDefault;
  mSaSetup.GtusMaxOcRatio             = mSaSetup.GtusMaxOcRatioDefault;
  mSaSetup.GtusVoltageMode            = mSaSetup.GtusVoltageModeDefault;
  mSaSetup.GtusVoltageOffset          = mSaSetup.GtusVoltageOffsetDefault;
  mSaSetup.GtusVoltageOffsetPrefix    = mSaSetup.GtusVoltageOffsetPrefixDefault;
  mSaSetup.GtusVoltageOverride        = mSaSetup.GtusVoltageOverrideDefault;
  mSaSetup.GtusExtraTurboVoltage      = mSaSetup.GtusExtraTurboVoltageDefault;
  mCpuSetup.Avx2RatioOffset           = mCpuSetup.Avx2RatioOffsetDefault;
  mCpuSetup.RingVfPointOffsetMode     = mCpuSetup.RingVfPointOffsetModeDefault;
  mCpuSetup.RingVfPointCount          = mCpuSetup.RingVfPointCountDefault;

  for (Index = 0; Index < MAX_NUM_VR_INDEX; Index++) {
    mCpuSetup.IccMax1[Index]           = mCpuSetup.IccMaxDefault1[Index];
  }

  for (Index = 0; Index < CPU_OC_MAX_VF_POINTS; Index++) {
    mCpuSetup.CoreVfPointOffset[Index]       = mCpuSetup.CoreVfPointOffsetDefault[Index];
    mCpuSetup.CoreVfPointOffsetPrefix[Index] = mCpuSetup.CoreVfPointOffsetPrefixDefault[Index];
    mCpuSetup.RingVfPointOffset[Index]       = mCpuSetup.RingVfPointOffsetDefault[Index];
    mCpuSetup.RingVfPointOffsetPrefix[Index] = mCpuSetup.RingVfPointOffsetPrefixDefault[Index];
  }

  VariableSize = sizeof (SA_SETUP);
  Status = gRT->SetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  gSaSetupVariableAttributes,
                  VariableSize,
                  &mSaSetup
                  );
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "Set SaSetup variable FAIL with gSaSetupVariableGuid in RestoreDefaultHWValues() ! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }	

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->SetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  gCpuSetupVariableAttributes,
                  VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "Set CpuSetup variable FAIL with gCpuSetupVariableGuid in RestoreDefaultHWValues() ! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }	

  Status = gRT->SetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  gSetupVariableAttributes,
                  sizeof (SETUP_DATA),
                  &mSetupData
                  );
  if (EFI_ERROR(Status)){
    DEBUG ((DEBUG_ERROR, "Set Setup variable FAIL with gSetupVariableGuid in RestoreDefaultHWValues() ! Status = %r\n", Status));
    ASSERT_EFI_ERROR (Status);	
  }
	
  return EFI_SUCCESS;
}
