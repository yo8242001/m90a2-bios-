/** @file
  BIOS Guard Firmware Version Information Pei Module

@copyright
  INTEL CONFIDENTIAL
  Copyright 2019 - 2020 Intel Corporation.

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

@par Specification
**/

#include "BiosGuardFirmwareVersionPeim.h"

static EFI_PEI_NOTIFY_DESCRIPTOR  mBiosGuardCallbackNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gSiPolicyReadyPpiGuid,
  PublishBiosGuardVersionCallback
};

/**
  Publish Bios Guard Telemetry Hob

  @param[in]     Address of BiosGuardModule

  @retval        EFI_SUCCESS
  @retval        EFI_OUT_OF_RESOURCES.
**/
EFI_STATUS
PublishBiosGuardTelemetryHob (
  IN EFI_PHYSICAL_ADDRESS  BiosGuardModulePtr
  )
{
  TELEMETRY_FIRMWARE_VERSION_INFO_HOB *BiosGuardFviHob;
  TELEMETRY_VERSION_RECORD            *BiosGuardTelemetryVersionRecord;
  UINT8                               BiosGuardFviHobSize;
  UINT8                               BiosGuardFviHobHeaderSize;
  UINT8                               BiosGuardTelemetryVersionRecordSize;
  UINT64                              BiosGuardTelemetryVersionVal;
  VOID                                *BiosGuardFviHobPtr;

  BiosGuardTelemetryVersionRecordSize = OFFSET_OF (TELEMETRY_VERSION_RECORD, ComponentStr) + sizeof (BIOS_GUARD_STRING);
  BiosGuardFviHobHeaderSize           = OFFSET_OF (TELEMETRY_FIRMWARE_VERSION_INFO_HOB, Records);
  BiosGuardFviHobSize                 = BiosGuardFviHobHeaderSize + BiosGuardTelemetryVersionRecordSize;
  BiosGuardFviHobPtr                  = NULL;

  //
  // Initialize BIOS Guard FVI Telemetry data.
  //
  BiosGuardFviHob = (TELEMETRY_FIRMWARE_VERSION_INFO_HOB *) AllocateZeroPool (BiosGuardFviHobSize);
  if (BiosGuardFviHob == NULL) {
    ASSERT_EFI_ERROR (EFI_OUT_OF_RESOURCES);
    return EFI_OUT_OF_RESOURCES;
  }

  BiosGuardFviHob->Header.Header.HobType        = EFI_HOB_TYPE_GUID_EXTENSION;
  BiosGuardFviHob->Header.Header.HobLength      = BiosGuardFviHobSize;
  BiosGuardFviHob->Header.Header.Reserved       = 0;
  BiosGuardFviHob->Header.Name                  = gEfiTelemetryVersionHobGuid;
  BiosGuardFviHob->RecordCount  = 1;

  BiosGuardTelemetryVersionRecord = (TELEMETRY_VERSION_RECORD *) ((UINTN)BiosGuardFviHob + BiosGuardFviHobHeaderSize);
  //
  // Init BIOS Guard FVI Telemetry record
  //
  BiosGuardTelemetryVersionVal = (UINT64)(LShiftU64 ((UINT64)*(UINT8 *)(UINTN)(BiosGuardModulePtr + BIOSGUARD_REVISION_ID_MAJOR_OFFSET), VERSION_MAJOR_VERSION_SHIFT)
                               | LShiftU64 ((UINT64)*(UINT8 *)(UINTN)(BiosGuardModulePtr + BIOSGUARD_REVISION_ID_MINOR_OFFSET)         , VERSION_MINOR_VERSION_SHIFT)
                               | LShiftU64 ((UINT64)*(UINT16 *)(UINTN)(BiosGuardModulePtr + BIOSGUARD_BUILD_NUMBER_OFFSET)             , VERSION_BUILD_NUM_SHIFT));

  BiosGuardTelemetryVersionRecord->Version                = BiosGuardTelemetryVersionVal;
  SetMem (&BiosGuardTelemetryVersionRecord->EsrtId, sizeof (BiosGuardTelemetryVersionRecord->EsrtId), 0);
  CopyGuid (&BiosGuardTelemetryVersionRecord->ComponentID, &gBiosGuardComponentId);

  //
  // Concatenate FVI Component Str to FVI record
  //
  CopyMem (BiosGuardTelemetryVersionRecord->ComponentStr, BIOS_GUARD_STRING, sizeof (BIOS_GUARD_STRING));

  BiosGuardFviHobPtr = BuildGuidDataHob (
                         &gEfiTelemetryVersionHobGuid,
                         (VOID *) BiosGuardFviHob,
                         BiosGuardFviHobSize
                         );
  ASSERT (BiosGuardFviHobPtr != NULL);

  FreePool (BiosGuardFviHob);
  return EFI_SUCCESS;
}


/**
  Callback function to Publish Bios Guard Version when SiPolicyPpi is installed.

  @param[in] PeiServices          General purpose services available to every PEIM.
  @param[in] NotifyDescriptor     The notification structure this PEIM registered on install.
  @param[in] Ppi                  The memory discovered PPI.  Not used.

  @retval EFI_SUCCESS             Succeeds.
**/
EFI_STATUS
EFIAPI
PublishBiosGuardVersionCallback (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                       Status;

  DEBUG ((DEBUG_INFO, "Entered Bios Guard Firmware Version Publish Callback\n"));

  Status = PublishBiosGuardVersion ();

  DEBUG ((DEBUG_INFO, "Exit Bios Guard Firmware Version Publish Callback\n"));

  return Status;
}

/**
  The Entry point of the Bios Guard Firmware Version PEIM

  @param[in]  FileHandle   Pointer to image file handle
  @param[in]  PeiServices  Pointer to PEI Services Table

  @retval      EFI_SUCCESS      The PEIM finished successfully.
  @retval      EFI_UNSUPPORTED  The PEIM is not supported.
**/
EFI_STATUS
EFIAPI
BiosGuardFirmwareVersionEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )
{
  EFI_STATUS                    Status;

  if (IsCmlCpu ()) {
    Status = EFI_UNSUPPORTED;
    return Status;
  }

  DEBUG ((DEBUG_INFO, "Bios Guard Firmware Version Publish Callback Notified\n"));

  Status = PeiServicesNotifyPpi (&mBiosGuardCallbackNotifyList);
  ASSERT_EFI_ERROR (Status);

  return EFI_SUCCESS;
}
