//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file UpdateMemoryRecord.c
    This file for update SMBIOS Type 16 ~19.

**/

#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library/DebugLib.h>
#include <Protocol/AmiSmbios.h>
#include "UpdateMemoryRecord.h"
#include <Protocol/DataHub.h>
#include <Guid/DataHubRecords.h>
#include <Register/SaRegsHostBridge.h>
#include <Protocol/MemInfo.h>
#include <Protocol/SmbusHc.h>
#include <Protocol/SaPolicy.h>
#include <Library/PcdLib.h>
#include <Library/MemoryAllocationLib.h>
#include <IndustryStandard/SmBios.h>
#include <Protocol/Smbios.h>
#include <MemoryConfig.h>

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------


//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
AMI_SMBIOS_PROTOCOL             *gAmiSmbiosProtocol;
MEM_INFO_PROTOCOL               *gMemInfoProtocol = NULL;
MEMORY_DXE_CONFIG               *mMemoryDxeConfig= NULL;

UINT16   T17_Handle_Tmp = 0xFFFF;
BOOLEAN  Lock_T17_Handle_Tmp = FALSE;

//----------------------------------------------------------------------------

VOID
InstallSmbiosType20 (
    VOID
)
{
    SMBIOS_MEM_DEV_MAP_ADDR_INFO    *TypeBuffer;
    UINT16                          BufferSize;
    UINT8                           ChannelASlotMap;
    UINT8                           ChannelBSlotMap;
    UINT8                           BitIndex;
    UINT16                          MaxSockets;
    UINT8                           ChannelASlotNum;
    UINT8                           ChannelBSlotNum;
    UINT8                           Dimm;
    BOOLEAN                         SlotPresent;
    BOOLEAN                         Populated;
    EFI_PHYSICAL_ADDRESS            BaseAddress = 0;
    EFI_PHYSICAL_ADDRESS            RowArrayBaseAddress[SA_MC_MAX_SOCKETS] = {0};
    UINT64                          RowArrayLength[SA_MC_MAX_SOCKETS] = {0};
    UINT64                          TotalPhysicalSize;
    UINT8                           DimmIndex;

    DEBUG((DEBUG_INFO, "BuildType20 \n"));

    ChannelASlotMap = mMemoryDxeConfig->ChannelASlotMap;
    ChannelBSlotMap = mMemoryDxeConfig->ChannelBSlotMap;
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
    MaxSockets  = ChannelASlotNum + ChannelBSlotNum;
    
    for (Dimm = 0; Dimm < SA_MC_MAX_SLOTS; Dimm++) {

        // Channel 0, If the DIMM is not present, don't calculate Physical address.
        if (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm] == DIMM_PRESENT) {
            RowArrayBaseAddress[Dimm] = BaseAddress;
            RowArrayLength[Dimm] = LShiftU64 (gMemInfoProtocol->MemInfoData.dimmSize[Dimm], 20);
            BaseAddress += RowArrayLength[Dimm];
        }

        // Channel 1, If the DIMM is not present, don't calculate Physical address.
        if (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm + SA_MC_MAX_SLOTS] == DIMM_PRESENT) {
            RowArrayBaseAddress[Dimm + SA_MC_MAX_SLOTS]  = BaseAddress;
            RowArrayLength[Dimm + SA_MC_MAX_SLOTS]    = LShiftU64 (gMemInfoProtocol->MemInfoData.dimmSize[Dimm + SA_MC_MAX_SLOTS], 20);
            BaseAddress += RowArrayLength[Dimm + SA_MC_MAX_SLOTS];
        }

    }

    for (Dimm = 0; Dimm < SA_MC_MAX_SOCKETS; Dimm++) {
        // Use channel slot map to check whether the Socket is supported in this SKU, some SKU only has 2 Sockets totally
        SlotPresent = FALSE;
        DimmIndex = Dimm & 0x01;
        
        if (Dimm < SA_MC_MAX_SLOTS) {
            if (ChannelASlotMap & (1 << DimmIndex)) {
                SlotPresent = TRUE;
            }
        } else {
            if (ChannelBSlotMap & (1 << (DimmIndex))) {
                SlotPresent = TRUE;
            }
        }

        // Don't create Type 17 and Type 20 items for non-existing socket
        if (!SlotPresent) {
            continue;
        }
        Populated = (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm] == DIMM_PRESENT);

        if ((Populated) && (RowArrayLength[Dimm] != 0)) {
            // Allocate temporary buffer
            TypeBuffer = AllocateZeroPool(sizeof(SMBIOS_MEM_DEV_MAP_ADDR_INFO) + (SIZE_1KB/4) );

            // Build header of structure
            TypeBuffer->StructureType.Type       = 20;  // Type 20
            TypeBuffer->StructureType.Length     = sizeof(SMBIOS_MEM_DEV_MAP_ADDR_INFO);

            TotalPhysicalSize = (UINT64)(RowArrayLength[Dimm])/1024;

            // Build Content of structure
            if (TotalPhysicalSize > 0xFFFFFFFF){
                TypeBuffer->StartingAddress          = 0xFFFFFFFF;
                TypeBuffer->EndingAddress            = 0xFFFFFFFF;
                TypeBuffer->ExtendedStartAddr        = (UINT64)(RowArrayBaseAddress[Dimm]);
                TypeBuffer->ExtendedEndAddr          = (UINT64)(RowArrayBaseAddress[Dimm] + RowArrayLength[Dimm] - 1);
            } else {
                TypeBuffer->StartingAddress          = (UINT32)(RowArrayBaseAddress[Dimm] / 1024);
                TypeBuffer->EndingAddress            = (UINT32)((RowArrayBaseAddress[Dimm] + RowArrayLength[Dimm] - 1) / 1024);  
                TypeBuffer->ExtendedStartAddr        = 0;
                TypeBuffer->ExtendedEndAddr          = 0;
            }
            TypeBuffer->MemoryDeviceHandle       = SMBIOS_UNKNOWN;
            TypeBuffer->MemoryArrayMapAddrHandle = SMBIOS_FindStructureHandle(19, 1);
            TypeBuffer->PartitionRowPosition     = SMBIOS_PARTITION_ROW_POSITION;

            // Set Interleave Data Depth and Position.
            if (((Dimm >= SA_MC_MAX_SLOTS) && (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm - SA_MC_MAX_SLOTS] < DIMM_NOT_PRESENT )) ||
                ((Dimm < SA_MC_MAX_SLOTS) && (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm + SA_MC_MAX_SLOTS] < DIMM_NOT_PRESENT))
                ) {
                // If DIMMs on both channels are populated then Interleaved Data Depth is 2 and Interleave Position is 1 or 2
                TypeBuffer->InterleaveDataDepth = (UINT8) (MaxSockets >> 1);
                TypeBuffer->InterleavePosition = (UINT8) (1 << (Dimm >= (MaxSockets >> 1)));
            } else {
                // If the device is not part of an interleave, the field contains 0.
                TypeBuffer->InterleaveDataDepth  = 0;
                TypeBuffer->InterleavePosition   = 0;
            }

            // Write structure To SMBIOS Buffer
            BufferSize = SMBIOS_GetStructureTotalSize((UINT8 *)TypeBuffer);
            gAmiSmbiosProtocol->SmbiosAddStructure((UINT8 *)TypeBuffer, BufferSize);

            Lock_T17_Handle_Tmp = FALSE;
            
            // Fix handle link
            SMBIOS_FixHandleLink(gAmiSmbiosProtocol->SmbiosGetTableEntryPoint());

            // Free temporary buffer
            pBS->FreePool(TypeBuffer);
        }
    }
}

