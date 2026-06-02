/** @file
  This is the SMM driver for saving and restoring the powermanagement related MSRs

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2020 Intel Corporation.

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
#include "PowerMgmtSmm.h"
#include <Register/Cpuid.h>

/**
  Initialize the SMM power management Handler.

  @param[in] ImageHandle   - Pointer to the loaded image protocol for this driver
  @param[in] SystemTable   - Pointer to the EFI System Table

  @retval EFI_SUCCESS   The driver installes/initialized correctly.
  @retval EFI_NOT_FOUND CPU Data HOB not available.
**/
EFI_STATUS
EFIAPI
PowerMgmtSmmEntryPoint (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
  EFI_STATUS                          Status;
  VOID                                *Hob;
  DXE_CPU_POLICY_PROTOCOL             *CpuDxePolicyData;
  CPUID_THERMAL_POWER_MANAGEMENT_EAX  RegEax;
  CPU_NVS_AREA_PROTOCOL               *CpuNvsAreaProtocol;

  DEBUG ((DEBUG_INFO, " PpmSmmEntryPoint Started : \n"));

  ///
  /// Locate Cpu Nvs area
  ///
  Status = gBS->LocateProtocol (&gCpuNvsAreaProtocolGuid, NULL, (VOID **) &CpuNvsAreaProtocol);
  ASSERT_EFI_ERROR (Status);

  ///
  /// Get CPU Init Data Hob
  ///
  Hob = GetFirstGuidHob (&gCpuInitDataHobGuid);
  if (Hob == NULL) {
    DEBUG ((DEBUG_ERROR, "CPU Data HOB not available\n"));
    return EFI_NOT_FOUND;
  }

  ///
  /// Get CPU DXE Data
  ///
  Status = gBS->LocateProtocol (&gDxeCpuPolicyProtocolGuid, NULL, (VOID **) &CpuDxePolicyData);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    DEBUG((DEBUG_ERROR,"Failed to locate DxeCpuPolicyProtocolGuid Protocol\n"));
    return Status;
  }

  ///
  /// Install when ITBMT Supported and Edabled.
  ///
  if (CpuNvsAreaProtocol->Area->EnableItbm) {
    DEBUG((DEBUG_INFO, " Itbm: Install Intel Turbo Boost Max Technology 3.0 support \n"));

    AsmCpuidEx (CPUID_THERMAL_POWER_MANAGEMENT, 0, &RegEax.Uint32, NULL, NULL, NULL);

    if (RegEax.Bits.TurboBoostMaxTechnology30 != 0) {
      //
      // Init Itbm Smm for TGL ADL SBX
      //
      InitPowerMgmtItbmSmm ();
    } else {
      //
      // Init Itbm Smm for CML RKL
      //
      InitPowerMgmtItbmSmmIoTrap ();
    }
  }

  ///
  ///  Install Digital Thermal Sensor
  ///
  if (CpuDxePolicyData->EnableDts > 0) {
    DEBUG ((DEBUG_INFO, " Install Digital Thermal Sensor \n"));
    InstallDigitalThermalSensor ();
  }

  return EFI_SUCCESS;
}
