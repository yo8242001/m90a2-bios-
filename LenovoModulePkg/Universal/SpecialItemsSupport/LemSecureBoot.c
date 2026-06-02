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
// $Header:\Universal\SpecialItemsSupport\LemSecureBoot.c   2014/4/15 15:42:22 DerekLun $
//
// $Revision: 1 $
//
// $Date: 2014/4/15 15:42:37 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SpecialItemsSupport\LemSecureBoot.c $
//
// 1. 2014/4/15 15:42:56	DerekLun
 
/**
    Name: LemSecureBoot.c
    Description: 
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "EFI.h"
#include "AmiDxeLib.h"
#include "Setup.h"

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg/Include/SecureBoot.h"
#else
#include "SecureBoot/SecureBoot.h"
#endif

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
    Procedure:   LEMSecureBootEntryPoint
    Description: Entry Point for Lenovo Secure Boot module.
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
LEMSecureBootEntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SECURE_BOOT_SETUP_VAR   SecureBootVar;
    UINTN  SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    EFI_GUID    SecureBootVarGuid = SECURITY_FORM_SET_GUID;
    UINT32      Attributes=0;
//LEM_CZ_20160617_Can'tChangetoSetupMode  Start  ;; set AMI_SECURE_BOOT_SETUP_VAR will check system access in secureboot16
    EFI_GUID    gSysAccessGuid = SYSTEM_ACCESS_GUID;
    SYSTEM_ACCESS       SystemAccessVar;
    UINTN               VariableSize;
    EFI_STATUS          Status1 = EFI_SUCCESS;
//LEM_CZ_20160617_Can'tChangetoSetupMode  End  
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMSecureBootEntryPoint \n"));
  
  //Change the DefaultKeyProvision to 0 for keep user setting
    
    Status = pRS->GetVariable ( AMI_SECURE_BOOT_SETUP_VAR,
                &SecureBootVarGuid,
                &Attributes,
                &SecureBootVarSize,
                &SecureBootVar
                );
    if(EFI_ERROR(Status)) goto Exit;
    
//only install the default key first time....
    if(!SecureBootVar.DefaultKeyProvision)
        goto Exit;
//LEM_CZ_20160617_Can'tChangetoSetupMode  Start   
    Status1 = pRS->GetVariable( L"SystemAccess",
                        &gSysAccessGuid,
                        NULL,
                        &VariableSize,
                        &SystemAccessVar
                    );
    
    if(EFI_ERROR(Status1)){
        SystemAccessVar.Access = SYSTEM_PASSWORD_ADMIN;
        pRS->SetVariable( L"SystemAccess", &gSysAccessGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS,sizeof(SystemAccessVar),&SystemAccessVar );  
    }
//LEM_CZ_20160617_Can'tChangetoSetupMode  End  
    SecureBootVar.DefaultKeyProvision =0;
    
    Status = pRS->SetVariable( AMI_SECURE_BOOT_SETUP_VAR,
                        &SecureBootVarGuid,
                        Attributes,
                        SecureBootVarSize,
                        &SecureBootVar
                    );
//LEM_CZ_20160617_Can'tChangetoSetupMode  Start   
    if(Status1 == EFI_NOT_FOUND){
        pRS->SetVariable( L"SystemAccess", &gSysAccessGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS,0,NULL );    
    }
//LEM_CZ_20160617_Can'tChangetoSetupMode  End  
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMSecureBootEntryPoint End\n"));
    
Exit:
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
