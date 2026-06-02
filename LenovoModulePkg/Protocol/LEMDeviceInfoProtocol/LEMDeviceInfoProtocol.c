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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\LEMDeviceInfoProtocol.h>
#include "LEMDeviceInfoProtocolElinks.h"
#include <LEMFanLibSample.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8   *LEMFanPrintedStatus = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
typedef EFI_STATUS (LEM_GET_FAN_OPERATING_STATUS_FUN)(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   *Operating
);
extern LEM_GET_FAN_OPERATING_STATUS_FUN GET_FAN_OPERATING_STATUS_HOOK EndOfGetFanOperatingStatusHook;
LEM_GET_FAN_OPERATING_STATUS_FUN* GetFanOperatingStatusHookList[] =
    {GET_FAN_OPERATING_STATUS_HOOK NULL};


/**
    GetFanOperatingStatusHook

    @param UINT8     FanType,
    @param BOOLEAN   *Operating
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetFanOperatingStatusHook(
    IN      UINT8     FanType,
    IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS                  Status = EFI_NOT_READY;   //DO NOT MODIFY !!!
    UINTN                       i = 0;
    
    
    //once Status == EFI_SUCCESS, break from for loop
    for(i = 0; GetFanOperatingStatusHookList[i] && (EFI_ERROR(Status)); i++){
        Status = GetFanOperatingStatusHookList[i](FanType, Operating);
    }
    
    return Status;
}

/**
    UpdateLEMFanPrintedVar

    @param 
    
    @retval VOID
    
**/
VOID
UpdateLEMFanPrintedVar(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_DEVICE_PRINTED_VAR      *LEMDevicePrintedVar = NULL;
    UINTN                       VariableSize = 0;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_DEVICE_PRINTED_VAR), &LEMDevicePrintedVar);
    if(EFI_ERROR(Status)) return;
    pBS->SetMem(LEMDevicePrintedVar, sizeof(LEM_DEVICE_PRINTED_VAR), 0);
    
    VariableSize = sizeof(LEM_DEVICE_PRINTED_VAR);
    Status = pRS->GetVariable ( LEMDevicePrintedVarName,
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      LEMDevicePrintedVar );
    
    if(LEMFanPrintedStatus[LEM_CPU_FAN_1]) LEMDevicePrintedVar->CpuFan1 = 1;
    if(LEMFanPrintedStatus[LEM_CPU_FAN_2]) LEMDevicePrintedVar->CpuFan2 = 1;
    if(LEMFanPrintedStatus[LEM_SYSTEM_FAN_1]) LEMDevicePrintedVar->SystemFan1 = 1;
    if(LEMFanPrintedStatus[LEM_SYSTEM_FAN_2]) LEMDevicePrintedVar->SystemFan2 = 1;
    if(LEMFanPrintedStatus[LEM_AUX_FAN_1]) LEMDevicePrintedVar->AuxFan1 = 1;
    if(LEMFanPrintedStatus[LEM_AUX_FAN_2]) LEMDevicePrintedVar->AuxFan2 = 1;
    if(LEMFanPrintedStatus[LEM_FRONT_FAN_1]) LEMDevicePrintedVar->FrontFan1 = 1;
    if(LEMFanPrintedStatus[LEM_FRONT_FAN_2]) LEMDevicePrintedVar->FrontFan2 = 1;
    if(LEMFanPrintedStatus[LEM_REAR_FAN_1]) LEMDevicePrintedVar->RearFan1 = 1;
    if(LEMFanPrintedStatus[LEM_REAR_FAN_2]) LEMDevicePrintedVar->RearFan2 = 1;
    if(LEMFanPrintedStatus[LEM_ODD_FAN_1]) LEMDevicePrintedVar->OddFan1 = 1;
    if(LEMFanPrintedStatus[LEM_ODD_FAN_2]) LEMDevicePrintedVar->OddFan2 = 1;
    if(LEMFanPrintedStatus[LEM_DIMM_FAN_1]) LEMDevicePrintedVar->DimmFan1 = 1;
    if(LEMFanPrintedStatus[LEM_DIMM_FAN_2]) LEMDevicePrintedVar->DimmFan2 = 1;
    
    VariableSize = sizeof(LEM_DEVICE_PRINTED_VAR);
    Status = pRS->SetVariable ( LEMDevicePrintedVarName,
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_BOOTSERVICE_ACCESS,
                      VariableSize,
                      LEMDevicePrintedVar );
    
    if(LEMDevicePrintedVar) pBS->FreePool(LEMDevicePrintedVar);
    
    return;
}

