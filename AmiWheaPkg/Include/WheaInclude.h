//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
// $
//
// $
//
// $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaInclude.h $
// 
// 2     3/19/13 4:50a Niranjanin
// [TAG]  		EIP109719
// [Category]  	Improvement
// [Description]  	WHEA module causes abnormal message being logged in
// dmesg under RHEL6U3
// [Files]  		WheaInit.c
// WheaInclude.h
// 
// 1     11/30/12 6:23a Niranjanin
// [TAG]  		EIP96691
// [Category]  	Improvement
// [Description]  	Whea Enhancements for label 08
// [Files]  		WheaBoard.sdl,WheaProtocol.cif,WheaProtcol.h,WheaInclude.cif
// ,WheaInclude.h,Whea.h,Whea.cif,WheaCore.sdl,WheaEinj.h,WheaErrorLib.h,W
// heaErst.c,WheaHest.c,WheaHest.h,WheaInit.c,WheaInit.h,WheaOsc.asl
// 
// 1     11/30/12 5:14a Niranjanin
// [TAG]  		EIP96691
// [Category]  	Improvement
// [Description]  	Whea Enhancements for label 08
// [Files]  		WheaBoard.sdl,WheaProtocol.cif,WheaProtcol.h,WheaInclude.cif
// ,WheaInclude.h,Whea.h,Whea.cif,WheaCore.sdl,WheaEinj.h,WheaErrorLib.h,W
// heaErst.c,WheaHest.c,WheaHest.h,WheaInit.c,WheaInit.h,WheaOsc.asl
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaInclude.h
//
// Description:
//   Contains WHEA Include structures
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_WHEA_INCLUDES_H
#define _EFI_WHEA_INCLUDES_H

#include <Include/Protocol/WheaProtocol.h>
//
// Error Type Definition
//
#define PR_CORRECTABLE                1
#define PR_UNCORRECT_NON_FATAL        1 << 1
#define PR_UNCORRECT_FATAL            1 << 2
#define MEM_CORRECTABLE               1 << 3
#define MEM_UNCORRECTABLE_NON_FATAL   1 << 4
#define MEM_UNCORRECTABLE_FATAL       1 << 5
#define PCIE_CORRECTABLE              1 << 6
#define PCIE_UNCORRECTABLE_NON_FATAL  1 << 7
#define PCIE_UNCORRECTABLE_FATAL      1 << 8
#define PLATFORM_CORRECTABLE          1 << 9
#define PLATFORM_UNCORRECT_NON_FATAL  1 << 10
#define PLATFORM_UNCORRECT_FATAL      1 << 11

#define ERR_SEVERITY_FATAL      1 
#define ERR_SEVERITY_CORRECTED  2

#define GEN_HW_ERR_TYPE         0X09 
#define XPF_MCE                 0
#define XPF_CMC                 1

#pragma pack(1)

typedef struct _PCI_EXPRESS_AER_COMMON {
 UINT16   Type;
 UINT16   SourceId;
 UINT16   Reserved;
 UINT8    Flags;
 UINT8    Enabled;
 UINT32   NumRecPrealloc;
 UINT32   MaxSecPerRec;
} PCI_EXPRESS_AER_COMMON;


typedef struct _PCI_EXPRESS_ROOT_PORT_AER {
 UINT32             Bus;
 UINT16             Device;
 UINT16             Function;
 UINT16             DeviceControl;
 UINT16             Res;
 UINT32             UncorrErrMask;
 UINT32             UncorrErrSeverity;
 UINT32             CorrErrMask;
 UINT32             AdvErrCapCon;
 UINT32             RootErrCommand;
} PCI_EXPRESS_ROOT_PORT_AER;

typedef struct _PCI_EXPRESS_DEVICE_AER {
 UINT32             Bus;
 UINT16             Device;
 UINT16             Function;
 UINT16             DeviceControl;
 UINT16             Res;
 UINT32             UncorrErrMask;
 UINT32             UncorrErrSeverity;
 UINT32             CorrErrMask;
 UINT32             AdvErrCapCon;
} PCI_EXPRESS_DEVICE_AER;

typedef struct _PCI_EXPRESS_BRIDGE_AER {
 UINT32             Bus;
 UINT16             Device;
 UINT16             Function;
 UINT16             DeviceControl;
 UINT16             Res;
 UINT32             UncorrErrMask;
 UINT32             UncorrErrSeverity;
 UINT32             CorrErrMask;
 UINT32             AdvErrCapCon;
 UINT32             SecUncorrErrMask;
 UINT32             SecUncorrErrSev;
 UINT32             SecAdvCapCon;
} PCI_EXPRESS_BRIDGE_AER;

//
//HEST TABLE
//

