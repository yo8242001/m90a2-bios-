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
  Interfaces for Fingerprint.

  This feature is not required by LENOVO, and only for reference.
**/

#ifndef __FINGER_PRINT_VAR_H__
#define __FINGER_PRINT_VAR_H__

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push,1)

typedef struct {
    UINT8  Present;
} FINGER_PRINT_VAR;

typedef struct  _FP_HDD_MAP_RECORD{
    UINT8   Present;
    UINT8   HddPasswordType;
    UINT8   Serial_Number_10[20];
}FP_HDD_MAP_RECORD;

typedef struct _FINGER_PRINT_HDD_MAP{
    FP_HDD_MAP_RECORD   Record[3];
}FINGER_PRINT_HDD_MAP;

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __FINGER_PRINT_VAR_H__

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