/**
    Returns the length of the structure pointed by BufferStart
    in bytes

    @param BufferStart  pointer to buffer

    @return Structure size

**/
UINT16
GetStructureLength(
    IN UINT8    *BufferStart
)
{
    UINT8       *BufferEnd = BufferStart;

    BufferEnd += ((SMBIOS_STRUCTURE_HEADER*)BufferStart)->Length;

    while (ReadUnaligned16((UINT16*)BufferEnd) != 0) {
        BufferEnd++;
    }

    return (UINT16)(BufferEnd + 2 - BufferStart);   // +2 for double zero terminator
}

/**
    Update smbios type 17 for smbios 3.3

    @param VOID

    @return VOID

**/

VOID
UpdateSmbios_Type17( 
    VOID
){
    UINT8                       Dimm;
    UINT8                       HandleIndex;
    UINT8                       ChannelASlotMap;
    UINT8                       ChannelBSlotMap;
    UINT8                       BitIndex;
    UINT8                       ChannelASlotNum = 0;
    UINT8                       ChannelBSlotNum = 0;
    SMBIOS_TABLE_TYPE17         *OriginalSmbiosType17;
    SMBIOS_TABLE_TYPE17         *SmbiosType17;
    UINT16                      OriginalTableSize;
    UINT16                      OriginalStringSize;
    EFI_SMBIOS_HANDLE           SmbiosHandle;
    EFI_STATUS                  Status;
    EFI_SMBIOS_PROTOCOL         *Smbios;
    UINT16                      OldTabelHandle[MEM_CFG_MAX_SOCKETS] = {0};
    UINT8                       ChannelIndex;
    UINT8                       DimmIndex;
    UINT8                       *Buffer;
    UINT16                      BufferSize;
    UINT8                       DdrType;
    
    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, (VOID **)&Smbios);
    
    if (EFI_ERROR(Status)) {
        return;
    }
    
    ChannelASlotMap = mMemoryDxeConfig->ChannelASlotMap;
    ChannelBSlotMap = mMemoryDxeConfig->ChannelBSlotMap;
    
    for (BitIndex = 0; BitIndex < 8; BitIndex++) {
        if ((ChannelASlotMap >> BitIndex) & BIT0) {
            ChannelASlotNum++;
        }

        if ((ChannelBSlotMap >> BitIndex) & BIT0) {
            ChannelBSlotNum++;
        }
    }

    DdrType = gMemInfoProtocol->MemInfoData.DdrType;

    for (Dimm = 0; Dimm < MEM_CFG_MAX_SOCKETS; Dimm++) {
        
        ChannelIndex = Dimm >> 1;
        DimmIndex = Dimm & 0x1;
        
        // TGL provides two memory controllers and each MC provides four channels
        if (!((BIT0 << DimmIndex) & ((ChannelIndex >= MEM_CFG_MAX_CHANNELS) ? mMemoryDxeConfig->ChannelASlotMap : mMemoryDxeConfig->ChannelBSlotMap))) {
            continue;
        }
        
        // SIC just publish one tables for each controller
        if (ChannelIndex >= MEM_CFG_MAX_CHANNELS) {
            HandleIndex = MEM_CFG_MAX_CHANNELS * ChannelASlotNum + (ChannelIndex - MEM_CFG_MAX_CHANNELS) * ChannelBSlotNum + DimmIndex + 1;
        } else {
            HandleIndex = ChannelIndex * ChannelASlotNum + DimmIndex + 1;
        }

        Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(17, HandleIndex, &Buffer, &BufferSize);
        if (!EFI_ERROR(Status)) {
            OldTabelHandle[Dimm] = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
            OriginalSmbiosType17 = (SMBIOS_TABLE_TYPE17 *)Buffer;
            OriginalTableSize = GetStructureLength((UINT8*)OriginalSmbiosType17);
            OriginalStringSize = OriginalTableSize - OriginalSmbiosType17->Hdr.Length;
            
            SmbiosType17 = AllocateZeroPool(sizeof(SMBIOS_TABLE_TYPE17) + OriginalStringSize);
            
            // Copy the original smbios type 17 data
            MemCpy(SmbiosType17, OriginalSmbiosType17, sizeof(SMBIOS_TABLE_TYPE17));
            
            // Copy the original smbios type 17 strings
            MemCpy(((UINT8*)SmbiosType17 + sizeof(SMBIOS_TABLE_TYPE17)), 
                    ((UINT8*)OriginalSmbiosType17 + sizeof(SMBIOS_TABLE_TYPE17)), 
                    OriginalStringSize);
            
            // Change Length for smbios 3.2 structure      
            SmbiosType17->Hdr.Length = sizeof(SMBIOS_TABLE_TYPE17);
            
            if (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm] == DIMM_PRESENT) {
                SmbiosType17->MemoryTechnology = 0x03;    // 03h DRAM
                SmbiosType17->MemoryOperatingModeCapability.Bits.VolatileMemory = 0x1; // Bit 3 Volatile memory
               
                // There is no Firmware Version in SPD for DDR4 and LPDDR3 
                // SmbiosType17->FirmwareVersion = 0;
                
                // Get the Memory Module Vendor JEDEC ID from first byte of SPD buffer. 
                SmbiosType17->ModuleManufacturerID = *(UINT16 *)(UINTN)gMemInfoProtocol->MemInfoData.DimmsSpdData[Dimm];
                SmbiosType17->ModuleManufacturerID &= ~(BIT7);  // Clear the parity bit
                
                // They are defined in for NVDIMM in SPD for DDR4 and LPDDR3.
                // Set to 0 because Memory Technology is DRAM.
                // SmbiosType17->ModuleProductId = 0;
                // SmbiosType17->MemorySubContManId = 0;
                // SmbiosType17->MemorySubContProdId = 0;
                
                // For volatile memory device (such as Memory Type = DDR4 and Memory Technology = DRAM), 
                // Volatile Size would equal the total physical size of the memory device, 
                // with Non-volatile Size = 0 and Cache Size = 0.
                // SmbiosType17->NonVolatileSize = 0;
                SmbiosType17->VolatileSize = (UINT64)SmbiosType17->Size << 20; // in Bytes 
                // SmbiosType17->CacheSize = 0;
                
                // Memory Type is not Logical.
                // SmbiosType17->LogicalSize = 0;
                
                //
                // Runtime update Minimum/Maximum memory voltage
                //
                switch (DdrType) {
                    case MemoryTypeDdr4:
                    case MemoryTypeLpddr4:
                        SmbiosType17->MinimumVoltage = gMemInfoProtocol->MemInfoData.VddVoltage[gMemInfoProtocol->MemInfoData.Profile];
                        SmbiosType17->MaximumVoltage = gMemInfoProtocol->MemInfoData.VddVoltage[gMemInfoProtocol->MemInfoData.Profile]; 
                        break;
                    default:
                        SmbiosType17->MinimumVoltage = 0;
                        SmbiosType17->MaximumVoltage = 0;
                        break;
                }
              
            } // if (gMemInfoProtocol->MemInfoData.DimmStatus[Dimm] == DIMM_PRESENT)
            SmbiosHandle = SMBIOS_HANDLE_PI_RESERVED;
            Status = Smbios->Add(Smbios, NULL, &SmbiosHandle, (EFI_SMBIOS_TABLE_HEADER *)SmbiosType17);
            // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
            pBS->FreePool(Buffer);
        } // if (!EFI_ERROR(Status))
    } // for (Dimm = 0; Dimm < MEM_CFG_MAX_SOCKETS; Dimm++)
    
    // Remove the original smbios type 17 tables
    
    for (Dimm = 0; Dimm < MEM_CFG_MAX_SOCKETS; Dimm++) {
        if (OldTabelHandle[Dimm] != 0) {
            gAmiSmbiosProtocol->SmbiosDeleteStructure(OldTabelHandle[Dimm]);
        }
    }
    return;
}

