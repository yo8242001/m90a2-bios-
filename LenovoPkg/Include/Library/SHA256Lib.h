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
// $Header:\LenovoPkg\Include\Library\SHA256Lib.h   2013/9/15 16:47:59    DerekLun$
//
// $Revision: 1 $
//
// $Date: 2013/9/15 16:48:09 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Library\SHA256Lib.h $
//
// 1. 2013/9/15 16:48:17	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SHA256Lib.h
//
// Description:	
//		simple description of this file
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _SHA256LIB_H_
#define _SHA256LIB_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <token.h>

#define BYTE  unsigned char
#define WORD  unsigned short
#define DWORD unsigned long int

#pragma pack(push,1)

typedef struct
{
    DWORD	H_Value[8];
    BYTE	Padding_Buffer[64];
}
SHA_Work_area;

#pragma pack(pop)

void SHA256_Main ( SHA_Work_area *WorkArea, BYTE *M_Input, DWORD Total_length, BYTE digest[32] );

//function can be invoked external
EFI_STATUS Sha256Hash(
  IN        UINT8    *String,
  IN        UINTN    Size,
  IN OUT    UINT8    *Result,
  IN        UINTN    ResultSize
);
//function can be invoked external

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
