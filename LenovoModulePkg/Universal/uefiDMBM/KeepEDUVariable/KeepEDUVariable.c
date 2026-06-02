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
// $Header:\LenovoPkg\Universal\uefiDMBM\KeepEDUVariable\RecoveryKeepEDUVariable.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\KeepEDUVariable\RecoveryKeepEDUVariable.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: RecoveryKeepEDUVariable.c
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
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN CheckMfgDone (VOID);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8   gEDUSetupFlag = 0xFF;
UINT8   gEDUBIOSSetup = 0xFF;
UINT8   gEDUCSMCtrl = 0xFF;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    SaveEDUVaribles
    Description:   
    
    @param[in] 
    
    @retval VOID
    
**/
VOID
SaveEDUVaribles()
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT32      Attributes;
    UINTN       VariableSize = sizeof(UINT8);

    Status = pRS->GetVariable(
            L"EDUSetup",
            &gLenovoDmVariableGuid,
            &Attributes,
            &VariableSize,
            &gEDUSetupFlag
            );
    if(EFI_ERROR(Status)) gEDUSetupFlag = 0xFF;

    Status = pRS->GetVariable(
            L"EDUBIOSSetup",
            &gLenovoDmVariableGuid,
            &Attributes,
            &VariableSize,
            &gEDUBIOSSetup
            );
    if(EFI_ERROR(Status)) gEDUBIOSSetup = 0xFF;

    Status = pRS->GetVariable(
            L"EDUCSMCtrl",
            &gLenovoDmVariableGuid,
            &Attributes,
            &VariableSize,
            &gEDUCSMCtrl
            );
    if(EFI_ERROR(Status)) gEDUCSMCtrl = 0xFF;

    return ;
}


/**
    Procedure:    ReStoreEDUVariables
    Description:   
    
    @param[in] 
    
    @retval VOID
    
**/
VOID
ReStoreEDUVariables()
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT32      Attributes = EFI_VARIABLE_RUNTIME_ACCESS|EFI_VARIABLE_BOOTSERVICE_ACCESS|EFI_VARIABLE_NON_VOLATILE;
    UINTN       VariableSize = sizeof(UINT8);

    if(gEDUSetupFlag!= 0xFF){
        Status = pRS->SetVariable(
            L"EDUSetup",
            &gLenovoDmVariableGuid,
            Attributes,
            VariableSize,
            &gEDUSetupFlag
            );
    }

    if(gEDUSetupFlag!= 0xFF){
        Status = pRS->SetVariable(
            L"EDUBIOSSetup",
            &gLenovoDmVariableGuid,
            Attributes,
            VariableSize,
            &gEDUBIOSSetup
            );
    }

    //gEDUCSMCtrl Flag
    if (CheckMfgDone()){
        //if MfgDone is set,gEDUCSMCtrl will be reserved
        Status = pRS->SetVariable(
                        L"EDUCSMCtrl",
                        &gLenovoDmVariableGuid,
                        Attributes,
                        VariableSize,
                        &gEDUCSMCtrl
                        );
    }
    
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
