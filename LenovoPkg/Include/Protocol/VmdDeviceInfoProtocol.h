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
// $ Header:\LenovoPkg\Include\Protocol\VmdDeviceInfoProtocol.h $
//******************************************************************************
// Revision History
//
// 1. 2017/11/06 14:41:37
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  VmdDeviceInfoProtocol.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _VMD_DEVICE_INFO_PROTOCOL_H_
#define _VMD_DEVICE_INFO_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <AmiDxeLib.h>


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#define EFI_VROC_DEVICE_INFO_PROTOCOL_GUID \
{ 0xef104449, 0xa5cd, 0x44ff,{ 0x9a,0x65,0x15,0xd,0xfd,0xa5,0x27,0xee } }

#pragma pack(1)

typedef struct {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
  UINT32    PCIeSlotBusDevFun;        //Bus << 16 | Dev << 8 | Fun
#endif
  UINT16    PCIeSlotVID;        //Pcie Root Port VID
  UINT16    PCIeSlotDID;        //Pcie Root Port DID
//  UINT8     PcieRootBus;      //Pcie Root Port Bus Number
  UINTN     RootPortNumber;     //VROC_DEVICE_INFO_PROTOCOL.RootPortNumber
  UINT16    RootPortOffset;     //VROC_DEVICE_INFO_PROTOCOL.RootPortOffset
//  UINT8     VrocInfoBus;        //VROC_DEVICE_INFO_PROTOCOL.BusNumber
//  UINT8     VrocInfoDev;        //VROC_DEVICE_INFO_PROTOCOL.DeviceNumber
//  UINT8     VrocInfoFun;        //VROC_DEVICE_INFO_PROTOCOL.FunctionNumber
} VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE;   //Pcie Root Port <-> VROC_DEVICE_INFO_PROTOCOL

typedef struct _VROC_DEVICE_INFO_PROTOCOL
{
    UINTN SocketNumber;
    UINTN VmdControllerNumber;
    UINTN RootPortNumber;
    UINT32 SlotNumber;
    UINTN BusNumber;
    UINTN DeviceNumber;
    UINTN FunctionNumber;
    UINT16 VendorId;
    EFI_STRING SerialNumber;
    EFI_STRING ModelNumber;
    UINT64 TotalBlocks;
    UINT32 BlockSize;
    BOOLEAN RaidDeviceMember;
    UINT16 RootPortOffset;
} VROC_DEVICE_INFO_PROTOCOL;

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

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
