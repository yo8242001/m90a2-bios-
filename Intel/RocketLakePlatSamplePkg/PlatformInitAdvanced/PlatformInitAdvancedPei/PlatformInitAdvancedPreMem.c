/** @file
  Source code file for Platform Init Advanced Pre-Memory PEI module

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

#include <PiPei.h>
#include <Ppi/Reset.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Guid/GlobalVariable.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/IoLib.h>
#include <Library/PcdLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/PostCodeLib.h>
#include <Library/TimerLib.h>
#include <Library/EcTcssLib.h>
#include <Ppi/Wdt.h>
#include <Guid/TcoWdtHob.h>
#include <Library/PmcLib.h>
#include <Library/PchCycleDecodingLib.h>
#include <PlatformNvRamHookLib.h>
#include <Library/PeiPlatformRecoveryLib.h>
#include <Library/BiosIdLib.h>
#include <Library/EcMiscLib.h>
#include <Library/PeiWdtAppLib.h>
#include <Library/PeiDTbtPolicyLib.h>
#include <Library/PeiPolicyInitLib.h>
#include <Register/SaRegsHostBridge.h>
#include <Register/PmcRegs.h>
#include <Register/PchRegs.h>
#include "Register/PchRegsSmbus.h"
#include <PchBdfAssignment.h>
#include <SetupVariable.h>
#include <FastBootFunctionEnabledHob.h>
#include <FastBootExceptionInfoHob.h>
#include <CustomOptionControl.h>
#include <Setup.h>
#include <PlatformPostCode.h>
#include <FirwmareConfigurations.h>
#include <Library/GpioLib.h>
#include <Library/PeiPlatformLib.h>
#include <Guid/SysFwUpdateProgress.h>
#include <Ppi/RecoveryModule.h>
//#include <Library/PlatformFvAddressLib.h>  //@todo: This is part of Capsule Update code, need to revisit after the merge.
#include <PlatformBoardId.h>
#include <Library/PeiMeLib.h>
#include <Library/SpiAccessLib.h>
#include <Pins/GpioPinsVer2H.h>
#include <Library/GpioLib.h>
#include <Ppi/Smbus2.h>
#include <Library/SmbusLib.h>
#include <Library/EcMiscLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Ppi/HeciPpi.h>
#include <PcieRegs.h>
#include <Register/HeciRegs.h>
#include <MeDisabledEventHob.h>
// AMI_OVERRIDE_START >>> For AMI feature
#include <SbPeiLib.h>                    // Update BootMode by AMI policy
#include <SbGpioConfigDonePpi.h>         // Install PPI after Gpio Config done

#ifndef AMI_CRB_EC_SUPPORT_FLAG          // Run AmiBoardInit when EC disable.
#include <Library/AmiBoardInfoLib.h>
#else
#include <Library/MultipleVBiosVbtLib.h> // Support multiple VBIOS and VBT.
#endif
// AMI_OVERRIDE_END <<< For AMI feature

///
/// Reset Generator I/O Port
///
#define RESET_GENERATOR_PORT           0xCF9

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
EFI_GUID  gSetupGuid = SETUP_GUID;
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++

EFI_STATUS
EFIAPI
PlatformInitPreMem (
  IN CONST EFI_PEI_SERVICES      **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
  IN VOID                        *Ppi
  );

EFI_STATUS
EFIAPI
MemoryDiscoveredPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES      **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
  IN VOID                        *Ppi
  );

EFI_STATUS
EFIAPI
SiPreMemPolicyPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  );

EFI_STATUS
EFIAPI
WdtAppPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  );

EFI_STATUS
EFIAPI
PlatformVoltageInit (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  );

EFI_STATUS
EFIAPI
PchReset (
  IN CONST EFI_PEI_SERVICES    **PeiServices
  );

/**
  Load recovery module from external storage (such as SATA or NVMe).

  @param[in]  PeiServices       General purpose services available to every PEIM.

  @param[in]  NotifyDescriptor  The typedef structure of the notification
                                descriptor. Not used in this function.

  @param[in]  Ppi               The typedef structure of the PPI descriptor.
                                Not used in this function.

  @retval EFI_SUCCESS           The function completed successfully

**/
EFI_STATUS
EFIAPI
LoadRecoveryModule (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  );

static EFI_PEI_NOTIFY_DESCRIPTOR mPreMemNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiReadOnlyVariable2PpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) PlatformInitPreMem
};

static EFI_PEI_NOTIFY_DESCRIPTOR mMemDiscoveredNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiMemoryDiscoveredPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) MemoryDiscoveredPpiNotifyCallback
};

// @todo: FvCallBack.c needs to align with MinPlatform FV layout.
//static EFI_PEI_NOTIFY_DESCRIPTOR mGetFvNotifyList = {
//  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_DISPATCH | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
//  &gEfiPeiVirtualBlockIoPpiGuid,
//  (EFI_PEIM_NOTIFY_ENTRY_POINT) GetFvNotifyCallback
//};

static EFI_PEI_NOTIFY_DESCRIPTOR mSiPreMemPolicyNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gSiPreMemPolicyReadyPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) SiPreMemPolicyPpiNotifyCallback
};

static EFI_PEI_NOTIFY_DESCRIPTOR mWdtPpiNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gWdtPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) WdtAppPpiNotifyCallback
};

static EFI_PEI_NOTIFY_DESCRIPTOR mPlatformVoltageInitOnMemoryNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiMasterBootModePpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) PlatformVoltageInit
};

GLOBAL_REMOVE_IF_UNREFERENCED EFI_PEI_PPI_DESCRIPTOR mPpiListRecoveryBootMode = {
  (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiBootInRecoveryModePpiGuid,
  NULL
};

// AMI_OVERRIDE_START >>> Take care by AMI module
#if 0
GLOBAL_REMOVE_IF_UNREFERENCED EFI_PEI_PPI_DESCRIPTOR mPpiBootMode = {
  (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiMasterBootModePpiGuid,
  NULL
};
#endif
// AMI_OVERRIDE_END <<< Take care by AMI module

static EFI_PEI_RESET_PPI mResetPpi = {
  PchReset
};

static EFI_PEI_PPI_DESCRIPTOR mPreMemPpiList[] = {
// AMI_OVERRIDE_START >>> Install PPI after Gpio Config done
  {
    EFI_PEI_PPI_DESCRIPTOR_PPI,
    &gAmiSbGpioConfigDonePpiGuid,
    NULL
  },
// AMI_OVERRIDE_END <<< Install PPI after Gpio Config done
  {
    (EFI_PEI_PPI_DESCRIPTOR_PPI| EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gEfiPeiResetPpiGuid,
    &mResetPpi
  }
};

static EFI_PEI_NOTIFY_DESCRIPTOR  mBlockIoNotifyList[] = {
  //
  // Use EFI_PEI_PPI_DESCRIPTOR_NOTIFY_DISPATCH flag rather than EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK
  // to ensure all VirtualBlockIoPpi notify callbacks (especially the one in FatLite) are executed
  // before invoking LoadRecoveryModule().
  //
  {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_DISPATCH,
    &gEfiPeiVirtualBlockIoPpiGuid,  //gEfiPeiDeviceRecoveryModulePpiGuid
    LoadRecoveryModule
  },
  {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_DISPATCH | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiPeiVirtualBlockIo2PpiGuid,  //gEfiPeiDeviceRecoveryModulePpiGuid
    LoadRecoveryModule
  }
};

/**
  Callback function to install and update CSME Measurements HOB before DID in case of CSME in Disabled mode.

  @param[in]  PeiServices       General purpose services available to every PEIM.
  @param[in]  NotifyDescriptor  The typedef structure of the notification
                                descriptor. Not used in this function.
  @param[in]  Ppi               The typedef structure of the PPI descriptor.
                                Not used in this function.

  @retval EFI_SUCCESS           The function completed successfully

**/
EFI_STATUS
EFIAPI
PeiExtendMeMeasuredBootNotifyCallback (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS               Status;
  UINT32                   RemainingBufSize;
  UINT32                   ReceivedLogSize;
  UINT8                    LogEntryIndex;
  UINT8                    RemainingEntries;
  UINT8                    *TempEvent;
  UINT8                    Events [MAX_EVENTLOG_SIZE];
  UINT32                   EventLogSize;
  UINT64                   HeciBaseAddress;
  UINT32                   *HerValue;
  UINT8                    HerMaxRegCount;
  UINTN                    HeciMemBar;
  UINT32                   HerOffset;
  UINT8                    Index;
  HECI_FWS_REGISTER        MeFwsts1;
  HECI_GS_SHDW_REGISTER    MeFwsts2;
  ME_DISABLED_EVENT_HOB    *MeDisabledHob;

  Status = EFI_SUCCESS;
  // Get HECI Device MMIO address
  HeciBaseAddress = PCI_SEGMENT_LIB_ADDRESS (ME_SEGMENT, ME_BUS, ME_DEVICE_NUMBER, HECI_FUNCTION_NUMBER, 0);
  if (PciSegmentRead16 (HeciBaseAddress + PCI_DEVICE_ID_OFFSET) == 0xFFFF) {
    DEBUG ((DEBUG_WARN, "HECI device is disabled\n"));
    return EFI_UNSUPPORTED;
  }

  // Read ME status and check for CSME operation mode
  MeFwsts1.ul = PciSegmentRead32 (HeciBaseAddress + R_ME_HFS);
  MeFwsts2.ul = PciSegmentRead32 (HeciBaseAddress + R_ME_HFS_2);

  // Check whether CSME is in Disabled mode
  if ((MeFwsts1.r.MeOperationMode != ME_OPERATION_MODE_NORMAL) || (MeFwsts2.r.CseToDisabled == 1)) {
    EventLogSize = 0;
    RemainingBufSize = MAX_EVENTLOG_SIZE;
    ReceivedLogSize = 0;
    LogEntryIndex = 0;
    TempEvent = Events;

    // Create MeDisabledHob
    Status = PeiServicesCreateHob (
               EFI_HOB_TYPE_GUID_EXTENSION,
               sizeof (ME_DISABLED_EVENT_HOB),
               (VOID **) &MeDisabledHob
               );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "MeExtMeasurement: Failed to create MeDisabledHob\n"));
      ASSERT_EFI_ERROR (Status);
      return Status;
    }
    DEBUG ((DEBUG_INFO, "MeExtMeasurement: MeDisabledHob Created\n"));

    MeDisabledHob->EfiHobGuidType.Name = gMeDisabledEventHobGuid;

    // Read HER Status register value
    MeDisabledHob->Hers = PciSegmentRead32 (HeciBaseAddress + R_ME_HERS);

    HeciMemBar = PciSegmentRead32 (HeciBaseAddress + PCI_BASE_ADDRESSREG_OFFSET) & 0xFFFFFFF0;
    if ((PciSegmentRead32 (HeciBaseAddress + PCI_BASE_ADDRESSREG_OFFSET) & B_PCI_BAR_MEMORY_TYPE_MASK) == B_PCI_BAR_MEMORY_TYPE_64) {
      HeciMemBar += (UINT64) PciSegmentRead32 (HeciBaseAddress + (PCI_BASE_ADDRESSREG_OFFSET + 4)) << 32;
    }

    if (HeciMemBar == 0) {
      DEBUG ((DEBUG_WARN, "MMIO Bar for HECI device isn't programmed\n"));
      return EFI_UNSUPPORTED;
    }

    // Enable HECI MSE
    PciSegmentOr8 (HeciBaseAddress + PCI_COMMAND_OFFSET, EFI_PCI_COMMAND_MEMORY_SPACE);

    MeDisabledHob->Enh_Hers= MmioRead32 (HeciMemBar + R_HERS);

    ZeroMem (&MeDisabledHob->Her, sizeof (MeDisabledHob->Her));
    HerMaxRegCount = HER_REG_COUNT_SHA384;
    HerOffset = (UINT32) R_ME_HER1;
    HerOffset += R_HER_BASE;
    HerValue = MeDisabledHob->Her;
    // Read HER data from MMIO space
    for (Index = 0; Index < HerMaxRegCount; Index++) {
      *HerValue = MmioRead32 (HeciMemBar + (HerOffset + (Index * sizeof (UINT32))));
      HerValue++;
    }

    MeDisabledHob->LogUnavailable = FALSE;
    TempEvent = MeDisabledHob->Events;

    do {
      RemainingEntries = 0;
      Status = PeiHeciGetErLog (
                 TempEvent,
                 RemainingBufSize,
                 &ReceivedLogSize,
                 &LogEntryIndex,
                 &RemainingEntries
                 );
      if (EFI_ERROR (Status)) {
          DEBUG((DEBUG_INFO, "Failed to get ER Log data\n"));
          MeDisabledHob->LogUnavailable = TRUE;
      } else {
        EventLogSize += ReceivedLogSize;
        if (RemainingEntries) {
          if (EventLogSize >= MAX_EVENTLOG_SIZE) {
            DEBUG((DEBUG_INFO, "Event Log is exceeding the Maximum allocated buffer\n"));
            return EFI_BUFFER_TOO_SMALL;
          }
          TempEvent += ReceivedLogSize;
          RemainingBufSize = MAX_EVENTLOG_SIZE - EventLogSize;
        }
      }
    } while (RemainingEntries != 0);

    MeDisabledHob->EventLogSize = EventLogSize;
  }

  return Status;
}

