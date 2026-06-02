/** @file
  Source file for FSP MP Service implementation.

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
#include <Library/PeiServicesTablePointerLib.h>
#include <Ppi/MpServices.h>
#include "FspInit.h"

typedef struct {
  EFI_PEI_SERVICES            **PeiServices;
  EFI_PEI_MP_SERVICES_PPI     *CpuMpPpi;
  VOID                        *CpuMpPpiFunction;
  UINTN                       Uintn1;
  UINTN                       Uintn2;
  EFI_PROCESSOR_INFORMATION   *ProInfo;
  EFI_AP_PROCEDURE            ApPro;
  VOID                        *Void;
  UINT32                      *Uint32;
  BOOLEAN                     MpBoolean;
} MP_SERVICE_PARAMETER;

extern EFI_PEI_MP_SERVICES_PPI       *mCpuMpPpi;
extern FSP_GLOBAL_DATA               *mFspGlobalData;

// These global variables only works in Post memory phase.
MP_SERVICE_PARAMETER          mMpServiceParameter;
EFI_STATUS                    mStatus;
BOOLEAN                       mIsSwitchStackDone = FALSE;

//
// CPU MP WRAPPER PPI to be installed
//
EFI_PEI_MP_SERVICES_PPI                mMpServicesWrapperPpi = {
  MpWrapperGetNumberOfProcessors,
  MpWrapperGetProcessorInfo,
  MpWrapperStartupAllAPs,
  MpWrapperStartupThisAP,
  MpWrapperSwitchBSP,
  MpWrapperEnableDisableAP,
  MpWrapperWhoAmI,
};

EFI_STATUS
EFIAPI
SwitchStackGetNumberOfProcessors (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackGetProcessorInfo (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackStartupAllAPs (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackStartupThisAP (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackSwitchBSP (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackEnableDisableAP (
  VOID
  );

EFI_STATUS
EFIAPI
SwitchStackWhoAmI (
  VOID
  );

EFI_STATUS
EFIAPI
MpWrapperGetNumberOfProcessors (
  IN  CONST EFI_PEI_SERVICES    **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI   *This,
  OUT UINTN                     *NumberOfProcessors,
  OUT UINTN                     *NumberOfEnabledProcessors
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->GetNumberOfProcessors (
                           PeiServices,
                           mCpuMpPpi,
                           NumberOfProcessors,
                           NumberOfEnabledProcessors
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->GetNumberOfProcessors;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.Uintn1 = (UINTN ) NumberOfProcessors;
    mMpServiceParameter.Uintn2 = (UINTN ) NumberOfEnabledProcessors;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackGetNumberOfProcessors();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperGetProcessorInfo (
  IN  CONST EFI_PEI_SERVICES     **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI    *This,
  IN  UINTN                      ProcessorNumber,
  OUT EFI_PROCESSOR_INFORMATION  *ProcessorInfoBuffer
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->GetProcessorInfo (
                           PeiServices,
                           mCpuMpPpi,
                           ProcessorNumber,
                           ProcessorInfoBuffer
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->GetProcessorInfo;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.Uintn1 = ProcessorNumber;
    mMpServiceParameter.ProInfo = ProcessorInfoBuffer;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackGetProcessorInfo();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperStartupAllAPs (
  IN  CONST EFI_PEI_SERVICES    **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI   *This,
  IN  EFI_AP_PROCEDURE          Procedure,
  IN  BOOLEAN                   SingleThread,
  IN  UINTN                     TimeoutInMicroSeconds,
  IN  VOID                      *ProcedureArgument      OPTIONAL
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->StartupAllAPs (
                           PeiServices,
                           mCpuMpPpi,
                           Procedure,
                           SingleThread,
                           TimeoutInMicroSeconds,
                           ProcedureArgument
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->StartupAllAPs;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.ApPro = Procedure;
    mMpServiceParameter.MpBoolean = SingleThread;
    mMpServiceParameter.Uintn1 = TimeoutInMicroSeconds;
    mMpServiceParameter.Void = ProcedureArgument;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackStartupAllAPs();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperStartupThisAP (
  IN  CONST EFI_PEI_SERVICES    **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI   *This,
  IN  EFI_AP_PROCEDURE          Procedure,
  IN  UINTN                     ProcessorNumber,
  IN  UINTN                     TimeoutInMicroseconds,
  IN  VOID                      *ProcedureArgument      OPTIONAL
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->StartupThisAP (
                           PeiServices,
                           mCpuMpPpi,
                           Procedure,
                           ProcessorNumber,
                           TimeoutInMicroseconds,
                           ProcedureArgument
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->StartupThisAP;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.ApPro = Procedure;
    mMpServiceParameter.Uintn1 = ProcessorNumber;
    mMpServiceParameter.Uintn2 = TimeoutInMicroseconds;
    mMpServiceParameter.Void = (UINTN *) ProcedureArgument;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackStartupThisAP();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperSwitchBSP (
  IN  CONST EFI_PEI_SERVICES   **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI  *This,
  IN  UINTN                    ProcessorNumber,
  IN  BOOLEAN                  EnableOldBSP
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->SwitchBSP (
                           PeiServices,
                           mCpuMpPpi,
                           ProcessorNumber,
                           EnableOldBSP
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->SwitchBSP;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.Uintn1 = ProcessorNumber;
    mMpServiceParameter.MpBoolean = EnableOldBSP;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackSwitchBSP();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperEnableDisableAP (
  IN  CONST EFI_PEI_SERVICES    **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI   *This,
  IN  UINTN                     ProcessorNumber,
  IN  BOOLEAN                   EnableAP,
  IN  UINT32                    *HealthFlag OPTIONAL
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->EnableDisableAP (
                           PeiServices,
                           mCpuMpPpi,
                           ProcessorNumber,
                           EnableAP,
                           HealthFlag
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->EnableDisableAP;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.Uintn1 = ProcessorNumber;
    mMpServiceParameter.MpBoolean = EnableAP;
    mMpServiceParameter.Uint32 = (UINT32 *) HealthFlag;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackEnableDisableAP();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}

EFI_STATUS
EFIAPI
MpWrapperWhoAmI (
  IN  CONST EFI_PEI_SERVICES   **PeiServices,
  IN  EFI_PEI_MP_SERVICES_PPI  *This,
  OUT UINTN                    *ProcessorNumber
  )
{
  mStatus = EFI_SUCCESS;

  if (mIsSwitchStackDone) {
    mStatus = mCpuMpPpi->WhoAmI (
                           PeiServices,
                           mCpuMpPpi,
                           ProcessorNumber
                           );
  } else {
    mMpServiceParameter.CpuMpPpiFunction = (VOID *)(UINT32) mCpuMpPpi->WhoAmI;
    mMpServiceParameter.PeiServices = (EFI_PEI_SERVICES **) PeiServices;
    mMpServiceParameter.CpuMpPpi = mCpuMpPpi;
    mMpServiceParameter.Uintn1 = (UINTN) ProcessorNumber;

    mFspGlobalData->FunctionParameterPtr = &mMpServiceParameter;

    mIsSwitchStackDone = TRUE;
    mStatus = SwitchStackWhoAmI();
    mIsSwitchStackDone = FALSE;
  }

  return mStatus;
}
