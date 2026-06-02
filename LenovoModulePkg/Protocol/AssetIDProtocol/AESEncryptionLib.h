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
// $Header:LenovoPkg\Protocol\AssetIDProtocol\AESEncryptionLib.h   2016/11/08 14:51:54    IvanHu $
//
// $Revision:1 $
//
// $Date: 2016/11/08 14:51:54 $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Protocol\AssetIDProtocol\AESEncryptionLib.h $
//
// 1. 2016/11/08 14:51:54    IvanHu
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  AESEncryptionLib.h
//
// Description:	
//   
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _AES_ENCRYPTION_LIB_H_
#define _AES_ENCRYPTION_LIB_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/
//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define    AES_LENGTH16                    16
#define    AES_ENCRYPT                     1
#define    AES_DECRYPT                     0
#define    AES_MAXNR                       14
#define    AES_CM_READ                     0
#define    AES_CM_WRITE                    1

/* This should be a hidden type, but EVP requires that the size be known */
struct aes_key_st {
#ifdef AES_LONG
    unsigned long rd_key[4 *(AES_MAXNR + 1)];
#else
    unsigned int rd_key[4 *(AES_MAXNR + 1)];
#endif
    int rounds;
};
typedef struct aes_key_st AES_KEY;

#pragma pack(push,1)

EFI_STATUS  
LenovoAesSetEncryptKey( UINT8 *userKey, UINT32 bits, AES_KEY *key);

EFI_STATUS
LenovoAesSetDecryptKey( UINT8 *userKey, UINT32 bits, AES_KEY *key);

EFI_STATUS
LenovoAesCbcEncrypt(
    IN    UINT8    *in,
    OUT   UINT8    *out,
    IN    UINT32   length, 
    IN    AES_KEY  *key,
    IN    UINT8    *ivec,
    IN    UINT8     enc
);

#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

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
