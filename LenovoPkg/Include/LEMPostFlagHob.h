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
  Definitions for Post Flags
**/

#ifndef __LEM_POST_FLAG_HOB_H__
#define __LEM_POST_FLAG_HOB_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "HOB.h"
#include "LEMPostFlag.h"

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define EFI_LEM_POST_FLAG_HOB_GUID \
    {0xaed914d1, 0x59f5, 0x463a, { 0x82, 0xc5, 0x6b, 0xbd, 0x7e, 0x83, 0xdc, 0x51 }}


#pragma pack(1)

typedef struct _POST_FLAG_HOB{
  EFI_HOB_GUID_TYPE  Header;
  LEM_POSTFLAG  PostFlagBuffer;
} POST_FLAG_HOB;

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

extern EFI_GUID gEfiLemPostFlagHobGuid;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __LEM_POST_FLAG_HOB_H__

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
