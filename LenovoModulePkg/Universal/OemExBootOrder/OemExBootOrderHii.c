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
//**********************************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\UpdateBootOrderToHii.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\UpdateBootOrderToHii.c $
// 
// 2. 2016/3/26 17:45:00 IvanHu $
//   Improve.
//
// 1. 2012/10/24 14:37	CathyZhou
//
//**********************************************************************
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: UpdateBootOrderToHii.c
//
// Description: C file for code to init boot sequence list box
//		
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "token.h"
#include <Setup.h>
#include "minisetup.h"
#include "build\autoid.h"
#include "OemExBootOrder.h"
#include <OemExBootOrderCommon.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//Boot table string 
 BOOT_TABLE_STRUCT gBootTable[] = {
     {DISKETTE   ,  STRING_TOKEN(STR_DISKETTE_DRIVE)},
     {HDD        ,  STRING_TOKEN(STR_HARD_DRIVE)},
     {CDROM      ,  STRING_TOKEN(STR_BOOT_ATAPI_CD)},
     {PCMCIA     ,  STRING_TOKEN(STR_PCMCIA)},
     {USB        ,  STRING_TOKEN(STR_BOOT_USB_HARD_DRIVE)},
     {NETWORK    ,  STRING_TOKEN(STR_NETWORK)},
     {OTHERS     ,  STRING_TOKEN(STR_OTHERS)},
     {UEFI_BOOT  ,  STRING_TOKEN(STR_BOOT_UEFI_BOOT_ORDER)},
     {OEM_USB_FLOPPY , STRING_TOKEN(STR_OEM_USB_FLOPPY)},
     {OEM_USB_HDD    , STRING_TOKEN(STR_OEM_USB_HDD)},
     {OEM_USB_CDROM  , STRING_TOKEN(STR_OEM_USB_CDROM)},
     {OEM_USB_KEY    , STRING_TOKEN(STR_OEM_USB_KEY)},
     {PCIE_SLOT_00 , STRING_TOKEN(STR_PCIE_SLOT_00)},
     {PCIE_SLOT_01 , STRING_TOKEN(STR_PCIE_SLOT_01)},
     {PCIE_SLOT_02 , STRING_TOKEN(STR_PCIE_SLOT_02)},
     {PCIE_SLOT_03 , STRING_TOKEN(STR_PCIE_SLOT_03)},
     {PCIE_SLOT_04 , STRING_TOKEN(STR_PCIE_SLOT_04)},
     {PCIE_SLOT_05 , STRING_TOKEN(STR_PCIE_SLOT_05)},
     {PCIE_SLOT_06 , STRING_TOKEN(STR_PCIE_SLOT_06)},
     {PCIE_SLOT_07 , STRING_TOKEN(STR_PCIE_SLOT_07)},
     {PCIE_SLOT_08 , STRING_TOKEN(STR_PCIE_SLOT_08)},
     {PCIE_SLOT_09 , STRING_TOKEN(STR_PCIE_SLOT_09)},
     {PCIE_SLOT_10 , STRING_TOKEN(STR_PCIE_SLOT_10)},
     {PCIE_SLOT_11 , STRING_TOKEN(STR_PCIE_SLOT_11)},
     {PCIE_SLOT_12 , STRING_TOKEN(STR_PCIE_SLOT_12)},
     {PCIE_SLOT_13 , STRING_TOKEN(STR_PCIE_SLOT_13)},
     {PCIE_SLOT_14 , STRING_TOKEN(STR_PCIE_SLOT_14)},
     {PCIE_SLOT_15 , STRING_TOKEN(STR_PCIE_SLOT_15)},
     
     {PCIE_SLOT_16 , STRING_TOKEN(STR_PCIE_SLOT_16)},
     {PCIE_SLOT_17 , STRING_TOKEN(STR_PCIE_SLOT_17)},
     {PCIE_SLOT_18 , STRING_TOKEN(STR_PCIE_SLOT_18)},
     {PCIE_SLOT_19 , STRING_TOKEN(STR_PCIE_SLOT_19)},
     {PCIE_SLOT_20 , STRING_TOKEN(STR_PCIE_SLOT_20)},
     {PCIE_SLOT_21 , STRING_TOKEN(STR_PCIE_SLOT_21)},
     {PCIE_SLOT_22 , STRING_TOKEN(STR_PCIE_SLOT_22)},
     {PCIE_SLOT_23 , STRING_TOKEN(STR_PCIE_SLOT_23)},
     {PCIE_SLOT_24 , STRING_TOKEN(STR_PCIE_SLOT_24)},
     {PCIE_SLOT_25 , STRING_TOKEN(STR_PCIE_SLOT_25)},
     {PCIE_SLOT_26 , STRING_TOKEN(STR_PCIE_SLOT_26)},
     {PCIE_SLOT_27 , STRING_TOKEN(STR_PCIE_SLOT_27)},
     {PCIE_SLOT_28 , STRING_TOKEN(STR_PCIE_SLOT_28)},
     {PCIE_SLOT_29 , STRING_TOKEN(STR_PCIE_SLOT_29)},
     {PCIE_SLOT_30 , STRING_TOKEN(STR_PCIE_SLOT_30)},
     {PCIE_SLOT_31 , STRING_TOKEN(STR_PCIE_SLOT_31)},
     
     {OEM_SATA_PORT0 , STRING_TOKEN(STR_OEM_SATA_PORT0)},
     {OEM_SATA_PORT1 , STRING_TOKEN(STR_OEM_SATA_PORT1)},
     {OEM_SATA_PORT2 , STRING_TOKEN(STR_OEM_SATA_PORT2)},
     {OEM_SATA_PORT3 , STRING_TOKEN(STR_OEM_SATA_PORT3)},
     {OEM_SATA_PORT4 , STRING_TOKEN(STR_OEM_SATA_PORT4)},
     {OEM_SATA_PORT5 , STRING_TOKEN(STR_OEM_SATA_PORT5)},
     {OEM_SATA_PORT6 , STRING_TOKEN(STR_OEM_SATA_PORT6)},
     {OEM_SATA_PORT7 , STRING_TOKEN(STR_OEM_SATA_PORT7)},
     {OEM_SATA_PORT8 , STRING_TOKEN(STR_OEM_SATA_PORT8)},
     {OEM_SATA_PORT9 , STRING_TOKEN(STR_OEM_SATA_PORT9)},
     {OEM_SATA_PORT10, STRING_TOKEN(STR_OEM_SATA_PORT10)},
     {OEM_SATA_PORT11, STRING_TOKEN(STR_OEM_SATA_PORT11)},
     {OEM_SATA_PORT12, STRING_TOKEN(STR_OEM_SATA_PORT12)},
     {OEM_SATA_PORT13, STRING_TOKEN(STR_OEM_SATA_PORT13)},
     {OEM_SATA_PORT14, STRING_TOKEN(STR_OEM_SATA_PORT14)},
     {OEM_SATA_PORT15, STRING_TOKEN(STR_OEM_SATA_PORT15)},
     {NETWORK_01     , STRING_TOKEN(STR_NETWORK_1)},
     {NETWORK_02     , STRING_TOKEN(STR_NETWORK_2)},
     {NETWORK_03     , STRING_TOKEN(STR_NETWORK_3)},
     {NETWORK_04     , STRING_TOKEN(STR_NETWORK_4)},
     {NETWORK_05     , STRING_TOKEN(STR_NETWORK_5)},
     {NETWORK_06     , STRING_TOKEN(STR_NETWORK_6)},
     {NETWORK_07     , STRING_TOKEN(STR_NETWORK_7)},
     {NETWORK_08     , STRING_TOKEN(STR_NETWORK_8)},
     {NETWORK_09     , STRING_TOKEN(STR_NETWORK_9)},
     {NETWORK_10     , STRING_TOKEN(STR_NETWORK_10)},
     {NETWORK_11     , STRING_TOKEN(STR_NETWORK_11)},
     {NETWORK_12     , STRING_TOKEN(STR_NETWORK_12)},
     {NETWORK_13     , STRING_TOKEN(STR_NETWORK_13)},
     {NETWORK_14     , STRING_TOKEN(STR_NETWORK_14)},
     {NETWORK_15     , STRING_TOKEN(STR_NETWORK_15)},
     {NETWORK_16     , STRING_TOKEN(STR_NETWORK_16)},
     
     {VMD_01     , STRING_TOKEN(STR_VMD_1)},
     {VMD_02     , STRING_TOKEN(STR_VMD_2)},
     {VMD_03     , STRING_TOKEN(STR_VMD_3)},
     {VMD_04     , STRING_TOKEN(STR_VMD_4)}
 };


 UINTN gBootTableCount = sizeof(gBootTable)/sizeof(BOOT_TABLE_STRUCT);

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