static EFI_PEI_NOTIFY_DESCRIPTOR  mPeiExtendMeMeasuredBootNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gMeBeforeDidSentPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) PeiExtendMeMeasuredBootNotifyCallback
};

EFI_STATUS
EFIAPI
PeiGuidForward (
  VOID
  );

/**
  Configures GPIO

  @param[in]  GpioTable       Point to Platform Gpio table
  @param[in]  GpioTableCount  Number of Gpio table entries

**/
VOID
ConfigureGpio (
  IN GPIO_INIT_CONFIG                 *GpioDefinition,
  IN UINT16                           GpioTableCount
  )
{
  DEBUG ((DEBUG_INFO, "ConfigureGpio() Start\n"));

  GpioConfigurePads (GpioTableCount, GpioDefinition);

  DEBUG ((DEBUG_INFO, "ConfigureGpio() End\n"));
}

/**
  Install Firmware Volume Hob's once there is main memory

  @param[in]  PeiServices       General purpose services available to every PEIM.
  @param[in]  NotifyDescriptor  Notify that this module published.
  @param[in]  Ppi               PPI that was installed.

  @retval     EFI_SUCCESS       The function completed successfully.
**/
EFI_STATUS
EFIAPI
MemoryDiscoveredPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                        Status;
  EFI_BOOT_MODE                     BootMode;
  DEBUG_CONFIG_DATA_HOB             *DebugConfigDataHob;
  EFI_PEI_HOB_POINTERS              Hob;
  DEBUG_CONFIG_DATA                 DebugConfigData;
  UINTN                             DebugConfigDataSize;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VarPpi;
  EFI_HOB_GUID_TYPE                 *GuidHob;
// AMI_OVERRIDE_START >>> not use.  
#if 0
  SYSTEM_FIRMWARE_UPDATE_PROGRESS   *UpdateProgress;
#endif
// AMI_OVERRIDE_END <<< not use.
  GuidHob = NULL;
  Status = PeiServicesGetBootMode (&BootMode);
  ASSERT_EFI_ERROR (Status);

  Hob.Guid = GetFirstGuidHob (&gDebugConfigHobGuid);
  if (Hob.Guid != NULL) {
    Status = PeiServicesLocatePpi (
               &gEfiPeiReadOnlyVariable2PpiGuid,
               0,
               NULL,
               (VOID **) &VarPpi
               );
    ASSERT_EFI_ERROR (Status);
    DebugConfigDataSize = sizeof (DEBUG_CONFIG_DATA);
    Status = VarPpi->GetVariable (
                       VarPpi,
                       L"DebugConfigData",
                       &gDebugConfigVariableGuid,
                       NULL,
                       &DebugConfigDataSize,
                       &DebugConfigData
                       );
    ASSERT_EFI_ERROR (Status);
    DebugConfigDataHob = (DEBUG_CONFIG_DATA_HOB *) GET_GUID_HOB_DATA (Hob.Guid);
    DebugConfigDataHob->RamDebugInterface = (DebugConfigData.RamDebugInterface == 1 && FeaturePcdGet (PcdRamDebugEnable)) ? 1 : 0;
  }

// AMI_OVERRIDE_START >>> not use.  
#if 0
  ///
  /// If S3 resume, then we are done
  ///
  if (BootMode == BOOT_ON_S3_RESUME) {
    return EFI_SUCCESS;
  }
  ///
  /// Build HOB for DXE
  ///
  if (BootMode == BOOT_IN_RECOVERY_MODE) {
    ///
    /// Prepare the recovery service
    ///
    Status = InitializeRecovery ();
    ASSERT_EFI_ERROR (Status);
  } else {
    //
    // Check if flash update mode and recovery servie are needed.
    //
    UpdateProgress = NULL;
    GuidHob = GetFirstGuidHob (&gSysFwUpdateProgressGuid);
    if (GuidHob != NULL) {
      UpdateProgress = (SYSTEM_FIRMWARE_UPDATE_PROGRESS *) GET_GUID_HOB_DATA (GuidHob);
    }

    if (((UpdateProgress != NULL)) || SpiIsTopSwapEnabled ()) {
      //
      // Indicate an interrupted update or post-bios update (UpdatingResiliency) or
      // somehow BIOS ROM is corrupted. Therefore flash update would be required.
      // Set flash update mode again in case MRC modified the boot mode when MrcBootMode is bmCold or bmCold.
      //
      PeiServicesSetBootMode (BOOT_ON_FLASH_UPDATE);

      if (!SpiIsTopSwapEnabled () && UpdateProgress && (UpdateProgress->Component == UpdatingResiliency)) {
        //
        // This is a post-bios update phase. System is supposed to boot from ROM.
        // No recovery serivice is required.
        //
        DEBUG ((DEBUG_INFO, "UpdatingResiliency phase, recovery service is not needed\n"));
      } else {
        //
        // Initialize recovery servie to load recovery image or capsules on disk.
        //
        DEBUG ((DEBUG_INFO, "Initialize recovery servie\n"));

        Status = InitializeRecovery ();
        ASSERT_EFI_ERROR (Status);
        Status = PeiServicesNotifyPpi (mBlockIoNotifyList);
        ASSERT_EFI_ERROR (Status);
      }
    }
  }

  return Status;
#else
  return EFI_SUCCESS;
#endif
// AMI_OVERRIDE_END <<< not use.
}

/**
  Check to see the overclocking is enabled or not

  @retval  OverclockingEnabledStatus  TRUE means overclocking is enabled
                                      FALSE means overclocking is disabled
**/
BOOLEAN
EFIAPI
IsOverclockingEnabled (
  VOID
  )
{
  EFI_STATUS                      Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *PeiReadOnlyVarPpi;
  UINTN                           VarSize;
  CPU_SETUP                       CpuSetup;
  BOOLEAN                         OverclockingEnabledStatus;

  OverclockingEnabledStatus = FALSE;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &PeiReadOnlyVarPpi
             );
  if (Status == EFI_SUCCESS) {
    VarSize = sizeof (CPU_SETUP);
    Status = PeiReadOnlyVarPpi->GetVariable (
                                  PeiReadOnlyVarPpi,
                                  L"CpuSetup",
                                  &gCpuSetupVariableGuid,
                                  NULL,
                                  &VarSize,
                                  &CpuSetup
                                  );
    if (Status == EFI_SUCCESS) {
      if (CpuSetup.OverclockingSupport != 0) {
        OverclockingEnabledStatus = TRUE;
      }
    }
  }

  return OverclockingEnabledStatus;
}

