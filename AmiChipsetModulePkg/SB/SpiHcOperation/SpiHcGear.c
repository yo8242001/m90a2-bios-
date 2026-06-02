//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SpiHcGear.c
    This file contains code for Spi Hc Operation Protocol initialization
    in the DXE stage

*/

// Module specific Includes
#include "SpiHcOperationDxe.h"
#include <Library/SbSpiLib.h>
#include <AmiPchRegsSerialIo.h>
#include <AmiPchRegsSerialIoUart.h>

EFI_STATUS
CalculateMnFactor(
    IN UINTN          SpiClkKHz,
    IN OUT UINT32     *MFactor,
    IN OUT UINT32     *NFactor
);

EFI_STATUS
GetChipInfo(
    IN SPI_BUS_INSTANCE   *SpiContext,
    IN UINTN              Index
);

/**

    Get where the current host controller

    @param[in]   This                  SPI Host Controller
    @param[out]  Info                  Get the host info

    @retval EFI_SUCCESS
    @retval EFI_INVALID_PARAMETER      Info was NULL

 **/
EFI_STATUS
EFIAPI
SpiHcGetInfo(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This,
    OUT       AMI_SPI_LOCATION_INFO             *Info
    )
{
    SPI_BUS_INSTANCE    *SpiPort;

    if (Info == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    CopyMem (Info, &SpiPort->Location, sizeof (AMI_SPI_LOCATION_INFO));

    return EFI_SUCCESS;
}

/**

  GSPI initialization

  @param[in]  This                  SPI Host Controller
  @param[in]  SpiClkKHz             SPI clock in KHz
  @param[in]  Flags                 BIT0 : CPOL. 0 = The inactive or idle state of the SSPSCLK is low.
                                    1 = The inactive or idle state of the SSPSCLK is high.
                                    BIT1 : CPHA. 0 = SSPSCLK is inactive one cycle at the start of a frame and cycle
                                    at the end of a frame.
                                    1 = SSPSCLK is inactive for one half cycle at the start of a frame
                                    and one cycle at the end of a frame.

  @retval EFI_SUCCESS
  @retval EFI_UNSUPPORTED           Doesn't support this function

**/
EFI_STATUS
EFIAPI
SpiHcInit(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This,
    IN  UINTN                                   SpiClkKHz,
    IN  UINT32                                  Flags
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;
    
    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    
    if (SpiPort->Location.BaseAddress == 0) {
        GetChipInfo (SpiPort, SpiPort->Location.HcIndex);
    }

    GspiBarAddress = SpiPort->Location.BaseAddress;

    SpiPort->Sscr0 = 0x7;
    SpiPort->Sscr1 = 0;

    // CPOL
    if (Flags & BIT0) {
        SpiPort->Sscr1 |= SSCR1_SPO;
    }
    // CPHA
    if (Flags & BIT1) {
        SpiPort->Sscr1 |= SSCR1_SPH;
    }
        
    return GspiInit(GspiBarAddress, SpiClkKHz);
}

/**

  Disable GSPI operation and clock.

  @param[in]  This                  SPI Host Controller

  @retval None

**/
VOID
EFIAPI
SpiHcStop(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;

    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);

    GspiBarAddress = SpiPort->Location.BaseAddress;

    GspiStop(GspiBarAddress);

    SpiPort->Location.BaseAddress = 0;
    SpiPort->Sscr0 = 0;
    SpiPort->Sscr1 = 0;
}

/**

  Set the Chip Select pin state.

  @param[in]  This                  SPI Host Controller
  @param[in]  State                 Should be CS_HIGH or CS_LOW

  @retval None

**/
VOID
EFIAPI
SpiHcSetCsState(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This,
    IN  UINT8                                   State
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;
    
    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    
    GspiBarAddress = SpiPort->Location.BaseAddress;
    
    SetSpiCsState(GspiBarAddress, State);
}

/**

  Output 1 byte from MOSI

  @param[in]  This                  SPI Host Controller
  @param[in][out] Value             Pointer to the byte data write to SPI

  @retval EFI_SUCCESS               Data Write is successful
  @retval EFI_INVALID_PARAMETER     Bar is invalid (0)
  @retval EFI_DEVICE_ERROR          Data Write is timeout

**/
EFI_STATUS
EFIAPI
SpiHcWrite8(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This,
    IN  OUT UINT8                               *Value
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;
    
    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    
    GspiBarAddress = SpiPort->Location.BaseAddress;
    
    return SpiWrite8(GspiBarAddress, Value, SpiPort->Sscr0, SpiPort->Sscr1);
}

/**

  Read 1 byte from MOSI

  @param[in]  This                  SPI Host Controller
  @param[in][out] Value             Pointer to the byte data read from SPI

  @retval EFI_SUCCESS               Data Read is successful
  @retval EFI_INVALID_PARAMETER     Bar is invalid (0)
  @retval EFI_DEVICE_ERROR          Data Read is timeout

**/
EFI_STATUS
EFIAPI
SpiHcRead8(
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This,
    IN  OUT UINT8                               *Value
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;
    
    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    
    GspiBarAddress = SpiPort->Location.BaseAddress;
    
    return SpiRead8(GspiBarAddress, Value, SpiPort->Sscr0, SpiPort->Sscr1);
}

