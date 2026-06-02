/** @file
  This file contains MSR access for specific generation.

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

@par Specification
**/

#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/MsrFruLib.h>
#include <Register/CommonMsr.h>
#include <Register/RklMsr.h>
#include <CpuRegs.h>
#include <Library/CpuPlatformLib.h>

/**
  This function get MSR_FIT_BIOS_ERROR.

  @param[out]  FitEntryType
  @param[out]  FitErrorCode
**/
VOID
MsrGetFitBiosError (
  OUT UINT8 *FitEntryType,
  OUT UINT8 *FitErrorCode
  )
{
  MSR_FIT_BIOS_ERROR_REGISTER FitData;

  if (IsCmlCpu ()) {
    //
    // These values assigned in order to make Fit Entry Type and Error code to unknown.
    //
    *FitEntryType = (UINT8) 0xFF;
    *FitErrorCode = (UINT8) 0xFF;
  } else {
    FitData.Uint64 = AsmReadMsr64 (MSR_FIT_BIOS_ERROR);
    *FitEntryType = (UINT8) FitData.Bits.EntryType;
    *FitErrorCode = (UINT8) FitData.Bits.ErrorCode;
  }
}

/**
  This function returns if programable TJ offset enable

  @retval TRUE if programable TJ offset is supported
          FALSE if programable TJ offset is not supported
**/
BOOLEAN
MsrIsPrgTjOffsetEn (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.PrgTjOffsetEn != 0;
}

/**
  This function return max and min bus ratio.

  @param[out]  MaxBusRatio  Maximum Non-Turbo Ratio
  @param[out]  MinBusRatio  Max efficiency ratio
**/
VOID
MsrGetBusRatio (
  OUT UINT8 *MaxBusRatio, OPTIONAL
  OUT UINT8 *MinBusRatio  OPTIONAL
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  if (MaxBusRatio != NULL || MinBusRatio != NULL) {
    PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
    if (MaxBusRatio != NULL) {
      *MaxBusRatio = (UINT8) PlatformInfoMsr.Bits.MaxNonTurboLimRatio;
    }
    if (MinBusRatio != NULL) {
      *MinBusRatio = (UINT8) PlatformInfoMsr.Bits.MaxEfficiencyRatio;
    }
  }
}

/**
  This function return max Efficiency Ratio.

  @retval Max efficiency ratio
**/
UINT8
MsrGetMaxEfficiencyRatio (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (UINT8) PlatformInfoMsr.Bits.MaxEfficiencyRatio;
}

/**
  This function return max Non-Turbo Ratio.

  @retval Max Non-Turbo Ratio
**/
UINT8
MsrGetMaxNonTurboRatio (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (UINT8) PlatformInfoMsr.Bits.MaxNonTurboLimRatio;
}

/**
  This function return the supported Config TDP Levels.

  @retval number of config TDP levels
**/
UINT8
MsrGetConfigTdpLevels (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (UINT8) PlatformInfoMsr.Bits.ConfigTdpLevels;
}

/**
  This function returns if PPIN feature present

  @retval TRUE if PPIN feature present
          FALSE if PPIN feature not present
**/
BOOLEAN
MsrIsPpinCap (
  VOID
  )
{
  CPU_GENERATION                CpuGeneration;
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;

  CpuGeneration = GetCpuGeneration ();

  if (CpuGeneration == EnumCmlCpu) {
    return FALSE;
  } else {
    PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
    return PlatformInfoMsr.Bits.PpinCap != 0;
  }
}