/**
  Check fast boot is enabled or not

  @retval  FastBootEnabledStatus  TRUE means fast boot is enabled
                                  FALSE means fast boot is disabled
**/
// AMI_OVERRIDE_START >>> not use.
#if 0
BOOLEAN
EFIAPI
IsFastBootEnabled (
  VOID
  )
{
  EFI_STATUS                      Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *PeiReadOnlyVarPpi;
  UINTN                           VarSize;
  SETUP_DATA                      SystemConfiguration;
  BOOLEAN                         FastBootEnabledStatus;

  FastBootEnabledStatus = FALSE;
  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &PeiReadOnlyVarPpi
             );
  if (Status == EFI_SUCCESS) {
    VarSize = sizeof (SETUP_DATA);
    Status = PeiReadOnlyVarPpi->GetVariable (
                                  PeiReadOnlyVarPpi,
                                  L"Setup",
                                  &gSetupVariableGuid,
                                  NULL,
                                  &VarSize,
                                  &SystemConfiguration
                                  );
    if (Status == EFI_SUCCESS) {
      if (SystemConfiguration.FastBoot != 0) {
        FastBootEnabledStatus = TRUE;
      }
    }
  }

  return FastBootEnabledStatus;
}
#endif
// AMI_OVERRIDE_END <<< not use.

// AMI_OVERRIDE_START >>> not use.
#if 0
/**
  Detect if there was an incompleted system firmware update.

  @retval  TRUE   Incompleted system firmware is detected.
  @retavl  FALSE  Not detected.

**/
BOOLEAN
IsSystemFirmwareUpdateInProgress (
  VOID
  )
{
  EFI_STATUS                        Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *PeiReadOnlyVarPpi;
  UINTN                             VarSize;
  SYSTEM_FIRMWARE_UPDATE_PROGRESS   UpdateProgress;
  VOID                              *HobPtr;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &PeiReadOnlyVarPpi
             );

  ASSERT_EFI_ERROR (Status);

  if (Status == EFI_SUCCESS) {
    VarSize = sizeof (SYSTEM_FIRMWARE_UPDATE_PROGRESS);
    Status = PeiReadOnlyVarPpi->GetVariable (
                                  PeiReadOnlyVarPpi,
                                  SYSFW_UPDATE_PROGRESS_VARIABLE_NAME,
                                  &gSysFwUpdateProgressGuid,
                                  NULL,
                                  &VarSize,
                                  &UpdateProgress
                                  );
    if (Status == EFI_SUCCESS) {
      DEBUG ((
        DEBUG_INFO,
        "Detected system firmware update is in progress: Component 0x%x, Progress 0x%x\n",
        UpdateProgress.Component,
        UpdateProgress.Progress
        ));
      //
      // Add check for NOT_STARTED case
      //
      if (UpdateProgress.Component == NotStarted) {
        return FALSE;
      }
      HobPtr = BuildGuidDataHob (&gSysFwUpdateProgressGuid, &UpdateProgress, sizeof (UpdateProgress));
      ASSERT (HobPtr != 0);
      return TRUE;
    }
  }

  return FALSE;
}
#endif
// AMI_OVERRIDE_END <<< not use.

// AMI_OVERRIDE_START >>> not use.
#if 0
/**
  Create Fast Boot HOB

  @param[in]  VariableServices  A pointer to this instance of the EFI_PEI_READ_ONLY_VARIABLE2_PPI.

  @retval     EFI_SUCCESS  The function completes successfully
  @retval     others
**/
EFI_STATUS
EFIAPI
CreateFastBootHob (
  IN EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices
  )
{
  EFI_STATUS                      Status;
  UINTN                           VarSize;
  FAST_BOOT_FUNCTION_ENABLED_HOB  *FastBootFunctionEnabledHob;
  FAST_BOOT_EXCEPTION_INFO_HOB    *FastBootExceptionInfoHob;

  if (IsFastBootEnabled ()) {
    ///
    /// If Fast Boot is enabled, create the FAST_BOOT_FUNCTION_ENABLED_HOB for other modules' reference.
    ///
    Status = PeiServicesCreateHob (
               EFI_HOB_TYPE_GUID_EXTENSION,
               sizeof (FAST_BOOT_FUNCTION_ENABLED_HOB),
               (VOID **) &FastBootFunctionEnabledHob
               );
    if (!EFI_ERROR (Status)) {
      FastBootFunctionEnabledHob->Header.Name = gFastBootFunctionEnabledHobGuid;
      FastBootFunctionEnabledHob->FastBootEnabled = TRUE;
    } else {
      return Status;
    }
    ///
    /// When RTC battery is drained (RTC power loss) or Secondary NvRam content is cleared (via jumper short), this bit will get set.
    /// This is the Fast Boot Exception Type 2.
    ///
    if (!PmcIsRtcBatteryGood ()) {
      Status = PeiServicesCreateHob (
                 EFI_HOB_TYPE_GUID_EXTENSION,
                 sizeof (FAST_BOOT_EXCEPTION_INFO_HOB),
                 (VOID **) &FastBootExceptionInfoHob
                 );
      if (!EFI_ERROR (Status)) {
        FastBootExceptionInfoHob->Header.Name = gFastBootExceptionInfoHobGuid;
        FastBootExceptionInfoHob->FbExceptionType = ExceptionType2;
        FastBootExceptionInfoHob->FbExceptionCategory = ContentLost;
      } else {
        return Status;
      }
    }
    ///
    /// Check the EFI Globally-Defined variable which is nonexistent right after updating BIOS, to determine if BIOS was just updated.
    ///
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"ConOut",
                                 &gEfiGlobalVariableGuid,
                                 NULL,
                                 &VarSize,
                                 NULL
                                 );
    if (Status == EFI_NOT_FOUND) {
      Status = PeiServicesCreateHob (
                 EFI_HOB_TYPE_GUID_EXTENSION,
                 sizeof (FAST_BOOT_EXCEPTION_INFO_HOB),
                 (VOID **) &FastBootExceptionInfoHob
                 );
      if (!EFI_ERROR (Status)) {
        FastBootExceptionInfoHob->Header.Name = gFastBootExceptionInfoHobGuid;
        FastBootExceptionInfoHob->FbExceptionType = ExceptionType2;
        FastBootExceptionInfoHob->FbExceptionCategory = FirmwareUpdate;
      } else {
        return Status;
      }
    }
    ///
    /// If overclocking is enabled, then BIOS shall switch back to Full Boot mode
    ///
    if (IsOverclockingEnabled ()) {
      Status = PeiServicesCreateHob (
                 EFI_HOB_TYPE_GUID_EXTENSION,
                 sizeof (FAST_BOOT_EXCEPTION_INFO_HOB),
                 (VOID **) &FastBootExceptionInfoHob
                 );
      if (!EFI_ERROR (Status)) {
        FastBootExceptionInfoHob->Header.Name = gFastBootExceptionInfoHobGuid;
        FastBootExceptionInfoHob->FbExceptionType = ExceptionType2;
        FastBootExceptionInfoHob->FbExceptionCategory = SpecialBoot;
      } else {
        return Status;
      }
    }
  }
  return EFI_SUCCESS;
}
#endif
// AMI_OVERRIDE_END <<< not use.

//@todo it should be performed in Si Pkg.
/**
  Provide hard reset PPI service.
  To generate full hard reset, write 0x0E to PCH RESET_GENERATOR_PORT (0xCF9).

  @param[in]  PeiServices       General purpose services available to every PEIM.

  @retval     Not return        System reset occured.
  @retval     EFI_DEVICE_ERROR  Device error, could not reset the system.
**/
EFI_STATUS
EFIAPI
PchReset (
  IN CONST EFI_PEI_SERVICES    **PeiServices
  )
{
  DEBUG ((DEBUG_INFO, "Perform Cold Reset\n"));
  IoWrite8 (RESET_GENERATOR_PORT, 0x0E);

  CpuDeadLoop ();

  ///
  /// System reset occured, should never reach at this line.
  ///
  ASSERT_EFI_ERROR (EFI_DEVICE_ERROR);

  return EFI_DEVICE_ERROR;
}

/**
  Early Platform PCH initialization
**/
VOID
EFIAPI
EarlyPlatformPchInit (
  VOID
  )
{
  UINT8        TcoRebootHappened;
  TCO_WDT_HOB  *TcoWdtHobPtr;
  EFI_STATUS   Status;

  if (TcoSecondToHappened ()) {
    TcoRebootHappened = 1;
    DEBUG ((DEBUG_INFO, "PlatformInitPreMem - TCO Second TO status bit is set. This might be a TCO reboot\n"));
  } else {
    TcoRebootHappened = 0;
  }

  ///
  /// Create HOB
  ///
  Status = PeiServicesCreateHob (EFI_HOB_TYPE_GUID_EXTENSION, sizeof (TCO_WDT_HOB), (VOID **) &TcoWdtHobPtr);
  if (!EFI_ERROR (Status)) {
    TcoWdtHobPtr->Header.Name  = gTcoWdtHobGuid;
    TcoWdtHobPtr->TcoRebootHappened = TcoRebootHappened;
  }

  TcoClearSecondToStatus ();
}