/**

    Reset SPI Host

    @param[in]  This                  SPI Host Controller

    @retval EFI_INVALID_PARAMETER     Bar is invalid (0)
    @retval EFI_SUCCESS               Reset SPI Host is successful

**/
EFI_STATUS
EFIAPI
SpiHcReset (
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL     *This
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               MmioBase;

    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = SpiPort->Location.BaseAddress;

    if (MmioBase == 0) {
        return EFI_UNSUPPORTED;
    }

    MmioAnd32 (
      (UINTN) MmioBase + R_SERIAL_IO_MEM_PPR_RESETS,
      (UINT32) ~(B_SERIAL_IO_MEM_PPR_RESETS_FUNC | B_SERIAL_IO_MEM_PPR_RESETS_APB | B_SERIAL_IO_MEM_PPR_RESETS_IDMA)
      );

    MmioRead32 ((UINTN) MmioBase + R_SERIAL_IO_MEM_PPR_RESETS);

    MmioOr32 (
      (UINTN) MmioBase + R_SERIAL_IO_MEM_PPR_RESETS,
      B_SERIAL_IO_MEM_PPR_RESETS_FUNC | B_SERIAL_IO_MEM_PPR_RESETS_APB | B_SERIAL_IO_MEM_PPR_RESETS_IDMA
      );

    MmioRead32 ((UINTN) MmioBase + R_SERIAL_IO_MEM_PPR_RESETS);

    return EFI_SUCCESS;
}

/**

  Set up the clock generator to produce the correct clock frequency

  @param[in]  This                  SPI Host Controller
  @param[in]  ClockHz               Pointer to the requested clock frequency. The SPI
                                    host controller will choose a supported clock
                                    frequency which is less then or equal to this
                                    value. Specify zero to turn the clock generator
                                    off. The actual clock frequency supported by the
                                    SPI host controller will be returned.

  @retval EFI_SUCCESS               The clock was set up successfully
  @retval EFI_UNSUPPORTED           The SPI controller was not able to support the
                                    frequency requested by ClockHz

**/
EFI_STATUS
EFIAPI
SpiHcSetClock (
    IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
    IN  UINT32                                *ClockHz
    )
{
    SPI_BUS_INSTANCE    *SpiPort;
    UINTN               GspiBarAddress;
    UINT32              DivM;
    UINT32              DivN;
    UINTN               SpiClkKHz;
    EFI_STATUS          Status;
    UINT32              ClkReg;
    
    SpiPort = SPI_PRIVATE_DATA_FROM_THIS (This);
    
    GspiBarAddress = SpiPort->Location.BaseAddress;

    if (GspiBarAddress == 0) {
        return EFI_UNSUPPORTED;
    }

    if (MmioRead32(GspiBarAddress) == 0xFFFFFFFF) {
        return EFI_UNSUPPORTED;
    }

    SpiClkKHz = (UINTN)(*ClockHz/1000);

    Status = CalculateMnFactor(SpiClkKHz, &DivM, &DivN);
    if (EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
    }

    MmioWrite32(GspiBarAddress + R_SERIAL_IO_MEM_PPR_CLK,
     (B_SERIAL_IO_MEM_PPR_CLK_UPDATE | (DivN << 16) | (DivM << 1) | B_SERIAL_IO_MEM_PPR_CLK_EN )
    );
    
    // cppcheck-suppress unreadVariable
    ClkReg = MmioRead32(GspiBarAddress + R_SERIAL_IO_MEM_PPR_CLK);
    DEBUG((DEBUG_INFO, "SpiHcSetClock ClkReg = 0x%x\n", ClkReg));
    
    // SPI Clock = Base Clock * M/N
    SpiClkKHz = (UINTN)((BASE_CLOCK_KHZ * DivM)/DivN);
    *ClockHz = (UINT32)(SpiClkKHz * 1000);
    
    return EFI_SUCCESS;
}

/**

    Initialize the SPI Hc Operation Protocol

    @param [in] SpiHelper       Address of an AMI_SPI_HC_OPERATION_PROTOCOL structure

    @retval EFI_SUCCESS         Driver API properly initialized

**/
EFI_STATUS
SpiHcOperationProtocolInit (
    IN AMI_SPI_HC_OPERATION_PROTOCOL     *SpiHcOperation
    )
{
    DEBUG ((EFI_D_INFO, "SpiHcOperationProtocolInit ..\n" ));

    //
    //  Initialize the SPI Hc Operation Protocol
    //
    SpiHcOperation->Version             = AMI_SPI_HC_VERSION_1;
    SpiHcOperation->GetInfo             = SpiHcGetInfo;
    SpiHcOperation->GspiInit            = SpiHcInit;
    SpiHcOperation->GspiStop            = SpiHcStop;
    SpiHcOperation->SetCsState          = SpiHcSetCsState;
    SpiHcOperation->SpiWrite8           = SpiHcWrite8;
    SpiHcOperation->SpiRead8            = SpiHcRead8;
    SpiHcOperation->Reset               = SpiHcReset;
    SpiHcOperation->SetClock            = SpiHcSetClock;

    return EFI_SUCCESS;
}

