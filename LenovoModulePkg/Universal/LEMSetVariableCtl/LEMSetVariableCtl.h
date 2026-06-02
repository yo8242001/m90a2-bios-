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
// $Header:\Universal\SetupCheckSum\SetupCheckSumHook.h   2013/8/16 15:38:35    DerekLun$
//
// $Revision:x $
//
// $Date: 2012/8/31 10:34:01 $
//******************************************************************************
// Revision History
// ----------------
//
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMSetVariableCtl.h
//
// Description:	
//		This file include the temp definiton of VAR, we need sync this structure 
// when core update.
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LEM_SET_VARIABLE_CTL_FLAG_H_
#define  _LEM_SET_VARIABLE_CTL_FLAG_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#define LEMIFNOWISINRUNTIME    L"LEMIfNowIsInRunTime" 

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
//#pragma pack(push,1)

//#pragma pack(pop)

extern BOOLEAN *WhetherIsInLemSmiNow;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
Set_IS_IN_LENOVO_SMI(
    IN BOOLEAN IsInLenovoSmi
);

EFI_STATUS
Get_IS_IN_LENOVO_SMI(
    IN BOOLEAN *IsInLenovoSmi
);

VOID LemIsInRunTimeNow(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);

VOID LemIsNotInRunTimeNow(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS DxeGetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data
);

EFI_STATUS DxeSetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
);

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
