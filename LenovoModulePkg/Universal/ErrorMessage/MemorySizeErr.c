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
#include <Protocol\AmiSmbios.h>
#include <Protocol\LEMErrorMessage.h>
#include <LEMTseEsa.h>
#include <Library\LEMCSPLib.h>
#include "Library\LEMBSPLib.h"
#include <Setup.h>
#include <GenericVar.h>
#include <Library\LnvSmbiosLib.h>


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

#define MAXIMUM_DIMM_SLOT_NUMBER 32

typedef struct {
    UINT16      Size;
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> *	
//EIP576344 [USI][Lenovo-AIO][M90a2] Configuration Change Detection set Enabled, test fail. >>
    //UINT8       DeviceLocator[16];
    //- UINT8       DeviceLocator[30];
    UINT8       DeviceLocator[32];
//EIP576344 [USI][Lenovo-AIO][M90a2] Configuration Change Detection set Enabled, test fail. <<
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << *
    UINT8       Manufacturer[12];
    UINT8       SerialNumber[12];
    UINT32      TotalMemorySize;
} LEM_ERROR_SMBIOS_MEMORY_DEVICE_INFO;

/**
    The callback function clear the error flag about memory 
    after the F10(save&exit) key was pushed.

    @param Event    - Event of callback
    @param Context  - Context of callback.

    @retval VOID
**/
VOID MemorySizeDecreasedCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize = 0;
    UINT8                   MemoryConfigChangedFlag = 0;
    UINT8                   MemoryDecreasedChangedFlag = 0;
    
    
    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"LEMMemoryConfigChanged",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VarSize,
                      &MemoryConfigChangedFlag
                  );
    if( EFI_ERROR(Status) || (MemoryConfigChangedFlag == 1)) {
        //Clear Error Flag
        MemoryConfigChangedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable( L"LEMMemoryConfigChanged",
                          &gLenovoGlobalVariableGuid,
                          VARATTRIBUTES_NV_BS,
                          VarSize,
                          &MemoryConfigChangedFlag
                      );
    }
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"LEMMemoryDecreasedChanged",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VarSize,
                      &MemoryDecreasedChangedFlag
                  );
    if( EFI_ERROR(Status) || (MemoryDecreasedChangedFlag == 1)) {
        //Clear Error Flag
        MemoryDecreasedChangedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable( L"LEMMemoryDecreasedChanged",
                          &gLenovoGlobalVariableGuid,
                          VARATTRIBUTES_NV_BS,
                          VarSize,
                          &MemoryDecreasedChangedFlag
                      );
    }
    
    return;
}

