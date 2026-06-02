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
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Include\Protocol\RomHoleReplacementProtocol.h   2013/4/17 14:41:09  $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\RomHoleReplacementProtocol.h $
//
// 1. 2013/4/17 14:41:37    
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  RomHoleReplacementProtocol.h
//
// Description:    
//        
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _ROMHOLE_REPLACEMENT_PROTOCOL_H_
#define _ROMHOLE_REPLACEMENT_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <AmiDxeLib.h>
#include <OA2RomHoleData.h>
#include <RomHoleReplacementCommon.h>


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

#define ROMHOLE_REPLACEMENT_PROTOCOL_GUID \
  {0x5b088f02, 0x1966, 0x4d64, 0x96, 0x8b, 0xd6, 0x52, 0x9c, 0xe7, 0x57, 0x5f}

#define ROMHOLE_REPLACEMENT_SMM_PROTOCOL_GUID \
  {0x55d77ed0, 0x69bc, 0x4042, 0x80, 0x97, 0x87, 0x90, 0x65, 0x2a, 0x15, 0x4c}

#pragma pack(1)

//------------------------------------------------------------------------------
typedef EFI_STATUS (EFIAPI *GET_ROMHOLE_REPLACEMENT) (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  *RomHoleReplacementBufferSize,
  IN OUT VOID   **RomHoleReplacementBuffer  //it's caller's duty to free MEM
);

typedef EFI_STATUS (EFIAPI *SET_ROMHOLE_REPLACEMENT) (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  RomHoleReplacementBufferSize,
  IN OUT VOID   *RomHoleReplacementBuffer  //it's caller's duty to free MEM
);

typedef EFI_STATUS (EFIAPI *RESET_ROMHOLE_REPLACEMENT) (
  IN     UINT32 RomHoleReplaceMentType
);

typedef EFI_STATUS (EFIAPI *GET_SYS_MANU_SETTING) (
  IN OUT SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
);

typedef struct _ROMHOLE_REPLACEMENT_PROTOCOL {
   GET_ROMHOLE_REPLACEMENT      GetRomHoleReplacement;
   SET_ROMHOLE_REPLACEMENT      SetRomHoleReplacement;
   RESET_ROMHOLE_REPLACEMENT    ResetRomHoleReplacement;
   GET_SYS_MANU_SETTING         GetSysManuSetting;
}ROMHOLE_REPLACEMENT_PROTOCOL;

//------------------------------------------------------------------------------

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gRomHoleReplacementProtocolGuid;
extern EFI_GUID gRomHoleReplacementSmmProtocolGuid;
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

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
