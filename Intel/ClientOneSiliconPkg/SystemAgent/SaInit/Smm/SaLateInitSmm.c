/** @file
  This SMM driver will handle SA relevant late initialization

@copyright
  INTEL CONFIDENTIAL
  Copyright 2012 - 2020 Intel Corporation.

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

@par Specification Reference:
**/
#include <Library/BaseLib.h>
#include <Base.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/IoLib.h>
#include <Library/HobLib.h>
#include <Library/SaPlatformLib.h>
#include <Protocol/SmmIoTrapDispatch2.h>
#include "SaLateInitSmm.h"
#include <CpuRegs.h>
#include <Library/PciSegmentLib.h>
#include <CpuDataStruct.h>
#include <CpuPcieHob.h>
#include <CpuPcieHobGen3.h>
#include <Protocol/SaIotrapSmi.h>
#include <PchPcieRpConfig.h>
#include <Library/GraphicsInfoFruLib.h>
#include <SaConfigHob.h>
#include "CpuPcieInfo.h"
#include <Register/CpuPcieRegs.h>
#include <Library/CpuPlatformLib.h>
#include <IndustryStandard/Pci30.h>
#include <Register/IgdRegs.h>
#include <Register/SaPcieDmiRegs.h>
#include <Register/CommonMsr.h>
#include <Library/CpuPcieRpLib.h>
#include <Library/SaPcieLib.h>

typedef enum {
  EnumSaSmiCallbackForMaxPayLoad,
  EnumSaSmiCallbackForSaSaveRestore,
  EnumSaSmiCallbackForLateInit,
  EnumSaSmiCallbackForS3resume,
  EnumSaSmiCallbackMax
} SMI_OPERATION;

GLOBAL_REMOVE_IF_UNREFERENCED UINT8                           mSaSmiCallbackPhase      = EnumSaSmiCallbackForMaxPayLoad;
GLOBAL_REMOVE_IF_UNREFERENCED EFI_SMM_IO_TRAP_DISPATCH2_PROTOCOL        *mPchIoTrap;
GLOBAL_REMOVE_IF_UNREFERENCED EFI_SMM_SX_DISPATCH2_PROTOCOL             *mSxDispatch;


typedef struct {
  UINT64  BaseAddr;
  UINT32  Offset;
  UINT32  AndMask;
  UINT32  OrMask;
} BOOT_SCRIPT_REGISTER_SETTING;

typedef union {
  struct {
    UINT32  Low;
    UINT32  High;
  } Data32;
  UINT64 Data;
} UINT64_STRUCT;

///
/// SA PCI Registers to save for S3 resume
///
extern GLOBAL_REMOVE_IF_UNREFERENCED UINTN mSaChipsetPciRegistersTable[];

///
/// SA IGFX PCI Registers to save for S3 resume
///
extern GLOBAL_REMOVE_IF_UNREFERENCED UINTN mSaIgfxPciRegistersTable[];

extern GLOBAL_REMOVE_IF_UNREFERENCED UINT64                          mDeviceCapMmBaseSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT32                          mDeviceExtCapLtrOffsetSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT32                          mDeviceExtCapVcOffsetSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT32                          mDeviceBusNumberSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT8                           mDeviceAspmSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mDeviceLtrObffSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mDeviceMaxSnoopLatencySave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mDeviceMaxNoSnoopLatencySave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT8                           mDeviceTcxVc0MappingSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mDeviceControlRegisterSave [MAX_SUPPORTED_ROOT_BRIDGE_NUMBER][MAX_SUPPORTED_DEVICE_NUMBER];

extern GLOBAL_REMOVE_IF_UNREFERENCED UINT8                           mPAMSave [MAX_PAM_REG_COUNT];

///
/// Store required policy setting in global variables.
///
extern GLOBAL_REMOVE_IF_UNREFERENCED CPU_PCIE_ASPM_CONFIG            mPegAspmPerPort[MAX_SUPPORTED_ROOT_BRIDGE_NUMBER];
extern GLOBAL_REMOVE_IF_UNREFERENCED BOOLEAN                         mCridEnable;
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mSnoopLatencyOvrValue;
extern GLOBAL_REMOVE_IF_UNREFERENCED UINT16                          mNonSnoopLatencyOvrValue;
extern GLOBAL_REMOVE_IF_UNREFERENCED CPU_PCIE_PWR_OPT                mPegPwrOpt[SA_PEG_MAX_FUN];

