/** @file
  ME Resiliency init Dxe driver.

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/FirmwareManagement.h>
#include <Protocol/PlatformSpecificResetFilter.h>

#include <Register/HeciRegs.h>
#include <Register/MeRegs.h>
#include <Library/SeamlessRecoverySupportLib.h>
#include <PchResetPlatformSpecific.h>
//AMI_OVERRRIDE>> Use AmiTse to draw progress bar.
#include <Library/PlatformFlashAccessLib.h>
#include <Protocol/AMIPostMgr.h>
//AMI_OVERRRIDE<< Use AmiTse to draw progress bar.
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
#include <AmiFmpCapsuleFileLib.h> 
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++
//EIP600704 >>>
#include <AmiDxeLib.h>
#include <Setup.h>   
//EIP600704 <<<
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#include <Library/EcrotMeResiliencyLib.h>
#include <Token.h>	//IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC ++
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++

//AMI_OVERRIDE>>
#define UPDATE_PROGRESS_WDT_SECONDS               300           // 300 seconds
AMI_POST_MANAGER_PROTOCOL                         *gAmiPostMgr = NULL;
extern EFI_HANDLE                                 mBackUpFileSystemHandle;
//AMI_OVERRIDE<<

//AMI_OVERRIDE>>
/**
  Function indicate the current completion progress of the firmware
  update.

  @param[in]  Completion  A value between 1 and 100 indicating the current
                          completion progress of the firmware update

  @retval EFI_SUCESS             The update progress was updated.
  @retval EFI_INVALID_PARAMETER  Completion is greater than 100%.
**/
EFI_STATUS
EFIAPI
UpdateImageProgress (
  IN UINTN  Completion
  )
{
  EFI_STATUS                           Status;
  UINTN                                Seconds;
  static VOID                          *DisplayHandle;
  static UINT8                         BoxState = 0;
  AMI_POST_MGR_KEY                     OutKey;

  DEBUG((DEBUG_INFO, "Update Progress - %d%%\n", Completion));

  if (Completion > 100) {
    gAmiPostMgr = NULL;
    return EFI_INVALID_PARAMETER;
  }

  //
  // Use a default timeout of 5 minutes if there is not FMP Progress Protocol.
  //
  Seconds   = UPDATE_PROGRESS_WDT_SECONDS;

  //
  //Initial Message Box
  //
  if( !Completion )
      BoxState = AMI_PROGRESS_BOX_INIT;
  else if( Completion == 100 )
      BoxState = AMI_PROGRESS_BOX_CLOSE;
  else
      BoxState = AMI_PROGRESS_BOX_UPDATE;

  //
  // Cancel the watchdog timer
  //
  gBS->SetWatchdogTimer (0, 0x0000, 0, NULL);

  if (Completion != 100) {
    //
    // Arm the watchdog timer from PCD setting
    //
    if (Seconds != 0) {
      DEBUG ((DEBUG_VERBOSE, "Arm watchdog timer %d seconds\n", Seconds));
      gBS->SetWatchdogTimer (Seconds, 0x0000, 0, NULL);
    }
  }

  Status = gAmiPostMgr->DisplayProgress(
                  BoxState,
                  L"ME Resiliency update",
                  L"Update Me Firmware",
                  NULL,
                  Completion,
                  &DisplayHandle,
                  &OutKey );

  if( Completion == 100 )
      gAmiPostMgr = NULL;

  return Status;
}
//AMI_OVERRIDE<< Use AmiTse to draw progress bar.

