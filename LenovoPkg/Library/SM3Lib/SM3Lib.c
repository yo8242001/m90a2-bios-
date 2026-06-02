//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#include <token.h>
#include <efi.h>
#include <DXE.h>
#include <AmiDxeLib.h>


void Sm3_Main(unsigned char *Buf, UINT32 len, unsigned char *Hash);

/**
    Procedure:   SM3Hmac -Hash Message Authentication Code
        password string using the SM3 Encryption algorithm
     
    @param UINT8* Password
    @param UINTN  Size
    @param UINT8  *Result  
    @param UINTN  ResultSize  
    
    @retval EFI_STATUS
        EFI_SUCCESS
        EFI_INVALID_PARAMETER
        EFI_BUFFER_TOO_SMALL

**/
EFI_STATUS Sm3Hash(
  IN        UINT8    *String,
  IN        UINTN    Size,
  IN OUT    UINT8    *Result,
  IN        UINTN    ResultSize
)
{
    UINT8           SM3_Result[32];
    
    if ( Result == NULL ) return EFI_INVALID_PARAMETER;
    if ( ResultSize < 32 ) return EFI_BUFFER_TOO_SMALL;
    
    Sm3_Main( String, (UINT32)Size, SM3_Result );
    
    MemSet( Result, ResultSize, 0 ); // clear
    MemCpy( Result, SM3_Result, 32 ); // insert SHA256 sum into pwd buffer
    
    return EFI_SUCCESS;
}
 
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