/**
  This function returns if MCU 2nd patch load success

  @retval TRUE if MCU 2nd patch success
          FALSE if MCU 2nd patch not success
**/
BOOLEAN
MsrIsMcu2ndPatchSuccess (
  VOID
  )
{
  RKL_MSR_SGX_MCU_ERRORCODE_REGISTER SgxMcuErrorCode;

  if (IsCmlCpu ()) {
    //
    // The status bit of 2nd patch is not supported in MSR,
    // so always returns TRUE here.
    //
    return TRUE;
  } else {
    SgxMcuErrorCode.Uint64 = AsmReadMsr64 (RKL_MSR_SGX_MCU_ERRORCODE);
    return SgxMcuErrorCode.Bits.PatchRevIdStatusPppeLoadFail == 0;
  }
}

/**
  This function returns if Turbo RatioLimit is Programmable or not

  @retval TRUE if Turbo RatioLimit is Programmable
          FALSE if Turbo RatioLimit is Not Programmable
**/
BOOLEAN
MsrIsTurboRatioLimitProgrammable (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.PrgTurboRatioEn != 0;
}

/**
  This function returns if TDP Limit is Programmable or not

  @retval TRUE if TDP Limit is Programmable
          FALSE if TDP Limit is Not Programmable
**/
BOOLEAN
MsrIsTdpLimitProgrammable (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.PrgTdpLimEn != 0;
}

/**
  This function returns if Timed Mwait is Supported or Not

  @retval TRUE if Timed Mwait is Supported
          FALSE if Timed Mwait is Not Supported
**/
BOOLEAN
MsrIsTimedMwaitSupported (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.TimedMwaitEnable != 0;
}

/**
  Return if CPU supports PFAT

  @retval TRUE             If CPU Supports
  @retval FALSE            If CPU doesn't Supports
**/
BOOLEAN
MsrIsPfatEnabled (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER  PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (BOOLEAN) PlatformInfoMsr.Bits.PfatEnable;
}

/**
  Return if CPU Supports LPM

  @retval TRUE             If Supports
  @retval FALSE            If not supports
**/
BOOLEAN
MsrIsCpuSupportsLpm (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER  PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (BOOLEAN) PlatformInfoMsr.Bits.LpmSupport;
}

/**
  This function is to get platform PowerLimit.

  @param[out]  PowerLimit1
  @param[out]  PowerLimit1En
  @param[out]  PowerLimit1Time
  @param[out]  PowerLimit2
  @param[out]  PowerLimit2En
  @param[out]  Lock
**/
VOID
MsrGetPlatformPowerLimit (
  OUT UINT32   *PowerLimit1,
  OUT BOOLEAN  *PowerLimit1En,
  OUT UINT32   *PowerLimit1Time,
  OUT UINT32   *PowerLimit2,
  OUT BOOLEAN  *PowerLimit2En,
  OUT BOOLEAN  *Lock
  )
{
  MSR_PLATFORM_POWER_LIMIT_REGISTER PlatformPowerLimitMsr;

  PlatformPowerLimitMsr.Uint64 = AsmReadMsr64 (MSR_PLATFORM_POWER_LIMIT);

  if (PowerLimit1 != NULL) {
    *PowerLimit1 = PlatformPowerLimitMsr.Bits.PowerLimit1;
  }

  if (PowerLimit1En != NULL) {
    *PowerLimit1En = (BOOLEAN) PlatformPowerLimitMsr.Bits.PowerLimit1En;
  }

  if (PowerLimit1Time != NULL) {
    *PowerLimit1Time = PlatformPowerLimitMsr.Bits.PowerLimit1Time;
  }

  if (PowerLimit2 != NULL) {
    *PowerLimit2 = PlatformPowerLimitMsr.Bits.PowerLimit2;
  }

  if (PowerLimit2En != NULL) {
    *PowerLimit2En = (BOOLEAN) PlatformPowerLimitMsr.Bits.PowerLimit2En;
  }

  if (Lock != NULL) {
    *Lock = (BOOLEAN) PlatformPowerLimitMsr.Bits.Lock;
  }
}

