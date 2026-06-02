//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NvmeRecovery.h
    Header file contains structure and function declaration used 
    for Nvme PCI enumeration

**/

#ifndef _AMI_NVME_RECOVERY_H_
#define _AMI_NVME_RECOVERY_H_

#include <Token.h>
#include <Ppi/BlockIo.h>
#include <Ppi/Stall.h>
#include <Protocol/BlockIo.h>
#include <IndustryStandard/Pci.h>
#include <Ppi/PciCfg.h>
#include "Library/PcdLib.h"
#include <Library/HobLib.h>
#include <Library/PciLib.h>
#include <Protocol/DevicePath.h>
#include "NvmeRootBridgeElink.h"
#include "NvmeCtrl.h"
#if defined(PeiPciEnumeration_SUPPORT) && (PeiPciEnumeration_SUPPORT == 1)
#include <Ppi/AmiPeiPciEnumeration.h>
#endif

#define NVME_CLASS_CODE       0x01
#define NVME_SUBCLASS_CODE    0x08
#define NVME_INTERFACE_CODE   0x02

#define NVME_PCI_MAX_SUBORDINATE_NUMBER 0x10
#define FIRST_SECONDARY_BUS_NUMBER      1

#define INVALID_VENDOR_ID        0x0FFFF
#define MASK_MEM_DECODE_RANGE    0xFFFFFFFFFFFFFFF0
#define NVME_BAR_MASK            0x0FFFFFFFFFFFC000
#define CMD_ENABLE_MEM           0x06
#define NVME_LDWORD_BAR_MASK     0xFFFFFFFF
#define NVME_HDWORD_BAR_MASK     0xFFFFFFFF00000000
#define NVME_MASK_MEM_BUS_MASTER 0xF9

#define AMI_EXTENSION_SIGNATURE        SIGNATURE_64('N', 'V','M','E','_','R','E','C')
#define END_DEVICE_PATH                END_DEVICE_PATH_TYPE
#define END_INSTANCE_SUBTYPE           END_INSTANCE_DEVICE_PATH_SUBTYPE
#define END_ENTIRE_SUBTYPE             END_ENTIRE_DEVICE_PATH_SUBTYPE

#define NEXT_NODE(pPath) ((EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)(pPath)+NODE_LENGTH(pPath)))
#define NODE_LENGTH(pPath) ((pPath)->Length[0]+((pPath)->Length[1]<<8))
#define SET_NODE_LENGTH(pPath,NodeLength) ((pPath)->Length[0]=(UINT8)(NodeLength),(pPath)->Length[1]=(NodeLength)>>8)
#define isEndNode(pDp) ((pDp)->Type==END_DEVICE_PATH)

#define PCI_MEMBASE         0x0020        // Memory Base Register
#define PCI_MEMLIMIT        0x0022        // Memory Limit Register
#define PCI_BAR1            0x0014        // Base Address Register 1

#define PEI_VIRTUAL_BLOCKIO_INSTALL_PPI_GUID \
             { 0x6512cec3, 0x76e5, 0x4092, {0xb4, 0x42, 0x14, 0xa, 0xb6, 0xad, 0x95, 0xad}}

#pragma pack(1)

typedef struct {
    EFI_PEI_RECOVERY_BLOCK_IO_PPI  RecoveryBlkIo;
    UINT64                         AmiExtSig;
    BOOLEAN                        HaveEnumeratedDevices;
    UINTN                          DeviceCount;
    NVME_RECOVERY_DEVICE_INFO      *DeviceInfo[MAX_NVME_RECOVERY_DEVICE];
} NVME_RECOVERY_BLK_IO_DEV;

typedef struct {
    UINT8            BusNumber;
    UINT8            Device;
    UINT8            Function;
    BOOLEAN          IsMmioDevice;
    UINT64           BaseAddress;
    EFI_DEVICE_PATH  *DevPath;
} NVME_PCI_DEVICE_INFO;

typedef struct {
    UINT8   PrimaryBusNumber;
    UINT8   Device;
    UINT8   Function;
    UINT8   IsMMIO;
    UINT16  MemIOBaseLimit;
} NVME_PCI_PROGRAMMED_BRIDGE_INFO;

