//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file TbtSetupHook.c
    Provide functions for Thunderbolt setup page.

**/

#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <SetupVariable.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <DTbtDefinition.h>
//AMI_OVERRIDE_START >>> EIP388095 : Reduce override DxeTbtCommonDefinition.h
#include <Library/HobLib.h>
#include <DTbtInfoHob.h>
//AMI_OVERRIDE_END <<< EIP388095 : Reduce override DxeTbtCommonDefinition.h

STATIC SA_SETUP              gPreviousSaSetup;
STATIC SETUP_DATA            gPreviousSetupData;
STATIC BOOLEAN               gIsSetupDataValid = FALSE;
STATIC BOOLEAN               gIsLoadDefault    = FALSE;

/**
  This function is a hook called when TSE determines
  that it has to load the boot options in the boot
  order. This function is available as ELINK.

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
TbtSetupEnterHook (
  VOID
  )
{
  EFI_STATUS                    Status;
  EFI_STATUS                    SaStatus;
  UINTN                         VariableSize;
  EFI_GUID                      SetupVariableGuid = SETUP_GUID;

  VariableSize = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &SetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &gPreviousSetupData
                  );

  VariableSize = sizeof (SA_SETUP);
  SaStatus = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &gPreviousSaSetup
                  );

  if (!EFI_ERROR (Status) || !EFI_ERROR (SaStatus)) {
    gIsSetupDataValid = TRUE;
  }
}

/**
  Callback function to load default config

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
TbtSetupLoadDefaultHook (
  VOID
  )
{
  if (!gIsSetupDataValid) {
    return;
  }

  gIsLoadDefault = TRUE;
}

/**
  This function is a hook called after some control
  modified in the setup utility by user. This
  function is available as ELINK.

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
TbtSetupResetHook (
  VOID
  )
{
  EFI_STATUS                    Status;
  UINTN                         VariableSize;
  EFI_GUID                      SetupVariableGuid = SETUP_GUID;
  SA_SETUP                      CurrentSaSetup;
  SETUP_DATA                    CurrentSetupData;
  UINT8                         DTbtIndex = 0;
  UINT8                         RpSelected = 0;
  UINT32                        SaVariableAttribute;
  UINT32                        VariableAttribute;
//AMI_OVERRIDE_START >>> EIP388095 : Reduce override DxeTbtCommonDefinition.h
  DTBT_INFO_HOB                 *DTbtInfoHob = NULL;
//AMI_OVERRIDE_END <<< EIP388095 : Reduce override DxeTbtCommonDefinition.h

  if (!gIsLoadDefault) {
    return;
  }

  VariableSize = sizeof(SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &SetupVariableGuid,
                  &VariableAttribute,
                  &VariableSize,
                  &CurrentSetupData
                  );
  if (EFI_ERROR (Status)) {
    return;
  }

  VariableSize = sizeof(SA_SETUP);
  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &SaVariableAttribute,
                  &VariableSize,
                  &CurrentSaSetup
                  );
  if (EFI_ERROR (Status)) {
    return;
  }
//AMI_OVERRIDE_START >>> EIP388095 : Reduce override DxeTbtCommonDefinition.h
  DTbtInfoHob = (DTBT_INFO_HOB *) GetFirstGuidHob (&gDTbtInfoHobGuid);
  if (DTbtInfoHob == NULL) {
    return;
  }
//AMI_OVERRIDE_END <<< EIP388095 : Reduce override DxeTbtCommonDefinition.h

  if (CurrentSetupData.DiscreteTbtSupport == 1) {
    CurrentSetupData.PciExpNative = 0;
    CurrentSetupData.Rtd3Support  = 0;

    for (DTbtIndex = 0; DTbtIndex < MAX_DTBT_CONTROLLER_NUMBER; DTbtIndex++) {
      if (CurrentSetupData.DTbtController[DTbtIndex] == 0) {
//AMI_OVERRIDE_START >>> EIP370776 : Add IO resource assigned for detachable graphic attached
        CurrentSetupData.DTbtPcieIoRsvd[DTbtIndex] = 0;   //DTBT Host Disabled
//AMI_OVERRIDE_END <<< EIP370776 : Add IO resource assigned for detachable graphic attached
        continue;
      }

      //
      // Set PCIe resource
      //
      if (CurrentSetupData.DTbthostRouterPortNumber[DTbtIndex] == 2) {
        CurrentSetupData.DTbtPcieExtraBusRsvd[DTbtIndex]   = 106;
        CurrentSetupData.DTbtPcieMemRsvd[DTbtIndex]        = 737;
        CurrentSetupData.DTbtPcieMemAddrRngMax[DTbtIndex]  = 26;
        CurrentSetupData.DTbtPciePMemRsvd[DTbtIndex]       = 1184;
        CurrentSetupData.DTbtPciePMemAddrRngMax[DTbtIndex] = 28;
      } else {
        CurrentSetupData.DTbtPcieExtraBusRsvd[DTbtIndex]   = 56;
        CurrentSetupData.DTbtPcieMemRsvd[DTbtIndex]        = 353;
        CurrentSetupData.DTbtPcieMemAddrRngMax[DTbtIndex]  = 26;
        CurrentSetupData.DTbtPciePMemRsvd[DTbtIndex]       = 544;
        CurrentSetupData.DTbtPciePMemAddrRngMax[DTbtIndex] = 28;
      }

      //
      // Enable PCIe HPE & Set Max Payload Size
      //
//AMI_OVERRIDE_START >>> EIP388095 : Reduce override DxeTbtCommonDefinition.h
      RpSelected = DTbtInfoHob->DTbtControllerConfig[DTbtIndex].PcieRpNumber - 1;
      if (DTbtInfoHob->DTbtControllerConfig[DTbtIndex].Type == TYPE_PEG) {
//AMI_OVERRIDE_END <<< EIP388095 : Reduce override DxeTbtCommonDefinition.h
        CurrentSaSetup.PegRootPortHPE[RpSelected] = 1;
        CurrentSaSetup.PegMaxPayload[RpSelected]  = 0;
        if (RpSelected == 0) {
          CurrentSaSetup.Peg0Enable               = 1;
          CurrentSaSetup.Peg0PowerDownUnusedLanes = 0;
        } else if (RpSelected == 1) {
          CurrentSaSetup.Peg1Enable               = 1;
          CurrentSaSetup.Peg1PowerDownUnusedLanes = 0;
        } else if (RpSelected == 2) {
          CurrentSaSetup.Peg2Enable               = 1;
          CurrentSaSetup.Peg2PowerDownUnusedLanes = 0;
        } else if (RpSelected == 3) {
          CurrentSaSetup.Peg3Enable               = 1;
          CurrentSaSetup.Peg3PowerDownUnusedLanes = 0;
        }
//AMI_OVERRIDE_START >>> EIP388095 : Reduce override DxeTbtCommonDefinition.h
      } else if (DTbtInfoHob->DTbtControllerConfig[DTbtIndex].Type == TYPE_PCH) {
//AMI_OVERRIDE_END <<< EIP388095 : Reduce override DxeTbtCommonDefinition.h
        CurrentSaSetup.PcieRootPortHPE[RpSelected] = 1;
      }

//AMI_OVERRIDE_START >>> EIP370776 : Add IO resource assigned for detachable graphic attached
      if (CurrentSetupData.TbtBootOn == 1) {
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
        if (CurrentSetupData.CsmSupport == 1) {
          //
          // HR Port Count
          //
          if (CurrentSetupData.DTbthostRouterPortNumber[DTbtIndex] == 2) {
            CurrentSetupData.DTbtPcieIoRsvd[DTbtIndex] = 8; //TBT Host 2 Ports
          } else if (CurrentSetupData.DTbthostRouterPortNumber[DTbtIndex] == 1) {
            CurrentSetupData.DTbtPcieIoRsvd[DTbtIndex] = 4; //TBT Host 1 Port
          }
        } else {
          CurrentSetupData.DTbtPcieIoRsvd[DTbtIndex] = 0;     //CSM Disabled
        }
#endif
      } else {
        CurrentSetupData.DTbtPcieIoRsvd[DTbtIndex] = 0;       //Boot On Disabled
      }
//AMI_OVERRIDE_END <<< EIP370776 : Add IO resource assigned for detachable graphic attached

    }
  }

  VariableSize = sizeof(SETUP_DATA);
  Status = gRT->SetVariable (
                  L"Setup",
                  &SetupVariableGuid,
                  VariableAttribute,
                  VariableSize,
                  &CurrentSetupData
                  );

  VariableSize = sizeof(SA_SETUP);
  Status = gRT->SetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  SaVariableAttribute,
                  VariableSize,
                  &CurrentSaSetup
                  );
}
