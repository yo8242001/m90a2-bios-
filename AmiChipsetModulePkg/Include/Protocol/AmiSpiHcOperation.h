//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSpiHcOperation.h
    This file contains Ami SPI HC Operation Protocol data structures 
    definitions

*/
#ifndef _AMI_SPI_HC_OPERATION_H_
#define _AMI_SPI_HC_OPERATION_H_

#define AMI_SPI_HC_VERSION_1  0x00000001

typedef struct _AMI_SPI_HC_OPERATION_PROTOCOL  AMI_SPI_HC_OPERATION_PROTOCOL;

/**** PORTING REQUIRED ****
//
// SPI Bus/Dev/Func #
//
#define PCI_DEVICE_NUMBER_SPI0      22
#define PCI_DEVICE_NUMBER_SPI1      23
#define PCI_FUNCTION_NUMBER_SPI0    0
#define PCI_FUNCTION_NUMBER_SPI1    1
#define PCI_FUNCTION_NUMBER_SPI2    2
#define PCI_FUNCTION_NUMBER_SPI3    3
#define PCI_FUNCTION_NUMBER_SPI4    0
#define PCI_FUNCTION_NUMBER_SPI5    1
#define PCI_FUNCTION_NUMBER_SPI6    2
**** PORTING REQUIRED ****/

typedef struct {
  UINTN                     BaseAddress;
  UINTN                     HcIndex;
} AMI_SPI_LOCATION_INFO;

/**

  Get where the current host controller

  @param[in]   This                  SPI Host Controller
  @param[out]  Info                  Get the host info

  @retval EFI_SUCCESS
  @retval EFI_INVALID_PARAMETER      Info was NULL  

**/
typedef
EFI_STATUS
(EFIAPI *SPI_HC_GET_INFO)(
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  OUT       AMI_SPI_LOCATION_INFO           *Info
  );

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
typedef
EFI_STATUS
(EFIAPI *SPI_HC_INIT) (
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  IN  UINTN                                 SpiClkKHz,
  IN  UINT32                                Flags
  );

/**

  Disable GSPI operation and clock.

  @param[in]  This                  SPI Host Controller

  @retval None

**/
typedef
VOID
(EFIAPI *SPI_HC_STOP) (
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This
  );

/**

  Set the Chip Select pin state.

  @param[in]  This                  SPI Host Controller
  @param[in]  State                 Should be CS_HIGH or CS_LOW

  @retval None

**/
typedef
VOID
(EFIAPI *SPI_HC_SET_CS_STATE) (
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  IN  UINT8                                 State
  );

/**

  Output 1 byte from MOSI

  @param[in]  This                  SPI Host Controller
  @param[in][out] Value             Pointer to the byte data write to SPI

  @retval EFI_SUCCESS               Data Write is successful
  @retval EFI_INVALID_PARAMETER     Bar is invalid (0)
  @retval EFI_DEVICE_ERROR          Data Write is timeout

**/
typedef
EFI_STATUS
(EFIAPI *SPI_HC_DATA_WRITE_8) (
  IN      CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  IN OUT  UINT8                                 *Value
  );

/**

  Read 1 byte from MOSI

  @param[in]  This                  SPI Host Controller
  @param[in][out] Value             Pointer to the byte data read from SPI

  @retval EFI_SUCCESS               Data Read is successful
  @retval EFI_INVALID_PARAMETER     Bar is invalid (0)
  @retval EFI_DEVICE_ERROR          Data Read is timeout

**/
typedef
EFI_STATUS
(EFIAPI *SPI_HC_DATA_READ_8) (
  IN      CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  IN OUT  UINT8                                 *Value
  );

/**

  Reset SPI Host

  @param[in]  This                  SPI Host Controller
  
  @retval EFI_SUCCESS

**/
typedef
EFI_STATUS
(EFIAPI *SPI_HC_RESET) (
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This
  );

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
typedef
EFI_STATUS
(EFIAPI *SPI_HC_SET_CLOCK) (
  IN  CONST AMI_SPI_HC_OPERATION_PROTOCOL   *This,
  IN  UINT32                                *ClockHz
  );

#pragma pack(1)

struct _AMI_SPI_HC_OPERATION_PROTOCOL {
  UINT32                            Version;
  SPI_HC_GET_INFO                   GetInfo;
  SPI_HC_INIT                       GspiInit;
  SPI_HC_STOP                       GspiStop;
  SPI_HC_SET_CS_STATE               SetCsState;
  SPI_HC_DATA_WRITE_8               SpiWrite8;
  SPI_HC_DATA_READ_8                SpiRead8;
  SPI_HC_RESET                      Reset;
  SPI_HC_SET_CLOCK                  SetClock;
};

#pragma pack()

extern EFI_GUID gAmiSpiHcOperationProtocolGuid;

#endif

