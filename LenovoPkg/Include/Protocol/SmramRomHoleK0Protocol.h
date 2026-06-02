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
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\Protocol\SmramRomHoleK0Protocol.h   2013/02/28 13:23:16   lucifer $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\SmramRomHoleK0Protocol.h $
//
// 1. 2013/02/28 13:23:16	lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SmramRomHoleK0Protocol.h
//
// Description:	
//		This file includes all the type definitions for smram K0 protocol
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _SMRAM_ROMHOLE_K0_PROTOCOL_H_
#define _SMRAM_ROMHOLE_K0_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "OA2RomHoleData.h"

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define LENOVO_SMRAM_ROMHOLE_K0_PROTOCOL_GUID \
    {0xe696ab67, 0xd708, 0x4cd4, 0xae, 0x1b, 0xb9, 0xa0, 0x73, 0xb3, 0x4, 0xa4} 


#pragma pack(push,1)

typedef struct {
    LE_SLP20_ROMHOLE_DATA RomHoleData;
    UINT8   EncodeFlag;
    UINT8   SLP20MarkerFlag;
    UINT8   OA3Flag;
    UINT8   OA3BackDoorFlag;
    UINT8   mRandomNum[8];
} SMRAM_ROMHOLE_K0_BUFFER;

#pragma pack(pop)

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gSmramRomHoleK0ProtocolGuid;


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
