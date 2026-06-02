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
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\DeleteUefiCaFromDb\DeleteUefiCaFromDb.c  $
//
// 1. 2014/11/20 11:11:11 $
//   Initial Version.
//      
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DeleteUefiCaFromDb.c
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
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol\BootManagerPolicy.h>
#include <Library\LEMBSPLib.h>
#include <Protocol\AmiDeviceGuardApi.h>
#include <Include\LEMFastBoot.h>
#include "DeviceGuardProtocolOverride.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gAmiDeviceGuardSecBootApiGuid;
extern EFI_GUID gAmiBdsConnectDriversProtocolGuid;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
UINT8                       TsePhaseModifyDbAction = LEM_DO_NOT_MODIFY_DB;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
     Procedure:   SetDefaultUefiCaInDbVar
     Description: 
     
     @param  IN UINT8  Present
     
     @retval  
**/
void
SetDefaultUefiCaInDbVar(
  IN UINT8  Present
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    UINT32                      Attributes = VARATTRIBUTES_BS_RS;
    DEFAULT_UEFI_CA_PRESENT     Data;
    
    Data.Present = Present;
    
    VarSize = sizeof(DEFAULT_UEFI_CA_PRESENT);
    Status = pRS->SetVariable(DefaultUefiCaInDbVarName, &gLenovoGlobalVariableGuid, Attributes, VarSize, &Data);
    
    return;
}
 
/**
     Procedure:   GetLEMModifyDbActionVar
     Description: 
     
     @param  IN UINT8  *LEMModifyDbAction
     
     @retval     
**/
void
GetLEMModifyDbActionVar(
  IN UINT8  *LEMModifyDbAction
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(LEMModifyDbActionVarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, LEMModifyDbAction);
    if(EFI_ERROR(Status)) *LEMModifyDbAction = LEM_DO_NOT_MODIFY_DB;
    
    return;
}

/**
     Procedure:   SetLEMModifyDbActionVar
     Description: 
     
     @param  IN UINT8  LEMModifyDbAction
     
     @retval  
**/
void
SetLEMModifyDbActionVar(
  IN UINT8  LEMModifyDbAction
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    UINT32                      Attributes = VARATTRIBUTES_NV_BS_RS;
    
    
    VarSize = sizeof(UINT8);
    Status = pRS->SetVariable(LEMModifyDbActionVarName, &gLenovoGlobalVariableGuid, Attributes, VarSize, &LEMModifyDbAction);
    
    return;
}

/**
     Procedure:   AddUefiCaToDbInDxePhase
     Description: 
     
     @param IN AMI_DEVICEGUARD_SECBOOT_PROTOCOL *gDeviceGuardSecbootAPI
     
     @retval  EFI_STATUS
**/
EFI_STATUS
AddUefiCaToDbInDxePhase(
    IN AMI_DEVICEGUARD_SECBOOT_PROTOCOL *gDeviceGuardSecbootAPI
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  Status1 = EFI_SUCCESS;
    static EFI_GUID             gSysAccessGuid = SYSTEM_ACCESS_GUID;
    UINTN                       VariableSize;
    SYSTEM_ACCESS               OrgSystemAccessVar = {SYSTEM_PASSWORD_USER};
    SYSTEM_ACCESS               SystemAccessVar = {SYSTEM_PASSWORD_USER};
    UINT32                      Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WindowsGuard] AddUefiCaToDbInDxePhase entry \n"));
    
    VariableSize = sizeof(SYSTEM_ACCESS);
    Status1 = pRS->GetVariable(L"SystemAccess", &gSysAccessGuid, &Attributes, &VariableSize, &SystemAccessVar);
    if(!EFI_ERROR(Status1)){
        MemCpy (&OrgSystemAccessVar, &SystemAccessVar, sizeof(SYSTEM_ACCESS));
    }else{
        Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    }
    
    SystemAccessVar.Access = SYSTEM_PASSWORD_ADMIN;
    VariableSize = sizeof(SYSTEM_ACCESS);
    Status = pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, VariableSize, &SystemAccessVar);
    
    Status = gDeviceGuardSecbootAPI->AddUefiCaToDb(gDeviceGuardSecbootAPI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  AddUefiCaToDb = %r \n",Status));
    
    SetLEMModifyDbActionVar(LEM_ADD_UEFI_CA_TO_DB);
    
    VariableSize = sizeof(SYSTEM_ACCESS);
    if(!EFI_ERROR(Status1)){
        pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, VariableSize, &OrgSystemAccessVar);
    }else{
        pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, 0, NULL);
    }
    
    return Status;
}
 
