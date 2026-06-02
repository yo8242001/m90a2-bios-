/** @file
  CPU Setup Routines

@copyright
  INTEL CONFIDENTIAL
  Copyright 2009 - 2020 Intel Corporation.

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

#include <PlatformNvRamHookLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/RngLib.h>
#include <Library/CpuMailboxLib.h>
#include <Protocol/DxeSmmReadyToLock.h>
#include <Library/UefiLib.h>
#include <Library/BaseMemoryLib.h>
#include <Guid/MdeModuleHii.h>
#include <Library/BaseLib.h>
#include "Base.h"
#include <SetupPrivate.h>
#include "Platform.h"
#include "PlatformBoardId.h"
#include <Register/Cpuid.h>
#include <Register/Msr.h>
#include <CpuAccess.h>
#include <Protocol/CpuInfo.h>
#include <Library/PciSegmentLib.h>
#include <Library/BootGuardLib.h>
#include <Library/MeFwStsLib.h>
#include <Register/PchRegs.h>
#include <Library/SpiAccessLib.h>
#include <Protocol/MpService.h>
#include <Library/VoltageRegulatorCommands.h>
#include <CpuDataHob.h>
#include <CmosMap.h>
#include <Library/CmosAccessLib.h>

#if FixedPcdGetBool(PcdITbtEnable) == 1
#include <TcssDataHob.h>
#endif
#include <Library/VoltageRegulatorCommands.h>
#include <CpuDataHob.h>
#include <Register/SaRegsHostBridge.h>
#include <Register/CommonMsr.h>
#include <Register/ArchMsr.h>
// AMI_OVERRIDE_START >>> For AMI setup style
#include "AmiSetupPrivate.h"
// AMI_OVERRIDE_END <<< For AMI setup style

#define OC_LIB_CMD_GET_FAVORED_CORE         0x1C

// AMI_OVERRIDE_START >>> FIT record type 0xA for AMI FIT module.
#if defined(FIT_TYPE_A_CMOS_OFFSET) && (FIT_TYPE_A_CMOS_OFFSET != 0)
#undef FIT_REC_TXT_POLICY_TYPE_A
#define FIT_REC_TXT_POLICY_TYPE_A   FIT_TYPE_A_CMOS_OFFSET
#endif
// AMI_OVERRIDE_END <<< FIT record type 0xA for AMI FIT module.

static EFI_HII_HANDLE     gHiiHandle;

static UINT8              mCoreRatioFinal[TURBO_RATIO_LIMIT_ARRAY_SIZE] = {0};
static UINT8              mTurboRatioLimitNumCoreFinal[TURBO_RATIO_LIMIT_ARRAY_SIZE] = {0};

EFI_MP_SERVICES_PROTOCOL  *mMpService;
BOOLEAN                   mIsHyperThreadEnabled = FALSE;

STATIC SETUP_CPU_FEATURES mSetupCpuFeatures;
// AMI_OVERRIDE_START >>> For AMI setup style
static CPU_SETUP                mCpuSetup;
static SETUP_VOLATILE_DATA      mSetupVolatileData;
// AMI_OVERRIDE_END <<< For AMI setup style

typedef struct _MAILBOX_READ {
  UINT32                   *MailboxDataPtr;
  UINT32                   *MailboxStatus;
} MAILBOX_READ;

GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID FuseFreqString [] = {
  STRING_TOKEN (STR_P0_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P1_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P2_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P3_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P4_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P5_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P6_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P7_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P8_FUSED_MAX_CORE_RATIO_VALUE),
  STRING_TOKEN (STR_P9_FUSED_MAX_CORE_RATIO_VALUE)
};
// AMI_OVERRIDE_START >>> not use.
#if 0
extern UINT8 AdvancedBin[];

/**
   This function updates Bit 4 of CMOS index 0x2A based on TXT setup option.
   CMOS Reg: 0x70, Data : 0x71

   If TXT is Enabled Bit-4 will be 1, else Bit-4 will be 0.

   @param[in]  This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
   @param[in]  Action           Specifies the type of action taken by the browser.
   @param[in]  KeyValue         A unique value which is sent to the original exporting driver so
                                that it can identify the type of data to expect.
   @param[in]  Type             The type of value for the question.
   @param[in]  Value            A pointer to the data being sent to the original exporting driver.
   @param[out] ActionRequest    On return, points to the action requested by the callback function.

   @retval EFI_SUCCESS          The callback successfully handled the action.
   @retval EFI_NOT_FOUND        The CpuSetup variable was not accessible.
   @retval EFI_OUT_OF_RESOURCES Allocation failure for Setup data.
   @retval EFI_UNSUPPORTED      The specified action is not supported by the callback.
**/
EFI_STATUS
EFIAPI
TxtPolicyCallBackFunction (
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
  );
#endif
// AMI_OVERRIDE_END <<< not use.

GLOBAL_REMOVE_IF_UNREFERENCED CPU_DATA_HOB                *mCpuDataHob;


/**
   This function updates Bit 4 of CMOS index 0x2A based on TXT setup option.
   CMOS Reg: 0x70, Data : 0x71

   If TXT is Enabled Bit-4 will be 1, else Bit-4 will be 0.

   @param[in]  This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
   @param[in]  Action           Specifies the type of action taken by the browser.
   @param[in]  KeyValue         A unique value which is sent to the original exporting driver so
                                that it can identify the type of data to expect.
   @param[in]  Type             The type of value for the question.
   @param[in]  Value            A pointer to the data being sent to the original exporting driver.
   @param[out] ActionRequest    On return, points to the action requested by the callback function.

   @retval EFI_SUCCESS          The callback successfully handled the action.
   @retval EFI_NOT_FOUND        The CpuSetup variable was not accessible.
   @retval EFI_OUT_OF_RESOURCES Allocation failure for Setup data.
   @retval EFI_UNSUPPORTED      The specified action is not supported by the callback.
**/
EFI_STATUS
EFIAPI
TxtPolicyCallBackFunction (
// AMI_OVERRIDE_START >>> For AMI setup style
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  AMI_HII_CALLBACK_PARAMETERS             *CallbackValues
#endif
// AMI_OVERRIDE_END <<< For AMI setup style
  )
{
  EFI_STATUS              Status;
  CPU_SETUP               *CpuSetup;
  UINTN                   VarSize;
  UINT8                   TxtStatus;
  UINT8                   NewTxtStatus;
  EFI_STRING              RequestString;
// AMI_OVERRIDE_START >>> For AMI setup style
  EFI_BROWSER_ACTION      Action;
  EFI_QUESTION_ID         KeyValue;
  EFI_IFR_TYPE_VALUE      *Value;  
    
  Action = CallbackValues->Action;
  KeyValue = CallbackValues->QuestionId;
  Value = CallbackValues->Value;  
// AMI_OVERRIDE_END <<< For AMI setup style
    
  Status = EFI_SUCCESS;
  RequestString = NULL;

  //
  // Only process KEY_TXT_POLICY_FIT callback
  //
  if ((KeyValue != KEY_TXT_POLICY_FIT )&&( KeyValue != INTEL_TXT_KEY)) { //EIP578283[Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER**
    return EFI_UNSUPPORTED;
  }

  switch (Action) {
  case EFI_BROWSER_ACTION_DEFAULT_STANDARD:
    //
    // Set Txt knob value to the default value (Disabled)
    //
    Value->u8 = 0;
    break;

  case EFI_BROWSER_ACTION_CHANGED:
  case EFI_BROWSER_ACTION_CHANGING:
    break;

  default:
    return EFI_UNSUPPORTED;
    break;
  }

  VarSize   = sizeof (CPU_SETUP);
  CpuSetup  = AllocatePool (VarSize);
  ASSERT (CpuSetup != NULL);

  if (CpuSetup == NULL) {
    DEBUG ((DEBUG_ERROR, "TxtPolicyCallBackFunction: Out of resources allocating CpuSetup!\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  //
  // GetBrowserData by VarStore Name (Setup)
  //
  if (!HiiGetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) CpuSetup)) {
    FreePool (CpuSetup);
    DEBUG ((DEBUG_ERROR, "TxtPolicyCallBackFunction: CpuSetup not found!\n"));
    return EFI_NOT_FOUND;
  }

  //
  // Read current TXT status from CMOS
  //
  NewTxtStatus = TxtStatus = CmosRead8 (FIT_REC_TXT_POLICY_TYPE_A);

  //
  // Handle restoring TXT to default state (DISABLED)
  //
  if (Action == EFI_BROWSER_ACTION_DEFAULT_STANDARD) {
    CpuSetup->Txt = FALSE;
  }

  if (CpuSetup->Txt == FALSE) {
    DEBUG ((DEBUG_INFO, "TxtPolicyCallBackFunction: Setting TXT to disabled.\n"));
    CpuSetup->DebugInterfaceEnable = 2; //EIP599243	[USI][Lenovo-AIO][M90a2] L3 (System guard) test fail.++               
    NewTxtStatus &= ~BIT4;
  } else {
    DEBUG ((DEBUG_INFO, "TxtPolicyCallBackFunction: Setting TXT to enabled.\n"));
    CpuSetup->DebugInterfaceEnable = 0; //EIP599243	[USI][Lenovo-AIO][M90a2] L3 (System guard) test fail.++
    NewTxtStatus |=  BIT4;
  }

  //
  // Sync CMOS with new Txt Status
  //
  if (NewTxtStatus != TxtStatus) {
    CmosWrite8 (FIT_REC_TXT_POLICY_TYPE_A, NewTxtStatus);
  }

  //
  // Update menu string with new value
  //
  RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, Txt), sizeof (CpuSetup->Txt));

  if (RequestString != NULL) {
    if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) CpuSetup, RequestString)) {
      DEBUG ((DEBUG_ERROR, "TxtPolicyCallBackFunction: Setting Hii string ERROR!\n"));
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (RequestString);
  }
//EIP599243	[USI][Lenovo-AIO][M90a2] L3 (System guard) test fail.>>++
  RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, DebugInterfaceEnable), sizeof (CpuSetup->DebugInterfaceEnable));

  if (RequestString != NULL) {
    if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) CpuSetup, RequestString)) {
      DEBUG ((DEBUG_ERROR, "TxtPolicyCallBackFunction: Setting Hii string ERROR!\n"));
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (RequestString);
  }
//EIP599243	[USI][Lenovo-AIO][M90a2] L3 (System guard) test fail.<<++
  FreePool (CpuSetup);
  return Status;
}

/**
  Update the min, max, and default values for CpuRatio.

  @param[in] CpuRatioDefault      The CPU MNTR default.

  @retval EFI_SUCCESS             Values updated successfully.
  @retval EFI_NOT_FOUND           Failed to update it.
**/
EFI_STATUS
InitCpuMntrDefaultVfr (
  UINT8      CpuRatioDefault
  );

