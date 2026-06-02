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
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\Protocol\LEMPostFlagProtocol.h   2013/02/28 13:23:16   derek $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\LEMPostFlagProtocol.h $
//
// 1. 2013/02/28 13:23:16    derek
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMPostFlagProtocol.h
//
// Description:    
//        This file includes all the type definitions for POST Flag protocol
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_POSTFLAG_PROTOCOL_H_
#define _LEM_POSTFLAG_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif


//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "LEMPostFlag.h"


//#define EFI_FIELD_OFFSET(TYPE,Field) ((UINTN)(&(((TYPE *) 0)->Field)))

#define     RuntimeFlashSysPwdRetryError   0xAA

#pragma pack(push,1)

typedef enum _LEM_LOGO_INDEX{
    LogoIndexRomholeLogo,
    LogoIndexChangeLogo,
    LogoIndexEnergyStarLogo,
    //...
    //...
    LogoIndexDefaultLogo = 0xFF
}LEM_LOGO_INDEX;

typedef enum{
    READ_POST_FALG_SUB_FUN,
    WRITE_POST_FLAG_SUB_FUN
};

typedef struct{
    UINT8   EnterHotKeyActive   : 1;            //BIT0
    UINT8   F1HotKeyActive      : 1;            //BIT1
    UINT8   F2HotKeyActive      : 1;            //BIT2
    UINT8   reserved0           : 1;            //BIT3
    UINT8   F4HotKeyActive      : 1;            //BIT4
    UINT8   reserved1           : 1;            //BIT5
    UINT8   reserved2           : 1;            //BIT6
    UINT8   reserved3           : 1;            //BIT7
    UINT8   reserved4           : 1;            //BIT8
    UINT8   reserved5           : 1;            //BIT9
    UINT8   F10HotKeyActive     : 1;            //BIT10
    UINT8   F11HotKeyActive     : 1;            //BIT11
    UINT8   F12HotKeyActive     : 1;            //BIT12
    UINT8   reserved6           : 1;            //BIT13
    UINT8   reserved7           : 1;            //BIT14
    UINT8   reserved8           : 1;            //BIT15
}LEM_HOTKEY_ACTIVE_FLAG; //LEMHotKeyActiveFlag; 

typedef struct _POST_FLAG_SMM_COMMUNICATE_DATA{
    UINT32                  Signature;
    UINT8                   FunctionNumber;
    EFI_STATUS              Function_Status;
    LEM_POSTFLAG            PostFlagData;
}POST_FLAG_SMM_COMMUNICATE_DATA;

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define    POST_FLAG_WRITE_MARCO(This, Name, Length, DataBuffer) \
    if(This->Signature == 0x55AA) \
        This->WritePostFlag(EFI_FIELD_OFFSET(LEM_POSTFLAG,Name),Length,DataBuffer);

#define    POST_FLAG_READ_MARCO(This, Name, Length, DataBuffer) \
    if(This->Signature == 0x55AA)    \
        This->ReadPostFlag(EFI_FIELD_OFFSET(LEM_POSTFLAG,Name),Length,DataBuffer);

#define EFI_LEM_POST_FLAG_PROTOCOL_GUID \
  {0x18430208, 0x8f1a, 0x43b0, 0x8f, 0x58, 0x1b, 0xb5, 0xc0, 0xda, 0x0, 0xd1}

#define EFI_LEM_POST_FLAG_SMM_PROTOCOL_GUID \
  {0xfb3dd091, 0x61fd, 0x454f, 0x90, 0xe, 0xd5, 0x49, 0xaa, 0x65, 0x20, 0x12}

#define EFI_LEM_POST_FLAG_SMM_COMMUNICATION_GUID \
  {0xb1ff5df6, 0x6428, 0x4704, 0x88, 0x7f, 0x35, 0xf1, 0xfe, 0x9c, 0x2f, 0x22}

typedef EFI_STATUS (EFIAPI *READ_POST_FALG)(
  IN      UINTN     Name,
  IN      UINTN     Length,
  IN OUT  void      *OutPutData
);

typedef EFI_STATUS (EFIAPI *WRITE_POST_FLAG)(
  IN  UINTN     Name,
  IN  UINTN     Length,
  IN  void      *InputData
);

typedef  struct _LEM_POST_FLAG_PROTOCOL{
  UINT32              Signature;
  READ_POST_FALG      ReadPostFlag;
  WRITE_POST_FLAG     WritePostFlag;
}LEM_POST_FLAG_PROTOCOL;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(pop)

//used on post dxe & post smi register
extern  EFI_GUID gEfiLEMPostFlagProtocolGuid;
//used on runtime smi (but not post smi register)
extern  EFI_GUID gEfiLEMPostFlagSmmProtocolGuid;
extern  EFI_GUID gEfiLEMPostFlagSmmCommunicationGuid;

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
