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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\HDDPasswordChecking.h   2013/4/17 14:41:09  DerekLun $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\HDDPasswordChecking.h $
//
// 1. 2013/4/17 14:41:37    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  HDDPasswordChecking.h
//
// Description:    
//        
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _HDD_PASSWORD_CHECKING_H_
#define _HDD_PASSWORD_CHECKING_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\LEMDiskRelatedProtocol.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 



//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern LEM_PASSWORD_STORE_PROTOCOL    *LemPasswordStoreProtocol;
extern AMI_EFIKEYCODE_PROTOCOL  *pKeyCodeProtocol;

extern BOOLEAN
UnlockHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *Password,
  IN OUT UINT32              *pFirstEncodedBufferSize,   //Optional, NULL if no need
  IN OUT UINT8               **pFirstEncodedBuffer       //Optional, NULL if no need, user's responsibility to free the buffer
);

extern BOOLEAN
UnlockSingleHashedHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *HashedPassword
      );

extern BOOLEAN
UnlockDoubleHashedHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *HashedPassword
      );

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
