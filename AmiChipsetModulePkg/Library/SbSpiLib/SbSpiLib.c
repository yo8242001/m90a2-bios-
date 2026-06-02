//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <Token.h>
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/SbSpiLib.h>
#include <AmiPchRegsSerialIo.h>
#include <AmiPchRegsSerialIoUart.h>

#define DIV_MAX_VALUE   32767

// SPI Register define
#define GSPI_SSCR0      0x0
#define SSCR0_SSE       BIT7

#define GSPI_SSCR1      0x4

#define GSPI_SSSR       0x8
#define GSPI_SSDR       0x10

// Global Variable definition

/**
    Calculate M/N Factors for SPI Clock.

    @param SpiClkKHz - SPI clock in KHz
    @param *DivM - M Factor
    @param *DivN - N Factor

    @retval  EFI_SUCCESS - Calculation is successful.
    @retval  EFI_UNSUPPORTED - Calculation is failed.
**/
EFI_STATUS
CalculateMnFactor(
    IN UINTN          SpiClkKHz,
    IN OUT UINT32     *MFactor,
    IN OUT UINT32     *NFactor
)
{
    UINT32      DivM;
    UINT32      DivN;
    UINT32      Loop;
    UINT32      Index;
    UINT32      MinData;

    DEBUG((DEBUG_INFO, "CalculateMnFactor ..\n"));
    // SPI Clock = Base Clock * M/N
    DivM = (UINT32)SpiClkKHz;
    DivN = BASE_CLOCK_KHZ;
    MinData = MIN(DivM, DivN);
    //DEBUG((DEBUG_INFO, "MinData = 0x%x\n", MinData));
    for (Loop = 2; Loop <= MinData; Loop++) {
        DivM = (UINT32)SpiClkKHz;
        DivN = BASE_CLOCK_KHZ;
        if ((DivM > DIV_MAX_VALUE) || (DivN > DIV_MAX_VALUE)) {
            for (Index = Loop; Index <= MinData; Index++) {
                //DEBUG((DEBUG_INFO, "Index = 0x%x\n", Index));
                if ((MinData % Index) == 0) {
                    // Find the divider which makes the remainder being 0
                    break;
                }
            }
            Loop = Index;
            Index = MIN(Index, MinData);
            DivM /= Index;
            DivN /= Index;
        }
        if ((DivM <= DIV_MAX_VALUE) && (DivN <= DIV_MAX_VALUE)) {
            // Find proper M and N
            break;
        }
    }

    if ((DivM <= DIV_MAX_VALUE) && (DivN <= DIV_MAX_VALUE)) {
        *MFactor = DivM;
        *NFactor = DivN;
        DEBUG((DEBUG_INFO, "*MFactor = 0x%x\n", *MFactor));
        DEBUG((DEBUG_INFO, "*NFactor = 0x%x\n", *NFactor));
        return EFI_SUCCESS;
    } else {
        DEBUG((DEBUG_INFO, "Failed to find out proper M and N ..\n"));
        return EFI_UNSUPPORTED;
    }
}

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
)
{
    UINT32      DivM;
    UINT32      DivN;
    EFI_STATUS  Status;
    UINT32      ClkReg;

    if (GspiBarAddress == 0) {
        return EFI_UNSUPPORTED;
    }
    if (MmioRead32(GspiBarAddress) == 0xFFFFFFFF) {
        return EFI_UNSUPPORTED;
    }

    Status = CalculateMnFactor(SpiClkKHz, &DivM, &DivN);
    if (EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
    }

    DEBUG((DEBUG_INFO, "GSPI Bar Address = 0x%lx\n", GspiBarAddress));

    MmioWrite32(GspiBarAddress + R_SERIAL_IO_MEM_PPR_CLK,
     (B_SERIAL_IO_MEM_PPR_CLK_UPDATE | (DivN << 16) | (DivM << 1) | B_SERIAL_IO_MEM_PPR_CLK_EN )
    );
    ClkReg = MmioRead32(GspiBarAddress + R_SERIAL_IO_MEM_PPR_CLK);
    DEBUG((DEBUG_INFO, "GSPI ClkReg = 0x%x\n", ClkReg));

    MmioOr32(GspiBarAddress + R_SERIAL_IO_MEM_SPI_CS_CONTROL, BIT0);

    MmioWrite32(GspiBarAddress + GSPI_SSCR0, 0);
    MmioWrite32(GspiBarAddress + GSPI_SSCR1, 0);

    MmioOr32 ((UINTN)(GspiBarAddress + R_SERIAL_IO_MEM_PPR_RESETS), B_SERIAL_IO_MEM_PPR_RESETS_FUNC | B_SERIAL_IO_MEM_PPR_RESETS_APB | B_SERIAL_IO_MEM_PPR_RESETS_IDMA);
    return EFI_SUCCESS;
}

