/** @file
  Implementation of PeiBoardConfigLib.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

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

#include <Library/MemoryAllocationLib.h>
#include <PiPei.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/PostCodeLib.h>
#include <Library/TimerLib.h>
#include <Library/EcMiscLib.h>
#include <Library/PeiDxeBoardIdsLib.h>
#include <Library/GpioLib.h>
#include <PlatformBoardType.h>
#include <PlatformBoardId.h>
#include <PlatformBoardConfig.h>
#include <Library/SiliconInitLib.h>
#include <OemSetup.h>
#include <SetupVariable.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/PeiServicesLib.h>
#include <Library/PmcLib.h>
#include <Guid/BootStateCapsule.h>
#include <Pins/GpioPinsVer2H.h>
#include <Library/BaseMemoryLib.h>


#define STALL_TIME                  1000000 // 1,000,000 microseconds = 1 second

extern VOID It8688SioParallelPortInit (VOID);
extern VOID It8688SioEcInit (VOID);
/**
  Returns the BoardId ID of the platform from the EC for Mobile.

  @param[in]  BoardId           BoardId ID as determined through the EC.

  @retval     EFI_SUCCESS       The function completed successfully.
  @retval     EFI_DEVICE_ERROR  EC fails to respond.
**/
EFI_STATUS
EFIAPI
InternalGetBoardId (
  OUT UINT16          *BoardId
  )
{
  EFI_STATUS    Status;
  BOARD_ID_INFO EcBoardInfo;

  Status = EFI_SUCCESS;

  //
  // Return BoardIdUnknown1 in case of error.
  //
  *BoardId = BoardIdUnknown1;

  EcBoardInfo.Raw = 0;
  Status = GetBoardInfo ((UINT16 *)&EcBoardInfo);
  DEBUG ((DEBUG_INFO, "Raw Board ID from EC is 0x%x\n", EcBoardInfo.Raw));

  if (Status == EFI_SUCCESS) {
    *BoardId = (UINT16)EcBoardInfo.RklRvpFields.BoardId;
    *BoardId &= 0x03F;
    PcdSet16S (PcdBoardId, (UINT16) (EcBoardInfo.RklRvpFields.BoardId));
    PcdSet16S (PcdBoardBomId, (UINT16) (EcBoardInfo.RklRvpFields.BomId));
    PcdSet16S (PcdBoardRev, (UINT16) (EcBoardInfo.RklRvpFields.FabId));
    PcdSetBoolS (PcdSpdPresent, (BOOLEAN) (EcBoardInfo.RklRvpFields.SpdPresent));
    DEBUG ((DEBUG_INFO, "Fields.BoardId from EC is 0x%x\n", PcdGet16 (PcdBoardId)));
    DEBUG ((DEBUG_INFO, "Fields.BomId from EC is 0x%x\n", PcdGet16 (PcdBoardBomId)));
    DEBUG ((DEBUG_INFO, "Fields.FabId from EC is 0x%x\n", PcdGet16 (PcdBoardRev)));
    DEBUG ((DEBUG_INFO, "Fields.SpdPresent from EC = %x\n", PcdGetBool (PcdSpdPresent)));
  } else {
    DEBUG ((DEBUG_ERROR, "Failed to get Board ID from EC\n"));
  }

  return Status;
}

