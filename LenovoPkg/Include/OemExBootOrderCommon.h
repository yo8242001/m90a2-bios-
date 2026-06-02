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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Include\Guid\OemExBootOrderCommon.h  2012/12/7 11:19:11 Dereklun$
//
// $Revision:1 $
//
// $Date: 2012/12/7 11:19:15 $
//*************************************************************************
// Revision History
// ----------------
// $Log:\Include\Guid\OemExBootOrderCommon.h $
//
// 1. 2012/12/7 11:19:18	DerekLun
//    Initial Version.
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  OemExBootOrderCommon.h
//
// Description:	
//   This file include all the GUID definition for OEMEXBOOT Order.
//
//<AMI_FHDR_END>
//*************************************************************************
#ifndef _OEMEM_OEMEX_BOOT_SEQUENCE_COMMON_H_
#define _OEMEM_OEMEX_BOOT_SEQUENCE_COMMON_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------
#include "Guid\OemExBootOrderGuid.h"

//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------

//OemExBootOrder dev type
//For WMI use
#define DISKETTE    0x01
#define HDD         0x02
#define CDROM       0x03
#define PCMCIA      0x04
#define USB         0x05
#define NETWORK     0x06
#define HDD_LOCKED  0x07 // reserved code
#define USB_FLOPPY  0x08 // reserved code
#define UEFI_BOOT   0x09
#define LEGACY_BOOT 0x0A // Legacy Boot folder

#define OTHERS      0x0B

#define ENTER_SETUP 0xFE
#define UNKNOWN     0xFF

//USB type definition.
#define OEM_USB_KEY     0x10
#define OEM_USB_FLOPPY  0x11
#define OEM_USB_HDD     0x12
#define OEM_USB_CDROM   0x13

//Network type definition
#define NETWORK_01  0x20
#define NETWORK_02  0x21
#define NETWORK_03  0x22
#define NETWORK_04  0x23
#define NETWORK_05  0x24
#define NETWORK_06  0x25
#define NETWORK_07  0x26
#define NETWORK_08  0x27
#define NETWORK_09  0x28
#define NETWORK_10  0x29
#define NETWORK_11  0x2a
#define NETWORK_12  0x2b
#define NETWORK_13  0x2c
#define NETWORK_14  0x2d
#define NETWORK_15  0x2e
#define NETWORK_16  0x2f

//In chiped sata port definition.
#define OEM_SATA_PORT0  0x30
#define OEM_SATA_PORT1  0x31
#define OEM_SATA_PORT2  0x32
#define OEM_SATA_PORT3  0x33
#define OEM_SATA_PORT4  0x34
#define OEM_SATA_PORT5  0x35
#define OEM_SATA_PORT6  0x36
#define OEM_SATA_PORT7  0x37
#define OEM_SATA_PORT8  0x38
#define OEM_SATA_PORT9  0x39
#define OEM_SATA_PORT10 0x3a
#define OEM_SATA_PORT11 0x3b
#define OEM_SATA_PORT12 0x3c
#define OEM_SATA_PORT13 0x3d
#define OEM_SATA_PORT14 0x3e
#define OEM_SATA_PORT15 0x3f

//PCIE type definition
#define PCIE_SLOT_00  0x40
#define PCIE_SLOT_01  0x41
#define PCIE_SLOT_02  0x42
#define PCIE_SLOT_03  0x43
#define PCIE_SLOT_04  0x44
#define PCIE_SLOT_05  0x45
#define PCIE_SLOT_06  0x46
#define PCIE_SLOT_07  0x47
#define PCIE_SLOT_08  0x48
#define PCIE_SLOT_09  0x49
#define PCIE_SLOT_10  0x4a
#define PCIE_SLOT_11  0x4b
#define PCIE_SLOT_12  0x4c
#define PCIE_SLOT_13  0x4d
#define PCIE_SLOT_14  0x4e
#define PCIE_SLOT_15  0x4f