/**
  This function to be used with StartUpAllAps for retrieving
  the Max Core Frequency of all Cores.

  @param[in] VOID *Buffer
**/
VOID
MailboxReadFavoredCore (
  IN OUT VOID *Buffer
  )
{
  EFI_STATUS   Status;
  MAILBOX_READ *MailboxReadParameters;
  UINTN        CoreNumber;
  UINTN        ApNumber;
  UINT32       FuseCoreMax;
  UINT32       MailboxStatus;

  MailboxReadParameters = (MAILBOX_READ *) Buffer;

  if (IsSecondaryThread ()) {
    return;
  }
  CoreNumber = 0;
  ApNumber = 0;
  Status = mMpService->WhoAmI (mMpService, &ApNumber);
  ASSERT_EFI_ERROR (Status);

  CoreNumber = ApNumber;
  if ((ApNumber != 0) && (mIsHyperThreadEnabled == TRUE)) {
    CoreNumber = (ApNumber / 2);
  }

  MailboxRead (MAILBOX_TYPE_OC, MAILBOX_READ_PER_CORE_RATIO_LIMITS_CMD, &FuseCoreMax, &MailboxStatus);
  MailboxReadParameters->MailboxDataPtr[CoreNumber] = FuseCoreMax;
  MailboxReadParameters->MailboxStatus[CoreNumber] = MailboxStatus;
}

/**
  Initialize Turbo Core Ratio defaults.

  @param[in] EFI_EVENT    Event
  @param[in] VOID         *Context
**/
VOID
InitTurboRatioDefault (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
  EFI_STATUS                                        Status;
  UINT8                                             Index;
  MSR_TURBO_RATIO_LIMIT_REGISTER                    MsrTurboRatioLimitRatio;
  MSR_TURBO_RATIO_LIMIT_CORES_REGISTER              MsrTurboRatioLimitNumCore;
  UINTN                                             VariableSize;
  UINT32                                            Attributes;
  UINT8                                             MaxBusRatio;
  UINT8                                             MinBusRatio;

  MaxBusRatio = 0;
  MinBusRatio = 0;

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &Attributes,
                  &VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);

  if (mCpuSetup.IsTurboRatioDefaultsInitialized == 0) {
    ///
    /// Get Maximum Non-Turbo bus ratio (HFM) from Platform Info MSR Bits[15:8]
    ///
    GetBusRatio (&MaxBusRatio, &MinBusRatio);
    mCpuSetup.IsTurboRatioDefaultsInitialized = 1;
    mCpuSetup.FlexRatioOverrideDefault = MaxBusRatio;

    MsrTurboRatioLimitRatio.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT);
    mCpuSetup.RatioLimitRatioDefault[0] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo1Core;
    mCpuSetup.RatioLimitRatioDefault[1] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo2Core;
    mCpuSetup.RatioLimitRatioDefault[2] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo3Core;
    mCpuSetup.RatioLimitRatioDefault[3] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo4Core;
    mCpuSetup.RatioLimitRatioDefault[4] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo5Core;
    mCpuSetup.RatioLimitRatioDefault[5] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo6Core;
    mCpuSetup.RatioLimitRatioDefault[6] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo7Core;
    mCpuSetup.RatioLimitRatioDefault[7] = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo8Core;
    for (Index = 0; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
      mCpuSetup.RatioLimitRatio[Index] = mCpuSetup.RatioLimitRatioDefault[Index];
    }

    if (mSetupCpuFeatures.TurboRatioLimitNumCoreAvailable == 1) {
      MsrTurboRatioLimitNumCore.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT_CORES);
      mCpuSetup.RatioLimitNumCoreDefault[0] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore0;
      mCpuSetup.RatioLimitNumCoreDefault[1] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore1;
      mCpuSetup.RatioLimitNumCoreDefault[2] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore2;
      mCpuSetup.RatioLimitNumCoreDefault[3] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore3;
      mCpuSetup.RatioLimitNumCoreDefault[4] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore4;
      mCpuSetup.RatioLimitNumCoreDefault[5] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore5;
      mCpuSetup.RatioLimitNumCoreDefault[6] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore6;
      mCpuSetup.RatioLimitNumCoreDefault[7] = (UINT8) MsrTurboRatioLimitNumCore.Bits.Numcore7;
      for (Index = 0; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
        mCpuSetup.RatioLimitNumCore[Index] = mCpuSetup.RatioLimitNumCoreDefault[Index];
      }
    }

    Status = gRT->SetVariable (
                    L"CpuSetup",
                    &gCpuSetupVariableGuid,
                    Attributes,
                    VariableSize,
                    &mCpuSetup
                    );
    ASSERT_EFI_ERROR (Status);
  }
}

/**
  Initialize AcheckRequest defaults. Always reset to Disable
**/
VOID
InitTxtAcheckDefault (
  VOID
  )
{
  EFI_STATUS            Status;
  UINT32                VariableAttr;
  UINTN                 VariableSize;

  VariableAttr = 0;
  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &VariableAttr,
                  &VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR (Status)) {
    VariableAttr = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
  }
  ASSERT_EFI_ERROR (Status);

  mCpuSetup.AcheckRequest = 0;

  Status = gRT->SetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  VariableAttr,
                  VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);
}

/**
  Initialize Debug CPU Disabled (DCD) Bit information
**/
VOID
InitDCDInfo (
  VOID
  )
{
  EFI_STATUS            Status;
  UINT32                VariableAttr;
  UINTN                 VariableSize;

  VariableAttr = 0;
  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &VariableAttr,
                  &VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR (Status)) {
    VariableAttr = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
  }
  ASSERT_EFI_ERROR (Status);

  if (IsCpuDebugDisabled ()) {
    mCpuSetup.DebugCpuDisabled = 1;
  } else {
    mCpuSetup.DebugCpuDisabled = 0;
  }

  Status = gRT->SetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  VariableAttr,
                  VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);
}

#if FixedPcdGetBool(PcdITbtEnable) == 1
/**
  Limit CPU Package Cx limit to C2 if TCSS IOM is not ready.
**/
VOID
OverrideCpuCxLimitForTcssIom (
  VOID
  )
{
  EFI_STATUS    Status;
  UINT32        VariableAttr;
  UINTN         VariableSize;
  TCSS_DATA_HOB *TcssHob;

  TcssHob = NULL;
  VariableAttr = 0;
  ///
  /// Locate HOB for TCSS Data
  ///
  TcssHob = (TCSS_DATA_HOB *) GetFirstGuidHob (&gTcssHobGuid);
  if (TcssHob == NULL) {
    DEBUG ((DEBUG_ERROR, "SA TSCC Data HOB not found\n"));
    return;
  }

  ///
  /// Check IOM ready state
  /// - Limit Package C state to PC2 when IOM is not ready
  /// - Keep user setting when IOM is ready, and return
  ///
  if (TcssHob->TcssData.IOMReady == 1) {
    return;
  }
  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &VariableAttr,
                  &VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR (Status)) {
    VariableAttr = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
  }
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "CpuSetup warming: Limit Package C state to PC2 when IOM is not ready\n"));
  mCpuSetup.PkgCStateLimit = 1; //Limit Package C state to PC2

  Status = gRT->SetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  VariableAttr,
                  VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);
}
#endif // FixedPcdGetBool(PcdITbtEnable) == 1

///
///

GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mAcLoadlineInfoStr[] = {
  STRING_TOKEN(STR_VR_AC_LOADLINE_INFO_VALUE0),
  STRING_TOKEN(STR_VR_AC_LOADLINE_INFO_VALUE1),
  STRING_TOKEN(STR_VR_AC_LOADLINE_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mDcLoadlineInfoStr[] = {
  STRING_TOKEN(STR_VR_DC_LOADLINE_INFO_VALUE0),
  STRING_TOKEN(STR_VR_DC_LOADLINE_INFO_VALUE1),
  STRING_TOKEN(STR_VR_DC_LOADLINE_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mPsi1ThresholdInfoStr[] = {
  STRING_TOKEN(STR_VR_PSI1_THRESHOLD_INFO_VALUE0),
  STRING_TOKEN(STR_VR_PSI1_THRESHOLD_INFO_VALUE1),
  STRING_TOKEN(STR_VR_PSI1_THRESHOLD_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mPsi2ThresholdInfoStr[] = {
  STRING_TOKEN(STR_VR_PSI2_THRESHOLD_INFO_VALUE0),
  STRING_TOKEN(STR_VR_PSI2_THRESHOLD_INFO_VALUE1),
  STRING_TOKEN(STR_VR_PSI2_THRESHOLD_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mPsi3ThresholdInfoStr[] = {
  STRING_TOKEN(STR_VR_PSI3_THRESHOLD_INFO_VALUE0),
  STRING_TOKEN(STR_VR_PSI3_THRESHOLD_INFO_VALUE1),
  STRING_TOKEN(STR_VR_PSI3_THRESHOLD_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mImonOffsetInfoStr[] = {
  STRING_TOKEN(STR_VR_IMON_OFFSET_INFO_VALUE0),
  STRING_TOKEN(STR_VR_IMON_OFFSET_INFO_VALUE1),
  STRING_TOKEN(STR_VR_IMON_OFFSET_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mImonSlopeInfoStr[] = {
  STRING_TOKEN(STR_VR_IMON_SLOPE_INFO_VALUE0),
  STRING_TOKEN(STR_VR_IMON_SLOPE_INFO_VALUE1),
  STRING_TOKEN(STR_VR_IMON_SLOPE_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mIccMaxInfoStr[] = {
  STRING_TOKEN(STR_VR_ICCMAX_INFO_VALUE0),
  STRING_TOKEN(STR_VR_ICCMAX_INFO_VALUE1),
  STRING_TOKEN(STR_VR_ICCMAX_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mVrVoltageLimitInfoStr[] = {
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE0),
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE1),
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mTdcCurrentLimitInfoStr[] = {
  STRING_TOKEN(STR_VR_TDC_CURRENT_LIMIT_INFO_VALUE0),
  STRING_TOKEN(STR_VR_TDC_CURRENT_LIMIT_INFO_VALUE1),
  STRING_TOKEN(STR_VR_TDC_CURRENT_LIMIT_INFO_VALUE2)
};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_STRING_ID mVoltageLimitInfoStr[] = {
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE0),
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE1),
  STRING_TOKEN(STR_VR_VOLTAGE_LIMIT_INFO_VALUE2)
};

/**
  Display the CPU VR menu programmed defaults.
**/
VOID
InitCpuVrConfig (
  VOID
  )
{
  EFI_STATUS                  Status;
  UINT32                      MailboxData;
  UINT32                      MailboxCmd;
  UINT32                      MailboxStatus;
  UINT32                      MailboxType;
  UINT64                      TempAcLoadline;
  UINT64                      TempDcLoadline;
  UINT64                      ConvertedImonOffset;
  UINT64                      ConvertedImonSlope;
  UINT8                       TempVrAddress;
  BOOLEAN                     SvidEnabled;
  UINTN                       VrIndex;
  UINTN                       VariableSize;
  UINT32                      Attributes;

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &Attributes,
                  &VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "InitCpuVrConfig ()\n"));

  if (mCpuDataHob == NULL) {
    return;
  }
  ///
  /// CPU VR MSR mailbox
  ///
  MailboxType = MAILBOX_TYPE_VR_MSR;

  for (VrIndex = mCpuDataHob->MinVrIndex; VrIndex < mCpuDataHob->MaxVrIndex; VrIndex++) {
    //
    // If VrIndex is over the count of InfoStr array, end the loop to avoid overflow.
    //
    if (VrIndex >= (sizeof (mIccMaxInfoStr) / sizeof (mIccMaxInfoStr[0]))) {
      ASSERT (FALSE);
      break;
    }

    TempVrAddress = mCpuDataHob->VrAddress[VrIndex];
    if (VrIndex == 0) {
      SvidEnabled = ((mCpuDataHob->SvidEnabled & BIT0) != 0);
    } else if (VrIndex == 1) {
      SvidEnabled = ((mCpuDataHob->SvidEnabled & BIT1) != 0);
    } else if (VrIndex == 2) {
      SvidEnabled = ((mCpuDataHob->SvidEnabled & BIT2) != 0);
    } else {
      SvidEnabled = FALSE;
    }

    if ((mCpuSetup.VrConfigEnable1[VrIndex]) == 1 && (SvidEnabled == TRUE)) {
      ///
      /// AC / DC Loadline
      ///
      MailboxCmd = READ_ACDC_LOADLINE_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "  VR: Error Reading AC/DC Loadline. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      TempAcLoadline = (MailboxData & AC_LOADLINE_MASK);
      TempDcLoadline = RShiftU64 ((MailboxData & DC_LOADLINE_MASK), DC_LOADLINE_OFFSET);
      ///
      ///  Loadline is 1/100 mOhm units. Mailbox interface requires Loadline in U-4.20 Ohms format.
      ///  After multiplying by 2^20, we must divide the result by 100,000 to convert to Ohms.
      ///  Adding half of divisor to dividend to account for rounding errors in fixed point arithmetic.

      TempAcLoadline = MultU64x32 (TempAcLoadline, 100000);
      TempAcLoadline = (UINT16) ((TempAcLoadline + (1 << 19)) >> 20);
      TempDcLoadline = MultU64x32 (TempDcLoadline, 100000);
      TempDcLoadline = (UINT16) ((TempDcLoadline + (1 << 19)) >> 20);
      InitString (
        gHiiHandle,
        mAcLoadlineInfoStr[VrIndex],
        L"%d",
        TempAcLoadline
        );
      InitString (
        gHiiHandle,
        mDcLoadlineInfoStr[VrIndex],
        L"%d",
        TempDcLoadline
        );

      ///
      /// PS Cutoff Current
      ///
      MailboxCmd = READ_PSI_CUTOFF_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Reading PS Cutoff Current. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      InitString (
        gHiiHandle,
        mPsi1ThresholdInfoStr[VrIndex],
        L"%d",
        (UINT16) (MailboxData & PSI_THRESHOLD_MASK)
        );
      InitString (
        gHiiHandle,
        mPsi2ThresholdInfoStr[VrIndex],
        L"%d",
        (UINT16) ((MailboxData & PSI2_THRESHOLD_OFFSET_MASK) >> PSI2_THRESHOLD_OFFSET)
        );
      InitString (
        gHiiHandle,
        mPsi3ThresholdInfoStr[VrIndex],
        L"%d",
        (UINT16) ((MailboxData & PSI3_THRESHOLD_OFFSET_MASK) >> PSI3_THRESHOLD_OFFSET)
        );

      ///
      /// IMON Config
      /// -Policy Imon offset is defined in 1/1000 increments
      /// -Policy Imon slope is defined in 1/100 increments
      /// -Mailbox ImonOffset = (PlatPolicyImonOffset * 2^8)/1000
      /// -Mailbox ImonSlope = (PlatPolicyImonSlope * 2^15)/100
      /// -Adding half of divisor to dividend to account for rounding errors in fixed point arithmetic.
      ///
      MailboxCmd = READ_IMON_CONFIG_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Reading IMON Config. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      if (MailboxData & BIT15) {
        ///
        /// Offset is negative, convert from 2's complement to absolute value for display
        ///
        ConvertedImonOffset = (UINT16) (~((MailboxData & VR_IMON_OFFSET_MASK) - 1));
        ConvertedImonOffset = (UINT16) (((ConvertedImonOffset * 1000) + 500) / (1 << 8));
      } else {
        ConvertedImonOffset = (UINT16) ((((MailboxData & VR_IMON_OFFSET_MASK) * 1000) + 500) / (1 << 8));
      }
      ConvertedImonSlope = (UINT16) (((((MailboxData & VR_IMON_SLOPE_MASK) >> VR_IMON_SLOPE_OFFSET) * 100) + 50) / (1 << 15));
      InitString (
        gHiiHandle,
        mImonOffsetInfoStr[VrIndex],
        L"%d",
        ConvertedImonOffset
        );
      InitString (
        gHiiHandle,
        mImonSlopeInfoStr[VrIndex],
        L"%d",
        ConvertedImonSlope
        );

      ///
      /// Icc Max
      ///
      MailboxCmd = READ_VR_ICC_MAX_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Reading ICC Max. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      InitString (
        gHiiHandle,
        mIccMaxInfoStr[VrIndex],
        L"%d",
        (UINT16) (MailboxData & 0xFFFF)
        );

      ///
      /// VR TDC Settings
      /// -Mailbox TDC Current Limit defined as U15.12.3, Range 0-4095A
      ///    -Policy defined in 1/8 A increments
      ///
      MailboxCmd = READ_VR_TDC_CONFIG_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_TDC_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Reading VR TDC Config. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      InitString (
        gHiiHandle,
        mTdcCurrentLimitInfoStr[VrIndex],
        L"%d",
        (UINT16) ((MailboxData & VR_TDC_CURRENT_LIMIT_MASK))
        );
      DEBUG ((DEBUG_INFO, "VR: TDC[%x] = %d\n", VrIndex, (UINT16) ((MailboxData & VR_TDC_CURRENT_LIMIT_MASK))));
      ///
      /// VR Voltage Limit
      /// -Mailbox Voltage Limit defined as U16.3.13, Range 0-7.999V
      /// -Policy defined in mV, Range 0-7999mV
      /// -Adding half of divisor to dividend to account for rounding errors in fixed point arithmetic.
      ///
      MailboxCmd = READ_VR_VOLTAGE_LIMIT_CMD | ((TempVrAddress & VR_ADDRESS_MASK) << VR_ADDRESS_OFFSET);
      MailboxData = 0;
      Status = MailboxRead (MailboxType, MailboxCmd, &MailboxData, &MailboxStatus);
      if (MailboxStatus != PCODE_MAILBOX_CC_SUCCESS) {
        DEBUG ((DEBUG_ERROR, "VR: Error Reading VR Voltage Config. EFI_STATUS = %r, Mailbox Status = %X\n", Status, MailboxStatus));
      }
      InitString (
        gHiiHandle,
        mVoltageLimitInfoStr[VrIndex],
        L"%d",
        (UINT16) ((((MailboxData & VR_VOLTAGE_LIMIT_MASK) * 1000) + 500) / (1 << 13))
        );
      DEBUG ((DEBUG_INFO, "VR: Voltage Limit[%x] = %d\n", VrIndex, (UINT16)((((MailboxData & VR_VOLTAGE_LIMIT_MASK) * 1000) + 500) / (1 << 13))));
    }
  }
}

/**
  Initialize Turbo Ratio strings.

**/
VOID
InitTurboRatioInfo (
  VOID
  )
{
  UINT8                                             TurboRatioLimitRatio;
  MSR_TURBO_RATIO_LIMIT_REGISTER                    MsrTurboRatioLimitRatio;
  MSR_TURBO_RATIO_LIMIT_CORES_REGISTER              MsrTurboRatioLimitNumCore;

  //
  // Turbo Ratio Limit Ratio
  //
  MsrTurboRatioLimitRatio.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT);
  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo1Core;
  if (mCoreRatioFinal[0] == 0) {
    mCoreRatioFinal[0] = TurboRatioLimitRatio;
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO0_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo2Core;
  if (mCoreRatioFinal[1] == 0) {
    mCoreRatioFinal[1] = TurboRatioLimitRatio;
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO1_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo3Core;
  if (mCoreRatioFinal[2] == 0) {
    mCoreRatioFinal[2] = TurboRatioLimitRatio;
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO2_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo4Core;
  if (mCoreRatioFinal[3] == 0) {
    mCoreRatioFinal[3] = TurboRatioLimitRatio;
  }
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO3_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo5Core;
  if (mCoreRatioFinal[4] == 0) {
    mCoreRatioFinal[4] = TurboRatioLimitRatio;
  }
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO4_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo6Core;
  if (mCoreRatioFinal[5] == 0) {
    mCoreRatioFinal[5] = TurboRatioLimitRatio;
  }
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO5_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo7Core;
  if (mCoreRatioFinal[6] == 0) {
    mCoreRatioFinal[6] = TurboRatioLimitRatio;
  }
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO6_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  TurboRatioLimitRatio = (UINT8) MsrTurboRatioLimitRatio.Bits.MaxTurbo8Core;
  if (mCoreRatioFinal[7] == 0) {
    mCoreRatioFinal[7] = TurboRatioLimitRatio;
  }
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TURBO_RATIO_LIMIT_RATIO7_VALUE),
    L"%d",
    TurboRatioLimitRatio
    );

  //
  // Turbo Ratio Limit Num Core
  //

  if (mSetupCpuFeatures.TurboRatioLimitNumCoreAvailable == 1) {
    MsrTurboRatioLimitNumCore.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT_CORES);

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE0_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore0
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE1_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore1
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE2_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore2
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE3_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore3
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE4_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore4
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE5_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore5
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE6_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore6
      );

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_TURBO_RATIO_LIMIT_NUMCORE7_VALUE),
      L"%d",
      MsrTurboRatioLimitNumCore.Bits.Numcore7
      );
  }
}
/**
  Initialize CPU strings and VR topology.

  @param[in] EFI_EVENT    Event
  @param[in] VOID         *Context
**/
VOID
InitCPUInfo (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
  EFI_STATUS                           Status;
  UINTN                                VariableSize;
  UINT8                                Index;
  CHAR8                                String[15];
  MSR_BIOS_SIGN_ID_REGISTER            MsrSignId;
  UINT16                               PowerLimitInteger;
  UINT16                               PowerLimitFraction;
  UINT16                               PowerLimitInteger2;
  UINT16                               PowerLimitFraction2;
  UINT8                                PowerUnit;
  CPUID_VERSION_INFO_ECX               Ecx;
  UINT8                                CtdpLevels;
  UINT8                                CtdpRatio;
  UINT16                               CtdpTdp;
  UINT32                               CtdpAddress;
  CPU_INFO_PROTOCOL                    *DxeCpuInfo;
  UINT32                               CpuSetupVolVarAttr;
  CPU_SETUP_VOLATILE_DATA              CpuSetupVolData;
  UINTN                                MchBar;
  UINT64                               MmioValue64;
  UINT32                               RegEcx;
  UINT32                               RfiNominalValue;
  UINT32                               RfiTotalFreqInKhz;
  UINT16                               RfiFreqMhz;
  UINT16                               RfiFreqKhz;
  CONST CHAR8                          *GenerationString = NULL;
  CONST CHAR8                          *SkuString = NULL;
  MSR_CORE_THREAD_COUNT_REGISTER       MsrCoreThreadCount;
  UINTN                                NumberOfCores;
  UINTN                                ProcNum;
  UINTN                                LogProcNum;
  MAILBOX_READ                         MailboxReadParameters;
  UINTN                                BspIndex;
  UINT8                                MaxBusRatio;
  UINT8                                MinBusRatio;
  MSR_IA32_DEBUG_INTERFACE_REGISTER    DebugInterfaceReg;
  VOID                                 *Hob;
  MSR_PACKAGE_POWER_SKU_REGISTER       PackagePowerSkuMsr;
  MSR_PACKAGE_POWER_SKU_UNIT_REGISTER  PackagePowerSkuUnitMsr;
  MSR_PACKAGE_RAPL_LIMIT_REGISTER      PackageRaplLimitMsr;
  MSR_CONFIG_TDP_NOMINAL_REGISTER      ConfigTdpNominalMsr;
  MSR_CONFIG_TDP_LEVEL1_REGISTER       ConfigTdpLevel1Msr;
  MSR_CONFIG_TDP_LEVEL1_REGISTER       ConfigTdpLevel2Msr;
  MSR_TURBO_ACTIVATION_RATIO_REGISTER  TurboActivationRatioMsr;
  UINT32                               CpuFeatureVarAttr;
  UINT8                                FusedP0Ratio;

  MaxBusRatio                            = 0;
  MinBusRatio                            = 0;
  PowerLimitInteger = PowerLimitFraction = 0;
  PowerUnit                              = 0;
  RegEcx                                 = 0;

  mCpuDataHob = NULL;

  VariableSize  = sizeof (SETUP_VOLATILE_DATA);
  Status = gRT->GetVariable (
                  L"SetupVolatileData",
                  &gSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mSetupVolatileData
                  );
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return ;
  }

  ///
  /// Locate DxeCpuInfo protocol instance and gather CPU information
  ///
  Status = gBS->LocateProtocol (&gCpuInfoProtocolGuid, NULL, (VOID **) &DxeCpuInfo);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR,"Failed to locate DxeCpuInfo Protocol\n"));
    return;
  }

  GetBusRatio (&MaxBusRatio, &MinBusRatio);

  ///
  /// Update current Debug interface MSR enable/disable state
  ///
  AsmCpuid (CPUID_VERSION_INFO, NULL, NULL, &Ecx.Uint32, NULL);
  if (Ecx.Bits.SDBG == 1) {
    DebugInterfaceReg.Uint64 = AsmReadMsr64 (MSR_IA32_DEBUG_INTERFACE);
  }

  if (DebugInterfaceReg.Bits.DebugOccurred) {
    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_DEBUG_MSR_INTERFACE_STATUS_VALUE),
      L"%a",
      "Enabled"
      );
  } else {
    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_DEBUG_MSR_INTERFACE_STATUS_VALUE),
      L"%a",
      "Disabled"
      );
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_VERSION_VALUE),
    L"%a",
    DxeCpuInfo->CpuInfo[BIG_CORE].BrandString
    );

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_SPEED_VALUE),
    L"%d MHz",
    DxeCpuInfo->CpuInfo[BIG_CORE].IntendedFreq
    );

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_ID_VALUE),
    L"0x%X",
    DxeCpuInfo->CpuInfo[BIG_CORE].CpuSignature
    );

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_PACKAGE_VALUE),
    L"%a",
    "Not Implemented Yet"
    );

  //
  // Update the Microcode Revision
  //
  MsrSignId.Uint64 = AsmReadMsr64 (MSR_BIOS_SIGN_ID);
  if (MsrSignId.Bits.PatchId != 0) {
    InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_MICROCODE_VALUE),
    L"%x",
    MsrSignId.Bits.PatchId
    );
  }

  MsrCoreThreadCount.Uint64 = AsmReadMsr64 (MSR_CORE_THREAD_COUNT);
  NumberOfCores = (UINTN) MsrCoreThreadCount.Bits.Corecount;
  LogProcNum    = (UINTN) MsrCoreThreadCount.Bits.Threadcount;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_COUNT_VALUE),
    L"%dCore(s) / %dThread(s)",
    NumberOfCores,
    LogProcNum
    );

  for (Index = 0; Index <= DxeCpuInfo->CpuInfo[BIG_CORE].MaxCacheSupported; ++Index) {
    switch (DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Level) {
    case 1:
      //
      // L1 cache size is per core. Display the size per core times number of cores.
      // If there's only 1 enabled core, simply display the size per core.
      //
      if (DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Type == 1) {
        if (DxeCpuInfo->CpuInfo[BIG_CORE].NumCores == 1) {
          InitString (
            gHiiHandle,
            STRING_TOKEN (STR_PROCESSOR_L1_DATA_CACHE_VALUE),
            L"%d KB",
            DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size
            );
        } else {
          InitString (
            gHiiHandle,
            STRING_TOKEN (STR_PROCESSOR_L1_DATA_CACHE_VALUE),
            L"%d KB x %d",
            DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size,
            DxeCpuInfo->CpuInfo[BIG_CORE].NumCores
            );
        }
      } else if (DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Type == 2) {
        if (DxeCpuInfo->CpuInfo[BIG_CORE].NumCores == 1) {
          InitString (
            gHiiHandle,
            STRING_TOKEN (STR_PROCESSOR_L1_INSTR_CACHE_VALUE),
            L"%d KB",
            DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size
            );
        } else {
          InitString (
            gHiiHandle,
            STRING_TOKEN (STR_PROCESSOR_L1_INSTR_CACHE_VALUE),
            L"%d KB x %d",
            DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size,
            DxeCpuInfo->CpuInfo[BIG_CORE].NumCores
            );
        }
      }
      break;

    case 2:
      //
      // L2 cache size is per core. Display the size per core times number of cores.
      // If there's only 1 enabled core, simply display the size per core.
      //
      if (DxeCpuInfo->CpuInfo[BIG_CORE].NumCores == 1) {
        InitString (
          gHiiHandle,
          STRING_TOKEN (STR_PROCESSOR_L2_CACHE_VALUE),
          L"%d KB",
          DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size
          );
      } else {
        InitString (
          gHiiHandle,
          STRING_TOKEN (STR_PROCESSOR_L2_CACHE_VALUE),
          L"%d KB x %d",
          DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size,
          DxeCpuInfo->CpuInfo[BIG_CORE].NumCores
          );
      }
      break;

    case 3:
      //
      // L3 cache size is not per core. It is shared between cores.
      //
      InitString (
        gHiiHandle,
        STRING_TOKEN (STR_PROCESSOR_L3_CACHE_VALUE),
        L"%d MB",
        DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size / 1024
        );
      break;

    case 4:
      InitString (
        gHiiHandle,
        STRING_TOKEN (STR_PROCESSOR_L4_CACHE_VALUE),
        L"%d MB",
        DxeCpuInfo->CpuInfo[BIG_CORE].CacheInfo[Index].Size / 1024
        );
      break;
    }
  }

  GenerationString = GetGenerationString ();
  SkuString = GetSkuString ();
  if ((GenerationString != NULL) && (SkuString != NULL)) {
    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_PROCESSOR_VALUE),
      L"%a %a",
      GenerationString,
      SkuString
    );
  } else {
    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_PROCESSOR_VALUE),
      L"%a",
      "Unknown"
    );
  }

  VariableSize = sizeof (SETUP_CPU_FEATURES);
  Status = gRT->GetVariable (
                  L"SetupCpuFeatures",
                  &gSetupVariableGuid,
                  &CpuFeatureVarAttr,
                  &VariableSize,
                  &mSetupCpuFeatures
                  );
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return ;
  }

  if (mSetupCpuFeatures.VTAvailable) {
    AsciiSPrint (String, 15, "Supported");
  } else {
    AsciiSPrint (String, 15, "Not Supported");
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_VMX_VALUE),
    L"%a",
    String
    );

  if (mSetupCpuFeatures.TXTAvailable) {
    AsciiSPrint (String, 15, "Supported");
  } else {
    AsciiSPrint (String, 15, "Not Supported");
  }

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_PROCESSOR_SMX_VALUE),
    L"%a",
    String
    );

  //
  // Package Power SKU Unit
  //
  PackagePowerSkuUnitMsr.Uint64  = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);
  PowerUnit = (UINT8) PackagePowerSkuUnitMsr.Bits.PwrUnit;
  PowerUnit = (UINT8) LShiftU64 (2, (PowerUnit - 1));

  if (PowerUnit == 0 ) {
    ASSERT (FALSE);
    return;
  }

  //
  // Min and Max Turbo Power Limit
  //
  PackagePowerSkuMsr.Uint64 = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU);
  PowerLimitFraction = PowerLimitInteger = (UINT16) PackagePowerSkuMsr.Bits.PkgMaxPwr;

  //
  // 0 for Max Power Limit means no limit, so set the value to 0x7FFF (max value possible)
  //
  if (PowerLimitInteger == 0 ) {
    PowerLimitFraction = PowerLimitInteger= 0x7FFF;
  }

  PowerLimitInteger = PowerLimitInteger / PowerUnit;
  PowerLimitFraction = PowerLimitFraction % PowerUnit;

  // Now convert fractional part into 3 decimal place
  PowerLimitFraction = (PowerLimitFraction * 1000 ) / PowerUnit;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_MAX_TURBO_POWER_LIMIT_VALUE),
    L"%d.%d",
    PowerLimitInteger,PowerLimitFraction
    );

  PowerLimitFraction = PowerLimitInteger = (UINT16) PackagePowerSkuMsr.Bits.PkgMinPwr;

  PowerLimitInteger = PowerLimitInteger / PowerUnit;
  PowerLimitFraction = PowerLimitFraction % PowerUnit;

  // Now convert fractional part into 3 decimal place
  PowerLimitFraction = (PowerLimitFraction * 1000 ) / PowerUnit;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_MIN_TURBO_POWER_LIMIT_VALUE),
    L"%d.%d",
    PowerLimitInteger,PowerLimitFraction
    );

  //
  // Package TDP Limit
  //
  PowerLimitFraction = PowerLimitInteger = (UINT16) PackagePowerSkuMsr.Bits.PkgTdp;

  PowerLimitInteger = PowerLimitInteger / PowerUnit;
  PowerLimitFraction = PowerLimitFraction % PowerUnit;

  // Now convert fractional part into 3 decimal place
  PowerLimitFraction = (PowerLimitFraction * 1000 ) / PowerUnit;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_TDP_LIMIT_VALUE),
    L"%d.%d",
    PowerLimitInteger,PowerLimitFraction
    );

  //
  // Turbo Power Limit
  //
  PackageRaplLimitMsr.Uint64 = AsmReadMsr64 (MSR_PACKAGE_RAPL_LIMIT);
  //
  // Long duration power limit
  //
  PowerLimitFraction = PowerLimitInteger = (UINT16) PackageRaplLimitMsr.Bits.PkgPwrLim1;

  PowerLimitInteger = PowerLimitInteger / PowerUnit;
  PowerLimitFraction = PowerLimitFraction % PowerUnit;

  // Now convert fractional part into 3 decimal place
  PowerLimitFraction = (PowerLimitFraction * 1000 ) / PowerUnit;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_LONG_DUR_PWR_LIMIT_VALUE),
    L"%d.%d",
    PowerLimitInteger,
    PowerLimitFraction
    );

  //
  // Short duration power limit
  //    Notice, we are using TempMsr.Dwords.High, so reusing Power Limit 1 Mask
  //
  PowerLimitFraction = PowerLimitInteger = (UINT16) PackageRaplLimitMsr.Bits.PkgPwrLim2;

  PowerLimitInteger = PowerLimitInteger / PowerUnit;
  PowerLimitFraction = PowerLimitFraction % PowerUnit;

  // Now convert fractional part into 3 decimal place
  PowerLimitFraction = (PowerLimitFraction * 1000 ) / PowerUnit;

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_SHORT_DUR_PWR_LIMIT_VALUE),
    L"%d.%d",
    PowerLimitInteger,
    PowerLimitFraction
    );

  //
  // Initialize Turbo Ratio strings
  //
  InitTurboRatioInfo ();

  //
  // Get the number of configurable TDP Levels supported
  //
  CtdpLevels = GetConfigTdpLevels ();
  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_CTDP_LEVELS_VALUE),
    L"%d",
    CtdpLevels + 1
    );

  if (CtdpLevels != 0) {

    //
    // Get Nominal Ratio
    //
    ConfigTdpNominalMsr.Uint64 = AsmReadMsr64 (MSR_CONFIG_TDP_NOMINAL);
    CtdpRatio = (UINT8) ConfigTdpNominalMsr.Bits.TdpRatio;

    // Package TDP Limit
    PowerLimitFraction                      = PowerLimitInteger = (UINT8) PackagePowerSkuMsr.Bits.PkgTdp;
    PowerLimitInteger                       = PowerLimitInteger / PowerUnit;
    PowerLimitFraction                      = PowerLimitFraction % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction = (PowerLimitFraction * 1000) / PowerUnit;

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_CTDP_NOMINAL_VALUE),
      L"Ratio:%d TAR:%d PL1:%d.%dW",
      CtdpRatio,
      CtdpRatio - 1,
      PowerLimitInteger,
      PowerLimitFraction
      );

    //
    // Get Level1 Ratio and TDP
    //
    ConfigTdpLevel1Msr.Uint64   = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL1);
    CtdpRatio = (UINT8) ConfigTdpLevel1Msr.Bits.TdpRatio;

    PowerLimitFraction                      = PowerLimitInteger = (UINT8) ConfigTdpLevel1Msr.Bits.PkgTdp;
    PowerLimitInteger                       = PowerLimitInteger / PowerUnit;
    PowerLimitFraction                      = PowerLimitFraction % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction = (PowerLimitFraction * 1000) / PowerUnit;

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_CTDP_LEVEL1_VALUE),
      L"Ratio:%d TAR:%d PL1:%d.%dW",
      CtdpRatio,
      CtdpRatio - 1,
      PowerLimitInteger,
      PowerLimitFraction
      );

    //
    // Get Level2 Ratio and TDP
    //
    ConfigTdpLevel2Msr.Uint64   = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL2);
    CtdpRatio = (UINT8) ConfigTdpLevel2Msr.Bits.TdpRatio;

    PowerLimitFraction                      = PowerLimitInteger = (UINT8) ConfigTdpLevel2Msr.Bits.PkgTdp;
    PowerLimitInteger                       = PowerLimitInteger / PowerUnit;
    PowerLimitFraction                      = PowerLimitFraction % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction = (PowerLimitFraction * 1000) / PowerUnit;

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_CTDP_LEVEL2_VALUE),
      L"Ratio:%d TAR:%d PL1:%d.%dW",
      CtdpRatio,
      CtdpRatio - 1,
      PowerLimitInteger,
      PowerLimitFraction
      );

    //
    // Get MMIO Power Limit 1
    //
    CtdpAddress = (UINT32) ((UINTN) PcdGet64 (PcdMchBaseAddress) + 0x59A0);
    CtdpTdp = (UINT16) ((*((UINT32*) ((UINTN) CtdpAddress))) & 0x7FFF);

    PowerLimitFraction                      = PowerLimitInteger = CtdpTdp;
    PowerLimitInteger                       = PowerLimitInteger / PowerUnit;
    PowerLimitFraction                      = PowerLimitFraction % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction = (PowerLimitFraction * 1000) / PowerUnit;

    //
    // Get MSR Power Limit 1
    //
    PackageRaplLimitMsr.Uint64 = AsmReadMsr64 (MSR_PACKAGE_RAPL_LIMIT);
    PowerLimitFraction2 = PowerLimitInteger2 = (UINT16) PackageRaplLimitMsr.Bits.PkgPwrLim1;
    PowerLimitInteger2                      = PowerLimitInteger2 / PowerUnit;
    PowerLimitFraction2                     = PowerLimitFraction2 % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction2 = (PowerLimitFraction2 * 1000) / PowerUnit;

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_CTDP_PWR_LIMIT1_VALUE),
      L"%d.%dW (MSR:%d.%d)",
      PowerLimitInteger,
      PowerLimitFraction,
      PowerLimitInteger2,
      PowerLimitFraction2
      );

    //
    // Get MMIO Power Limit 2
    //
    CtdpAddress = (UINT32) ((UINTN) PcdGet64 (PcdMchBaseAddress) + 0x59A4);
    CtdpTdp = (UINT16) ((*((UINT32*) ((UINTN) CtdpAddress))) & 0x7FFF);

    PowerLimitFraction                      = PowerLimitInteger = CtdpTdp;
    PowerLimitInteger                       = PowerLimitInteger / PowerUnit;
    PowerLimitFraction                      = PowerLimitFraction % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction = (PowerLimitFraction * 1000) / PowerUnit;

    //
    // Get MSR Power Limit 2
    //
    PowerLimitFraction2                     = PowerLimitInteger2 = (UINT16) PackageRaplLimitMsr.Bits.PkgPwrLim2;
    PowerLimitInteger2                      = PowerLimitInteger2 / PowerUnit;
    PowerLimitFraction2                     = PowerLimitFraction2 % PowerUnit;
    // Now convert fractional part into 3 decimal place
    PowerLimitFraction2 = (PowerLimitFraction2 * 1000) / PowerUnit;

    InitString (
      gHiiHandle,
      STRING_TOKEN (STR_CTDP_PWR_LIMIT2_VALUE),
      L"%d.%dW (MSR:%d.%d)",
      PowerLimitInteger,
      PowerLimitFraction,
      PowerLimitInteger2,
      PowerLimitFraction2
      );

    //
    // Get TAR value
    //
    TurboActivationRatioMsr.Uint64   = AsmReadMsr64 (MSR_TURBO_ACTIVATION_RATIO);
    if (TurboActivationRatioMsr.Bits.TurboActivationRatioLock) {
      InitString (
        gHiiHandle,
        STRING_TOKEN (STR_CTDP_TAR_VALUE),
        L"%d (Locked)",
        TurboActivationRatioMsr.Bits.MaxNonTurboRatio
        );
    } else {
      InitString (
        gHiiHandle,
        STRING_TOKEN (STR_CTDP_TAR_VALUE),
        L"%d (Unlocked)",
        TurboActivationRatioMsr.Bits.MaxNonTurboRatio
        );
    }
  }

  VariableSize = sizeof (CPU_SETUP_VOLATILE_DATA);
  Status = gRT->GetVariable (
                  L"CpuSetupVolatileData",
                  &gCpuSetupVariableGuid,
                  &CpuSetupVolVarAttr,
                  &VariableSize,
                  &CpuSetupVolData
                  );
  if (EFI_ERROR (Status)) {
    CpuSetupVolVarAttr = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
  }
