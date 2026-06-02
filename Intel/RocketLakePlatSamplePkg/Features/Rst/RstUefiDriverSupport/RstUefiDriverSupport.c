/** @file
  RST UEFI driver support driver. The purpose of this driver is to provide all
  platform dependencies to RST UEFI driver.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2018 - 2019 Intel Corporation.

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

#include <Uefi.h>
#include <Uefi/UefiMultiPhase.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>

#include <SetupVariable.h>

#include <Protocol/RstLegacyBootDisabledProtocol.h>
#include <RstFeaturesVariable.h>
#include <Protocol/VariableLock.h>

#include <Protocol/FormBrowser2.h>

typedef struct _RST_STATUS_PROTOCOL  RST_STATUS_PROTOCOL;

typedef enum _RST_STATUS_CODE {
    RstStatusCodeGood = 0,
    RstStatusCodeAbnormalRepairable,
    RstStatusCodeAbnormalUnrepairable,
    RstStatusCodeFailRepairable,
    RstStatusCodeFailUnrepairable
} RST_STATUS_CODE;

typedef
RST_STATUS_CODE
(EFIAPI *RST_STATUS_GET_OVERALL_STATUS) (
    IN RST_STATUS_PROTOCOL* This,
    OUT EFI_HII_HANDLE*     FormHandle
);

typedef struct _RST_STATUS_PROTOCOL {
    UINT64                             Revision;
    RST_STATUS_GET_OVERALL_STATUS      GetOverallStatus;
} RST_STATUS_PROTOCOL;

/**
  Search for RstStatusProtocol and check returned status.
  If Status != RstStatusCodeGood show message to user and display returned Form.
**/
VOID
EFIAPI
CheckRstStatusProtocol (
  VOID
  )
{
  EFI_STATUS                  Status;
  RST_STATUS_PROTOCOL         *RstStatusProtocol;
  RST_STATUS_CODE             RstStatus;
  UINT64                      Revision;
  EFI_HII_HANDLE              FormHandle;
  EFI_BROWSER_ACTION_REQUEST  ActionRequest;
  EFI_FORM_BROWSER2_PROTOCOL  *FormBrowser2;
  PCH_SETUP                   PchSetup;
  UINTN                       VariableSize;

  DEBUG ((DEBUG_INFO, "CheckRstStatusProtocol() Start.\n"));

  //
  // Find RstStatusProtocol
  //
  Status = gBS->LocateProtocol (
                  &gRstStatusProtocolGuid,
                  NULL,
                  (VOID **) &RstStatusProtocol
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "Failed to locate RstStatusProtocol.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "Located RstStatusProtocol.\n"));

    Revision = RstStatusProtocol->Revision;
    RstStatus = RstStatusProtocol->GetOverallStatus(RstStatusProtocol,(VOID **) &FormHandle);
    DEBUG ((DEBUG_INFO, "Revision : %x \n Status   : %x \n",Revision,RstStatus));

    if (RstStatus != RstStatusCodeGood) {
      DEBUG ((DEBUG_ERROR, "Abnormal status reported by Rapid Storage Technology UEFI driver \n"));

      //
      // Display message to user
      //
      gST->ConOut->ClearScreen (gST->ConOut);
      gST->ConOut->SetCursorPosition(gST->ConOut,2,2);
      gST->ConOut->OutputString (
                  gST->ConOut,
                  L"Abnormal status reported by Rapid Storage Technology UEFI driver.\r\n"
                  );
      gBS->Stall (3000000);
      gST->ConOut->ClearScreen (gST->ConOut);

      VariableSize = sizeof (PCH_SETUP);
      Status = gRT->GetVariable (
                      L"PchSetup",
                      &gPchSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      &PchSetup
                      );
      ASSERT_EFI_ERROR (Status);

      if (PchSetup.SataRstForceForm) {
        //
        // Find FormBrowser2
        //
        Status = gBS->LocateProtocol (&gEfiFormBrowser2ProtocolGuid, NULL, (VOID **) &FormBrowser2);

        ActionRequest = EFI_BROWSER_ACTION_REQUEST_NONE;

        Status = FormBrowser2->SendForm (
                           FormBrowser2,
                           &FormHandle,
                           1,
                           NULL,
                           0,
                           NULL,
                           &ActionRequest
                           );

        if (ActionRequest == EFI_BROWSER_ACTION_REQUEST_RESET) {
          gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
        }
      }

    }
  }
  DEBUG ((DEBUG_INFO, "CheckRstStatusProtocol() End.\n"));
  return;
}

