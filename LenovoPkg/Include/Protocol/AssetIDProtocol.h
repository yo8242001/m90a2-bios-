//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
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
// $Header:LenovoPkg\Include\Protocol\AssetIDProtocol.h  2016/09/29 16:00:00   IvanHu $
//
// $Revision:1 $
//
// $Date: 2016/09/29 16:00:00 $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Include\Protocol\AssetIDProtocol.h $
//
// 1. 2016/09/29 16:00:00   IvanHu
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  AssetIDProtocol.h
//
// Description:	
//		This file includes all the type definitions for ASSETID PROTOCOL
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _ASSETID_PROTOCOL_H_
#define _ASSETID_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(push,1)

typedef struct _EFI_LENOVO_ASSETID_PROTOCOL EFI_LENOVO_ASSETID_PROTOCOL;

EFI_STATUS InitAssetIDSpiLib();

typedef EFI_STATUS (EFIAPI *CHECK_ASSETID_STATUS) (VOID);

typedef EFI_STATUS (EFIAPI *GET_ASSETID_ATTRIBUTE) (
    IN      UINT8   BlockNumber,
    OUT     UINT8   *BlockAttribute
);

typedef EFI_STATUS (EFIAPI *SET_ASSETID_ATTRIBUTE) (
    IN      UINT8   BlockNumber,
    IN      UINT8   *BlockAttribute
);

typedef EFI_STATUS (EFIAPI *READ_ASSETID_DATA) (
    IN      UINT8   BlockNumber,       
    IN      UINT8   RegisterOffset,     
    IN      UINT8   Length,            
    OUT     UINT8   *Data
);

typedef EFI_STATUS (EFIAPI *WRITE_ASSETID_DATA) (
    IN      UINT8   BlockNumber,        
    IN      UINT8   RegisterOffset,     
    IN      UINT8   Length,            
    IN      UINT8   *Data
);

typedef struct _EFI_LENOVO_ASSETID_PROTOCOL {
	CHECK_ASSETID_STATUS            CheckAssetIDStatus;
	GET_ASSETID_ATTRIBUTE           GetAssetIDAttribute;
	SET_ASSETID_ATTRIBUTE           SetAssetIDAttribute;
	READ_ASSETID_DATA               ReadAssetIDData;
	WRITE_ASSETID_DATA              WriteAssetIDData;
};

#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gAssetIDProtocolGuid;
extern EFI_GUID gAssetIDSmmProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