/**
  Set the state to go after G3

  @dot
    digraph G {
      subgraph cluster_c0 {
        node [shape = box];
          b1[label="EcForceResetAfterAcRemoval ()" fontsize=12 style=filled color=lightblue];
          b2[label="Force S5" fontsize=12 style=filled color=lightblue];
          b3[label="Force S0" fontsize=12 style=filled color=lightblue];

        node [shape = ellipse];
          e1[label="Start" fontsize=12 style=filled color=lightblue];
          e2[label="End" fontsize=12 style=filled color=lightblue];

        node [shape = diamond,style=filled,color=lightblue];
          d1[label="GetVariable\nFroceResetAfterAcRemoval" fontsize=12];
          d2[label="EcPresent" fontsize=12];
          d3[label="ForceResetAfterAcRemoval" fontsize=12];
          d4[label="GetVariable\nStateAfterG3" fontsize=12];
          d5[label="StateAfterG3" fontsize=12];

        label = "SetTheStateToGoAfterG3 Flow"; fontsize=15; fontcolor=black; color=lightblue;
        e1 -> d1
        d1 -> d2 [label="Success" fontsize=9]
        d1 -> d4 [label="Fail" fontsize=9]
        d2 -> b1 [label="Yes" fontsize=9]
        b1 -> d3
        d2 -> d3 [label="No" fontsize=9]
        d3 -> b3 [label="Yes" fontsize=9]
        d3 -> d4 [label="No" fontsize=9]
        d4 -> d5 [label="Success" fontsize=9]
        d4 -> b3 [label="Fail" fontsize=9]
        d5 -> b2 [label="Set" fontsize=9]
        d5 -> b3 [label="Clear" fontsize=9]
        b3 -> e2
      }
    }
  @enddot

  @param[in]  VariableServices  A pointer to this instance of the EFI_PEI_READ_ONLY_VARIABLE2_PPI.
**/
VOID
EFIAPI
SetTheStateToGoAfterG3 (
  IN EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices
  )
{
  EFI_STATUS            Status;
  UINTN                 VariableSize;
  UINT8                 ForceResetAfterAcRemovalVar;
  UINT8                 StateAfterG3;
//PCH_SETUP             PchSetup;  //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail --
  SETUP_DATA            SetupData; //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail ++

  
  ForceResetAfterAcRemovalVar = 0;
  StateAfterG3 = 0;


//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>--
//  VariableSize = sizeof (PCH_SETUP);
//  Status = VariableServices->GetVariable (
//                               VariableServices,
//                               L"PchSetup",
//                               &gPchSetupVariableGuid,
//                               NULL,
//                               &VariableSize,
//                               &PchSetup
//                               );
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>--
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
  VariableSize = sizeof(SETUP_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"Setup",
                               &gSetupGuid,
                               NULL,
                               &VariableSize,
                               &SetupData
                               );
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
  
  if (!EFI_ERROR(Status)) {
//    StateAfterG3 = PchSetup.StateAfterG3; //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail --
      StateAfterG3 = SetupData.AC_Support;  //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail ++
  }

  if ((StateAfterG3 == 1) && (ForceResetAfterAcRemovalVar == 0)) {
    PmcSetPlatformStateAfterPowerFailure (1); // AfterG3 = S5
  } else {
    PmcSetPlatformStateAfterPowerFailure (0); // AfterG3 = S0
  }
}


// @todo: It should be moved Policy Init.
/**
  Initialize the GPIO IO selection, GPIO USE selection, and GPIO signal inversion registers

  @param[in] VariableServices  A pointer to this instance of the EFI_PEI_READ_ONLY_VARIABLE2_PPI.
**/
VOID
EFIAPI
PlatformPchInit (
  IN EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices
  )
{

  ///
  /// Enable the LPC I/O decoding for 0x6A0~0x6A7 as EC's extra I/O port, where 0x6A0 is the Data port
  /// and 0x6A4 is the Command/Status port.
  ///
// AMI_OVERRIDE_START >>> Only for CRB EC
#ifdef AMI_CRB_EC_SUPPORT_FLAG
  if (PcdGetBool (PcdEcPresent)) {
    PchLpcGenIoRangeSet (PcdGet16 (PcdEcExtraIoBase), 0x10); //PTLMOD+
  }
#if FixedPcdGetBool(PcdNct677FPresent) == 1
  else {
    /// Added Nuvoton HW monitor IO address.
    PchLpcGenIoRangeSet (PcdGet16 (PcdNct6776fHwMonBase), 0x10);
  }
#endif
#endif
// AMI_OVERRIDE_END <<< Only for CRB EC
}

/**
  Configure EC for specific devices

  @param[in] PchLan       - The PchLan of PCH_SETUP variable.
  @param[in] BootMode     - The current boot mode.
**/
VOID
EcInit (
  IN UINT8                PchLan,
  IN EFI_BOOT_MODE        BootMode
  )
{
  EFI_STATUS              Status;

  Status = EFI_SUCCESS;
  if (PchLan != PEI_DEVICE_DISABLED) {
    Status = EnableLanPower (TRUE);
  } else {
    Status = EnableLanPower (FALSE);
  }
  ASSERT_EFI_ERROR (Status);

  //
  // Clear 10sec PB Override mode in EC so that Power button is always available during POST.
  //
  ClearTenSecPwrButtonMode ();
}

/**
  Do platform specific programming. For example, EC init, Chipset programming

  @retval  EFI_SUCCESS       The function completed successfully.
**/
EFI_STATUS
PlatformSpecificInitPreMem (
  VOID
  )
{
  EFI_STATUS                      Status;
  EFI_BOOT_MODE                   BootMode;
  SA_SETUP                        SaSetup;
  PCH_SETUP                       PchSetup;
  SETUP_DATA                      SystemConfiguration;
  UINTN                           VarSize;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices;

  Status = PeiServicesGetBootMode (&BootMode);
  ASSERT_EFI_ERROR (Status);

  //
  // Locate Setup variables
  //
  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &VariableServices
             );
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (PCH_SETUP);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"PchSetup",
                               &gPchSetupVariableGuid,
                               NULL,
                               &VarSize,
                               &PchSetup
                               );

  if (!EFI_ERROR(Status) && PcdGetBool (PcdEcPresent)) {
    EcInit (PchSetup.PchLan, BootMode);
  }

  VarSize = sizeof (SETUP_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"Setup",
                               &gSetupVariableGuid,
                               NULL,
                               &VarSize,
                               &SystemConfiguration
                               );
  if (!EFI_ERROR(Status)) {
    //
    // Selecting charging method
    //
    if (PcdGetBool (PcdEcPresent)) {
      if (SystemConfiguration.EcChargingMethod == 1) {
        //
        // Fast charging
        //
        DfctFastChargingMode (TRUE);
      } else {
        //
        // Normal charging
        //
        DfctFastChargingMode (FALSE);
      }
    }

    VarSize = sizeof (SA_SETUP);
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"SaSetup",
                                 &gSaSetupVariableGuid,
                                 NULL,
                                 &VarSize,
                                 &SaSetup
                                 );
    if (!EFI_ERROR(Status)) {
      if (PcdGet8 (PcdPlatformType) == TypeUltUlx) {
        // Force Valid Sensor Settings depending on the Option selected in Sensor Hub Type Setup Option.
        if(SystemConfiguration.SensorHubType == 0) {
          SystemConfiguration.UsbSensorHub = 0;
        } else if (SystemConfiguration.SensorHubType == 1) {
          SaSetup.AlsEnable = 0;
          SystemConfiguration.UsbSensorHub = 0;
        } else {
          SaSetup.AlsEnable = 0;
          SystemConfiguration.UsbSensorHub = 1;
        }
      }
    }
  }
  return EFI_SUCCESS;
}

/**
  Run this function after SaPolicy PPI to be installed.

  @param[in]  PeiServices       General purpose services available to every PEIM.
  @param[in]  NotifyDescriptor  Notify that this module published.
  @param[in]  Ppi               PPI that was installed.

  @retval     EFI_SUCCESS       The function completed successfully.
**/
EFI_STATUS
EFIAPI
SiPreMemPolicyPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS Status;

  ///
  /// Platform specific programming. It may have Chipset, EC or some platform specific
  /// programming here.
  ///
  Status = PlatformSpecificInitPreMem ();
  ASSERT_EFI_ERROR (Status);

  return Status;
}

/**
  Run this function after Wdt PPI to be installed.

  @param[in]  PeiServices       General purpose services available to every PEIM.
  @param[in]  NotifyDescriptor  Notify that this module published.
  @param[in]  Ppi               PPI that was installed.

  @retval     EFI_SUCCESS       The function completed successfully.
**/
EFI_STATUS
EFIAPI
WdtAppPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS Status;
  WDT_PPI    *WdtPei;

  WdtPei = (WDT_PPI *) Ppi;

  Status = PeiWdtApp (WdtPei);
  ASSERT_EFI_ERROR (Status);

  return Status;
}

/**
  Programs the overrides for VccCore voltage which are controlled by IR3570
  chip using SVID/PMBUS interface.

  Voltage rails VccCore use this routine.

  @param[in] Voltage        Voltage target in mV
**/
EFI_STATUS
ProgramVccCoreOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       DeviceCommand;
  UINT8                       InputVID;

  //
  // Slave address 0x74
  //
  SlaveAddr.SmbusDeviceAddress = (0x74 >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0xE3;  // VccCore

  //
  // Send the voltage in mV
  //
  InputVID = (UINT8) (Voltage / 10);

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccCore: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, InputVID));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    InputVID,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}

