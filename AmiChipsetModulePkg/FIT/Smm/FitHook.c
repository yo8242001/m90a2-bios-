//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file FitHook.c
    SW SMI hook.

**/

#include <AmiDxeLib.h>
#include <Protocol/AmiSmiFlash.h>
#include <Library/DebugLib.h>
#include "Token.h"

#define FLASH_DEVICE_BASE_ADDRESS       (0xFFFFFFFF - FLASH_SIZE + 1)
#define FV_DATA_BLOCK_ADDRESS           (FV_DATA_BASE - FLASH_DEVICE_BASE_ADDRESS)
#define FV_DATA_BLOCK_END               (FV_DATA_BLOCK_ADDRESS + FV_DATA_SIZE)
#define FV_DATA_TABLE_OFFSET            (0xFFFFFFFF - FV_DATA_BASE + 1)

#if AMI_CRB_INTEL_TOP_SWAP_SUPPORT && FV_DATA_BUILD_TIME_BACKUP
#define FV_DATA_BLOCK_BACKUP_ADDRESS    (FV_DATA_BACKUP_BASE - FLASH_DEVICE_BASE_ADDRESS)
#define FV_DATA_BLOCK_BACKUP_END        (FV_DATA_BLOCK_BACKUP_ADDRESS + FV_DATA_SIZE)
#endif
/**
    This function is SW SMI hook that sets Flash Block Description
    type for AMI AFU utility. (EIP#58139)

    @param 
        SwSmiNum    - SW SMI value number
        Buffer      - Flash descriptor address

    @retval VOID

**/

VOID AppendFvDataToAFU_UpdateBlockTypeId (
    IN UINT8  SwSmiNum,
    IN UINT64 Buffer )
{
    AMI_SMI_FLASH_BLOCK_DESC *BlockDesc;
    UINTN  i;

    // return if SW SMI value is not "Get Flash Info"
    if (SwSmiNum != AMI_SMI_FLASH_GET_FLASH_INFO_SMI)
        return;

    BlockDesc = (AMI_SMI_FLASH_BLOCK_DESC*)&((AMI_SMI_FLASH_INFO_BLOCK*)Buffer)->Blocks;

    for (i = 0; i < ((AMI_SMI_FLASH_INFO_BLOCK*)Buffer)->TotalBlocks; i++) {
        if ( (BlockDesc[i].StartAddress >= FV_DATA_BLOCK_ADDRESS) && (BlockDesc[i].StartAddress < FV_DATA_BLOCK_END) ) {
            BlockDesc[i].Type = AMI_SMI_FLASH_BOOT_BLOCK;
            DEBUG((DEBUG_INFO,"AppendFvDataToAFU_UpdateBlockTypeId:[%x] Found FV_DATA Blocks %08X\n",BlockDesc[i].Type, BlockDesc[i].StartAddress));
        }
#if AMI_CRB_INTEL_TOP_SWAP_SUPPORT && FV_DATA_BUILD_TIME_BACKUP
        if ( (BlockDesc[i].StartAddress >= FV_DATA_BLOCK_BACKUP_ADDRESS) && (BlockDesc[i].StartAddress < FV_DATA_BLOCK_BACKUP_END) ){
            BlockDesc[i].Type = AMI_SMI_FLASH_BOOT_BACKUP_BLOCK;
            DEBUG((DEBUG_INFO,"AppendFvDataToAFU_UpdateBlockTypeId:[%x] Found FV_DATA_BACKUP Blocks %08X\n",BlockDesc[i].Type, BlockDesc[i].StartAddress));
        }
#endif        
    }
}
