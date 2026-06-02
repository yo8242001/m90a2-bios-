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
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\OemExBootOrder\lBoot\lBoot.h   2015/03/24 15:38:35   $
//
// $Revision:x $
//
// $Date: 2015/03/24 10:34:01 $
//******************************************************************************
// Revision History
// ----------------
//
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  lBoot.h
//
// Description: 
//      
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LEM_LBOOT_FLAG_H_
#define  _LEM_LBOOT_FLAG_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <Protocol\DevicePath.h>

//#define LENOVO_BOOT_OPTION_GUID \
//    {0x146B234D, 0x4052, 0x4E07, { 0xB3, 0x26, 0x11, 0x22, 0x0F, 0x8E, 0x1F, 0xE8 } }

#define LENOVO_BOOT_OPTION_GUID \
    {0x146B234D, 0x4052, 0x4E07, 0xB3, 0x26, 0x11, 0x22, 0x0F, 0x8E, 0x1F, 0xE8 }

#define MSG_NVME_DP               23
//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------
#pragma pack(push,1)
typedef struct {
    VENDOR_DEVICE_PATH       Vendor;
    UINT8                    VendorDefinedData;
}LENOVO_DEVICE_TYPE_DEVICE_PATH;

typedef enum {
//ATA Fixed Disk
//USB Fixed Disk
//Other Fixed Disk
    Fixed_lBoot_Device_Type,
//ATAPI Removable device
//USB FDD
//USB Removable device
//Other Removable device
    Removable_lBoot_Device_Type,
//ATAPI Optical device
//USB Optical device
//Other Optical device
    Optical_lBoot_Device_Type,
    Network_lBoot_Device_Type,
    BEV_lBoot_Device_Type,
    SdCard_lBoot_Device_Type,
    NVMe_lBoot_Device_Type,
    Unknown_lBoot_Device_Type           = 0xFF
}LENOVO_SPECIFIC_DEVICE_TYPE;

#pragma pack(pop)

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
