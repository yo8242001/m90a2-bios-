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
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintDriver.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintDriver.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FingerPrintDriver.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <FingerPrintVar.h>
#include <Protocol\DriverBinding.h>
#include <Protocol\ComponentName2.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include "FingerPrintDriver.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_COMPONENT_NAME2_PROTOCOL gFingerPrintDriverName;
extern EFI_STATUS DisplayAuthenticationMessage();
extern EFI_STATUS FingerPrintAuthenticate();
extern EFI_STATUS SavePasswordToFingerPrint(
  IN  UINT32 PBAPasswordID,
  IN  UINT32 Length,
  IN  UINT8  *Password
);
extern VOID ClearFingerPrintCriticalBuffer();
extern EFI_STATUS LinkSystemPasswordUI();

extern
EFI_STATUS 
FingerPrintSecurityUnlockStorage(
  IN  PASSWORD_POST_STATUS PostStatus,
  IN  UINT8   PrintedPortNum,
  IN  LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity,
  IN  UINT8   *Serial_Number_10,
  IN  UINT8   Hdd_Password_Rev_92
);

VOID
InitFPHDPMap(
);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_DRIVER_BINDING_PROTOCOL gFingerPrintDriverBinding = {
  FingerPrintSupported,
  FingerPrintStart,
  FingerPrintStop,
  FINGER_PRINT_BINDING_DRIVER_VERSION,  // Version
  NULL,                                 // ImageHandle
  NULL                                  // DriverBindingHandle
};

LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol = NULL;
FINGER_PRINT_PBA_PROTOCOL   *gFingerPrintPBAProtocol = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  FingerPrintSupported
    Description:   
    Referrals: OpenProtocol CloseProtocol 
    
    @param[in] EFI_DRIVER_BINDING_PROTOCOL    *This,
    @param[in] EFI_HANDLE                     Controller,
    @param[in] EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
    
    @retval EFI_STATUS
**/
EFI_STATUS 
FingerPrintSupported(
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     Controller,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       HandleCount = 0;
    SETUP_DATA  SetupData;
    UINTN       SetupDataSize = sizeof(SETUP_DATA);
    EFI_GUID    gSetupGuid = SETUP_GUID;
    EFI_HANDLE  *HandleBuffer = NULL;
    FINGER_PRINT_PBA_PROTOCOL  *FingerPrintPBAProtocol = NULL;
    
    // Locate Handles for the Lenovo FingerPrint PBA Protocol
    Status = pBS->LocateHandleBuffer (
                    ByProtocol,
                    &gLenovoFingerPrintPBAProtocolGuid,
                    NULL,
                    &HandleCount,
                    &HandleBuffer
                    );
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->OpenProtocol(Controller,  
                               &gLenovoFingerPrintPBAProtocolGuid,
                               &FingerPrintPBAProtocol,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_BY_DRIVER 
                               );
    if (EFI_ERROR(Status)) return Status;
    
    pBS->CloseProtocol(Controller, &gLenovoFingerPrintPBAProtocolGuid, This->DriverBindingHandle, Controller);

    Status = pRS->GetVariable(L"Setup", &gSetupGuid,NULL, &SetupDataSize, &SetupData);
    if(!EFI_ERROR(Status) && (SetupData.FingerPrintEn==1)){  //enabled
        Status = EFI_SUCCESS;
    }
    else{
        Status = EFI_UNSUPPORTED;
    }
    
    pBS->FreePool(HandleBuffer);
    
    return Status;
}
 