// AMI_OVERRIDE_START >>> not use assert
#if 0
  ASSERT_EFI_ERROR (Status);
#endif
// AMI_OVERRIDE_END <<< not use assert

 ///
 /// Get CPU VR topology
 ///
  Hob = (CPU_DATA_HOB *) GetFirstGuidHob (&gCpuDataHobGuid);
  mCpuDataHob = (CPU_DATA_HOB *)((UINTN)Hob + sizeof (EFI_HOB_GUID_TYPE));

  if (mCpuDataHob == NULL) {
    DEBUG((DEBUG_ERROR, "CPU Data HOB not available\n"));
    ASSERT (mCpuDataHob != NULL);
  }

  //
  // Lock the VR submenu if it does not use SVID.
  // VR Type. 1 - No SVID VR, 0 - SVID VR
  //
  if (mCpuDataHob == NULL) {
    CpuSetupVolData.CoreVrLocked = 0;
    CpuSetupVolData.SaVrLocked   = 0;
    CpuSetupVolData.GtVrLocked   = 0;
  } else {
    CpuSetupVolData.CoreVrLocked = (mCpuDataHob->SvidEnabled & BIT1) == 0;  // BIT1 corresponds to Second bit of SvidEnabled, which represents Core.
    CpuSetupVolData.SaVrLocked   = (mCpuDataHob->SvidEnabled & BIT0) == 0;  // BIT0 corresponds to first bit of SvidEnabled, which represents SA.
    CpuSetupVolData.GtVrLocked   = (mCpuDataHob->SvidEnabled & BIT2) == 0;  // BIT2 corresponds to third bit of SvidEnabled, which represents GT.
  }

  Status = gRT->SetVariable (
                  L"CpuSetupVolatileData",
                  &gCpuSetupVariableGuid,
                  CpuSetupVolVarAttr,
                  sizeof (CpuSetupVolData),
                  &CpuSetupVolData
                  );
  ASSERT_EFI_ERROR (Status);

  ///
  /// Calculate RFI nominal frequency.
  ///
  RfiNominalValue = 0;
  MchBar = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, R_SA_MCHBAR)) & ~BIT0;
  MmioValue64 = ((UINT64)MmioRead32 (MchBar + R_RFI_STATUS_0_0_0_MCHBAR_PCU) &~BIT0) + LShiftU64 ((UINT64)MmioRead32 (MchBar + R_RFI_STATUS_0_0_0_MCHBAR_PCU + 4), 32);

  ///
  /// Get XTAL clock frequency
  ///
  AsmCpuid(CPUID_TIME_STAMP_COUNTER, NULL, NULL, &RegEcx, NULL);

  ///
  /// RFI_CONTROL MMIO has High and Low byte. High byte is needed for freq calculation.
  /// So shift by PF3_OFFSET for 38Mhz and PF2_OFFSET for 24Mhz.
  /// Final RFI freq  would be the High Byte << 3 for 38MHz and High Byte << 2 for 24MHz
  /// Convert value to frequency in KHz by multiplying by ClockFreq / 128.
  /// So multiply by either 38400 / 128 = 300, or 24000 / 128 = 375 / 2.
  ///
  ///
  if (RegEcx == CLOCK_FREQUENCY_38MHz) {
    RfiNominalValue = (UINT32) (MmioValue64 >> N_RFI_FREQ_HI_PF3_OFFSET);
    RfiTotalFreqInKhz = (UINT32) ((RfiNominalValue << 3) * 300);
  } else if (RegEcx == CLOCK_FREQUENCY_24MHz) {
    RfiNominalValue = (UINT32) (MmioValue64 >> N_RFI_FREQ_HI_PF1_OFFSET);
    RfiTotalFreqInKhz = (UINT32) (((RfiNominalValue << 2) * 375) / 2);
  } else {
    DEBUG ((DEBUG_ERROR, "Unexpected Clock Frequency! RegEcx: %d\n", RegEcx));
    RfiTotalFreqInKhz = 0;
  }
  DEBUG ((DEBUG_INFO, "Rfi Freq : %d Khz\n", RfiTotalFreqInKhz));

  RfiFreqMhz = (UINT16) (RfiTotalFreqInKhz / 1000);
  RfiFreqKhz = (UINT16) (RfiTotalFreqInKhz % 1000);

  InitString (
    gHiiHandle,
    STRING_TOKEN (STR_CPU_RFI_NOM_FREQ_VALUE),
    L"%d.%dMHz",
    RfiFreqMhz,
    RfiFreqKhz
    );

  ///
  /// Client S/H is able to support the OCMB commmand 0x1C
  ///
  if (EnumCpuHalo == GetCpuSku () || EnumCpuTrad == GetCpuSku ()) {
    //
    // Locate the MP services protocol
    // Find the MP Protocol. This is an MP platform, so MP protocol must be there.
    //
    Status = gBS->LocateProtocol (&gEfiMpServiceProtocolGuid, NULL, (VOID **) &mMpService);
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR (Status)) {
      return;
    }

    //
    // Check Hyperthreading enabled or diabled
    //
    if (NumberOfCores < LogProcNum) {
      mIsHyperThreadEnabled = TRUE;
    }

    MailboxReadParameters.MailboxDataPtr = AllocateZeroPool (sizeof (UINT32) * NumberOfCores);
    MailboxReadParameters.MailboxStatus  = AllocateZeroPool (sizeof (EFI_STATUS) * NumberOfCores);

    if ((MailboxReadParameters.MailboxDataPtr == NULL) || (MailboxReadParameters.MailboxStatus == NULL)) {
      return;
    }

    Status = mMpService->WhoAmI (mMpService, &BspIndex);
    //
    //  Read Favored Core Information from each core index
    //
    for (Index = 0; Index < LogProcNum; Index++) {
      if (Index == BspIndex) {
        MailboxReadFavoredCore ((VOID*) &MailboxReadParameters);
      } else {
        mMpService->StartupThisAP (
                      mMpService,
                      (EFI_AP_PROCEDURE) MailboxReadFavoredCore,
                      Index,
                      NULL,
                      0,
                      (VOID*) &MailboxReadParameters,
                      NULL
                      );
      }
    }

    for (ProcNum = 0; ProcNum < NumberOfCores; ProcNum++) {
      InitString (
        gHiiHandle,
        STRING_TOKEN (FuseFreqString [ProcNum]),
        L"%d",
        ((UINT32) MailboxReadParameters.MailboxDataPtr [ProcNum] & 0xFF)
        );
    }

    ///
    /// We check OCMB 0x1C[15:8] FusedP0 max ratio to identify ITBMT supported
    /// non-ITBMT: All cores are the same value
    /// ITBMT: Difference value among all cores
    ///
    mSetupCpuFeatures.ItbmAvailable = 0;
    FusedP0Ratio = (UINT8) (RShiftU64 (MailboxReadParameters.MailboxDataPtr [0], 8) & 0xFF);
    for (ProcNum = 1; ProcNum < NumberOfCores; ProcNum++) {
      if (FusedP0Ratio != ((UINT8) RShiftU64 (MailboxReadParameters.MailboxDataPtr [ProcNum], 8) & 0xFF)) {
        mSetupCpuFeatures.ItbmAvailable = 1;
        break;
      }
    }

    Status = gRT->SetVariable (
                    L"SetupCpuFeatures",
                    &gSetupVariableGuid,
                    CpuFeatureVarAttr,
                    sizeof (SETUP_CPU_FEATURES),
                    &mSetupCpuFeatures
                    );
    ASSERT_EFI_ERROR (Status);

    FreePool (MailboxReadParameters.MailboxDataPtr);
    FreePool (MailboxReadParameters.MailboxStatus);
  }
    
