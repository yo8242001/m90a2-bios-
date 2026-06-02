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
// $Header:\Include\Protocol\LEMHddPasswordStringProtocol.h   2013/4/17 14:41:09  DerekLun $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\LEMHddPasswordStringProtocol.h $
//
// 1. 2013/4/17 14:41:37    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMHddPasswordStringProtocol.h
//
// Description:    
//        protocol to transfer password strings to unlock HDD password.
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_HDD_PASSWORD_STRING_PROTOCOL_H_
#define _LEM_HDD_PASSWORD_STRING_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

#define LEM_HDD_PASSWORD_STRING_PROTOCOL_GUID \
  {0x1CA198FA, 0x665B, 0x421F, 0x96, 0x14, 0xEE, 0x27, 0x4, 0x83, 0xCA, 0xA6}

#pragma pack(1)

typedef EFI_STATUS (EFIAPI *GET_HDD_PASSWORD_BUFFER) (
  IN     UINT8   PrintPort,
  IN OUT UINT8   *HddPasswordType,   // User or Master HDP
  IN     UINT32  *BufferSize,        // size in byte of password buffer
  IN OUT UINT8   **Password,         // password buffer pointer
  IN OUT UINT8   *PasswordHashPolicy // password is hashed once / double hashed
);

typedef EFI_STATUS (EFIAPI *NOTIFY_UNLOCK_STATUS) (
  IN OUT UINT8    PrintPortNum,  
  IN     UINT8    HddPasswordType, //User or Master HDP
  IN     BOOLEAN  IsHddUnlocked,   // TURE means last input unlock HDD success
  IN     UINT32   PasswordSize,
  IN     UINT8    *Password
);

typedef EFI_STATUS (EFIAPI *QUERY_CONTINUE_TRY_HDP_POLICY) (
  IN OUT UINT8    PrintPortNum,  
  IN     UINT8    HddPasswordType, //User or Master HDP
  IN OUT BOOLEAN  *Recursive       //if need to user a new string to try again, return true
);

typedef struct _HDD_PASSWORD_STRING_PROTOCOL {
   GET_HDD_PASSWORD_BUFFER          GetHddPasswordBuffer;  
   NOTIFY_UNLOCK_STATUS             NotifyUnlockStatus;
   QUERY_CONTINUE_TRY_HDP_POLICY    QueryContinueTryHdpPolicy;  
}HDP_STRING_PROTOCOL;

#pragma pack()



//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLEMHddPasswordStringProtocolGuid;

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