/**
  This function update board configuartion based on the board id

  @param [in] BoardId                 Board ID index

  @retval  EFI_SUCCESS                The function completed successfully.
  @retval  EFI_OUT_OF_RESOURCES       Unable to allocate required resources.
**/
EFI_STATUS
InternalUpdateRvpBoardConfig (
  IN UINT16         BoardId
  )
{
  UINT8         BoardType;
  UINT8         PlatformType;
  UINT8         PlatformFlavor;
  UINT16        Index;
  EFI_STRING    BoardName;
  UINTN         StrSize;

  //
  // Get Board Name based on BoardId
  //
  BoardName = NULL;
  for (Index = 0; Index < mSizeOfmBoardIndex; Index++) {
    if (BoardId == mBoardNameIndex [Index].BoardIdIndex) {
      StrSize = StrLen (mBoardNameIndex [Index].BoardIdString) + 1;
      BoardName = AllocateZeroPool (StrSize * sizeof (CHAR16));
      if (BoardName == NULL) {
        return EFI_OUT_OF_RESOURCES;
      }
      StrCpyS (BoardName, StrSize, mBoardNameIndex [Index].BoardIdString);
      StrSize *= sizeof (CHAR16);
      PcdSetPtrS (PcdBoardName, &StrSize, BoardName);
      break;
    }
  }

  //
  // Update Board Type/Platform Type/Platform Flavor
  //
  switch (BoardId) {
    //
    // RKL Boards
    //
    case BoardIdTglUDdr4:
      BoardType      = BoardTypeRvp;
      PlatformType   = TypeUltUlx;
      PlatformFlavor = FlavorMobile;
      if (PcdSet64S (PcdAcpiDefaultOemTableId, ACPI_OEM_TABLE_ID_RKL_ULT) != EFI_SUCCESS) {
         DEBUG ((DEBUG_INFO, "Set PcdAcpiDefaultOemTableId error!!!\n"));
      }
      break;
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
    case BoardIdRklSUdimmAep:
      BoardType      = BoardTypeRvp;
      PlatformType   = TypeTrad;
      PlatformFlavor = FlavorDesktop;
      PcdSetBoolS (PcdUsbTypeCSupport, TRUE);
      if (PcdSet64S (PcdAcpiDefaultOemTableId, ACPI_OEM_TABLE_ID_RKL) != EFI_SUCCESS) {
         DEBUG ((DEBUG_INFO, "Set PcdAcpiDefaultOemTableId error!!!\n"));
      }
      break;
    case BoardIdRklSOcUdimmRvp:
      BoardType      = BoardTypeRvp;
      PlatformType   = TypeTrad;
      PlatformFlavor = FlavorDesktop;
      PcdSetBoolS (PcdUsbTypeCSupport, FALSE);
      if (PcdSet64S (PcdAcpiDefaultOemTableId, ACPI_OEM_TABLE_ID_RKL) != EFI_SUCCESS) {
         DEBUG ((DEBUG_INFO, "Set PcdAcpiDefaultOemTableId error!!!\n"));
      }
      break;
    default:
      BoardType      = BoardTypeRvp;
      PlatformType   = TypeUnknown;
      PlatformFlavor = FlavorUnknown;
      break;
  }

  PcdSet8S (PcdBoardType, BoardType);
  PcdSet8S (PcdPlatformType, PlatformType);
  PcdSet8S (PcdPlatformFlavor, PlatformFlavor);

  DEBUG ((DEBUG_INFO, "PcdAcpiDefaultOemTableId is 0x%llX\n", PcdGet64 (PcdAcpiDefaultOemTableId)));
  return EFI_SUCCESS;
}

/**
  This function call checks if valid Board information is available in the stored region
  on the previous boot and restores them.

  @retval    TRUE    Valid Board information is available and restored successfully.
  @retval    FALSE   No valid Board information found.
**/
BOOLEAN
IsValidBoardInformationStored (
  VOID
  )
{
  EFI_STATUS                        Status;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI  *VariablePpi;
  UINTN                             Size;
  SETUP_DATA                        SetupData;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **)&VariablePpi
             );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : Read Only Variable PPI is not found.\n"));
    return FALSE;
  }

  //
  // 1. Check if Board information variables are available in NV storage.
  //    @todo decouple Board information variables from SETUP_DATA.
  Size = sizeof (SETUP_DATA);
  Status = VariablePpi->GetVariable (
                          VariablePpi,
                          L"Setup",
                          &gSetupVariableGuid,
                          NULL,
                          &Size,
                          &SetupData
                          );
  if (!EFI_ERROR (Status) && (SetupData.BoardId != BoardIdUnknown1) && (SetupData.BoardId != 0)) {
    DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : Found Board information variables in NV storage.\n"));
  } else {
    DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : Board information variables are not stored in NV storage.\n"));
    return FALSE;
  }

  //
  // 2. Check if this is NOT the first boot after BIOS/EC update by Capsule update.
  //
