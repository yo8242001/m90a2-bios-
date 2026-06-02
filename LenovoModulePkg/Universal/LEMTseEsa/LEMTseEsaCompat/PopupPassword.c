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
// $Header:\EDK\MiniSetup\LenovoSetupUI\LemPopupPassword.c   2013/10/31 11:24:06 DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/10/31 11:24:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\EDK\MiniSetup\LenovoSetupUI\LemPopupPassword.c $
//
// 1. 2013/10/31 11:24:23 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LemPopupPassword.c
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
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <Protocol\PasswordEncodeProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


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
    Procedure:   LEMSystemPasswordEncode
    Description: This function is a hook called when user entered
                 password has to be encoded. This function is
                 available as ELINK. OEMs may choose to use different
                 encryption logic here.
    
    @param     Password : Password array to be encrypted. Encryped
               password is returned in the same array.
               MaxSize : Max size of Password

    @retval EFI_STATUS

**/
EFI_STATUS LEMSystemPasswordEncode( CHAR16 *Password, UINTN MaxSize)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         EncodedBuffer[LEM_PASSWORD_LENGTH];
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]LEMSystemPasswordEncode start\n")); 
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
    
    // Hash the input Password
    Status = PasswordEncodeProtocol->EfiLenovoPapPopEncode(
                            (CHAR16*)Password,
                            MaxSize,
                            EncodedBuffer,
                            LEM_PASSWORD_LENGTH
                            );
    if(EFI_ERROR(Status)) return Status; 
        
    MemSet((VOID*)Password , MaxSize, 0x00);
    MemCpy((VOID*)Password , EncodedBuffer , (MaxSize < LEM_PASSWORD_LENGTH) ? MaxSize : LEM_PASSWORD_LENGTH);

    return Status;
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