typedef struct {
    UINT8   PrimaryBusNumber;
    UINT8   SecBusNumber;
    UINT8   SubBusNumber;
    UINT8   Device;
    UINT8   Function;
    BOOLEAN BridgeAlreadyProgrammed;
} NVME_PCI_BRIDGE_INFO;

typedef struct {
    UINT8   Bus;
    UINT8   Dev;
    UINT8   Func;
} NVME_PCI_ROOT_BRIDGE_LIST;

#pragma pack()

EFI_STATUS
EFIAPI
Nvme_GetBlockDeviceMediaInfo (
    IN  EFI_PEI_SERVICES              **PeiServices,
    IN  EFI_PEI_RECOVERY_BLOCK_IO_PPI *This,
    IN  UINTN                         DeviceIndex,
    OUT EFI_PEI_BLOCK_IO_MEDIA        *MediaInfo
);

EFI_STATUS
EFIAPI
Nvme_ReadBlocks (
    IN  EFI_PEI_SERVICES              **PeiServices,
    IN  EFI_PEI_RECOVERY_BLOCK_IO_PPI *This,
    IN  UINTN                         DeviceIndex,
    IN  EFI_PEI_LBA                   StartLba,
    IN  UINTN                         BufferSize,
    OUT VOID                          *Buffer
);

EFI_STATUS
EFIAPI
Nvme_GetNumberOfBlockDevices(
    IN  EFI_PEI_SERVICES              **PeiServices,
    IN  EFI_PEI_RECOVERY_BLOCK_IO_PPI *This,
    OUT UINTN                         *NumberBlockDevices
);

EFI_STATUS
EFIAPI
NotifyOnNvmeRecoveryCapsuleLoaded (
    IN  EFI_PEI_SERVICES          **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
    IN  VOID                      *InvokePpi
);

EFI_STATUS
EnumerateNvmeDevices(
    IN OUT NVME_RECOVERY_BLK_IO_DEV   *NvmeBlkIoDev
);

EFI_STATUS
InitializeNvmeController (
    NVME_RECOVERY_CONTROLLER_INFO *NvmeControllerInfo,
    NVME_PCI_DEVICE_INFO               *PciDeviceInfo
);

VOID
PrintExecuteNvmeCmdData (
     NVME_COMMAND_WRAPPER    *NvmeCmdWrapper
);

EFI_STATUS
EnumerateBus (
    IN  EFI_DEVICE_PATH *ParentDp,
    IN  UINT8   Bus,
    IN  UINT64  BridgeMemBaseAddress
);

BOOLEAN
CheckIsBridgeProgrammed(
    IN  UINT8   Bus,
    IN  UINT8   Device,
    IN  UINT8   Function
);

VOID
ProgramSubordinateBusForBridgeAbove (
    IN  UINT8   PrimaryBusNo,
    IN  UINT8   SubordinateBusNo
);

EFI_STATUS
CheckforProgrammedBridgeorDevice (
    IN  UINT8  Bus,
    IN  UINT8  Device,
    IN  UINT8  Function,
    IN  UINT8  SecondaryBusNo,
    IN  UINT8  BridgeAlreadyProgrammed,
    IN  UINT64 BridgeDevBaseAddress
);

EFI_STATUS 
EFIAPI 
InstallPeiRecoveryBlkIoPpi ();

VOID
PcdNvmeRootBridgeResources(
    BOOLEAN Flag
);

VOID
FindPciMmioAddress(
    UINT64    *PciMmioStartAddress
);

VOID* 
PeiDPAddNode (
    CONST EFI_PEI_SERVICES **PeiServices,
    EFI_DEVICE_PATH *pDp1, 
    EFI_DEVICE_PATH *pDp2
);

UINTN 
PeiDPLength (
    EFI_DEVICE_PATH *pDp
);

VOID* 
PeiDPCopy (
    CONST EFI_PEI_SERVICES **PeiServices,
    EFI_DEVICE_PATH *pDp
);

VOID* 
PeiMalloc (
    CONST EFI_PEI_SERVICES **PeiServices,
    UINTN Size
);

#endif //_AMI_NVME_RECOVERY_H_
