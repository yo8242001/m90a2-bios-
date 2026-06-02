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
//
// $Header: $
//
//******************************************************************************

#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol/SmmBase.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/SmmPowerButtonDispatch2.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library/OEMEMLib.h>
#include <LEMCommonDef.h>

/**
    Procedure: SmmSxHandler
    Description:SxS1

    @param  VOID

    @retval 
     
**/
VOID OEM_S1_Handler()
{
    return;
}
 
/**
    Procedure:   SmmSxHandler
    Description:  SxS3
    
    @param  
    
    @retval  
**/
VOID OEM_S3_Handler()
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] OEM_S3_Handler \n"));
    DeleteAmiCapsuleUpdateOnEspVar();
    
    return;
}
 
/**
    Procedure:   SmmSxHandler
    Description:  SxS4
    
    @param  
    
    @retval  
**/
VOID OEM_S4_Handler()
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] OEM_S4_Handler \n"));
    DeleteAmiCapsuleUpdateOnEspVar();
    
    return;
}
 
/**
    Procedure:   SmmSxHandler
    Description:  SxS5
    
    @param  
    
    @retval  
**/
VOID OEM_S5_Handler()
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] OEM_S5_Handler \n"));
    DeleteAmiCapsuleUpdateOnEspVar();
    return;
}
 
/**
    Procedure:   SmmSxHandler
    Description:  SxS1~SxS5
    
    @param  
    
    @retval  
**/
EFI_STATUS
SmmSxHandler    (
    IN EFI_HANDLE                   DispatchHandle,
    IN EFI_SMM_SX_REGISTER_CONTEXT  *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    switch(Context->Type){
        case SxS1:
            OEM_S1_Handler();
            break;
            
        case SxS3:
            OEM_S3_Handler();
            break;
            
        case SxS4:
            OEM_S4_Handler();
            break;
            
        case SxS5:
            OEM_S5_Handler();
            break;
            
        default:
            break;
    }
    
    return Status;
}
 
/**
    Procedure:   PowerButtonActivated
    Description: Power Button
    
    @param  [in] EFI_HANDLE                               DispatchHandle,
    @param  [in] EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT    *DispatchContext
    
    @retval  
**/
EFI_STATUS
PowerButtonActivated(
    IN EFI_HANDLE                               DispatchHandle,
    IN EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT    *DispatchContext
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] PowerButtonActivated \n"));
    DeleteAmiCapsuleUpdateOnEspVar();
    return Status;
}
 
/**
    Procedure:   InSmmFunction
    Description: This function is called from SMM during SMM registration.
    
    @param   EFI_HANDLE   ImageHandle
    @param   EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
**/
EFI_STATUS 
InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      Handle;
    UINTN                           Index;
    EFI_SMM_SX_DISPATCH2_PROTOCOL   *pSxDispatch;
    EFI_SMM_SX_REGISTER_CONTEXT     DispatchContext;
    EFI_SMM_POWER_BUTTON_DISPATCH2_PROTOCOL  *pPowerButton;
    EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT   PowerButtonContext = {EfiPowerButtonEntry};
    
    
    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol(&gEfiSmmSxDispatch2ProtocolGuid, NULL, &pSxDispatch);
    
    if (!EFI_ERROR(Status)) {
        for(Index=SxS1; Index<=SxS5; Index++) {
            if(Index == SxS2) continue;
            DispatchContext.Type = Index;
            DispatchContext.Phase = SxEntry;
            Status = pSxDispatch->Register(pSxDispatch, (EFI_SMM_HANDLER_ENTRY_POINT2)SmmSxHandler, &DispatchContext, &Handle);
        }
    }
    
    //register Powerbutton smi
    Status = pSmst->SmmLocateProtocol(
        &gEfiSmmPowerButtonDispatch2ProtocolGuid,
        NULL,
        &pPowerButton
    );
    
    if (!EFI_ERROR(Status)) {
        Status = pPowerButton->Register(
                        pPowerButton,
                        (EFI_SMM_HANDLER_ENTRY_POINT2)PowerButtonActivated,
                        &PowerButtonContext,
                        &Handle);
    }
    
	return Status;
}
 
/**
    Procedure:   AfuCapsuleOnDiskSmmEntryPoint
    Description: Entry point
    
    @param   EFI_HANDLE   ImageHandle
    @param   EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
**/
EFI_STATUS
AfuCapsuleOnDiskSmmEntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    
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
