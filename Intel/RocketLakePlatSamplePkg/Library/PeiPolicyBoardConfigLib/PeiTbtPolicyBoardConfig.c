/** @file
 Intel PEI TBT Policy update by board configuration

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2020 Intel Corporation.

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
#include "PeiPolicyBoardConfig.h"
#include <Ppi/PeiDTbtPolicy.h>
#include <PlatformBoardId.h>
#include <Acpi/AcpiTables/Fadt/Fadt6.1.h>
#include <Library/PmcLib.h>
#include <Pins/GpioPinsVer2Lp.h>
#include <Pins/GpioPinsVer2H.h>

/**
  This function performs PEI TBT Policy update by board configuration.

  @retval EFI_SUCCESS             The SI Policy is successfully updated.
  @retval Others                  The SI Policy is not successfully updated.
**/
EFI_STATUS
EFIAPI
UpdatePeiTbtPolicyBoardConfig (
  VOID
  )
{
  EFI_STATUS                         Status;
  PEI_DTBT_POLICY                    *PeiDTbtConfig;
  UINT16                             BoardId;

  DEBUG ((DEBUG_INFO, "Updating TBT Policy by board config in Post-Mem\n"));

  Status = EFI_SUCCESS;
  PeiDTbtConfig = NULL;

  Status = PeiServicesLocatePpi (
             &gPeiDTbtPolicyPpiGuid,
             0,
             NULL,
             (VOID **) &PeiDTbtConfig
             );

  if (PeiDTbtConfig != NULL) {
    //
    // Ascertain BoardId
    //
    BoardId = PcdGet16 (PcdBoardId);
    DEBUG ((DEBUG_INFO, "UpdatePeiDTbtConfigBoardConfig - BoardId is 0x%04X\n", BoardId));
    //
    // Update TBT Config Block based on BoardId value.
    //
    switch (BoardId) {
      case BoardIdRklSUdimm4Erb:
      case BoardIdRklSUdimm4Rvp:
      case BoardIdRklSUdimm6Erb:
      case BoardIdRklSUdimm6Rvp:
      case BoardIdRklSSodimmErb:
      case BoardIdRklSSodimmRvp:
      case BoardIdRklSPciex8x4x4Rvp:
        DEBUG ((DEBUG_INFO, "Update DTBT Platform Specific Details...\n"));
        PeiDTbtConfig->DTbtControllerConfig[0].Type = 0x01;// TYPE_PCIE;//DTBT_TYPE_PCH
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRpNumber = 21; //Connected to RP 21
        PeiDTbtConfig->DTbtControllerConfig[0].ForcePwrGpio.GpioPad = GPIO_VER2_H_GPP_K4;
        PeiDTbtConfig->DTbtControllerConfig[0].ForcePwrGpio.GpioLevel = 1;
        PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.GpioPad = GPIO_VER2_H_GPP_K0;
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRstGpio.GpioPad = 0;
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRstGpio.GpioLevel = 0;
        PeiDTbtConfig->DTbtGenericConfig.DTbtSharedGpioConfiguration = TRUE;
        PeiDTbtConfig->DTbtGenericConfig.PcieRstSupport = FALSE;
        if (GpioCheckFor2Tier (GPIO_VER2_H_GPP_K0)) {
          PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.AcpiGpeSignature = SIGNATURE_32 ('X', 'T', 'B', 'T');
          PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.AcpiGpeSignaturePorting = 0;
        }
        break;

      case BoardIdRklSUdimmAep:
        DEBUG((DEBUG_INFO, "Update DTBT Platform Specific Details...\n"));
        PeiDTbtConfig->DTbtControllerConfig[0].Type = 0x01;// TYPE_PCIE;//DTBT_TYPE_PCH
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRpNumber = 5; //Connected to RP 5
        PeiDTbtConfig->DTbtControllerConfig[0].ForcePwrGpio.GpioPad = GPIO_VER2_H_GPP_K6;
        PeiDTbtConfig->DTbtControllerConfig[0].ForcePwrGpio.GpioLevel = 1;
        PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.GpioPad = GPIO_VER2_H_GPP_K2;
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRstGpio.GpioPad = GPIO_VER2_H_GPP_K4;
        PeiDTbtConfig->DTbtControllerConfig[0].PcieRstGpio.GpioLevel = 0;
        PeiDTbtConfig->DTbtGenericConfig.DTbtSharedGpioConfiguration = FALSE;
        PeiDTbtConfig->DTbtGenericConfig.PcieRstSupport = FALSE;
        if (GpioCheckFor2Tier(GPIO_VER2_H_GPP_K2)) {
          PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.AcpiGpeSignature = SIGNATURE_32('X', 'T', 'B', 'T');
          PeiDTbtConfig->DTbtControllerConfig[0].CioPlugEventGpio.AcpiGpeSignaturePorting = 0;
        }

        PeiDTbtConfig->DTbtControllerConfig[1].Type = 0x01;// TYPE_PCIE;//DTBT_TYPE_PCH
        PeiDTbtConfig->DTbtControllerConfig[1].PcieRpNumber = 21; //Connected to RP 21
        PeiDTbtConfig->DTbtControllerConfig[1].ForcePwrGpio.GpioPad = GPIO_VER2_H_GPP_F20;
        PeiDTbtConfig->DTbtControllerConfig[1].ForcePwrGpio.GpioLevel = 1;
        PeiDTbtConfig->DTbtControllerConfig[1].CioPlugEventGpio.GpioPad = GPIO_VER2_H_GPP_F3;
        PeiDTbtConfig->DTbtControllerConfig[1].PcieRstGpio.GpioPad = GPIO_VER2_H_GPP_F2;
        PeiDTbtConfig->DTbtControllerConfig[1].PcieRstGpio.GpioLevel = 0;
        PeiDTbtConfig->DTbtGenericConfig.DTbtSharedGpioConfiguration = FALSE;
        PeiDTbtConfig->DTbtGenericConfig.PcieRstSupport = FALSE;
        if (GpioCheckFor2Tier(GPIO_VER2_H_GPP_F3)) {
          PeiDTbtConfig->DTbtControllerConfig[1].CioPlugEventGpio.AcpiGpeSignature = SIGNATURE_32('X', 'T', 'B', 'T');
          PeiDTbtConfig->DTbtControllerConfig[1].CioPlugEventGpio.AcpiGpeSignaturePorting = 0;
        }
        break;

      default:
        DEBUG ((DEBUG_INFO, "UpdatePeiDTbtConfigBoardConfig - Unhandled BoardId 0x%04X\n", BoardId));
        break;
    }
  }

  return Status;
}
