/** @file
  Source code file for the Platform Init Advanced DXE module

@copyright
  INTEL CONFIDENTIAL
  Copyright 2014 - 2020 Intel Corporation.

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
#include "PlatformInitAdvancedDxe.h"
#include <CpuRegs.h>
#include <Guid/EventGroup.h>
#include <Library/BootGuardLib.h>
#include <Protocol/CpuInfo.h>
#include <Protocol/PlatformNvsArea.h>
#include <Protocol/VariableLock.h>
#include <Library/CpuPlatformLib.h>
#include <Library/SmbiosProcessorLib.h>
// AMI_OVERRIDE_START >>> Use AMI TCG2 module
#if 0
#include <Guid/TpmInstance.h>
#include <Library/Tpm2CommandLib.h>
#endif
// AMI_OVERRIDE_END <<< Use AMI TCG2 module
#include <Library/PostCodeLib.h>
#include <PlatformPostCode.h>
#include <Register/Cpuid.h>
// AMI_OVERRIDE_START >>> Use AMI TCG2 module
#if 0
#include <Protocol/Tcg2Protocol.h>
#endif
// AMI_OVERRIDE_END <<< Use AMI TCG2 module
#include <Library/TpmMeasurementLib.h>
#include <Library/UefiLib.h>
#include <Protocol/ResetNotification.h>
#include <DTbtInfoHob.h>
#include <Library/DxeTbtSecurityLib.h>
#include <Library/CpuPcieRpLib.h>
#include <Register/CommonMsr.h>
#include <Register/RklMsr.h>
#include <Library/DxeServicesTableLib.h>
#if FixedPcdGetBool(PcdFspWrapperEnable) == 1
#include <Library/MtrrLib.h>
#include <Library/SiMtrrLib.h>
#include <Protocol/MpService.h>
#endif
#if FixedPcdGetBool (PcdDisablePbtnSmi) == 1
#include <Library/UefiBootServicesTableLib.h>
#include <Library/PmcLib.h>
#include <Library/DebugLib.h>
#include <Library/PmcLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/CpuIo2.h>
#include <Guid/EventGroup.h>
#endif

//AMI_OVERRIDE_START >>> build error 'EV_EFI_ACTION': undeclared identifier
#include <IndustryStandard/UefiTcgPlatform.h>
//AMI_OVERRIDE_END <<< build error 'EV_EFI_ACTION': undeclared identifier

GLOBAL_REMOVE_IF_UNREFERENCED EFI_EVENT                         EndOfDxeEvent;
GLOBAL_REMOVE_IF_UNREFERENCED PLATFORM_NVS_AREA_PROTOCOL        mPlatformNvsAreaProtocol;
// AMI_OVERRIDE_START >>> EIP261716 SGX status can't change from disable to enable after reboot by SGX BIOS info tool.
GLOBAL_REMOVE_IF_UNREFERENCED VOID  *mRegistration;
// AMI_OVERRIDE_END <<< EIP261716 SGX status can't change from disable to enable after reboot by SGX BIOS info tool.

#if FixedPcdGetBool (PcdDisablePbtnSmi) == 1
typedef struct {
  EFI_EVENT Pressed;
  EFI_EVENT Released;
  EFI_EVENT ClosePollingDriver;
}POWER_BUTTON_EVENT;


/**
  When a power button event happens, it shuts off the machine.
**/
VOID
PowerButtonCallback (
  VOID
  )
{
  EFI_STATUS            Status;
  EFI_CPU_IO2_PROTOCOL  *CpuIo;
  UINT16                AcpiBaseAddr;
  UINT32                Buffer;
  UINT16                Data16;

  AcpiBaseAddr = PmcGetAcpiBase ();
  ASSERT_EFI_ERROR (AcpiBaseAddr == 0);

  Status = gBS->LocateProtocol (
                  &gEfiCpuIo2ProtocolGuid,
                  NULL,
                  (VOID **) &CpuIo
                  );
  ASSERT_EFI_ERROR (Status);

  //
  // Clear Power Button Status
  //
  Data16 = B_ACPI_IO_PM1_STS_PWRBTN;
  CpuIo->Io.Write (
              CpuIo,
              EfiCpuIoWidthUint16,
              AcpiBaseAddr + R_ACPI_IO_PM1_STS,
              1,
              &Data16
              );

  //
  // Shut it off now
  //
  CpuIo->Io.Read (
              CpuIo,
              EfiCpuIoWidthUint32,
              AcpiBaseAddr + R_ACPI_IO_PM1_CNT,
              1,
              &Buffer
              );
  Buffer &= ~(B_ACPI_IO_PM1_CNT_SLP_EN | B_ACPI_IO_PM1_CNT_SLP_TYP);

  Buffer |= V_ACPI_IO_PM1_CNT_S5;

  CpuIo->Io.Write (
              CpuIo,
              EfiCpuIoWidthUint32,
              AcpiBaseAddr + R_ACPI_IO_PM1_CNT,
              1,
              &Buffer
              );


  Buffer |= B_ACPI_IO_PM1_CNT_SLP_EN;

  CpuIo->Io.Write (
              CpuIo,
              EfiCpuIoWidthUint32,
              AcpiBaseAddr + R_ACPI_IO_PM1_CNT,
              1,
              &Buffer
              );
}