#if FixedPcdGetBool(PcdCapsuleEnable) == 1
  {
    BOOLEAN  BootStateAfterCapsule;

    Size = sizeof (BOOLEAN);
    BootStateAfterCapsule = TRUE;
    Status = VariablePpi->GetVariable (
                            VariablePpi,
                            BOOT_STATE_AFTER_CAPSULE_VARIABLE_NAME,
                            &gBootStateAfterCapsuleGuid,
                            NULL,
                            &Size,
                            &BootStateAfterCapsule
                            );
    if (EFI_ERROR (Status) || BootStateAfterCapsule) {
      DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : BootStateAfterCapsule variable is not present or TRUE.\n"));
      DEBUG ((DEBUG_INFO, "This is the very first boot after BIOS flash or Capsule update for EC/BIOS.\n"));
      return FALSE;
    }
  }
#endif

  //
  // 3. Check if this is NOT the first boot after RTC clear.
  //    Technically Board information variables are not impacted by RTC clear, but check for fail safe to force to read EC.
  if (!PmcIsRtcBatteryGood ()) {
    DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : This is the very first boot after RTC clear.\n"));
    return FALSE;
  }

  /*
    Note : The check logic #1-#3 do not capture the following scenario. Recommendation is to do RTC clear to support those.
     - EC is updated by flash programming tool.
     - HW rework is performed on the board for BomId, FabId or BoardID update.
  */

  DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : Valid Board information is available.\n"));

  //
  // Restore the valid Board information to PCDs
  //
  DEBUG ((DEBUG_INFO, "IsValidBoardInformationStored : Restoring Board information.\n"));
  PcdSetBoolS(PcdEcPresent, SetupData.EcPresent);
  PcdSet8S(PcdEcEspiFlashSharingMode, SetupData.EcEspiFlashSharingMode);
  PcdSet8S(PcdEcMajorRevision, SetupData.EcMajorRevision);
  PcdSet8S(PcdEcMinorRevision, SetupData.EcMinorRevision);

  DEBUG((DEBUG_INFO, "  +==============================================+\n"));
  DEBUG((DEBUG_INFO, "  | EC Major Revision: %02X  EC Minor Revision: %02X |\n", SetupData.EcMajorRevision, SetupData.EcMinorRevision));
  DEBUG((DEBUG_INFO, "  +==============================================+\n"));

  PcdSet16S(PcdBoardId, SetupData.BoardId);
  PcdSet16S(PcdBoardBomId, SetupData.BoardBomId);
  PcdSet16S(PcdBoardRev, SetupData.FabId);
  PcdSetBoolS(PcdSpdPresent, SetupData.SpdPresent);
  PcdSet8S(PcdPlatformGeneration, SetupData.PlatformGeneration);

  DEBUG((DEBUG_INFO, "  BoardId is 0x%x\n", PcdGet16(PcdBoardId)));
  DEBUG((DEBUG_INFO, "  BomId is 0x%x\n", PcdGet16(PcdBoardBomId)));
  DEBUG((DEBUG_INFO, "  FabId is 0x%x\n", PcdGet16(PcdBoardRev)));
  DEBUG((DEBUG_INFO, "  SpdPresent = %x\n", PcdGetBool(PcdSpdPresent)));

  return TRUE;
}