/**
    Procedure:  FingerPrintStart
    Description:   
    
    @param[in] EFI_DRIVER_BINDING_PROTOCOL    *This,
    @param[in] EFI_HANDLE                     Controller,
    @param[in] EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
    
    @retval EFI_STATUS
**/
EFI_STATUS 
FingerPrintStart(
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     Controller,
    IN EFI_DEVICE_PATH_PROTOCOL       *RemainingDevicePath
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       TestLoop = 0;  
    UINTN       HandleCount = 0;
    UINT32      Count = 0xff;
    SETUP_DATA  SetupData;
    UINT32      SetupAttr = 0;
    UINTN       SetupDataSize = sizeof(SETUP_DATA);
    EFI_GUID    gSetupGuid = SETUP_GUID;
    EFI_HANDLE  *HandleBuffer = NULL;
    FINGER_PRINT_HDD_MAP       Map;
    FINGER_PRINT_VAR           FpVar;
    LENOVO_FP_PBA_PASSWORD     *PBAPassword = NULL;
    FINGER_PRINT_PBA_PROTOCOL  *FingerPrintPBAProtocol = NULL;
 
    
//LEM_D20150429_CZ_FPDriverImprove Start
    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid,NULL, &gFingerPrintProtocol);
    if(!EFI_ERROR(Status)) return Status;
//LEM_D20150429_CZ_FPDriverImprove End
    // Locate Handles for the Lenovo FingerPrint PBA Protocol
    Status = pBS->LocateHandleBuffer (
                    ByProtocol,
                    &gLenovoFingerPrintPBAProtocolGuid,
                    NULL,
                    &HandleCount,
                    &HandleBuffer
                    );
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->OpenProtocol(Controller,  
                               &gLenovoFingerPrintPBAProtocolGuid,
                               &FingerPrintPBAProtocol,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_BY_DRIVER 
                               );
    if (EFI_ERROR(Status)) return Status;
    
    //LEM_D20150403_SK_EIP211486 >>>
    Status = pBS->CloseProtocol(Controller, 
                                &gLenovoFingerPrintPBAProtocolGuid,
                                This->DriverBindingHandle, 
                                Controller);
    //LEM_D20150403_SK_EIP211486 <<<

    if(HandleCount!=1) {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Only 1 Finger Print KeyBoard is supported, currently the Count is %x\n", HandleCount));
        return Status;
    }
    
    Status = pBS->HandleProtocol (
                    HandleBuffer[0], 
                    &gLenovoFingerPrintPBAProtocolGuid, 
                    &gFingerPrintPBAProtocol
                    );
    if(EFI_ERROR(Status)) return Status;
    
    // set var Fpingerprint Present
    FpVar.Present = 1;
    Status = pRS->SetVariable(L"FingerprintVar",
                          &gLenovoGlobalVariableGuid,
                          EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                          sizeof(FINGER_PRINT_VAR),
                          &FpVar
                          );
    
    // check if user require to clear Fingerprint
    Status = pRS->GetVariable(L"Setup", &gSetupGuid, &SetupAttr, &SetupDataSize, &SetupData);
    if(!EFI_ERROR(Status) &&  ( SetupData.FingerPrintClear == 1)){ 
        Status = gFingerPrintPBAProtocol->Initialize(gFingerPrintPBAProtocol);        
        // reset FingerPrintClear
        SetupData.FingerPrintClear = 0;
        Status = pRS->SetVariable(L"Setup",
                              &gSetupGuid,
                              SetupAttr,
                              sizeof(SETUP_DATA),
                              &SetupData
                              );
        
        // delete FP_HDP_MAP
        Status = pRS->SetVariable(L"FP_HDP_MAP_VAR",
                              &gLenovoGlobalSmiFlashSaveVarGuid ,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              0,
                              &Map);
        
        return Status;
    }
        
    //try more times to get any Fingerprint in the Device
    for(TestLoop=0; TestLoop<11; TestLoop++){
        // REQ_QUERY_TEMPLATE
        Status = gFingerPrintPBAProtocol->Query (
                                gFingerPrintPBAProtocol,
                                &Count,
                                &PBAPassword
                                );
        if(PBAPassword){
            pBS->FreePool(PBAPassword);
            PBAPassword = NULL;
        }
        if ((Status != EFI_SUCCESS) || (Count == 0) )
        {
            Status = EFI_NOT_READY;
        }
        
        if (!EFI_ERROR(Status)||(Status == EFI_NOT_READY)) break;
    }
    if(EFI_ERROR(Status)) return Status;

    //
    // init and install FingerPrintProtocol
    //
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_FINGER_PRINT_PROTOCOL), &gFingerPrintProtocol);
    if(EFI_ERROR(Status)) return Status;
    MemSet( (VOID*)gFingerPrintProtocol, sizeof(LEM_FINGER_PRINT_PROTOCOL), 0x00);
    
    gFingerPrintProtocol->Signature = LENOVO_FINGER_PRINT_PROTOCOL_SIGNATURE;
    gFingerPrintProtocol->AuthenticateStatus = FP_SWIPE_ACCESS_DENIED;
    gFingerPrintProtocol->DisplayAuthenticationMessage = DisplayAuthenticationMessage;
    gFingerPrintProtocol->FingerPrintAuthenticate = FingerPrintAuthenticate;
    gFingerPrintProtocol->SavePasswordToFingerPrint = SavePasswordToFingerPrint;
    gFingerPrintProtocol->ClearFingerPrintCriticalBuffer = ClearFingerPrintCriticalBuffer;
    gFingerPrintProtocol->LinkSystemPasswordUI = LinkSystemPasswordUI;
    gFingerPrintProtocol->FingerPrintSecurityUnlockStorage = FingerPrintSecurityUnlockStorage;
    
    InitFPHDPMap();
    
    Status = pBS->InstallProtocolInterface(&Controller,
                    &gLEMFingerPrintProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    gFingerPrintProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Install gLEMFingerPrintProtocolGuid=%r\n",Status));
    
    pBS->FreePool(HandleBuffer);
    
    return Status;
}

