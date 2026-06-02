//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file RtErrorLogging.h
    RtErrorLogging Header File.
**/
//
// PCI Error Status Bits
//
#define PCI_STS_MSTR_DATA_PERR      BIT8
#define PCI_STS_SIG_TRGT_ABRT       BIT11
#define PCI_STS_SIG_SERR            BIT14
#define PCI_STS_DET_PERR            BIT15

#define STS_CAPLST                  BIT4          // Supports PCI Capabilities List
#define PCI_BRIDGE_CLASS_CODE       0x0604
//
// PCIe Device Status Bits
//
#define PCIE_DEVSTS_CORRERR         0x01 // BIT0
#define PCIE_DEVSTS_NERR            0x02 // BIT1
#define PCIE_DEVSTS_FERR            0x04 // BIT2
#define PCIE_DEVSTS_UNSUPERR        0x08 // BIT3

#define MAX_PCI_DEVICE              32
#define MAX_PCI_FUNCTION            8

typedef EFI_STATUS (MEM_ERROR_HANDLER_FUNCTION) (
    IN UINT8    Socket,
    IN UINT8    Channel,
    IN UINT8    Dimm,
    IN UINT8    Type
);

typedef EFI_STATUS (ERROR_INIT_FUNCTION) (
    IN BOOLEAN PreInit
);

typedef struct {
  //
  // Header-like information...
  //
  UINT8                                   ErrorType; // first one
  UINT8                                   ErrorSeverity;  // second type
  UINT8                                   Source;
  UINT8                                   Type;


  //
  // Essential information...
  //
  UINT8                                   Socket;
  UINT8                                   Channel;
  UINT8                                   Dimm;
  UINT32                                  Syndrome;
  UINT32                                  EccLocator;
  UINT8                                   RasConfig;  // 0 - Spare, 1 - Mirror
  BOOLEAN                                 Valid;
  UINT8                                   Rank;
  UINT8                                   Count;
  UINT16                                  MachineCheckCode; // Will go as extended data...

  //
  // Extended information...
  //
  UINT8                                   Parent;
//  EXTENDED_ERROR_DATA_RECORD_HEADER       Header;
  UINT8                                   ExtendedDataPointer;
  UINT8                                   ExtendedData[1];
} MEMORY_ERROR_RECORD;

typedef struct {
  //
  // Header-like information...
  //
  UINT8                                   ErrorType; // first one
  UINT8                                   ErrorSeverity; // second type

  //
  // Essential information...
  //
  UINT8                                    BusNum;
  UINT8                                    DevNum;
  UINT8                                    FuncNum;
  BOOLEAN                                  IsBridge;
  UINT8                                    PcieCapOffset;
  UINT16                                   AerOffset;
  UINT16                                   SecondaryStatus;
  UINT16                                   PcieDeviceStatus;
  UINT32                                   UncorrErrStatus;
  UINT32                                   CorrErrStatus;
  UINT32                                   RootErrStatus;
}PCI_ERROR_RECORD;

typedef EFI_STATUS (PCI_ERROR_HANDLER_FUNCTION) (
    IN UINT8    Bus,
    IN UINT8    Device,
    IN UINT8    Function,
    IN BOOLEAN  IsBridge,
    IN UINT16   SecondaryStatus,
    IN UINT8    PcieOffset,
    IN UINT16   PcieDeviceStatus,
    IN UINT16   AerOffset,
    IN UINT32   UncorrErrStatus,
    IN UINT32   CorrErrStatus,
    IN UINT32   RootErrStatus
);

//
// catagorized error Types for logging and viewing.
//
#define INVALID_ERROR_TYPE        0x00
#define FATAL_ERROR_TYPE          0x01
#define COR_ERROR_TYPE            0x02 // match with WHEA type PLATFORM_MEM_ERROR_TYPE_SINGLE_BIT_ECC
#define UNCOR_ERROR_TYPE          0x03 // match with WHEA type PLATFORM_MEM_ERROR_TYPE_MULTI_BIT_ECC
#define NONFATAL_ERROR_TYPE       0x04
#define DPERROR_TYPE              0x06
#define REC_MASTER_ABORT_TYPE     0x07
#define REC_TARGET_ABORT_TYPE     0x08
#define REC_SERROR_TYPE           0x09
#define REDUNDANCY_ERROR_TYPE     0x0A
