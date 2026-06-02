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
#ifndef  _LEM_COMPUTRACE_PROTOCOL_H_
#define  _LEM_COMPUTRACE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Protocol\AmiFlash.h>

// {0AF91633-F09C-4e0b-B04B-9A301024E9EF}
//DEFINE_GUID(<<name>>, 
//0xaf91633, 0xf09c, 0x4e0b, 0xb0, 0x4b, 0x9a, 0x30, 0x10, 0x24, 0xe9, 0xef);
#define LEM_COMPUTRACE_DXE_PROTOCOL_GUID \
    { 0xaf91633, 0xf09c, 0x4e0b, { 0xb0, 0x4b, 0x9a, 0x30, 0x10, 0x24, 0xe9, 0xef } }

// {A66ECDFF-3FE6-4111-B780-D5FBB3AD39FB}
//DEFINE_GUID(<<name>>, 
//0xa66ecdff, 0x3fe6, 0x4111, 0xb7, 0x80, 0xd5, 0xfb, 0xb3, 0xad, 0x39, 0xfb);
#define LEM_COMPUTRACE_SMM_PROTOCOL_GUID \
    { 0xa66ecdff, 0x3fe6, 0x4111, { 0xb7, 0x80, 0xd5, 0xfb, 0xb3, 0xad, 0x39, 0xfb } }

// {C6CEEBFB-A740-4ee8-8093-3B7681B137FC}
//DEFINE_GUID(<<name>>, 
//0xc6ceebfb, 0xa740, 0x4ee8, 0x80, 0x93, 0x3b, 0x76, 0x81, 0xb1, 0x37, 0xfc);
#define LEM_COMPUTRACE_SMM_COMMUNICATION_GUID \
    { 0xc6ceebfb, 0xa740, 0x4ee8, { 0x80, 0x93, 0x3b, 0x76, 0x81, 0xb1, 0x37, 0xfc } }

#pragma pack(push,1)

typedef struct {
    UINTN   SwSmiNum;
    EFI_HANDLE  Handle;
} LEM_CPT_SWSMI_TBL;

//CPT_SMM_COMMUNICATE_DATA.FunctionNumber
#define CPT_PERMANENTLY_REMOVAL 1
#define CPT_SMMSW_UNREGISTER 2

#define CPT_CURRENT_STATUS_NOT_ACTIVATED 0
#define CPT_CURRENT_STATUS_ACTIVATED 1


typedef struct _CPT_SMM_COMMUNICATE_DATA{
    UINT32                  Signature;          //'$CPT'
    UINT8                   FunctionNumber;
    EFI_STATUS              Function_Status;
}CPT_SMM_COMMUNICATE_DATA;

typedef struct _LEM_COMPUTRACE_PROTOCOL  LEM_COMPUTRACE_PROTOCOL;

typedef EFI_STATUS (*LEM_COMPUTRACE_PERMANENTLY_REMOVAL)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef EFI_STATUS (*LEM_COMPUTRACE_PERMANENTLY_REMOVED_IN_ROM)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT BOOLEAN *IsCptPerDisInRom
);

typedef EFI_STATUS (*LEM_COMPUTRACE_SMM_SW_UNREGISTER)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef UINT8 (*LEM_COMPUTRACE_GET_VARIABLE_IS_PER_DIS)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef EFI_STATUS (*LEM_COMPUTRACE_SET_VARIABLE_TO_PER_DIS)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef UINT8 (*LEM_COMPUTRACE_CHK_MTP_CMPDISABLE)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef EFI_STATUS (*LEM_COMPUTRACE_SET_MTP_CMPDISABLE)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef EFI_STATUS (*LEM_COMPUTRACE_AUTOMATIC_DISABLING)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

typedef EFI_STATUS (*LEM_COMPUTRACE_CURRENT_STATUS)(
    IN  LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT UINT8                  *CurrentStatus
);

//perdiscpt InRom, perdiscpt InSetup, mtp CmpDisable, need always sync to each other

struct _LEM_COMPUTRACE_PROTOCOL {
    LEM_COMPUTRACE_PERMANENTLY_REMOVAL              PermanentlyRemoval;
    LEM_COMPUTRACE_PERMANENTLY_REMOVED_IN_ROM       IsCptPerDisInRom;
    LEM_COMPUTRACE_SMM_SW_UNREGISTER                CptSmmSwUnRegister;
    
    LEM_COMPUTRACE_GET_VARIABLE_IS_PER_DIS          GetVariableIsPerDis;
    LEM_COMPUTRACE_SET_VARIABLE_TO_PER_DIS          SetVariableToPerDis;
    
//    LEM_COMPUTRACE_CHK_MTP_CMPDISABLE               ChkMtpCmpDisable;
//    LEM_COMPUTRACE_SET_MTP_CMPDISABLE               SetMtpCmpDisable;
    
    LEM_COMPUTRACE_CURRENT_STATUS                   GetCptCurrentStatus;
    
    //after automatic disabling computrace, the computrace should be set to [enabled] and [inactive]
    LEM_COMPUTRACE_AUTOMATIC_DISABLING              CptAutomaticDisabling;
    
    AMI_FLASH_PROTOCOL                              *FlashProtocol;
    UINT8                                           ValidFlashProtocol;
    
    //0: default
    //1 : Auto Permanently Disable Computrace.
    //    project can modify to TRUE by specific BoardId
    UINT8                                           AutoPerDisCpt;
};

#pragma pack(pop)
//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID    gLEMComputraceDxeProtocolGuid;
extern  EFI_GUID    gLEMComputraceSmmProtocolGuid;
extern  EFI_GUID    gLEMComputraceSmmCommunicationGuid;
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