#define PCIE_SLOT_16  0x50
#define PCIE_SLOT_17  0x51
#define PCIE_SLOT_18  0x52
#define PCIE_SLOT_19  0x53
#define PCIE_SLOT_20  0x54
#define PCIE_SLOT_21  0x55
#define PCIE_SLOT_22  0x56
#define PCIE_SLOT_23  0x57
#define PCIE_SLOT_24  0x58
#define PCIE_SLOT_25  0x59
#define PCIE_SLOT_26  0x5a
#define PCIE_SLOT_27  0x5b
#define PCIE_SLOT_28  0x5c
#define PCIE_SLOT_29  0x5d
#define PCIE_SLOT_30  0x5e
#define PCIE_SLOT_31  0x5f

#define VMD_01  0x60
#define VMD_02  0x61
#define VMD_03  0x62
#define VMD_04  0x63
#define VMD_05  0x64
#define VMD_06  0x65
#define VMD_16  0x6f

//value below used in WMISwSmi
//PLEASE use byte value, otherwise need modify WMISwSmi Boot Sequence related coding 
//0xfb  //singal device end     ':'
//0xfc  //included begin        ','
//0xfd  //included end          ';'
//0xfe  //excluded begin        '[Excluded from boot order:'
//0xff  //excluded end          ']'


//Default boot sequence item variable
#define gDefaultPrimaryBootSequenceItem      gDefaultPrimaryBootSequenceItem_Porting
#define gDefaultAutomaticBootSequenceItem    gDefaultAutomaticBootSequenceItem_Porting
#define gDefaultErrorBootSequenceItem        gDefaultErrorBootSequenceItem_Porting
#define gDefaultManufactureBootSequenceItem  gDefaultManufactureBootSequenceItem_Porting

#define gDefaultPrimaryBootSeqItemSize      gDefaultPrimaryBootSeqItemSize_Porting
#define gDefaultAutomaticBootSeqItemSize    gDefaultAutomaticBootSeqItemSize_Porting
#define gDefaultErrorBootSeqItemSize        gDefaultErrorBootSeqItemSize_Porting
#define gDefaultManufactureBootSeqItemSize  gDefaultManufactureBootSeqItemSize_Porting

#pragma pack(1)

typedef struct _BOOT_ORDER_ITEM {                                  //IvanHu Tips: if i have error description,contact me or LEM!
  UINT16  Type;             // Type of Bootable device             //So easy 
  UINT16  Option;           // Associated Boot Option Number       //So esay  
  UINT16  BbsNumber;        // Only Legacy Boot Option             //So esay
  UINT8   Catalog: 1;       // Catalog Folder                      //Every item have.not special   
  UINT8   Group:   1;       // Catalog Group Device Item           //Usb /Generic pcie slot 
  UINT8   Device:  1;       // Catalog Non-Group Device Item       //Sata /network /specail pcie slot like nvme
  UINT8   Enable:  1;       // Enable/Disable Boot Item            //TRUE:above Exclude  FALSE:Under Exclude
  UINT8   Hidden:  1;       // Hidden Boot Item                    //TRUE:not display FALSE: display
  UINT8   Expand:  1;       // Expand Node                         //not special  
  UINT8   Block:   1;       // Block Item                          //not special
  UINT8   Offset;           // For Group Device Order              //Only group device have 
} BOOT_ORDER_ITEM;

typedef struct _STORE_OEMEXBOOTORDER_STRUCT{
    CHAR16 * VarName;
    UINTN    VarSize;
    void  *  VarAddr;
}STORE_OEMEXBOOTORDER_STRUCT;

#pragma pack()
//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------
extern BOOT_ORDER_ITEM gDefaultPrimaryBootSequenceItem_Porting[];
extern BOOT_ORDER_ITEM gDefaultAutomaticBootSequenceItem_Porting[];
extern BOOT_ORDER_ITEM gDefaultErrorBootSequenceItem_Porting[];
extern BOOT_ORDER_ITEM gDefaultManufactureBootSequenceItem_Porting[];

extern UINT16  gDefaultPrimaryBootSeqItemSize_Porting;
extern UINT16  gDefaultAutomaticBootSeqItemSize_Porting;
extern UINT16  gDefaultErrorBootSeqItemSize_Porting;
extern UINT16  gDefaultManufactureBootSeqItemSize_Porting;

//-------------------------------------------------------------------------
// External Function/Variable Declaration
//-------------------------------------------------------------------------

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