/**
    The function checks whether the current memory configuration 
    was different from last time 

    @param CurrentMemoryDecreasedFlag  - A pointer to the flag that 
            indicates whether the current memory was decreased. 
            If the current total memory size was not same with the last one ,
            the flag will be 1.

    @retval True   Memory configuration change has occured.
            False  Memory configuration change has not occured.
**/
BOOLEAN
MemoryConfigChangeOccurred(UINT8 *CurrentMemoryDecreasedFlag)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    UINT8                       *StructureFoundPtr = NULL, *StructureFoundBackupPtr = NULL, *DataPtr = NULL;
    UINT16                      StructureSize = 0;
    UINT8                       Instance = 1;   //start from 1
    UINT8                       ValidType17Instance = 0, InstanceIndex = 0;
    UINT8                       StringNumber = 0;
    UINTN                       StringLen = 0;
    SMBIOS_MEMORY_DEVICE_INFO   *SmbDevice = NULL;
    LEM_ERROR_SMBIOS_MEMORY_DEVICE_INFO     *LastLEMErrorSmbDevice = NULL;
    LEM_ERROR_SMBIOS_MEMORY_DEVICE_INFO     *CurrentLEMErrorSmbDevice = NULL;
    UINTN                       LastLEMErrorSmbDeviceVarSize = 0, CurrentLEMErrorSmbDeviceVarSize = 0;
    BOOLEAN                     MemoryConfigChangedFlag = FALSE;
    BOOLEAN                     InitLEMErrorSmbDeviceInfoVar = FALSE;
    UINT32                      TotalMemorySize = 0;
    
    
    LastLEMErrorSmbDeviceVarSize = 0;
    Status = pRS->GetVariable( L"LEMErrorSmbDeviceInfoVar",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &LastLEMErrorSmbDeviceVarSize,
                      NULL
                  );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Get LEMErrorSmbDeviceInfoVar %r \n",Status));
    if(Status == EFI_BUFFER_TOO_SMALL){
        Status = pBS->AllocatePool(EfiBootServicesData, LastLEMErrorSmbDeviceVarSize, &LastLEMErrorSmbDevice);
        if(!EFI_ERROR(Status)){
            Status = pRS->GetVariable( L"LEMErrorSmbDeviceInfoVar",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &LastLEMErrorSmbDeviceVarSize,
                    LastLEMErrorSmbDevice
                );
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Get LEMErrorSmbDeviceInfoVar %r \n",Status));
        }
    }else{
        if(Status == EFI_NOT_FOUND) InitLEMErrorSmbDeviceInfoVar = TRUE;
    }
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) goto Exit;
    
    //Calculate the variable size and the number of memory that real exists.
    for(Instance = 1; Instance <= MAXIMUM_DIMM_SLOT_NUMBER; Instance++){
        if(StructureFoundPtr){
            pBS->FreePool(StructureFoundPtr);
            StructureFoundPtr = NULL;
        }
        
        Status = AmiSmbiosProtocol->SmbiosReadStrucByType(17, Instance, &StructureFoundPtr, &StructureSize);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadStruc %r Instance = %x \n",Status,Instance));
        if(EFI_ERROR(Status)) break;
        
        SmbDevice = (SMBIOS_MEMORY_DEVICE_INFO *)StructureFoundPtr;
        if(SmbDevice->Size == 0) continue;  //Not installed
        ValidType17Instance = ValidType17Instance + 1;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ValidType17Instance = %x \n",ValidType17Instance));
    CurrentLEMErrorSmbDeviceVarSize = ValidType17Instance * sizeof(LEM_ERROR_SMBIOS_MEMORY_DEVICE_INFO);
    
    Status = pBS->AllocatePool(EfiBootServicesData, CurrentLEMErrorSmbDeviceVarSize, &CurrentLEMErrorSmbDevice);
    if(EFI_ERROR(Status)) goto Exit;
    MemSet ((void*)CurrentLEMErrorSmbDevice, CurrentLEMErrorSmbDeviceVarSize, 0 );
    
    //Take out all the information about memory configuration .(Size,locater,Manufacturer....)
    InstanceIndex = 0;
    for(Instance = 1; Instance <= MAXIMUM_DIMM_SLOT_NUMBER; Instance++){
        if(StructureFoundPtr){
            pBS->FreePool(StructureFoundPtr);
            StructureFoundPtr = NULL;
        }
        
        Status = AmiSmbiosProtocol->SmbiosReadStrucByType(17, Instance, &StructureFoundPtr, &StructureSize);
        if(EFI_ERROR(Status)) break;
        
        StructureFoundBackupPtr = StructureFoundPtr;    //backup
        DataPtr = StructureFoundPtr;
        
        SmbDevice = (SMBIOS_MEMORY_DEVICE_INFO *)DataPtr;
        if(SmbDevice->Size == 0) continue;  //Not installed
        
        CurrentLEMErrorSmbDevice[InstanceIndex].Size = SmbDevice->Size;
        //calculate the total memory size .
        CurrentLEMErrorSmbDevice[0].TotalMemorySize = CurrentLEMErrorSmbDevice[0].TotalMemorySize + SmbDevice->Size;
        
        DataPtr = StructureFoundBackupPtr;
        StringNumber = SmbDevice->DeviceLocator;
        if(LnvFindString(&DataPtr, (UINT8)StringNumber)){
            
            StringLen = Strlen((char*)DataPtr) > sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].DeviceLocator) ?
                    sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].DeviceLocator) :
                    Strlen((char*)DataPtr);
            MemCpy(CurrentLEMErrorSmbDevice[InstanceIndex].DeviceLocator, DataPtr, StringLen);
        }
        
        DataPtr = StructureFoundBackupPtr;
        StringNumber = SmbDevice->Manufacturer;
        if(LnvFindString(&DataPtr, (UINT8)StringNumber)){
            
            StringLen = Strlen((char*)DataPtr) > sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].Manufacturer) ?
                    sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].Manufacturer) :
                    Strlen((char*)DataPtr);
            MemCpy(CurrentLEMErrorSmbDevice[InstanceIndex].Manufacturer, DataPtr, StringLen);
        }
        
        DataPtr = StructureFoundBackupPtr;
        StringNumber = SmbDevice->SerialNumber;
        if(LnvFindString(&DataPtr, (UINT8)StringNumber)){
            
            StringLen = Strlen((char*)DataPtr) > sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].SerialNumber) ?
                    sizeof(CurrentLEMErrorSmbDevice[InstanceIndex].SerialNumber) :
                    Strlen((char*)DataPtr);
            MemCpy(CurrentLEMErrorSmbDevice[InstanceIndex].SerialNumber, DataPtr, StringLen);
        }
        
        //point to next
        InstanceIndex = InstanceIndex + 1;
    }
    
    if(LastLEMErrorSmbDeviceVarSize){   //present
        if(CurrentLEMErrorSmbDeviceVarSize != LastLEMErrorSmbDeviceVarSize){
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] added or removed \n"));
            MemoryConfigChangedFlag = TRUE;
            
            if(CurrentLEMErrorSmbDevice[0].TotalMemorySize < LastLEMErrorSmbDevice[0].TotalMemorySize)
                *CurrentMemoryDecreasedFlag = 1;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CurrentMemoryDecreasedFlag in circle =  %x \n", *CurrentMemoryDecreasedFlag));
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Current memory size =  %x , last memory size = %x \n", CurrentLEMErrorSmbDevice[0].TotalMemorySize,LastLEMErrorSmbDevice[0].TotalMemorySize));
        }else{
            //mismatched
            if(MemCmp(CurrentLEMErrorSmbDevice, LastLEMErrorSmbDevice, CurrentLEMErrorSmbDeviceVarSize)){
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] remove or not the same \n"));
                MemoryConfigChangedFlag = TRUE;
                
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] MemoryConfigChangedFlag = %x, InitLEMErrorSmbDeviceInfoVar = %x \n",MemoryConfigChangedFlag,InitLEMErrorSmbDeviceInfoVar));
    if(MemoryConfigChangedFlag || InitLEMErrorSmbDeviceInfoVar){
        //override
        Status = pRS->SetVariable( L"LEMErrorSmbDeviceInfoVar",
                          &gLenovoGlobalVariableGuid,
                          VARATTRIBUTES_NV_BS,
                          CurrentLEMErrorSmbDeviceVarSize,
                          CurrentLEMErrorSmbDevice
                      );
    }
    
