/** @file
  Thunderbolt(TM) Setup Rountines.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2010 - 2020 Intel Corporation.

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

#include <Library/HiiLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include "Base.h"
#include <Library/PciSegmentLib.h>
#include <SetupPrivate.h>
#include <TcssInfo.h>
#include <PcieRegs.h>
#include "PlatformBoardId.h"
#include <DTbtInfoHob.h>
#include <Library/TbtCommonLib.h>
#include <Library/DTbtCommonLib.h>
#include <Guid/HobList.h>
#include <Library/TimerLib.h>
#include <Library/PcdLib.h>
#include <Library/DxeTbtSecurityLib.h>
#include "DiscreteTbtResourcesInitValues.h"

// AMI_OVERRIDE_START >>> For AMI setup variable
#include "AmiSetupPrivate.h"
// AMI_OVERRIDE_END <<< For AMI setup variable

#define LTSSM_FSM_RESTORE 0xC74

GLOBAL_REMOVE_IF_UNREFERENCED DTBT_INFO_HOB   *gDTbtInfoHob = NULL;
GLOBAL_REMOVE_IF_UNREFERENCED BOOLEAN         Entry = FALSE;

//AMI_OVERRIDE_START
//
// WARNING:
// AMI TBT doesn't use Intel such this hardcoding settings, so this function is not required
// AMI TBT use Thunderbolt.sdl for customers to dynamically select the PCIe root port
//
#if 0
EFI_STATUS
EFIAPI
DTbtTypeCallBackFunction(
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
  )
{
  SETUP_DATA                  *SetupData;
  SA_SETUP                    *SaSetup;
  UINTN                       VarSize;
  EFI_STATUS                  Status;
  BOOLEAN                     SaveOnExit;
  EFI_STRING                  SaRequestString;
  UINT8                       Rootportselected;
  UINT8                       Index;

  Status                  = EFI_SUCCESS;
  SaveOnExit              = FALSE;
  SaRequestString         = NULL;
  Rootportselected        = 0;

  DEBUG ((DEBUG_INFO, "DTbtTypeCallBackFunction \n"));

  Status = EfiGetSystemConfigurationTable (&gEfiHobListGuid, (VOID **) &gDTbtInfoHob);
  if (!EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "Searching Thunderbolt(TM) information Hob... \n"));
    gDTbtInfoHob = GetNextGuidHob (&gDTbtInfoHobGuid, gDTbtInfoHob);
  }

  if (gDTbtInfoHob == NULL) {
    DEBUG ((DEBUG_INFO, "Thunderbolt(TM) information Hob is NULL \n"));
    return EFI_UNSUPPORTED;
  }


  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED)
    return EFI_UNSUPPORTED;

  if (Action == EFI_BROWSER_ACTION_CHANGING)
    return EFI_SUCCESS;

  if ((Value == NULL) || (ActionRequest == NULL))
    return EFI_INVALID_PARAMETER;

  VarSize = sizeof (SETUP_DATA);
  SetupData = AllocatePool (VarSize);
  ASSERT(SetupData != NULL);
  if (SetupData == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (SA_SETUP);
  SaSetup = AllocatePool (VarSize);
  ASSERT (SaSetup != NULL);
  if (SaSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);


  IoWrite16(0x80, (UINT16)KeyValue);

  DEBUG ((DEBUG_INFO, "Discrete Thunderbolt(TM) Type Selection call back actions begin with key value = %d\n",KeyValue));

  switch (KeyValue) {
    case KEY_DTBT_CONTROLLER_TYPE_0:
    case KEY_DTBT_CONTROLLER_TYPE_1:
    case KEY_DTBT_CONTROLLER_TYPE_2:
    case KEY_DTBT_CONTROLLER_TYPE_3:
      DEBUG ((DEBUG_INFO, "Discrete KEY_TBT_CONTROLLER_TYPE_0 / KEY_TBT_CONTROLLER_TYPE_1 / KEY_TBT_CONTROLLER_TYPE_2 / KEY_TBT_CONTROLLER_TYPE_3 CallBack  \n"));
      for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
        if (SetupData->DTbtController[Index] != 0x01) {
          continue;
        }
// TODO: Create and Use SETUP option to select PEG Rootport. Default Should be RP 0.
        Rootportselected = 0; // Currently Only PEG 0 PORT is supported. Later It should be dependent on setup question.
        if (SetupData->DTbtControllerType[Index] == 0x01) {
          continue;
        } else if (SetupData->DTbtControllerType[Index] == 0x02) {
          if (SetupData->DiscreteTbtSupport == 1) {
            SaSetup->PegRootPortHPE[Rootportselected] = 1;
            SaSetup->PegMaxPayload[Rootportselected] = 0;
            if (Rootportselected == 0) {
              SaSetup->Peg0Enable = 1;
              SaSetup->Peg0PowerDownUnusedLanes = 0;
            } else if (Rootportselected == 1) {
              SaSetup->Peg1Enable = 1;
              SaSetup->Peg1PowerDownUnusedLanes = 0;
            } else if (Rootportselected == 2) {
              SaSetup->Peg2Enable = 1;
              SaSetup->Peg2PowerDownUnusedLanes = 0;
            } else if (Rootportselected == 3) {
              SaSetup->Peg3Enable = 1;
              SaSetup->Peg3PowerDownUnusedLanes = 0;
            }
          } else {
            SaSetup->PegRootPortHPE[Rootportselected] = 0;
            SaSetup->PegMaxPayload[Rootportselected] = 1;
            if (Rootportselected == 0) {
              SaSetup->Peg0Enable = 0;
              SaSetup->Peg0PowerDownUnusedLanes = 1;
            } else if (Rootportselected == 1) {
              SaSetup->Peg1Enable = 0;
              SaSetup->Peg1PowerDownUnusedLanes = 1;
            } else if (Rootportselected == 2) {
              SaSetup->Peg2Enable = 0;
              SaSetup->Peg2PowerDownUnusedLanes = 1;
            } else if (Rootportselected == 3) {
              SaSetup->Peg3Enable = 0;
              SaSetup->Peg3PowerDownUnusedLanes = 1;
            }
          }
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg0Enable), sizeof (SaSetup->Peg0Enable));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg1Enable), sizeof (SaSetup->Peg1Enable));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg2Enable), sizeof (SaSetup->Peg2Enable));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg3Enable), sizeof (SaSetup->Peg3Enable));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, PegRootPortHPE[Rootportselected]), sizeof (SaSetup->PegRootPortHPE[Index]));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, PegMaxPayload[Rootportselected]), sizeof (SaSetup->PegMaxPayload[Index]));
          SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg0PowerDownUnusedLanes), sizeof (SaSetup->Peg0PowerDownUnusedLanes));
        }
      }
      break;

    default:
      FreePool (SaSetup);
      FreePool (SetupData);
      return EFI_SUCCESS;
  }// End of Switch Case

  DEBUG ((DEBUG_INFO, "Discrete Thunderbolt(TM) Type setting call back - HiiSetBrowserData begin \n"));

  if (SaRequestString != NULL) {
    VarSize = sizeof (SA_SETUP);
    if (!HiiSetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup, SaRequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (SaRequestString);
  }
  DEBUG ((DEBUG_INFO, "Discrete Thunderbolt(TM) Type setting call back - HiiSetBrowserData end \n"));
  FreePool (SaSetup);
  FreePool (SetupData);

  *ActionRequest = EFI_BROWSER_ACTION_REQUEST_NONE;
  if (SaveOnExit)
    *ActionRequest = EFI_BROWSER_ACTION_REQUEST_SUBMIT;

  DEBUG ((DEBUG_INFO, "Discrete Thunderbolt(TM) Type setting call back actions end \n"));

  return EFI_SUCCESS;
}
#endif
//AMI_OVERRIDE_END

/**
Set Security Level.

@param[in] SetupData   Setup variable data.

@retval Return security level.
**/
UINT8
EFIAPI
SetSecuritylevel (
  SETUP_DATA      *SetupData
)
{
  UINT8                       SecurityMode;
  UINT8                       ReturnStatus;

  DEBUG ((DEBUG_INFO, "SetSecuritylevel\n"));

  SecurityMode = 0;

  ReturnStatus = GetSetSecurityMode (SetupData->Gpio3ForcePwrDly,
                   SetupData->DisablePcieTunnelingOverUsb4,
                   SetupData->Gpio3ForcePwr,
                   SetupData->DTbtController,
                   MAX_DTBT_CONTROLLER_NUMBER,
                   SET_TBT_SECURITY_MODE
                   );

  if (ReturnStatus != 0xFF) {
    SecurityMode = SetupData->DisablePcieTunnelingOverUsb4;
  }

  return SecurityMode;
}

