//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Include\Protocol\LEMSataPortOverideProtocol.h   2013/4/17 14:41:09  DerekLun $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\LEMSataPortOverideProtocol.h $
//
// 2. 2013/12/20 10:52:02  DerekLun $
//   Support SATA Multiple Configuration Mode.
//
// 1. 2013/4/17 14:41:37    DerekLun
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMSataPortOverideProtocol.h
//
// Description:    
//        The header file fo LEM sata port override protocol..
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_DISK_RELATED_PROTOCOL_H_
#define _LEM_DISK_RELATED_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif


//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include "LEMHddSecurity.h"
#include "LEMCommonDef.h"
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
#include <HddSecurityCommon.h>
#include <Protocol\DiskInfo.h>
//#include <protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#if defined NVMe_SUPPORT && NVMe_SUPPORT
#include <Protocol\AmiNvmeController.h>
#include "AmiModulePkg\Nvme\NvmeController.h"
#endif

#if defined (MDE_PKG_VERSION) && (MDE_PKG_VERSION >= 10) \
      && (defined NVME_DRIVER_VERSION && NVME_DRIVER_VERSION >= 10)
    #define USE_MDE_PKG_NVME_PASSTHRU_CHANGES 1
    #include "MdePkg/Include/Protocol/NvmExpressPassthru.h"
#elif (defined NVME_DRIVER_VERSION && NVME_DRIVER_VERSION >= 9)
    #include "Protocol/AmiNvmExpressPassThru.h"
#else
#include "AmiModulePkg/Include/Protocol/NvmExpressPassThru.h"
#endif

#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
#include "AmiModulePkg\Include\NvmeRstPwdIncludes.h"
#endif

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

#define EFI_LEM_DISK_RELATED_PROTOCOL_GUID \
  {0xb01523c9, 0xec8b, 0x43dc, 0x97, 0xed, 0x43, 0xbb, 0xe, 0x91, 0x8e, 0xfc}

// {A370E852-A6C5-4da9-A8A3-68FB9E92FC4E}
//DEFINE_GUID(<<name>>, 
//0xa370e852, 0xa6c5, 0x4da9, 0xa8, 0xa3, 0x68, 0xfb, 0x9e, 0x92, 0xfc, 0x4e);
#define EFI_LEM_DISK_RELATED2_PROTOCOL_GUID \
  {0xa370e852, 0xa6c5, 0x4da9, 0xa8, 0xa3, 0x68, 0xfb, 0x9e, 0x92, 0xfc, 0x4e}

#define LEM_END_OF_HDD_PASSWORD_UNLOCK_EVENT_GUID \
  {0x9843A091, 0x4C2A, 0x4C4B, 0x91, 0xC3, 0xB7, 0x2A, 0x7D, 0x11, 0xB1, 0x5E}

#define IDE_SUB_CLASS_CODE                  0x0A
#define SCC_IDE_CONTROLLER                  0x01
#define SCC_AHCI_CONTROLLER                 0x06
#define SCC_RAID_CONTROLLER                 0x04

#pragma pack(1)

typedef struct  _DISK_HANDLE  DISK_HANDLE;

typedef struct _DISK_HANDLE{
    EFI_HANDLE   *  pHandle;
    DISK_HANDLE  *  pNext;
};

typedef struct _AMI_HDD_SECURITY_PROTOCOL LEM_HDD_SECURITY_PROTOCOL;          //SECURITY_PROTOCOL
typedef struct _AMI_HDD_SECURITY_PROTOCOL LEM_HDD_IDE_SECURITY_PROTOCOL;      //IDE_SECURITY_PROTOCOL

typedef struct _LEM_DISKINFO_PROTOCOL{
    EFI_DISK_INFO_PROTOCOL * DiskInfoProtocol;
}LEM_DISKINFO_PROTOCOL;

typedef struct _LEM_DISK_DEVICE_INTERFACE{
    void * DiskDeviceInterface;
}LEM_DISK_DEVICE_INTERFACE;

typedef struct _LEM_SECURITY_PROTOCOL{
    LEM_HDD_SECURITY_PROTOCOL * SecurityProtocol;
}LEM_SECURITY_PROTOCOL;