/**
    Procedure:  FingerPrintStop
    Description:Uninstall all devices installed in start procedure.   
    Referrals: OpenProtocol CloseProtocol 
    
    @param[in] EFI_DRIVER_BINDING_PROTOCOL    *This,
    @param[in] EFI_HANDLE                     Controller,
    @param[in] UINTN                          NumberOfChildren,
    @param[in] EFI_HANDLE                     *ChildHandleBuffer
    
    @retval EFI_STATUS
**/
EFI_STATUS 
FingerPrintStop(
    IN EFI_DRIVER_BINDING_PROTOCOL    *This,
    IN EFI_HANDLE                     Controller,
    IN UINTN                          NumberOfChildren,
    IN EFI_HANDLE                     *ChildHandleBuffer
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    LEM_FINGER_PRINT_PROTOCOL   *FPProtocol = NULL;
    
    Status = pBS->OpenProtocol(Controller,  
                               &gLEMFingerPrintProtocolGuid,
                               &FPProtocol,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_BY_DRIVER 
                               );
    if (EFI_ERROR(Status)) return Status;
    
    //LEM_D20150403_SK_EIP211486 >>>
    Status = pBS->CloseProtocol(Controller, 
                                &gLEMFingerPrintProtocolGuid,
                                This->DriverBindingHandle, 
                                Controller);
    //LEM_D20150403_SK_EIP211486 <<<

    Status = pBS->UninstallProtocolInterface(&Controller,
                              &gLEMFingerPrintProtocolGuid,
                              FPProtocol
                              );
    
    if(gFingerPrintProtocol) pBS->FreePool(gFingerPrintProtocol);
    
    return Status;
}
 
/**
    Procedure:  FingerPrintBindingDriverEntry
    Description: 
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
**/
EFI_STATUS
FingerPrintBindingDriverEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    FINGER_PRINT_VAR            FpVar;
    
    
    InitAmiLib(ImageHandle,SystemTable);

    Status = pBS->InstallMultipleProtocolInterfaces(
                &gFingerPrintDriverBinding.DriverBindingHandle,
                &gEfiDriverBindingProtocolGuid,  &gFingerPrintDriverBinding,
                &gEfiComponentName2ProtocolGuid, &gFingerPrintDriverName,
                NULL
            );
    
    // init var Fpingerprint Present
    FpVar.Present = 0;
    Status = pRS->SetVariable(L"FingerprintVar",
                          &gLenovoGlobalVariableGuid,
//LEM_D20140613_IG_EIP170630 Start
                          EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//LEM_D20140613_IG_EIP170630 End
                          sizeof(FINGER_PRINT_VAR),
                          &FpVar
                          );
    
    return  EFI_SUCCESS;
}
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