Exit:
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    if(LastLEMErrorSmbDevice) pBS->FreePool(LastLEMErrorSmbDevice);
    if(CurrentLEMErrorSmbDevice) pBS->FreePool(CurrentLEMErrorSmbDevice);
    
    return MemoryConfigChangedFlag;
}

/**
    Check whether the memory configuration has changed ,if changes occured,
    feedback in the post error and system event log.

    @param ErrorNumber    - Numbers that corresponding to the errors.

    @retval VOID
**/
VOID CheckMemoryConfigurationChanged(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS            Status = EFI_SUCCESS;
    UINTN	              VarSize = 0;
    EFI_EVENT             Event;
    VOID                  *pRegistration;
    UINT8                 LastMemoryConfigChangedFlag = 0;
    UINT8                 CurrentMemoryConfigChangedFlag = 0;
    UINT8                 LastMemoryDecreasedFlag = 0;
    UINT8                 CurrentMemoryDecreasedFlag = 0;
    EFI_GUID              SetupGuid = SETUP_GUID; 
    SETUP_DATA            SetupData;
    POST_ERROR_LEVEL      ErrorLevel;
    
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                      &SetupGuid,
                      NULL,
                      &VarSize,
                      &SetupData
                  );
    if(EFI_ERROR(Status)) return;
    
    //firstly, need to register callback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, MemorySizeDecreasedCallback,
        NULL,&Event, &pRegistration
        );
    
    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"LEMMemoryConfigChanged",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VarSize,
                      &LastMemoryConfigChangedFlag
                  );
    if(Status == EFI_NOT_FOUND) {
        //init
        LastMemoryConfigChangedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"LEMMemoryConfigChanged",
                          &gLenovoGlobalVariableGuid,
                          VARATTRIBUTES_NV_BS,
                          VarSize,
                          &LastMemoryConfigChangedFlag
                      );
    }
    
    //Check memory size decreased flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"LEMMemoryDecreasedChanged",
                         &gLenovoGlobalVariableGuid,
                         NULL,
                         &VarSize,
                         &LastMemoryDecreasedFlag
                     );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMMemoryDecreasedChanged  get status =  %r \n", Status));
    if(Status == EFI_NOT_FOUND) {
        //init
        LastMemoryDecreasedFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"LEMMemoryDecreasedChanged",
                          &gLenovoGlobalVariableGuid,
                          VARATTRIBUTES_NV_BS,
                          VarSize,
                          &LastMemoryDecreasedFlag
                      );
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMMemoryDecreasedChanged status =  %r \n", Status));
    }
    
    if(MemoryConfigChangeOccurred(&CurrentMemoryDecreasedFlag)){
        CurrentMemoryConfigChangedFlag = 1;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CurrentMemoryDecreasedFlag trace = %x \n" , CurrentMemoryDecreasedFlag));
    }
    
    //check SETUP.ConfigChangeDetectEnable Enabled ?
    //Post error specification 1.5 define that "Error 0164: Memory Configuration Change Has Occurred"
    //error controlled by ConfigChangeDetectEnable item.
    if(SetupData.ConfigChangeDetectEnable == 0) return;
    
    if (LastMemoryConfigChangedFlag || CurrentMemoryConfigChangedFlag == 1) {
        //if 0164 occured last time, keep the status
        //  else, use current status
        if(LastMemoryConfigChangedFlag == 0 && CurrentMemoryConfigChangedFlag == 1){
            VarSize = sizeof(UINT8);
            Status = pRS->SetVariable( L"LEMMemoryConfigChanged",
                              &gLenovoGlobalVariableGuid,
                              VARATTRIBUTES_NV_BS,
                              VarSize,
                              &CurrentMemoryConfigChangedFlag
                          );
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMMemoryConfigChanged set variable trace \n"));
        }
        
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
        
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(12);
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 12, 0, NULL, NULL); //bit 12 for smbios error define
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //bit 29 for Lenovo error define
#endif
    }
    
    //For the condition of showing system event log only when the memory size decreased.
/*    
 * if(LastMemoryDecreasedFlag||CurrentMemoryDecreasedFlag == 1){
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] outside last flag = %x ,current flag = %x \n", LastMemoryDecreasedFlag,CurrentMemoryDecreasedFlag));
        if(LastMemoryDecreasedFlag == 0 && CurrentMemoryDecreasedFlag == 1){
            VarSize = sizeof(UINT8);
            Status = pRS->SetVariable( L"LEMMemoryDecreasedChanged",
                              &gLenovoGlobalVariableGuid,
                              VARATTRIBUTES_NV_BS,
                              VarSize,
                              &CurrentMemoryDecreasedFlag
                          );
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMMemoryDecreasedChanged inside status =  %r \n", Status));
                }
        //Event log
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(12);
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 12, 0, NULL, NULL); //bit 12 for smbios error define
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //bit 29 for Lenovo error define
#endif
    }
*/    
    return ;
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