/**
  Programs the overrides for VccSA voltage which are controlled by NCT 3933
  chip using SVID/PMBUS interface.

  Voltage rails VccSA use this routine.

  @param[in] Voltage        Voltage target in mV
**/
EFI_STATUS
ProgramVccSaOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       DeviceCommand;
  UINT8                       Data;
  UINT8                       Prefix;

  //
  // Slave address 0x2A
  //
  SlaveAddr.SmbusDeviceAddress = (0x2A >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x3;  // VREF3

  //
  // Data = 0 is 1050mv
  //

  Prefix = 0;
  if (Voltage >= 1050) {
    Data = (UINT8) (((Voltage - 1050) / 10) | (Prefix << 7));
  } else {
    Prefix = 1;
    Data = (UINT8) (((1050 - Voltage) / 10) | (Prefix << 7));
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccSA: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}

/**
  Programs the overrides for VccIO voltage which are controlled by NCT 3933
  chip using SVID/PMBUS interface.

  Voltage rails VccIO use this routine.

  @param[in] VccIoEnableOverride  Enable VccIo voltage override
  @param[in] Voltage              Voltage target in mV
**/
EFI_STATUS
ProgramVccIoOverride (
  IN  UINT8                 VccIoEnableOverride,
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       DeviceCommand;
  UINT8                       Data;
  UINT8                       Prefix;
  UINT16                      DefaultVccIoVoltage;

  //
  // Slave address 0x2A
  //
  SlaveAddr.SmbusDeviceAddress = (0x2A >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x2;  // VREF2

  //
  // Default voltage:
  // - CML CPU default is 950mV
  // - RKL CPU default is 1050mV
  //
  DefaultVccIoVoltage = 1050;
  if (IsCmlCpu ()) {
    DefaultVccIoVoltage = 950;
  }
  Prefix = 0;
  Data = 0; // VccIo voltage will be default base on board design when override disabled.
  if (VccIoEnableOverride) {
    if (Voltage >= DefaultVccIoVoltage) {
      Data = (UINT8) (((Voltage - DefaultVccIoVoltage) / 10) | (Prefix << 7));
    } else {
      Prefix = 1;
      Data = (UINT8) (((DefaultVccIoVoltage - Voltage) / 10) | (Prefix << 7));
    }
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccIO: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}


/**
  Programs the overrides for Memoey VDDQ voltage which are controlled by NCT 3933
  chip using SVID/PMBUS interface.

  Voltage rails VDDQ use this routine.

  @param[in] Voltage        Voltage target in mV
**/
EFI_STATUS
ProgramVddqOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       DeviceCommand;
  UINT8                       Data;
  UINT8                       Prefix;

  //
  // Slave address 0x20
  //
  SlaveAddr.SmbusDeviceAddress = (0x20 >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x3;  // VREF3


  //
  // Data = 0 is 1200mv
  //
  Prefix = 0;
  if (Voltage >= 1200) {
    Data = (UINT8) (((Voltage - 1200) / 10) | (Prefix << 7));
  } else {
    Prefix = 1;
    Data = (UINT8) (((1200 - Voltage) / 10) | (Prefix << 7));
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VddQ: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}

/**
  Programs VccST volages using SVID/PMBUS interface.

  @param[in] Voltage        VccSFR_OC voltage in mV
**/
EFI_STATUS
ProgramVccStOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       Data;
  UINT8                       DeviceCommand;
  UINT8                       Prefix;

  //
  // Slave address 0x26
  //
  SlaveAddr.SmbusDeviceAddress = (0x26 >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x3; // VREF3

  //
  // Data = 0 is 1020mv
  //
  Prefix = 0;
  if (Voltage >= 1020) {
    Data = (UINT8) (((Voltage - 1020) / 10) | (Prefix << 7));
  } else {
    Prefix = 1;
    Data = (UINT8) (((1020 - Voltage) / 10) | (Prefix << 7));
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccST: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}


/**
  Programs VccSFR_OC volages using SVID/PMBUS interface.

  @param[in] Voltage        VccSFR_OC voltage in mV
**/
EFI_STATUS
ProgramVccSfrOcOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       Data;
  UINT8                       DeviceCommand;
  UINT8                       Prefix;

  //
  // Slave address 0x26
  //
  SlaveAddr.SmbusDeviceAddress = (0x26 >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x1;  // VREF1

  //
  // Data = 0 is 1250mv
  //
  Prefix = 0;
  if (Voltage >= 1250) {
    Data = (UINT8) (((Voltage - 1250) / 10) | (Prefix << 7));
  } else {
    Prefix = 1;
    Data = (UINT8) (((1250 - Voltage) / 10) | (Prefix << 7));
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccSFR_OC: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}

/**
  Programs VccSFR volages using SVID/PMBUS interface.

  @param[in] Voltage        VccSFR voltage in mV
**/
EFI_STATUS
ProgramVccSfrOverride (
  IN  UINT16                Voltage
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       Data;
  UINT8                       DeviceCommand;
  UINT8                       Prefix;

  //
  // Slave address 0x26
  //
  SlaveAddr.SmbusDeviceAddress = (0x26 >> 1);

  //
  // Device Command and set Byte write
  //
  DeviceCommand = 0x2;  // VREF2

  //
  // Data = 0 is 1020mv
  //
  Prefix = 0;
  if (Voltage >= 1020) {
    Data = (UINT8) (((Voltage - 1020) / 10) | (Prefix << 7));
  } else {
    Prefix = 1;
    Data = (UINT8) (((1020 - Voltage) / 10) | (Prefix << 7));
  }

  DEBUG ((DEBUG_INFO, "SMBUS transaction request VccSFR: Addr=0x%08X Command=0x%08X Data=0x%08X\n",
    SlaveAddr.SmbusDeviceAddress, DeviceCommand, Data));

  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  DEBUG ((DEBUG_INFO, "SMBUS transaction result : Status=0x%08X\n", Status));

  return Status;
}

/**
  Programs the overrides for VccCore DC Load Line which are controlled by IR3570
  chip using SVID/PMBUS interface.

  @param[in] VrLLOverrideEnable  VccCore VR Load Line Enabled or Disabled
  @param[in] LoadLinemOhms       DC Load Line target in mOhm
**/
EFI_STATUS
ProgramVccCoreLLOverride (
  IN  UINT8                 VrLLOverrideEnable,
  IN  UINT8                 LoadLinemOhms
  )
{
  EFI_STATUS                  Status;
  EFI_SMBUS_DEVICE_ADDRESS    SlaveAddr;
  UINT8                       DeviceCommand;
  UINT8                       Data;

  //
  // Slave address 0x74
  //
  SlaveAddr.SmbusDeviceAddress = (0x74 >> 1);

  //
  // Device Command for VccCore DC Load Line Enabled
  //
  DeviceCommand = 0xEC;
  Data = SmBusReadDataByte (
           SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
           &Status
           );
  DEBUG ((DEBUG_INFO, "SMBUS Read 0xEC: Status=0x%08X\n", Status));

  if (VrLLOverrideEnable == 0) {
    Data &= (UINT8) ~BIT6;
  } else {
    Data |= (UINT8) BIT6;
  }
  SmBusWriteDataByte (
    SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
    Data,
    &Status
    );

  if (VrLLOverrideEnable != 0) {
    //
    // Send the DC Load Line override value
    //
    DeviceCommand = 0xEB;
    Data = SmBusReadDataByte (
             SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
             &Status
             );

    Data &= (UINT8)~0x1F;
    Data |= LoadLinemOhms;
    DEBUG ((DEBUG_INFO, "Input VR Load Line setting = 0x%08X\n", Data));

    SmBusWriteDataByte (
      SMBUS_LIB_ADDRESS (SlaveAddr.SmbusDeviceAddress, DeviceCommand, 0, FALSE),
      Data,
      &Status
      );
    DEBUG ((DEBUG_INFO, "SMBUS write 0xEB : Status=0x%08X\n", Status));
  }

  return Status;
}

/**
  Checks the override knobs for Vcc IN, Vcc SA, Vcc SFR, Vcc IO, Vddq AB and Vddq CD
  voltages and apply the VRM programming sequences when neccessary.

  Note : KBL-X has only Vddq CD; Vddq AB is simply provided for completeness sake here

  @param[in] CpuSetup       Setup variables under CPU Setup
  @param[in] SaSetup        Setup variables under SA Setup
**/
VOID
ProgramVoltageOverrides (
  IN  CPU_SETUP             *CpuSetup,
  IN  SA_SETUP              *SaSetup
  )
{
  EFI_STATUS Status = 0x0;

  //
  // Check for VccCore voltage override
  //
  if (CpuSetup->VccCoreOverrideEnable == 0) {
    DEBUG ((DEBUG_INFO, "Default VccCore selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccCore Override = %X\n", CpuSetup->VccCoreOverrideVoltage));
    Status = ProgramVccCoreOverride (CpuSetup->VccCoreOverrideVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccCore programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VccCore programming successful. Status = %r\n", Status));
    }
  } // VccCore override

  //
  // Check for Vcc ST voltage override
  //
  if (CpuSetup->VccStOverrideEnable == 0) {
    DEBUG ((DEBUG_INFO, "Default VccST selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccSt Override = %X\n", CpuSetup->VccStOverrideVoltage));
    Status = ProgramVccStOverride (CpuSetup->VccStOverrideVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccST programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VccST programming successful. Status = %r\n", Status));
    }
  } // VccST override

  //
  // Check for VccSA voltage override
  //
  if (CpuSetup->VccSaOverrideEnable == 0) {
    DEBUG ((DEBUG_INFO, "Default VccSA selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccSa Override = %X\n", CpuSetup->VccSaOverrideVoltage));
    Status = ProgramVccSaOverride (CpuSetup->VccSaOverrideVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccSA programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VccSA programming successful. Status = %r\n", Status));
    }
  } // VccSA override

  //
  // Check for VccSFR and VccSFR_OC voltage override
  //
  if (CpuSetup->VccSfrOverrideEnable == 0) {
    DEBUG ((DEBUG_INFO, "Default VccSFR selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccSfr Override = %X\n", CpuSetup->VccSfrOverrideVoltage));
    Status = ProgramVccSfrOverride (CpuSetup->VccSfrOverrideVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccSFR and VccSFR programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VccSFR and VccSFR programming successful. Status = %r\n", Status));
    }
  } // VccSFR override


  if (CpuSetup->VccSfrOcOverrideEnable == 0) {
    DEBUG ((DEBUG_INFO, "Default VccSFR_OC selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccSfrOc Override = %X\n", CpuSetup->VccSfrOcOverrideVoltage));
    Status = ProgramVccSfrOcOverride (CpuSetup->VccSfrOcOverrideVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccSFR and VccSFR_OC programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VccSFR and VccSFR_OC programming successful. Status = %r\n", Status));
    }
  } // VccSFR_OC override

  //
  // Check for VccIO voltage override
  //
  DEBUG ((DEBUG_INFO, "(OCVR) Programming VccIo Override = %X\n", CpuSetup->VccIoOverrideVoltage));
  Status = ProgramVccIoOverride (CpuSetup->VccIoOverrideEnable, CpuSetup->VccIoOverrideVoltage);

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "VccIO Programming failed. Status = %r\n", Status));
  } else {
    DEBUG ((DEBUG_INFO, "VccIO Programming successful. Status = %r\n", Status));
  }

  //
  // Check for VccCore DC Load Line override
  //
  if (CpuSetup->CoreVrDcLLOverrideEnable != 0) {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccCore DC Load Line Enable = %X\n", CpuSetup->CoreVrDcLLOverrideEnable));
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VccCore DC Load Line Override = %X\n", CpuSetup->CoreDcLoadline));
    Status = ProgramVccCoreLLOverride (CpuSetup->CoreVrDcLLOverrideEnable, CpuSetup->CoreDcLoadline);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VccCore DC Load Line Programming failed. Status = %r\n", Status));
     } else {
      DEBUG ((DEBUG_INFO, "VccCore DC Load Line Programming successful. Status = %r\n", Status));
    }
  }

  //
  // Check for VddQ voltage override
  //
  if (SaSetup->MemoryVoltage == 0) {
    DEBUG ((DEBUG_INFO, "Default VddQ selected. No action required for voltage programming.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "(OCVR) Programming VddQ Override = %X\n", SaSetup->MemoryVoltage));
    Status = ProgramVddqOverride (SaSetup->MemoryVoltage);

    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "VddQ programming failed. Status = %r\n", Status));
    } else {
      DEBUG ((DEBUG_INFO, "VddQ programming successful. Status = %r\n", Status));
    }
  } // VccCore override
}

/**
  Platform Voltage Init - Programs platform voltages over SMBUS.
  Run this function after Smbus2Ppi is installed.

  @param[in]  PeiServices       General purpose services available to every PEIM.
  @param[in]  NotifyDescriptor  Notify that this module published.
  @param[in]  Ppi               PPI that was installed.

  @retval     EFI_SUCCESS       The function completed successfully.
**/
EFI_STATUS
EFIAPI
PlatformVoltageInit (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                      Status;
  EFI_STATUS                      Status2;
  EFI_STATUS                      Status3;
  SA_SETUP                        SaSetup;
  CPU_SETUP                       CpuSetup;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable;
  UINTN                           VariableSize;
  WDT_PPI                         *gWdtPei;
  UINTN                           SmbusPciBase;
  UINT16                          SmbusIoBar;

  Status          = EFI_SUCCESS;
  Status2         = EFI_SUCCESS;
  Status3         = EFI_SUCCESS;
  DEBUG ((DEBUG_INFO, "(OC) Platform Voltage Init\n"));

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &ReadOnlyVariable
             );
  ASSERT_EFI_ERROR (Status);

  //
  // Locate WDT_PPI (ICC WDT PPI)
  //
  gWdtPei = NULL;
  Status = PeiServicesLocatePpi (
             &gWdtPpiGuid,
             0,
             NULL,
             (VOID **) &gWdtPei
             );

  VariableSize = sizeof (SA_SETUP);
  Status2 = ReadOnlyVariable->GetVariable (
                               ReadOnlyVariable,
                               L"SaSetup",
                               &gSaSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &SaSetup
                               );

  VariableSize = sizeof (CPU_SETUP);
  Status3 = ReadOnlyVariable->GetVariable (
                               ReadOnlyVariable,
                               L"CpuSetup",
                               &gCpuSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &CpuSetup
                               );

  if (EFI_ERROR (Status2) || EFI_ERROR (Status3)) {
    //
    // If GetVariable fails, return EFI_SUCCESS asuming OC is Disabled.
    //
    DEBUG ((DEBUG_INFO, "(OC) Failed to read Setup Data\n"));
    return EFI_SUCCESS;
  }


  if (CpuSetup.OverclockingSupport == 0) {
    DEBUG ((DEBUG_INFO, "(OC) Skipping Platform Voltage Init, overclocking is not enabled in BIOS setup.\n"));
    return EFI_SUCCESS;
  }

  //
  ///
  /// Voltage control for VccIo, VccST, VccSA, VccSFR, and VccSFR_OC.
  ///   - Check if we need to override the voltages of the different VRMs using the SVID or PMBUS interfaces
  ///
  if (CpuSetup.OverclockingSupport != 0) {
    //
    // Initial SMBUS
    //
    SmbusIoBar = 0xEFA0;

    //
    // Temporary initialize SMBUS
    //
    SmbusPciBase = PCI_SEGMENT_LIB_ADDRESS (
                     DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                     DEFAULT_PCI_BUS_NUMBER_PCH,
                     PCI_DEVICE_NUMBER_PCH_SMBUS,
                     PCI_FUNCTION_NUMBER_PCH_SMBUS,
                     0
                     );

    DEBUG ((DEBUG_INFO, "SmbusPciBase = %x\n", SmbusPciBase));
    ///
    /// Set SMBus PCI 0x64 = 0x0A0A0000
    ///
    PciSegmentWrite32 (SmbusPciBase + R_SMBUS_CFG_64, 0x0A0A0000);

    //
    // Initialize I/O BAR
    //
    PciSegmentAndThenOr32 (SmbusPciBase + R_SMBUS_CFG_BASE, B_SMBUS_CFG_BASE_BAR, SmbusIoBar);

    //
    // Enable the Smbus I/O Enable
    //
    PciSegmentOr8 (SmbusPciBase + PCI_COMMAND_OFFSET, EFI_PCI_COMMAND_IO_SPACE);

    //
    // Enable the SMBUS Controller
    //
    PciSegmentOr8 (SmbusPciBase + R_SMBUS_CFG_HOSTC, B_SMBUS_CFG_HOSTC_SSRESET);

    PciSegmentAndThenOr8 (
     SmbusPciBase + R_SMBUS_CFG_HOSTC,
     (UINT8) (~(B_SMBUS_CFG_HOSTC_SMI_EN | B_SMBUS_CFG_HOSTC_I2C_EN)),
     B_SMBUS_CFG_HOSTC_HST_EN
     );

    ProgramVoltageOverrides (&CpuSetup, &SaSetup);
  }

  return Status;
}