/**
  Monitor power button is released or not. If yes, call PowerButtonCallback.

  @param[in]  Event     Event whose notification function is being invoked
  @param[in]  Context   Pointer to the notification function's context
**/
VOID
EFIAPI
PowerButtonReleased (
  IN EFI_EVENT     Event,
  IN VOID          *Context
  )
{
  if (PmcFruLibGetPwrBtnLevel () == 1) {
    //
    // Power button released.
    // Close itself and shut down system.
    //
    gBS->CloseEvent (Event);
    PowerButtonCallback ();
  }
}

/**
  Monitor power button is pressed or not. If yes, trigger an event to monitor
  power button is released or not.

  @param[in]  Event     Event whose notification function is being invoked
  @param[in]  Context   Pointer to the notification function's context
**/
VOID
EFIAPI
PowerButtonPressed (
  IN EFI_EVENT     Event,
  IN VOID          *Context
  )
{
  EFI_STATUS Status;

  if (PmcFruLibGetPwrBtnLevel () == 0) {
    //
    // Power button pressed.
    // Close itself and trigger an event to monitor power button released.
    //
    gBS->CloseEvent (Event);

    //
    // Set timer to trigger an event.
    //
    Status = gBS->SetTimer (
                  (((POWER_BUTTON_EVENT *)Context)->Released),
                  TimerPeriodic,
                  1000000  // 1 second.
                  );
    ASSERT_EFI_ERROR (Status);
  }
}

/**
  Create an event to monitor power button released.

  @param[in]  PowerButtonEvent  Event whose notification function is being invoked
**/
VOID
EFIAPI
MonitorPowerButtonReleased (
  IN POWER_BUTTON_EVENT    *PowerButtonEvent
  )
{
  EFI_STATUS Status;

  Status = gBS->CreateEvent (
                  EVT_TIMER | EVT_NOTIFY_SIGNAL,
                  TPL_NOTIFY,
                  PowerButtonReleased,
                  PowerButtonEvent,
                  &(PowerButtonEvent->Released)
                  );
  ASSERT_EFI_ERROR (Status);
}

/**
  Create an event to monitor power button pressed.

  @param[in]  PowerButtonEvent  Event whose notification function is being invoked
**/
VOID
EFIAPI
MonitorPowerButtonPressed (
  IN POWER_BUTTON_EVENT    *PowerButtonEvent
  )
{
  EFI_STATUS            Status;

  //
  // Create an event to monitor power button is pressed or not.
  //
  Status = gBS->CreateEvent (
                  EVT_TIMER | EVT_NOTIFY_SIGNAL,
                  TPL_NOTIFY,
                  PowerButtonPressed,
                  PowerButtonEvent,
                  &(PowerButtonEvent->Pressed)
                  );
  ASSERT_EFI_ERROR (Status);

  //
  // Monitor power button status in every 1 second.
  //
  Status = gBS->SetTimer (
                  PowerButtonEvent->Pressed,
                  TimerPeriodic,
                  1000000 // 1 second.
                  );
  ASSERT_EFI_ERROR (Status);
}

/**
  Close events.

  @param[in]  Event     Event whose notification function is being invoked
  @param[in]  Context   Pointer to the notification function's context
**/
VOID
EFIAPI
ClosePowerButtonEvents (
  IN EFI_EVENT     Event,
  IN VOID          *Context
  )
{
  if ((((POWER_BUTTON_EVENT *)Context)->Pressed) != NULL) {
    gBS->CloseEvent (((POWER_BUTTON_EVENT *)Context)->Pressed);
  }

  if ((((POWER_BUTTON_EVENT *)Context)->Released) != NULL) {
    gBS->CloseEvent (((POWER_BUTTON_EVENT *)Context)->Released);
  }

  gBS->CloseEvent (((POWER_BUTTON_EVENT *)Context)->ClosePollingDriver);
}

/**
  Create an event to close power button polling driver.

  @param[in]  PowerButtonEvent  Event whose notification function is being invoked
**/
VOID
EFIAPI
ClosePowerButtonPollingDriver (
  IN POWER_BUTTON_EVENT    *PowerButtonEvent
  )
{
  EFI_STATUS Status;

  //
  // Create an event to close power button monitor event.
  // It should be closed before boot to OS.
  //
  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_NOTIFY,
                  ClosePowerButtonEvents,
                  PowerButtonEvent,
                  &gEfiEventExitBootServicesGuid,
                  &(PowerButtonEvent->ClosePollingDriver)
                  );
  ASSERT_EFI_ERROR (Status);
}