extern GLOBAL_REMOVE_IF_UNREFERENCED UINT8                           mMaxBusNumberSupported;
extern GLOBAL_REMOVE_IF_UNREFERENCED EFI_STATUS                      mEnumStatus;

/**
  A SMI callback to do SA relevant late initialization

  @param[in] DispatchHandle  - The handle of this callback, obtained when registering
  @param[in] DispatchContext - Pointer to the EFI_SMM_IO_TRAP_DISPATCH_CALLBACK_CONTEXT
**/
VOID
EFIAPI
SaIoTrapSmiCallback (
  IN  EFI_HANDLE                            DispatchHandle,
  IN CONST VOID                             *CallbackContext,
  IN OUT VOID                               *CommBuffer,
  IN OUT UINTN                              *CommBufferSize
  )
{

  if (mSaSmiCallbackPhase == EnumSaSmiCallbackMax) {
    return;
  }
  if (mSaSmiCallbackPhase == EnumSaSmiCallbackForMaxPayLoad) {
    if (GetCpuFamily () == EnumCpuCmlDtHalo || GetCpuFamily () == EnumCpuCmlUlt) {
      SaPcieEnumCallback ();
    }
    ///
    /// Switch to next phase
    ///
    mSaSmiCallbackPhase = EnumSaSmiCallbackForSaSaveRestore;
  } else if (mSaSmiCallbackPhase == EnumSaSmiCallbackForSaSaveRestore) {
    ///
    /// Save platform registers including IGFX BAR & COMMAND registers and PAM
    ///
    SaSaveRestorePlatform (TRUE);
    ///
    /// Switch to next phase
    ///
    mSaSmiCallbackPhase = EnumSaSmiCallbackForLateInit;
  } else if (mSaSmiCallbackPhase == EnumSaSmiCallbackForLateInit) {
    ///
    /// Expected to execute in ReadyToBoot point (after OROM)
    ///
    if (GetCpuFamily () == EnumCpuCmlDtHalo || GetCpuFamily () == EnumCpuCmlUlt) {
      SaPcieConfigAfterOpRom ();
    }
    ///
    /// Switch to next phase
    ///
    mSaSmiCallbackPhase = EnumSaSmiCallbackForS3resume;
  } else if (mSaSmiCallbackPhase == EnumSaSmiCallbackForS3resume) {
    ///
    /// Expected to execute in end of S3 resume flow
    ///
    SaS3ResumeCallback ();
  }
}

/**
  Force keep GT into RC6 state

  @retval EFI_SUCCESS    - GT RC6 MSR programmed successfully
**/
EFI_STATUS
EFIAPI
ForceGtRc6 (
  VOID
  )
{
  MSR_PFAT_GT_SLEEP_CMDSTS_REGISTER  MsrGtSleepCmdSts;

  ///
  /// Set bit 0 in MSR_PFAT_GT_SLEEP_CMDSTS (118h) to force keep GT RC6.
  ///
  MsrGtSleepCmdSts.Uint64 = AsmReadMsr64 (MSR_PFAT_GT_SLEEP_CMDSTS);
  MsrGtSleepCmdSts.Bits.MailboxInternalPcodeKeepGtRc6 = 1;
  AsmWriteMsr64 (MSR_PFAT_GT_SLEEP_CMDSTS, MsrGtSleepCmdSts.Uint64);

  return EFI_SUCCESS;
}

/**
  Initializes the SA SMM handler

  @param[in] ImageHandle - The image handle of Wake On Lan driver
  @param[in] SystemTable - The standard EFI system table

  @retval EFI_SUCCESS    - SA SMM handler was installed or not necessary
  @retval EFI_NOT_FOUND  - Fail to register SMI callback or required protocol/hob missing.
**/
EFI_STATUS
EFIAPI
SaLateInitSmmEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  EFI_SMM_IO_TRAP_REGISTER_CONTEXT          PchIoTrapContext;
  EFI_HANDLE                                PchIoTrapHandle;
  CPU_PCIE_HOB                              *CpuPcieHob = NULL;
  SA_PEG_HOB                                *SaPegHobGen3 = NULL;
  SA_POLICY_PROTOCOL                        *SaPolicy;
  SA_IOTRAP_SMI_PROTOCOL                    *SaIotrapSmiProtocol;
  EFI_STATUS                                Status;
  BOOLEAN                                   InitPcieAspmAfterOprom = FALSE;