/**
    Updates Memory related structures (Type 16-20) in
    input Buffer with dynamically detected Record for Intel Tiano
    SmBiosMemory Driver.

    @param Buffer 

    @retval EFI_STATUS EFI_SUCCESS

**/
EFI_STATUS
DynamicUpdateMemoryRecord(
    IN  SMBIOS_TABLE_ENTRY_POINT    *Buffer
)
{
    EFI_STATUS                      Status;
    SA_POLICY_PROTOCOL              *SaPolicy;
#if defined (TYPE16_STRUCTURE) && (TYPE16_STRUCTURE == 1)
    UINT8                           ChannelASlotMap;
    UINT8                           ChannelBSlotMap;
    UINT8                           BitIndex;
    UINT16                          MaxSockets;
    UINT8                           ChannelASlotNum;
    UINT8                           ChannelBSlotNum;
    UINT8                           Index;
#endif

    Status = pBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, (VOID **) &gMemInfoProtocol);
    ASSERT_EFI_ERROR (Status);
    
    ///
    /// Get the platform setup policy.
    ///
    Status = pBS->LocateProtocol (&gSaPolicyProtocolGuid, NULL, (VOID **)&SaPolicy);
    ASSERT_EFI_ERROR (Status);
    
    Status = GetConfigBlock ((VOID *)SaPolicy, &gMemoryDxeConfigGuid, (VOID *)&mMemoryDxeConfig);
    ASSERT_EFI_ERROR (Status);
    
