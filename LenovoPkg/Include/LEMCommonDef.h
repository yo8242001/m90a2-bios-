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
  Common definitions for Lenovo eModule.
**/

#ifndef __LEM_COMMON_DEF_H__
#define __LEM_COMMON_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>

#ifndef LEM_EFI_SIGNATURE_16
#define LEM_EFI_SIGNATURE_16(A,B)             ((A) | (B<<8))
#endif

#ifndef LEM_EFI_SIGNATURE_32
#define LEM_EFI_SIGNATURE_32(A,B,C,D)         (LEM_EFI_SIGNATURE_16(A,B)     | (LEM_EFI_SIGNATURE_16(C,D)     << 16))
#endif

#ifndef LEM_EFI_SIGNATURE_64
#define LEM_EFI_SIGNATURE_64(A,B,C,D,E,F,G,H) (LEM_EFI_SIGNATURE_32(A,B,C,D) | ((UINT64)(LEM_EFI_SIGNATURE_32(E,F,G,H)) << 32))
#endif

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#ifndef LEM_STRUCT_OFFSET
#define LEM_STRUCT_OFFSET(type, field)	(UINTN)&(((type *)0)->field)
#endif

#ifndef LEM_OFFSET_OF
#define LEM_OFFSET_OF(TYPE, Field) ((UINTN) &(((TYPE *)0)->Field))
#endif

//
// Macros For accessing time from RTC
//

#ifndef RTC_ADDRESS_REGISTER
#define RTC_ADDRESS_REGISTER        0x70
#endif

#ifndef RTC_DATA_REGISTER
#define RTC_DATA_REGISTER           0x71
#endif

#ifndef RTC_SECONDS_OFFSET
#define RTC_SECONDS_OFFSET           0   // R/W  Range 0..59
#endif

#ifndef RTC_MINUTES_OFFSET
#define RTC_MINUTES_OFFSET           2   // R/W  Range 0..59
#endif

#ifndef RTC_HOURS_OFFSET
#define RTC_HOURS_OFFSET             4   // R/W  Range 1..12 or 0..23 Bit 7 is AM/PM
#endif

#ifndef RTC_DAY_OFFSET
#define RTC_DAY_OFFSET               7   // R/W  Range 1..31
#endif

#ifndef RTC_MONTH_OFFSET
#define RTC_MONTH_OFFSET             8   // R/W  Range 1..12
#endif

#ifndef RTC_YEAR_OFFSET
#define RTC_YEAR_OFFSET              9   // R/W  Range 0..99
#endif

#ifndef RTC_CENTURY_OFFSET
#define RTC_CENTURY_OFFSET           50  // R/W  Range 19..20 Bit 8 is R/W
#endif

#define PASSWORD_NO_HASHED          0
#define PASSWORD_SINGLE_HASHED      1 
#define PASSWORD_DOUBLE_HASHED      2 

#pragma pack(push,1)

//PostStatus
typedef UINT8 PASSWORD_POST_STATUS;
#define PASSWORD_POST_STATUS_INIT               0
#define PASSWORD_POST_STATUS_POST_HDP           1
#define PASSWORD_POST_STATUS_POST_NVMEP         2
#define PASSWORD_POST_STATUS_ENTERING_SETUP     3
#define PASSWORD_POST_STATUS_POST_PAP           4
#define PASSWORD_POST_STATUS_POST_POP           5

typedef UINT8 LEM_PASSWORD_CHECK_STATUS;
#define LemPasswordCheckMatch       0
#define LemPasswordCheckNotMatch    1
#define LemPasswordInvalid          2

typedef UINT8 LEM_SATA_MODE;
#define LEM_SATA_MODE_IDE       0
#define LEM_SATA_MODE_AHCI      1
#define LEM_SATA_MODE_RAID      2
#define LEM_SATA_MODE_NVME      3
#define LEM_SATA_MODE_INVALID   4

//PasswordType
typedef UINT32 LEM_PASSWORD_TYPE;
#define LEM_INVALID_PASSWORD_TYPE           0            //BIT0
#define LEM_ADMINISTRATOR_PASSWORD          0x00000001   //BIT0
#define LEM_POWER_ON_PASSWORD               0x00000002   //BIT1
#define LEM_ATA_HARDDISK_PASSWORD           0x00000004   //BIT2
#define LEM_NVME_HARDDISK_PASSWORD          0x00000008   //BIT3
#define LEM_SYSTEM_MANAGEMENT_PASSWORD      0x00000010   //BIT4

#pragma pack(pop)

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

#endif // __LEM_COMMON_DEF_H__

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
