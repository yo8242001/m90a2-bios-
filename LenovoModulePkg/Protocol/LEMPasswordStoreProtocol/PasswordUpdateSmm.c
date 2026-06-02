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
#include <GenericVar.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


LEM_PASSWORD_SMM_READ_PROTOCOL *LnvPasswordStoreSmm = NULL;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
//------------------------------------------------------------------------------

/**
    Password Update Notification
    
    @param CONST EFI_GUID  *Protocol,
    @param VOID            *Interface,
    @param EFI_HANDLE      Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EFIAPI
PasswordUpdateNotification (
      IN CONST EFI_GUID  *Protocol,
      IN VOID            *Interface,
      IN EFI_HANDLE      Handle
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LNV_ANY_PASSWORD_PRESENT    LnvAnyPasswordPresent;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordUpdateNotification start \n" )) ;
    
    if(LnvPasswordStoreSmm == NULL)
    {
        Status = pSmst->SmmLocateProtocol(&gLemPasswordSmmStoreProtocolGuid, NULL, (VOID**)&LnvPasswordStoreSmm);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLemPasswordSmmStoreProtocolGuid %r \n",Status )) ;
        if(EFI_ERROR(Status)) return Status;
    }
    
    LnvAnyPasswordPresent.Present = 1;
    
    Status = pRS->SetVariable(LnvAnyPasswordPresentVarName,
                      &gLenovoGlobalVariableGuid,
                      LNV_ANYPSWPRESENT_VARATTRIBUTES,
                      sizeof(LNV_ANY_PASSWORD_PRESENT),
                      &LnvAnyPasswordPresent);
    LEM_DEBUG (( DEBUG_VERBOSE, "  SMM SetVariable LnvAnyPasswordPresentVar %r \n",Status));
    
    return EFI_SUCCESS;
}

/**
    Register Password Update Protocol Notify

    @param
    
    @retval void
    
**/
void
RegisterPasswordUpdateProtocolNotify(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event = NULL;
    VOID                        *pRegistration =  NULL;
    
    
    //In Smm, LEM only inistall gLenovoPasswordUpdateGuid
    //when create new Password (pap/smp/pop/hdp)
    Status = pSmst->SmmRegisterProtocolNotify (
                        &gLenovoPasswordUpdateGuid,
                        PasswordUpdateNotification,
                        &pRegistration );
    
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