/**
  Init power button polling driver.

  @retval EFI_SUCCESS             The function completed successfully
**/
EFI_STATUS
EFIAPI
PchPowerButtonMonitor (
  void
  )
{
  POWER_BUTTON_EVENT    *PowerButtonEvent;

  DEBUG ((DEBUG_ERROR, "PchPowerButtonMonitorDriverEntryPoint Start.\n"));

  PowerButtonEvent = AllocatePool(sizeof(POWER_BUTTON_EVENT));

  MonitorPowerButtonPressed (PowerButtonEvent);

  MonitorPowerButtonReleased (PowerButtonEvent);

  ClosePowerButtonPollingDriver (PowerButtonEvent);

  DEBUG ((DEBUG_ERROR, "PchPowerButtonMonitorDriverEntryPoint End.\n"));

  return EFI_SUCCESS;
}
#endif

// AMI_OVERRIDE_START >>> Use AMI TCG2 module
#if 0
VOID
EFIAPI
PlatformResetNotificationCallback (
  IN EFI_RESET_TYPE           ResetType,
  IN EFI_STATUS               ResetStatus,
  IN UINTN                    DataSize,
  IN VOID                     *ResetData OPTIONAL
  );
#endif
// AMI_OVERRIDE_END <<< Use AMI TCG2 module

/**
  This function handles PlatformInit task at the end of DXE

  @param[in]  Event     The Event this notify function registered to.
  @param[in]  Context   Pointer to the context data registered to the
                        Event.
**/
VOID
EFIAPI
EndofDxeCallback (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
  MSR_ANC_SACM_INFO_REGISTER    AncSacmInfoMsr;
  static BOOLEAN                S3DataSaved = FALSE;
  UINT16                        ABase;
  UINT32                        SmiEn;
  UINT16                        Pm1Sts;

  gBS->CloseEvent (Event);

  if (S3DataSaved) {
    return ;
  }

  ABase = PmcGetAcpiBase ();
  SmiEn = IoRead32 (ABase + R_ACPI_IO_SMI_EN);
  //
  // Disabled Legacy USB Logic that generates SMI, during S3 Resume.
  //
  SmiEn &= ~(B_ACPI_IO_SMI_EN_LEGACY_USB | B_ACPI_IO_SMI_EN_LEGACY_USB2 | B_ACPI_IO_SMI_EN_PERIODIC | B_ACPI_IO_SMI_EN_SWSMI_TMR);

  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint32,
    (UINTN) (ABase + R_ACPI_IO_SMI_EN),
    1,
    &SmiEn
    );
  //
  // Clear bust master status bit on S3 resume
  //
  Pm1Sts = B_ACPI_IO_PM1_STS_BM;

  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint16,
    (UINTN) (ABase + R_ACPI_IO_PM1_STS),
    1,
    &Pm1Sts
    );

  S3DataSaved = TRUE;


  ///
  /// Verify if Boot Guard is supported
  ///
  AncSacmInfoMsr.Uint64 = AsmReadMsr64 (MSR_ANC_SACM_INFO);
  if (IsBootGuardSupported ()) {
    ///
    /// Identify if Revocation is requested by Boot Guard ACM
    ///
    if (AncSacmInfoMsr.Bits.SacmData & BIT7) {
      BootGuardOemRevocationHook ();
    }
  }

}

/**
  Registers callback for.PlatformInitEndOfDxe

**/
VOID
RegisterEndOfDxeCallbacks (
  VOID
  )
{
  EFI_STATUS                     Status;

  ///
  /// Performing PlatformInitEndOfDxe after the gEfiEndOfDxeEventGroup is signaled.
  ///
  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  EndofDxeCallback,
                  NULL,
                  &gEfiEndOfDxeEventGroupGuid,
                  &EndOfDxeEvent
                  );
  ASSERT_EFI_ERROR (Status);

}

#if FixedPcdGetBool(PcdFspWrapperEnable) == 1
/**
  A minimal wrapper function that allows MtrrSetAllMtrrs () to be passed to
  EFI_MP_SERVICES_PROTOCOL.StartupAllAPs () as Procedure.

  @param[in] Buffer  Pointer to an MTRR_SETTINGS object, to be passed to
                     MtrrSetAllMtrrs ().
**/
VOID
EFIAPI
SetMtrrsFromBuffer (
  IN VOID *Buffer
  )
{
  MtrrSetAllMtrrs (Buffer);
}
#endif

