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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "PasswordEncodeLcl.h"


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
    InstallPasswordEncodeTseProtocol
        
    @param VOID
    
    @retval VOID
    
**/
VOID 
InstallPasswordEncodeTseProtocol(
  VOID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *PasswordEncodeDxeProtocol = NULL;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *PasswordEncodeTseProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  InstallPasswordEncodeTseProtocol start \n" )) ;
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeDxeProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gEfiLenovoPasswordEncodeProtocolGuid %r \n",Status )) ;
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL), &PasswordEncodeTseProtocol);
    if(EFI_ERROR(Status)) return;
    
    pBS->CopyMem((VOID*)PasswordEncodeTseProtocol, (VOID*)PasswordEncodeDxeProtocol, sizeof(sizeof(EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL)));
    
    //only replace EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL.GetVariable in TSE
    PasswordEncodeTseProtocol->GetVariable = LenovoPasswordGetVariable;
    Status = pBS->InstallProtocolInterface (
                      &Handle,
                      &gEfiLenovoPasswordEncodeTseProtocolGuid, 
                      EFI_NATIVE_INTERFACE,
                      PasswordEncodeTseProtocol );
    LEM_DEBUG (( DEBUG_VERBOSE , "  Install gEfiLenovoPasswordEncodeTseProtocolGuid %r \n",Status )) ;
    
    return;
}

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
