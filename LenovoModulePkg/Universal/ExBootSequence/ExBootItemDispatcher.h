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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
// $Header:\LenovoPkg\Universal\ExBootSequence\ExBootItemDispatcher.h $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExBootItemDispatcher.h $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExBootItemDispatcher.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _EX_BOOT_ITEM_DISPATCHER_H_
#define _EX_BOOT_ITEM_DISPATCHER_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)
//Base struct
typedef struct _EX_BOOT_ITEM_STRUCT{
    DLINK Link;	
    UINT8 Type;
    UINT8 Index;
    UINT16 BootNumber;
    CHAR16* String; 
    CHAR16* TypeString;
    BOOLEAN IsUefi;
    BOOLEAN IsActive;
}EX_BOOT_ITEM_STRUCT;

#define EX_BOOT_ITEM_DISPATCHER_PROTOCOL_GUID \
        { 0x657588b6, 0xf5e4, 0x4751, 0xb6, 0xd3, 0x38, 0x86, 0xac, 0x6, 0x8, 0x81 }

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef EFI_STATUS (EFIAPI * ADD_EX_BOOT_ITEM) (VOID *Data);

typedef EFI_STATUS (EFIAPI * GET_EX_BOOT_ITEM) (UINT16 Num, VOID **Data);

typedef struct _EX_BOOT_ITEM_DISPATCHER_PROTOCOL{
    ADD_EX_BOOT_ITEM AddExBootItem;
    GET_EX_BOOT_ITEM GetExBootItem;
}EX_BOOT_ITEM_DISPATCHER_PROTOCOL; 
#pragma pack()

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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
