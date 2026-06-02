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
// $Header:\LenovoPkg\Universal\uefiDMBM\UefiDMBMLib.h   2013/02/28 13:23:16   lucifer $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\UefiDMBMLib.h $
//
// 1. 2013/02/28 13:23:16    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  UefiDMBMLib.h
//
// Description:    
//    
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _UEFI_DMBM_LIB_H_
#define _UEFI_DMBM_LIB_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>
#include <uefiDMBM.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
CheckIfIsGptPartition(
    IN    EFI_HANDLE Handle
);

EFI_STATUS
CheckIfIsMbrPartition(
    IN    EFI_HANDLE Handle
);

EFI_STATUS
CreateLaunchLRSImageEvent(
    IN    EFI_HANDLE  LRSHandle,
    IN  CHAR16      *ImageName
);

EFI_STATUS
GetDMBMBootKey(
    IN     UINT8 *pDMBMBootKey
);

EFI_STATUS
SetDMBMBootKey(
    IN     UINT8 DMBMBootKey
);

EFI_STATUS
GetDMBMHOTKey(
    IN     UINT8 *pDMBMHOTKey
);

EFI_STATUS
SetDMBMHOTKey(
    IN     UINT8 DMBMHOTKey
);

BOOLEAN
FilterHotKeyWhenErrorShown(
);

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
