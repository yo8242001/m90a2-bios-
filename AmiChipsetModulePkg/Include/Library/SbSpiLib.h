//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file SbSpiLib.h
  This file contains SPI controller library functions.
*/

#ifndef __SB_SPI_LIB_H__
#define __SB_SPI_LIB_H__

#define CS_HIGH     1
#define CS_LOW      0

#ifdef __cplusplus
extern "C" {
#endif

/**    
    This function initial GSPI.

    @param GspiBarAddress - Bar address of the GSPI Controller
    @param SpiClkKHz - SPI clock in KHz

    @retval  EFI_SUCCESS - Initialization is done.
    @retval  EFI_UNSUPPORTED - Initialization is failed.
**/
EFI_STATUS
GspiInit(
    IN UINTN      GspiBarAddress,
    IN UINTN      SpiClkKHz
);

/**
    This function disable SSP operation and clock.

    @param GspiBarAddress - Bar address of the GSPI Controller

    @retval   None
**/
VOID
GspiStop(
    IN UINTN      GspiBarAddress
);

/**
    This function Set the Chip Select pin state.

    @param    GspiBarAddress - Bar address of the GSPI Controller
    @param    State - Should be CS_HIGH or CS_LOW

    @retval   None

**/
VOID
SetSpiCsState(
    IN UINTN      GspiBarAddress,
    IN UINT8      State
);

/**
    This function read 1 bytes from MISO

    @param    GspiBarAddress - Bar address of the GSPI Controller
    @param    Value - Pointer to the byte data read from SPI
    @param    Sscr0 - SPI_BUS_INSTANCE->Sscr0
    @param    Sscr1 - SPI_BUS_INSTANCE->Sscr1

    @retval   EFI_SUCCESS - Data Read is successful
    @retval   EFI_INVALID_PARAMETER - GspiBarAddress is invalid (0)
    @retval   EFI_DEVICE_ERROR - Data Read is timeout
**/
EFI_STATUS
SpiRead8 (
    IN UINTN      GspiBarAddress,
    IN OUT UINT8  *Value,
    IN UINT32     Sscr0,
    IN UINT32     Sscr1
);

/**
    This function output 1 bytes from MOSI

    @param    GspiBarAddress - Bar address of the GSPI Controller
    @param    Value - Pointer to the byte data write to SPI
    @param    Sscr0 - SPI_BUS_INSTANCE->Sscr0
    @param    Sscr1 - SPI_BUS_INSTANCE->Sscr1

    @retval   EFI_SUCCESS - Data Write is successful
    @retval   EFI_INVALID_PARAMETER - GspiBarAddress is invalid (0)
    @retval   EFI_DEVICE_ERROR - Data Write is timeout
**/
EFI_STATUS
SpiWrite8 (
    IN UINTN      GspiBarAddress,
    IN OUT UINT8  *Value,
    IN UINT32     Sscr0,
    IN UINT32     Sscr1
);

#ifdef __cplusplus
}
#endif
#endif