BOOLEAN
InternalDetectOcBoard (
  IN OUT UINT16       *BoardId,
  IN OUT UINT16       *BomId
  )
{
  UINT8        GetBoardId;
  GPIO_CONFIG  GpioConfig;
  UINT32       BoardIdBit7GpioVal = 0;
  UINT32       BoardIdBit6GpioVal = 0;
  UINT32       BoardIdBit5GpioVal = 0;
  UINT32       BoardIdBit4GpioVal = 0;
  UINT32       BoardIdBit3GpioVal = 0;
  UINT32       BoardIdBit2GpioVal = 0;
  UINT32       BoardIdBit1GpioVal = 0;
  UINT32       BoardIdBit0GpioVal = 0;
  GPIO_CONFIG  GpioConfig10;
  GPIO_CONFIG  GpioConfig11;
  GPIO_CONFIG  GpioConfig12;
  GPIO_CONFIG  GpioConfig13;
  GPIO_CONFIG  GpioConfig14;
  GPIO_CONFIG  GpioConfig15;
  GPIO_CONFIG  GpioConfig16;
  GPIO_CONFIG  GpioConfig17;

  ZeroMem (&GpioConfig, sizeof(GPIO_CONFIG));
  GpioConfig.PadMode = GpioPadModeGpio;
  GpioConfig.HostSoftPadOwn = GpioHostOwnGpio;
  GpioConfig.Direction = GpioDirIn;
  GpioConfig.OutputState = GpioOutDefault;
  GpioConfig.InterruptConfig = GpioIntDis;
  GpioConfig.PowerConfig = GpioPlatformReset;
  GpioConfig.ElectricalConfig = GpioTermNone;

  //
  // Save GPIO config
  //
  GpioGetPadConfig (GPIO_VER2_H_GPP_H10, &GpioConfig10);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H11, &GpioConfig11);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H12, &GpioConfig12);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H13, &GpioConfig13);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H14, &GpioConfig14);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H15, &GpioConfig15);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H16, &GpioConfig16);
  GpioGetPadConfig (GPIO_VER2_H_GPP_H17, &GpioConfig17);

  //
  // Set GPIO Direction In
  //
  GpioSetPadConfig (GPIO_VER2_H_GPP_H10, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H11, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H12, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H13, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H14, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H15, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H16, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_H17, &GpioConfig);

  //
  // Get GPIO value
  //
  GpioGetInputValue (GPIO_VER2_H_GPP_H10, &BoardIdBit0GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H11, &BoardIdBit1GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H12, &BoardIdBit2GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H13, &BoardIdBit3GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H14, &BoardIdBit4GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H15, &BoardIdBit5GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H16, &BoardIdBit6GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_H17, &BoardIdBit7GpioVal);

  GetBoardId = (UINT8) ((BoardIdBit5GpioVal << 5) | (BoardIdBit4GpioVal << 4) | (BoardIdBit3GpioVal << 3) | (BoardIdBit2GpioVal << 2) | (BoardIdBit1GpioVal << 1) | BoardIdBit0GpioVal);
  if (GetBoardId == BoardIdRklSOcUdimmRvp) {
    *BoardId = (UINT16) GetBoardId;
    *BomId = (UINT16) ((BoardIdBit7GpioVal << 1) | BoardIdBit6GpioVal);
    DEBUG ((DEBUG_INFO, "OC Fab2 board ID detected 0x%X\n", GetBoardId));
    DEBUG ((DEBUG_INFO, "Bom Id is 0x%x\n",*BomId));
    return TRUE;
  } else {
    //
    // If not OC baord, restore GPIO setting.
    //
    GpioSetPadConfig (GPIO_VER2_H_GPP_H10, &GpioConfig10);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H11, &GpioConfig11);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H12, &GpioConfig12);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H13, &GpioConfig13);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H14, &GpioConfig14);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H15, &GpioConfig15);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H16, &GpioConfig16);
    GpioSetPadConfig (GPIO_VER2_H_GPP_H17, &GpioConfig17);
    return FALSE;
  }
}

