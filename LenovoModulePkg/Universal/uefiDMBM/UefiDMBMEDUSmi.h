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

//*************************************************************************
// $Header: \Lenovo\OEMEM\UefiDMBM\EDUSmiInterface\EDUSmiInterface.h   2012/11/1 10:16:56 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\UefiDMBM\EDUSmiInterface\EDUSmiInterface.h $
// 
// 1. 2012/11/1 10:17:05	lucifer
//   Create    
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: EDUSmiInterface.h
//
// Description: 
//		EDUSmiInterface  defines
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _EDU_SMI_H
#define _EDU_SMI_H
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------
//sub smi number
#define    smmEDUSetupUpdate        0x0001
#define    smmEDUCSMCtrlUpdate      0x0002
#define    smmEDUBIOSSetupUpdate    0x0003

// smi return code 
#define    smmSuccess           0
#define    smmUnsupported       BIT0 << 31 
#define    smmFailed            BIT0 << 30
#define    smmInvalidParameter  BIT0 << 2

typedef 
EFI_STATUS (*EDU_SUBSMI_HANDLER)(
  IN  UINT8 VarValue
);

#pragma pack(push,1)
typedef struct {
    UINT8               SubSmiFunNum;
    EDU_SUBSMI_HANDLER  SubSmiHandler;
}EDU_SUBSMI_TABLE;
#pragma pack(pop)


//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
EFI_STATUS smmEDUSetupUpdateHandler(
  IN  UINT8 VarValue
);

EFI_STATUS smmEDUCSMCtrlUpdateHandler(
  IN  UINT8 VarValue
);

EFI_STATUS smmEDUBIOSSetupUpdateHandler(
  IN  UINT8 VarValue
);

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------



/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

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