/**
  MeResiliencyCallBack

  ME Resiliency Feature to determine the CSE Image health and then
  initiate capsule based recovery.

  @param[in] Event     - A pointer to the Event that triggered the callback.
  @param[in] Context   - A pointer to private data registered with the callback function.
**/
VOID
EFIAPI
MeResiliencyCallBack (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
  EFI_STATUS                                     Status;
  UINT8                                          *Buffer;
  UINTN                                          Length;
  UINT64                                         HeciBaseAddress;
  HECI_FWS_REGISTER                              MeFwSts;
  HECI_GS_SHDW_REGISTER                          MeFwSts2;
  PCH_RESET_DATA                                 ResetData ;
  UINTN                                          ResetDataSize ;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>--
#if 0
  SYSTEM_FIRMWARE_UPDATE_PROGRESS                PreviousProgress;
#endif
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<--
//AMI_OVERRIDE>> Use AmiTse to draw progress bar.
  EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS  ProgressCallback;
//AMI_OVERRIDE<< Use AmiTse to draw progress bar.

  //EIP600704 >>>
  EFI_GUID    gSetupGuid = SETUP_GUID;
  UINTN       VariableSize = 1;
  UINT8       IsWirelessIntel = 0;
  //EIP600704 <<<

  DEBUG((DEBUG_INFO, "MeResiliencyCallBack Start\n"));

  Status           = EFI_SUCCESS;
  Buffer           = NULL;
  Length           = 0;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>--
//  ProgressCallback = NULL;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<--

  HeciBaseAddress = PCI_SEGMENT_LIB_ADDRESS (ME_SEGMENT, ME_BUS, ME_DEVICE_NUMBER, HECI_FUNCTION_NUMBER, 0);
  //
  // Read ME FWS
  //
  MeFwSts.ul = PciSegmentRead32 (HeciBaseAddress + R_ME_HFS);
  DEBUG ((DEBUG_INFO, "MeFwSts = 0x%X!\n", MeFwSts.ul));

  //
  // Read ME FWS2
  //
  MeFwSts2.ul = PciSegmentRead32 (HeciBaseAddress + R_ME_HFS_2);
  DEBUG ((DEBUG_INFO, "MeFwSts2 = 0x%X!\n", MeFwSts2.ul));
  
  //EIP600704 >>>
  if ( (MeFwSts.ul == 0xFFFFFFFF) || (MeFwSts2.ul == 0xFFFFFFFF) )
        return;
  
  Status = pRS->GetVariable(L"WirelessIntel",&gSetupGuid, NULL, &VariableSize, &IsWirelessIntel);

  if (!EFI_ERROR (Status) && IsWirelessIntel) 
          return;
  //EIP600704 <<<
  if ((MeFwSts.r.CurrentState == ME_STATE_RECOVERY) ||
    (MeFwSts.r.FtBupLdFlr == 1) ||
    (MeFwSts2.r.FwUpdIpu == 1)) {
    DEBUG ((DEBUG_INFO, "ME region is corrupted, initiate ME recovery\n"));

//AMI_OVERRIDE>> Use AMI library to Execute the Me Resiliency.
#if 0 //EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page ++
    if (IsMeRecoveryCapsuleExistOnStorage () &&
        !IsPreviousUpdateUnfinished (&PreviousProgress)) {
      //
      // Set Update Progress variable for resiliency.
      //
      SetUpdateProgress (UpdatingMeResiliency, 0);

      //
      // Issue a global reset to initiate capsule based recovery.
      //
      ResetDataSize = sizeof (PCH_RESET_DATA);
      CopyMem (&ResetData.Guid, &gPchGlobalResetGuid, sizeof (EFI_GUID));
      StrCpyS (ResetData.Description, PCH_RESET_DATA_STRING_MAX_LENGTH, PCH_PLATFORM_SPECIFIC_RESET_STRING);

      DEBUG ((DEBUG_INFO, "Issue global reset for capsule based recovery\n"));
      gRT->ResetSystem (EfiResetPlatformSpecific, EFI_SUCCESS, ResetDataSize, &ResetData);
    } else {
      DEBUG ((DEBUG_ERROR, "ME Recovery capsule is not found on storage - skip recovery.\n"));
    }
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>**
#else
        ProgressCallback = NULL;
//LVIF_Files_Override_EC_RoT_Start		
#if (EC_ROT_ME_RESILIENCY_SUPPROT == 1)
      Status = GetMeFwFromSpiBack(&Buffer,&Length);
      LVIF_DEBUG ((DEBUG_INFO, "[LVIF-EC_ROT] GetMeFwFromSpiBack Status:%r\n",Status));
#else
        Status = AmiIsMeRecoveryCapsuleExistOnStorage ((VOID **) &Buffer, &Length);
#endif	
#if (EC_ROT_ME_RESILIENCY_SUPPROT == 1)
		if(!EFI_ERROR (Status) && IsMeRecoveryCapsuleExistOnSpiBack ())
#else
		if(!EFI_ERROR (Status))
#endif	
//LVIF_Files_Override_EC_RoT_Start        
        {
            //
            // Display update progress bar.
            //
            Status = gBS->LocateProtocol( &gAmiPostManagerProtocolGuid, NULL, (VOID**)&gAmiPostMgr );
            if (!EFI_ERROR (Status)) 
            {
                ProgressCallback = UpdateImageProgress;
                    Status = UpdateImageProgress (0);
                if (EFI_ERROR (Status)) {
                    ProgressCallback = NULL;
                }
            }
            //
            // Update ME using FwUpate API
            //
            DEBUG ((DEBUG_INFO, "MeResilencyUpdateByHeci Start\n", Status));
            Status = UpdateMeFirmware ((UINT8 *)Buffer, Length, ProgressCallback, 5, 95);
            DEBUG ((DEBUG_INFO, "MeResilencyUpdateByHeci Status = %r\n", Status));

            if (ProgressCallback != NULL) {
                UpdateImageProgress (100);
            }

            ClearUpdateProgress ();

            //
            // Issue a global reset after re-flash attempt.
            //
            ResetDataSize = sizeof (PCH_RESET_DATA);
            CopyMem (&ResetData.Guid, &gPchGlobalResetGuid, sizeof (EFI_GUID));
            StrCpyS (ResetData.Description, PCH_RESET_DATA_STRING_MAX_LENGTH, PCH_PLATFORM_SPECIFIC_RESET_STRING);

            gRT->ResetSystem (EfiResetPlatformSpecific, EFI_SUCCESS, ResetDataSize, &ResetData);
        }
        else 
        {
            DEBUG ((DEBUG_ERROR, "ME Recovery capsule is not found on storage - skip recovery.\n"));
        }
#endif
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<**
  } else {
    //
    // Sync ME Recovery Capsules.
    //
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>**
#if 0
    Status = SyncMeRecoveryCapsules ();
#else
    Status = AmiSyncMeRecoveryCapsules ();
#endif
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<**
    DEBUG ((DEBUG_INFO, "SyncMeRecoveryCapsules - %r\n", Status));
  }

  DEBUG((DEBUG_INFO, "MeResiliencyCallBack End\n"));
  return;
}

