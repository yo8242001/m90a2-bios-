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
#include <Protocol\LEMPasswordStoreProtocol.h>
#include "LEMPasswordStoreLcl.h"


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
    InstallLEMPasswordStoreTseProtocol
        
    @param VOID
    
    @retval VOID
    
**/
VOID 
InstallLEMPasswordStoreTseProtocol(
  VOID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    LEM_PASSWORD_STORE_PROTOCOL *PasswordStoreDxeProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL *PasswordStoreTseProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  InstallLEMPasswordStoreTseProtocol start \n" )) ;
    
    //AssetID module (mailbox) update PAP/SMP/POP at PostManagerHandShakeHook's AssetIDChangePassword function call
    //NEED update L"LnvAnyPasswordPresentVar" after AssetID process
    PasswordUpdateNotification(NULL, NULL);
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&PasswordStoreDxeProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_PASSWORD_STORE_PROTOCOL), &PasswordStoreTseProtocol);
    if(EFI_ERROR(Status)) return;
    
    pBS->CopyMem((VOID*)PasswordStoreTseProtocol, (VOID*)PasswordStoreDxeProtocol, sizeof(sizeof(LEM_PASSWORD_STORE_PROTOCOL)));
    
    //only replace LEM_PASSWORD_STORE_PROTOCOL.GetVariable & SetVariable in TSE
    PasswordStoreTseProtocol->GetVariable = LenovoPasswordStoreGetVariable;
    PasswordStoreTseProtocol->SetVariable = LenovoPasswordStoreSetVariable;
    Status = pBS->InstallProtocolInterface (
                      &Handle,
                      &gLemPasswordTseStoreProtocolGuid, 
                      EFI_NATIVE_INTERFACE,
                      PasswordStoreTseProtocol );
    LEM_DEBUG (( DEBUG_VERBOSE , "  Install gLemPasswordTseStoreProtocolGuid %r \n",Status )) ;
    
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
