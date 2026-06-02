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
// $Header:\LenovoPkg\Include\Protocol\SmmServiceProtocol.h   2013/02/28 13:23:16   lucifer $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\SmmServiceProtocol.h $
//
// 1. 2013/02/28 13:23:16	lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SmmServiceProtocol.h
//
// Description:	
//		This file includes all the type definitions for Lenovo Smm Service
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _LENOVO_SMM_SERVICE_PROTOCOL_H_
#define _LENOVO_SMM_SERVICE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Uefi\UefiMultiPhase.h>
#include <Uefi\UefiSpec.h>
#include <LEMCommonDef.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define EFI_IS_IN_LENOVO_SMI_PROTOCOL_GUID \
  { 0x83b24de6, 0xf462, 0x4bbc, 0xb0, 0x79, 0xc4, 0xf7, 0xb6, 0x22, 0x75, 0xc1 }

#pragma pack(push,1)

typedef struct _GET_SET_IN_LENOVO_SMI_PROTOCOL GET_SET_IN_LENOVO_SMI_PROTOCOL;

typedef EFI_STATUS (EFIAPI *SET_IN_LENOVO_SMI) (
    IN BOOLEAN IsInLenovoSmi
);

typedef EFI_STATUS (EFIAPI *GET_IN_LENOVO_SMI) (
    IN OUT BOOLEAN *IsInLenovoSmi
);

struct _GET_SET_IN_LENOVO_SMI_PROTOCOL {
    SET_IN_LENOVO_SMI                   SetInLenovoSmi;
    GET_IN_LENOVO_SMI                   GetInLenovoSmi;
};

#pragma pack(pop)

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gEfiIsInLenovoSmiProtocolGuid;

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