/**
  This function handles PlatformInitDxe task at the ready to boot

  @param[in]  Event     The Event this notify function registered to.
  @param[in]  Context   Pointer to the context data registered to the Event.
**/
VOID
EFIAPI
PlatformDxeReadyToBootCallback (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
#if FixedPcdGetBool(PcdFspWrapperEnable) == 1
  EFI_STATUS                Status;
  MTRR_SETTINGS             MtrrSetting;
  EFI_MP_SERVICES_PROTOCOL  *MpService;

  DEBUG ((DEBUG_INFO, "PlatformDxeReadyToBootCallback start\n"));

  Status = MtrrTransfer2DefaultWB (&MtrrSetting);
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Synchronize the update with all APs
  //
  Status = gBS->LocateProtocol (
                  &gEfiMpServiceProtocolGuid,
                  NULL,
                  (VOID **)&MpService
                  );
  if (!EFI_ERROR (Status)) {
    MtrrGetAllMtrrs (&MtrrSetting);
    MpService->StartupAllAPs (
                 MpService,          // This
                 SetMtrrsFromBuffer, // Procedure
                 FALSE,              // SingleThread
                 NULL,               // WaitEvent
                 0,                  // TimeoutInMicrosecsond
                 &MtrrSetting,       // ProcedureArgument
                 NULL                // FailedCpuList
                 );
  }

  DEBUG ((DEBUG_INFO, "PlatformDxeReadyToBootCallback end\n"));
#endif
  gBS->CloseEvent (Event);

  return;
}

/**
  Registers callback for PlatformDxeReadyToBoot

**/
VOID
RegisterReadyToBootCallback (
  VOID
  )
{
  EFI_STATUS                     Status;
  EFI_EVENT                      Event;

  Status = EfiCreateEventReadyToBootEx (
             TPL_CALLBACK,
             PlatformDxeReadyToBootCallback,
             NULL,
             &Event
             );

  ASSERT_EFI_ERROR (Status);
}

/**
  Call back function for reset notification.

  @param[in] ResetType            UEFI defined reset type.
  @param[in] ResetStatus          The status code for the reset.
  @param[in] DataSize             The size of ResetData in bytes.
  @param[in] ResetData            Optional element used to introduce a platform specific reset.
                                  The exact type of the reset is defined by the EFI_GUID that follows
                                  the Null-terminated Unicode string.
**/
// AMI_OVERRIDE_START >>> Use AMI TCG2 module 
#if 0
VOID
EFIAPI
PlatformResetNotificationCallback (
  IN EFI_RESET_TYPE           ResetType,
  IN EFI_STATUS               ResetStatus,
  IN UINTN                    DataSize,
  IN VOID                     *ResetData OPTIONAL
  )
{
  EFI_STATUS                  Status;

  DEBUG ((DEBUG_INFO, "PlatformResetNotificationCallback\n"));

  Status = Tpm2Shutdown (TPM_SU_CLEAR);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Tpm2Shutdown (TPM_SU_CLEAR) failed: %r\n", Status));
  }
}


/**
  Hook to reset notification protocol to properly reset function with TPM.
  @param[in]  Event     Event whose notification function is being invoked
  @param[in]  Context   Pointer to the notification function's context
**/
VOID
EFIAPI
OnResetNotifyInstall (
  IN EFI_EVENT                      Event,
  IN VOID                           *Context
  )
{

  EFI_STATUS  Status;
  EFI_RESET_NOTIFICATION_PROTOCOL   *ResetNotify;

  Status = gBS->LocateProtocol (&gEfiResetNotificationProtocolGuid, NULL, (VOID **) &ResetNotify);
  if (!EFI_ERROR (Status)) {
    ResetNotify->RegisterResetNotify (ResetNotify, PlatformResetNotificationCallback);
    if(Event) gBS->CloseEvent (Event);
  }
}
#endif 
// AMI_OVERRIDE_END <<< Use AMI TCG2 module 