/**
  Build a HOB for debug configure data.

  The DebugConfigHob is built by platform code and consumed by PeiDxeSmmDebugPrintErrorLevelLib and
  PeiDxeSmmSerialPortParameterLib library instances.

  @param[in] DebugConfigData     A pointer to the DEBUG_CONFIG_DATA.

**/
VOID
EFIAPI
BuildDebugConfigDataHob (
  IN DEBUG_CONFIG_DATA     *DebugConfigData
  )
{
  DEBUG_CONFIG_DATA_HOB    *DebugConfigDataHob;

  DebugConfigDataHob = BuildGuidHob (&gDebugConfigHobGuid, sizeof (DEBUG_CONFIG_DATA_HOB));
  ASSERT (DebugConfigDataHob != NULL);
  if (DebugConfigDataHob == NULL) {
    DEBUG ((DEBUG_ERROR, "Build Debug Config Hob failed!\n"));
    return;
  }

  DebugConfigDataHob->SerialDebugMrcLevel    = DebugConfigData->SerialDebugMrcLevel;
  DebugConfigDataHob->SerialDebug            = DebugConfigData->SerialDebug;
  DebugConfigDataHob->SerialDebugBaudRate    = DebugConfigData->SerialDebugBaudRate;
  DebugConfigDataHob->RamDebugInterface      = 0;
  DebugConfigDataHob->UartDebugInterface     = (DebugConfigData->UartDebugInterface == 1 && FeaturePcdGet (PcdSerialPortEnable)) ? 1 : 0;
  DebugConfigDataHob->Usb3DebugInterface     = (DebugConfigData->Usb3DebugInterface == 1 && FeaturePcdGet (PcdUsb3SerialStatusCodeEnable)) ? 1 : 0;
  DebugConfigDataHob->TraceHubDebugInterface = (DebugConfigData->TraceHubDebugInterface == 1) ? 1 : 0;

  DebugConfigDataHob->SerialIoDebugInterface            = (DebugConfigData->SerialIoDebugInterface == 1 && FeaturePcdGet (PcdSerialIoUartEnable)) ? 1 : 0;
  DebugConfigDataHob->SerialIoUartDebugControllerNumber = DebugConfigData->SerialIoUartDebugControllerNumber;
  DebugConfigDataHob->SerialIoUartDebugBaudRate         = DebugConfigData->SerialIoUartDebugBaudRate;
  DebugConfigDataHob->SerialIoUartDebugStopBits         = DebugConfigData->SerialIoUartDebugStopBits;
  DebugConfigDataHob->SerialIoUartDebugParity           = DebugConfigData->SerialIoUartDebugParity;
  DebugConfigDataHob->SerialIoUartDebugFlowControl      = DebugConfigData->SerialIoUartDebugFlowControl;
  DebugConfigDataHob->SerialIoUartDebugDataBits         = DebugConfigData->SerialIoUartDebugDataBits;
}