BOOLEAN
InternalDetectOcFab3Board (
  IN OUT UINT16       *BoardId,
  IN OUT UINT16       *BomId
  )
{
  UINT8        GetBoardId;
  GPIO_CONFIG  GpioConfig;
  UINT32       BoardIdBit7GpioVal = 0;
  UINT32       BoardIdBit6GpioVal = 0;
  UINT32       BoardIdBit5GpioVal = 0;
  UINT32       BoardIdBit4GpioVal = 0;
  UINT32       BoardIdBit3GpioVal = 0;
  UINT32       BoardIdBit2GpioVal = 0;
  UINT32       BoardIdBit1GpioVal = 0;
  UINT32       BoardIdBit0GpioVal = 0;
  GPIO_CONFIG  GpioConfig10;
  GPIO_CONFIG  GpioConfig11;
  GPIO_CONFIG  GpioConfig12;
  GPIO_CONFIG  GpioConfig13;
  GPIO_CONFIG  GpioConfig14;
  GPIO_CONFIG  GpioConfig15;
  GPIO_CONFIG  GpioConfig16;
  GPIO_CONFIG  GpioConfig17;

  ZeroMem (&GpioConfig, sizeof(GPIO_CONFIG));
  GpioConfig.PadMode = GpioPadModeGpio;
  GpioConfig.HostSoftPadOwn = GpioHostOwnGpio;
  GpioConfig.Direction = GpioDirIn;
  GpioConfig.OutputState = GpioOutDefault;
  GpioConfig.InterruptConfig = GpioIntDis;
  GpioConfig.PowerConfig = GpioPlatformReset;
  GpioConfig.ElectricalConfig = GpioTermNone;

  //
  // Save GPIO config
  //
  GpioGetPadConfig (GPIO_VER2_H_GPP_R11, &GpioConfig10);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R13, &GpioConfig11);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R14, &GpioConfig12);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R15, &GpioConfig13);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R16, &GpioConfig14);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R17, &GpioConfig15);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R18, &GpioConfig16);
  GpioGetPadConfig (GPIO_VER2_H_GPP_R19, &GpioConfig17);

  //
  // Set GPIO Direction In
  //
  GpioSetPadConfig (GPIO_VER2_H_GPP_R11, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R13, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R14, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R15, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R16, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R17, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R18, &GpioConfig);
  GpioSetPadConfig (GPIO_VER2_H_GPP_R19, &GpioConfig);

  //
  // Get GPIO value
  //
  GpioGetInputValue (GPIO_VER2_H_GPP_R11, &BoardIdBit0GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R13, &BoardIdBit1GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R14, &BoardIdBit2GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R15, &BoardIdBit3GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R16, &BoardIdBit4GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R17, &BoardIdBit5GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R18, &BoardIdBit6GpioVal);
  GpioGetInputValue (GPIO_VER2_H_GPP_R19, &BoardIdBit7GpioVal);

  GetBoardId = (UINT8) ((BoardIdBit5GpioVal << 5) | (BoardIdBit4GpioVal << 4) | (BoardIdBit3GpioVal << 3) | (BoardIdBit2GpioVal << 2) | (BoardIdBit1GpioVal << 1) | BoardIdBit0GpioVal);
  if (GetBoardId == BoardIdRklSOcUdimmRvp) {
    *BoardId = (UINT16) GetBoardId;
    *BomId = (UINT16) ((BoardIdBit7GpioVal << 1) | BoardIdBit6GpioVal);
    DEBUG ((DEBUG_INFO, "OC Fab3 board ID detected 0x%X\n", GetBoardId));
    DEBUG ((DEBUG_INFO, "Bom Id is 0x%x\n",*BomId));
    return TRUE;
  } else {
    //
    // If not OC baord, restore GPIO setting.
    //
    GpioSetPadConfig (GPIO_VER2_H_GPP_R11, &GpioConfig10);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R13, &GpioConfig11);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R14, &GpioConfig12);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R15, &GpioConfig13);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R16, &GpioConfig14);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R17, &GpioConfig15);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R18, &GpioConfig16);
    GpioSetPadConfig (GPIO_VER2_H_GPP_R19, &GpioConfig17);
    return FALSE;
  }
}

