//******************************************************************************
//******************************************************************************
//**                                                                          **    
//**        (C)Copyright 1985-2008, American Megatrends, Inc.                 **
//**                                                                          **
//**                       All Rights Reserved.                               **
//**                                                                          **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093                **
//**                                                                          **
//**                       Phone: (770)-246-8600                              **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 (C)Copyright 1984-2009  Lenovo Group                     **
//**                                                                          **
//**                       All Rights Reserved                                **
//**                                                                          **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085            **
//**                                                                          **
//**                       Phone: 86-10-58868888                              **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//Histry
// v0.1 Duly create Sha256 library
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <efi.h>
#include <DXE.h>
#include <AmiDxeLib.h>
#include <token.h>
#include "Library\SHA256lib.h"



/**
    Procedure:   Sha256Hash
    Description: Hashes string using the Sha256 algorithm
     
    @param UINT8* Password
    @param UINTN  Size
    @param UINT8  *Result  
    @param UINTN  ResultSize  

    @retval EFI_SUCCESS : Password successfully hashed
    @retval UINT8  *Result

**/
EFI_STATUS Sha256Hash(
  IN        UINT8    *String,
  IN        UINTN    Size,
  IN OUT    UINT8    *Result,
  IN        UINTN    ResultSize
)
{
	SHA_Work_area	WorkArea;
	UINT8	        SHA256_Result[32];

    if ( ResultSize < 32 ) return EFI_BUFFER_TOO_SMALL;
	SHA256_Main( &WorkArea, String, (DWORD)Size, SHA256_Result );
    MemSet( Result, ResultSize, 0 ); // clear password in case it's > 32 bytes
    MemCpy( Result, SHA256_Result, 32 ); // insert SHA256 sum into pwd buffer

    return EFI_SUCCESS;
}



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
