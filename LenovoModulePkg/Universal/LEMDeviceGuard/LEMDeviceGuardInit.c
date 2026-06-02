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
//
// $Header: LenovoPkg\Universal\LEMDeviceGuard\DeviceGuardOEMPorting.c
//
//******************************************************************************
// Revision History
// ----------------
//
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "Build\LEMDeviceGuardElinks.h"


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
#endif

EFI_GUID gBdsAllDriversConnectedProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;

typedef BOOLEAN (HOOK_LEM_DEVICE_GUARD_SUPPORTED)(
);
extern HOOK_LEM_DEVICE_GUARD_SUPPORTED LEM_DEVICE_GUARD_SUPPORTED_LIST EndOfLEMDeviceGuardSupportedHook;
HOOK_LEM_DEVICE_GUARD_SUPPORTED* LEMDeviceGuardSupportedHookList[] =
    {LEM_DEVICE_GUARD_SUPPORTED_LIST NULL};
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
     Procedure:   IsLEMDeviceGuardSupported
     Description: Is SETUP_DATA.LEMDeviceGuard Supported ?
     
     @param  
     
     @retval  BOOLEAN
**/
BOOLEAN
IsLEMDeviceGuardSupported(
)
{
    BOOLEAN                     Result = FALSE;
    UINTN                       i;
    
    for(i=0; LEMDeviceGuardSupportedHookList[i] && (Result == FALSE); i++)
        Result = LEMDeviceGuardSupportedHookList[i]();
    
    return Result;
}
 
/**
     Procedure:   LEMDeviceGuardInitCallback
     Description: when BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID ,
                  Update LEM Device Guard related Var
     
     @param  IN EFI_EVENT    Event,
     @param  IN VOID         *Context
     
     @retval   
**/
VOID LEMDeviceGuardInitCallback(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    pSetupGuid = SETUP_GUID;
    UINTN                       VarSize = 0;
    SETUP_DATA                  SetupData;
    UINT32                      Attributes = 0;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    UINT8                       LEMDeviceGuardSupported;
    
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, &Attributes, &VarSize, &SetupData);
    if(EFI_ERROR(Status)) return;
    
    if(IsLEMDeviceGuardSupported()) LEMDeviceGuardSupported = 0x1;
    else LEMDeviceGuardSupported = 0x0;
    
    //NOTE2: Device guard should be disabled and hidden when Virtualization Extensions and IOMMU feature are not supported. 
    if(SetupData.LEMDeviceGuard && (!LEMDeviceGuardSupported)){
        SetupData.LEMDeviceGuard = 0;
        Status = pRS->SetVariable(L"Setup", &pSetupGuid, Attributes, sizeof(SETUP_DATA), &SetupData);
    }
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMDeviceGuardSupported, sizeof(UINT8), &LEMDeviceGuardSupported);
    }
    
    return;
}
 
/**
     Procedure:   LEMDeviceGuardInitEntryPoint
     Description: Main entry point check whether LEM Device Guard function supported
     
     @param  IN EFI_HANDLE        ImageHandle,
     @param  IN EFI_SYSTEM_TABLE  *SystemTable
     
     @retval  EFI_STATUS
**/
EFI_STATUS
LEMDeviceGuardInitEntryPoint(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    VOID                    *pRegistration;
    EFI_EVENT               pEvent;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = RegisterProtocolCallback(
            &gBdsAllDriversConnectedProtocolGuid,
            LEMDeviceGuardInitCallback,
            NULL, &pEvent, &pRegistration
    );
    
    return Status;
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