#if defined (TYPE16_STRUCTURE) && (TYPE16_STRUCTURE == 1)
    ChannelASlotMap = mMemoryDxeConfig->ChannelASlotMap;
    ChannelBSlotMap = mMemoryDxeConfig->ChannelBSlotMap;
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
    MaxSockets  = ChannelASlotNum + ChannelBSlotNum;
   
    // Clean structures which need rebuild
    SMBIOS_DeleteStructureByType(16, 1);
    for (Index = 0; Index < MaxSockets; Index++) {
        SMBIOS_DeleteStructureByType(17, 1);
#if MEMORY_ERROR_INFO
        SMBIOS_DeleteStructureByType(18, 1);
#endif
    }
    SMBIOS_DeleteStructureByType(19, 1);
    SMBIOS_DeleteStructureByType(20, SMBIOS_FOR_ALL);
#endif

    UpdateSmbios_Type17();

    InstallSmbiosType20();

    return EFI_SUCCESS;
}

/**
    Update memory record DXE driver for Intel Tiano SmBiosMemory Driver.

    @param ImageHandle Image handle.
    @param SystemTable Pointer to the system table.

    @retval EFI_STATUS EFI_SUCCESS.

**/
EFI_STATUS EFIAPI
UpdateMemoryRecordDriverEntryPoint (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status;
    SMBIOS_TABLE_ENTRY_POINT    *SmbiosTableEntryPoint;

    InitAmiLib(ImageHandle, SystemTable);

    Status = pBS->LocateProtocol(&gAmiSmbiosProtocolGuid, NULL, (VOID **)&gAmiSmbiosProtocol);
    ASSERT_EFI_ERROR(Status);

    SmbiosTableEntryPoint = gAmiSmbiosProtocol->SmbiosGetTableEntryPoint();

    Status = DynamicUpdateMemoryRecord(SmbiosTableEntryPoint);
    ASSERT_EFI_ERROR(Status);

    return EFI_SUCCESS;
}

