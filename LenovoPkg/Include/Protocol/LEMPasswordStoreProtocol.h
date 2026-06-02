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
// $Header:\Include\Protocol\LEMPasswordStoreProtocol.h   2013/4/17 14:41:09  DerekLun $
//
// $Revision:1 $
//
// $Date: 2013/4/17 14:41:21 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Include\Protocol\LEMPasswordStoreProtocol.h $
//
// 1. 2013/4/17 14:41:37    lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMPasswordStoreProtocol.h
//
// Description:    
//        protocol to store first hashed password.
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_PASSWORD_STORE_PROTOCOL_H_
#define _LEM_PASSWORD_STORE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <LEMHddSecurity.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#define MaxSmmUserMasterHdpBuffSize 0x80

#define LEM_PASSWORD_STORE_PROTOCOL_GUID \
  {0x36A2CA34, 0x82FE, 0x4D2C, 0xAD, 0x55, 0xE4, 0xF3, 0x8B, 0x3D, 0xD9, 0xD9}

#define LEM_PASSWORD_SMM_STORE_PROTOCOL_GUID \
  { 0x9a19ef65, 0xe00, 0x44ca, { 0xb6, 0xf2, 0x4, 0xa2, 0xcb, 0x59, 0xf7, 0xe1 } }

// {1A4FDEA2-0EF1-4ecd-A763-79C38A7B98DD}
//0x1a4fdea2, 0xef1, 0x4ecd, 0xa7, 0x63, 0x79, 0xc3, 0x8a, 0x7b, 0x98, 0xdd);
#define LEM_PASSWORD_TSE_STORE_PROTOCOL_GUID \
  { 0x1a4fdea2, 0xef1, 0x4ecd, { 0xa7, 0x63, 0x79, 0xc3, 0x8a, 0x7b, 0x98, 0xdd } }

#define LEM_PASSWORD_SMM_COMMUNICATION_GUID \
  {0x994155c, 0x4e6, 0x47ba, 0xac, 0x89, 0x6b, 0x58, 0x5f, 0xf, 0x7e, 0xfd}

#pragma pack(1)

typedef struct _LEM_PASSWORD_STORE_PROTOCOL LEM_PASSWORD_STORE_PROTOCOL;

typedef enum{
    READ_HDP_BY_PRINTPORT_SUB_FUN,
    SAVE_HDP_BY_PRINTPORT_SUB_FUN,
    READ_POP_SUB_FUN,
    SAVE_POP_SUB_FUN,
    READ_PAP_SUB_FUN,
    SAVE_PAP_SUB_FUN
};

//EIP577869 update OpalPasswordSupport minimum patch >>*
typedef struct _HDP_STORE_STRUCT{
    UINT8    PrintPort;
    UINT32   UserHdpSize;
    UINT32   MasterHdpSize;
    UINT32   UserNVMeHdpSize;
    UINT32   AdminNVMeHdpSize;
    UINT8    UserHdp[MaxSmmUserMasterHdpBuffSize];
    UINT8    MasterHdp[MaxSmmUserMasterHdpBuffSize];
    UINT8    UserNVMeHdp[MaxSmmUserMasterHdpBuffSize];
    UINT8    AdminNVMeHdp[MaxSmmUserMasterHdpBuffSize];
    UINT8    SystemHDPType;
}HDP_STORE_STRUCT;
//EIP577869 update OpalPasswordSupport minimum patch <<*

typedef struct _PASSWORD_SMM_COMMUNICATE_DATA{
    UINT32                  Signature;
    UINT8                   FunctionNumber;
    LEM_PASSWORD_TYPE       PasswordType;
    UINT8                   HdpMasterOrUser;
    EFI_STATUS              Function_Status;
    HDP_STORE_STRUCT        HdpStoreStruct;
}PASSWORD_SMM_COMMUNICATE_DATA;

typedef struct _PASSWORD_DLINK{
   DLINK                Link;
   LEM_PASSWORD_TYPE    PasswordType;
   VOID                 *Data;  // variety struct data for different passwordtype 
}PASSWORD_DLINK;

typedef struct _PAP_POP_STORE_STRUCT{
    UINT32   PasswordSize;
    UINT8    *Password;
}PAP_POP_STORE_STRUCT;

//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *READ_HDP_BY_PRINTPORT) (
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN     UINT8  HdpMasterOrUser,  
  IN OUT UINT32 *BufferSize,      // buffer size in byte
  IN OUT UINT8  *HashedBuffer     // buffer pointer
);

typedef EFI_STATUS (EFIAPI *READ_PREVIOUS_STORAGE_PASSWORD) (
  IN OUT UINT32  *BufferSize,        // size in byte of password buffer
  IN OUT UINT8   **HashedBuffer,         // password buffer pointer
  IN OUT UINT8   *MasterOrUser
);

typedef EFI_STATUS (EFIAPI *SAVE_HDP_BY_PRINTPORT) (
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN     UINT8  HdpMasterOrUser,
  IN     UINT32 BufferSize,
  IN     UINT8  SystemHDPType,   //LEM_D20150625_IH_WMIHDPWType
  IN     UINT8  *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *READ_SYSTEM_POP)(
  IN OUT UINT32  *BufferSize,
  IN OUT UINT8   *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *SAVE_SYSTEM_POP)(
  IN     UINT32  BufferSize,
  IN     UINT8   *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *READ_SYSTEM_PAP)(
  IN OUT UINT32  *BufferSize,
  IN OUT UINT8   *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *SAVE_SYSTEM_PAP)(
  IN     UINT32  BufferSize,
  IN     UINT8   *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *LNV_PASSWORD_STORE_GET_VARIABLE)(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      *Attributes,    OPTIONAL
    IN OUT UINTN                       *DataSize,
    OUT    VOID                        *Data           OPTIONAL
);