/**
Sync thunderbolt security level

@param[in] SetupData   Setup variable data.
**/
VOID
CheckTbtPcieTunnelingOverUsb4Status (
  SETUP_DATA      *SetupData
)
{
  if (SetupData->CurrentSecurityMode == SetupData->DisablePcieTunnelingOverUsb4) {
    return;
  }

  SetupData->CurrentSecurityMode = SetSecuritylevel (SetupData);
}

EFI_STATUS
EFIAPI
TbtFormCallBackFunction (
//AMI_OVERRIDE_START >>> EIP370013 : Modify TBT setup to AMI setup style
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  AMI_HII_CALLBACK_PARAMETERS   *CallbackValues
#endif
//AMI_OVERRIDE_END <<< EIP370013 : Modify TBT setup to AMI setup style
  )
{
  SA_SETUP                    *SaSetup;
  PCH_SETUP                   *PchSetup;
  SETUP_DATA                  *SetupData;
  UINTN                       VarSize;
  EFI_STATUS                  Status;
  BOOLEAN                     SaveOnExit;
  EFI_STRING                  RequestString;
  EFI_STRING                  SaRequestString;
  EFI_STRING                  PchRequestString;
  UINT8                       Rootportselected;
  UINT8                       Index;
//AMI_OVERRIDE_START >>> EIP370013 : Modify TBT setup to AMI setup style
  EFI_BROWSER_ACTION          Action;
  EFI_QUESTION_ID             KeyValue;
  EFI_IFR_TYPE_VALUE          *Value;
  EFI_BROWSER_ACTION_REQUEST  *ActionRequest;

  Action                  = CallbackValues->Action;
  KeyValue                = CallbackValues->QuestionId;
  Value                   = CallbackValues->Value;
  ActionRequest           = CallbackValues->ActionRequest;
//AMI_OVERRIDE_END <<< EIP370013 : Modify TBT setup to AMI setup style

  Status                  = EFI_SUCCESS;
  SaveOnExit              = FALSE;
  RequestString           = NULL;
  SaRequestString         = NULL;
  PchRequestString        = NULL;
  Rootportselected        = 0;

  DEBUG ((DEBUG_INFO, "TbtFormCallBackFunction \n"));

//AMI_OVERRIDE_START >>> we should check Action before HiiGetBrowserData.
  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
    return EFI_UNSUPPORTED;
  }
   if (Action == EFI_BROWSER_ACTION_CHANGING) {
    return EFI_SUCCESS;
  }
   if ((Value == NULL) || (ActionRequest == NULL)) {
    return EFI_INVALID_PARAMETER;
  }
//AMI_OVERRIDE_END <<< we should check Action before HiiGetBrowserData.
  
  VarSize = sizeof (SETUP_DATA);
  SetupData = AllocatePool (VarSize);
  ASSERT (SetupData != NULL);
  if (SetupData == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  if (Action == EFI_BROWSER_ACTION_FORM_CLOSE) {
    if (SetupData->DiscreteTbtSupport == 1) {
      CheckTbtPcieTunnelingOverUsb4Status (SetupData);
      Status = HiiSetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData, NULL);
      ASSERT_EFI_ERROR (Status);
    }
  }