/**
  Procedure to detect current board HW configuration.

**/
VOID
GetBoardConfig (
  VOID
  )
{
  UINT16          BoardId;
// AMI_OVERRIDE_START >>> Support CRB_EC_SUPPORT disabled.
#ifdef AMI_CRB_EC_SUPPORT_FLAG
  RETURN_STATUS   Status;
  UINT8           DataBuffer[4];
  UINT8           Retry;
  UINT8           EcData;
  UINT16          BomId = 0;
  UINT16          FabId = 0;
  //
  // Get Platform Info and fill the PCD
  //

  BoardId   = BoardIdUnknown1;
  PcdSet8S (PcdBoardType, BoardTypeMax);
  PcdSetBoolS (PcdEcPresent, FALSE);

  EarlyLpcIoDecode();
  Status = WakeUpEc ();
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Wake Up Ec Fail. Status = %r \n", Status));
  }

  if (!IsValidBoardInformationStored ()) {
    //
    // Try to detect OC board before detecting EC support because OC board is ECless.
    //
    if( InternalDetectOcBoard (&BoardId, &BomId)) {
        Status = EFI_DEVICE_ERROR;
    } else if( InternalDetectOcFab3Board (&BoardId, &BomId)) {
        FabId = FabIdRklSOcUdimmRvpRev3;
        Status = EFI_DEVICE_ERROR;
    } else {
      //
      // Detect EC Revision
      //
      DEBUG((DEBUG_INFO, "Reading EC to set Board information to PCDs \n"));
      Retry = 5;
      do {
        Status = DetectEcSupport ((UINT8 *)DataBuffer);
        Retry--;
        if ((RETURN_ERROR (Status)) && (Retry != 0)) {
          MicroSecondDelay (STALL_TIME);
        }
      } while ((RETURN_ERROR (Status)) && (Retry != 0));
    }

    if (RETURN_ERROR (Status)) {
      PcdSetBoolS (PcdEcPresent, FALSE);
    } else {
      // Byte3[4:3] 0 = G3
      //            1 = SAF
      //            2 = MAF
      PcdSet8S (PcdEcEspiFlashSharingMode,(DataBuffer[3]>>3)&0x3);

      PcdSetBoolS (PcdEcPresent, TRUE);
      Status = DetectEcRevision ((UINT8 *)DataBuffer);
      PcdSet8S (PcdEcMajorRevision, DataBuffer[0]);
      PcdSet8S (PcdEcMinorRevision, DataBuffer[1]);

      DEBUG ((DEBUG_INFO, "+==============================================+\n"));
      DEBUG ((DEBUG_INFO, "| EC Major Revision: %02X  EC Minor Revision: %02X |\n", DataBuffer[0], DataBuffer[1]));
      DEBUG ((DEBUG_INFO, "+==============================================+\n"));
    }
    //
    // get RVP board ID
    //
    if (PcdGetBool (PcdEcPresent)) {
      // get board ID from EC
      DEBUG ((DEBUG_INFO, "Reading Board ID from EC ...\n"));
      do {
        Status = InternalGetBoardId (&BoardId);
      } while (Status != EFI_SUCCESS);
      DEBUG ((DEBUG_INFO, "Got Board ID from EC: 0x%x  \n", BoardId));
    } else {
      //an OC board detected
      if (BoardId == BoardIdRklSOcUdimmRvp) {
        PcdSet16S(PcdBoardId, BoardId);
        PcdSet16S(PcdBoardBomId, BomId);
        PcdSet16S(PcdBoardRev, FabId);
      } else {
      // todo: get board ID on an EC less board. hard code BoardIdUnknown1 for temp use
        PcdSet16S(PcdBoardId, BoardIdUnknown1);
      }
    }
  }

  BoardId = PcdGet16 (PcdBoardId);

  //
  // It8688 initialization for OC board
  //
  if (BoardId == BoardIdRklSOcUdimmRvp) {
    It8688SioParallelPortInit ();
    It8688SioEcInit ();
  }

  //
  // update RVP board config
  //
  InternalUpdateRvpBoardConfig (BoardId);

  //
  // check dock status if support
  //
  if ((PcdGetBool (PcdEcPresent)) && (PcdGet8 (PcdPlatformFlavor) == FlavorMobile)) {
    Status = GetPcieDockStatus (&EcData);
    if ((Status == EFI_SUCCESS) && (EcData & EC_B_DOCK_STATUS_ATTACH)) {
      PcdSetBoolS (PcdDockAttached, TRUE);
    }
  }

  DEBUG ((DEBUG_INFO, "Platform Information:\n"));
  DEBUG ((DEBUG_INFO, "PlatformType      : %x\n", PcdGet8 (PcdPlatformType)));
  DEBUG ((DEBUG_INFO, "BoardName         : %s\n", PcdGetPtr (PcdBoardName)));
  DEBUG ((DEBUG_INFO, "PlatformFlavor    : %x\n", PcdGet8 (PcdPlatformFlavor)));
  DEBUG ((DEBUG_INFO, "BoardID           : 0x%x\n", BoardId));
  DEBUG ((DEBUG_INFO, "BoardRev          : %x\n", PcdGet16 (PcdBoardRev)));
  DEBUG ((DEBUG_INFO, "BoardBomId        : %x\n", PcdGet16 (PcdBoardBomId)));
  DEBUG ((DEBUG_INFO, "BoardType         : %x\n", PcdGet8 (PcdBoardType)));
  DEBUG ((DEBUG_INFO, "PlatformGeneration: %x\n", PcdGet8 (PcdPlatformGeneration)));
  DEBUG ((DEBUG_INFO, "EcPresent         : %d\n", PcdGetBool (PcdEcPresent)));
  DEBUG ((DEBUG_INFO, "SpdPresent        : %d\n", PcdGetBool (PcdSpdPresent)));

  //
  // Halt the system if BoardID unknown
  //
  if (BoardId == BoardIdUnknown1) {
    UINT32 code = 0;

    switch (PcdGet8 (PcdBoardType)) {
      case BoardTypeRvp:
        code = 0xBD10;
        break;
      case BoardTypeSv:
        code = 0xBD20;
        break;
      default:
        code = 0xBD30;
        break;
    }
    DEBUG ((DEBUG_ERROR, "Platform BoardID unknown, set PostCode=0x%x and halt the system !\n", code));

    PostCode (code);
    CpuDeadLoop ();
  }