// AMI_OVERRIDE_START >>> For AMI setup style
  InitCpuMntrDefault ();
  InitCpuSetupCallback ();
// AMI_OVERRIDE_END <<< For AMI setup style

}

/**
  Cpu setup callback

  @param[in] EFI_EVENT    Event
  @param[in] VOID         *Context
**/
VOID
EFIAPI
CpuSetupCallback (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
  EFI_STATUS                Status;
  UINTN                     VariableSize;
// AMI_OVERRIDE_START >>> Depend on gAmiTseNVRAMUpdateGuid to do callback funcation
  VOID                    *Interface;
  
  Status = gBS->LocateProtocol (&gAmiTseNVRAMUpdateGuid, NULL, &Interface);
  if (EFI_ERROR (Status)) {
    return;
  }
  DEBUG ((DEBUG_INFO, "CpuSetupCallback\n"));  
// AMI_OVERRIDE_END <<< Depend on gAmiTseNVRAMUpdateGuid to do callback funcation

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return ;
  }
// AMI_OVERRIDE_START >>>
#if 0
  SaveCpuRatio (mCpuSetup.CpuRatio);
#endif
// AMI_OVERRIDE_END <<<
  ///
  /// Save the Alias Check request to use in early PEI phase
  ///
  SaveTxtAliasCheck (mCpuSetup.AcheckRequest);

}

