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
// $Header:\LenovoPkg\Include\Protocol\SetupItemLinkageProtocol.h   2016/07/15 16:44:17 $
//
// $Revision:1 $
//
// $Date: 2016/07/15 16:44:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\SetupItemLinkageProtocol.h $
//
// 1. 2016/07/15 16:44:35
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SetupItemLinkageProtocol.h
//
// Description:	
//		
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _SETUP_ITEM_LINKAGE_PROTOCOL_H_
#define  _SETUP_ITEM_LINKAGE_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------


#define SETUP_ITEM_LINKAGE_TSE_PROTOCOL_GUID \
    { 0xd07fd2ed, 0xb101, 0x4436, 0x8b, 0xef, 0x67, 0x8b, 0xac, 0xa1, 0xd3, 0x82 }

#define SETUP_ITEM_LINKAGE_DXE_PROTOCOL_GUID \
    { 0xdee7fdd4, 0x74e5, 0x4baa, 0xb9, 0xaf, 0x9b, 0x8a, 0x63, 0x9d, 0x90, 0xcc }

#define SETUP_ITEM_LINKAGE_SMM_PROTOCOL_GUID \
    { 0xfe5ccd1a, 0xc1a9, 0x491b, 0x9d, 0xa5, 0xa0, 0x40, 0x8, 0x29, 0x64, 0x4b }

#define SETUP_ITEM_LINKAGE_SRTOOLF9_PROTOCOL_GUID \
    { 0x25ba7fcf, 0x9a0a, 0x413e, 0x90, 0xa0, 0x70, 0x24, 0x71, 0x2c, 0x83, 0x30 }

#pragma pack(push,1)

typedef struct _SETUP_ITEM_LINKAGE_PROTOCOL  SETUP_ITEM_LINKAGE_PROTOCOL;
typedef struct _SETUP_ITEM_LINKAGE_SRTOOLF9_PROTOCOL  SETUP_ITEM_LINKAGE_SRTOOLF9_PROTOCOL;

typedef enum _SETUP_ITEM_LINKAGE_ENUM{
    CSM_SUPPORT_LINKAGE,
    SECURE_BOOT_LINKAGE,
    OS_OPTIMIZED_DEFAULTS_LINKAGE,
    DEVICE_GUARD_LINKAGE,
    CREDENTIAL_GUARD_LINKAGE,
    COMPUTRACE_ACTION_LINKAGE
}SETUP_ITEM_LINKAGE_ENUM;


typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_CSM_SUPPORT)(
    IN UINT8  Value8
);
typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_SECURE_BOOT)(
    IN UINT8  Value8
);
typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_OS_OPTIMIZED_DEFAULTS)(
    IN UINT8  Value8
);
typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_DEVICE_GUARD)(
    IN UINT8  Value8
);
typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_CREDENTIAL_GUARD)(
    IN UINT8  Value8
);
typedef EFI_STATUS (*LEM_LINKAGE_PROTOCOL_COMPUTRACE_ACTION)(
    IN UINT8  Value8
);

struct _SETUP_ITEM_LINKAGE_PROTOCOL {
    LEM_LINKAGE_PROTOCOL_CSM_SUPPORT                      CSMSupportLinkage;
    LEM_LINKAGE_PROTOCOL_SECURE_BOOT                      SecureBootLinkage;
    LEM_LINKAGE_PROTOCOL_OS_OPTIMIZED_DEFAULTS            OSOptimizedDefaultsLinkage;
    LEM_LINKAGE_PROTOCOL_DEVICE_GUARD                     DeviceGuardLinkage;
    LEM_LINKAGE_PROTOCOL_CREDENTIAL_GUARD                 CredentialGuardLinkage;
    LEM_LINKAGE_PROTOCOL_COMPUTRACE_ACTION                ComputraceActionLinkage;
};


typedef VOID (*SIGNAL_SR_TOOL_F9)(
);
typedef EFI_STATUS (*PRESERVE_SR_TOOL_F9_SPECIAL_ITEMS)(
  IN CHAR16         *VariableName,
  IN EFI_GUID       *Guid,
  IN UINT16         Offset,
  IN UINT16         Length,
  IN VOID           *Data
);
typedef EFI_STATUS (*PESTORE_SR_TOOL_F9_SPECIAL_ITEMS)(
  IN CHAR16         *VariableName,
  IN EFI_GUID       *Guid,
  IN OUT VOID       *Data
);

struct _SETUP_ITEM_LINKAGE_SRTOOLF9_PROTOCOL {
    SIGNAL_SR_TOOL_F9                                   SignalSrToolf9;
    PRESERVE_SR_TOOL_F9_SPECIAL_ITEMS                   PreserveSrToolf9SpecialItems;
    PESTORE_SR_TOOL_F9_SPECIAL_ITEMS                    RestoreSrToolf9SpecialItems;
};

#pragma pack(pop)
//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID    gSetupItemLinkageTseProtocolGuid;
extern  EFI_GUID    gSetupItemLinkageDxeProtocolGuid;
extern  EFI_GUID    gSetupItemLinkageSmmProtocolGuid;
extern  EFI_GUID    gSetupItemLinkageSrToolf9ProtocolGuid;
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