/**
  Security EndOfDxe CallBack Function
  If the firmware/BIOS has an option to enable and disable DMA protections via a VT-d switch in BIOS options, then the shipping configuration must be with VT-d protection enabled.
  On every boot where VT-d/DMA protection is disabled, or will be disabled, or configured to a lower security state, and a platform has a TPM enabled, then the platform SHALL
  extend an EV_EFI_ACTION event into PCR[7] before enabling external DMA
  The event string SHALL be "DMA Protection Disabled". The platform firmware MUST log this measurement in the event log using the string "DMA Protection Disabled" for the Event Data.
  Measure and log launch of TBT Security, and extend the measurement result into a specific PCR.
  Extend an EV_EFI_ACTION event into PCR[7] before enabling external DMA. The event string SHALL be "DMA Protection Disabled". The platform firmware MUST log this measurement
  in the event log using the string "DMA Protection Disabled" for the Event Data.

  @param[in] Event     - A pointer to the Event that triggered the callback.
  @param[in] Context   - A pointer to private data registered with the callback function.
**/
VOID
EFIAPI
ExtendPCR7CallBack (
  IN EFI_EVENT          Event,
  IN VOID               *Context
  )
{
  UINTN                 Status;
  UINT64                HashDataLen;
  PCR7_DATA             *PCR7DataPtr;

  DEBUG ((DEBUG_INFO, "ExtendPCR7CallBack START\n"));

  if (Context == NULL) {
    DEBUG ((DEBUG_INFO, "[TBT] ExtendPCR7CallBack function ERROR\n"));
    return;
  }

  PCR7DataPtr = (PCR7_DATA*) Context;

  if (PCR7DataPtr->EnableVtd == FALSE) {
    //
    // When VT-d/DMA protection is disabled and a platform has a TPM enabled,
    // the platform SHALL extend an EV_EFI_ACTION event into PCR[7]
    //
    HashDataLen = TBT_SECURITY_EVENT_STRING_LEN;

    Status = TpmMeasureAndLogData (
      7,
      EV_EFI_ACTION,
      TBT_SECURITY_EVENT_STRING,
      (UINT32) HashDataLen,
      TBT_SECURITY_EVENT_STRING,
      HashDataLen
    );
    if (EFI_ERROR(Status)) {
      DEBUG ((DEBUG_ERROR, "VT-d TpmMeasureAndLogData Status: %d\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VT-d TpmMeasureAndLogData Successfully\n"));
    }
  }

  if (PCR7DataPtr->SLDowngrade == TRUE) {
    //
    // When TBT security mode downgrade to 0 and a platform has a TPM enabled,
    // the platform SHALL extend an EV_EFI_ACTION event into PCR[7]
    //
    HashDataLen = TBT_SECURITY_LEVEL_DOWNGRADED_STRING_LEN;

    Status = TpmMeasureAndLogData (
      7,
      EV_EFI_ACTION,
      TBT_SECURITY_LEVEL_DOWNGRADED_STRING,
      (UINT32)HashDataLen,
      TBT_SECURITY_LEVEL_DOWNGRADED_STRING,
      HashDataLen
    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "TBT SL downgrade to 0, TpmMeasureAndLogData Status: %d\n", Status));
    }
    else {
      DEBUG ((DEBUG_INFO, "TBT SL downgrade to 0,TpmMeasureAndLogData Successfully\n"));
    }
  }

  if (PCR7DataPtr != NULL) {
    FreePool(PCR7DataPtr);
  }

  DEBUG ((DEBUG_INFO, "ExtendPCR7CallBack END\n"));
}