typedef EFI_STATUS (EFIAPI *LNV_PASSWORD_STORE_SET_VARIABLE)(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      Attributes,    OPTIONAL
    IN OUT UINTN                       DataSize,
    OUT    VOID                        *Data           OPTIONAL
);

struct _LEM_PASSWORD_STORE_PROTOCOL {
   READ_HDP_BY_PRINTPORT    ReadHddPasswordByPrintPort;
   READ_PREVIOUS_STORAGE_PASSWORD    ReadPreviousStoragePassword;
   SAVE_HDP_BY_PRINTPORT    SaveHddPasswordByPrintPort;  
   READ_SYSTEM_POP          ReadSystemPOP;
   SAVE_SYSTEM_POP          SaveSystemPOP;
   READ_SYSTEM_PAP          ReadSystemPAP;
   SAVE_SYSTEM_PAP          SaveSystemPAP;   
   LNV_PASSWORD_STORE_GET_VARIABLE      GetVariable;
   LNV_PASSWORD_STORE_SET_VARIABLE      SetVariable;
};

//------------------------------------------------------------------------------
typedef struct _LEM_HDP_VARIABLE_STRUCT
{
    UINT8 Serial_Number_10[20];
    UINT8 HdpMasterOrUser;
    UINT8 HddPasswordHashedBuffer[PW_ASSETID_LENGTH];
}LEM_HDP_VARIABLE_STRUCT;

typedef struct{
    DLINK Link;
    LEM_HDP_VARIABLE_STRUCT LemHdpVariableStr;
}LEM_HDP_VARIABLE_DLINK;

#define LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL_GUID \
  { 0xdb86e99a, 0x460b, 0x458e, 0xbe, 0x51, 0x41, 0x5d, 0x7e, 0x6e, 0x45, 0xa7 }

#define LEM_HDP_NVRAM_VARIABLE_GUID \
    { 0xaed61b08, 0xbb98, 0x482d, 0xab, 0x1d, 0xbd, 0xf9, 0x6d, 0x2, 0x2b, 0xb }

typedef EFI_STATUS (EFIAPI *SAVE_HDP_TO_NVRAM)(
        IN     UINT8   *Serial_Number_10,     //UINT8   Serial_Number_10[20];
        IN     UINT8   HdpMasterOrUser,
        IN     UINT8   HddPasswordBufferSize,   // HddPasswordBufferSize == 0 && HddPasswordHashedBuffer == NULL ;to clear 
        IN     UINT8   *HddPasswordHashedBuffer
);

typedef EFI_STATUS (EFIAPI *READ_HDP_FROM_NVRAM)(
        IN     UINT8   *Serial_Number_10,     //UINT8   Serial_Number_10[20];
        IN     UINT8   HdpMasterOrUser,
        IN OUT    UINT8   *HddPasswordBufferSize,
        IN OUT    UINT8   **HddPasswordHashedBuffer  //Input NULL, Pointer return PLEASE DO NOT FREE !!!
);

typedef struct _LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL {
    SAVE_HDP_TO_NVRAM           SaveHdpToNvram;
    READ_HDP_FROM_NVRAM         ReadHdpFromNvram;
}LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL;
//------------------------------------------------------------------------------

typedef EFI_STATUS (EFIAPI *SMM_READ_HDD_PASSWORD_BY_PORT) (
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN     UINT8  HdpMasterOrUser,
  IN OUT UINT32 *BufferSize,
  IN OUT UINT8  *HashedBuffer
);

typedef EFI_STATUS (EFIAPI *SMM_READ_HDD_PASSWORD_TYPE) (
  IN     LEM_PASSWORD_TYPE  PasswordType,
  IN     UINT8  PrintedPortNum,
  IN OUT UINT8  *SystemHDPType
);

typedef UINT32 (EFIAPI *PAP_POP_CHECK_INSTALLED) (
);

typedef struct _LEM_PASSWORD_SMM_READ_PROTOCOL {
    SMM_READ_HDD_PASSWORD_BY_PORT   SmmReadHddPasswordByPrintPort;
    SMM_READ_HDD_PASSWORD_TYPE      SmmReadHddPasswordType;
    PAP_POP_CHECK_INSTALLED         PAPPOPCheckInstalled;
    UINT64                          PAPMaximumRetryCount;
    UINT64                          PAPRetryCount;  //current retry count
    UINT64                          POPMaximumRetryCount;
    UINT64                          POPRetryCount;  //current retry count
    UINT64                          SysMgmtPswMaximumRetryCount ;
    UINT64                          SysMgmtPswRetryCount ;  //current retry count
}LEM_PASSWORD_SMM_READ_PROTOCOL;

//------------------------------------------------------------------------------

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLemPasswordStoreProtocolGuid;
extern EFI_GUID gLemPasswordSmmStoreProtocolGuid;
extern EFI_GUID gLemPasswordTseStoreProtocolGuid;
extern EFI_GUID gLemPasswordSmmCommunicationGuid;
extern EFI_GUID gLemHdpBackupToNvramProtocolGuid;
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
