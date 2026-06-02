//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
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
// $Header:\LenovoPkg\Universal\OemExBootOrder\OemExBootOrder.h  2012/10/26 13:37:14 Dereklun$
//
// $Revision:1 $
//
// $Date: 2012/10/26 13:37:18 $
//*************************************************************************
// Revision History
// ----------------
// 2. 2016/03/22 15:42:00   IvanHu
//    Delete useless define
//
// 1. 2012/10/26 13:37:23	DerekLun
//    Create this header file for OemExBootOrder.h
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  OemExBootOrder.h
//
// Description:	
//   The Common definition for LenovoPkg
//
//<AMI_FHDR_END>
//*************************************************************************
#ifndef _OEMEM_OEMEX_BOOT_SEQUENCE_H_
#define _OEMEM_OEMEX_BOOT_SEQUENCE_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------
//#include "minisetup.h"
#include "OemExBootOrderCommon.h"
#include <Library\LEMCSPLib.h>


//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------
#pragma pack(push, 1)

#ifndef   EFI_ATAPI_DEVICE_IDENTIFY_DATA
#define   EFI_ATAPI_DEVICE_IDENTIFY_DATA  0x8000
#endif

#define TYPE_CATALOG_ITEM               1
#define TYPE_GROUP_ITEM                 2
#define TYPE_DEVICE_ITEM                3
#define TYPE_BOOT_ORDER_INVALID_ITEM    4

typedef struct _BOOT_TABLE_STRUCT
{
    UINT16  Type;             // Type of Bootable device
    STRING_REF StrName;
}
BOOT_TABLE_STRUCT;

#pragma pack(pop)
//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------

//-------------------------------------------------------------------------
// External Function/Variable Declaration
//-------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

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
