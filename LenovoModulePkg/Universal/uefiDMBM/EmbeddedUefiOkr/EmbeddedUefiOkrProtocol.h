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

//******************************************************************************
// $Header:\LenovoPkg\Universal\uefiDMBM\EmbeddedUefiOkr\EmbeddedUefiOkrProtocol.h   2013/02/28 13:23:16   $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  EmbeddedUefiOkrProtocol.h
//
// Description:    
//    
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _EMBEDDED_UEFI_OKR_PROTOCOL_H_
#define _EMBEDDED_UEFI_OKR_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define EMBEDDED_UEFI_OKR_PROTOCOL_GUID\
    { 0x40f8e342, 0x5a34, 0x49be, 0xa6, 0x5a, 0x61, 0x10, 0x78, 0x83, 0xc1, 0x8a }

#define EMBEDDED_UEFI_OKR_SECTION_GUID\
    { 0xefb8e899, 0xb2b7, 0x4cff, 0x95, 0xeb, 0xaf, 0x35, 0x8a, 0xfe, 0x82, 0xe0 }

#pragma pack(push,1)
typedef BOOLEAN (EFIAPI *EMBEDDED_UEFI_OKR_SUPPORTED)();
typedef EFI_STATUS (EFIAPI *LAUNCH_EMBEDDED_UEFI_OKR)();

typedef struct _EMBEDDED_UEFI_OKR_PROTOCOL {
    EMBEDDED_UEFI_OKR_SUPPORTED         EmbeddedUefiOKRSupported;
    LAUNCH_EMBEDDED_UEFI_OKR            LaunchEmbeddedUefiOKR;
}EMBEDDED_UEFI_OKR_PROTOCOL; 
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
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                               All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                            Phone: 86-10-58868888                            **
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
