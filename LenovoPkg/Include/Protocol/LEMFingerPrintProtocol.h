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
// $Header:\Include\Protocol\LEMFingerPrintProtocol.h   2013/4/17 14:41:09  DerekLun $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\LEMFingerPrintProtocol.h $
//
// 1. 2013/4/17 14:41:37    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMFingerPrintProtocol.h
//
// Description:    
//        
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_FINGER_PRINT_PROTOCOL_H_
#define _LEM_FINGER_PRINT_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include "LEMCommonDef.h"
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "FingerPrintPBAProtocol.h"
//#include "LenovoBoardPkg\Universal\LEMCollectBootFlowInfo\LEMCollectBootFlowInfo.h"


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#pragma pack(1)

#define  LEM_FINGER_PRINT_PROTOCOL_GUID \
  { 0x2AD8C7A8, 0x7DB2, 0x47CA, 0x9E, 0x9B, 0x32, 0xA3, 0x15, 0x94, 0x84, 0xA9}
  
#define  LENOVO_FINGER_PRINT_PROTOCOL_SIGNATURE  LEM_EFI_SIGNATURE_32 ('l', 'f', 'p', 's')

//
// Forward declaration for the protocol
//
typedef struct _LEM_FINGER_PRINT_PROTOCOL  LEM_FINGER_PRINT_PROTOCOL;

typedef EFI_STATUS (*DISPLAY_AUTHENTICATION_MSG)();
typedef EFI_STATUS (*FINGER_PRINT_AUTHENTICATE)();
typedef EFI_STATUS (*FINGER_PRINT_SAVE_PASSWORD)(
    IN  UINT32 PBAPasswordID,
    IN  UINT32 Length,
    IN  UINT8  *Password
);
typedef VOID (*FINGER_PRINT_CLEAR_CRITICAL)();


typedef EFI_STATUS (*LINK_SYSTEM_PASSWORD_UI)();

typedef EFI_STATUS (*FINGER_PRINT_SECURITY_UNLOCK_STORAGE)(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   Hdd_Password_Rev_92
);

typedef struct _LEM_FINGER_PRINT_PROTOCOL{
    UINT32                        Signature;
    UINT32                        AuthenticationRunCount;
    UINT32                        DisplayMessageRunCount;
    UINT32                        FPLinkHDPRunCount;
    UINT32                        FPLinkSTPRunCount;
    UINT32                        AuthenticateStatus;  
    DISPLAY_AUTHENTICATION_MSG    DisplayAuthenticationMessage;  
    FINGER_PRINT_AUTHENTICATE     FingerPrintAuthenticate;  
    FINGER_PRINT_SAVE_PASSWORD    SavePasswordToFingerPrint;
    FINGER_PRINT_CLEAR_CRITICAL   ClearFingerPrintCriticalBuffer;
    LINK_SYSTEM_PASSWORD_UI       LinkSystemPasswordUI;
    FINGER_PRINT_SECURITY_UNLOCK_STORAGE    FingerPrintSecurityUnlockStorage;
    UINT32                        PowerOnPasswordLength;
    UINT32                        SuervisorPasswordLength;
    UINT32                        HDDPassword1Length;
    UINT32                        HDDPassword2Length;
    UINT32                        HDDPassword3Length;   
    UINT8                         *PowerOnPassword;  
    UINT8                         *SuervisorPassword;   
    UINT8                         *HDDPassword1;   
    UINT8                         *HDDPassword2;   
    UINT8                         *HDDPassword3;                      
}LEM_FINGER_PRINT_PROTOCOL;

#pragma pack()



//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLEMFingerPrintProtocolGuid;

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
