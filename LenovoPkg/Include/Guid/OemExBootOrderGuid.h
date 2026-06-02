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
// $Header:\Include\Guid\OemExBootOrderGuid.h  2012/12/7 11:19:11 Dereklun$
//
// $Revision:1 $
//
// $Date: 2012/12/7 11:19:15 $
//*************************************************************************
// Revision History
// ----------------
// $Log:\Include\Guid\OemExBootOrderGuid.h $
//
// 1. 2012/12/7 11:19:18	DerekLun
//    Initial Version.
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  OemExBootOrderGuid.h
//
// Description:	
//   This file include all the GUID definition for OEMEXBOOT Order.
//
//<AMI_FHDR_END>
//*************************************************************************
#ifndef _OEMEM_OEMEX_BOOT_SEQUENCE_GUID_H_
#define _OEMEM_OEMEX_BOOT_SEQUENCE_GUID_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------

//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------
#define	ExDefaultPrimayBootSeqVarName		L"DefaultPrimaryBootOrder"
#define	ExDefaultErrorBootSeqVarName		L"DefaultErrorBootOrder"
#define	ExDefaultAutoMaticBootSeqVarName	L"DefaultAutomaticBootOrder"
#define	ExDefaultManufactureBootSeqVarName	L"DefaultManufactureBootOrder"


#define	ExPrimaryBootOrderVarName			L"ExPrimaryBootOrder"
#define	ExErrorBootOrderVarName				L"ExErrorBootOrder"
#define	ExAutoMaticBootOrderVarName			L"ExAutomaticBootOrder"
#define	ExManufactureBootOrderVarName		L"ExManufactureBootOrder"

#define	ExDisabledPrimaryBootOrderVarName			L"ExDisabledPrimaryBootOrder"
#define	ExDisabledErrorBootOrderVarName				L"ExDisabledErrorBootOrder"
#define	ExDisabledAutomaticBootOrderVarName			L"ExDisabledAutomaticBootOrder"
#define	ExDisabledManufactureBootOrderVarName		L"ExDisabledManufactureBootOrder"

#define EX_BOOT_MANAGER_GUID \
{0xef7eae21, 0x2830, 0x4fb0, {0x98, 0xaf, 0x11, 0x96, 0xc, 0xad, 0xbb, 0x4b} }

#define EX_DISABLED_BOOT_MANAGER_GUID \
{0xe7e35990, 0xb661, 0x4d15, {0xa3, 0x3e, 0xd0, 0xd, 0xf4, 0x9e, 0x43, 0x7} }

#define EX_WIN8_INSTALL_GUID \
{0xe7e34560, 0xb633, 0x4d15, {0x23, 0x31, 0x55, 0xd, 0xf6, 0x9e, 0x16, 0x8} }

#ifndef AMI_MASKED_DEVICE_PATH_GUID
#define AMI_MASKED_DEVICE_PATH_GUID \
    { 0x99e275e7, 0x75a0, 0x4b37, { 0xa2, 0xe6, 0xc5, 0x38, 0x5e, 0x6c, 0x0, 0xcb } }
#endif

#define EX_SMI_BOOT_MANAGER_GUID \
{0xef7eae21, 0x2830, 0x4fb0, 0x98, 0xaf, 0x11, 0x96, 0xc, 0xad, 0xbb, 0x4b}


#define	OEM_EX_BOOT_ORDER_NUMBER 4
//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------
extern EFI_GUID gExBootManagerGuid;
extern EFI_GUID gExDisabledBootManagerGuid;
extern EFI_GUID gExWin8InstalledGuid;
extern EFI_GUID gExSMIBootManagerGuid;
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


/*
#ifndef EFI_PCI_CFG_ADDRESS	// Core4633
#define EFI_PCI_CFG_ADDRESS(bus,dev,func,reg) \
 ((UINT64) ( (((UINTN)bus) << 24) + (((UINTN)dev) << 16) + \
             (((UINTN)func) << 8) + ((UINTN)reg) ))& 0x00000000ffffffff
#endif
#define PCIE_CFG_ADDR(bus,dev,func,reg) \
  ((VOID*) (UINTN)(PCIEX_BASE_ADDRESS + ((bus) << 20) + ((dev) << 15) + \
                                        ((func) << 12) + reg))

//LEM_ZJ_EFI_ExBootOrder <<<
#define SB_PCIE_CFG_ADDRESS(bus, dev, func, reg) \
            ((UINTN)(PCIEX_BASE_ADDRESS + ((UINT8)(bus) << 20) + \
            ((UINT8)(dev) << 15) + ((UINT8)(func) << 12) + (reg)))

//LEM_D20120814_ZJ_ONBOARDNETWORK start
#define PCI_VENDOR_ID_OFFSET                  0x00
//LEM_D20120814_ZJ_ONBOARDNETWORK end
#define EFI_END_ENTIRE_DEVICE_PATH            0x7f
#define EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE    0xff

#define EfiDevicePathType(a)                  (((a)->Type) & 0x7f)
#define EfiIsDevicePathEndType(a)             (EfiDevicePathType (a) == 0x7f)

#define EfiIsDevicePathEndSubType(a)          ((a)->SubType == EFI_END_ENTIRE_DEVICE_PATH_SUBTYPE)
#define EfiIsDevicePathEndInstanceSubType(a)  ((a)->SubType == EFI_END_INSTANCE_DEVICE_PATH)

#define EfiIsDevicePathEnd(a)                 (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndSubType (a))
#define EfiIsDevicePathEndInstance(a)         (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndInstanceSubType (a))
*/
//LEM_ZJ_IDEPortNumber  >>>
/*
#define SATA_REG_MAP            0x90    // Address Map register
#define SB_DEV                  0x11    // South Bridge Device Number
#define SATA_BUS                0       // Serial ATA Controller Bus Number 1
#define SATA_DEV                SB_DEV  // Serial ATA Controller Device Num 1.
#define SATA_FUN                0x00    // Serial ATA Controller Function Num.
#define SATA_PCIE_REG(Reg)      SB_PCIE_CFG_ADDRESS(SATA_BUS, SATA_DEV, \
                                                       SATA_FUN, Reg)
*/
//#define SATA_REG_MAP            0x0a    // Sub Class Code Register
//#define SATA_PCIE_REG(Reg)      SB_PCIE_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, \
//                                                       L_SATA0_FUN, Reg)




//LEM_D20110808_S4Resume_01 <<<

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