/**
  ReadyToBoot callback to check RST Status Protocol

  @param  Event   Pointer to this event
  @param  Context Event handler private data

  @retval None.
**/
VOID
EFIAPI
OnAllProtocolsInstalledRstStatusProtocolCallBack (
  IN  EFI_EVENT                 Event,
  IN  VOID                      *Context
  )
{
  CheckRstStatusProtocol ();
}

/**
  Installs RstLegacyBootDisabledProtocolGuid if needed.

  @param[in] PchSetup  Pointer to PCH_SETUP.

  @return Status of the protocol installation.
**/
STATIC
EFI_STATUS
InstallLegacyDriverDisabledProtocol (
  PCH_SETUP  *PchSetup
  )
{
  EFI_HANDLE  Handle;
  EFI_STATUS  Status;

  Handle = NULL;
  //
  // For case when platform doesn't want to use RST legacy driver
  // we need to install RstLegacyBootDisableProtocolGuid to allow
  // RST UEFI driver dispatch.
  //
  if (!PchSetup->SataLegacyOrom) {
    Status = gBS->InstallProtocolInterface (
                    &Handle,
                    &gRstLegacyBootDisabledProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    NULL
                    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Failed to install RstLegacyBootDisabledProtocol RST UEFI driver dispatch might not work\n"));
      return Status;
    }
  }

  return EFI_SUCCESS;
}

/**
  Creates an instance of EFI_RST_FEATURE_DATA.

  @retval EFI_STATUS  Returns status of SetVariable runtime service
**/
STATIC
EFI_STATUS
CreateRstFeaturesVariable (
  SA_SETUP  *SaSetup
  )
{
  EFI_RST_FEATURE_DATA  RstFeaturesVariable;
  EFI_RST_FEATURE_DATA  RstFeaturesVariableOrg;
  EFI_STATUS            Status;
  UINTN                 Size;

  ZeroMem (&RstFeaturesVariable, sizeof (EFI_RST_FEATURE_DATA));

  RstFeaturesVariable.RevisionId = EFI_RST_FEATURE_VARIABLE_REVISION_ID;

  RstFeaturesVariable.Raid0         = SaSetup->RaidR0;
  RstFeaturesVariable.Raid1         = SaSetup->RaidR1;
  RstFeaturesVariable.Raid5         = SaSetup->RaidR5;
  RstFeaturesVariable.Raid10        = SaSetup->RaidR10;
  RstFeaturesVariable.Rrt           = SaSetup->Rrt;
  RstFeaturesVariable.RrtOnlyEsata  = SaSetup->RrtOnlyEsata;
  RstFeaturesVariable.Optane        = SaSetup->OptaneMemory;

  Size = sizeof (RstFeaturesVariableOrg);

  Status = gRT->GetVariable (
                  EFI_RST_FEATURE_VARIABLE_NAME,
                  &gEfiRstFeaturesVariableGuid,
                  NULL,
                  &Size,
                  &RstFeaturesVariableOrg
                  );

  if (Status != EFI_NOT_FOUND) {
    if (CompareMem (&RstFeaturesVariable, &RstFeaturesVariableOrg, sizeof (EFI_RST_FEATURE_DATA)) == 0) {
      return EFI_SUCCESS;
    }
  }

  DEBUG ((DEBUG_INFO, "CreateRstFeaturesVariable - Updating RST feature data\n"));
  return gRT->SetVariable (
                EFI_RST_FEATURE_VARIABLE_NAME,
                &gEfiRstFeaturesVariableGuid,
                (EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS),
                sizeof (EFI_RST_FEATURE_DATA),
                &RstFeaturesVariable
                );
}