typedef EFI_STATUS (EFIAPI * GETLEMSECURITYPROTOCOL) (
    IN       UINT8  PrintedPortNum,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  ** SecurityProtocol
);

typedef EFI_STATUS (EFIAPI * GETLEMHDDSECURITYCONFIG)(
   IN       UINT8  PrintedPortNum,
   IN  OUT  LEM_HDD_SECURITY_CONFIG  * SecurityConfig,
   IN       BOOLEAN  Refresh
);

//typedef struct _LEM_SECURITY_PROTOCOL{
//    LEM_HDD_SECURITY_PROTOCOL * SecurityProtocol;
//}LEM_SECURITY_PROTOCOL;

typedef EFI_STATUS (EFIAPI * GETDISKINFOBYPORTNUMBER) (
    IN  UINT8  PortNum,
    IN  OUT  EFI_DISK_INFO_PROTOCOL ** DiskInfo
);

typedef EFI_STATUS (EFIAPI * GETDISKIDENTIFYDATA) (
    IN  UINT8  PortNum,
    IN  OUT  IDENTIFY_DATA * IdentifyData
);

typedef EFI_STATUS (EFIAPI * GETSATADEVICEHANDLEBYPORT)(
   IN       UINT8  PrintedPortNum,
   IN  OUT  EFI_HANDLE  * Handle
);

typedef EFI_STATUS (EFIAPI * GETCONTROLLERCONFIGURATIONMODE)(
   IN       UINT8  PrintedPortNum,
   IN  OUT  LEM_SATA_MODE  * Mode
);

typedef EFI_STATUS (EFIAPI * CHECKSATADEVICEPRESENT)(
   IN       UINT8  PrintedPortNum,
   IN  OUT  BOOLEAN  * Present
);

typedef EFI_STATUS (EFIAPI * GETCONTROLLERNUMBERS)(
   IN  OUT  UINT8  * Number
);

typedef struct _LEM_DISK_RELATED_PROTOCOL{
    GETDISKINFOBYPORTNUMBER  GetLemDiskInfoByPortNumber;
    GETLEMSECURITYPROTOCOL   GetLemSecurityProtocolInterface;
    GETLEMHDDSECURITYCONFIG  GetLemHddSecurityConfig;
    GETDISKIDENTIFYDATA      GetLemDiskIdentifyData;
    GETSATADEVICEHANDLEBYPORT   GetSataDevHandleByPort;
    GETCONTROLLERCONFIGURATIONMODE  GetControllerConfigurationMode;
    CHECKSATADEVICEPRESENT  LemCheckSataDevicePresent;
    GETCONTROLLERNUMBERS    LemGetSataControllerNumbers;
}LEM_DISK_RELATED_PROTOCOL;

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
typedef UINT8 LDR_NVME_STATUS;
#define LDR_NVME_POST_PASSWORD_CHECKED 0x01 //BIT00

typedef struct _LDR_PCIE_SLOT_NVME{
//#define NVME_CONTROLLER_SIG       SIGNATURE_32('N','V','M','C')
//#define RST_PWD_SIGNATURE  SIGNATURE_32 ('$','R','S','T')
    UINT32                    Signature;
//    EFI_HANDLE EfiHandle;
//    EFI_DISK_INFO_PROTOCOL *DiskInfo;
    EFI_HANDLE AmiHddSecurityEndHandle;
    VOID                      *EfiNvmExpressPassThru;
    LEM_HDD_SECURITY_PROTOCOL *SecurityProtocol;
    IDENTIFY_CONTROLLER_DATA *IdentifyData;
    LDR_NVME_STATUS LdrNvmeStatus;
//NVME_SECURITY_RECEIVE_BUFFER
//NVME_RST_SECURITY_RECEIVE_BUFFER
    VOID                        *SecReceiveBuffer;     //for NVMe erase
}LDR_PCIE_SLOT_NVME;

typedef EFI_STATUS (EFIAPI *LDR_GET_NVME_PASSTHRU_BY_HDDSECEND_HANDLE2)(
    IN     EFI_HANDLE  HddSecurityEndHandle,
    IN OUT EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL **NvmePassThru,
    IN OUT UINT8  *NvmeNum,
    IN OUT UINT32  **NamespaceIds   //it's caller's duty to free MEM
);

