//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header:\Lenovo\OEMEM\LDtEcSecureFlash\EcSecureFlashProtocol.h   2012/9/11 16:05:49 
//
// $Revision:x $
//
//**********************************************************************
// Revision History
// ----------------
// 
//
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  EcSecureFlashProtocol.h
//
// Description:	Common Definition for EC Secure Flash function
//		
//<AMI_FHDR_END>
//**********************************************************************
#ifndef  _LENOVO_EC_SECURE_FLASH_PROTOCOL_H_
#define  _LENOVO_EC_SECURE_FLASH_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include <Hob.h>


#define LENOVO_EC_SECURE_FLASH_DXE_PROTOCOL_GUID \
{0x3c4d2061, 0x5eb3, 0x43a4, 0xa4, 0x64, 0x33, 0x3c, 0x68, 0x69, 0x68, 0xed}

#define LENOVO_EC_SECURE_FLASH_SMM_PROTOCOL_GUID \
{0xb493dd0, 0xe46f, 0x446d, 0x95, 0x88, 0x5f, 0x10, 0xd7, 0xe3, 0x4c, 0x1a}

#define LENOVO_EC_SECURE_AUTHOVALUE_HOB_GUID \
{0xf3a5886e, 0xc3cd, 0x46d6, 0xa8, 0x7f, 0xbf, 0xd0, 0x79, 0xa4, 0xad, 0x13}

typedef struct _LENOVO_EC_SECURE_FLASH_PROTOCOL LENOVO_EC_SECURE_FLASH_PROTOCOL;

//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------

#pragma pack(1)

#define EcAuthoValueSize 4      //DO NOT MODIFY !!!

#define OBF                 0x01
#define IBF                 0x02

typedef struct {
    EFI_HOB_GUID_TYPE   Header;
    UINT8               AuthoValue[EcAuthoValueSize];
} EC_SECURE_AUTHOVALUE_HOB;

typedef EFI_STATUS (*GET_EC_SECURE_AUTHOVALUE) (
    IN OUT UINT8           *EcSecureAuthoValue
);

struct _LENOVO_EC_SECURE_FLASH_PROTOCOL{
    UINT8               AuthoValue[EcAuthoValueSize];
//    GET_EC_SECURE_AUTHOVALUE     GetEcSecureAuthoValue;
};

#pragma pack()

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
UINT8 EcSecureObFullRead();
VOID EcSecureIbFree();
void EcSecureWriteCommand(UINT8 bCmd);
void EcSecureWriteData(UINT8 bData);

VOID SioConfigMode(BOOLEAN ENTERCFG);

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EFI_GUID gLenovoEcSecureFlashDxeProtocolGuid;
extern EFI_GUID gLenovoEcSecureFlashSmmProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