/**
  Initialize Resiliency Support for ME.

  @retval EFI_SUCCESS    Resiliency Support is initialized successfully
  @retval EFI_NOT_FOUND  Resiliency Support is not initialized successfully
**/

EFI_STATUS
EFIAPI
MeResiliencyDxeEntryPoint (
  IN EFI_HANDLE           ImageHandle,
  IN EFI_SYSTEM_TABLE     *SystemTable
  )
{
  EFI_STATUS                Status;
  EFI_EVENT                 BeforeEndOfDxeEvent;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
  EFI_EVENT                 Event;
  VOID                      *Registration;
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++
  Status                    = EFI_SUCCESS;
  BeforeEndOfDxeEvent       = NULL;

  DEBUG ((DEBUG_INFO, "MeResiliencyDxeEntryPoint Start\n"));

  DEBUG ((DEBUG_INFO, "Register an EndOfDxe Callback Function for ME Resiliency Health Check \n"));

//EIP600704 >>>
  InitAmiLib(ImageHandle, SystemTable);  
//EIP600704 <<<
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
#if 0
  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  MeResiliencyCallBack,
                  NULL,
                  &gPlatformBeforeEndOfDxeEventGroupGuid,
                  &gBdsAllDriversConnectedProtocolGuid,
                  &BeforeEndOfDxeEvent
                  );
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to Register an EndOfDxe CallBack function for ME Resiliency, Status: %d\n", Status));
  }
#else
  Status = gBS->CreateEvent (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, MeResiliencyCallBack, NULL, &Event);
  if (!EFI_ERROR (Status)) {
      Status = gBS->RegisterProtocolNotify (&gBdsAllDriversConnectedProtocolGuid, Event, &Registration);
  }
#endif
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++

  DEBUG ((DEBUG_INFO, "MeResiliencyDxeEntryPoint End\n"));
  return Status;
}