/**
     Procedure:   DeleteUefiCaFromDbInTsePhase
     Description: 
     
     @param     IN EFI_EVENT    Event,
                IN VOID         *Context
     
     @retval  
**/
VOID
DeleteUefiCaFromDbInTsePhase (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  Status1 = EFI_SUCCESS;
    AMI_DEVICEGUARD_SECBOOT_PROTOCOL    *gDeviceGuardSecbootAPI = NULL;
    EFI_STATUS                  IsUefiCaInDb = EFI_SUCCESS;
    static EFI_GUID                    gSysAccessGuid = SYSTEM_ACCESS_GUID;
    UINTN                       VariableSize;
    SYSTEM_ACCESS               OrgSystemAccessVar = {SYSTEM_PASSWORD_USER};
    SYSTEM_ACCESS               SystemAccessVar = {SYSTEM_PASSWORD_USER};
    UINT32                      Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WindowsGuard] DeleteUefiCaFromDbInTsePhase entry \n"));
    
    if(Event) pBS->CloseEvent(Event);
    
    if(TsePhaseModifyDbAction != LEM_DELETE_UEFI_CA_FROM_DB) return;
    
    Status = pBS->LocateProtocol(&gAmiDeviceGuardSecBootApiGuid, NULL, &gDeviceGuardSecbootAPI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gAmiDeviceGuardSecBootApiGuid = %r \n",Status));
    if(EFI_ERROR(Status)) return;
    
    IsUefiCaInDb = gDeviceGuardSecbootAPI->IsUefiCaInDb(gDeviceGuardSecbootAPI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsUefiCaInDb = %r \n",IsUefiCaInDb));
    if(IsUefiCaInDb != EFI_SUCCESS)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  UefiCa not in Db \n"));
        return;
    }
    
    VariableSize = sizeof(SYSTEM_ACCESS);
    Status1 = pRS->GetVariable(L"SystemAccess", &gSysAccessGuid, &Attributes, &VariableSize, &SystemAccessVar);
    
    if(!EFI_ERROR(Status1)){
        MemCpy (&OrgSystemAccessVar, &SystemAccessVar, sizeof(SYSTEM_ACCESS));
    }else{
        Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    }
    
    SystemAccessVar.Access = SYSTEM_PASSWORD_ADMIN;
    VariableSize = sizeof(SYSTEM_ACCESS);
    Status = pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, VariableSize, &SystemAccessVar);
    
    Status = gDeviceGuardSecbootAPI->DeleteUefiCaFromDb(gDeviceGuardSecbootAPI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  DeleteUefiCaFromDb = %r \n",Status));
    
    SetLEMModifyDbActionVar(LEM_DELETE_UEFI_CA_FROM_DB);
    
    VariableSize = sizeof(SYSTEM_ACCESS);
    if(!EFI_ERROR(Status1)){
        Status = pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, VariableSize, &OrgSystemAccessVar);
    }else{
        pRS->SetVariable(L"SystemAccess", &gSysAccessGuid, Attributes, 0, NULL);
    }
    
    return;
}
 
