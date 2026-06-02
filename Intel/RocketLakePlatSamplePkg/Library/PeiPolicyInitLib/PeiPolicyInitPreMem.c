/** @file
  This file is SampleCode for Intel PEI Platform Policy initialization.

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include "PeiPolicyInit.h"
#include <Ppi/PeiPreMemSiDefaultPolicy.h>
// AMI_OVERRIDE_START >>> For AMI and OEM update policy
#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Library/AmiSetupValueHookPeiLib.h>
// AMI_OVERRIDE_END <<< For AMI and OEM update policy

/**
  Initialize Intel PEI Platform Policy

  @param[in]  FirmwareConfiguration  It uses to skip specific policy init that depends
                                     on the 'FirmwareConfiguration' varaible.
**/
VOID
EFIAPI
PeiPolicyInitPreMem (
  IN UINT8                     FirmwareConfiguration
  )
{
  EFI_STATUS                   Status;
  SI_PREMEM_POLICY_PPI         *SiPreMemPolicyPpi;
#if FixedPcdGet8(PcdFspModeSelection) == 1
  UINTN                        *SourceData;
  FSP_INFO_HEADER              *FspmHeaderPtr;
  FSPM_UPD_COMMON              *FspmUpdDataPtr;
#else
  PEI_PREMEM_SI_DEFAULT_POLICY_INIT_PPI *PeiPreMemSiDefaultPolicyInitPpi;
#endif

  Status = EFI_SUCCESS;
  SiPreMemPolicyPpi = NULL;

  DEBUG ((DEBUG_INFO, "Silicon PEI Policy Initialization Start in Pre-Memory...\n"));

#if FixedPcdGet8(PcdFspModeSelection) == 1
  //
  // Copy default FSP-M UPD data from Flash
  //
  FspmHeaderPtr = (FSP_INFO_HEADER *) FspFindFspHeader (PcdGet32 (PcdFspmBaseAddress));
  if (FspmHeaderPtr == NULL){
    return;
  }
  DEBUG ((DEBUG_INFO, "FspmHeaderPtr - 0x%x\n", FspmHeaderPtr));
  ASSERT (FspmHeaderPtr != NULL);

  FspmUpdDataPtr = (FSPM_UPD_COMMON *) AllocateZeroPool ((UINTN)FspmHeaderPtr->CfgRegionSize);
  ASSERT (FspmUpdDataPtr != NULL);
  SourceData = (UINTN *) ((UINTN)FspmHeaderPtr->ImageBase + (UINTN)FspmHeaderPtr->CfgRegionOffset);
  CopyMem (FspmUpdDataPtr, SourceData, (UINTN)FspmHeaderPtr->CfgRegionSize);

  PcdSet32S (PcdFspmUpdDataAddress, (UINT32) FspmUpdDataPtr);
#else
  PeiPreMemSiDefaultPolicyInitPpi = NULL;
  //
  // Install SiPreMemPolicyPpi.
  //
  Status = PeiServicesLocatePpi (
             &gSiPreMemDefaultPolicyInitPpiGuid,
             0,
             NULL,
             (VOID **) &PeiPreMemSiDefaultPolicyInitPpi
             );
  ASSERT_EFI_ERROR (Status);
  if (PeiPreMemSiDefaultPolicyInitPpi != NULL) {
    Status = PeiPreMemSiDefaultPolicyInitPpi->PeiPreMemPolicyInit ();
    ASSERT_EFI_ERROR (Status);
    if (Status == EFI_SUCCESS) {
      Status = PeiServicesLocatePpi (
                 &gSiPreMemPolicyPpiGuid,
                 0,
                 NULL,
                 (VOID **) &SiPreMemPolicyPpi
                 );
      ASSERT_EFI_ERROR (Status);
    }
  }

  if (SiPreMemPolicyPpi == NULL) {
    DEBUG ((DEBUG_ERROR, "Fail to create default policy!\n"));
    return;
  }
#endif
// AMI_OVERRIDE_START >>> Base on EnhancePeiVariable function to Provide LIB method for CE to override setup value.
  AmiUpdateSetupValuePreMem();
// AMI_OVERRIDE_END <<< Base on EnhancePeiVariable function to Provide LIB method for CE to override setup value.

  //
  // Update policy by board configuration
  //
  UpdatePeiPchPolicyBoardConfigPreMem ();
  UpdatePeiMePolicyBoardConfigPreMem ();
  UpdatePeiSaPolicyBoardConfigPreMem ();
  UpdatePeiCpuPolicyBoardConfigPreMem ();

  if (FirmwareConfiguration != FwConfigDefault) {
    //
    // Update and override all platform related and customized settings below.
    //
    UpdatePeiSiPolicyPreMem ();
    UpdatePeiPchPolicyPreMem ();
    UpdatePeiMePolicyPreMem ();
    UpdatePeiSaPolicyPreMem ();
    UpdatePeiCpuPolicyPreMem ();
    if ((FirmwareConfiguration >= FwConfigTest) && (FirmwareConfiguration < FwConfigMax)) {
      // Update Debug Policies
      UpdatePeiPchPolicyDebugPreMem ();
      UpdatePeiSaPolicyDebugPreMem ();
      UpdatePeiCpuPolicyDebugPreMem ();
    }
// AMI_OVERRIDE_START >>> For AMI and OEM update policy
    AmiUpdatePeiPolicyPreMem(SiPreMemPolicyPpi);
// AMI_OVERRIDE_END <<< For AMI and OEM update policy

  }

  //
  // Work around to reset a PCIe card which requires more delay than the standard delay as per PCIe spec.
  //
// AMI_OVERRIDE_START >>> Do the power sequence by SgTpv module.
#if 0
  PcieCardResetWorkAround ();
#endif
// AMI_OVERRIDE_END <<< Do the power sequence by SgTpv module.

  //
  // To install PolicyReady PPI after PolicyUpdate completed.
  //
  Status = SiPreMemInstallPolicyReadyPpi ();
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "Silicon PEI Policy Initialization Done in Pre-Memory\n"));
}