//-----------------------------------------------------------------------------
// SMBIOS Dynamic Maintain Functions
//-----------------------------------------------------------------------------

/**
    SMBIOSUpdateData protocol - Searches handle of Smbios Table by Type

    @param Type 
    @param Index 

    @retval UINT16 Handle or -1(if not found)

**/
UINT16
SMBIOS_FindStructureHandle(
    IN UINT8	Type,
    IN UINT8	Index
)
{
    EFI_STATUS  Status;
    UINT8       *Buffer;
    UINT16      BufferSize;
    UINT16      Handle;

    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(Type, Index, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        Handle = ((SMBIOS_STRUCTURE_HEADER*)Buffer)->Handle;
        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
        return Handle;
    } else {
        return (UINT16)-1;
    }
}

/**
    SMBIOS Delete Structure Type

    @param SmbiosBuffer 
    @param Type 
    @param Index 

    @retval UINTN count

**/
UINTN
SMBIOS_DeleteStructureByType(
	IN UINT8	Type,
    IN UINT8	Index
)
{
    UINT8	IndexNum;
    UINT16	Handle;
    UINTN	Count;

    Count = 0;
    if (Index != SMBIOS_FOR_ALL) {    // for Single
        Handle = SMBIOS_FindStructureHandle(Type, Index);
        if (Handle != SMBIOS_NOT_FOUND) {
            DEBUG((DEBUG_INFO, "SMBIOS_DeleteStructureByType - Type = %d\n", Type));
            gAmiSmbiosProtocol->SmbiosDeleteStructure(Handle);
            Count++;
        }
    } else {    // -1 for ALL
        for (IndexNum = 1; IndexNum < MAX_HANDLES; IndexNum++) {
            Handle = SMBIOS_FindStructureHandle(Type, IndexNum);
            if (Handle != SMBIOS_NOT_FOUND)	{
                DEBUG((DEBUG_INFO, "SMBIOS_DeleteStructureByType - Type = %d, Handle = %x\n", Type, Handle));
                gAmiSmbiosProtocol->SmbiosDeleteStructure(Handle);
                Count++;
            }
        }
    }

    return Count;
}