/**
  This function is to set platform PowerLimit. All input parameters
  must be provided to override the existing platform PowerLimit value.

  @param[in]  PowerLimit1
  @param[in]  PowerLimit1En
  @param[in]  PowerLimit1Time
  @param[in]  PowerLimit2
  @param[in]  PowerLimit2En
  @param[in]  Lock
**/
VOID
MsrSetPlatformPowerLimit (
  IN UINT32   PowerLimit1,
  IN BOOLEAN  PowerLimit1En,
  IN UINT32   PowerLimit1Time,
  IN UINT32   PowerLimit2,
  IN BOOLEAN  PowerLimit2En,
  IN BOOLEAN  Lock
  )
{
  MSR_PLATFORM_POWER_LIMIT_REGISTER PlatformPowerLimitMsr;

  PlatformPowerLimitMsr.Uint64 = AsmReadMsr64 (MSR_PLATFORM_POWER_LIMIT);

  PlatformPowerLimitMsr.Bits.PowerLimit1 = PowerLimit1;
  PlatformPowerLimitMsr.Bits.PowerLimit1En = (UINT32) PowerLimit1En;
  //
  // Always set to allows processor to go below the OS requested P States.
  //
  PlatformPowerLimitMsr.Bits.CriticalPowerClamp1 = 1;
  PlatformPowerLimitMsr.Bits.PowerLimit1Time = PowerLimit1Time;
  PlatformPowerLimitMsr.Bits.PowerLimit2 = PowerLimit2;
  PlatformPowerLimitMsr.Bits.PowerLimit2En = (UINT32) PowerLimit2En;
  PlatformPowerLimitMsr.Bits.Lock = (UINT32) Lock;

  AsmWriteMsr64 (MSR_PLATFORM_POWER_LIMIT, PlatformPowerLimitMsr.Uint64);
}

/**
  Return if CPU Supports SMM_SUPOVR_STATE_LOCK

  @retval TRUE             If CPU supports
  @retval FALSE            If CPU doesn't support
**/
BOOLEAN
MsrIsSmmSupovrStateLockSupported (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER  PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return (BOOLEAN) PlatformInfoMsr.Bits.SmmSupovrStateLockEnable;
}

/**
  This function returns bit per logical processor indicating whether
  the logical processor is in the middle of long flow and hence will
  delay servicing of SMI.

  @retval Bit per logical processor

**/
UINT64
MsrGetSmmDelayed (
  VOID
  )
{
  RKL_MSR_SMM_DELAYED_REGISTER  SmmDelayed;
  SmmDelayed.Uint64 = AsmReadMsr64 (RKL_MSR_SMM_DELAYED);
  return SmmDelayed.Bits.LogProc;
}

/**
  This function returns bit per logical processor indicating whether
  the logical processor is in state where SMIs are blocked.

  @retval Bit per logical processor

**/
UINT64
MsrGetSmmBlocked (
  VOID
  )
{
  RKL_MSR_SMM_BLOCKED_REGISTER  SmmBlocked;
  SmmBlocked.Uint64 = AsmReadMsr64 (RKL_MSR_SMM_BLOCKED);
  return SmmBlocked.Bits.LogProc;
}

/**
  Return if Edram Enable

  @retval TRUE             If Edram Enable
  @retval FALSE            If Edram Disable
**/
BOOLEAN
MsrIsEdramEnable(
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER  PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.EdramEnable != 0;
}

/**
  Sets WRC COS of specific policy

  @param[in] UINT8   Wrc COS Policy to set ways
  @param[in] UINT32  COS Ways Mask

  @retval EFI_SUCCESS           set WRC COS successful
  @retval EFI_INVALID_PARAMETER invalid COS policy
**/
EFI_STATUS
MsrSetWrcCos (
  IN UINT8     CosPolicy,
  IN UINT32    CosWaysMask
  )
{
  return EFI_SUCCESS;
}

/**
  Return if the processor is a preproduction sample

  @retval TRUE          If the processor is a preproduction sample
  @retval FALSE         If the part is intended for production
**/
BOOLEAN
MsrIsSamplePart (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER    PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.SamplePart != 0;
}

