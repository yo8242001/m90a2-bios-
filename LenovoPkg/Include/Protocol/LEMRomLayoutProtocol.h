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

//******************************************************************************
// $Header:\LenovoPkg\Include\Protocol\LEMRomLayoutProtocol.h   2016/01/25 16:44:17  $
//
// $Revision:1 $
//
// $Date: 2016/01/25 16:44:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\LEMRomLayoutProtocol.h $
//
// 1. 2016/01/25 16:44:35	
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMRomLayoutProtocol.h
//
// Description:	
//		
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LEM_ROM_LAYOUT_H_
#define  _LEM_ROM_LAYOUT_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
//#include <efi.h>
//#include <AmiLib.h>
#include <RomLayout.h>

#pragma pack(push, 1)

typedef struct
{
    UINT8   EntryName[12];
    UINT32  EntryOffset;
    UINT32  EntrySize;
    UINT32  EntryAddress;
}DIR_ENTRY;

typedef struct
{
    UINT32      NumbersOfEntry;
    DIR_ENTRY   Entries[1];
}APL_LAYOUT_HOB;

typedef struct _LEM_ROM_LAYOUT_PROTOCOL  LEM_ROM_LAYOUT_PROTOCOL;

typedef EFI_STATUS (*LEM_GET_MAXIMUM_ROM_AREA_NUMBER)(
    IN OUT UINTN                       *MaximumRomAreaNumber
);

typedef EFI_STATUS (*LEM_GET_ROM_AREA_ADDRESS_BY_INDEX)(
    IN OUT UINTN                       RomAreaIndex,
    IN OUT EFI_PHYSICAL_ADDRESS        *Address
);

typedef EFI_STATUS (*LEM_GET_ENTRY_OFFSET_BY_ROM_AREA_ADDRESS)(
    IN EFI_PHYSICAL_ADDRESS        Address,
    IN OUT UINT32        *EntryOffset
);

struct _LEM_ROM_LAYOUT_PROTOCOL {
    LEM_GET_MAXIMUM_ROM_AREA_NUMBER             LemGetMaximumRomAreaNumber;
    LEM_GET_ROM_AREA_ADDRESS_BY_INDEX           LemGetRomAreaAddressByIndex;
    LEM_GET_ENTRY_OFFSET_BY_ROM_AREA_ADDRESS    LemGetEntryOffsetByRomAreaAddress;
};

#pragma pack(pop)

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#define LEM_ROM_LAYOUT_PROTOCOL_GUID \
    { 0xa367338b, 0x26dd, 0x42a2, 0xb6, 0x13, 0xfd, 0x1e, 0x36, 0x6f, 0xc6, 0x7e }

#define LEM_SMM_ROM_LAYOUT_PROTOCOL_GUID \
    { 0x1080838d, 0xbf8f, 0x41a2, 0xab, 0xd2, 0x86, 0x8a, 0x2e, 0x55, 0x60, 0xa }

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID    gLemRomLayoutProtocolGuid;
extern  EFI_GUID    gSmmLemRomLayoutProtocolGuid;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
