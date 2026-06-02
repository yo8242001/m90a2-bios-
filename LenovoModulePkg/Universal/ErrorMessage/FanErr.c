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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <LEMTseEsa.h>
#include <Library\LEMCSPLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMDeviceInfoProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//\LenovoPkg\Include\Protocol\LEMDeviceInfoProtocol.h
//#define LEM_xxx_FAN_y       z
//correspond one to one
CHAR16* POST_ERROR_FAN_STATUS_VAR_LIST[] = {
        L"LEMCpuFan1Status",
        L"LEMCpuFan2Status",
        
        L"LEMSystemFan1Status",
        L"LEMSystemFan2Status",
        
        L"LEMAuxFan1Status",
        L"LEMAuxFan2Status",
        
        L"LEMFrontFan1Status",
        L"LEMFrontFan2Status",
        
        L"LEMRearFan1Status",
        L"LEMRearFan2Status",
        
        L"LEMOddFan1Status",
        L"LEMOddFan2Status",
        
        L"LEMDimmFan1Status",
        L"LEMDimmFan2Status"
};

CHAR16  *PostErrorFanNumber  = L"Error 0135:";
CHAR16  *PostErrorFanFailure = L"failure";

//\LenovoPkg\Include\Protocol\LEMDeviceInfoProtocol.h
//#define LEM_xxx_FAN_y       z
//correspond one to one
CHAR16* POST_ERROR_FAN_STRING_LIST[] = {
        L"CPU Fan",	//EIP590381 [USI][Lenovo-AIO][M90a-2] After load default, 0135 record will disappear.
        L"CPU Fan2",
        
        L"System Fan",
        L"System Fan2",
        
        L"Aux Fan",
        L"Aux Fan2",
        
        L"Front Fan",
        L"Front Fan2",
        
        L"Rear Fan",
        L"Rear Fan2",
        
        L"ODD Fan",
        L"ODD Fan2",
        
        L"Dimm Fan",
        L"Dimm Fan2"
};

UINT8   *FanErrorRecord = NULL;

#pragma pack(1)

typedef struct {
    UINT8   Error;
    BOOLEAN   LastOperatingStatus;
} LEM_FAN_ERROR_STRUCT;

#pragma pack()

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   FanVarCallback
    Description: Clear fan error when save and exit. 
        
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID 
FanVarCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                      Status;
    LEM_DEVICE_INFO_PROTOCOL        *pLEMDeviceInfoProtocol = NULL;
    BOOLEAN                         Present = FALSE;
    BOOLEAN                         Operating = FALSE;
    EFI_GUID                        gSysEfiSetupGuid = SETUP_GUID;
    LEM_FAN_ERROR_STRUCT            LEMFanErrorStruct;
    UINT8                           i = 0;
    
    
    
    Status = pBS->LocateProtocol(&gLEMDeviceInfoProtocolGuid, NULL, (VOID **)&pLEMDeviceInfoProtocol);
    if(EFI_ERROR(Status)) return;
    
    for(i = 0; i<LEM_MAX_FAN_NUM; i++){
        Status = pLEMDeviceInfoProtocol->GetFanPrintedStatus(i, &Present);
        if(EFI_ERROR(Status) || Present == FALSE) continue;
        
        Status = pLEMDeviceInfoProtocol->GetFanOperatingStatus(i, &Operating);
        
        LEMFanErrorStruct.Error = 0;
        LEMFanErrorStruct.LastOperatingStatus = Operating;
        
        Status = pRS->SetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                          &gSysEfiSetupGuid,
//                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                          sizeof(LEM_FAN_ERROR_STRUCT),
                          &LEMFanErrorStruct);
    }
    
    return;
}

