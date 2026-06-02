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
#ifndef _LEM_SATAPORT_OVERRIDE_PROTOCOL_H_
#define _LEM_SATAPORT_OVERRIDE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include "UefiHii.h"
#include "LEMCommonDef.h"


// {8D432C0F-A1EE-492f-8505-303B4489E9DD}
//DEFINE_GUID(<<name>>, 
//0x8d432c0f, 0xa1ee, 0x492f, 0x85, 0x5, 0x30, 0x3b, 0x44, 0x89, 0xe9, 0xdd);
#define EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID \
  {0x8d432c0f, 0xa1ee, 0x492f, 0x85, 0x5, 0x30, 0x3b, 0x44, 0x89, 0xe9, 0xdd}

#define EFI_SATAPORT_OVERRIDE_DUMMY_PROTOCOL_GUID \
  {0x26c6efdd, 0x08de, 0x4de7, 0xb2, 0xdd, 0x4a, 0xf9, 0xc, 0x87, 0x1, 0x7f}

// {A736BF35-0261-4fde-8275-DAF2DB7916E2}
//DEFINE_GUID(<<name>>, 
//0xa736bf35, 0x261, 0x4fde, 0x82, 0x75, 0xda, 0xf2, 0xdb, 0x79, 0x16, 0xe2);
#define EFI_LEM_SATAPORT_OVERRIDE2_PROTOCOL_GUID \
  {0xa736bf35, 0x261, 0x4fde, 0x82, 0x75, 0xda, 0xf2, 0xdb, 0x79, 0x16, 0xe2}

#pragma pack(1)
//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
typedef struct _LEM_SATA_PORT_MAPPING_STRUCTURE{
    UINT8   PrintedPortNum;
    UINT8   IDEActualPortNum;
    UINT8   AHCIActualPortNum;
    UINT16  IDEControllerVID;
    UINT16  IDEControllerDID;
    UINT16  AHCIControllerVID;
    UINT16  AHCIControllerDID;
    UINT16  RAIDControllerVID;
    UINT16  RAIDControllerDID;    
}LEM_SATA_PORT_MAPPING_STRUCTURE;

typedef struct _LEM_PCIE_SLOT_PRINTED_TABLE{
    UINT8       Slot;             //Pcie Slot Index
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    UINT32      BusDevFun;        //Bus << 16 | Dev << 8 | Fun
#endif
    UINT16      VID;              //Pcie Slot VID
    UINT16      DID;              //Pcie Slot DID
    STRING_REF  StrName;          //STRING_TOKEN    //0xffff as default value
    BOOLEAN     M2Slot;           //If it is a M.2 Slot
}LEM_PCIE_SLOT_PRINTED_TABLE;

typedef struct _LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE{
  UINT16  RAIDControllerVID;
  UINT16  RAIDControllerDID;
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
  UINT32  PCIeSlotBusDevFun;        //Bus << 16 | Dev << 8 | Fun
#endif
  UINT16  PCIeSlotVID;
  UINT16  PCIeSlotDID;
  UINT16  HBAPortNumber;
  UINT32  NamespaceId;
}LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE;

typedef EFI_STATUS (EFIAPI * READSATAPORTNUMBERS) (
    OUT  UINT8  *PortNums
);

typedef EFI_STATUS (EFIAPI * READMAXSATAPORTNUMBER) (
    OUT  UINT8  *MaxPortNum
);

typedef EFI_STATUS (EFIAPI * READPORTNUMBER) (
	IN    LEM_SATA_MODE  Mode,		
    IN    UINT8  Index,
    OUT   UINT8  *ActualPortNum,
    OUT  UINT8  *PrintedPortNum
);

typedef EFI_STATUS (EFIAPI * READPRINTEDPORTNUMBER) (
//LEM_D20150721_IH_ImproveRaidModeBehavior >>>
	IN   LEM_SATA_MODE  Mode,
	IN   UINT32 DIDVID,	
//LEM_D20150721_IH_ImproveRaidModeBehavior <<<	
	IN   UINT8  ActualPortNum,
    OUT  UINT8  *PrintedPortNum
);