/**
    This function disable SSP operation and clock.

    @param GspiBarAddress - Bar address of the GSPI Controller

    @retval   None
**/
VOID
GspiStop(
    IN UINTN      GspiBarAddress
)
{
    if (GspiBarAddress == 0) {
        return;
    }

    MmioWrite32(GspiBarAddress + GSPI_SSCR0, 0);
    MmioWrite32(GspiBarAddress + GSPI_SSCR1, 0);
    MmioWrite32(GspiBarAddress + R_SERIAL_IO_MEM_PPR_CLK, 0);
}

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
)
{
    UINT32      CsCtrlReg;

    if (GspiBarAddress == 0) {
        return;
    }

    CsCtrlReg = MmioRead32(GspiBarAddress + R_SERIAL_IO_MEM_SPI_CS_CONTROL);
    if (State == CS_HIGH) {
        CsCtrlReg |= BIT1;
    }
    if (State == CS_LOW) {
        CsCtrlReg &= ~BIT1;
    }
    MmioWrite32(GspiBarAddress + R_SERIAL_IO_MEM_SPI_CS_CONTROL, CsCtrlReg);
}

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
)
{
    UINT32    Data = 0;
    UINT32    SSSR;
    UINTN     Index;

    if (GspiBarAddress == 0) {
        return EFI_INVALID_PARAMETER;
    }

    Data |= *Value;

    MmioWrite32(GspiBarAddress + GSPI_SSCR0, (Sscr0 | SSCR0_SSE));
    MmioWrite32(GspiBarAddress + GSPI_SSCR1, Sscr1);
    MmioWrite32(GspiBarAddress + GSPI_SSDR, Data);

    for (Index = 0 ; Index < SPI_TIMEOUT_LOOPS ; Index ++) {
        SSSR = MmioRead32(GspiBarAddress + GSPI_SSSR);
        if ((SSSR & (BIT2|BIT3)) == 0xC) {
            break;
        }
    }

    if (Index >= SPI_TIMEOUT_LOOPS) {
        *Value = 0;
        return EFI_DEVICE_ERROR;
    }

    Data = MmioRead32(GspiBarAddress + GSPI_SSDR);
    *Value = (Data & 0xFF);
    return EFI_SUCCESS;
}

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
)
{
    UINT32      Data;
    UINT32      SSSR;
    UINTN       Index;

    if (GspiBarAddress == 0) {
        *Value = 0;
        return EFI_INVALID_PARAMETER;
    }

    MmioWrite32(GspiBarAddress + GSPI_SSCR0, (Sscr0 | BIT7));   // SET SSCR0
    MmioWrite32(GspiBarAddress + GSPI_SSCR1, Sscr1);            // SET SSCR1  Rx
    MmioWrite32(GspiBarAddress + GSPI_SSDR, 0);                 // SET SSDR

    for (Index = 0 ; Index < SPI_TIMEOUT_LOOPS ; Index ++) {
        SSSR = MmioRead32(GspiBarAddress + GSPI_SSSR);
        if ((SSSR & (BIT2|BIT3)) == 0xC) {
            break;
        }
    }

    if (Index >= SPI_TIMEOUT_LOOPS) {
        *Value = 0;
        return EFI_DEVICE_ERROR;
    }

    Data = MmioRead32(GspiBarAddress + GSPI_SSDR);
    *Value = (Data & 0xFF);
    return EFI_SUCCESS;
}