/**
    SMBIOS get structure total size

    @param BufferStart 

    @retval UINT16 Total Size.

**/
UINT16
SMBIOS_GetStructureTotalSize(
    IN UINT8	*BufferStart
)
{
    UINT8 *BufferEnd;

    BufferEnd = BufferStart;
    BufferEnd += ((SMBIOS_STRUCTURE_HEADER*)BufferStart)->Length;
    while (*(UINT16*)BufferEnd != 0)
    {
        BufferEnd++;
    }

    return (UINT16)(BufferEnd + 2 - BufferStart);   // +2 for double zero terminator
}

/**
    SMBIOS fix handle link

    @param SmbiosBuffer 


    @retval VOID

**/
VOID
SMBIOS_FixHandleLink(
    IN  VOID *SmbiosBuffer
)
{
    UINT16                              Handle;
    SMBIOS_PHYSICAL_MEM_ARRAY_INFO      *T16_p;
    SMBIOS_TABLE_TYPE17                 *T17_p;
    SMBIOS_MEM_ARRAY_MAP_ADDR_INFO      *T19_p;
    SMBIOS_MEM_DEV_MAP_ADDR_INFO        *T20_p;
    UINT16                              T19_Handle;
    UINT64                              T17_Size_KB;
    UINT64                              T20_Size_KB;
    UINTN                               Q_flag;
    UINT8                               i, j;
    EFI_STATUS                          Status;
    UINT8                               *Buffer;
    UINT16                              BufferSize;
    UINT8                               *Buffer2;
    UINT16                              BufferSize2;

    T16_p               = NULL;
    T17_p               = NULL;
    T19_p               = NULL;
    T20_p               = NULL;
    T19_Handle          = SMBIOS_UNKNOWN;
    Q_flag              = 0;


#if MEMORY_ERROR_INFO
    // Looking for Type 16
    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(16, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        T16_p = (SMBIOS_PHYSICAL_MEM_ARRAY_INFO *)Buffer;
        if (T16_p->MemErrInfoHandle == SMBIOS_UNKNOWN) {
            Handle = SMBIOS_FindStructureHandle(18, 1);
            if (Handle != SMBIOS_NOT_FOUND) {
                T16_p->MemErrInfoHandle = Handle;
                gAmiSmbiosProtocol->SmbiosWriteStructure(T16_p->StructureType.Handle, Buffer, BufferSize);
            }
        }
        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }

    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(17, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        T17_p = (SMBIOS_TABLE_TYPE17 *)Buffer;
        if (T17_p->MemErrorInfoHandle == SMBIOS_UNKNOWN) {
            Handle = SMBIOS_FindStructureHandle(18, 2);
            if (Handle != SMBIOS_NOT_FOUND) {
                T17_p->MemErrorInfoHandle = Handle;
                gAmiSmbiosProtocol->SmbiosWriteStructure(T17_p->StructureType.Handle, Buffer, BufferSize);
            }
        }
        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }

    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(17, 3, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        T17_p = (SMBIOS_TABLE_TYPE17 *)Buffer;
        if (T17_p->MemErrorInfoHandle == SMBIOS_UNKNOWN) {
            Handle = SMBIOS_FindStructureHandle(18, 3);
            if (Handle != SMBIOS_NOT_FOUND) {
                T17_p->MemErrorInfoHandle = Handle;
                gAmiSmbiosProtocol->SmbiosWriteStructure(T17_p->StructureType.Handle, Buffer, BufferSize);
            }
        }
        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }
#endif

    // Looking for Type 19 to set MemoryArrayHandle
    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(19, 1, &Buffer, &BufferSize);
    if (!EFI_ERROR(Status)) {
        T19_p = (SMBIOS_MEM_ARRAY_MAP_ADDR_INFO *)Buffer;
        T19_Handle = T19_p->StructureType.Handle;
        if (T19_p->MemoryArrayHandle == SMBIOS_UNKNOWN) {
            // Looking for Type 16
            Handle = SMBIOS_FindStructureHandle(16, 1);
            if (Handle != SMBIOS_NOT_FOUND) {
                T19_p->MemoryArrayHandle = Handle;
                gAmiSmbiosProtocol->SmbiosWriteStructure(T19_Handle, Buffer, BufferSize);
            }
        }
        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
        pBS->FreePool(Buffer);
    }

    Q_flag = 0;
    // Looking for Type 20 to set MemoryArrayMapAddrHandle and MemoryDeviceHandle
    for(i = 1; i < MAX_HANDLES; i++) {
        Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(20, i, &Buffer, &BufferSize);
        if (!EFI_ERROR(Status)) {
            T20_p = (SMBIOS_MEM_DEV_MAP_ADDR_INFO *)Buffer;
            T20_p->MemoryArrayMapAddrHandle = T19_Handle;
            if (T20_p->MemoryDeviceHandle == SMBIOS_UNKNOWN) {
                if ((T20_p->EndingAddress == 0xFFFFFFFF) && (T20_p->StartingAddress == 0xFFFFFFFF)) {
                    //
                    // Transfer Extended EndAddress and Extended Starting Address to KB.
                    //
                    T20_Size_KB = ((T20_p->ExtendedEndAddr + 1) - T20_p->ExtendedStartAddr)/1024;
                    
                } else {
                    T20_Size_KB = (UINT64)((T20_p->EndingAddress + 1) - (T20_p->StartingAddress));  
                }
                
                // Looking for Type 17
                for(j = i; j < MAX_HANDLES; j++) {
                    Status = gAmiSmbiosProtocol->SmbiosReadStrucByType(17, j, &Buffer2, &BufferSize2);
                    if (!EFI_ERROR(Status)) {
                        T17_p = (SMBIOS_TABLE_TYPE17 *)Buffer2;
                        T17_Size_KB = (UINT32)(T17_p->Size & 0x7FFF);
                        if (T17_Size_KB == 0x7FFF){
                            T17_Size_KB = (UINT64)(T17_p->ExtendedSize) * 1024;
                        } else {
                            T17_Size_KB = (UINT64)(T17_Size_KB * ((T17_p->Size & 0x8000) ? 1 : 1024));
                        }
                        if (T17_Size_KB == T20_Size_KB) {
                            if(!Lock_T17_Handle_Tmp) {
                                if(T17_Handle_Tmp != T17_p->Hdr.Handle) {
                                    Lock_T17_Handle_Tmp = TRUE;
                                    T17_Handle_Tmp = T17_p->Hdr.Handle;
                                    T20_p->MemoryDeviceHandle = T17_p->Hdr.Handle;
                                }
                            }
                        }
                        // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
                        pBS->FreePool(Buffer2);
                    } // if (!EFI_ERROR(Status))
                } // for(j = i; j < MAX_HANDLES; j++)
            } // if (T20_p->MemoryDeviceHandle == SMBIOS_UNKNOWN)
            gAmiSmbiosProtocol->SmbiosWriteStructure(T20_p->StructureType.Handle, Buffer, BufferSize);
            // Free memory allocated by the earlier gAmiSmbiosProtocol->SmbiosReadStrucByType call
            pBS->FreePool(Buffer);
            Q_flag++;
        } // if (!EFI_ERROR(Status))

        if (Q_flag == 0)
            break;
    }
}

