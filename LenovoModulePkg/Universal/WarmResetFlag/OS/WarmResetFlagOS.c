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
// $Header:\LenovoPkg\Universal\WarmResetFlag\OS\WarmResetFlagOS.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\WarmResetFlag\OS\WarmResetFlagOS.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: WarmResetFlagOS.c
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
#include <GenericVar.h>
#include <Protocol\SmmSxDispatch2.h>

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
//---------------------------------------------------------------------------
 
/**
    Procedure:    ClearWarmResetFlag
    Description:  
        
    @param[in] 
    @param[in] 
    
    @retval VOID
    
**/
VOID ClearWarmResetFlag()
{   
    UINT8  WarmResetFlag = 0; //clear flag 
   
    if(!pRS) return;
     
    pRS->SetVariable(
            LEMWarmResetFlagVarName,
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
            sizeof(UINT8),
            &WarmResetFlag
            );
    return;
}
  
/**
    Procedure:    WarmResetS5Handler
    Description:  If S5 SMI triggered, means OS is not doing reset
        
    @param[in] EFI_HANDLE                    DispatchHandle,
    @param[in] EFI_SMM_SX_REGISTER_CONTEXT  * Context
    
    @retval VOID
    
**/
VOID
EFIAPI
WarmResetS5Handler (
  IN  EFI_HANDLE                    DispatchHandle,
//  IN  EFI_SMM_SX_DISPATCH_CONTEXT   *DispatchContext
  IN EFI_SMM_SX_REGISTER_CONTEXT  * Context
  )
{
    ClearWarmResetFlag();
    return;
}

/**
    Procedure:    InSmmFunction
    Description:  Register S5 SMI
        
    @param[in] EFI_HANDLE ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EFI_HANDLE    Handle = NULL;    
//    EFI_SMM_SX_DISPATCH_CONTEXT     DispatchContext;
    EFI_SMM_SX_REGISTER_CONTEXT     DispatchContext;
    EFI_SMM_SX_DISPATCH2_PROTOCOL    *SxDispatchProtocol;

    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol(&gEfiSmmSxDispatch2ProtocolGuid, NULL, &SxDispatchProtocol);
//    Status = pBS->LocateProtocol(&gEfiSmmSxDispatchProtocolGuid,NULL,&SxDispatchProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    DispatchContext.Type  = SxS5;
    DispatchContext.Phase = SxEntry;
    Status = SxDispatchProtocol->Register(
        SxDispatchProtocol,
        (EFI_SMM_HANDLER_ENTRY_POINT2)WarmResetS5Handler,
        &DispatchContext,
        &Handle
    );
    if (EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "[ERROR]Register Warm Reset S5 SMI FAIL!\n"));    
    }
    return Status;
}

/**
    Procedure:    WarmResetFlagOSEntry
    Description:  Entry S5 SMI clear Warm Reset Flag entry point
        
    @param[in] EFI_HANDLE ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS WarmResetFlagOSEntry(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    InitAmiLib(ImageHandle,SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