/**
  Register an End of DXE event for extended a TPM log to PCR[7] when vtd is disable
  This feature is introduced by TBT Security requirment
**/
VOID
RegisterExtendPCR7CallBack (
  VOID
  )
{
  EFI_STATUS                Status;
  UINTN                     DataSize;
  SA_SETUP                  *SaSetup;
  UINT32                    SetupDataAttributes;
  SETUP_DATA                *SetupData;
  BOOLEAN                   SLDowngrade;
  UINT8                     Index;
  UINT8                     DTbtController[MAX_DTBT_CONTROLLER_NUMBER];
  PCR7_DATA                 *PCR7DataPtr;
  DTBT_INFO_HOB             *DTbtInfoHob;
  UINT8                     CurrentSecurityMode;
  UINT8                     ReturnStatus;

  Status                    = EFI_SUCCESS;
  SaSetup                   = NULL;
  SetupData                 = NULL;
  DataSize                  = 0;
  SLDowngrade               = FALSE;
  PCR7DataPtr               = NULL;
  DTbtInfoHob               = NULL;

  DataSize = sizeof (SA_SETUP);
  SaSetup = AllocateZeroPool (DataSize);
  if (SaSetup == NULL) {
    DEBUG ((DEBUG_ERROR, "Failed to allocate SaSetup size\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  NULL,
                  &DataSize,
                  SaSetup
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Get SaSetup Status: %d\n", Status));
    goto Exit;
  }

  DataSize = sizeof (SETUP_DATA);
  SetupData = AllocateZeroPool (DataSize);
  if (SetupData == NULL) {
    DEBUG((DEBUG_ERROR, "Failed to allocate setup data size\n"));
    Status = EFI_OUT_OF_RESOURCES;
    goto Exit;
  }

  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  &SetupDataAttributes,
                  &DataSize,
                  SetupData
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Get Setup Data Status: %d\n", Status));
    goto Exit;
  }

  //
  // Get TBT INFO HOB
  //
  DTbtInfoHob = (DTBT_INFO_HOB *) GetFirstGuidHob (&gDTbtInfoHobGuid);
  if (DTbtInfoHob != NULL) {
    if (DTbtInfoHob->DTbtControllerConfig[0].DTbtControllerEn == 1 || DTbtInfoHob->DTbtControllerConfig[1].DTbtControllerEn == 1) {
      for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
        DTbtController[Index] = DTbtInfoHob->DTbtControllerConfig[Index].DTbtControllerEn;
      }
      //
      // Check current security mode
      //
      CurrentSecurityMode = GetSetSecurityMode (
                              DTbtInfoHob->DTbtGenericConfig.Gpio3ForcePwrDly,
                              0,
                              DTbtInfoHob->DTbtGenericConfig.Gpio3ForcePwr,
                              DTbtController,
                              MAX_DTBT_CONTROLLER_NUMBER,
                              GET_TBT_SECURITY_MODE
                              );

      if (CurrentSecurityMode != SetupData->DisablePcieTunnelingOverUsb4) {
        ReturnStatus = GetSetSecurityMode (
                         DTbtInfoHob->DTbtGenericConfig.Gpio3ForcePwrDly,
                         SetupData->DisablePcieTunnelingOverUsb4,
                         DTbtInfoHob->DTbtGenericConfig.Gpio3ForcePwr,
                         DTbtController,
                         MAX_DTBT_CONTROLLER_NUMBER,
                         SET_TBT_SECURITY_MODE
                         );
        if (ReturnStatus != 0xFF) {
          SetupData->CurrentSecurityMode = SetupData->DisablePcieTunnelingOverUsb4;
        }
      } else {
        SetupData->CurrentSecurityMode = CurrentSecurityMode;
      }

      Status = gRT->SetVariable (
                      L"Setup",
                      &gSetupVariableGuid,
                      SetupDataAttributes,
                      sizeof (SETUP_DATA),
                      SetupData
                      );

      if (SetupData->CurrentSecurityMode == 0 && DTbtInfoHob->DTbtGenericConfig.TbtBootOn == 0) {
        SLDowngrade = TRUE;
      }
    }
  }

  if ((SaSetup->EnableVtd == FALSE) || (SLDowngrade == TRUE)) {
    DataSize = sizeof (PCR7_DATA);
    PCR7DataPtr = AllocateZeroPool (DataSize);
    if (PCR7DataPtr == NULL) {
      DEBUG ((DEBUG_ERROR, "Failed to allocate PCR7 data size\n"));
      Status = EFI_OUT_OF_RESOURCES;
      goto Exit;
    }

    PCR7DataPtr->EnableVtd = SaSetup->EnableVtd;
    PCR7DataPtr->SLDowngrade = SLDowngrade;

    //
    // Register an End of DXE event for extended a TPM log to PCR[7]
    //
    DEBUG ((DEBUG_ERROR, "Register an End of DXE event for extended a TPM log to PCR[7] when Vtd is disable\n"));
    Status = gBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    ExtendPCR7CallBack,
                    PCR7DataPtr,
                    &gEfiEndOfDxeEventGroupGuid,
                    &EndOfDxeEvent
                    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "Failed to register an End of DXE event for extended a TPM log to PCR[7], Status: %d\n", Status));
      gBS->CloseEvent (EndOfDxeEvent);
      goto Exit;
    }
  }

Exit:
  if (SaSetup != NULL) {
    FreePool (SaSetup);
  }

  if (SetupData != NULL) {
    FreePool (SetupData);
  }

  if (EFI_ERROR (Status)) {
    if (PCR7DataPtr != NULL) {
      FreePool (PCR7DataPtr);
    }
  }
}

/**
  Update memory space attributes.
**/
EFI_STATUS
EFIAPI
UpdateMemorySpaceAttributes (
  )
{
  EFI_STATUS                            Status;
  EFI_GCD_MEMORY_SPACE_DESCRIPTOR       GcdDescriptor;
  EFI_PHYSICAL_ADDRESS                  BaseAddress;
  UINT64                                Length;

  BaseAddress = PcdGet64 (PcdPciExpressBaseAddress);;
  Length      = PcdGet32 (PcdPciExpressRegionLength);

  Status = gDS->GetMemorySpaceDescriptor (BaseAddress, &GcdDescriptor);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "UpdateMemorySpaceAttributes failed to get memory space descriptor.\n"));
  } else {
    Status = gDS->SetMemorySpaceAttributes (
                    BaseAddress,
                    Length,
                    GcdDescriptor.Attributes | EFI_MEMORY_RUNTIME
                    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "UpdateMemorySpaceAttributes failed to add EFI_MEMORY_RUNTIME attribute.\n"));
    }
  }

  return Status;
}