/**
  Initialize CPU strings.

  @param[in] EFI_HII_HANDLE   HiiHandle
  @param[in] UINT16           Class
**/
VOID
InitCPUStrings (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  )
{
  EFI_EVENT             SetupNvramCallbackEvt;
  VOID                  *SetupNvramCallbackReg;
  CONST CHAR8           *RevisionTableString = NULL;

  if ((Class == MAIN_FORM_SET_CLASS) || (Class == ADVANCED_FORM_SET_CLASS)) {
    DEBUG ((DEBUG_INFO, "<InitCPUStrings>"));
    gHiiHandle  = HiiHandle;

    InitTurboRatioDefault (NULL, NULL);
    InitTxtAcheckDefault ();
    InitDCDInfo ();
    InitCPUInfo (NULL, NULL);
///
///
// AMI_OVERRIDE_START >>> For AMI setup style
#if 0
    SetupNvramCallbackEvt = EfiCreateProtocolNotifyEvent (
                              &gSetupNvramUpdateGuid,
                              TPL_CALLBACK,
                              CpuSetupCallback,
                              NULL,
                              &SetupNvramCallbackReg
                              );
    ASSERT (SetupNvramCallbackEvt != NULL);
#endif 
    SetupNvramCallbackEvt = EfiCreateProtocolNotifyEvent (
                              &gAmiTseNVRAMUpdateGuid,
                              TPL_CALLBACK,
                              CpuSetupCallback,
                              NULL,
                              &SetupNvramCallbackReg
                              );
    ASSERT (SetupNvramCallbackEvt != NULL);
// AMI_OVERRIDE_END <<< For AMI setup style  
  }

  if (Class == MAIN_FORM_SET_CLASS) {
    RevisionTableString = GetRevisionTable ();
    InitString (
      HiiHandle,
      STRING_TOKEN (STR_PROCESSOR_STEPPING_VALUE),
      L"%a",
      RevisionTableString
      );
  }
  InitCpuVrConfig (); ///< Display CPU VR config default programmed values.
#if FixedPcdGetBool(PcdITbtEnable) == 1
  OverrideCpuCxLimitForTcssIom ();
#endif // FixedPcdGetBool(PcdITbtEnable) == 1
}