/**
    Procedure:   CheckFanFail
    Description: Check fan fail.
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID
CheckFanFail(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_FAN_ERROR_STRUCT            LEMFanErrorStruct;
    EFI_GUID                        gSysEfiSetupGuid = SETUP_GUID;
    UINTN                           VariableSize;
    EFI_EVENT                       Fan2VarEvent;
    VOID                            *pFan2VarRegistration;
    POST_ERROR_LEVEL                ErrorLevel;
    LEM_DEVICE_INFO_PROTOCOL        *pLEMDeviceInfoProtocol = NULL;
    UINT8                           FanErrorRecordSize = 0;
    BOOLEAN                         Present = FALSE;
    BOOLEAN                         CurOperating = FALSE;
    CHAR16                          *String = NULL;
    UINT8                           i = 0;
    
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    Status = pBS->LocateProtocol(&gLEMDeviceInfoProtocolGuid, NULL, (VOID **)&pLEMDeviceInfoProtocol);
    if(EFI_ERROR(Status)) return;
    
    FanErrorRecordSize = LEM_MAX_FAN_NUM * sizeof(UINT8);
    Status = pBS->AllocatePool(EfiBootServicesData, FanErrorRecordSize, &FanErrorRecord);
    if(EFI_ERROR(Status)) return;
    pBS->SetMem(FanErrorRecord, FanErrorRecordSize, 0);
    
    //Firstly, need to register calback function to init fan state to none when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, FanVarCallback,
        NULL, &Fan2VarEvent, &pFan2VarRegistration);
    
    for(i = 0; i<LEM_MAX_FAN_NUM; i++){
        
        Status = pLEMDeviceInfoProtocol->GetFanPrintedStatus(i, &Present);
        if(EFI_ERROR(Status) || Present == FALSE) continue;
        
        Status = pLEMDeviceInfoProtocol->GetFanOperatingStatus(i, &CurOperating);

//EIP590381 [USI][Lenovo-AIO][M90a-2] After load default, 0135 record will disappear. >>       
//        if((i == LEM_CPU_FAN_1) || (i == LEM_CPU_FAN_2)){
        if(i == LEM_SYSTEM_FAN_1){
//EIP590381 [USI][Lenovo-AIO][M90a-2] After load default, 0135 record will disappear. <<
            if (CurOperating == FALSE) {
                FanErrorRecord[i] = 1;
            }
            
            continue;
        }
        
        //check if in MGF mode
        if(IsLEMManufacturingMode()) {
            //if first time we get here, check FanState var
            VariableSize = sizeof(LEM_FAN_ERROR_STRUCT);
            Status = pRS->GetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                                      &gSysEfiSetupGuid,
                                      NULL,
                                      &VariableSize,
                                      &LEMFanErrorStruct);
            
            if(Status == EFI_NOT_FOUND) {
                LEMFanErrorStruct.Error = 0;
                LEMFanErrorStruct.LastOperatingStatus = CurOperating;
                
                Status = pRS->SetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                                          &gSysEfiSetupGuid,
//                                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                          sizeof(LEM_FAN_ERROR_STRUCT),
                                          &LEMFanErrorStruct);
            }else{
                if(LEMFanErrorStruct.LastOperatingStatus != CurOperating) {
                    
                    LEMFanErrorStruct.LastOperatingStatus = CurOperating;
                    Status = pRS->SetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                            &gSysEfiSetupGuid,
//                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            sizeof(LEM_FAN_ERROR_STRUCT),
                            &LEMFanErrorStruct);
                }
            }
            
            //if in MFG mode, do not record "system fan"/"aux fan"/ error, continue
            continue;
        }
        
        //Try to get previous system fan state
        VariableSize = sizeof(LEM_FAN_ERROR_STRUCT);
        Status = pRS->GetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                                  &gSysEfiSetupGuid,
                                  NULL,
                                  &VariableSize,
                                  &LEMFanErrorStruct
                                 );
        if(EFI_ERROR(Status)) continue;
        
        //if error report at last time, need also report at this power cycle
        //because error can only be cleared by setup F10 hot-key 
        if(LEMFanErrorStruct.Error){
            FanErrorRecord[i] = 1;
            continue;
        }
        
        //compare previous and current state
        //working -> not working,       record
        //working -> working,           not record
        //not working -> working,       not record
        //not working -> not working,   not record
        if(CurOperating != LEMFanErrorStruct.LastOperatingStatus) {
            //if working -> not working, record error
            if((LEMFanErrorStruct.LastOperatingStatus == TRUE) && (CurOperating == FALSE)) {
                FanErrorRecord[i] = 1;
                LEMFanErrorStruct.Error = 1;
            }
            
            LEMFanErrorStruct.LastOperatingStatus = CurOperating;
            //need update system fan variable to current state
            Status = pRS->SetVariable(POST_ERROR_FAN_STATUS_VAR_LIST[i],
                                      &gSysEfiSetupGuid,
//                                      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                      sizeof(LEM_FAN_ERROR_STRUCT),
                                      &LEMFanErrorStruct);
        }
    }
    
    for(i = 0; i<LEM_MAX_FAN_NUM; i = i + 2){
        if((FanErrorRecord[i] == 0) && (FanErrorRecord[i + 1] == 0)) continue;
        
        Status = pBS->AllocatePool(EfiBootServicesData, 100, &String);
        pBS->SetMem(String, 100, 0);
        
        if(FanErrorRecord[i]){
            if(FanErrorRecord[i + 1]){
                Swprintf(String, L"%s %s && %s %s",PostErrorFanNumber,POST_ERROR_FAN_STRING_LIST[i],POST_ERROR_FAN_STRING_LIST[i + 1],PostErrorFanFailure);
            }else{
                Swprintf(String, L"%s %s %s",PostErrorFanNumber,POST_ERROR_FAN_STRING_LIST[i],PostErrorFanFailure);
            }
        }else if(FanErrorRecord[i + 1]){
            Swprintf(String, L"%s %s %s",PostErrorFanNumber,POST_ERROR_FAN_STRING_LIST[i + 1],PostErrorFanFailure);
        }
        
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(28);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 28, 0, NULL, NULL); //bit 28 for Lenovo define
#endif
        
        AddErrorMessageToList(ErrorNumber, ErrorLevel, String);
    }
    
    if(FanErrorRecord) pBS->FreePool(FanErrorRecord);
    
    return;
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
