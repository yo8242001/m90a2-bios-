//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file OemBiosGuardHookLib.c


*/
#include <Token.h>
#include <Uefi.h>
#include <Base.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/BaseLib.h>

/**
    Programs SPI part hook retuen 

    @param pByteAddress
        Byte
        Length

    @retval 
    true : Use BiosGuard command
    false: Use normal Flash command.

**/
BOOLEAN
OemBGProgramsHookCommand (
    IN volatile UINT8*      pByteAddress,
    IN UINT8                *Byte,
#if FLASH_VERSION < 30
    IN OUT UINT32               *Length
#else
    IN OUT UINT32               *Length,
    IN      BOOLEAN         IsMappedAddress
#endif   
)
{
    return TRUE;
}

/**
    Erase SPI part hook retuen 

    @param pByteAddress
        Length

    @retval 
    true : Use BiosGuard command
    false: Use normal Flash command.

**/
BOOLEAN
OemBGEraseHookCommand (
    IN volatile UINT8*      pByteAddress,
#if FLASH_VERSION < 30
    IN OUT UINT32           Length
#else
    IN OUT UINT32           Length,
    IN      BOOLEAN         IsMappedAddress
#endif   
)
{
    return TRUE;
}