//AMI_OVERRIDE_START >>> we should check Action before HiiGetBrowserData.
#if 0
  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
    return EFI_UNSUPPORTED;
  }

  if (Action == EFI_BROWSER_ACTION_CHANGING) {
    return EFI_SUCCESS;
  }

  if ((Value == NULL) || (ActionRequest == NULL)) {
    return EFI_INVALID_PARAMETER;
  }
#endif
//AMI_OVERRIDE_END <<< we should check Action before HiiGetBrowserData.

  VarSize = sizeof (SA_SETUP);
  SaSetup = AllocatePool (VarSize);
  ASSERT (SaSetup != NULL);
  if (SaSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (PCH_SETUP);
  PchSetup = AllocatePool (VarSize);
  ASSERT (PchSetup != NULL);
  if (PchSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gPchSetupVariableGuid, L"PchSetup", VarSize, (UINT8 *) PchSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  IoWrite16(0x80, (UINT16)KeyValue);

  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back actions begin \n"));

  switch (KeyValue) {
    case KEY_DTBT_SUPPORT:
      DEBUG ((DEBUG_INFO, "KEY_TBT_SUPPORT CallBack \n"));
      if (SetupData->DiscreteTbtSupport == 1) {
        SetupData->Rtd3Support = 1;
        SetupData->DTbtController[0] = 1;
        RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, Rtd3Support), sizeof (SetupData->Rtd3Support));
      } else {
        SetupData->TbtUsbOn = 0;
        SetupData->TbtBootOn = 0;
        SetupData->PciExpNative = 1;
        SetupData->DTbtController[0] = 0;
        RequestString   = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, TbtUsbOn), sizeof (SetupData->TbtUsbOn));
        RequestString   = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, TbtBootOn), sizeof (SetupData->TbtBootOn));
      }
      RequestString   = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, PciExpNative), sizeof (SetupData->PciExpNative));
      RequestString   = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtController[0]), sizeof (SetupData->DTbtController[0]));
    case KEY_DTBT_CONTROLLER0:
    case KEY_DTBT_CONTROLLER1:
// AMI_OVERRIDE_START >>> Build Error RC had not used in HFR file.
#if 0
    case KEY_DTBT_CONTROLLER2:
    case KEY_DTBT_CONTROLLER3:
