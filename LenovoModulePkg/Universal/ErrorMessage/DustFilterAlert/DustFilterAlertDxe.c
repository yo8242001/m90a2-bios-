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

//******************************************************************************
// $Header:\LenovoPkg\Universal\ErrorMessage\DustFilterAlert\DustFilterAlertDxe.c  2014/11/14 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2014/11/14 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\DustFilterAlert\DustFilterAlertDxe.c $
//
// 1. 2014/11/14 11:00:11 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DustFilterAlertDxe.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMErrorMessage.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID        gEfiErrorStringTableProtocolGuid = EFI_ERROR_STRING_TABLE_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
void UpdateDustFilterAlertLastTimeVar(EFI_TIME   *CurrentTime);
void UpdateDustFilterAlertTotalTimeVar(EFI_TIME   *CurrentTime);
void CountDustFilterAlertTotalTimeIncludeG3(EFI_TIME   *CurrentTime);

/**
    Procedure:    ClearDustFilterAlertVar
    Description:  Clear TotalBootTime & LastBootTime Variable
        
    @param[in]VOID
    
    @retval VOID
    
**/
void
ClearDustFilterAlertVar()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize = 0;
    UINT32              Attributes = 0;
    UINT64              TotalTime = 0;
    EFI_TIME            LastTime;
    
    VarSize = sizeof(UINT64);
    Status = pRS->GetVariable(DustFilterAlertTotalTimeVarName,
                     &gLenovoGlobalSmiFlashSaveVarGuid,
                     &Attributes,
                     &VarSize,
                     &TotalTime
                   ); 
    if(!EFI_ERROR(Status)){
        //Clear Variable
        Status = pRS->SetVariable(DustFilterAlertTotalTimeVarName,
                &gLenovoGlobalSmiFlashSaveVarGuid,
                Attributes,
                0,
                &TotalTime
              );
    }
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    &Attributes,
                    &VarSize,
                    &LastTime
                  );
    if(!EFI_ERROR(Status)){
        //Clear Variable
        Status = pRS->SetVariable(DustFilterAlertLastTimeVarName,
                &gLenovoGlobalSmiFlashSaveVarGuid,
                Attributes,
                0,
                &LastTime
              );
    }
    
    return;
}

/**
    Procedure:    DustFilterAlertLastTimeVarExist
    Description:  Check if Last Time Var Exist
        
    @param[in]VOID
    
    @retval VOID
    
**/
BOOLEAN
DustFilterAlertLastTimeVarExist()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attributes = 0;
    UINTN               VarSize = 0;
    EFI_TIME            CurrentTime;
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            &Attributes,
            &VarSize,
            &CurrentTime
          );
    if(!EFI_ERROR(Status)) return TRUE;
    
    return FALSE;
}

/**
    Procedure:    DustFilterAlertErrorOccured
    Description:  Check whether Dust Filter Alert Error Occured
        
    @param[in]VOID
    
    @retval BOOLEAN
    
**/
BOOLEAN
DustFilterAlertErrorOccured()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize = 0;
    UINT32              Attributes = 0;
    UINT64              TotalTime = 0;
    
    VarSize = sizeof(UINT64);
    Status = pRS->GetVariable(DustFilterAlertTotalTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            &Attributes,
            &VarSize,
            &TotalTime
          );
    if(EFI_ERROR(Status)) return FALSE;
    
    if((TotalTime / ( 1/*Hour*/* 60/*Minute*/ * 60/*Second*/ )) >= Dust_Filter_Alert_Max_Time/*Hour*/) return TRUE;
    else return FALSE;
}

/**
    Procedure:    ProgramErrorStringTable
    Description:  Event to Program mErrorStringTable[] in ErrorMessage.c 
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID ProgramErrorStringTable(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    LENOVO_ERROR_STRING_TABLE_PROTOCOL      *gLenovoErrorStringTableProtocol = NULL;
    BOOLEAN         ErrorPresence = FALSE;
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol(&gEfiErrorStringTableProtocolGuid, NULL, &gLenovoErrorStringTableProtocol);
    if(EFI_ERROR(Status) || (gLenovoErrorStringTableProtocol == NULL) ) return;
    
    gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x00AA, TRUE, &ErrorPresence);     //Get ErrorPresence
    if(!ErrorPresence){  //ErrorPresence is FALSE
        ErrorPresence = TRUE;
        gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x00AA, FALSE, &ErrorPresence);    //Set ErrorPresence
    }
    
    return;
}

/**
    Procedure:    DustFilterAlertDxeMain
    Description:  DustFilterAlertDxe Main
        
    @param[in]VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DustFilterAlertDxeMain()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            gSetupGuid = SETUP_GUID; 
    SETUP_DATA          SetupData;
    UINTN               VarSize = 0;
    DUST_FILTER_ALERT_SUPPORTED DustFilterAlertSupported;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    EFI_TIME            CurrentTime;
    BOOLEAN             LastIsWarmReset = FALSE;
    EFI_EVENT           Event;
    VOID                *Registration;
    
    
    VarSize = sizeof(DUST_FILTER_ALERT_SUPPORTED);
    DustFilterAlertSupported.Supported = 1;
    Status = pRS->SetVariable(DustFilterAlertSupportedVarName,
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                VarSize,
                &DustFilterAlertSupported
              );
    
    //if Setup item DustFilterAlter is Disabled
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", &gSetupGuid, NULL, &VarSize, &SetupData );
    if(EFI_ERROR(Status)) return Status;
    
    if(!SetupData.DustFilterAlter){
        ClearDustFilterAlertVar();
        return EFI_UNSUPPORTED;
    }
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(PostFlagProtocol, LastIsWarmReset, sizeof(BOOLEAN), &LastIsWarmReset);
    }
    
    Status = pRS->GetTime(&CurrentTime, NULL);
    if(EFI_ERROR(Status)) return Status;
    
    if(!DustFilterAlertLastTimeVarExist())
        UpdateDustFilterAlertLastTimeVar(&CurrentTime);    //Init
    
#if DUST_FILTER_ALERT_TIME_COLLECT_TYPE == 1
    CountDustFilterAlertTotalTimeIncludeG3(&CurrentTime);
#endif
    
#if DUST_FILTER_ALERT_TIME_COLLECT_TYPE == 2
    if(LastIsWarmReset){
        UpdateDustFilterAlertTotalTimeVar(&CurrentTime);
    }
    UpdateDustFilterAlertLastTimeVar(&CurrentTime); //Update
#endif
    
    if(DustFilterAlertErrorOccured()){
        Status = RegisterProtocolCallback(
                &gEfiErrorStringTableProtocolGuid,
                ProgramErrorStringTable,
                NULL, &Event, &Registration
            );
    }
    
    return EFI_SUCCESS;
}

/**
    Procedure:    DustFilterAlertDxeEntryPoint
    Description:  Entry point DustFilterAlert Dxe phase
        
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DustFilterAlertDxeEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = DustFilterAlertDxeMain();
    
    return Status;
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