/**
    SetFanPrintedStatus

    @param UINT8     FanType,
    @param BOOLEAN   Present
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetFanPrintedStatus(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   Present
)
{
    EFI_STATUS                  Status = EFI_NOT_READY;
    
    
    switch(FanType){
    case LEM_CPU_FAN_1:
    case LEM_CPU_FAN_2:
    case LEM_SYSTEM_FAN_1:
    case LEM_SYSTEM_FAN_2:
    case LEM_AUX_FAN_1:
    case LEM_AUX_FAN_2:
    case LEM_FRONT_FAN_1:
    case LEM_FRONT_FAN_2:
    case LEM_REAR_FAN_1:
    case LEM_REAR_FAN_2:
    case LEM_ODD_FAN_1:
    case LEM_ODD_FAN_2:
    case LEM_DIMM_FAN_1:
    case LEM_DIMM_FAN_2:
        Status = EFI_SUCCESS;
        LEMFanPrintedStatus[FanType] = Present ? 1 : 0;
        UpdateLEMFanPrintedVar();
        
        break;
        
    default:
        Status = EFI_INVALID_PARAMETER;
        break;
    }
    
    return Status;
}

/**
    GetFanPrintedStatus

    @param UINT8     FanType,
    @param BOOLEAN   *Present
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetFanPrintedStatus(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   *Present
)
{
    EFI_STATUS                  Status = EFI_NOT_READY;
    
    
    switch(FanType){
    case LEM_CPU_FAN_1:
    case LEM_CPU_FAN_2:
    case LEM_SYSTEM_FAN_1:
    case LEM_SYSTEM_FAN_2:
    case LEM_AUX_FAN_1:
    case LEM_AUX_FAN_2:
    case LEM_FRONT_FAN_1:
    case LEM_FRONT_FAN_2:
    case LEM_REAR_FAN_1:
    case LEM_REAR_FAN_2:
    case LEM_ODD_FAN_1:
    case LEM_ODD_FAN_2:
    case LEM_DIMM_FAN_1:
    case LEM_DIMM_FAN_2:
        Status = EFI_SUCCESS;
        *Present = LEMFanPrintedStatus[FanType] ? TRUE : FALSE;
        
        break;
        
    default:
        Status = EFI_INVALID_PARAMETER;
        break;
    }
    
    return Status;
}

/**
    GetFanOperatingStatus

    @param UINT8     FanType,
    @param BOOLEAN   *Operating
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetFanOperatingStatus(
  IN      UINT8     FanType,
  IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS                  Status = EFI_NOT_READY;
    BOOLEAN                     PrintedPresent = FALSE;
    
    
    switch(FanType){
    case LEM_CPU_FAN_1:
    case LEM_CPU_FAN_2:
    case LEM_SYSTEM_FAN_1:
    case LEM_SYSTEM_FAN_2:
    case LEM_AUX_FAN_1:
    case LEM_AUX_FAN_2:
    case LEM_FRONT_FAN_1:
    case LEM_FRONT_FAN_2:
    case LEM_REAR_FAN_1:
    case LEM_REAR_FAN_2:
    case LEM_ODD_FAN_1:
    case LEM_ODD_FAN_2:
    case LEM_DIMM_FAN_1:
    case LEM_DIMM_FAN_2:
        
        Status = GetFanPrintedStatus(FanType, &PrintedPresent);
        if(EFI_ERROR(Status)) break;
        if(PrintedPresent == FALSE){
            *Operating = FALSE;
            break;
        }
        
        //NEED OEM+ODM Porting!!!
        //after Porting done, set Status = EFI_SUCCESS;
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
        Status = LEMCheckFanOperatingStatus(FanType, Operating);
#else
        Status = GetFanOperatingStatusHook(FanType, Operating);
#endif
        break;
        
    default:
        Status = EFI_INVALID_PARAMETER;
        break;
    }
    
    return Status;
}

/**
    LEMDeviceInfoProtocolEntry

    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMDeviceInfoProtocolEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    LEM_DEVICE_INFO_PROTOCOL    *gLEMDeviceInfoProtocol = NULL;
    UINT8                       LEMFanPrintedBuffSize = 0;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_DEVICE_INFO_PROTOCOL), &gLEMDeviceInfoProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    LEMFanPrintedBuffSize = LEM_MAX_FAN_NUM * sizeof(UINT8);
    Status = pBS->AllocatePool(EfiBootServicesData, LEMFanPrintedBuffSize, &LEMFanPrintedStatus);
    if(EFI_ERROR(Status)) return Status;
    pBS->SetMem(LEMFanPrintedStatus, LEMFanPrintedBuffSize, 0);
    //set some Fan-s Printed present as default
    //according to "Lenovo BIOS Setup Layout Multi-Language.xls" spec
//-    LEMFanPrintedStatus[LEM_CPU_FAN_1] = 1; //EIP575624 CPU Bus Speed & System Fan BIOS item need to close.--
    LEMFanPrintedStatus[LEM_SYSTEM_FAN_1] = 1;
//EIP575069 [USI][Lenovo-AIO][M90a-2]Bios System Summary DELETE Aux Fan Aux Fan2 >>* 
//-    LEMFanPrintedStatus[LEM_AUX_FAN_1] = 1;
//-    LEMFanPrintedStatus[LEM_AUX_FAN_2] = 1;
//EIP575069 [USI][Lenovo-AIO][M90a-2]Bios System Summary DELETE Aux Fan Aux Fan2 <<* 
    
    //init L"LEMDevicePrintedVar"
    UpdateLEMFanPrintedVar();
    
    gLEMDeviceInfoProtocol->SetFanPrintedStatus = SetFanPrintedStatus;
    gLEMDeviceInfoProtocol->GetFanPrintedStatus = GetFanPrintedStatus;
    gLEMDeviceInfoProtocol->GetFanOperatingStatus = GetFanOperatingStatus;
    
    // install AssetId protocol
    Status = pBS->InstallProtocolInterface (
                        &Handle,
                        &gLEMDeviceInfoProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        gLEMDeviceInfoProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install LEMDeviceInfoProtocol = %r \n", Status));
    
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