#endif
// AMI_OVERRIDE_END <<< Build Error RC had not used in HFR file.
      DEBUG ((DEBUG_INFO, " KEY_TBT_CONTROLLER0 / KEY_TBT_CONTROLLER1 / KEY_TBT_CONTROLLER2 / KEY_TBT_CONTROLLER3 CallBack  \n"));
      Status = EfiGetSystemConfigurationTable (&gEfiHobListGuid, (VOID **) &gDTbtInfoHob);
      if (!EFI_ERROR (Status)) {
        DEBUG ((DEBUG_INFO, "Searching Thunderbolt(TM) information Hob... \n"));
        gDTbtInfoHob = GetNextGuidHob (&gDTbtInfoHobGuid, gDTbtInfoHob);
      }
      if (gDTbtInfoHob != NULL) {
        for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
          if (SetupData->DTbtController[Index] == 0x01) {
              Rootportselected = (gDTbtInfoHob->DTbtControllerConfig[Index].PcieRpNumber - 1);
          }
          if (gDTbtInfoHob->DTbtControllerConfig[Index].Type == 0x01) {
            //
            //if PCH-Rootport is supported for TBT, check for the Port which is selected
            //
            if (SetupData->DiscreteTbtSupport == 1) {
              PchSetup->PcieRootPortHPE[Rootportselected] = 1;
            } else {
              PchSetup->PcieRootPortHPE[Rootportselected] = 0;
            }
            PchRequestString = HiiConstructRequestString (PchRequestString, OFFSET_OF (PCH_SETUP, PcieRootPortHPE[Rootportselected]), sizeof (PchSetup->PcieRootPortHPE[Rootportselected]));
          } else if (gDTbtInfoHob->DTbtControllerConfig[Index].Type == 0x02) {
            if (SetupData->DiscreteTbtSupport == 1) {
              SaSetup->PegRootPortHPE[Rootportselected] = 1;
              SaSetup->PegMaxPayload[Rootportselected] = 0;
              if (Rootportselected == 0) {
                SaSetup->Peg0Enable = 1;
                SaSetup->Peg0PowerDownUnusedLanes = 0;
              } else if (Rootportselected == 1) {
                SaSetup->Peg1Enable = 1;
                SaSetup->Peg1PowerDownUnusedLanes = 0;
              } else if (Rootportselected == 2) {
                SaSetup->Peg2Enable = 1;
                SaSetup->Peg2PowerDownUnusedLanes = 0;
              } else if (Rootportselected == 3) {
                SaSetup->Peg3Enable = 1;
                SaSetup->Peg3PowerDownUnusedLanes = 0;
              }
            } else {
              SaSetup->PegRootPortHPE[Rootportselected] = 0;
              SaSetup->PegMaxPayload[Rootportselected] = 1;
              if (Rootportselected == 0) {
                SaSetup->Peg0Enable = 0;
                SaSetup->Peg0PowerDownUnusedLanes = 1;
              } else if (Rootportselected == 1) {
                SaSetup->Peg1Enable = 0;
                SaSetup->Peg1PowerDownUnusedLanes = 1;
              } else if (Rootportselected == 2) {
                SaSetup->Peg2Enable = 0;
                SaSetup->Peg2PowerDownUnusedLanes = 1;
              } else if (Rootportselected == 3) {
                SaSetup->Peg3Enable = 0;
                SaSetup->Peg3PowerDownUnusedLanes = 1;
              }
            }
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg0Enable), sizeof (SaSetup->Peg0Enable));
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg1Enable), sizeof (SaSetup->Peg1Enable));
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg2Enable), sizeof (SaSetup->Peg2Enable));
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg3Enable), sizeof (SaSetup->Peg3Enable));
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, PegRootPortHPE[Rootportselected]), sizeof (SaSetup->PegRootPortHPE[Index]));
            SaRequestString = HiiConstructRequestString (SaRequestString, OFFSET_OF (SA_SETUP, Peg0PowerDownUnusedLanes), sizeof (SaSetup->Peg0PowerDownUnusedLanes));
          }
        }
      }
    break;

   case KEY_DTBT_CONTROLLER0_HOSTROUTER:
     DEBUG ((DEBUG_INFO, "KEY_TBT_HOSTROUTER 0 CallBack \n"));
     //
     //As per the Bios implementation Guide
     //(Table 2.3: Host Router resource allocation/reservation scheme) ,
     //we need to allocate enough  resources based on Host router type
     //one port or two port
     //
     if (SetupData->DTbthostRouterPortNumber[0] == 2) {
       SetupData->DTbtPcieExtraBusRsvd[0] = DTBT_PCIE_EXTRA_BUS_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPcieMemRsvd[0] = DTBT_PCIE_MEM_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPcieMemAddrRngMax[0] = DTBT_PCIE_MEM_ADDRRNGMAX_TWO_PORT_DEFAULT;
       SetupData->DTbtPciePMemRsvd[0] = DTBT_PCIE_PMEM_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPciePMemAddrRngMax[0] = DTBT_PCIE_PMEM_ADDRRNGMAX_TWO_PORT_DEFAULT;
     } else {
       SetupData->DTbtPcieExtraBusRsvd[0] = DTBT_PCIE_EXTRA_BUS_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPcieMemRsvd[0] = DTBT_PCIE_MEM_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPcieMemAddrRngMax[0] = DTBT_PCIE_MEM_ADDRRNGMAX_ONE_PORT_DEFAULT;
       SetupData->DTbtPciePMemRsvd[0] = DTBT_PCIE_PMEM_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPciePMemAddrRngMax[0] = DTBT_PCIE_PMEM_ADDRRNGMAX_ONE_PORT_DEFAULT;
     }
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieExtraBusRsvd[0]), sizeof (SetupData->DTbtPcieExtraBusRsvd[0]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieMemRsvd[0]), sizeof (SetupData->DTbtPcieMemRsvd[0]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieMemAddrRngMax[0]), sizeof (SetupData->DTbtPcieMemAddrRngMax[0]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPciePMemRsvd[0]), sizeof (SetupData->DTbtPciePMemRsvd[0]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPciePMemAddrRngMax[0]), sizeof (SetupData->DTbtPciePMemAddrRngMax[0]));

   break;
   case KEY_DTBT_CONTROLLER1_HOSTROUTER:
   //case KEY_DTBT_CONTROLLER2_HOSTROUTER:
   //case KEY_DTBT_CONTROLLER3_HOSTROUTER:
     DEBUG ((DEBUG_INFO, "KEY_TBT_HOSTROUTER 1 CallBack \n"));
     //
     //As per the Bios implementation Guide
     //(Table 2.3: Host Router resource allocation/reservation scheme) ,
     //we need to allocate enough  resources based on Host router type
     //one port or two port
     //
     if (SetupData->DTbthostRouterPortNumber[1] == 2) {
       SetupData->DTbtPcieExtraBusRsvd[1] = DTBT_PCIE_EXTRA_BUS_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPcieMemRsvd[1] = DTBT_PCIE_MEM_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPcieMemAddrRngMax[1] = DTBT_PCIE_MEM_ADDRRNGMAX_TWO_PORT_DEFAULT;
       SetupData->DTbtPciePMemRsvd[1] = DTBT_PCIE_PMEM_RSVD_TWO_PORT_DEFAULT;
       SetupData->DTbtPciePMemAddrRngMax[1] = DTBT_PCIE_PMEM_ADDRRNGMAX_TWO_PORT_DEFAULT;
     } else {
       SetupData->DTbtPcieExtraBusRsvd[1] = DTBT_PCIE_EXTRA_BUS_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPcieMemRsvd[1] = DTBT_PCIE_MEM_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPcieMemAddrRngMax[1] = DTBT_PCIE_MEM_ADDRRNGMAX_ONE_PORT_DEFAULT;
       SetupData->DTbtPciePMemRsvd[1] = DTBT_PCIE_PMEM_RSVD_ONE_PORT_DEFAULT;
       SetupData->DTbtPciePMemAddrRngMax[1] = DTBT_PCIE_PMEM_ADDRRNGMAX_ONE_PORT_DEFAULT;
     }
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieExtraBusRsvd[1]), sizeof (SetupData->DTbtPcieExtraBusRsvd[1]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieMemRsvd[1]), sizeof (SetupData->DTbtPcieMemRsvd[1]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPcieMemAddrRngMax[1]), sizeof (SetupData->DTbtPcieMemAddrRngMax[1]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPciePMemRsvd[1]), sizeof (SetupData->DTbtPciePMemRsvd[1]));
     RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtPciePMemAddrRngMax[1]), sizeof (SetupData->DTbtPciePMemAddrRngMax[1]));

   break;
// AMI_OVERRIDE_START >>> not use       
#if 0  
    case TBT_SECURITY_LEVEL_KEY:
      break;
