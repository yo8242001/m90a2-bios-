//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Definitions for LENOVO boot mode.
**/

#ifndef __LEM_BOOT_MODE_H__
#define __LEM_BOOT_MODE_H__

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"


// {BCD86C15-94B3-4da6-9193-DC0345D6A3E8}
//DEFINE_GUID(<<name>>, 
//0xbcd86c15, 0x94b3, 0x4da6, 0x91, 0x93, 0xdc, 0x3, 0x45, 0xd6, 0xa3, 0xe8);
#define LEM_NON_CAPSULE_RECOVERY_BOOTMODE_GUID \
    { 0xbcd86c15, 0x94b3, 0x4da6, 0x91, 0x93, 0xdc, 0x3, 0x45, 0xd6, 0xa3, 0xe8 }

//typedef UINT32  EFI_BOOT_MODE;

//
// 0x21 - 0xf..f are reserved.
// 
//#define BOOT_WITH_FULL_CONFIGURATION                  0x00
//#define BOOT_WITH_MINIMAL_CONFIGURATION               0x01
//#define BOOT_ASSUMING_NO_CONFIGURATION_CHANGES        0x02
//#define BOOT_WITH_FULL_CONFIGURATION_PLUS_DIAGNOSTICS 0x03
//#define BOOT_WITH_DEFAULT_SETTINGS                    0x04
//#define BOOT_ON_S4_RESUME                             0x05
//#define BOOT_ON_S5_RESUME                             0x06
//#define BOOT_WITH_MFG_MODE_SETTINGS                   0x07
//#define BOOT_ON_S2_RESUME                             0x10
//#define BOOT_ON_S3_RESUME                             0x11
//#define BOOT_ON_FLASH_UPDATE                          0x12
//#define BOOT_IN_RECOVERY_MODE                         0x20


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
typedef enum {
    BOOT_IN_WARMBOOT_MODE = 0x30,   //LEM Post Flag :LastIsWarmReset;
//    BOOT_IN_COLDBOOT_MODE,          //S4; S5; Power button shutdown;
    BOOT_IN_POWERLOSS_MODE,//!< BOOT_IN_POWERLOSS_MODE
    LEM_INVALID_BOOT_MODE = 0xFF    //Default Value;
}_LEM_BOOT_MODE;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID gLEMNonCapsuleRecoveryBootmodeGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __LEM_BOOT_MODE_H__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
