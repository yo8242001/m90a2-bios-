//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
// $Header:\LenovoPkg\Include\Protocol\LEMBootOptionDispatchProtocol.h   2015/11/17 16:53:15 $
//******************************************************************************
// Revision History
// 1. 2015/11/17 16:53:15
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMBootOptionDispatchProtocol.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_BOOT_OPTION_DISPATCH_PROTOCOL_H_
#define _LEM_BOOT_OPTION_DISPATCH_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Protocol\DevicePath.h>
#include <CollectBootInfo.h>
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)

#define LEM_BOOT_OPTION_DISPATCH_PROTOCOL_GUID \
        { 0xb658a590, 0xdc6, 0x4886, 0x97, 0xa3, 0x5a, 0x1b, 0x7a, 0x7e, 0x5f, 0xf2 }

typedef struct _LEM_BOOT_OPTION_DISPATCH_PROTOCOL  LEM_BOOT_OPTION_DISPATCH_PROTOCOL;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLEMBootOptionDispatchProtocolGuid;

#define IRST_SIGNATURE      0x49525354  //IRST
typedef struct _LEM_BOOT_OPTION_IRST_DLINK{
    DLINK                           Link;
    SATA_DEVICE_PATH                SataDevicePath;
    UINT32                          DidVid;             //0xFFFFFFFF    default,Invalid
    EFI_HANDLE                      ControllerHandle;
    EFI_HANDLE                      PhysicalHandle;
    UINT16                          HBAPortNumber;      //0xFFFF    default,Invalid
    CHAR16                          *ModelNumber;       //Description
    VOID                            *IdentifyData;      //IDENTIFY_DATA //IDENTIFY_CONTROLLER_DATA
    UINT16                          BootOptionNumber;
    UINT16                          Type;
    UINT16                          Index;
    LEM_BOOT_OPTION_ATTRIBUTE       Attribute;
    VOID                            *PCIeSlotPrintedTbl;    //LEM_PCIE_SLOT_PRINTED_TABLE     PCIeSlotPrintedTbl;
//    UINT8                           ActualPortNum;      //0xFF    default,Invalid
    BOOLEAN                         Recorded;
}LEM_BOOT_OPTION_IRST_DLINK;

typedef EFI_STATUS (EFIAPI * BOOT_OPTION_DISPATCH)(
    IN LEM_BOOT_OPTION_DISPATCH_PROTOCOL *This,
    IN /*BOOT_OPTION*/VOID *BootOption,
    IN OUT UINT16 *Type,
    IN OUT UINT16 *Index,
    IN OUT LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr
);

typedef EFI_STATUS (EFIAPI * OVERRIDE_REMAP_TABLE)(
    IN LEM_BOOT_OPTION_DISPATCH_PROTOCOL              *This
);

typedef struct _LEM_BOOT_OPTION_DISPATCH_PROTOCOL{
    UINT32                              Signature;
    BOOT_OPTION_DISPATCH                BootOptionDispatch;
    OVERRIDE_REMAP_TABLE                OverrideRemapTable;
    VOID                                *RemapTable;
};

#pragma pack()
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