/**
  Entry point for the driver.

  @param[in]  ImageHandle  Image Handle.
  @param[in]  SystemTable  EFI System Table.

  @retval     EFI_SUCCESS  Function has completed successfully.
  @retval     Others       All other error conditions encountered result in an ASSERT.
**/
EFI_STATUS
EFIAPI
PlatformInitAdvancedDxeEntryPoint (
  IN EFI_HANDLE               ImageHandle,
  IN EFI_SYSTEM_TABLE         *SystemTable
  )
{
  EFI_STATUS                  Status;
  SETUP_DATA                  SetupData;
  UINTN                       VariableSize;
  UINT32                      VariableAttr;
// AMI_OVERRIDE_START >>> Take care by AMI module.
#if 0
  UINT8                       *SecureBootState;
  VOID                        *Registration;
#endif
// AMI_OVERRIDE_END <<< Take care by AMI module.

  PostCode (PLATFORM_INIT_DXE_ENTRY);
  Status = EFI_SUCCESS;

#if FixedPcdGetBool (PcdDisablePbtnSmi) == 1
  PchPowerButtonMonitor ();
#endif

#if FixedPcdGetBool (PcdSinitAcmBinEnable) == 1
  Status = TxtSinitAcmLoad ();
  if (Status == EFI_SUCCESS) {
    DEBUG ((DEBUG_INFO, "TXTDXE: Found SINIT ACM In FV\n"));
  } else {
    DEBUG ((DEBUG_INFO, "TXTDXE: Error finding SINIT binary in FVs\n"));
  }
#endif

// AMI_OVERRIDE_START >>> Take care by AMI module.
#if 0  
  SecureBootState = NULL;
  GetVariable2 (L"SecureBootEnable", &gEfiSecureBootEnableDisableGuid, (VOID**)&SecureBootState, NULL);
#endif
// AMI_OVERRIDE_END <<< Take care by AMI module.

  //
  // Set CsmControl Setup variable reflecting Secure boot status. Whenever Secure boot is enabled, CSM must be turned off.
  //
  VariableSize = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  &VariableAttr,
                  &VariableSize,
                  &SetupData
                  );
  ASSERT_EFI_ERROR (Status);

// AMI_OVERRIDE_START >>> Take care by AMI module.
#if 0  
  SetupData.OpRomPost  = OPROM_EFI;

  if ((SecureBootState != NULL) && (*SecureBootState)) {
    if (!EFI_ERROR (Status)) {
      SetupData.OpRomPost  = OPROM_EFI;
    }
  }

  Status = gRT->SetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  VariableAttr,
                  VariableSize,
                  &SetupData
                  );
  ASSERT_EFI_ERROR (Status);

  if (SecureBootState != NULL) {
    FreePool (SecureBootState);
  }

#endif
// AMI_OVERRIDE_END <<< Take care by AMI module.

  //
  // Initialize System Agent platform settings
  //
  SaPlatformInitDxe ();

  //
  // Update DIMM funtionalities for desktop and server boards
  //
  UpdateDimmPopulation ();

  RegisterEndOfDxeCallbacks ();
  RegisterReadyToBootCallback ();

  //
  // Add Smbios type 4 and type 7 table.
  //
  AddSmbiosProcessorAndCacheTables ();

// AMI_OVERRIDE_START >>> Use AMI TCG2 module
#if 0
  //
  // Check if TPM2.0 exist.
  //
  if (CompareGuid (PcdGetPtr (PcdTpmInstanceGuid), &gEfiTpmDeviceInstanceNoneGuid)) {
  } else if (CompareGuid (PcdGetPtr (PcdTpmInstanceGuid), &gEfiTpmDeviceInstanceTpm12Guid)) {
  } else {
    //
    // Register Pch reset callback to shutdown TPM
    //
    EfiCreateProtocolNotifyEvent (
      &gEfiResetNotificationProtocolGuid,
      TPL_CALLBACK,
      OnResetNotifyInstall,
      NULL,
      &Registration
      );

  }
#endif 
// AMI_OVERRIDE_END <<< Use AMI TCG2 module

  //
  // Inform OS by TPM PCR7 when Vtd is disable
  //
  RegisterExtendPCR7CallBack ();

  //
  // Update Pcie Gen3 Compatability Setup Variable
  //
  if (IsCpuPcieGen3 ()) {
    SetupData.CpuPcieGen3Compatability = 1;
  } else {
    SetupData.CpuPcieGen3Compatability = 0;
  }

  Status = gRT->SetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  VariableAttr,
                  VariableSize,
                  &SetupData
                 );
  ASSERT_EFI_ERROR (Status);

  UpdateMemorySpaceAttributes();

  PostCode (PLATFORM_INIT_DXE_EXIT);

  return Status;
}