typedef EFI_STATUS (EFIAPI *LDR_GET_PCIE_NVME_SECURITY_PROTOCOL2)(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
);

typedef EFI_STATUS (EFIAPI *LDR_GET_PCIE_NVME_IDENTIFY_DATA2)(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  IDENTIFY_CONTROLLER_DATA **IdentifyData
);

typedef EFI_STATUS (EFIAPI *LDR_GET_PCIE_NVME_DEVICE_HANDLE2)(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  EFI_HANDLE  *Handle
);

typedef EFI_STATUS (EFIAPI *LDR_GET_PCIE_NVME_STATUS2)(
    IN   EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *NvmePassThru,
    IN   UINT32  NamespaceId,
    IN  OUT  LDR_NVME_STATUS  **LdrNvmeStatus
);

typedef EFI_STATUS (EFIAPI *LDR_GET_PCIE_NVME_SEC_RECEIVE_BUFFER2)(
    IN   UINT8  Slot,
    IN   UINT8  PcieNvmeIndex,
    IN  OUT  UINT32  *Signature,
    IN  OUT  VOID  **SecReceiveBuffer
);

typedef EFI_STATUS (EFIAPI *LDR_GET_NVME_SECURITY_PROTOCOL2)(
    IN   UINT8  NvmeIndex,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  **SecurityProtocol
);

typedef EFI_STATUS (EFIAPI *LDR_GET_NVME_IDENTIFY_DATA2)(
    IN   UINT8  NvmeIndex,
    IN  OUT  IDENTIFY_CONTROLLER_DATA **IdentifyData
);

typedef EFI_STATUS (EFIAPI *LDR_GET_NVME_DEVICE_HANDLE2)(
    IN   UINT8  NvmeIndex,
    IN  OUT  EFI_HANDLE  *Handle
);

typedef EFI_STATUS (EFIAPI *LDR_GET_NVME_SEC_RECEIVE_BUFFER2)(
    IN   UINT8  NvmeIndex,
    IN  OUT  UINT32  *Signature,
    IN  OUT  VOID **SecReceiveBuffer
);

typedef struct _LEM_DISK_RELATED2_PROTOCOL{
    LDR_GET_NVME_PASSTHRU_BY_HDDSECEND_HANDLE2  GetNvmePassThruByHddSecEndHandle;
    LDR_GET_PCIE_NVME_SECURITY_PROTOCOL2        GetPcieNvmeSecurityProtocol;
    LDR_GET_PCIE_NVME_IDENTIFY_DATA2            GetPcieNvmeIdentifyData;
    LDR_GET_PCIE_NVME_DEVICE_HANDLE2            GetPcieNvmeDevHandle;
    LDR_GET_PCIE_NVME_STATUS2                   GetPcieNvmeStatus;
    LDR_GET_PCIE_NVME_SEC_RECEIVE_BUFFER2       GetPcieNvmeSecReceiveBuffer;
    LDR_GET_NVME_SECURITY_PROTOCOL2             GetNvmeSecurityProtocol;
    LDR_GET_NVME_IDENTIFY_DATA2                 GetNvmeIdentifyData;
    LDR_GET_NVME_DEVICE_HANDLE2                 GetNvmeDevHandle;
    LDR_GET_NVME_SEC_RECEIVE_BUFFER2            GetNvmeSecReceiveBuffer;
}LEM_DISK_RELATED2_PROTOCOL;

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

VOID LEMUpdateHDDConfig(
    IN       LEM_HDD_SECURITY_PROTOCOL * LemSecurityProtocol,
    IN  OUT  LEM_HDD_SECURITY_CONFIG_ALL *  LemHddSecurityConfig,
    IN       UINT8  PortIndex
);

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gEfiLEMDiskRelatedProtocolGuid;
extern EFI_GUID gEfiLEMDiskRelated2ProtocolGuid;
extern EFI_GUID gEndOfHddPasswordUnlockEventGuid;
extern EFI_GUID gDiskInfoProtocolGuid;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
