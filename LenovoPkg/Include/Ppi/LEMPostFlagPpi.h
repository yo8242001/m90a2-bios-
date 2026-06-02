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
// $Header:\LenovoPkg\Include\Ppi\LEMPostFlagPpi.h  2012/8/31 10:00:15    DerekLun$
//
// $Revision: 1 $
//
// $Date: 2012/8/31 10:34:01 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Ppi\LEMPostFlagPpi.h $
//
// 1. 2012/8/31 10:04:58	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMPostFlagPpi.h
//
// Description:	
//		simple description of this file
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LEM_POST_FLAG_PPI_H
#define  _LEM_POST_FLAG_PPI_H
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "HOB.h"
#include "AmiLib.h"
#include <LEMPostFlagHob.h>
#include "LEMPostFlag.h"


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#define    POST_FLAG_WRITE_MARCO(This, Name, Length, DataBuffer) \
    if(This->Signature == 0x55AA) \
        This->WritePostFlag(EFI_FIELD_OFFSET(LEM_POSTFLAG,Name),Length,DataBuffer);

#define    POST_FLAG_READ_MARCO(This, Name, Length, DataBuffer) \
    if(This->Signature == 0x55AA)    \
        This->ReadPostFlag(EFI_FIELD_OFFSET(LEM_POSTFLAG,Name),Length,DataBuffer);

// {71684E5A-30F3-424c-9DC0-6B1F31FCCFE1}

#define EFI_LEM_POST_FLAG_PPI_GUID \
  {0x71684e5a, 0x30f3, 0x424c, { 0x9d, 0xc0, 0x6b, 0x1f, 0x31, 0xfc, 0xcf, 0xe1 }}

#pragma pack(1)
typedef EFI_STATUS (EFIAPI *READPOSTFALG) (
    IN      UINTN       Name,
    IN      UINTN       Length,
    IN OUT  VOID       *OutPutData
);

typedef EFI_STATUS (EFIAPI * WRITEPOSTFLAG)(
  IN    UINTN     Name,
  IN    UINTN     Length,
  IN    VOID   *  InputData 
);

typedef  struct _LEM_POST_FLAG_PPI {
    UINT32         Signature;
    READPOSTFALG   ReadPostFlag;
    WRITEPOSTFLAG  WritePostFlag;
}LEM_POST_FLAG_PPI;

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gEfiLemPostFlagPpiGuid;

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
