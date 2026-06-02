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
// $Header:\LenovoPkg\Universal\uefiDMBM\SetupLoopHook\UefiDMBMSetupLoopHook.c  2012/11/1 10:16:56 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\SetupLoopHook\UefiDMBMSetupLoopHook.c $
// 
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: UefiDMBMSetupLoopHook.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Dxe.h>
#include <Setup.h>
#include <GenericVar.h>
#include "..\UefiDMBM.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
#if defined SETUPLOOP_OVERRIDE_SUPPORT &&(SETUPLOOP_OVERRIDE_SUPPORT==1)
extern BOOLEAN  gLemEnterSetup;  
#endif

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

 
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    Procedure:    EDUEnterSetupPolicy
    Description:  if EDUBIOSSetup is 1 , System is not allowed to enter Setup Menu 
    
    @param[in] 
    
    @retval VOID
    
**/
#if defined SETUPLOOP_OVERRIDE_SUPPORT &&(SETUPLOOP_OVERRIDE_SUPPORT==1)
#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)
VOID EDUEnterSetupPolicy(){
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        EDUBIOSSetup = 0;
    UINTN        VariableSize = 0;

    gLemEnterSetup = TRUE;
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"EDUBIOSSetup",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &EDUBIOSSetup
            );
    if(EFI_ERROR(Status))
    {
        if(Status==EFI_NOT_FOUND){
            // set EDUBIOSSetup to 0
            Status = pRS->SetVariable(
                        L"EDUBIOSSetup",
                        &gLenovoDmVariableGuid,
                        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        VariableSize,
                        &EDUBIOSSetup);
        }
        return;
    }
    
    if(EDUBIOSSetup==EDU_BIOS_SETUP_ENABLE){ //EDU_BIOS_SETUP_ENABLE
        gLemEnterSetup = FALSE;
    }

    return;

}
#endif 
#endif 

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
