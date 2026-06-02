/** @file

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

@par Specification Reference:
**/

#include <Uefi.h>
#include <Library/HobLib.h>
#include <Library/PcdLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DxeUpdatePlatformInfoLib.h>
#include <Library/SetupInitLib.h>
#include <MemInfoHob.h>
#include <PlatformBoardConfig.h>
#include <PlatformBoardId.h>
#include <Pins/GpioPinsVer2H.h>
#include <RocketLakeSBoardConfigPatchTable.h>
#include <PcieRegs.h>
#include <Register/PchRegs.h>
#include <Library/PciSegmentLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BoardConfigLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/PreSiliconEnvDetectLib.h>
// APTIOV_OVERRIDE_RC_START : Skip Intel RC patching setup data during POST if SKIP_RC_PATCH_SETUP_DATA is 1.
// EIP555108
#include <Token.h>
// APTIOV_OVERRIDE_RC_END

EFI_STATUS
PatchConfigurationDataInit (
  IN CONFIG_PATCH_STRUCTURE  *ConfigPatchStruct,
  IN UINTN                   ConfigPatchStructSize
  );

VOID
RklSInitPatchConfigurationData (
  VOID
  )
{
  UINT16                  BoardId;
  UINTN                   ConfigPatchStructSize;
  CONFIG_PATCH_STRUCTURE  *PatchTable;
  UINTN                   PatchTableSize;

  BoardId        = PcdGet16 (PcdBoardId);
  PatchTable     = NULL;
  PatchTableSize = 0;

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
    case BoardIdRklSUdimmAep:
    case BoardIdRklSOcUdimmRvp:
      if (BoardId == BoardIdRklSOcUdimmRvp) {
        ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeSOCRvpConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeSOCRvpConfigPatchStruct, ConfigPatchStructSize);
      } else if ((BoardId == BoardIdRklSSodimmErb) || (BoardId == BoardIdRklSSodimmRvp)) {
        ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeSSoDdr4RvpConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeSSoDdr4RvpConfigPatchStruct, ConfigPatchStructSize);
      }
      else {
        ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeSDdr4RvpConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeSDdr4RvpConfigPatchStruct, ConfigPatchStructSize);
      }
      if (IsCmlCpu ()) {
        ConfigPatchStructSize = SIZE_OF_TABLE (mCometLakeSConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mCometLakeSConfigPatchStruct, ConfigPatchStructSize);
      } else {
        ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeSConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeSConfigPatchStruct, ConfigPatchStructSize);
        // Set SA GV configuration for 4L and 6L boards
        if ((BoardId == BoardIdRklSUdimm4Erb) || (BoardId == BoardIdRklSUdimm4Rvp)) {
          ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeS4LSetupConfigPatchTable, CONFIG_PATCH_STRUCTURE);
          UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeS4LSetupConfigPatchTable, ConfigPatchStructSize);
        } else if ((BoardId == BoardIdRklSUdimm6Erb) || (BoardId == BoardIdRklSUdimm6Rvp)) {
          ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeS6LSetupConfigPatchTable, CONFIG_PATCH_STRUCTURE);
          UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeS6LSetupConfigPatchTable, ConfigPatchStructSize);
        }
      }
      if (IsPchH () && (PchStepping () == PCH_A0)) {
        ConfigPatchStructSize = SIZE_OF_TABLE (mRklSPchA0ConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
        UpdatePatchTable (&PatchTable, &PatchTableSize, mRklSPchA0ConfigPatchStruct, ConfigPatchStructSize);
      }
      break;

    default:
      break;
  }

#if FixedPcdGet8(PcdEmbeddedEnable) == 0x1
// AMI_OVERRIDE_START >>> EIP530637 - GCC build fail
#if 0
  ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeEmbeddedConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
  UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeEmbeddedConfigPatchStruct, ConfigPatchStructSize);
#else
  ConfigPatchStructSize = SIZE_OF_TABLE (mRocketLakeSEmbeddedConfigPatchStruct, CONFIG_PATCH_STRUCTURE);
  UpdatePatchTable (&PatchTable, &PatchTableSize, mRocketLakeSEmbeddedConfigPatchStruct, ConfigPatchStructSize);
#endif
// AMI_OVERRIDE_START <<< EIP530637 - GCC build fail
#endif

  PatchConfigurationDataInit (PatchTable, PatchTableSize);
  FreePatchTable (&PatchTable, &PatchTableSize);
}

STATIC
EFI_STATUS
BoardHookPlatformSetup (
  VOID *Content
  )
{
  ((SETUP_VOLATILE_DATA *)Content)->PlatId = PcdGet16 (PcdBoardId);

  return RETURN_SUCCESS;
}

/**
 Init Misc Platform Board Config Block.

 @param[in]  VOID

 @retval VOID
**/
VOID
RklSBoardMiscInit (
  VOID
)
{
  UINT16    BoardId;
  BoardId = PcdGet16(PcdBoardId);

  PcdSet64S (PcdFuncBoardHookPlatformSetupOverride, (UINT64) (UINTN) BoardHookPlatformSetup);

  //
  // PLN SUPPORT
  //
  switch (BoardId) {
    default:
      PcdSet8S (PcdM2SsdRootPort1Number, 17);
      break;
  }

}