/**
  Locks an instance of EFI_RST_FEATURE_DATA.
  Variable must exist.

  @retval EFI_STATUS Returns status of locking EFI_RST_FEATURE_DATA
**/
STATIC
EFI_STATUS
LockRstFeaturesVariable (
  VOID
  )
{
  EDKII_VARIABLE_LOCK_PROTOCOL  *VariableLockProtocol;
  EFI_STATUS  Status;

  Status = gBS->LocateProtocol (&gEdkiiVariableLockProtocolGuid, NULL, (VOID **) &VariableLockProtocol);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Error: Failed to locate VariableLockProtocol.\n"));
  } else {

    Status = VariableLockProtocol->RequestToLock (VariableLockProtocol, EFI_RST_FEATURE_VARIABLE_NAME, &gEfiRstFeaturesVariableGuid);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Error: Failed to lock RstFeaturesVariable \n"));
    }
  }
  return Status;
}

/**
  Install EFI_RST_FEATURE_DATA variable

  @param[in] SaSetup     Sa Setup

  @retval EFI_STATUS  Return status of installing EFI_RST_FEATURE_DATA
**/
STATIC
EFI_STATUS
InstallRstFeaturesVariable (
  SA_SETUP   *SaSetup
  )
{
  EFI_STATUS   Status;

  Status = EFI_UNSUPPORTED;

  //
  // If VMD is enabled install RST features variable. Return EFI_UNSUPPORTED if not.
  //
  if (SaSetup->VmdEnable) {
    Status = CreateRstFeaturesVariable (SaSetup);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Error: Failed to create RstFeaturesVariable\n"));
      return Status;
    } else {
      Status = LockRstFeaturesVariable ();

      if (!EFI_ERROR (Status)) {
        DEBUG ((DEBUG_INFO, "RstFeaturesVariable locked successfully\n"));
        return EFI_SUCCESS;
      }
    }
  }

  return Status;
}

/**
  Entry point for RST UEFI driver support driver. The point
  of this driver is to provide all dependencies for the RST
  driver.

  @param[in] ImageHandle  Handle for this image
  @param[in] SystemTable  Pointer to system table

  @return Status of the driver dispatch.
**/
EFI_STATUS
EFIAPI
RstUefiDriverSupportEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;
  PCH_SETUP   PchSetup;
  SA_SETUP    SaSetup;
  UINTN       Size;
  UINT32      PchSetupAttributes;
  UINT32      SaSetupAttributes;
  EFI_EVENT   Event;
  VOID        *Registration;

  Status = EFI_SUCCESS;

  Size = sizeof (SA_SETUP);
  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &SaSetupAttributes,
                  &Size,
                  &SaSetup
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Error: VMD Setup variable is not found \n"));
    return Status;
  }

  //
  // Install/Update Rst features Variable
  //
  InstallRstFeaturesVariable (&SaSetup);

  Size = sizeof (PCH_SETUP);
  Status = gRT->GetVariable (
                  L"PchSetup",
                  &gPchSetupVariableGuid,
                  &PchSetupAttributes,
                  &Size,
                  &PchSetup
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to fetch PCH_SETUP\n"));
    return Status;
  }

  //
  // Create event to check Rst Status Protocol
  //
  gBS->CreateEvent (
        EVT_NOTIFY_SIGNAL,
        TPL_CALLBACK,
        OnAllProtocolsInstalledRstStatusProtocolCallBack,
        NULL,
        &Event
        );
  gBS->RegisterProtocolNotify (
        &gBdsAllDriversConnectedProtocolGuid,
        Event,
        &Registration
        );

  return InstallLegacyDriverDisabledProtocol (&PchSetup);
}
