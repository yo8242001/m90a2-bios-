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

//******************************************************************************
// $Header:\LenovoPkg\Include\Ppi\MiscFunctionPortingPpi.h 2017/09/21 13:44:23 IvanHu $
//
// $Revision: 1 $
//
// $Date: 2017/09/21 13:44:23 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Ppi\MiscFunctionPortingPpi.h $
//
// 1. 2017/09/21 13:44:23 IvanHu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: MiscFunctionPortingPpi.h
//
// Description: simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _MISC_FUNCTION_PORTING_PPI_H
#define  _MISC_FUNCTION_PORTING_PPI_H
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <LEMWakeUp.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)
typedef EFI_STATUS (EFIAPI *OEM_PPI_FUNCTION_2_RELATED) (BOOLEAN *CheckFlag );
typedef EFI_STATUS (EFIAPI *OEM_PPI_FUNCTION_6_RELATED) (EFI_PEI_SERVICES **PeiServices, WAKEUP_DEVICE_TYPE Type, BOOLEAN *Flag);

typedef  struct _MISC_FUNCTION_PORTING_PPI {
    OEM_PPI_FUNCTION_2_RELATED    EnhanceCheckCmos;
    OEM_PPI_FUNCTION_6_RELATED    CheckWakeupState;
} MISC_FUNCTION_PORTING_PPI;

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gMiscFunctionPortingPpiGuid;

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