typedef EFI_STATUS (EFIAPI * READACTUALPORTNUMBER)(
   IN    LEM_SATA_MODE  Mode,		
   IN   UINT8  PrintedPortNum,
   OUT  UINT8  *ActualPortNum
);

typedef EFI_STATUS (EFIAPI * READSATACONTROLLERDIDVID) (
	IN    LEM_SATA_MODE  Mode,
    IN    UINT8    Index,
    OUT   UINT16  * VID,
    OUT   UINT16  * DID
);

typedef  struct _LEM_SATA_PORT_OVERRIDE_PROTOCOL {
    READSATAPORTNUMBERS     ReadSataPortNums;           //numbers of LEM_SATA_PORT_MAPPING_STRUCTURE
    READMAXSATAPORTNUMBER   ReadMaxSataPortNum;         //max LEM_SATA_PORT_MAPPING_STRUCTURE.PrintedPortNum + 1
    READPORTNUMBER          ReadSataPortNumByIndex;
    READPRINTEDPORTNUMBER   ReadPrintedPortNum;
    READACTUALPORTNUMBER    ReadActualPortNum;
    READSATACONTROLLERDIDVID  ReadSataContollerDIDVID;
}LEM_SATA_PORT_OVERRIDE_PROTOCOL;

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

typedef struct _LSPO_PCIE_SLOT_NVME LSPO_PCIE_SLOT_NVME;
typedef struct _LSPO_RST_NVME LSPO_RST_NVME;
typedef struct _LSPO_VMD_NVME LSPO_VMD_NVME;
typedef struct _LEM_SATA_PORT_OVERRIDE2_PROTOCOL LEM_SATA_PORT_OVERRIDE2_PROTOCOL;

typedef struct _LSPO_PCIE_SLOT_PCI_INFO{
    DLINK       Link;    //the first element
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    UINT32      BusDevFun;          //Bus << 16 | Dev << 8 | Fun
#endif
    UINT16      VID;                //Pcie Slot VID
    UINT16      DID;                //Pcie Slot DID
    UINT8       SecondaryBus;       //set to invalid 0xFF as default
    UINT8       SubordinateBus;     //set to invalid 0xFF as default
}LSPO_PCIE_SLOT_PCI_INFO;

typedef struct _LSPO_IAD_HEADER{
    DLINK       Link;    //the first element
    UINT8       LiadType;
}LSPO_IAD_HEADER;

typedef struct _LSPO_PCIE_SLOT{
    DLINK       Link;    //the first element
    UINT8       LiadType;   //LEM_PCIESlot
//    UINT8   Dynamic;    //1 - Dynamic; 0 -  Fix
    
    UINT8       Slot;   //Pcie Slot Index
    STRING_REF  StrName;    //STRING_TOKEN    //0xffff as default value
    DLIST       PcieSlotPciInfoList;    //LSPO_PCIE_SLOT_PCI_INFO
    DLIST       DeviceList; //LSPO_PCIE_SLOT_NVME
}LSPO_PCIE_SLOT;

//for LSPO_PCIE_SLOT_NVME and later ...
typedef struct _LSPO_PCIE_DEVICE_HEADER{
    DLINK       Link;    //the first element
    UINT8       LiadType;
    UINT8       PsdIndex;  //current pcie slot device index; start from 0; for COLLECT_BOOT_INFO_PROTOCOL.AddBootInfo
}LSPO_PCIE_DEVICE_HEADER;

typedef struct _LSPO_PCIE_SLOT_NVME{
    DLINK       Link;    //the first element
    UINT8       LiadType;     //LEM_PcieNvme
    UINT8       PsdIndex;  //current pcie slot device index; start from 0; for COLLECT_BOOT_INFO_PROTOCOL.AddBootInfo
    
    UINT8       PsnIndex;  //current Pcie slot Nvme Index; start from 0
    UINT8       NvmeIndex;  //Nvme index for all Nvme devices, start from 0; will be reorder at BdsAllDriversConnected 
    STRING_REF  StrName;        //device Name
    void        *EfiNvmExpressPassThruProtocol; //EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL*
    EFI_HANDLE  NvmePassthruHandle;
    UINT32      NamespaceId;
    EFI_HII_HANDLE BlockIoHandle;
    UINT32      BusDevFun;      //Bus << 16 | Dev << 8 | Fun
    LSPO_PCIE_SLOT  *LspoPcieSlot;
    LSPO_RST_NVME   *LspoRstNvme;
    LSPO_VMD_NVME   *LspoVmdNvme;
    UINT8       AddBootInfo;   //COLLECT_BOOT_INFO_PROTOCOL.AddBootInfo
//LenovoPkg\Include\Protocol\LEMDiskRelatedProtocol.h
    void        *LdrPcieSlotNvme;  //LDR_PCIE_SLOT_NVME
};