/**
  This function validates the Flex Ratio setup value

  @param[in] EFI_FORM_CALLBACK_PROTOCOL   *This
  @param[in] UINT16                       KeyValue
  @param[in] EFI_IFR_DATA_ARRAY           *Data,
  @param[in] EFI_HII_CALLBACK_PACKET      **Packet

  @retval EFI_SUCCESS        Call Back Function executed successfully
**/
EFI_STATUS
EFIAPI
CpuFormCallBackFunction (
// AMI_OVERRIDE_START >>> For AMI setup style
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  AMI_HII_CALLBACK_PARAMETERS 		      *CallbackValues
#endif
// AMI_OVERRIDE_END <<< For AMI setup style
  )
{
  CPU_SETUP               *CpuSetup;
  UINT8                   RatioLimitMin;
  UINT8                   OverclockingBins;
  UINTN                   VarSize;
  UINTN                   VariableSize;
  EFI_STATUS              Status;
  EFI_STRING              RequestString;
  UINT8                   MaxBusRatio;
  UINT8                   MinBusRatio;
  MSR_FLEX_RATIO_REGISTER FlexRatioMsr;
  UINT8                   Index;
// AMI_OVERRIDE_START >>> For AMI setup style
  EFI_BROWSER_ACTION      Action;
  EFI_QUESTION_ID         KeyValue;
  EFI_IFR_TYPE_VALUE      *Value;  
  
  Action = CallbackValues->Action;
  KeyValue = CallbackValues->QuestionId;
  Value = CallbackValues->Value;  
// AMI_OVERRIDE_END <<< For AMI setup style

  MaxBusRatio = 0;
  MinBusRatio = 0;

  Status = EFI_UNSUPPORTED;
  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
    if (Action == EFI_BROWSER_ACTION_DEFAULT_STANDARD) {
      Status = EFI_SUCCESS;
      switch (KeyValue) {
        case KEY_CpuRatioLimit:
          break;

        case KEY_RatioLimitRatio0:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[0];
          break;

        case KEY_RatioLimitRatio1:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[1];
          break;

        case KEY_RatioLimitRatio2:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[2];
          break;

        case KEY_RatioLimitRatio3:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[3];
          break;

        case KEY_RatioLimitRatio4:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[4];
          break;

        case KEY_RatioLimitRatio5:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[5];
          break;

        case KEY_RatioLimitRatio6:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[6];
          break;

        case KEY_RatioLimitRatio7:
          Value->u8 = mCpuSetup.RatioLimitRatioDefault[7];
          break;

        case KEY_RatioLimitNumCore0:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[0];
          break;

        case KEY_RatioLimitNumCore1:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[1];
          break;

        case KEY_RatioLimitNumCore2:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[2];
          break;

        case KEY_RatioLimitNumCore3:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[3];
          break;

        case KEY_RatioLimitNumCore4:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[4];
          break;

        case KEY_RatioLimitNumCore5:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[5];
          break;

        case KEY_RatioLimitNumCore6:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[6];
          break;

        case KEY_RatioLimitNumCore7:
          Value->u8 = mCpuSetup.RatioLimitNumCoreDefault[7];
          break;

        default:
          Status = EFI_UNSUPPORTED;
      }
    }
    return Status;
  }

  RequestString = NULL;
  Status = EFI_SUCCESS;
  VarSize = sizeof (CPU_SETUP);
  CpuSetup = AllocatePool (VarSize);
  ASSERT (CpuSetup != NULL);
  if (CpuSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  // GetBrowserData by VarStore Name (Setup)
  if (!HiiGetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) CpuSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  //
  // Get Maximum Non-Turbo bus ratio (HFM) from Platform Info MSR Bits[15:8]
  //
  GetBusRatio (&MaxBusRatio, &MinBusRatio);

  //
  // Save the Max Non Turbo Ratio
  //
  if (MaxBusRatio > CpuSetup->MaxNonTurboRatio) {
    CpuSetup->MaxNonTurboRatio = MaxBusRatio;
  } else {
    MaxBusRatio = CpuSetup->MaxNonTurboRatio;
  }
  FlexRatioMsr.Uint64       = AsmReadMsr64 (MSR_FLEX_RATIO);
  OverclockingBins         = (UINT8) FlexRatioMsr.Bits.OcBins;

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &mCpuSetup
                  );
  ASSERT_EFI_ERROR (Status);

  //
  // If Flex Ratio Override is disabled, use the original fused value.
  // Otherwise, use the current Flex Ratio value.
  //
  if (mCpuSetup.CpuRatioOverride == 0) {
    RatioLimitMin = mCpuSetup.FlexRatioOverrideDefault;
  } else {
    RatioLimitMin = mCpuSetup.CpuRatio;
  }

  switch (KeyValue) {
    case KEY_CpuRatioLimit:
      break;

    case KEY_RatioLimitRatio0:
      if (!Is10CoreSku ()) {
        if (CpuSetup->RatioLimitRatio[0] < RatioLimitMin) {
          CpuSetup->RatioLimitRatio[0] = mCoreRatioFinal[0];
        } else if (OverclockingBins != 0x07) {
          if (CpuSetup->RatioLimitRatio[0] > (mCpuSetup.RatioLimitRatioDefault[0] + OverclockingBins)) {
            CpuSetup->RatioLimitRatio[0] = mCoreRatioFinal[0];
          }
        }
        if (CpuSetup->RatioLimitRatio[0] < CpuSetup->RatioLimitRatio[1]) {
          for (Index = 1; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
        mCoreRatioFinal[0] = CpuSetup->RatioLimitRatio[0];
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[0]), sizeof (CpuSetup->RatioLimitRatio[0]));
      } else {
        //
        // If 10 cores sku, handle NumCore from RatioLimitRatio accordingly
        //
        if (CpuSetup->RatioLimitRatio[0] < CpuSetup->RatioLimitRatio[1]) {
          //
          // If the corresponding NumCore has value, then set the Ratio Limit to minimum
          // Otherwise, align the Ratio Limit to 0
          //
          for (Index = 1; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
            if (CpuSetup->RatioLimitNumCore[Index]) {
              CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            } else {
              CpuSetup->RatioLimitRatio[Index] = 0;
            }
          }

        }
        for (Index = 0; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
        }
      }
      break;

    case KEY_RatioLimitRatio1:
      if (CpuSetup->RatioLimitRatio[1] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[1] = mCoreRatioFinal[1];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[1] > (mCpuSetup.RatioLimitRatioDefault[1] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[1] = mCoreRatioFinal[1];
        }
      }

      if (CpuSetup->RatioLimitRatio[1] < CpuSetup->RatioLimitRatio[2]) {
        for (Index = 2; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[1] > CpuSetup->RatioLimitRatio[0]) {
        CpuSetup->RatioLimitRatio[1] = CpuSetup->RatioLimitRatio[0];
      }

      mCoreRatioFinal[1] = CpuSetup->RatioLimitRatio[1];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[1]), sizeof (CpuSetup->RatioLimitRatio[1]));
      break;

    case KEY_RatioLimitRatio2:
      if (CpuSetup->RatioLimitRatio[2] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[2] = mCoreRatioFinal[2];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[2] > (mCpuSetup.RatioLimitRatioDefault[2] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[2] = mCoreRatioFinal[2];
        }
      }

      if (CpuSetup->RatioLimitRatio[2] < CpuSetup->RatioLimitRatio[3]) {
        for (Index = 3; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[2] > CpuSetup->RatioLimitRatio[1]) {
        CpuSetup->RatioLimitRatio[2] = CpuSetup->RatioLimitRatio[1];
      }

      mCoreRatioFinal[2] = CpuSetup->RatioLimitRatio[2];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[2]), sizeof (CpuSetup->RatioLimitRatio[2]));
      break;

    case KEY_RatioLimitRatio3:
      if (CpuSetup->RatioLimitRatio[3] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[3] = mCoreRatioFinal[3];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[3] > (mCpuSetup.RatioLimitRatioDefault[3] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[3] = mCoreRatioFinal[3];
        }
      }

      if (CpuSetup->RatioLimitRatio[3] < CpuSetup->RatioLimitRatio[4]) {
        for (Index = 3; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[3] > CpuSetup->RatioLimitRatio[2]) {
        CpuSetup->RatioLimitRatio[3] = CpuSetup->RatioLimitRatio[2];
      }

      mCoreRatioFinal[3] = CpuSetup->RatioLimitRatio[3];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[3]), sizeof (CpuSetup->RatioLimitRatio[3]));
      break;

    case KEY_RatioLimitRatio4:
      if (CpuSetup->RatioLimitRatio[4] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[4] = mCoreRatioFinal[4];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[4] > (mCpuSetup.RatioLimitRatioDefault[4] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[4] = mCoreRatioFinal[4];
        }
      }

      if (CpuSetup->RatioLimitRatio[4] < CpuSetup->RatioLimitRatio[5]) {
        for (Index = 4; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[4] > CpuSetup->RatioLimitRatio[3]) {
        CpuSetup->RatioLimitRatio[4] = CpuSetup->RatioLimitRatio[3];
      }

      mCoreRatioFinal[4] = CpuSetup->RatioLimitRatio[4];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[4]), sizeof (CpuSetup->RatioLimitRatio[4]));
      break;

   case KEY_RatioLimitRatio5:
      if (CpuSetup->RatioLimitRatio[5] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[5] = mCoreRatioFinal[5];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[5] > (mCpuSetup.RatioLimitRatioDefault[5] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[5] = mCoreRatioFinal[5];
        }
      }

      if (CpuSetup->RatioLimitRatio[5] < CpuSetup->RatioLimitRatio[6]) {
        for (Index = 5; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[5] > CpuSetup->RatioLimitRatio[4]) {
        CpuSetup->RatioLimitRatio[5] = CpuSetup->RatioLimitRatio[4];
      }

      mCoreRatioFinal[5] = CpuSetup->RatioLimitRatio[5];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[5]), sizeof (CpuSetup->RatioLimitRatio[5]));
      break;

  case KEY_RatioLimitRatio6:
      if (CpuSetup->RatioLimitRatio[6] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[6] = mCoreRatioFinal[6];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[6] > (mCpuSetup.RatioLimitRatioDefault[6] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[6] = mCoreRatioFinal[6];
        }
      }

      if (CpuSetup->RatioLimitRatio[6] < CpuSetup->RatioLimitRatio[5]) {
        for (Index = 6; Index < TURBO_RATIO_LIMIT_ARRAY_SIZE; Index++) {
          if (!Is10CoreSku ()) {
            CpuSetup->RatioLimitRatio[Index] = RatioLimitMin;
            RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[Index]), sizeof (CpuSetup->RatioLimitRatio[Index]));
          }
        }
      }

      if (CpuSetup->RatioLimitRatio[6] > CpuSetup->RatioLimitRatio[5]) {
        CpuSetup->RatioLimitRatio[6] = CpuSetup->RatioLimitRatio[5];
      }

      mCoreRatioFinal[6] = CpuSetup->RatioLimitRatio[6];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[6]), sizeof (CpuSetup->RatioLimitRatio[6]));
      break;

  case KEY_RatioLimitRatio7:
      if (CpuSetup->RatioLimitRatio[7] < RatioLimitMin) {
        CpuSetup->RatioLimitRatio[7] = mCoreRatioFinal[7];
      } else if (OverclockingBins != 0x07) {
        if (CpuSetup->RatioLimitRatio[7] > (mCpuSetup.RatioLimitRatioDefault[7] + OverclockingBins)) {
          CpuSetup->RatioLimitRatio[7] = mCoreRatioFinal[7];
        }
      }

      if (CpuSetup->RatioLimitRatio[7] > CpuSetup->RatioLimitRatio[6]) {
        CpuSetup->RatioLimitRatio[7] = CpuSetup->RatioLimitRatio[6];
      }

      mCoreRatioFinal[7] = CpuSetup->RatioLimitRatio[7];
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitRatio[7]), sizeof (CpuSetup->RatioLimitRatio[7]));
      break;

    //
    // Handle Ratio Limit NumCore Override
    //
    case KEY_RatioLimitNumCore0:
      if (CpuSetup->RatioLimitNumCore[0] != mCpuSetup.RatioLimitNumCoreDefault[0]) {
        mTurboRatioLimitNumCoreFinal[0] = CpuSetup->RatioLimitNumCore[0];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[0]), sizeof (CpuSetup->RatioLimitNumCore[0]));
      break;

    case KEY_RatioLimitNumCore1:
      if (CpuSetup->RatioLimitNumCore[1] != mCpuSetup.RatioLimitNumCoreDefault[1]) {
        mTurboRatioLimitNumCoreFinal[1] = CpuSetup->RatioLimitNumCore[1];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[1]), sizeof (CpuSetup->RatioLimitNumCore[1]));
      break;

    case KEY_RatioLimitNumCore2:
      if (CpuSetup->RatioLimitNumCore[2] != mCpuSetup.RatioLimitNumCoreDefault[2]) {
        mTurboRatioLimitNumCoreFinal[2] = CpuSetup->RatioLimitNumCore[2];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[2]), sizeof (CpuSetup->RatioLimitNumCore[2]));
      break;

    case KEY_RatioLimitNumCore3:
      if (CpuSetup->RatioLimitNumCore[3] != mCpuSetup.RatioLimitNumCoreDefault[3]) {
        mTurboRatioLimitNumCoreFinal[3] = CpuSetup->RatioLimitNumCore[3];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[3]), sizeof (CpuSetup->RatioLimitNumCore[3]));
      break;

    case KEY_RatioLimitNumCore4:
      if (CpuSetup->RatioLimitNumCore[4] != mCpuSetup.RatioLimitNumCoreDefault[4]) {
        mTurboRatioLimitNumCoreFinal[4] = CpuSetup->RatioLimitNumCore[4];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[4]), sizeof (CpuSetup->RatioLimitNumCore[4]));
      break;

    case KEY_RatioLimitNumCore5:
      if (CpuSetup->RatioLimitNumCore[5] != mCpuSetup.RatioLimitNumCoreDefault[5] ) {
        mTurboRatioLimitNumCoreFinal[5] = CpuSetup->RatioLimitNumCore[5];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[5]), sizeof (CpuSetup->RatioLimitNumCore[5]));
      break;

    case KEY_RatioLimitNumCore6:
      if (CpuSetup->RatioLimitNumCore[6] != mCpuSetup.RatioLimitNumCoreDefault[6] ) {
        mTurboRatioLimitNumCoreFinal[6] = CpuSetup->RatioLimitNumCore[6];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[6]), sizeof (CpuSetup->RatioLimitNumCore[6]));
      break;

    case KEY_RatioLimitNumCore7:
      if (CpuSetup->RatioLimitNumCore[7] != mCpuSetup.RatioLimitNumCoreDefault[7] ) {
        mTurboRatioLimitNumCoreFinal[7] = CpuSetup->RatioLimitNumCore[7];
      }
      RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, RatioLimitNumCore[7]), sizeof (CpuSetup->RatioLimitNumCore[7]));
      break;

    default:
      ASSERT (FALSE);
  }

  if (RequestString != NULL) {
    VarSize = sizeof (CPU_SETUP);
    if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) CpuSetup, RequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (RequestString);
  }

  FreePool (CpuSetup);

  return EFI_SUCCESS;
}

