//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbDxeLib.c
    This file contains Chipset Reference Board related code that
    is needed for DXE stage. 
    To avoid code duplication this file is made as a library and
    linked both in DXE CRB FFS.

**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <Protocol/SmiFlash.h>
#include <Library/DebugLib.h>

// Produced Protocols

// Consumed Protocols

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

//---------------------------------------------------------------------------

#define FLASH_DEVICE_BASE_ADDRESS           (0xFFFFFFFF-FLASH_SIZE+1)
#define FV_BB_AFTER_MEMORY_BLOCK_ADDRESS    (FV_BB_AFTER_MEMORY_BASE-FLASH_DEVICE_BASE_ADDRESS)
#define FV_BB_AFTER_MEMORY_BLOCK_END        (FV_BB_AFTER_MEMORY_BLOCK_ADDRESS+FV_BB_AFTER_MEMORY_SIZE)
#define FV_BB_AFTER_MEMORY_OFFSET           (0xFFFFFFFF-FV_BB_AFTER_MEMORY_BASE+1)
#if defined(FSP_WRAPPER_ENABLE) && (FSP_WRAPPER_ENABLE == 1)
#undef FV_BB_AFTER_MEMORY_BLOCK_END
#define FV_BB_AFTER_MEMORY_BLOCK_END        (FV_BB_AFTER_MEMORY_BLOCK_ADDRESS+FV_BB_AFTER_MEMORY_SIZE+FV_FSP_SIZE)
#endif
/**
    This function is SW SMI hook that sets Flash Block Description
    type for AMI AFU utility.

    @param 
        SwSmiNum    - SW SMI value number
        Buffer      - Flash descriptor address

    @retval VOID

**/

VOID
AppendFvBBAfterMemoryToAFU(
  IN UINT8  SwSmiNum,
  IN UINT64 Buffer
)
{
    BLOCK_DESC  *BlockDesc;
    UINTN       Index;

    // return if SW SMI value is not "Get Flash Info"
    if (SwSmiNum != SMIFLASH_GET_FLASH_INFO) {
        return;
    }

    BlockDesc = ((BLOCK_DESC*) & ((INFO_BLOCK*)Buffer)->Blocks);

    for (Index = 0; Index < ((INFO_BLOCK*)Buffer)->TotalBlocks; Index++) {
    	
        if (BlockDesc[Index].StartAddress < FV_BB_AFTER_MEMORY_BLOCK_ADDRESS) {
            continue;
        }

        if (BlockDesc[Index].StartAddress >= FV_BB_AFTER_MEMORY_BLOCK_END) {
            continue;
        }

        BlockDesc[Index].Type = BOOT_BLOCK;
    }
}
