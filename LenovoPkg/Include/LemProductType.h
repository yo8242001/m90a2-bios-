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
  Definitions for LENOVO product type
**/

#ifndef __LENOVO_PRODUCT_TYPE_H__
#define __LENOVO_PRODUCT_TYPE_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Token.h>
#include <Library\LEMBoardIdsLib.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)

#define LEM_COMMERCIAL_PRODUCT_GUID \
    { 0x96d13c25, 0xa90a, 0x4ebf, 0xae, 0xff, 0x54, 0x92, 0xef, 0x9d, 0x40, 0xc0 }

#define LEM_CONSUMER_PRODUCT_GUID \
    { 0xbdfa457e, 0x4a64, 0x42ec, 0xac, 0x23, 0xb7, 0x33, 0x88, 0xb4, 0xcd, 0x8b }

#define LEM_CONSUMER_RUI_PRODUCT_GUID \
    { 0xac8ff993, 0x63a2, 0x4567, 0xb9, 0xdd, 0x56, 0x5d, 0x43, 0xd4, 0xba, 0x8f }

#define LEM_YANGQI_TIAN_PRODUCT_GUID \
    { 0xb87b6f61, 0xaa02, 0x400b, 0xa6, 0xa7, 0x1b, 0xd9, 0x47, 0xae, 0xd1, 0x2c }

#define LEM_WORK_STATION_PRODUCT_GUID \
    { 0xa360342, 0xcad0, 0x49f9, 0x8a, 0xf7, 0x8a, 0x79, 0x17, 0xdf, 0x7b, 0x92 }


#define LEM_GET_PRODUCT_TYPE(ProductType) \
    if(LNV_PRODUCT_TYPE == 0)   *ProductType = LNV_PRODUCT_COMMERCILA;\
    else if(LNV_PRODUCT_TYPE == 1)   *ProductType = LNV_PRODUCT_CONSUMER;\
    else if(LNV_PRODUCT_TYPE == 2)   *ProductType = LNV_PRODUCT_YT;\
    else if(LNV_PRODUCT_TYPE == 4)   *ProductType = LNV_PRODUCT_WS;\
    else if(LNV_PRODUCT_TYPE == 5)   *ProductType = LNV_PRODUCT_CONSUMER_RUI;\
    else if(LNV_PRODUCT_TYPE == 3) {\
            if(LEMGetBoardIDLib() == LNV_PRODUCT_CONSUMER)  *ProductType = LNV_PRODUCT_CONSUMER; \
            else    *ProductType = LNV_PRODUCT_YT;\
    }\
    else if(LNV_PRODUCT_TYPE == 6)   *ProductType = LNV_PRODUCT_GAMING;
        
#pragma pack()
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID  gLemCommercialProductGuid;
extern EFI_GUID  gLemConsumerProductGuid;
extern EFI_GUID  gLemConsumerRuiProductGuid;
extern EFI_GUID  gLemYangQiTianProductGuid;
extern EFI_GUID  gLemWorkStationProductGuid;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __LEM_PRODUCT_TYPE_H__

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