typedef struct _LSPO_RST_NVME{
    DLINK       Link;    //the first element
    UINT8       LiadType; //LEM_RstNvme
    
    void        *EfiNvmExpressPassThruProtocol; //EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL*
    EFI_HANDLE  NvmePassthruHandle;
    UINT32      NamespaceId;
    EFI_HII_HANDLE BlockIoHandle;
    UINT32      BusDevFun;      //Bus << 16 | Dev << 8 | Fun
    UINT16      RAIDControllerVID;
    UINT16      RAIDControllerDID;
    UINT16      HBAPortNumber;
    LSPO_PCIE_SLOT_NVME *PcieSlotNvme;  //for optane nvme map pcie slot nvme use
};

typedef struct _LSPO_VMD_NVME{
    DLINK       Link;    //the first element
    UINT8       LiadType; //LEM_VmdNvme
    
    void        *EfiNvmExpressPassThruProtocol; //EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL*
    EFI_HANDLE  VrocDeviceInfoHandle;
    UINT32      NamespaceId;
    EFI_HII_HANDLE BlockIoHandle;
    UINT32      BusDevFun;      //Bus << 16 | Dev << 8 | Fun
    UINTN       RootPortNumber;
    UINT16      RootPortOffset;
    UINT16      HBAPortNumber;
    void        *VrocDeviceInfoProtocol;   //VROC_DEVICE_INFO_PROTOCOL
    LSPO_PCIE_SLOT_NVME *PcieSlotNvme;  //for optane nvme map pcie slot nvme use
};

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_PRINTED_BUFFER)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN OUT UINT8 **PcieSlotBuff,    //it's caller's duty to free MEM
    IN OUT UINT8 *PcieSlotSize
);

//MaxPcieSlotNum start from 1
typedef EFI_STATUS (EFIAPI *LSPO_READ_MAX_PCIE_SLOT_PRINTED_NUM)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    OUT  UINT8  *MaxPcieSlotNum
);

//PLEASE DO NOT FREE PcieSlotPciInfoList pool
typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_PCI_INFO)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT  DLIST   **PcieSlotPciInfoList
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_STRING_REF)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT  STRING_REF   *StringRef
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_BY_VID_DID)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    IN  UINT32   BusDevFun,      //Bus << 16 | Dev << 8 | Fun
#endif
    IN  UINT16   VID,
    IN  UINT16   DID,
    IN OUT  UINT8  *Slot
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_NUM_BY_DEVICE_BUS)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Bus,
    IN OUT   UINT8  *Slot
);

typedef EFI_STATUS (EFIAPI *LSPO_ADD_PCIE_NVME_DEVICE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Bus,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN  OUT LSPO_PCIE_SLOT_NVME **PcieSlotNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_ADD_RST_NVME_DEVICE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_RST_NVME **RstNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_MAP_RST_NVME_TO_PCIE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **PcieSlotNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_ADD_VMD_NVME_DEVICE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME  **VmdNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_VMD_NVME_DEVICE_BY_HANDLE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME **VmdNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_MAP_VMD_NVME_TO_PCIE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **PcieSlotNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_NVME_DEVICE_BY_HANDLE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN  OUT LSPO_PCIE_SLOT_NVME **PcieSlotNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_NVME_DEVICE_BY_PASSTHRU)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  void  *Passthru,
    IN  UINT32  NamespaceId,
    IN  OUT LSPO_PCIE_SLOT_NVME **PcieSlotNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_RST_NVME_DEVICE_BY_HANDLE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_RST_NVME **RstNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_SLOT_AND_NVME_INDEX_BY_HANDLE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT  UINT8  *Slot,
    IN OUT  UINT8  *PsnIndex
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_NVME_NAMESPACEIDS_BY_HANDLE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN OUT UINT8  *NvmeNum,
    IN OUT UINT32  **NamespaceIds   //it's caller's duty to free MEM
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_MAX_PCIE_NVME_NUMBER)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT UINT8 *MaxPcieNvmeNum
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_MAX_PCIE_DEVICE_NUMBER)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT UINT8 *MaxPcieDeviceNum
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_NVME)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsnIndex,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieNvme
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_DEVICE)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsdIndex,
    IN OUT void **PcieDevice
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_PCIE_NVME_STRING_REF)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsnIndex,
    IN OUT  STRING_REF   *StringRef
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_MAX_NVME_NUM)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN OUT  UINT8  *MaxNvmeNum
);