/**
     Procedure:   CheckUefiCaInDbStatus
     Description: 
     
     @param     IN EFI_EVENT    Event,
                IN VOID         *Context
     
     @retval  
**/
VOID
CheckUefiCaInDbStatus (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData = {0};
    UINT32                      Attributes = 0;
    AMI_DEVICEGUARD_SECBOOT_PROTOCOL    *gDeviceGuardSecbootAPI = NULL;
    EFI_STATUS                  IsUefiCaInDb = EFI_SUCCESS;
    UINT8                       Last3rdPartyUEFICA = 0;
    UINT8                       Current3rdPartyUEFICA = 0;
    UINT8                       LastModifyDbAction = LEM_DO_NOT_MODIFY_DB;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WindowsGuard] CheckUefiCaInDbStatus entry \n"));
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol(&gAmiDeviceGuardSecBootApiGuid, NULL, &gDeviceGuardSecbootAPI);
    if(EFI_ERROR(Status)) return;
    
    IsUefiCaInDb = gDeviceGuardSecbootAPI->IsUefiCaInDb(gDeviceGuardSecbootAPI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsUefiCaInDb = %r \n",IsUefiCaInDb));
    
    GetLEMModifyDbActionVar(&LastModifyDbAction);
    LEM_DEBUG (( DEBUG_VERBOSE , "  LastModifyDbAction = %x \n",LastModifyDbAction));
    
    if(IsUefiCaInDb != EFI_SUCCESS && LastModifyDbAction != LEM_DELETE_UEFI_CA_FROM_DB) {
        SetDefaultUefiCaInDbVar(0);
        return;
    }else{
        SetDefaultUefiCaInDbVar(1);
    }
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &gSetupGuid, &Attributes, &VarSize, &SetupData);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Get Setup Variable = %r \n",Status));
    if(EFI_ERROR(Status)) return;
    
    Current3rdPartyUEFICA = SetupData.Allow3rdPartyUEFICA;
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(Last3rdPartyUEFICAVar, &gLenovoGlobalVariableGuid, NULL, &VarSize, &Last3rdPartyUEFICA);
    LEM_DEBUG (( DEBUG_VERBOSE , " Get Last3rdPartyUEFICAVar = %r \n",Status));
    if(Status == EFI_NOT_FOUND){
        Last3rdPartyUEFICA = Current3rdPartyUEFICA;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(Last3rdPartyUEFICAVar, &gLenovoGlobalVariableGuid, VARATTRIBUTES_NV_BS, VarSize, &Current3rdPartyUEFICA);
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "  Last3rdPartyUEFICA = %x, Current3rdPartyUEFICA = %x \n",Last3rdPartyUEFICA, Current3rdPartyUEFICA));
    
    if(Current3rdPartyUEFICA != Last3rdPartyUEFICA){
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(Last3rdPartyUEFICAVar, &gLenovoGlobalVariableGuid, VARATTRIBUTES_NV_BS, VarSize, &Current3rdPartyUEFICA);
    }
    
    switch(Current3rdPartyUEFICA){
    case 1:/*Enabled*/
        if(IsUefiCaInDb != EFI_SUCCESS){
            if((Current3rdPartyUEFICA != Last3rdPartyUEFICA) || (LastModifyDbAction == LEM_DELETE_UEFI_CA_FROM_DB)){
                //Status = gDeviceGuardSecbootAPI->AddUefiCaToDb(gDeviceGuardSecbootAPI);
                Status = AddUefiCaToDbInDxePhase(gDeviceGuardSecbootAPI);
            }
        }
        break;
        
    case 0:/*Disabled*/
        //add uefi ca to db or external vga will no display
        if(IsUefiCaInDb != EFI_SUCCESS) Status = AddUefiCaToDbInDxePhase(gDeviceGuardSecbootAPI);
        TsePhaseModifyDbAction = LEM_DELETE_UEFI_CA_FROM_DB;
        break;
        
    default:
        break;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WindowsGuard] CheckUefiCaInDbStatus exit, TsePhaseModifyDbAction = %x \n",TsePhaseModifyDbAction));
    
    return;
}
 
/**
     Procedure:   DeleteUefiCaFromDbEntryPoint
     Description: 
     
     @param  IN EFI_HANDLE       ImageHandle,
             IN EFI_SYSTEM_TABLE *SystemTable
     
     @retval  
**/
EFI_STATUS
DeleteUefiCaFromDbEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event;
    VOID                        *pRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WindowsGuard] DeleteUefiCaFromDbEntryPoint entry \n"));
    
    /**
    if it is fast boot, entery FastBootFlowList in BDS_CONTROL_FLOW.FastBootHook
    thus, BDS_CONTROL_FLOW.SignalConnectDriversEvent will always execute
    **/
    Status = RegisterProtocolCallback(
            &gAmiBdsConnectDriversProtocolGuid, CheckUefiCaInDbStatus,
            NULL, &Event, &pRegistration
        );
    LEM_DEBUG (( DEBUG_VERBOSE , " Register gAmiBdsConnectDriversProtocolGuid %r \n",Status));
    
    Status = RegisterProtocolCallback(
            &gEfiBootManagerPolicyProtocolGuid, DeleteUefiCaFromDbInTsePhase,
            NULL, &Event, &pRegistration
        );
    LEM_DEBUG (( DEBUG_VERBOSE , " Register gEfiBootManagerPolicyProtocolGuid %r \n",Status));
    
    //fast boot
    Status = RegisterProtocolCallback(
            &gLEMFastbootBeforeTseHandshakeGuid, DeleteUefiCaFromDbInTsePhase,
            NULL, &Event, &pRegistration
        );
    LEM_DEBUG (( DEBUG_VERBOSE , " Register gLEMFastbootBeforeTseHandshakeGuid %r \n",Status));
    
    return EFI_SUCCESS;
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
