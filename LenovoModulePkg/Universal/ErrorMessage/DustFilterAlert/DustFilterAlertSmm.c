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
#include <AmiDxeLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\Variable.h>
#include <Protocol\SmmSxDispatch2.h>
#include <Protocol\SmmPowerButtonDispatch2.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library\LEMNvramLib.h>
#include <Protocol\SmmSwDispatch2.h>

void UpdateDustFilterAlertLastTimeVar(EFI_TIME   *CurrentTime);
void UpdateDustFilterAlertTotalTimeVar(EFI_TIME   *CurrentTime);

/**
    Procedure:    DustFilterAlertFunctionSupported
    Description:  Whether Dust Filter Alert Function supported
        
    @param EFI_TIME   *CurrentTime
    
    @retval BOOLEAN
    
**/
BOOLEAN
DustFilterAlertFunctionSupported()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            gSetupGuid = SETUP_GUID; 
    SETUP_DATA          SetupData;
    UINTN               VarSize = 0;
    AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;
    
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl != NULL) NvramControl->ShowBootTimeVariables(TRUE);
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", &gSetupGuid, NULL, &VarSize, &SetupData );
    
    if(NvramControl != NULL) NvramControl->ShowBootTimeVariables(FALSE);

    if(EFI_ERROR(Status)) return FALSE;
    if(SetupData.DustFilterAlter) return TRUE;
    return FALSE;
}

/**
    Procedure:    SyncDustFilterAlertVariables
    Description:  Sync Dust Filter Alert related variables
        
    @param[in]VOID
    
    @retval VOID
    
**/
void
SyncDustFilterAlertVariables()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_TIME            CurrentTime = {0};
    
#if DUST_FILTER_ALERT_TIME_COLLECT_TYPE == 2
    Status = pRS->GetTime(&CurrentTime, NULL);
    if(EFI_ERROR(Status)) return;
    
    if(DustFilterAlertFunctionSupported())
        UpdateDustFilterAlertTotalTimeVar(&CurrentTime);
#endif
    
    return;
}

/**
    Procedure:    SmmSxHandler
    Description:  SxS1~SxS5
        
    @param[in]EFI_HANDLE                   DispatchHandle,
    @param[in]EFI_SMM_SX_REGISTER_CONTEXT  *Context
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmSxHandler    (
    IN EFI_HANDLE                   DispatchHandle,
    IN EFI_SMM_SX_REGISTER_CONTEXT  *Context
)
{

	switch(Context->Type){
    	case SxS1:
    		break;
    		
        case SxS3:
        case SxS4:
    	case SxS5:
    	    SyncDustFilterAlertVariables();
    		break;
    		
        default :
            break;
	}

    return	EFI_SUCCESS;
}

/**
    Procedure:    PowerButtonActivated
    Description:  Power Button
        
    @param[in]EFI_HANDLE                   DispatchHandle,
    @param[in]EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT    *DispatchContext
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
PowerButtonActivated(
    IN EFI_HANDLE                               DispatchHandle,
    IN EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT    *DispatchContext
    )
{
    SyncDustFilterAlertVariables();
    return	EFI_SUCCESS;
}

/**
    Procedure:    DustFilterAlertSwSmiHandler
    Description:  Dust Filter Alert SMI Handle SMI Handler
        
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DustFilterAlertSwSmiHandler(
        IN  EFI_HANDLE       DispatchHandle,
        IN  CONST VOID       *DispatchContext OPTIONAL,
        IN  OUT VOID         *CommBuffer OPTIONAL,
        IN  OUT UINTN        *CommBufferSize OPTIONAL
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_TIME            CurrentTime = {0};

#if DUST_FILTER_ALERT_TIME_COLLECT_TYPE == 2
    Status = pRS->GetTime(&CurrentTime, NULL);
    if(EFI_ERROR(Status)) return Status;
    
    if(DustFilterAlertFunctionSupported())
        UpdateDustFilterAlertLastTimeVar(&CurrentTime);
#endif
    
    return EFI_SUCCESS;
}

/**
    Procedure:    InSmmFunction
    Description:  This function is called from SMM during SMM registration.
        
    @param[in]EFI_HANDLE ImageHandle
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle;
    UINTN                       Index;
    EFI_SMM_SX_DISPATCH2_PROTOCOL    *pSxDispatch;
    EFI_SMM_SX_REGISTER_CONTEXT     DispatchContext;
    
    EFI_SMM_POWER_BUTTON_DISPATCH2_PROTOCOL  *pPowerButton;
    EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT   PowerButtonContext = {EfiPowerButtonEntry};

    EFI_SMM_SW_DISPATCH2_PROTOCOL    *pSwDispatch = NULL;
    EFI_SMM_SW_REGISTER_CONTEXT      SwContext;
    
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
    
    //register Powerbutton smi!!!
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
    
    Status = pSmst->SmmLocateProtocol( \
                        &gEfiSmmSwDispatch2ProtocolGuid, NULL, &pSwDispatch);
    if (!EFI_ERROR(Status)) { 
        //register Swsmi
        SwContext.SwSmiInputValue = DUST_FILTER_ALERT_SMI_VALUE;
        
        Status = pSwDispatch->Register(
                            pSwDispatch,
                            DustFilterAlertSwSmiHandler,
                            &SwContext,
                            &Handle
                            );
    }
    
	return Status;
}

/**
    Procedure:    DustFilterAlertSmm_EntryPoint
    Description:  Entry point for Entry point DustFilterAlert Smm phase
        
    @param[in]EFI_HANDLE ImageHandle
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DustFilterAlertSmm_EntryPoint(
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