/**
  Load recovery module from external storage (such as SATA or NVMe).

  @param[in]  PeiServices       General purpose services available to every PEIM.

  @param[in]  NotifyDescriptor  The typedef structure of the notification
                                descriptor. Not used in this function.

  @param[in]  Ppi               The typedef structure of the PPI descriptor.
                                Not used in this function.

  @retval EFI_SUCCESS           The function completed successfully

**/
EFI_STATUS
EFIAPI
LoadRecoveryModule (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                                  Status;
  EFI_PEI_RECOVERY_MODULE_PPI                *PeiRecovery;

  DEBUG ((DEBUG_INFO, "LoadRecoveryModule Entry\n"));

  //
  // load recovery file and install FV (original done in DXEIPL, but we copy it here)
  //
  Status = PeiServicesLocatePpi (
             &gEfiPeiRecoveryModulePpiGuid,
             0,
             NULL,
             (VOID **) &PeiRecovery
             );

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Locate Pei Recovery Module Ppi Failed.(Status = %r)\n", Status));
    return Status;
  }

  Status = PeiRecovery->LoadRecoveryCapsule ((EFI_PEI_SERVICES **)PeiServices, PeiRecovery);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Load Recovery Capsule Failed.(Status = %r)\n", Status));
  }

  return Status;
}

/**
  Basic GPIO configuration before memory is ready

**/
VOID
GpioInitEarlyWwanPreMem (
  VOID
  )
{
  GPIO_CONFIG                     BbrstConfig;
  UINT32                          WwanBbrstGpio;

  WwanBbrstGpio = PcdGet32 (PcdWwanBbrstGpio);

  if (WwanBbrstGpio) {
    //
    // BIOS needs to reset modem if modem RESET# is not asserted via PLTRST# in the previous sleep state
    //
    GpioGetPadConfig (WwanBbrstGpio, &BbrstConfig);
    if ((PcdGetBool (PcdPcieWwanEnable) == FALSE) ||
        (PcdGetBool (PcdWwanResetWorkaround) == TRUE &&
        BbrstConfig.Direction == GpioDirOut &&
        BbrstConfig.OutputState == GpioOutHigh)) {
      //
      // Assert FULL_CARD_POWER_OFF#, RESET# and PERST# GPIOs
      //
      if (PcdGet32 (PcdBoardGpioTableWwanOffEarlyPreMem) != 0 && PcdGet16 (PcdBoardGpioTableWwanOffEarlyPreMemSize) != 0) {
        ConfigureGpio ((VOID *) (UINTN) PcdGet32 (PcdBoardGpioTableWwanOffEarlyPreMem), (UINTN) PcdGet16 (PcdBoardGpioTableWwanOffEarlyPreMemSize));
      }
      MicroSecondDelay (1 * 1000); // Delay by 1ms
    }

    if (PcdGetBool (PcdPcieWwanEnable) == TRUE) {
      if (PcdGet32 (PcdBoardGpioTableWwanOnEarlyPreMem) != 0 && PcdGet16 (PcdBoardGpioTableWwanOnEarlyPreMemSize) != 0) {
        ConfigureGpio ((VOID *) (UINTN) PcdGet32 (PcdBoardGpioTableWwanOnEarlyPreMem), (UINTN) PcdGet16 (PcdBoardGpioTableWwanOnEarlyPreMemSize));
      }
    }
  }
}

/**
  Callback to consume DefaultPolicyInit PPI to install and update policy.

  @param[in]  PeiServices  Pointer to PEI Services Table.
  @param[in]  NotifyDesc   Pointer to the descriptor for the Notification event that
                           caused this function to execute.
  @param[in]  Ppi          Pointer to the PPI data associated with this function.

  @retval     EFI_SUCCESS   The function completes successfully
  @retval     EFI_NOT_FOUND Either variable service or required variable not found.
**/
EFI_STATUS
EFIAPI
SiPreMemDefaultPolicyInitPpiNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                        Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  SETUP_DATA                        SystemConfiguration;
  UINTN                             VariableSize;
  UINT8                             FwConfig;

  VariableServices = NULL;
  Status = PeiServicesLocatePpi (
              &gEfiPeiReadOnlyVariable2PpiGuid,
              0,
              NULL,
              (VOID **) &VariableServices
              );
  if (VariableServices != NULL) {
    VariableSize = sizeof (SETUP_DATA);
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"Setup",
                                 &gSetupVariableGuid,
                                 NULL,
                                 &VariableSize,
                                 &SystemConfiguration
                                 );
    if (!EFI_ERROR (Status)) {
      FwConfig = SystemConfiguration.FirmwareConfiguration;
      PeiPolicyInitPreMem (FwConfig);
      return EFI_SUCCESS;
    }
  }
  return EFI_NOT_FOUND;
}

static EFI_PEI_NOTIFY_DESCRIPTOR mSiPreMemDefaultPolicyInitNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gSiPreMemDefaultPolicyInitPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) SiPreMemDefaultPolicyInitPpiNotifyCallback
};

/**
  Update PCDs for debug configure data.

  The DebugConfigHob is built by platform code and consumed by PeiDxeSmmDebugPrintErrorLevelLib and
  PeiDxeSmmSerialPortParameterLib library instances.

  @param[in] DebugConfigData     A pointer to the DEBUG_CONFIG_DATA.

**/
VOID
EFIAPI
UpdateDebugConfigPcds (
  IN DEBUG_CONFIG_DATA     *DebugConfigData
  )
{
  PcdSetBoolS (PcdStatusCodeUseSerial, DebugConfigData->UartDebugInterface == 1 && FeaturePcdGet(PcdSerialPortEnable) ? TRUE : FALSE);

  return ;
}

/**
  ARM ec wdt and set timeout value

  @retval     EFI_SUCCESS  The function completes successfully
  @retval     others
**/
#if FixedPcdGetBool(PcdResiliencyEnable) == 1
EFI_STATUS
EFIAPI
ArmEcWdt (
  VOID
  )
{
  EFI_STATUS                      Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *PeiReadOnlyVariablePpi;
  UINT8                           InitSetupFlag;
  UINTN                           Size;
  EC_WDT_R_PARAMETER              ReadData;
  BOOLEAN                         TopSwapStatus;
  UINT8                           WdtTimer;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &PeiReadOnlyVariablePpi
             );
  if (EFI_ERROR (Status)) {
    ASSERT_EFI_ERROR (Status);
    return FALSE;
  }

  TopSwapStatus = SpiIsTopSwapEnabled ();
  ReadData.EcWdtRead = 0;
  Status = BiosEcWdtReadCommand((UINT8 *)(&ReadData));

  DEBUG((DEBUG_INFO, "check ec wdt data and topswap status: %x %d\n", ReadData.EcWdtRead, TopSwapStatus));
  WdtTimer = EC_WDT_TIMEOUT;
  ///
  /// enable ec wdt for resiliency only case, set different timeout for first and normal boot
  ///
  Size = sizeof (InitSetupFlag);
  Status = PeiReadOnlyVariablePpi->GetVariable (PeiReadOnlyVariablePpi, L"InitSetupVariable", &gSetupVariableGuid, NULL, &Size, &InitSetupFlag);
  if (Status == EFI_NOT_FOUND || (Size != sizeof (InitSetupFlag))) {
    DEBUG((DEBUG_INFO, "First boot, set max timeout value as 255 seconds. \n"));
    WdtTimer = EC_WDT_FIRST_BOOT;
  }

  DEBUG((DEBUG_INFO, "arm ec wdt with timeout: %x\n", WdtTimer));

  Status = ArmEcWdtWithTimeOut (WdtTimer);

  return Status;
}
#endif
/**
  This function handles PlatformInit task after PeiReadOnlyVariable2 PPI produced

  @param[in]  PeiServices  Pointer to PEI Services Table.
  @param[in]  NotifyDesc   Pointer to the descriptor for the Notification event that
                           caused this function to execute.
  @param[in]  Ppi          Pointer to the PPI data associated with this function.

  @retval     EFI_SUCCESS  The function completes successfully
  @retval     others
**/
EFI_STATUS
EFIAPI
PlatformInitPreMem (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
  EFI_STATUS                        Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  EFI_BOOT_MODE                     BootMode;
  UINT64                            McD0BaseAddress;
  UINT16                            ABase;
  SETUP_DATA                        SystemConfiguration;
  UINTN                             VariableSize;
  UINT8                             FwConfig;
// AMI_OVERRIDE_START >>> No Use
#if 0
  CHAR16                            BiosVersion[40];
  CHAR16                            ReleaseDate[20];
  CHAR16                            ReleaseTime[20];
  UINTN                             Size;
#endif
// AMI_OVERRIDE_END <<< No Use
  DEBUG_CONFIG_DATA                 DebugConfigData;
  ME_SETUP                          MeSetup;

  PostCode(PLATFORM_INIT_PREMEM_ENTRY);

  if (PcdGetBool (PcdPlatformInitPreMem)) {
    return EFI_SUCCESS;
  } else {
    Status = PcdSetBoolS (PcdPlatformInitPreMem, TRUE);
    ASSERT_EFI_ERROR (Status);
  }

  VariableServices = (EFI_PEI_READ_ONLY_VARIABLE2_PPI *) Ppi;

// AMI_OVERRIDE_START >>> No use.
#if 0
  Status = GetBiosVersionDateTime (BiosVersion, ReleaseDate, ReleaseTime);
  Size = sizeof (BiosVersion);
  PcdSetPtrS (PcdBiosVersion, &Size, &BiosVersion);
  Size = sizeof (ReleaseDate);
  PcdSetPtrS (PcdReleaseDate, &Size, &ReleaseDate);
  Size = sizeof (ReleaseTime);
  PcdSetPtrS (PcdReleaseTime, &Size, &ReleaseTime);
#endif
// AMI_OVERRIDE_END <<< No use.

  PeiServicesGetBootMode (&BootMode);
// AMI_OVERRIDE_START >>> not use.
#if 0
  if ((BootMode != BOOT_IN_RECOVERY_MODE) && (BootMode != BOOT_ON_S3_RESUME)) {
    //
    // Check if flash update might be needed even if there is no Capsule detected.
    //
    if (IsSystemFirmwareUpdateInProgress () || SpiIsTopSwapEnabled ()) {
      PeiServicesSetBootMode (BOOT_ON_FLASH_UPDATE);
    }
  }
#endif
// AMI_OVERRIDE_END <<< not use.

  if (PcdGetBool (PcdEcPresent)) {
    //
    // Set FailSafe Critical Temp & Fan Speed setting
     //
    Status = SetFailSafeFanCtrl (
                PcdGet8(PcdEcFailSafeActionCpuTemp),
                PcdGet8(PcdEcFailSafeActionFanPwm)
              );
    DEBUG ((DEBUG_INFO, " EC FailSafe (CpuTemp,Fan) set to (%d,%d), Status = %r\n",\
              PcdGet8(PcdEcFailSafeActionCpuTemp),PcdGet8(PcdEcFailSafeActionFanPwm), Status));
  }

  VariableSize = sizeof (SETUP_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"Setup",
                               &gSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &SystemConfiguration
                               );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Fail to get System Configuration and set the configuration to production mode!\n"));
    FwConfig = 0;
    PcdSetBoolS (PcdPcieWwanEnable, FALSE);
    PcdSetBoolS (PcdWwanResetWorkaround, FALSE);
  } else {
    FwConfig = SystemConfiguration.FirmwareConfiguration;
    PcdSetBoolS (PcdPcieWwanEnable, SystemConfiguration.WwanEnable);
    PcdSetBoolS (PcdWwanResetWorkaround, SystemConfiguration.WwanResetWorkaround);
  }

  GpioInitEarlyWwanPreMem();