/**
  Return if FME_ACTIVATE MSR can be setup and
  the FZM functionality can be enabled

  @retval TRUE          If FME_ACTIVATE MSR can be setup and
                        the FZM functionality can be enabled
  @retval FALSE         If FME_ACTIVATE MSR can not be setup and
                        the FZM functionality can not be enabled
**/
BOOLEAN
MsrIsSxp2lmEnabled (
  VOID
  )
{
  RKL_MSR_PLATFORM_INFO_REGISTER    PlatformInfoMsr;
  PlatformInfoMsr.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
  return PlatformInfoMsr.Bits.Sxp2lmEnable != 0;
}

/**
  This function is to Enable RAR Timer
**/
VOID
MsrEnableRarTimer (
  VOID
  )
{
  return;
}

/**
  This function returns Max Turbo Ratio.

  @return Max Turbo Ratio
**/
UINT8
MsrGetMaxTurboRatio (
  VOID
  )
{
  MSR_TURBO_RATIO_LIMIT_REGISTER    MsrTurboRatioLimit;

  MsrTurboRatioLimit.Uint64 = AsmReadMsr64 (MSR_TURBO_RATIO_LIMIT);
  return (UINT8) MsrTurboRatioLimit.Bits.MaxTurbo1Core;
}

/**
  Disable or enable CPU Crashlog dump feature by MSR.

  @param[in] BOOLEAN      Policy for CrashLog
**/
VOID
MsrEnableCpuCrashLog (
  IN  BOOLEAN                 CrashLogEnable
  )
{
  MSR_CRASHLOG_CONTROL_REGISTER    CurrentValue;
  MSR_CRASHLOG_CONTROL_REGISTER    ExpectedValue;

  if (IsCmlCpu ()) {
    // CPU Chashlog dump feature is not POR for CML.
  } else {
    CurrentValue.Uint64 = AsmReadMsr64 (MSR_CRASHLOG_CONTROL);

    ExpectedValue.Uint64 = CurrentValue.Uint64;

    if (CrashLogEnable) {
      ExpectedValue.Bits.Cddis = 0;
    } else {
      ExpectedValue.Bits.Cddis = 1;
    }

    if (CurrentValue.Uint64 != ExpectedValue.Uint64) {
      //
      // MSR value does not match policy.
      // Write MSR with the expected value.
      //
      AsmWriteMsr64 (MSR_CRASHLOG_CONTROL, ExpectedValue.Uint64);
    }
  }
}

/**
  This function is to enable/disable AVX Instructions

  @param[in]  AvxDisable
**/
VOID
MsrSetAvx (
  IN BOOLEAN AvxDisable
  )
{
  MSR_BIOS_AVX_DIS_REGISTER    BiosAvxDisableMsr;

  BiosAvxDisableMsr.Uint64 = AsmReadMsr64 (MSR_BIOS_AVX_DIS);
  BiosAvxDisableMsr.Bits.AvxDis = (AvxDisable == TRUE ? 1 : 0);
  AsmWriteMsr64 (MSR_BIOS_AVX_DIS, BiosAvxDisableMsr.Uint64);
}

/**
  This function is to enable/disable AVX3 Instructions

  @param[in]  Avx3Disable
**/
VOID
MsrSetAvx3 (
  IN BOOLEAN Avx3Disable
  )
{
  MSR_BIOS_AVX_DIS_REGISTER    BiosAvxDisableMsr;

  BiosAvxDisableMsr.Uint64 = AsmReadMsr64 (MSR_BIOS_AVX_DIS);
  BiosAvxDisableMsr.Bits.Avx3Dis = (Avx3Disable == TRUE ? 1 : 0);
  AsmWriteMsr64 (MSR_BIOS_AVX_DIS, BiosAvxDisableMsr.Uint64);
}