#if FixedPcdGetBool(PcdSinitAcmBinEnable) == 1
/**

  This function looks for SINIT ACM in FVs and updates TXT HOB
  with SINIT ACM Base and Size.

  @retval EFI_SUCCESS     - SINIT ACM found and copied.
  @retval EFI_NOT_FOUND   - If TxtInfoHob is not found
  @retval EFI_UNSUPPORTED - TXT Device memory not available.

**/
EFI_STATUS
TxtSinitAcmLoad (
  VOID
  )
{
  EFI_STATUS                    Status;
  TXT_INFO_HOB                  *HobList;
  TXT_INFO_DATA                 *TxtInfoData;
  EFI_HANDLE                    *HandleBuffer;
  UINTN                         NumberOfHandles;
  EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol;
  UINTN                         Size;
  EFI_FV_FILETYPE               FileType;
  UINT32                        FvStatus;
  EFI_FV_FILE_ATTRIBUTES        Attributes;
  UINT64                        TxtHeapMemoryBase;
  UINT64                        TxtSinitMemoryBase;
  UINT64                        *Ptr64;
  EFI_PHYSICAL_ADDRESS          TopAddr;
  BIOS_OS_DATA_REGION           *BiosOsDataRegion;

  HandleBuffer = NULL;
  NumberOfHandles = 0;
  FwVol = NULL;
  FileType = 0;
  Attributes = 0;
  BiosOsDataRegion = NULL;

  ///
  /// Find TXT HOB
  ///
  HobList = (TXT_INFO_HOB *) GetFirstGuidHob (&gTxtInfoHobGuid);
  if (HobList == NULL) {
    return EFI_NOT_FOUND;
  }

  TxtInfoData = &HobList->Data;
  ///
  /// Check TXT mode
  ///
  if (TxtInfoData->TxtMode == 0) {
    return EFI_UNSUPPORTED;
  }

  if ((TxtInfoData == 0) ||
      (TxtInfoData->TxtDprMemoryBase == 0) ||
      (TxtInfoData->TxtDprMemorySize == 0) ||
      (TxtInfoData->TxtHeapMemorySize == 0) ||
      (TxtInfoData->SinitMemorySize == 0)
      ) {
    return EFI_UNSUPPORTED;
  } else {
    ///
    /// Use address passed from PEI
    ///
    TopAddr             = TxtInfoData->TxtDprMemoryBase + TxtInfoData->TxtDprMemorySize;

    TxtHeapMemoryBase   = (UINT64) (TopAddr - TxtInfoData->TxtHeapMemorySize);

    TxtSinitMemoryBase  = TxtHeapMemoryBase - TxtInfoData->SinitMemorySize;
  }
  ///
  /// Start looking for SINIT ACM in FVs
  ///
  DEBUG ((DEBUG_INFO, "TXTDXE: Looking for SINIT ACM in FVs\n"));

  Status = gBS->LocateHandleBuffer (
    ByProtocol,
    &gEfiFirmwareVolume2ProtocolGuid,
    NULL,
    &NumberOfHandles,
    &HandleBuffer
    );
  ASSERT_EFI_ERROR (Status);
  ///
  /// Looking for FV with SinitAC binary
  ///
  for (UINTN i = 0; i < NumberOfHandles; i++) {
    ///
    /// Get the protocol on this handle
    ///
    Status = gBS->HandleProtocol (
      HandleBuffer[i],
      &gEfiFirmwareVolume2ProtocolGuid,
      &FwVol
      );
    ASSERT_EFI_ERROR (Status);
    ///
    /// See if it has the SinitACM file
    ///
    Size = 0;
    FvStatus = 0;
    Status = FwVol->ReadFile (
      FwVol,
      &gSinitModuleGuid,
      NULL,
      &Size,
      &FileType,
      &Attributes,
      &FvStatus
      );
    ///
    /// If the binary was located, then break
    ///
    if (Status == EFI_SUCCESS) {
      DEBUG ((DEBUG_INFO, "TXTDXE: Found SINIT ACM In FV\n"));
      break;
    }
  }
  FreePool (HandleBuffer);
  ///
  /// Sanity check
  ///
  if ( !(FwVol == NULL || Status != EFI_SUCCESS || Size >= TxtInfoData->SinitMemorySize ) ) {
    ///
    /// Read Sinit ACM from the storage file.
    ///
    Ptr64 = (UINT64 *)TxtSinitMemoryBase;
    Status = FwVol->ReadFile (
      FwVol,
      &gSinitModuleGuid,
      &Ptr64,
      &Size,
      &FileType,
      &Attributes,
      &FvStatus
    );
    ASSERT_EFI_ERROR (Status);
    TxtInfoData->SinitAcmSize = (UINT64) Size;

    Ptr64 = (UINT64 *) TxtHeapMemoryBase;
    ///
    /// BiosOsDataSize plus size of data size field itself
    ///
    BiosOsDataRegion                = (BIOS_OS_DATA_REGION *) (Ptr64 + 1);
    BiosOsDataRegion->BiosSinitSize = (UINT32) TxtInfoData->SinitAcmSize;
    DEBUG ((DEBUG_INFO, "TXTDXE: Copy SINIT ACM Done\n"));
  }
  return Status;
}
#endif