//
//Hardware Error Notification
//
typedef struct _HW_ERR_NOT{
  UINT8     NotifyType;
  UINT8     ErrNotifyLen;
  UINT16    ConfigWriteEn;
  UINT32    PollInterval;
  UINT32    Vector;
  UINT32    SwitchPollingThreVal;
  UINT32    SwitchPollingThreWin;
  UINT32    ErrThreholdVal;
  UINT32    ErrThreholdWin;
} HW_ERR_NOT;


// Error source structures
typedef struct {
    UINT8           BankNum;
    UINT8           IsCleared;
    UINT8           StatusDataFormat;
    UINT8           Reserved2;
    UINT32          ControlMsr;
    UINT64          ControlInit;
    UINT32          StatusMsr;
    UINT32          AddressMsr;
    UINT32          MiscMsr;
} XPF_MC_BANK;

// XPF CMC Error source defintion
typedef struct {
    HW_ERR_NOT   NotifyMethod;
    UINT8           NoOfHwBanks;
    UINT8           Reserved1[3];
} XPF_CMC_SOURCE;

// XPF MCE Error source defintion
typedef struct {
    UINT64          GlobalCapability;
    UINT64          GlobalControl;
    UINT8           NoOfHwBanks;
    UINT8           Reserved1[7];
} XPF_MCE_SOURCE;

//
// IA-32 Architecture Corrected Machine Check
//
typedef struct {
  UINT16      Type;
  UINT16      SourceId;
  UINT16      Reserved;
  UINT8       Flags;
  UINT8       Enabled;
  UINT32      NumRecPreallo;
  UINT32      MaxSection;
}XPF_COMMON;
typedef struct {
  XPF_COMMON     XpfCommon;
  XPF_MCE_SOURCE MceSource;
}EFI_ACPI_WHEA_XPF_MCE_SOURCE;


typedef struct {
  XPF_COMMON      XpfCommon;
  XPF_CMC_SOURCE  CmcSource;
}EFI_ACPI_WHEA_XPF_CMC_SOURCE;

//
//UEFI 2.1 Spec platform memory error
//
typedef struct _PLATFORM_MEM_ERR_SEC{
  UINT64    ValidBits;
  UINT64    ErrSts;
  UINT64    PhyAddr;
  UINT64    PhyAddrMask;
  UINT16    Node;
  UINT16    Card;
  UINT16    Module;
  UINT16    Bank;
  UINT16    Device;
  UINT16    Row;
  UINT16    Column;
  UINT16    BitPosition;
  UINT64    RequestorID;
  UINT64    ResponderID;
  UINT64    TargetID;
  UINT8     MemErrType;
} PLATFORM_MEM_ERR_SEC;


// PCIe error data format & structures
typedef struct {
    UINT16          Resv1:3;
    UINT16          Number:13;
} GEN_ERR_PCI_SLOT;

typedef struct {
    UINT16          VendorId;
    UINT16          DeviceId;
    UINT8           ClassCode[3];
    UINT8           Function;
    UINT8           Device;
    UINT16          Segment;
    UINT8           PrimaryOrDeviceBus;
    UINT8           SecondaryBus;
    GEN_ERR_PCI_SLOT    Slot;
    UINT8           Resv1;
} GEN_ERR_PCIE_DEV_BRIDGE_ID;

typedef struct {
    UINT8           PcieCap[60];
} PCIE_CAPABILITY;

typedef struct {
    UINT8           PcieAer[96];
} PCIE_AER;

typedef struct {
    UINT64          ValidFields;
    UINT32          PortType;
    UINT32          Version;
    UINT32          CommandStatus;
    UINT32          Resv2;
    GEN_ERR_PCIE_DEV_BRIDGE_ID  DevBridge;
    UINT64          SerialNo;
    UINT32          BridgeControlStatus;
    PCIE_CAPABILITY Capability;
    PCIE_AER        AerInfo;
} PCIE_ERROR_DATA;

typedef struct{
  UINT16    VenId;
  UINT16    DevId;
  UINT8     ClassCode[3];
  UINT8     FunNo;
  UINT8     DevNo;
  UINT8     BusNo;
  UINT8     SegNo;
  UINT8     Res[5];
} ID_INFO;


//
//UEFI 2.3.1 Spec platform PCI/PCI-X Component Error Section
//
typedef struct _PCI_PCIX_COM_ERR_SEC{
  UINT64    ValidBits;
  UINT64    ErrSts;
  ID_INFO   IdInfo;
  UINT32    MemNo;
  UINT32    IoNo;
  UINT64    RegisterDataPairs[4];
} PCI_PCIX_COM_ERR_SEC;

typedef struct _PCIX_BUS_ERR_SEC{
  UINT64    ValidBits;
  UINT64    ErrSts;
  UINT16    ErrType;
  UINT16    BusId;
  UINT32    Reserved;
  UINT64    BusAddr;
  UINT64    BusData;
  UINT64    BusCmd;
  UINT64    BusReqId;
  UINT64    BusComId;
  UINT64    TargetId;
} PCIX_BUS_ERR_SEC;

#pragma pack()
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
