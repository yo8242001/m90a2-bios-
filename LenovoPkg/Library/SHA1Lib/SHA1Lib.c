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
// $Header:\LenovoPkg\Library\SHA1Lib\SHA1Lib.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\SHA1Lib\SHA1Lib.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SHA1Lib.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiDxeLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern
VOID
__stdcall
SHA1_transform (
  IN OUT  UINT8                     *Digest,
  IN      UINT8                     *M
  );
  
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   DoXORMask
    Description:  
     
    @param[in] UINT8 *Data2Mask
    @param[in] UINTN DataSize
    @param[in] UINT8 *Maskvalue

    @retval void

**/
void 
DoXORMask(
	IN UINT8 *Data2Mask,
	IN UINTN DataSize,
	IN UINT8 *Maskvalue
)
{
	UINT8 i;

	for(i=0;i<DataSize;i++)
		{Data2Mask[i] ^= Maskvalue[i%20]; }
}


/**
    Procedure:   Sha1Decodefile
    Description:  
     
    @param[in] UINT8 *Sha1Decodefile
    @param[in] UINTN Size
    @param[in] UINT8 *Address

    @retval void

**/
void
Sha1Decodefile(
  IN UINT8 *RandomNum,
  IN UINT8 *Address,
  IN UINTN Size
)
{
	
	UINT8	InputBuff[64];
    UINT8   mSha1DigestInit[20] = {
                0x01, 0x23, 0x45, 0x67,
                0x89, 0xab, 0xcd, 0xef,
                0xfe, 0xdc, 0xba, 0x98,
                0x76, 0x54, 0x32, 0x10,
                0xf0, 0xe1, 0xd2, 0xc3
            };

    MemSet(InputBuff,sizeof(UINT8)*64,0x00);

	MemCpy(InputBuff,RandomNum,sizeof(UINT8)*8);
 	
	SHA1_transform (mSha1DigestInit, InputBuff);

    DoXORMask(Address,Size,mSha1DigestInit);		//dncode

}


/**
    Procedure:   Sha1PasswordEncode
    Description:  
     
    @param[in][out] UINT8 *Password
    @param[in] UINTN Size

    @retval void

**/
void
Sha1PasswordEncode(
  IN OUT UINT8  *Password,
  IN     UINTN  Size
)
{
    UINT8   InputBuff[64];
    UINT8   mSha1DigestInit[20] = {
                0x01, 0x23, 0x45, 0x67,
                0x89, 0xab, 0xcd, 0xef,
                0xfe, 0xdc, 0xba, 0x98,
                0x76, 0x54, 0x32, 0x10,
                0xf0, 0xe1, 0xd2, 0xc3
            };

    MemCpy(InputBuff, Password, 64);
    SHA1_transform (mSha1DigestInit, InputBuff);
    MemSet(Password, Size, 0);
    MemCpy(Password, mSha1DigestInit, 20); //Size>=20

    return ;
}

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