#endif

  DEBUG ((DEBUG_INFO, "SaLateInitSmmEntryPoint()\n"));

  //
  // Force RC6 for DisplayOnly SKU
  //
  if (IsDisplayOnlySku()) {
    ForceGtRc6 ();
  }

#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  if (IsCpuPcieGen3 ()) {
    SaPegHobGen3 = (SA_PEG_HOB *) GetFirstGuidHob (&gSaPegHobGuid);
    Status = EFI_NOT_FOUND;
    if (SaPegHobGen3 == NULL) {
      DEBUG ((DEBUG_INFO, "CPU PCIE HOB Not found\n"));
      ASSERT (SaPegHobGen3 != NULL);
      return Status;
    }
    InitPcieAspmAfterOprom = SaPegHobGen3->InitPcieAspmAfterOprom;
  } else {
    CpuPcieHob = (CPU_PCIE_HOB *) GetFirstGuidHob (&gCpuPcieHobGuid);
    Status = EFI_NOT_FOUND;
    if (CpuPcieHob == NULL) {
      DEBUG ((DEBUG_INFO, "CPU PCIE HOB Not found\n"));
      ASSERT (CpuPcieHob != NULL);
      return Status;
    }
    InitPcieAspmAfterOprom = CpuPcieHob->InitPcieAspmAfterOprom;
  }

  ///
  /// Locate the PCH Trap dispatch protocol
  ///
  Status = gSmst->SmmLocateProtocol (&gEfiSmmIoTrapDispatch2ProtocolGuid, NULL, (VOID **) &mPchIoTrap);
  ASSERT_EFI_ERROR (Status);
  Status = gSmst->SmmLocateProtocol (&gEfiSmmSxDispatch2ProtocolGuid, NULL, (VOID**) &mSxDispatch);
  ASSERT_EFI_ERROR (Status);
  if (Status == EFI_SUCCESS) {
    if (InitPcieAspmAfterOprom == TRUE) {
      ///
      /// Register SMI callback to initialize PCIe ASPM after OPROM
      ///
      PchIoTrapContext.Type     = ReadWriteTrap;
      PchIoTrapContext.Length   = 4;
      PchIoTrapContext.Address  = 0;
      Status = mPchIoTrap->Register (
                            mPchIoTrap,
                            (EFI_SMM_HANDLER_ENTRY_POINT2) SaIoTrapSmiCallback,
                            &PchIoTrapContext,
                            &PchIoTrapHandle
                            );
      ASSERT_EFI_ERROR (Status);
      if (Status == EFI_SUCCESS) {
        ///
        /// Initialize module global variables - Stepping ID and Policy for runtime SMI handler
        /// Get the platform setup policy.
        ///
        Status = gBS->LocateProtocol (&gSaPolicyProtocolGuid, NULL, (VOID **) &SaPolicy);
        ASSERT_EFI_ERROR (Status);
        if (SaPolicy != NULL) {
          CpuPcieInitPolicy (SaPolicy);
        }
        ///
        /// Install the SA IOTRAP SMI protocol
        ///
        (gBS->AllocatePool) (EfiBootServicesData, sizeof (SA_IOTRAP_SMI_PROTOCOL), (VOID **)&SaIotrapSmiProtocol);
        SaIotrapSmiProtocol->SaIotrapSmiAddress = PchIoTrapContext.Address;
        Status = gBS->InstallMultipleProtocolInterfaces (
                        &ImageHandle,
                        &gSaIotrapSmiProtocolGuid,
                        SaIotrapSmiProtocol,
                        NULL
                        );
        DEBUG ((DEBUG_INFO, "SA Iotrap address=%X\n", SaIotrapSmiProtocol->SaIotrapSmiAddress));
      }
    } else {
      ///
      /// If ASPM policy is set to "Before OPROM", this SMI callback is not necessary
      /// Ensure the SMI callback handler will directly return and continue the POST.
      ///
      mSaSmiCallbackPhase = EnumSaSmiCallbackMax;
      Status = EFI_SUCCESS;
    }
  }

  if (!IsCpuPcieGen3 ()) {
    Status = InitializeCpuPcieSmm (ImageHandle, SystemTable);
    ASSERT_EFI_ERROR (Status);
  }

  if (Status != EFI_SUCCESS) {
    DEBUG ((DEBUG_ERROR, "Failed to register SaIotrapSmiCallback!\n"));
    ///
    /// System will halt when failing to register required SMI handler
    ///
    CpuDeadLoop ();
  }
#endif
  return EFI_SUCCESS;
}
