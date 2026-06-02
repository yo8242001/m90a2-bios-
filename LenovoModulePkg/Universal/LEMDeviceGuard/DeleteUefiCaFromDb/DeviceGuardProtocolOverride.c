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
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\DeleteUefiCaFromDb\DeviceGuardProtocolOverride.c  $
//
// 1. 2014/11/20 11:11:11 $
//   Initial Version.
//      
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DeviceGuardProtocolOverride.c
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
#include <Protocol\AmiDeviceGuardApi.h>
#include "DeviceGuardProtocolOverride.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gAmiDeviceGuardSecBootApiGuid;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
AMI_DEVICEGUARD_SECBOOT_RESET_DB_TO_DEFAULT OrgResetDbToDefault;
AMI_DEVICEGUARD_SECBOOT_DEL_UEFI_CA_FROM_DB OrgDeleteUefiCaFromDb;
AMI_DEVICEGUARD_SECBOOT_ADD_UEFI_CA_TO_DB OrgAddUefiCaToDb;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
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
  Reset the content of all UEFI Secure Boot key databases (PK, KEK, DB, DBX) to their default values

  @retval     Status
**/
EFI_STATUS EFIAPI
ResetDbToDefaultOverride (
    IN CONST AMI_DEVICEGUARD_SECBOOT_PROTOCOL *This
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    Status = OrgResetDbToDefault(This);
    if(EFI_ERROR(Status)) return Status;
    
    SetLEMModifyDbActionVar(LEM_ADD_UEFI_CA_TO_DB);
    
    return Status;
}

/**
  Delete 'Microsoft Corporation UEFI CA 2011' Certificate from Authorized Signature Database db.

  @retval     Status
**/
EFI_STATUS EFIAPI
DeleteUefiCaFromDbOverride( 
    IN CONST AMI_DEVICEGUARD_SECBOOT_PROTOCOL *This
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    Status = OrgDeleteUefiCaFromDb(This);
    if(EFI_ERROR(Status)) return Status;
    
    SetLEMModifyDbActionVar(LEM_DELETE_UEFI_CA_FROM_DB);
    
    return Status;
}

/**
  Add 'Microsoft Corporation UEFI CA 2011' Certificate to Authorized Signature Database db.

  @retval     Status
**/
EFI_STATUS EFIAPI
AddUefiCaToDbOverride( 
    IN CONST AMI_DEVICEGUARD_SECBOOT_PROTOCOL *This
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    Status = OrgAddUefiCaToDb(This);
    if(EFI_ERROR(Status)) return Status;
    
    SetLEMModifyDbActionVar(LEM_ADD_UEFI_CA_TO_DB);
    
    return Status;
}
 
/**
     Procedure:   DeviceGuardProtocolOverride
     Description: 
     
     @param IN EFI_EVENT    Event,
            IN VOID         *Context
     
     @retval  
**/
VOID DeviceGuardProtocolOverride (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_DEVICEGUARD_SECBOOT_PROTOCOL    *gDeviceGuardSecbootAPI = NULL;
    
    
    pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol (&gAmiDeviceGuardSecBootApiGuid, NULL, &gDeviceGuardSecbootAPI);
    if(EFI_ERROR(Status)) return;
    
    OrgResetDbToDefault = gDeviceGuardSecbootAPI->ResetDbToDefault;
    OrgDeleteUefiCaFromDb = gDeviceGuardSecbootAPI->DeleteUefiCaFromDb;
    OrgAddUefiCaToDb = gDeviceGuardSecbootAPI->AddUefiCaToDb;
    
    gDeviceGuardSecbootAPI->ResetDbToDefault = ResetDbToDefaultOverride;
    gDeviceGuardSecbootAPI->DeleteUefiCaFromDb = DeleteUefiCaFromDbOverride;
    gDeviceGuardSecbootAPI->AddUefiCaToDb = AddUefiCaToDbOverride;
    
    return;
}

/**
     Procedure:   DeviceGuardProtocolOverrideEntryPoint
     Description: 
     
     @param IN EFI_HANDLE       ImageHandle,
            IN EFI_SYSTEM_TABLE *SystemTable
     
     @retval  EFI_STATUS
**/
EFI_STATUS
DeviceGuardProtocolOverrideEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   gEfiEvent;
    VOID                        *gRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RegisterProtocolCallback(
        &gAmiDeviceGuardSecBootApiGuid,
        DeviceGuardProtocolOverride,
        NULL, &gEfiEvent, &gRegistration
    );
    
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