#else
  BoardId = PcdGet16(PcdBoardId);
  DEBUG ((DEBUG_INFO, "AmiGetBoardInfo:: Got Board ID: 0x%x  \n", BoardId));

  InternalUpdateRvpBoardConfig (BoardId);

  DEBUG ((DEBUG_INFO, "Platform Information:\nPlatformType: %x\nBoardName: %s\n", PcdGet8 (PcdPlatformType), PcdGetPtr (PcdBoardName)));
  DEBUG ((DEBUG_INFO, "PlatformFlavor: %x\nBoardID: 0x%x\n", PcdGet8 (PcdPlatformFlavor), BoardId));
  DEBUG ((DEBUG_INFO, "BoardRev: %x\nBoardBomId: %x\nBoardType: %x\n", PcdGet16 (PcdBoardRev), PcdGet16 (PcdBoardBomId), PcdGet8 (PcdBoardType)));
  DEBUG ((DEBUG_INFO, "PlatformGeneration: %x\nEcPresent: %d\nSpdPresent: %d\n", PcdGet8 (PcdPlatformGeneration), PcdGetBool (PcdEcPresent), PcdGetBool (PcdSpdPresent)));
#endif
// AMI_OVERRIDE_END <<< Support CRB_EC_SUPPORT disabled.

}

/**
  Count the number of GPIO settings in the Table.

  @param[in]  GpioTable   The pointer of GPIO config table
  @param[out] GpioCount   The number of GPIO config entries
**/
VOID
GetGpioTableSize (
  GPIO_INIT_CONFIG   *GpioTable,
  OUT UINT16         *GpioCount
  )
{
  *GpioCount = 0;
  if(GpioTable != NULL) {
    while (GpioTable[*GpioCount].GpioPad != 0 && *GpioCount < MAX_GPIO_PINS) {
      DEBUG ((DEBUG_INFO, "GpioTable[%d]->GpioPad = %x \n", *GpioCount, GpioTable[*GpioCount].GpioPad));
      (*GpioCount) ++;
    }
  } else {
    DEBUG ((DEBUG_INFO, "GpioTable is NULL\n"));
  }
  DEBUG ((DEBUG_INFO, "GetGpioTableSize() GpioCount = %d\n", *GpioCount));
}