/**
  Initial CPU MNTR default in SETUP variable and VFR.

  @retval EFI_SUCCESS             The initialization is done.
  @retval EFI_NOT_FOUND           Failed to initial CPU MNTR.
**/
EFI_STATUS
EFIAPI
InitCpuMntrDefault (
  VOID
  )
{
  EFI_STATUS    Status;
  UINTN         VariableSize;
  UINT32        Attributes;
  UINT8         MaxBusRatio;
  UINT8         MinBusRatio;

  MaxBusRatio = 0;
  MinBusRatio = 0;

  VariableSize = sizeof (CPU_SETUP);
  Status = gRT->GetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  &Attributes,
                  &VariableSize,
                  &mCpuSetup
                  );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  GetBusRatio (&MaxBusRatio, &MinBusRatio);
  if (mCpuSetup.CpuRatioOverride == 0) {
    mCpuSetup.CpuDefaultRatio = MaxBusRatio;
  }
  mCpuSetup.CpuRatio = MaxBusRatio;

  Status = gRT->SetVariable (
                  L"CpuSetup",
                  &gCpuSetupVariableGuid,
                  Attributes,
                  VariableSize,
                  &mCpuSetup
                  );
// AMI_OVERRIDE_START >>> not use.
#if 0
  Status = InitCpuMntrDefaultVfr (mCpuSetup.CpuDefaultRatio);
#endif
// AMI_OVERRIDE_END <<< not use.

  return EFI_SUCCESS;
}


// AMI_OVERRIDE_START >>> not use.
#if 0
/**
  Update the min, max, and default values for CpuRatio.

  @param[in] CpuRatioDefault      The CPU MNTR default.

  @retval EFI_SUCCESS             Values updated successfully.
  @retval EFI_NOT_FOUND           Failed to update it.
**/
EFI_STATUS
InitCpuMntrDefaultVfr (
  UINT8      CpuRatioDefault
  )
{
  EFI_HII_PACKAGE_HEADER *PackageHdr;
  CHAR8                  *BytePtr;
  EFI_IFR_OP_HEADER      *ParentIfr;
  EFI_IFR_GUID_LABEL     *LabelPtr;
  EFI_IFR_DEFAULT        *DefaultPtr;
  UINTN                  PackageSize;
  EFI_IFR_NUMERIC        *NumericPtr;

  //
  // add Array Length (UINT32) to point to package header.
  //
  PackageHdr = (EFI_HII_PACKAGE_HEADER *) (AdvancedBin + sizeof (UINT32));
  PackageSize = PackageHdr->Length;
  PackageSize = PackageSize & 0x00ffffff;
  BytePtr = (CHAR8 *) (PackageHdr + 1);

  //
  // loop to find CPU RATIO label.
  //
  while (TRUE) {
    if (BytePtr >= (CHAR8 *) PackageHdr + PackageSize) {
      DEBUG ((DEBUG_ERROR, "Couldn't find the target node to patch.\n"));
      return EFI_NOT_FOUND;
    }

    ParentIfr = (EFI_IFR_OP_HEADER *) BytePtr;
    if (ParentIfr->OpCode == EFI_IFR_GUID_OP) {
      LabelPtr = (EFI_IFR_GUID_LABEL *) ParentIfr;
      if (CompareGuid ((EFI_GUID *) (VOID *) &LabelPtr->Guid, &gEfiIfrTianoGuid) && (LabelPtr->Number == LABEL_CPU_RATIO)) {
        BytePtr += sizeof (EFI_IFR_GUID_LABEL);
        break;
      }
    }
    BytePtr += ParentIfr->Length;
  }

  //
  // loop to find CPU ratio numeric OP code.
  //
  while (TRUE) {
    if (BytePtr >= (CHAR8 *) PackageHdr + PackageSize) {
      DEBUG ((DEBUG_ERROR, "Couldn't find the target node to patch.\n"));
      return EFI_NOT_FOUND;
    }

    ParentIfr = (EFI_IFR_OP_HEADER *) BytePtr;
    if (ParentIfr->OpCode == EFI_IFR_NUMERIC_OP) {
      NumericPtr = (EFI_IFR_NUMERIC *) ParentIfr;
      NumericPtr->data.u8.MinValue = GetMaxEfficiencyRatio ();
      NumericPtr->data.u8.MaxValue = CpuRatioDefault;
      break;
    }
    BytePtr += ParentIfr->Length;
  }

  //
  // advance to numeric default OP code.
  //
  while (TRUE) {
    if (BytePtr >= (CHAR8 *) PackageHdr + PackageSize) {
      DEBUG ((DEBUG_ERROR, "Couldn't find the target node to patch.\n"));
      return EFI_NOT_FOUND;
    }

    ParentIfr = (EFI_IFR_OP_HEADER *) BytePtr;
    if (ParentIfr->OpCode == EFI_IFR_DEFAULT_OP) {
      DefaultPtr = (EFI_IFR_DEFAULT *) ParentIfr;
      break;
    }
    BytePtr += ParentIfr->Length;
  }

  //
  // Now the Default value is found. Patch it!
  //
  DefaultPtr->Value.u8 = CpuRatioDefault;
  return EFI_SUCCESS;
}
#endif
// AMI_OVERRIDE_END <<< not use.


/**
  This function resets the dynamic VR data when the VrPowerDelivery is updated

  @param[in]  This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
  @param[in]  Action           Specifies the type of action taken by the browser.
  @param[in]  KeyValue         A unique value which is sent to the original exporting driver so
                               that it can identify the type of data to expect.
  @param[in]  Type             The type of value for the question.
  @param[in]  Value            A pointer to the data being sent to the original exporting driver.
  @param[out] ActionRequest    On return, points to the action requested by the callback function.

  @retval EFI_SUCCESS          The callback successfully handled the action.
  @retval EFI_NOT_FOUND        The CpuSetup variable was not accessible.
  @retval EFI_OUT_OF_RESOURCES Allocation failure for Setup data.
  @retval EFI_UNSUPPORTED      The specified action is not supported by the callback.

  @retval EFI_SUCCESS           Call Back Function executed successfully
**/
EFI_STATUS
EFIAPI
CpuVrConfigCallBackFunction (
//APTIOV_OVERRIDE_RC_START: For AMI setup style  
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  AMI_HII_CALLBACK_PARAMETERS             *CallbackValues
#endif
//APTIOV_OVERRIDE_RC_END  
  )
{
  CPU_SETUP               CpuSetup;
  UINTN                   VarSize;
  UINT32                  Index;
  EFI_STATUS              Status;
  EFI_STRING              RequestString;
//APTIOV_OVERRIDE_RC_START: For AMI setup style 
  EFI_BROWSER_ACTION      Action;
  EFI_QUESTION_ID         KeyValue;
  EFI_IFR_TYPE_VALUE      *Value;  
    
  Action = CallbackValues->Action;
  KeyValue = CallbackValues->QuestionId;
  Value = CallbackValues->Value;  
//APTIOV_OVERRIDE_RC_END 

  Status = EFI_SUCCESS;
  RequestString = NULL;

  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
    return EFI_UNSUPPORTED;
  }

  VarSize  = sizeof (CPU_SETUP);
  // GetBrowserData by VarStore Name (Setup)
  if (!HiiGetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  switch (KeyValue) {
    case KEY_VrPowerDeliveryChange:
      //
      //  If VrPowerDeliveryDesign Changed, we must revert any dynamic VR initialization
      //  Dynamic settings are VR settings which are part of the VR override table
      //
      for (Index = 0; Index < MAX_NUM_VR_INDEX; Index++) {
        //
        //  Set loadline to AUTO
        //
        CpuSetup.AcLoadline1[Index] = 0;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, AcLoadline1[Index]), sizeof (CpuSetup.AcLoadline1[Index]));
        VarSize = sizeof (CPU_SETUP);
        if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup, RequestString)) {
          Status = EFI_NOT_FOUND;
        }
        ASSERT_EFI_ERROR (Status);

        CpuSetup.DcLoadline1[Index] = 0;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, DcLoadline1[Index]), sizeof (CpuSetup.DcLoadline1[Index]));
        if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup, RequestString)) {
          Status = EFI_NOT_FOUND;
        }
        ASSERT_EFI_ERROR (Status);

        //
        //  Set IccMax to AUTO
        //
        CpuSetup.IccMax1[Index] = 0;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, IccMax1[Index]), sizeof (CpuSetup.IccMax1[Index]));
        if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup, RequestString)) {
          Status = EFI_NOT_FOUND;
        }
        ASSERT_EFI_ERROR (Status);

        //
        //  Set VR TDC to AUTO
        //
        CpuSetup.TdcCurrentLimit1[Index]  = 0;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, TdcCurrentLimit1[Index]), sizeof (CpuSetup.TdcCurrentLimit1[Index]));
        if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup, RequestString)) {
          Status = EFI_NOT_FOUND;
        }
        ASSERT_EFI_ERROR (Status);

        //
        //  Set VR Voltage Limit to AUTO
        //
        CpuSetup.VrVoltageLimit1[Index] = 0;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (CPU_SETUP, VrVoltageLimit1[Index]), sizeof (CpuSetup.VrVoltageLimit1[Index]));
        if (!HiiSetBrowserData (&gCpuSetupVariableGuid, L"CpuSetup", VarSize, (UINT8 *) &CpuSetup, RequestString)) {
          Status = EFI_NOT_FOUND;
        }
        ASSERT_EFI_ERROR (Status);
      }
      break;

    default:
      ASSERT(FALSE);
  }

  if (RequestString != NULL) {
    FreePool (RequestString);
  }

  return EFI_SUCCESS;
}


// AMI_OVERRIDE_START >>> For AMI setup style
VOID
InitCpuSetupCallback (
  VOID
  )
{
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio0, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio1, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio2, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio3, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio4, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio5, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio6, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitRatio7, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore0, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore1, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore2, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore3, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore4, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore5, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore6, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_RatioLimitNumCore7, CpuFormCallBackFunction);  
  AmiSetupRegisterCallbackHandler (KEY_CpuRatioLimit, CpuFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_TXT_POLICY_FIT, TxtPolicyCallBackFunction);
  AmiSetupRegisterCallbackHandler (INTEL_TXT_KEY, TxtPolicyCallBackFunction);  //EIP578283[Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER++
  AmiSetupRegisterCallbackHandler (KEY_VrPowerDeliveryChange, CpuVrConfigCallBackFunction);
}
// AMI_OVERRIDE_END <<< For AMI setup style 
