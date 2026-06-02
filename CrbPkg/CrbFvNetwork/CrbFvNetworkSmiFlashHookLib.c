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

/**
    This function is SW SMI hook that sets Flash Block Description
    type for AMI AFU utility.

    @param 
        SwSmiNum    - SW SMI value number
        Buffer      - Flash descriptor address

    @retval VOID

**/

VOID
AppendFvNetworkToAFU(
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
    	
        if (BlockDesc[Index].StartAddress < FV_NETWORK_OFFSET) {
            continue;
        }

        if (BlockDesc[Index].StartAddress >= (FV_NETWORK_OFFSET + FV_NETWORK_SIZE)) {
            continue;
        }

        BlockDesc[Index].Type = MAIN_BLOCK;
    }
}