/**
Configure GPIO Table setting to PcdBoardGpioTablePreMem && PcdBoardGpioTable

@param[in]  GpioTable   The pointer of GPIO config table
@param[in]  IsPostMem   Is call from PostMem/PreMem
                        True - PostMem, False - PreMem
**/
VOID
ConfigureGpioTabletoPCD(
  IN GPIO_INIT_CONFIG   *GpioTable,
  IN BOOLEAN            IsPostMem
  )
{
  UINT16        GpioCount = 0;
  UINTN         Size = 0;
  EFI_STATUS    Status = EFI_SUCCESS;
  BOOLEAN       DisableVpdGpioTable = FALSE;

  DEBUG ((DEBUG_INFO, "ConfigureGpioTabletoPCD() Start\n"));

  DisableVpdGpioTable = (BOOLEAN) PcdGetBool (PcdDisableVpdGpioTable);
  DEBUG((DEBUG_INFO, "PcdDisableVpdGpioTable = %d\n", DisableVpdGpioTable));
  if (!DisableVpdGpioTable) {
    if (GpioTable != NULL) {
      GetGpioTableSize (GpioTable, &GpioCount);
      if (GpioCount) {
        if (IsPostMem) {    // Post Mem GPIO Configuration
          if (GpioCount >= MAX_GPIO_PINS) {
            DEBUG ((DEBUG_ERROR, "GpioTable entries exceeds limit, Configure only MAX_GPIO_PINS Pins.\n"));
            GpioCount = MAX_GPIO_PINS;
          }
          DEBUG ((DEBUG_INFO, "GpioTable Count = %d\n", GpioCount));
          Size = (UINTN) (GpioCount * sizeof (GPIO_INIT_CONFIG));
          Status = PcdSetPtrS (PcdBoardGpioTable, &Size, GpioTable);
        } else {    // Pre Mem GPIO Configuration
          if (GpioCount >= MAX_PRE_MEM_GPIO_PINS) {
            DEBUG ((DEBUG_ERROR, "PreMem GpioTable entries exceeds limit, Configure only MAX_PRE_MEM_GPIO_PINS Pins.\n"));
            GpioCount = MAX_PRE_MEM_GPIO_PINS;
          }
          DEBUG ((DEBUG_INFO, "GpioTable Count = %d\n", GpioCount));
          Size = (UINTN) (GpioCount * sizeof (GPIO_INIT_CONFIG));
          Status = PcdSetPtrS (PcdBoardGpioTablePreMem, &Size, GpioTable);
        }
        ASSERT_EFI_ERROR (Status);
      } else {
        DEBUG ((DEBUG_INFO, "GpioTable is Empty\n"));
      }
    } else {
      DEBUG ((DEBUG_INFO, "GpioTable is NULL\n"));
    }
  } else {
    DEBUG ((DEBUG_INFO, "PcdDisableVpdGpioTable is TRUE, GPIO Tables will be updated by PCT PEIM \n"));
  }

  DEBUG ((DEBUG_INFO, "ConfigureGpioTabletoPCD() End\n"));
}

/**
  Configures GPIO

  @param[in]  GpioTable       Point to Platform Gpio table
  @param[in]  GpioTableCount  Number of Gpio table entries
**/
STATIC
VOID
ConfigureGpio (
  IN GPIO_INIT_CONFIG                 *GpioTable,
  IN UINT16                           GpioTableCount
  )
{
  EFI_STATUS          Status;
  DEBUG ((DEBUG_INFO, "ConfigureGpio() Start\n"));

  Status = GpioConfigurePads (GpioTableCount, GpioTable);
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "ConfigureGpio() End\n"));
}

/**
  Configure GPIO Before Memory is initialized.

  @param[in]  GpioTable  Pointer to Gpio table
**/
VOID
GpioInit (
  IN GPIO_INIT_CONFIG *GpioTable
  )
{
  UINT16             GpioCount;

  if (GpioTable != 0) {
    GpioCount = 0;
    GetGpioTableSize (GpioTable, &GpioCount);
    if (GpioCount != 0) {
      ConfigureGpio ((VOID *) GpioTable, (UINTN) GpioCount);
    }
  }
}

/**
  Configure GPIO group GPE tier.

**/
VOID
GpioGroupTierInit (
  VOID
  )
{
  DEBUG ((DEBUG_INFO, "GpioGroupTierInit Start\n"));

  if (PcdGet32 (PcdGpioGroupToGpeDw0)) {
    GpioSetGroupToGpeDwX (PcdGet32 (PcdGpioGroupToGpeDw0),
                          PcdGet32 (PcdGpioGroupToGpeDw1),
                          PcdGet32 (PcdGpioGroupToGpeDw2));
  }
  DEBUG ((DEBUG_INFO, "GpioGroupTierInit End\n"));
}