#if FixedPcdGetBool(PcdDTbtEnable) == 1
  if (SystemConfiguration.DiscreteTbtSupport) {
    InstallPeiDTbtPolicy ();
  }
#endif



DEBUG_CODE_BEGIN();
  VariableSize = sizeof (DEBUG_CONFIG_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"DebugConfigData",
                               &gDebugConfigVariableGuid,
                               NULL,
                               &VariableSize,
                               &DebugConfigData
                               );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Failed to get Debug Configuration data variable!\n"));
  } else {
    BuildDebugConfigDataHob (&DebugConfigData);
    UpdateDebugConfigPcds (&DebugConfigData);
  }
DEBUG_CODE_END();

  ///
  ///
  ///
  ///

  //
  // Initialize Intel PEI Platform Policy
  //
#if FixedPcdGet8(PcdFspModeSelection) == 1
  //
  // FSP API mode call the function directly.
  //
  PeiPolicyInitPreMem (FwConfig);
#else
  //
  // FSP Dispatch mode or non-FSP build will depend on DefaultPolicyInit PPI.
  //
  Status = PeiServicesNotifyPpi (&mSiPreMemDefaultPolicyInitNotifyList);
  ASSERT_EFI_ERROR (Status);
#endif

// AMI_OVERRIDE_START >>> not use.
#if 0
  Status = CreateFastBootHob (VariableServices);
  ASSERT_EFI_ERROR (Status);
#endif
// AMI_OVERRIDE_END <<< not use.

  Status = PeiServicesNotifyPpi (&mWdtPpiNotifyList);
  ASSERT_EFI_ERROR (Status);

  Status = PeiServicesNotifyPpi (&mSiPreMemPolicyNotifyList);
  ASSERT_EFI_ERROR (Status);

  Status = PeiServicesNotifyPpi (&mPlatformVoltageInitOnMemoryNotifyList);
  ASSERT_EFI_ERROR (Status);

  ///
  /// Do basic PCH init
  ///
  PlatformPchInit (VariableServices);

  ///
  /// Set what state (S0/S5) to go to when power is re-applied after a power failure (G3 state)
  ///
  SetTheStateToGoAfterG3 (VariableServices);

  ABase = PmcGetAcpiBase ();

  ///
  /// Clear all pending SMI. On S3 clear power button enable so it will not generate an SMI.
  ///
  IoWrite16 (ABase + R_ACPI_IO_PM1_EN, 0);
  IoWrite32 (ABase + R_ACPI_IO_GPE0_EN_127_96, 0);
  ///----------------------------------------------------------------------------------
  ///
  /// BIOS should check the wake status before memory initialization to determine
  /// if ME has reset the system while the host was in a sleep state. If platform was not in a sleep state,
  /// BIOS should ensure a non-sleep exit path is taken by forcing an s5 exit.
  ///
  if (PmcGetSleepTypeAfterWake () == PmcNotASleepState) {
    PmcSetSleepState (PmcS5SleepState);
  }

  if (BootMode == BOOT_ON_S3_RESUME) {
    //
    // A platform PEIM should enable R/W access to E/F segment in the S3 boot path
    // otherwise, this AP wakeup buffer can't be accessed during CPU S3 operation.
    //
    McD0BaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, 0);
    PciSegmentWrite8 (McD0BaseAddress + R_SA_PAM0, 0x30);
    PciSegmentWrite8 (McD0BaseAddress + R_SA_PAM5, 0x33);
    PciSegmentWrite8 (McD0BaseAddress + R_SA_PAM6, 0x33);
  }

  if (BootMode == BOOT_ON_S3_RESUME) {
    PcdSet8S (PcdCRBIdleByPass, 0x0);
  }

  VariableSize = sizeof (ME_SETUP);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"MeSetup",
                               &gMeSetupVariableGuid,
                               NULL,
                               &VariableSize,
                               &MeSetup
                               );
  ASSERT_EFI_ERROR (Status);
  if ((BootMode != BOOT_ON_S3_RESUME) && (MeSetup.ExtendMeMeasuredBoot == TRUE)) {
    PeiServicesNotifyPpi (&mPeiExtendMeMeasuredBootNotifyList);
  }

  ///
  /// Install Pre Memory PPIs
  ///
  Status = PeiServicesInstallPpi (&mPreMemPpiList[0]);
  ASSERT_EFI_ERROR (Status);

  PostCode(PLATFORM_INIT_PREMEM_EXIT);

#if FixedPcdGetBool(PcdResiliencyEnable) == 1
#ifdef MDEPKG_NDEBUG
  if (BootMode != BOOT_ON_S3_RESUME) {
    Status = ArmEcWdt ();
    ASSERT_EFI_ERROR (Status);
  }
#else
  DisArmEcWdt ();
#endif
#endif

  return Status;
}

/**
  Update C10WakePinTerm
**/
VOID
C10WakePinTerm (
  )
{
  EFI_STATUS    Status;
  Status = GpioSetPadElectricalConfig (GPIO_VER2_H_C10_WAKE, GpioTermWpd20K);
  ASSERT_EFI_ERROR (Status);
}

/**
  Update PmcAlertPinTerm
**/
VOID
PmcAlertPinTerm (
  )
{
  EFI_STATUS    Status;
  Status = GpioSetPadElectricalConfig (GPIO_VER2_H_GPP_I0, GpioTermWpu20K);
  ASSERT_EFI_ERROR (Status);
}

/**
  Platform Init before memory PEI module entry point

  @param[in]  FileHandle           Not used.
  @param[in]  PeiServices          General purpose services available to every PEIM.

  @retval     EFI_SUCCESS          The function completes successfully
  @retval     EFI_OUT_OF_RESOURCES Insufficient resources to create database
**/
EFI_STATUS
EFIAPI
PlatformInitAdvancedPreMemEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )
{
  EFI_STATUS     Status;
// AMI_OVERRIDE_START >>> not use.
#if 0
  BIOS_ID_IMAGE  BiosIdImage;
#endif
// AMI_OVERRIDE_END <<< not use.

// AMI_OVERRIDE_START >>> not use.
#if 0
  Status = GetBiosId (&BiosIdImage);

  if (Status == EFI_SUCCESS) {
    DEBUG ((DEBUG_INFO, "+==================================================+\n"));
    DEBUG ((DEBUG_INFO, "| BIOS version [%s]  |\n", &BiosIdImage.BiosIdString));
    DEBUG ((DEBUG_INFO, "+==================================================+\n"));
  }
#endif
// AMI_OVERRIDE_END <<< not use.

  ///
  /// Initialize Nvram to default when checksum computation is failed
  ///
// AMI_OVERRIDE_START - EIP381393 Remove CmosInit because we has CMOS module to handle it.
#if 0
  SecondaryNvRamInit ();
#endif
// AMI_OVERRIDE_END - EIP381393 Remove CmosInit because we has CMOS module to handle it.

  ///@todo it should be moved to Si Pkg.
  ///
  /// Do Early PCH init
  ///
  EarlyPlatformPchInit ();

  //
  // Install ME reset call back function.
  //
  RegisterMeReset ();

  ///
  /// Performing PlatformInitPreMem after PeiReadOnlyVariable2 PPI produced
  ///
  Status = PeiServicesNotifyPpi (&mPreMemNotifyList);

  ///
  /// After code reorangized, memorycallback will run because the PPI is already
  /// installed when code run to here, it is supposed that the InstallEfiMemory is
  /// done before.
  ///
  Status = PeiServicesNotifyPpi (&mMemDiscoveredNotifyList);
  // Add 20K Term to C10 Wake Pin in order to avoid ACPI _L73 storm.
  C10WakePinTerm ();

  // Set term to GpioTermWpu20K for GPP_I0 for PMCALERT#
  PmcAlertPinTerm ();

  return Status;
}
