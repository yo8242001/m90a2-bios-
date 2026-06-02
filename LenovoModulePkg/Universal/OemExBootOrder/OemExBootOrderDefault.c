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
// $Header:\Universal\OemExBootOrder\OemExBootOrderDefault.c   2013/11/20 14:54:06  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/11/20 14:54:18 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\OemExBootOrder\OemExBootOrderDefault.c $
//
// 2. 2015/12/25 11:11:11	IvanHu 
//    Delete redundancy table
//
// 1. 2013/11/20 14:54:22	DerekLun
// 
/**
    Name: OemExBootOrderDefault.c
    
     Description: 
         The default setting of lenovo style boot sequence.
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include "EFI.h"
#include "OemExBootOrderCommon.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------


//******************************************************************************
//  Default boot sequence setting for TBG DT requirement.
//******************************************************************************
//   Device                        Catalog Group Device Enable
BOOT_ORDER_ITEM gDefaultPrimaryBootSequenceItem_Porting[] = 
{
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    {OEM_USB_FLOPPY, 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {OEM_USB_KEY   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
#endif
    
    {PCIE_SLOT_00  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_01  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_02  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_03  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_04  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_05  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_06  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_07  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//    {PCIE_SLOT_08  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//  ~~~
//    {PCIE_SLOT_31  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
    {OEM_SATA_PORT0, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT1, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT2, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT3, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT4, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT5, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT6, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT7, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},

#if HDDInfoLib_SUPPORT
    {VMD_01,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_02,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_03,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_04,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#endif
    
//#if NETWORK_DEVICE_GROUP_NUMBER == 0        
//    {NETWORK       , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
//#else
    {NETWORK_01    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#if 0 //M90a-2 Setup layout>>*
    {NETWORK_02    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_03    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_04    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_05    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_06    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_07    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_08    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_09    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_10    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_11    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_12    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_13    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_14    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_15    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_16    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
#endif //M90a-2 Setup layout<<*
    {OEM_USB_HDD   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {OEM_USB_CDROM , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
    {UEFI_BOOT     , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE}
//    ,{OTHERS        , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE}
};

UINT16  gDefaultPrimaryBootSeqItemSize_Porting = sizeof(gDefaultPrimaryBootSequenceItem_Porting);

BOOT_ORDER_ITEM gDefaultErrorBootSequenceItem_Porting[] = 
{		
    //{NETWORK       , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {NETWORK_01    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#if 0 //M90a-2 Setup layout>>*	
    {NETWORK_02    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_03    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_04    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_05    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_06    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_07    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_08    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_09    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_10    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_11    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_12    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_13    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_14    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_15    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_16    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
#endif //M90a-2 Setup layout<<*
    {PCIE_SLOT_00  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_01  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_02  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_03  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_04  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_05  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_06  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_07  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//    {PCIE_SLOT_08  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//  ~~~
//    {PCIE_SLOT_31  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
    {OEM_SATA_PORT0, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT1, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT2, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT3, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT4, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT5, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT6, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT7, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    
#if HDDInfoLib_SUPPORT
    {VMD_01,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_02,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_03,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_04,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#endif
    
    {UEFI_BOOT     , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    {OEM_USB_FLOPPY, 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE},
#endif
    {OEM_USB_HDD   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE},
    {OEM_USB_CDROM , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
    
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    ,{OEM_USB_KEY   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
#endif
//    ,{OTHERS        , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
};

UINT16  gDefaultErrorBootSeqItemSize_Porting = sizeof(gDefaultErrorBootSequenceItem_Porting);

BOOT_ORDER_ITEM gDefaultAutomaticBootSequenceItem_Porting[] = 
{
    //{NETWORK       , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {NETWORK_01    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#if 0 //M90a-2 Setup layout>>*
    {NETWORK_02    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_03    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_04    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_05    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_06    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_07    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_08    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_09    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_10    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_11    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_12    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_13    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_14    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_15    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_16    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
#endif //M90a-2 Setup layout<<*    
    {PCIE_SLOT_00  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_01  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_02  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_03  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_04  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_05  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_06  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_07  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//    {PCIE_SLOT_08  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//  ~~~
//    {PCIE_SLOT_31  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
    {OEM_SATA_PORT0, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT1, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT2, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT3, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT4, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT5, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT6, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT7, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    
#if HDDInfoLib_SUPPORT
    {VMD_01,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_02,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_03,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_04,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#endif
    
    {UEFI_BOOT     , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    {OEM_USB_FLOPPY, 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE},
#endif
    {OEM_USB_HDD   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE},
    {OEM_USB_CDROM , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    ,{OEM_USB_KEY   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
#endif
//    ,{OTHERS        , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
};

UINT16  gDefaultAutomaticBootSeqItemSize_Porting = sizeof(gDefaultAutomaticBootSequenceItem_Porting);

BOOT_ORDER_ITEM gDefaultManufactureBootSequenceItem_Porting[] = 
{
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    {OEM_USB_FLOPPY, 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
#endif
    {OEM_USB_HDD   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
    {OEM_USB_KEY   , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
#endif
    
    //{NETWORK       , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {NETWORK_01    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#if 0 //M90a-2 Setup layout>>*
    {NETWORK_02    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_03    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_04    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_05    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_06    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_07    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_08    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_09    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_10    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_11    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_12    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_13    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_14    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_15    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
    {NETWORK_16    , 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, FALSE, TRUE, TRUE, FALSE},
#endif //M90a-2 Setup layout<<*
    {PCIE_SLOT_00  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_01  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_02  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_03  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_04  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_05  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_06  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {PCIE_SLOT_07  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//    {PCIE_SLOT_08  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
//  ~~~
//    {PCIE_SLOT_31  , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    
    {OEM_SATA_PORT0, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT1, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT2, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT3, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT4, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT5, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT6, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {OEM_SATA_PORT7, 0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    
#if HDDInfoLib_SUPPORT
    {VMD_01,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_02,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_03,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
    {VMD_04,         0xFFFF, 0xFFFF, TRUE, FALSE, TRUE, TRUE, FALSE, TRUE, FALSE},
#endif
    
    {UEFI_BOOT     , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, TRUE, FALSE, TRUE, FALSE},
    {OEM_USB_CDROM , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
//    ,{OTHERS        , 0xFFFF, 0xFFFF, TRUE, FALSE, FALSE, FALSE, TRUE, TRUE, FALSE}
};

UINT16  gDefaultManufactureBootSeqItemSize_Porting = sizeof(gDefaultManufactureBootSequenceItem_Porting);


//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
