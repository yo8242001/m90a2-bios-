//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiMemoryInfoConfig.c
    This file for update AmiMemoryInfo Configuration.

**/

#include <Protocol/AmiMemInfo.h>
#include <Protocol/SaPolicy.h>
#include <Protocol/MemInfo.h>
#include <Protocol/AmiMemInfo.h>
#include <MemInfoHob.h>
#include <Register/SaRegsHostBridge.h>
#include <AmiDxeLib.h>
#include <Library/HobLib.h>
#include <MemoryConfig.h>

// KabylakeSiliconPkg\SystemAgent\Library\Private\DxeSmbiosMemoryLib\SmbiosMemory.h
///
/// Maximum rank memory size supported by the memory controller: 8GB (in terms of KB) for DDR4 and 4 GB for other types
///
#define MAX_RANK_CAPACITY       (4 * 1024 * 1024)
#define MAX_RANK_CAPACITY_DDR4  (8 * 1024 * 1024)

#define MEGABYTE 10

AMI_MEMORY_INFO    AmiMemoryInfoConfig;

/**
    This function is used to print AmiMemInfo protocol

    @param AmiMemoryInfoConfig is AmiMemInfo protocol

    @retval void

**/
VOID
PrintAmiMemInfo (
  AMI_MEMORY_INFO           AmiMemoryInfo
  )
{
  UINT8    node;
  UINT8    Ch;
  UINT8    Dimm;
  UINTN    MemoryArrayIndex;

  for (MemoryArrayIndex = 0; MemoryArrayIndex < MEMORY_ARRAY_NUM; MemoryArrayIndex++ ) {

    DEBUG((DEBUG_INFO, "RamType: %d\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].RamType));
    DEBUG((DEBUG_INFO, "MaxCapacity: %d MiB\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].MaxCapacity));
    DEBUG((DEBUG_INFO, "Speed: %d Mhz\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].Speed));
    DEBUG((DEBUG_INFO, "TotalMemory: %d MiB\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].TotalMemory));

    for (node = 0; node < NODE_NUM; node++) {
      for (Ch = 0; Ch < CH_NUM; Ch++) {
        for (Dimm = 0; Dimm < DIMM_NUM; Dimm++) {
          DEBUG((DEBUG_INFO, "--- DIMM Slot %0d --- \n", ((node << 2) + (Ch << 1) + Dimm) ));
          DEBUG((DEBUG_INFO, "Size: %d MiB\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].Slot[(node << 2) + (Ch << 1) + Dimm].Size));
          DEBUG((DEBUG_INFO, "Ecc: %d\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].Slot[(node << 2) + (Ch << 1) + Dimm].Ecc));
          DEBUG((DEBUG_INFO, "SpdAddr: 0x%X\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].Slot[(node << 2) + (Ch << 1) + Dimm].SpdAddr));
          DEBUG((DEBUG_INFO, "DoubleSide: 0x%X\n", AmiMemoryInfo.MemoryArray[MemoryArrayIndex].Slot[(node << 2) + (Ch << 1) + Dimm].DoubleSide));
        }
      }
    }

  }

}

/**
    This function is used to sync "MrcInterface.h" & "AmiMemInfo.h" (Memory Type definition)

    @param MrcDdrType The memory definition which is written in "MrcInterface.h"

    @retval The memory definition which is written in AmiMemInfo.h.

**/
MEMORY_TYPE_INFO
ConvertMrcDdrType (
  UINT8   DdrType
  )
{
  MEMORY_TYPE_INFO    Result = UnknownType;

  if (DdrType == MRC_DDR_TYPE_DDR4) {  // MRC_DDR_TYPE_DDR4
    Result = DDR4;
  } else if (DdrType == MRC_DDR_TYPE_DDR5) { // MRC_DDR_TYPE_DDR5
    Result = DDR5;
  } else if (DdrType == MRC_DDR_TYPE_LPDDR5) { // MRC_DDR_TYPE_LPDDR5
    Result = LPDDR5;
  } else if (DdrType == MRC_DDR_TYPE_LPDDR4) { // MRC_DDR_TYPE_LPDDR4
    Result = LPDDR4;
  } else {
    Result = UnknownType;
  }

  return Result;
}


/**
    This function is the entry point for this DXE. This function
    initializes the AmiMemoryInfo protocol.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.
**/
EFI_STATUS
EFIAPI
AmiMemoryInfoConfigEntryPoint (
    IN EFI_HANDLE                     ImageHandle,
    IN EFI_SYSTEM_TABLE               *SystemTable )
{
  MEMORY_INFO_DATA_HOB      *mMemInfo;
  SA_POLICY_PROTOCOL        *SaPolicy;
  MEMORY_DXE_CONFIG         *MemoryDxeConfig;
  EFI_HANDLE                Handle = 0;
  EFI_STATUS                Status = EFI_SUCCESS;
  UINT8                     node;
  UINT8                     Ch;
  UINT8                     Dimm;
  UINT8                     RankInDIMM;
  UINT8                     ChannelASlotMap;
  UINT8                     ChannelBSlotMap;
  UINT8                     BitIndex;
  UINT16                    MaxSockets;
  UINT8                     ChannelASlotNum;
  UINT8                     ChannelBSlotNum;
  UINTN                     MemoryArrayIndex;
  EFI_HOB_GUID_TYPE         *GuidHob;

  InitAmiLib(ImageHandle, SystemTable);

  DEBUG((DEBUG_INFO, "AmiMemoryInfoConfig - START\n"));

  Handle = ImageHandle;

  GuidHob = GetFirstGuidHob(&gSiMemoryInfoDataGuid);

  if (GuidHob == NULL) {
    return EFI_NOT_FOUND;
  }

  mMemInfo = (MEMORY_INFO_DATA_HOB *) GET_GUID_HOB_DATA (GuidHob);
  ///
  /// Get the SA policy.
  ///
  Status = pBS->LocateProtocol (
                  &gSaPolicyProtocolGuid,
                  NULL,
                  (VOID **) &SaPolicy
                  );
  if (EFI_ERROR (Status)) {
    DEBUG((DEBUG_INFO, "LocateProtocol failed: %r\n", Status));
    return Status;
  }

  ///
  /// Get the MemoryDxeConfig.
  ///
  Status = GetConfigBlock (
             (VOID *) SaPolicy,
             &gMemoryDxeConfigGuid,
             (VOID *)&MemoryDxeConfig
             );
  if (EFI_ERROR (Status)) {
    DEBUG((DEBUG_INFO, "GetConfigBlock failed: %r\n", Status));
    return Status;
  }

  //
  // MEMORY_ARRAY_NUM is described in SDL
  //
  for (MemoryArrayIndex = 0; MemoryArrayIndex < MEMORY_ARRAY_NUM; MemoryArrayIndex++ ) {
    //
    // To sync "MrcInterface.h" & "AmiMemInfo.h" (Memory Type definition)
    //
    AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].RamType = ConvertMrcDdrType ((UINT8) mMemInfo->MemoryType);

    //
    // Get the Memory DIMM info from policy protocols
    //
    ChannelASlotMap = MemoryDxeConfig->ChannelASlotMap;
    ChannelBSlotMap = MemoryDxeConfig->ChannelBSlotMap;
    ChannelASlotNum = 0;
    ChannelBSlotNum = 0;
    for (BitIndex = 0; BitIndex < 8; BitIndex++) {
      if ((ChannelASlotMap >> BitIndex) & BIT0) {
        ChannelASlotNum++;
      }

      if ((ChannelBSlotMap >> BitIndex) & BIT0) {
        ChannelBSlotNum++;
      }
    }
    MaxSockets = ChannelASlotNum + ChannelBSlotNum;

    //
    // Max size support (Unit = MB)
    //
    if (AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].RamType == DDR4) {
      AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].MaxCapacity = (MAX_RANK_CAPACITY_DDR4 * MEM_CFG_MAX_RANKS_PER_DIMM * MaxSockets) >> MEGABYTE; // Unit: MB.
    } else {
      AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].MaxCapacity = (MAX_RANK_CAPACITY * MEM_CFG_MAX_RANKS_PER_DIMM * MaxSockets) >> MEGABYTE; // Unit: MB.
    }


    //
    // Follow RC code to assign the value (Unit = Mhz)
    //
    AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Speed       = (UINT16) mMemInfo->ConfiguredMemoryClockSpeed;   // Unit: Mhz
    //
    // Initialize with 0 (Unit = MB)
    //
    AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].TotalMemory = (UINT32) mMemInfo->TotalPhysicalMemorySize;

    //
    // MEM_CHANNEL_NUM & DIMM_SLOT_NUM are described in SDL
    //
    for (node = 0; node < NODE_NUM; node++) {
      for (Ch = 0; Ch < CH_NUM; Ch++) {
        for (Dimm = 0; Dimm < DIMM_NUM; Dimm++) {

          AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Slot[(node << 3) + (Ch << 1) + Dimm].Size =\
          mMemInfo->Controller[node].ChannelInfo[Ch].DimmInfo[Dimm].DimmCapacity; // Unit: MB.
          AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Slot[(node << 3) + (Ch << 1) + Dimm].Ecc =\
          (BOOLEAN) mMemInfo->EccSupport;
          AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Slot[(node << 3) + (Ch << 1) + Dimm].SpdAddr =\
          (UINT8) MemoryDxeConfig->SpdAddressTable[(node << 3) + (Ch << 1) + Dimm];

          RankInDIMM = mMemInfo->Controller[0].ChannelInfo[Ch].DimmInfo[Dimm].RankInDimm;
          if ((RankInDIMM % 2) && (RankInDIMM != 0)) {
            AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Slot[(node << 3) + (Ch << 1) + Dimm].DoubleSide = TRUE;
          } else {
            AmiMemoryInfoConfig.MemoryArray[MemoryArrayIndex].Slot[(node << 3) + (Ch << 1) + Dimm].DoubleSide = FALSE;
          }

        }
      }
    }
  }

  //
  // Print AmiMemInfo
  //
  PrintAmiMemInfo(AmiMemoryInfoConfig);

  Status = pBS->InstallMultipleProtocolInterfaces (
                    &Handle,\
                    &gAmiMemoryInfoGuid,\
                    &AmiMemoryInfoConfig,\
                    NULL \
                  );
  if (EFI_ERROR (Status)) {
    DEBUG((DEBUG_INFO, "InstallMultipleProtocolInterfaces failed: %r\n", Status));
    return Status;
  }

  DEBUG((DEBUG_INFO, "AmiMemoryInfo protocol installed!!\n"));
  DEBUG((DEBUG_INFO, "AmiMemoryInfoConfig - END\n", Status));

  return EFI_SUCCESS;
}