typedef EFI_STATUS (EFIAPI *LSPO_READ_NVME)(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  NvmeIndex,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieNvme
);

typedef  struct _LEM_SATA_PORT_OVERRIDE2_PROTOCOL {
    LSPO_READ_PCIE_SLOT_PRINTED_BUFFER              ReadPcieSlotPrintedBuffer;
    LSPO_READ_MAX_PCIE_SLOT_PRINTED_NUM             ReadMaxPcieSlotPrintedNum;  //Max LEM_PCIE_SLOT_PRINTED_TABLE.Slot
    LSPO_READ_PCIE_SLOT_PCI_INFO                    ReadPcieSlotPciInfo;
    LSPO_READ_PCIE_SLOT_STRING_REF                  ReadPcieSlotStringRef;
    LSPO_READ_PCIE_SLOT_NUM_BY_DEVICE_BUS           ReadPcieSlotNumByDeviceBus;
    LSPO_READ_PCIE_SLOT_BY_VID_DID                  ReadPcieSlotNumByVidDid;
    LSPO_ADD_PCIE_NVME_DEVICE                       AddPcieNvmeDevice;
    LSPO_ADD_RST_NVME_DEVICE                        AddRstNvmeDevice;
    LSPO_READ_RST_NVME_DEVICE_BY_HANDLE             ReadRstNvmeDeviceByHandle;
    LSPO_MAP_RST_NVME_TO_PCIE                       MapRstNvmeToPcie;
    LSPO_ADD_VMD_NVME_DEVICE                        AddVmdNvmeDevice;
    LSPO_READ_VMD_NVME_DEVICE_BY_HANDLE             ReadVmdNvmeDeviceByHandle;
    LSPO_MAP_VMD_NVME_TO_PCIE                       MapVmdNvmeToPcie;
    LSPO_READ_PCIE_NVME_DEVICE_BY_HANDLE            ReadPcieNvmeDeviceByHandle;
    LSPO_READ_PCIE_NVME_DEVICE_BY_PASSTHRU          ReadPcieNvmeDeviceByPassthru;
    LSPO_READ_PCIE_SLOT_AND_NVME_INDEX_BY_HANDLE    ReadPcieNvmeIndexByHandle;
    LSPO_READ_PCIE_NVME_NAMESPACEIDS_BY_HANDLE      ReadPcieNvmeNamespaceIdsByHandle;
    LSPO_READ_MAX_PCIE_NVME_NUMBER                  ReadMaxPcieNvmeNum;
    LSPO_READ_MAX_PCIE_DEVICE_NUMBER                ReadMaxPcieDeviceNum;
    LSPO_READ_PCIE_NVME                             ReadPcieNvme;
    LSPO_READ_PCIE_DEVICE                           ReadPcieDevice;
    LSPO_READ_PCIE_NVME_STRING_REF                  ReadPcieNvmeStringRef;
    LSPO_READ_MAX_NVME_NUM                          ReadMaxNvmeNum;
    LSPO_READ_NVME                                  ReadNvme;
    EFI_HII_HANDLE                                  HiiHandle;
    DLIST                                           LspoList;
    BOOLEAN                                         BdsAllDriversConnected;
};

#pragma pack()
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

extern  EFI_GUID gEfiLEMSataPortOverrideProtocolGuid;
extern  EFI_GUID gEfiLEMSataPortOverride2ProtocolGuid;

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
