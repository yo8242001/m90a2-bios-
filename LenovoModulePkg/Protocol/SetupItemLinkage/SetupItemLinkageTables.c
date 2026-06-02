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
#include "Build\SetupItemLinkageElinks.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

typedef EFI_STATUS (HOOK_SETUP_ITEM_LINKAGE)(
    IN UINT8  Value8
);

extern HOOK_SETUP_ITEM_LINKAGE DEVICE_GUARD_LINKAGE_DXE_SMM_LIST EndOfDeviceGuardLinkageDxeSmmHook;
extern HOOK_SETUP_ITEM_LINKAGE CREDENTIAL_GUARD_LINKAGE_DXE_SMM_LIST EndOfCredentialGuardLinkageDxeSmmHook;

HOOK_SETUP_ITEM_LINKAGE* DeviceGuard_Linkage_Dxe_Smm_HookList[] =
    {DEVICE_GUARD_LINKAGE_DXE_SMM_LIST NULL};

HOOK_SETUP_ITEM_LINKAGE* CredentialGuard_Linkage_Dxe_Smm_HookList[] =
    {CREDENTIAL_GUARD_LINKAGE_DXE_SMM_LIST NULL};

EFI_STATUS DeviceGuard_Linkage_Dxe_Smm_Hook(
  IN UINT8  Value8
)
{
    EFI_STATUS                  Result = EFI_UNSUPPORTED;
    UINTN                       i;
    
    for(i=0; DeviceGuard_Linkage_Dxe_Smm_HookList[i] && (Result == EFI_UNSUPPORTED); i++) 
        Result = DeviceGuard_Linkage_Dxe_Smm_HookList [i](Value8);
    
    return Result;
}

EFI_STATUS CredentialGuard_Linkage_Dxe_Smm_Hook(
  IN UINT8  Value8
)
{
    EFI_STATUS                  Result = EFI_UNSUPPORTED;
    UINTN                       i;
    
    for(i=0; CredentialGuard_Linkage_Dxe_Smm_HookList[i] && (Result == EFI_UNSUPPORTED); i++) 
        Result = CredentialGuard_Linkage_Dxe_Smm_HookList [i](Value8);
    
    return Result;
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
