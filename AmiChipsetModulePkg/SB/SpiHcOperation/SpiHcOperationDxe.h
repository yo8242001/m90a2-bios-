//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SpiHcOperationDxe.h
    This header file contains South bridge(LPC) related structure and
    constant definitions.

*/
#ifndef _SPI_HC_OPERATION_DXE_H_
#define _SPI_HC_OPERATION_DXE_H_
#include <IndustryStandard/Pci.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PciLib.h>
#include <Protocol/AmiSpiHcOperation.h>
#include "Token.h"

//
// Definitions
//
#define SPI_PRIVATE_DATA_SIGNATURE   SIGNATURE_32('g','s','p','i')

#define SSCR1_SPO       BIT3
#define SSCR1_SPH       BIT4

//
// History:
// 
#define SPI_PRIVATE_DATA_FROM_THIS(a) \
            CR (a, SPI_BUS_INSTANCE, SpiHcOpProtocol, SPI_PRIVATE_DATA_SIGNATURE)

typedef struct _SPI_BUS_INSTANCE SPI_BUS_INSTANCE;


#pragma pack(push, 1)
typedef struct _PCI_SPI_DEVICE_INFO {
    UINTN        Segment;
    UINTN        BusNum;
    UINTN        DeviceNum;
    UINTN        FunctionNum;
} PCI_SPI_DEVICE_INFO;

//
// Declare a local instance structure for this driver
//
struct _SPI_BUS_INSTANCE {
    UINT32                          Signature;
    UINT32                          Version;
    EFI_HANDLE                      Handle;
    AMI_SPI_LOCATION_INFO           Location;
    UINT32                          Sscr0;
    UINT32                          Sscr1;
    AMI_SPI_HC_OPERATION_PROTOCOL   SpiHcOpProtocol;
};
#pragma pack()

EFI_STATUS
SpiHcOperationProtocolInit (
    IN AMI_SPI_HC_OPERATION_PROTOCOL     *SpiHcOperation
    );

#endif