VOID
RklSBoardSmbiosInit (
  VOID
  )
{
  PcdSet64S (PcdSmbiosFabBoardName, (UINTN) PcdGetPtr (PcdBoardName));
  //
  // @todo : Update Slot Entry Table for all the supported boards using below PCD.
  //  This PCD follows SYSTEM_SLOT_ENTRY structure in \Include\SmbiosPlatformInfoDefinition.h
  //PcdSet64S (PcdSmbiosMainSlotEntry, NULL);
}

VOID
RklSUpdateDimmPopulation (
  VOID
  )
{
  MEMORY_INFO_DATA_HOB    *MemInfo;
  UINT8                   Slot0;
  UINT8                   Slot1;
  UINT8                   Slot2;
  UINT8                   Slot3;
  CONTROLLER_INFO         *ControllerInfo;
  EFI_HOB_GUID_TYPE       *GuidHob;

  GuidHob = NULL;
  MemInfo = NULL;

  GuidHob = GetFirstGuidHob (&gSiMemoryInfoDataGuid);
  ASSERT (GuidHob != NULL);

  if (GuidHob != NULL) {
    MemInfo = (MEMORY_INFO_DATA_HOB *) GET_GUID_HOB_DATA (GuidHob);
  }

  if (MemInfo != NULL) {
    if (PcdGet8 (PcdPlatformFlavor) == FlavorDesktop ||
        PcdGet8 (PcdPlatformFlavor) == FlavorUpServer ||
        PcdGet8 (PcdPlatformFlavor) == FlavorWorkstation) {
      DEBUG ((DEBUG_INFO, "Checking Dimm Population\n"));

      ControllerInfo = &MemInfo->Controller[0];
      Slot0 = ControllerInfo->ChannelInfo[0].DimmInfo[0].Status;
      Slot1 = ControllerInfo->ChannelInfo[0].DimmInfo[1].Status;
      Slot2 = ControllerInfo->ChannelInfo[1].DimmInfo[0].Status;
      Slot3 = ControllerInfo->ChannelInfo[1].DimmInfo[1].Status;

      //
      // Channel 0          Channel 1
      // Slot0   Slot1      Slot0   Slot1            - Population       AIO board
      // 0          0          0          0          - Invalid        - Invalid
      // 0          0          0          1          - Valid          - Invalid
      // 0          0          1          0          - Invalid        - Valid
      // 0          0          1          1          - Valid          - Valid
      // 0          1          0          0          - Valid          - Invalid
      // 0          1          0          1          - Valid          - Invalid
      // 0          1          1          0          - Invalid        - Invalid
      // 0          1          1          1          - Valid          - Invalid
      // 1          0          0          0          - Invalid        - Valid
      // 1          0          0          1          - Invalid        - Invalid
      // 1          0          1          0          - Invalid        - Valid
      // 1          0          1          1          - Invalid        - Valid
      // 1          1          0          0          - Valid          - Valid
      // 1          1          0          1          - Valid          - Invalid
      // 1          1          1          0          - Invalid        - Valid
      // 1          1          1          1          - Valid          - Valid
      //

      if ((Slot0 && (Slot1 == 0)) || (Slot2 && (Slot3 == 0))) {
        PcdSetBoolS (PcdDimmPopulationError, TRUE);
      }
    }
  }
}

/**
  Enable Tier2 GPIO Sci wake capability.

  @retval EFI_SUCCESS   The function completed successfully.
**/
EFI_STATUS
RklSTier2GpioWakeSupport (
  VOID
  )
{
  BOOLEAN Tier2GpioWakeEnable;

  Tier2GpioWakeEnable = FALSE;

  //
  // Root port #04: M.2 WLAN
  // or PEG port
  //
  if (IsPcieEndPointPresent (3) || IsPegPresent ()) {
   Tier2GpioWakeEnable = TRUE;
  }

  PcdSetBoolS (PcdGpioTier2WakeEnable, Tier2GpioWakeEnable);

  return EFI_SUCCESS;
}

/**
  A hook for board-specific initialization after PCI enumeration.

  @retval EFI_SUCCESS   The board initialization was successful.
**/
EFI_STATUS
EFIAPI
RklSBoardInitAfterPciEnumeration (
  VOID
  )
{
  DEBUG ((DEBUG_INFO, "RklSBoardInitAfterPciEnumeration\n"));

// APTIOV_OVERRIDE_RC_START : Skip Intel RC patching setup data during POST if SKIP_RC_PATCH_SETUP_DATA is 1.
// EIP555108
#if SKIP_RC_PATCH_SETUP_DATA != 1
  RklSInitPatchConfigurationData ();
#endif
// APTIOV_OVERRIDE_RC_END

  RklSTier2GpioWakeSupport ();

  RklSBoardMiscInit();

  RklSBoardSmbiosInit ();

  UpdatePlatformInfo ();

  return EFI_SUCCESS;
}

/**
  A hook for board-specific functionality for the ReadyToBoot event.

  @retval EFI_SUCCESS   The board initialization was successful.
**/
EFI_STATUS
EFIAPI
RklSBoardInitReadyToBoot (
  VOID
  )
{
  DEBUG ((DEBUG_INFO, "RklSBoardInitReadyToBoot\n"));

  RklSUpdateDimmPopulation ();

  return EFI_SUCCESS;
}

/**
  A hook for board-specific functionality for the ExitBootServices event.

  @retval EFI_SUCCESS   The board initialization was successful.
**/
EFI_STATUS
EFIAPI
RklSBoardInitEndOfFirmware (
  VOID
  )
{
  DEBUG ((DEBUG_INFO, "RklSBoardInitEndOfFirmware\n"));

  return EFI_SUCCESS;
}