#endif    
// AMI_OVERRIDE_END <<< not use
    default:
      return EFI_SUCCESS;
  }

  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back - HiiSetBrowserData begin \n"));
  if (RequestString != NULL) {
    VarSize = sizeof (SETUP_DATA);
    if (!HiiSetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData, RequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (RequestString);
  }
  if (SaRequestString != NULL) {
    VarSize = sizeof (SA_SETUP);
    if (!HiiSetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup, SaRequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (SaRequestString);
  }
  if (PchRequestString != NULL) {
    VarSize = sizeof (PCH_SETUP);
    if (!HiiSetBrowserData (&gPchSetupVariableGuid, L"PchSetup", VarSize, (UINT8 *) PchSetup, PchRequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (PchRequestString);
  }
  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back - HiiSetBrowserData end \n"));
  FreePool (SaSetup);
  FreePool (PchSetup);
  FreePool (SetupData);

  *ActionRequest = EFI_BROWSER_ACTION_REQUEST_NONE;
  if (SaveOnExit)
    *ActionRequest = EFI_BROWSER_ACTION_REQUEST_SUBMIT;

  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back actions end \n"));

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
TbtOsSelectorFormCallBackFunction (
//AMI_OVERRIDE_START >>> For AMI callback function
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  AMI_HII_CALLBACK_PARAMETERS   *CallbackValues
#endif
//AMI_OVERRIDE_END <<< For AMI callback function
  )
{
  SA_SETUP                   *SaSetup;
  PCH_SETUP                  *PchSetup;
  SETUP_DATA                 *SetupData;
  EFI_STRING                  RequestString;
  EFI_STRING                  SaRequestString;
  EFI_STRING                  PchRequestString;
  UINTN                       VarSize;
  EFI_STATUS                  Status;
  BOOLEAN                     SaveOnExit;
  UINT16                      DeviceId;
  UINT16                      CommandReg;
  UINT32                      Timeout;
  UINTN                       RpDev;
  UINTN                       RpFunc;
  UINT8                       HostRouterBus;
//AMI_OVERRIDE_START >>> Not use  
//  UINT32                      RegVal;
//AMI_OVERRIDE_END Not use
  UINT8                       Index;
//AMI_OVERRIDE_START >>> Not use
//  UINT64                      Tbt2Pcie;
//AMI_OVERRIDE_END <<< Not use
  volatile EFI_IFR_TYPE_VALUE lValue;
//AMI_OVERRIDE_START >>> For AMI callback function
  EFI_BROWSER_ACTION          Action;
  EFI_QUESTION_ID             KeyValue;
  EFI_IFR_TYPE_VALUE          *Value;
  EFI_BROWSER_ACTION_REQUEST  *ActionRequest;

  Action = CallbackValues->Action;
  KeyValue = CallbackValues->QuestionId;
  Value = CallbackValues->Value;
  ActionRequest = CallbackValues->ActionRequest;
//AMI_OVERRIDE_END <<< For AMI callback function

  Timeout = 50;
  SaveOnExit = FALSE;
  Status = EFI_SUCCESS;
  RequestString = NULL;
  SaRequestString = NULL;
  PchRequestString = NULL;

  DEBUG ((DEBUG_INFO, "TbtOsSelectorFormCallBackFunction \n"));
  if ((Value == NULL) || (ActionRequest == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  Status = EfiGetSystemConfigurationTable (&gEfiHobListGuid, (VOID **) &gDTbtInfoHob);
  if (!EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "Searching Thunderbolt(TM) information Hob... \n"));
    gDTbtInfoHob = GetNextGuidHob (&gDTbtInfoHobGuid, gDTbtInfoHob);
  }

  if (gDTbtInfoHob == NULL) {
    DEBUG ((DEBUG_INFO, "Thunderbolt(TM) information Hob is NULL \n"));
    return EFI_UNSUPPORTED;
  }

  VarSize = sizeof (SETUP_DATA);
  SetupData = AllocatePool (VarSize);
  ASSERT (SetupData != NULL);
  if (SetupData == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData)) {
    Status = EFI_NOT_FOUND;
  }
// AMI_OVERRIDE_START >>> Boot With NVRAM Destroyed Failed
#if 0
  ASSERT_EFI_ERROR (Status);
#else  
  if (EFI_ERROR (Status)) {
      return Status;
  }
#endif 
// AMI_OVERRIDE_END <<< Boot With NVRAM Destroyed Failed

  VarSize = sizeof (SA_SETUP);
  SaSetup = AllocatePool (VarSize);
  ASSERT (SaSetup != NULL);
  if (SaSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (PCH_SETUP);
  PchSetup = AllocatePool (VarSize);
  ASSERT (PchSetup != NULL);
  if (PchSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  if (!HiiGetBrowserData (&gPchSetupVariableGuid, L"PchSetup", VarSize, (UINT8 *) PchSetup)) {
    Status = EFI_NOT_FOUND;
  }
  ASSERT_EFI_ERROR (Status);

  lValue = *Value;

//AMI_OVERRIDE_START >>> EIP370013 : Modify TBT setup to AMI setup style
#if 0
  if (!Entry)
  {
    for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
      if (SetupData->DTbtController[Index] == 0x01) {
        Status = GetDTbtRpDevFun(gDTbtInfoHob->DTbtControllerConfig[Index].Type, gDTbtInfoHob->DTbtControllerConfig[Index].PcieRpNumber - 1, &RpDev, &RpFunc);
        ASSERT_EFI_ERROR (Status);
        HostRouterBus = PciSegmentRead8 (PCI_SEGMENT_LIB_ADDRESS (0, 0x00, (UINT32) RpDev, (UINT32) RpFunc, PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET));
        DEBUG((DEBUG_INFO, "TBT_US_BUS = 0x%x \n", HostRouterBus));
        DEBUG ((DEBUG_INFO, "TBT_OSSELECT_FORM_ID CallBack \n"));
        ForceDtbtPower (gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioPad, gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioLevel);
        gBS->Stall (SetupData->Gpio3ForcePwrDly * 1000);
        TbtSetPcie2TbtCommand (PCIE2TBT_GET_ENUMERATION_METHOD, FixedPcdGet16 (PcdDTbtToPcieRegister), FixedPcdGet16 (PcdPcieToDTbtRegister), 0x00, (UINT8) RpDev, (UINT8) RpFunc, TBT_5S_TIMEOUT);
        Tbt2Pcie = PCI_SEGMENT_LIB_ADDRESS (0, HostRouterBus, 0x00, 0x00, FixedPcdGet16 (PcdDTbtToPcieRegister));
        RegVal = PciSegmentRead32 (Tbt2Pcie);
        if (RegVal == 0) {
          SetupData->Win10Support = 0;
          SetupData->DTbtRtd3 = 0;
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, Win10Support), sizeof (SetupData->Win10Support));
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtRtd3), sizeof (SetupData->DTbtRtd3));
          DEBUG ((DEBUG_INFO, "TBT_OSSELECT_FORM_ID CallBack: No TBT RTD3 Support\n"));
        } else {
          SetupData->Win10Support = 2;
          SetupData->DTbtRtd3 = 1;
          SetupData->PepTcss = 1;
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, Win10Support), sizeof (SetupData->Win10Support));
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, DTbtRtd3), sizeof (SetupData->DTbtRtd3));
          RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, PepTcss), sizeof (SetupData->PepTcss));
          DEBUG ((DEBUG_INFO, "TBT_OSSELECT_FORM_ID CallBack:TBT RTD3 Enable\n"));
        }
        ForceDtbtPower (gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioPad, (!gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioLevel));
        gBS->Stall (SetupData->Gpio3ForcePwrDly * 1000);
        Entry = TRUE;
      }
    }
  }
