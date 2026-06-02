//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __RTERRORLOGGINGLIB_H__
#define __RTERRORLOGGINGLIB_H__

#include <AmiSetupVariable.h>
#include <Library/PciLib.h>
#include <Protocol/S3SaveState.h>
#include <Setup.h>

#define PCIE_CAP_ID_NOT_FOUND           0
//
// PCIe AER Capability Offsets
//
#define PCIE_AER_ERRCAPHDR_OFFSET       0x00
#define PCIE_AER_UNCERRSTS_OFFSET       0x04
#define PCIE_AER_UNCERRMSK_OFFSET       0x08
#define PCIE_AER_UNCERRSEV_OFFSET       0x0C
#define PCIE_AER_CORERRSTS_OFFSET       0x10
#define PCIE_AER_CORERRMSK_OFFSET       0x14
#define PCIE_AER_ERRCAP_OFFSET          0x18
#define PCIE_AER_HDRLOG_OFFSET          0x1C
#define PCIE_AER_RPERRCMD_OFFSET        0x2C
#define PCIE_AER_RPERRSTS_OFFSET        0x30
#define PCIE_AER_ERRSRCID_OFFSET        0x34

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    UINT16 VID;
    UINT16 DID;
} PCI_DEVICE_INFO;

UINT8
GetPciCapability (
    IN UINT8     CapToFind,
    IN UINT8     Bus,
    IN UINT8     Dev,
    IN UINT8     Func 
    );

UINT16
GetPcieExCapability(
    IN UINT16    CapToFind,
    IN UINT8     Bus,
    IN UINT8     Dev,
    IN UINT8     Func 
    );

EFI_STATUS
ClearPciErrorsInDevice (
    IN UINT8                        Bus,
    IN UINT8                        Device,
    IN UINT8                        Function,
    IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript );
    
EFI_STATUS
RootPortInitialize (
    IN BOOLEAN                      IsSbRp,
    IN UINT8                        Bus,
    IN UINT8                        Device,
    IN UINT8                        Function,
    IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript,
    IN SETUP_DATA                   *SetupData,
    IN PCH_SETUP                    *PchSetup
    );

#ifdef __cplusplus
}
#endif
#endif