#endif
//AMI_OVERRIDE_END <<< EIP370013 : Modify TBT setup to AMI setup style
  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED)
    return EFI_UNSUPPORTED;

  if (Action == EFI_BROWSER_ACTION_CHANGING)
    return EFI_SUCCESS;

  if ((Value == NULL) || (ActionRequest == NULL))
    return EFI_INVALID_PARAMETER;

  switch (KeyValue) {
    case KEY_TBT_OS_SELECTOR:
      DEBUG ((DEBUG_INFO, "KEY_TBT_OS_SELECTOR CallBack \n"));
      for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
        if (SetupData->DTbtController[Index] == 0) {
          continue;
        }
        ForceDtbtPower (gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioPad, gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioLevel);
        gBS->Stall (SetupData->Gpio3ForcePwrDly * 1000);
        Status = GetDTbtRpDevFun (gDTbtInfoHob->DTbtControllerConfig[Index].Type, gDTbtInfoHob->DTbtControllerConfig[Index].PcieRpNumber - 1, &RpDev, &RpFunc);
        ASSERT_EFI_ERROR (Status);
        HostRouterBus = PciSegmentRead8 (PCI_SEGMENT_LIB_ADDRESS (0, 0x00, (UINT32) RpDev, (UINT32) RpFunc, PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET));
        DEBUG ((DEBUG_INFO, "TBT_US_BUS = 0x%x \n", HostRouterBus));
        if (SetSecLevel (lValue.u8, FixedPcdGet16 (PcdDTbtToPcieRegister), FixedPcdGet16 (PcdPcieToDTbtRegister), HostRouterBus, 0, 0, PCIE2TBT_SET_SECURITY_LEVEL, TBT_5S_TIMEOUT)) {
          SetupData->Win10Support = lValue.u8;
          TbtSetPcie2TbtCommand (PCIE2TBT_POWER_CYCLE, FixedPcdGet16 (PcdDTbtToPcieRegister), FixedPcdGet16 (PcdPcieToDTbtRegister), 0x00, (UINT8) RpDev, (UINT8) RpFunc, TBT_5S_TIMEOUT);
          DeviceId = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS(0, HostRouterBus, 0x00, 0x00, 0) + PCI_DEVICE_ID_OFFSET);
          CommandReg = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS(0, HostRouterBus, 0x00, 0x00, 0) + PCI_COMMAND_OFFSET);
          while (Timeout-- > 0) {
            if (0xFFFF == CommandReg) {
              //
              // Device is not here return now
              //
              break;
            }
            gBS->Stall (100 * 1000);
          }
          SetupData->DTbtRtd3 = 0;
          SetupData->PepTcss = 0;

           Timeout = 50;
           while (Timeout-- > 0) {
             if (0xFFFF != CommandReg) {
               //
               // Device is not here return now
               //
               break;
            }
            gBS->Stall (100 * 1000);
          }

          if (SetupData->Win10Support == 0) {
            if (0xFFFF == DeviceId) {
              SetupData->PciExpNative = 0;
              RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SETUP_DATA, PciExpNative), sizeof (SetupData->PciExpNative));
              RequestString = HiiConstructRequestString (RequestString, OFFSET_OF(SETUP_DATA, PepTcss), sizeof (SetupData->PepTcss));
              SaveOnExit = TRUE;
            }
          } else if (SetupData->Win10Support == 2) {
            SetupData->DTbtRtd3 = 1;
            SetupData->PepTcss = 1;
            SaveOnExit = TRUE;
          }
        }
        ForceDtbtPower (gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioPad, (!gDTbtInfoHob->DTbtControllerConfig[Index].ForcePwrGpio.GpioLevel));
        gBS->Stall (SetupData->Gpio3ForcePwrDly * 1000);
      }
      break;
    default:
      return EFI_SUCCESS;
  }

  if (RequestString != NULL) {
    VarSize = sizeof (SETUP_DATA);
    if (!HiiSetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData, RequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (RequestString);
  }
  if (SaRequestString != NULL) {
    VarSize = sizeof (SA_SETUP);
    if (!HiiSetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup, SaRequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (SaRequestString);
  }
  if (PchRequestString != NULL) {
    VarSize = sizeof (PCH_SETUP);
    if (!HiiSetBrowserData (&gPchSetupVariableGuid, L"PchSetup", VarSize, (UINT8 *) PchSetup, PchRequestString)) {
      Status = EFI_NOT_FOUND;
    }
    ASSERT_EFI_ERROR (Status);
    FreePool (PchRequestString);
  }
  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back - HiiSetBrowserData end \n"));
  FreePool (SaSetup);
  FreePool (PchSetup);
  FreePool (SetupData);

  *ActionRequest = EFI_BROWSER_ACTION_REQUEST_NONE;
  if (SaveOnExit)
    *ActionRequest = EFI_BROWSER_ACTION_REQUEST_SUBMIT;

  DEBUG ((DEBUG_INFO, "Thunderbolt(TM) call back actions end \n"));

  return EFI_SUCCESS;
}

/**
  Get uncommitted Vtd  Browser status from BIOS setup menu to check Vtd availability

  @retval EFI_SUCCESS           Vt-d is available.
  @retval EFI_UNSUPPORTED       Vt-d is not available.
  @retval EFI_OUT_OF_RESOURCES  Do not have enough resources to get buffer.
**/
EFI_STATUS
GetVtdStatusfromBrowser (
  VOID
  )
{
  SETUP_VOLATILE_DATA         *SetupVolatileData;
  UINTN                       VarSize;
  EFI_STATUS                  Status;

  //
  // Initialization
  //
  SetupVolatileData           = NULL;
  Status                      = EFI_SUCCESS;

  //
  // Allocate memory for SetupVolatileData
  //
  VarSize = sizeof (SETUP_VOLATILE_DATA);
  SetupVolatileData = AllocateZeroPool (VarSize);

  if (SetupVolatileData == NULL) {
    DEBUG ((DEBUG_ERROR, "Allocate SetupVolatileData size fail\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Retrive uncommitted SetupVolatileData data from Browser
  //
  if (FALSE == HiiGetBrowserData (&gSetupVariableGuid, L"SetupVolatileData", VarSize, (UINT8 *) SetupVolatileData)) {
    DEBUG ((DEBUG_ERROR, "Not able to retrive SetupVolatileData\n"));
    Status = EFI_INVALID_PARAMETER;
    goto Exit;
  }

  //
  // Return VTd Support
  //
  if (SetupVolatileData->VTdAvailable == TRUE) {
    Status = EFI_SUCCESS;
  } else {
    Status = EFI_UNSUPPORTED;
  }

Exit:
  if (SetupVolatileData != NULL) {
    FreePool (SetupVolatileData);
  }
  return Status;
}


/**
  Get uncommitted Vtd TBT Base Security Browser value from BIOS setup menu

  @retval EFI_SUCCESS           TBT Base Security enable.
  @retval EFI_OUT_OF_RESOURCES  Do not have enough resources to get buffer.
  @retval EFI_UNSUPPORTED       TBT Base Security diable.
**/
EFI_STATUS
BaseSecurityGetBrowserValue (
  VOID
  )
{
  SETUP_DATA                  *SetupData;
  UINTN                       VarSize;
  EFI_STATUS                  Status;

  //
  // Initialization
  //
  SetupData = NULL;
  Status = EFI_SUCCESS;

  //
  // Allocate memory for SetupData
  //
  VarSize = sizeof (SETUP_DATA);
  SetupData = AllocateZeroPool (VarSize);
  if (SetupData == NULL) {
    DEBUG ((DEBUG_ERROR, "Failed to allocate SetupData size\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Retrive uncommitted SetupData data from Browser
  //
  if (FALSE == HiiGetBrowserData (&gSetupVariableGuid, L"Setup", VarSize, (UINT8 *) SetupData)) {
    DEBUG ((DEBUG_ERROR, "Failed to retrive SetupData\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  if (SetupData->TbtVtdBaseSecurity == FALSE) {
    Status = EFI_UNSUPPORTED;
  } else {
    Status = EFI_SUCCESS;
  }

Exit:
  if (SetupData != NULL) {
    FreePool (SetupData);
  }
  return Status;
}

/**
  Setup VTD Setup option value
  @param[in]  BOOLEAN Config

  @retval EFI_SUCCESS           Successfully disable Legacy USB.
  @retval EFI_OUT_OF_RESOURCES  Do not have enough resources to get buffer.
  @retval EFI_INVALID_PARAMETER Failed to disable Legacy USB.
  @retval EFI_UNSUPPORTED       Vt-d is not available.
**/
EFI_STATUS
SetVtdFromBrowser (
  IN BOOLEAN Config
  )
{
  SA_SETUP                    *SaSetup;
  UINTN                       VarSize;
  EFI_STATUS                  Status;
  EFI_STRING                  RequestString;

  //
  // Initialization
  //
  SaSetup = NULL;
  Status = EFI_SUCCESS;
  RequestString = NULL;

  if (GetVtdStatusfromBrowser() == EFI_UNSUPPORTED) {
    DEBUG ((DEBUG_ERROR, "Vtd Support is unavailable\n"));
    Status = EFI_UNSUPPORTED;
    goto Exit;
  }

  //
  // Allocate memory for SaSetup
  //
  VarSize = sizeof (SA_SETUP);
  SaSetup = AllocateZeroPool (VarSize);
  if (SaSetup == NULL) {
    DEBUG ((DEBUG_ERROR, "Failed to allocate SaSetup size\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Retrive uncommitted SaSetup data from Browser
  //
  if (FALSE == HiiGetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup)) {
    DEBUG ((DEBUG_ERROR, "Failed to retrive SaSetup\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Config Vtd Browser setup option
  //
  if (Config == TRUE) {
    SaSetup->EnableVtd = TRUE;
  } else {
    SaSetup->EnableVtd = FALSE;
  }

  RequestString = HiiConstructRequestString (RequestString, OFFSET_OF (SA_SETUP, EnableVtd), sizeof (SaSetup->EnableVtd));
  if (RequestString != NULL) {
    //
    // Pass changed uncommitted data back to Form Browser
    //
    VarSize = sizeof (SA_SETUP);
    if (FALSE == HiiSetBrowserData (&gSaSetupVariableGuid, L"SaSetup", VarSize, (UINT8 *) SaSetup, RequestString)) {
      DEBUG ((DEBUG_INFO, "Failed to config Vtd\n"));
      Status = EFI_INVALID_PARAMETER;
      goto Exit;
    }

    DEBUG ((DEBUG_INFO, "Successfully config Vtd\n"));
  }

Exit:
  if (RequestString != NULL) {
    FreePool (RequestString);
  }
  if (SaSetup != NULL) {
    FreePool (SaSetup);
  }

  return Status;
}



/**
  TBTSecurityCallBackFunction
  @param[in] This             Points to the EFI_HII_CONFIG_ACCESS_PROTOCOL.
  @param[in] Action           Specifies the type of action taken by the browser.
  @param[in] KeyValue         A unique value which is sent to the original exporting driver
                              so that it can identify the type of data to expect of data to expect.
  @param[in] Type             The type of value for the question.
  @param[in] Value            A pointer to the data being sent to the original exporting driver.

  @retval EFI_SUCCESS         The callback successfully handled the action
  @retval EFI_UNSUPPORTED     The specified action is not supported by the callback
  @retval EFI_INVALID_PARAMETER Failed to disable Legacy USB.
**/
EFI_STATUS
EFIAPI
TBTSecurityCallBackFunction (
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
  )
{
  SETUP_VOLATILE_DATA         *SetupVolatileData;
  UINTN                       VarSize;
  EFI_STATUS                  Status;
  UINT32                      SetupVolAttributes;

  //
  // Initialization
  //
  VarSize                     = 0;
  Status                      = EFI_SUCCESS;
  SetupVolatileData           = NULL;
  SetupVolAttributes          = 0;

  if (Action != EFI_BROWSER_ACTION_CHANGING && Action != EFI_BROWSER_ACTION_CHANGED) {
    return EFI_UNSUPPORTED;
  }

  if (Action == EFI_BROWSER_ACTION_CHANGING) {
    return EFI_SUCCESS;
  }

  if ((Value == NULL) || (ActionRequest == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  DEBUG ((DEBUG_INFO, "[TBT] TBTSecurityCallBackFunction START\n"));
  IoWrite16 (0x80, (UINT16)KeyValue);
  //
  // Allocate memory for SetupVolatileData
  //
  VarSize = sizeof (SETUP_VOLATILE_DATA);
  SetupVolatileData = AllocateZeroPool (VarSize);

  if (SetupVolatileData == NULL) {
    DEBUG ((DEBUG_ERROR, "Allocate SetupVolatileData size fail\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Retrive SetupVolatileData data from memory
  //
  Status = gRT->GetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    &SetupVolAttributes,
                    &VarSize,
                    SetupVolatileData
                    );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Not able to retrive SetupVolatileData from Nvram\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  //
  // Retrive uncommitted BaseSecurity data from Browser
  //
  if (BaseSecurityGetBrowserValue() == EFI_SUCCESS) {
    DEBUG ((DEBUG_INFO, "User enable TbtVtdBaseSecurity. Set and grayout options\n"));
    SetupVolatileData->TbtVtdBaseSecurityGrayOut = TRUE;
    //
    // Enable VTd from browser
    //
    SetVtdFromBrowser (TRUE);

  } else {
    DEBUG ((DEBUG_INFO, "User disable TbtVtdBaseSecurity\n"));
    SetupVolatileData->TbtVtdBaseSecurityGrayOut = FALSE;
  }

  //
  // Save SetupVolatileData data back to memory
  //
  Status = gRT->SetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    SetupVolAttributes,
                    VarSize,
                    SetupVolatileData
                    );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Not able to save SetupVolatileData\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

Exit:
  if (SetupVolatileData != NULL) {
    FreePool (SetupVolatileData);
  }

  DEBUG ((DEBUG_INFO, "[TBT] TBTSecurityCallBackFunction END\n"));
  return Status;
}

//AMI_OVERRIDE_START >>> EIP370013 : Modify TBT setup to AMI setup style
/**
  Init TBT Host option configuration.

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
InitTbtSetupRpEn (
  VOID
  )
{
  EFI_STATUS                      Status;
  TBT_SETUP_VOLATILE_DATA         TbtSetupVolatileVar;
  UINT32                          TbtSetupVolatileDataAttr;
  BOOLEAN                         TbtSetupVolatileDataChange=FALSE;
  UINTN                           VarSize = 0;

  TbtSetupVolatileDataAttr = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
  VarSize = sizeof(TBT_SETUP_VOLATILE_DATA);
  Status = gRT->GetVariable( L"TbtSetupVolatileData", &gSetupVariableGuid, &TbtSetupVolatileDataAttr, &VarSize, &TbtSetupVolatileVar);
  if (Status == EFI_SUCCESS) {
    if(TbtSetupVolatileVar.DTbtContollersNumber != PcdGet8(PcdDTbtControllerNumber)) {
      TbtSetupVolatileVar.DTbtContollersNumber = PcdGet8(PcdDTbtControllerNumber);
      TbtSetupVolatileDataChange = TRUE;
    }
    if(TbtSetupVolatileVar.ITbtRootPortsNumber != PcdGet8(PcdITbtRootPortNumber)) {
      TbtSetupVolatileVar.ITbtRootPortsNumber = PcdGet8(PcdITbtRootPortNumber);
      TbtSetupVolatileDataChange = TRUE;
    }
  } else {
    TbtSetupVolatileVar.DTbtContollersNumber = PcdGet8(PcdDTbtControllerNumber);
    TbtSetupVolatileVar.ITbtRootPortsNumber = PcdGet8(PcdITbtRootPortNumber);
    TbtSetupVolatileDataChange = TRUE;
  }

  if(TbtSetupVolatileDataChange) {
    Status = gRT->SetVariable( L"TbtSetupVolatileData", &gSetupVariableGuid, TbtSetupVolatileDataAttr, VarSize, &TbtSetupVolatileVar);
    ASSERT_EFI_ERROR(Status);
  }
}

/**
  Init. Thunderbolt setup page callback function.

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
InitTbtSetupCallback (
  VOID
  )
{
  AmiSetupRegisterCallbackHandler (KEY_DTBT_SUPPORT, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_TBT_BOOT_ON, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_TBT_USB_ON, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_DTBT_CONTROLLER0, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_DTBT_CONTROLLER1, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_DTBT_CONTROLLER0_HOSTROUTER, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_DTBT_CONTROLLER1_HOSTROUTER, TbtFormCallBackFunction);
  AmiSetupRegisterCallbackHandler (KEY_TBT_OS_SELECTOR, TbtOsSelectorFormCallBackFunction);
}

/**
  Thunderbolt setup page string init. function.

  @param  HiiHandle             HiiHandle of FormData
  @param  Class                 SETUP_FORM_SET_CLASS

  @return                       No return value
**/
VOID
InitTbtStrings (
  EFI_HII_HANDLE                HiiHandle,
  UINT16                        Class
  )
{

  //Init TBT Host option configuration.
  InitTbtSetupRpEn();

  //Created TBT setup callback function for some TBT features
  InitTbtSetupCallback();

}
//AMI_OVERRIDE_END <<< EIP370013 : Modify TBT setup to AMI setup style

