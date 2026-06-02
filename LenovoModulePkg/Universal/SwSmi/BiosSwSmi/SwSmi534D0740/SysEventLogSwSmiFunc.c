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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0740\SysEventLogSwSmiFunc.c  2014/1/13 16:06:28  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2014/1/13 16:06:45 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0740\SysEventLogSwSmiFunc.c $
//
// 1. 2014/1/13 16:06:49	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SysEventLogSwSmiFunc.c
//
// Description: 
//		simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <LEMCommonDef.h>
#include <LEMSystemEventLog.h>
#include <Protocol\SmramRomHoleK0Protocol.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <BiosSwSmiCommon.h>
#if defined SmbiosElogType15_SUPPORT && SmbiosElogType15_SUPPORT
#include "LenovoModulePkg\Universal\LmSmbios\SmbiosElogType15\SmbiosElogSupport.h"
#include "LenovoModulePkg\Universal\LmSmbios\SmbiosElogType15\SmbiosElogType15.h"
#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;
//DLIST LemElogListStruct;
//DLIST *gLemElogList = &LemElogListStruct;

typedef struct {
  UINT8    EventType;    ///< (Values from Table 1 Below).
  UINT8    Length;       ///< bits 0 to 6 : size, usually 10h.
                         ///< bit7 : 0 = event already read.
                         ///< bit7 : 1 = event not read.
  UINT8    Year;         ///< year of event.
  UINT8    Month;        ///< month of event.
  UINT8    Day;          ///< day of event.
  UINT8    Hour;         ///< hour of event.
  UINT8    Minute;       ///< minute of event.
  UINT8    Second;       ///< second of event.
  UINT32    Bitmap1;
  UINT32    Bitmap2;
} LEM_SYSTEM_EVENT;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    Procedure:   GetEventLogDataFunction
    Description: This SMI is used to get system event log to the inputted buffer.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    AH     =   07h
                    BL     =   04h
                    ECX    =   Inputted buffer size, 400h means 1KB
                    ESI    =   32-bit physical address of the inputted buffer that contains BIOS settings.
                   
    
    @retval EFI_STATUS
                    EAX ¨C bit 3 = 1 if inputted buffer size less than the actual system event log size
                                   = 0, success
                    ECX = Actual size of system event log.
            
**/
EFI_STATUS
GetEventLogDataFunction(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
/*    
    EFI_STATUS  Status = EFI_SUCCESS;   
    UINTN    EvtLogDataSize = 0;
    UINTN    EvtLogDataAddr = 0;
    ELOG_DLINK    *ElogDlink;
    DLINK    *ListPtr = gLemElogList->pHead;
    UINTN    VarNameSize = 2, VariableSize, Result;
    UINTN    MaxVarNameSize;
    CHAR16    *VarName = NULL, *OldVarName = NULL;
    UINT8    *VariableData;
    UINT32    VariableAttr;
    EFI_GUID    VarGuid;
    LEM_SYSTEM_EVENT    *TempEvent = NULL;
    UINT32    Bitmap = 0;
    
    
    Status = pSmst->SmmAllocatePool (
            EfiRuntimeServicesData,
            sizeof(LEM_SYSTEM_EVENT), &TempEvent
            );
    
    if(gLemElogList->pHead == NULL){
        
        VarNameSize = MaxVarNameSize = 100;
  
        Status = pSmst->SmmAllocatePool (
                EfiRuntimeServicesData,
                VarNameSize, &VarName
                );

        if(EFI_ERROR(Status)) return Status;
    
        // search system event log variable
        VarName[0] = 0;
        do{
            Status = pRS->GetNextVariableName(&VarNameSize,
                            VarName, &VarGuid);
            if(Status == EFI_BUFFER_TOO_SMALL)
            {
                // Keep the old variable name for next search
                OldVarName = VarName;
            
                Status = pSmst->SmmAllocatePool (
                                EfiRuntimeServicesData,
                                VarNameSize, &VarName);

                if(EFI_ERROR(Status)) return Status;
            
                MemCpy(VarName, OldVarName, VarNameSize);
                MaxVarNameSize = VarNameSize;
            
                continue;
            }
            if(!EFI_ERROR(Status))
            {
                Result = guidcmp(&gLEMSysELogVariableGuid, &VarGuid);
                if (Result != 0)
                {
                    continue;
                }

                VariableSize = 0;
                Status = pRS->GetVariable(VarName, &VarGuid,
                                      &VariableAttr, &VariableSize, NULL);

                if(Status != EFI_BUFFER_TOO_SMALL)
                    continue;

                Status = pSmst->SmmAllocatePool (
                                EfiRuntimeServicesData,
                                VariableSize, &VariableData);

                if(EFI_ERROR(Status))
                    continue;

                Status = pRS->GetVariable(VarName, &VarGuid, \
                                    &VariableAttr, &VariableSize, \
                                    VariableData);

                if(EFI_ERROR(Status))
                {   
                    pSmst->SmmFreePool(VariableData);
                    continue;
                }   
                
                Status = pSmst->SmmAllocatePool (EfiRuntimeServicesData, sizeof(ELOG_DLINK), &ElogDlink);
                MemSet(ElogDlink, sizeof(ELOG_DLINK), 0);
                StrCpy(ElogDlink->ElogString, VarName);            
                DListAdd(gLemElogList, &ElogDlink->Link);
                
                TempEvent->Hour = ((ELOG_VARIABLE_STRUC*)VariableData)->Hour;
                TempEvent->Minute = ((ELOG_VARIABLE_STRUC*)VariableData)->Minute;
                TempEvent->Second = ((ELOG_VARIABLE_STRUC*)VariableData)->Second;
                TempEvent->Day = ((ELOG_VARIABLE_STRUC*)VariableData)->Day;
                TempEvent->Month = ((ELOG_VARIABLE_STRUC*)VariableData)->Month;
                TempEvent->Year = (UINT8)(((ELOG_VARIABLE_STRUC*)VariableData)->Year);
                
                if(!StrCmp(ElogDlink->ElogString, L"LemClearSysEventLog")){//Check is it normal system event log or "System Event Log Cleared" log
                    TempEvent->EventType = 0x16;//EFI_EVENT_LOG_TYPE_LOG_AREA_RESET
                    
                    TempEvent->Length = 0x8;
                    
                    if(pOemSwSmiCpuState->RegECX  < (EvtLogDataSize + TempEvent->Length)) goto _exit_evetlog_swsmi;
                    
                    MemCpy((VOID *)(pOemSwSmiCpuState->RegESI + EvtLogDataSize), (VOID *)TempEvent, 0x8);
                    
                    EvtLogDataSize += 0x8;
                }else{
                    TempEvent->EventType = 0x08;//EFI_EVENT_LOG_TYPE_POST_ERROR
                    
                    TempEvent->Length = 0x10;
                    
                    Bitmap = BIT0;
                    
                    if(((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum < 32){
                        Bitmap <<= (((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum);
                        TempEvent->Bitmap1 = Bitmap;
                        TempEvent->Bitmap2 = 0;
                    }else{
                        Bitmap <<= (((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum - 32);
                        TempEvent->Bitmap1 = 0;
                        TempEvent->Bitmap2 = Bitmap;
                    }
                    
                    if(pOemSwSmiCpuState->RegECX  < (EvtLogDataSize + TempEvent->Length)) goto _exit_evetlog_swsmi;
                    
                    MemCpy((VOID *)(pOemSwSmiCpuState->RegESI + EvtLogDataSize), (VOID *)TempEvent, 0x10);
                    
                    EvtLogDataSize += 0x10;
                }
                pSmst->SmmFreePool(VariableData);
            }
        }while(Status != EFI_NOT_FOUND);
    }else{
        while (ListPtr != NULL) {
            ElogDlink = OUTTER(ListPtr, Link, ELOG_DLINK);
            VariableSize = 0;
            Status = pRS->GetVariable(ElogDlink->ElogString, &gLEMSysELogVariableGuid,
                                  &VariableAttr, &VariableSize, NULL);

            if(Status == EFI_BUFFER_TOO_SMALL){
                Status = pSmst->SmmAllocatePool (
                                EfiRuntimeServicesData,
                                VariableSize, &VariableData);
                if(!EFI_ERROR(Status)){
                    Status = pRS->GetVariable(ElogDlink->ElogString, &gLEMSysELogVariableGuid, \
                                        &VariableAttr, &VariableSize, \
                                        VariableData);
                    if(!EFI_ERROR(Status)){
                        
                        TempEvent->Hour = ((ELOG_VARIABLE_STRUC*)VariableData)->Hour;
                        TempEvent->Minute = ((ELOG_VARIABLE_STRUC*)VariableData)->Minute;
                        TempEvent->Second = ((ELOG_VARIABLE_STRUC*)VariableData)->Second;
                        TempEvent->Day = ((ELOG_VARIABLE_STRUC*)VariableData)->Day;
                        TempEvent->Month = ((ELOG_VARIABLE_STRUC*)VariableData)->Month;
                        TempEvent->Year = (UINT8)(((ELOG_VARIABLE_STRUC*)VariableData)->Year);
                        
                        if(!StrCmp(ElogDlink->ElogString, L"LemClearSysEventLog")){//Check is it normal system event log or "System Event Log Cleared" log
                            TempEvent->EventType = 0x16;//EFI_EVENT_LOG_TYPE_LOG_AREA_RESET
                            TempEvent->Length = 0x8;
                            if(pOemSwSmiCpuState->RegECX  < (EvtLogDataSize + TempEvent->Length)) goto _exit_evetlog_swsmi;
                            MemCpy((VOID *)(pOemSwSmiCpuState->RegESI + EvtLogDataSize), (VOID *)TempEvent, 0x8);
                            EvtLogDataSize += 0x8;
                        }else{
                            TempEvent->EventType = 0x08;//EFI_EVENT_LOG_TYPE_POST_ERROR
                            
                            TempEvent->Length = 0x10;
                            
                            Bitmap = BIT0;
                            
                            if(((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum < 32){
                                Bitmap <<= (((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum);
                                TempEvent->Bitmap1 = Bitmap;
                                TempEvent->Bitmap2 = 0;
                            }else{
                                Bitmap <<= (((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum - 32);
                                TempEvent->Bitmap1 = 0;
                                TempEvent->Bitmap2 = Bitmap;
                            }
                            
                            if(pOemSwSmiCpuState->RegECX  < (EvtLogDataSize + TempEvent->Length)) goto _exit_evetlog_swsmi;
                            
                            MemCpy((VOID *)(pOemSwSmiCpuState->RegESI + EvtLogDataSize), (VOID *)TempEvent, 0x10);
                            
                            EvtLogDataSize += 0x10;
                        }
                    }
                    pSmst->SmmFreePool(VariableData);
                }
            }
            ListPtr = ListPtr->pNext;
        }
    }
    
    if(TempEvent) pSmst->SmmFreePool(TempEvent);
    
    pOemSwSmiCpuState->RegECX = (UINT32)EvtLogDataSize;
    
    return EFI_SUCCESS;

_exit_evetlog_swsmi:
    pOemSwSmiCpuState->RegEAX |= BIT03;
    pOemSwSmiCpuState->RegECX = (UINT32)EvtLogDataSize;
    return EFI_SUCCESS;
*/
	return EFI_SUCCESS;
}


/**
    Procedure:   FillGpnvErrorHeaderTimes
    Description: 
    
    @param[in][out] ELOG_VARIABLE_STRUC   *ElogVar
    
    @retval VOID
    
**/
VOID
ReInitElogType15AccessMethodAddress(
  IN        ELOG_VARIABLE_STRUC   *ElogVar
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if defined SmbiosElogType15_SUPPORT && SmbiosElogType15_SUPPORT
    EFI_GPNV_ERROR_EVENT        *EfiGpnvErrorEvent = NULL;
    UINTN                       ElogType15AccessMethodAddSize = sizeof(UINT32);
    UINT32                      AccessMethodAddress;
    UINT8                       *AccessMethodAddressPtr = NULL;
    
    
    Status = pRS->GetVariable( L"ElogType15AccessMethodAdd",
            &gLenovoGlobalVariableGuid,
            NULL,
            &ElogType15AccessMethodAddSize,
            &AccessMethodAddress);
    if(EFI_ERROR(Status)) return;
    AccessMethodAddressPtr = (UINT8 *)AccessMethodAddress;
    
    AccessMethodAddressPtr = AccessMethodAddressPtr + sizeof(EFI_GPNV_ERROR_HEADER_TYPE1);
    
    EfiGpnvErrorEvent = (EFI_GPNV_ERROR_EVENT *)AccessMethodAddressPtr;
    EfiGpnvErrorEvent->EventType = EFI_EVENT_LOG_TYPE_LOG_AREA_RESET;
    EfiGpnvErrorEvent->Length = sizeof(EFI_GPNV_ERROR_EVENT);
    
    EfiGpnvErrorEvent->Month  = DecimalToBcd8(ElogVar->Month);
    EfiGpnvErrorEvent->Day    = DecimalToBcd8(ElogVar->Day);
    EfiGpnvErrorEvent->Hour   = DecimalToBcd8(ElogVar->Hour);
    EfiGpnvErrorEvent->Minute = DecimalToBcd8(ElogVar->Minute);
    EfiGpnvErrorEvent->Second = DecimalToBcd8(ElogVar->Second);
    EfiGpnvErrorEvent->Year   = DecimalToBcd8(ElogVar->Year%100);
    
    AccessMethodAddressPtr = AccessMethodAddressPtr + sizeof(EFI_GPNV_ERROR_EVENT);
    MemSet(AccessMethodAddressPtr, FV_ERROR_LOGGING_SIZE - sizeof(EFI_GPNV_ERROR_HEADER_TYPE1) - sizeof(EFI_GPNV_ERROR_EVENT), 0xFF);
#endif
    
    return;
}


/**
    Procedure:   ClearEventLogDataFunction
    Description: This SMI is used to clear system event log.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    AH     =   07h
                    BL     =   05h
    
    @retval EFI_STATUS
                    EAX - bit3 = 1 if clear event log failed
                               = 0,success
                    
    
**/
EFI_STATUS
ClearEventLogDataFunction(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS; 
    UINTN  VariableSize;
    CHAR16  *VarName = NULL;
    ELOG_VARIABLE_STRUC  *ClrElogVar = NULL;
    EFI_TIME ELogTimeStamp;
    UINT8 EvtLogCount = 0,i;
    UINT32 VarAttribute;
        
    //clear all system event log variable
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(  L"SysEventLogCount",\
                                &gLenovoGlobalSmiFlashSaveVarGuid,\
                                &VarAttribute, \
                                &VariableSize, \
                                &EvtLogCount);
    if(EFI_ERROR(Status)) return Status;
    
    for( i = 0; i < EvtLogCount; i++ ){
        Status = pSmst->SmmAllocatePool (EfiRuntimeServicesData, 5*sizeof(CHAR16), &VarName);
        if(EFI_ERROR(Status)) break;
        MemSet(VarName, 5*sizeof(CHAR16), 0);
        Swprintf(VarName,L"SEL%02x",i);
        
        Status = pRS->SetVariable(
                            VarName,
                            &gLEMSysELogVariableGuid,
                            0,
                            0,
                            NULL
                         );
        if(VarName)  pSmst->SmmFreePool(VarName);   
    }
    
    //reset EvtLogCount = 0
    EvtLogCount = 0;
    Status = pRS->SetVariable (
                        L"SysEventLogCount",
                        &gLenovoGlobalSmiFlashSaveVarGuid,
                        VarAttribute,
                        VariableSize,
                        &EvtLogCount);
    
    Status = pSmst->SmmAllocatePool (EfiRuntimeServicesData, sizeof(ELOG_VARIABLE_STRUC), &ClrElogVar);
    MemSet(ClrElogVar, sizeof(ELOG_VARIABLE_STRUC), 0);    
    pRS->GetTime(&ELogTimeStamp,NULL);
    
    ClrElogVar->Month = ELogTimeStamp.Month;
    ClrElogVar->Day = ELogTimeStamp.Day;
    ClrElogVar->Year = ELogTimeStamp.Year;
    ClrElogVar->Hour = ELogTimeStamp.Hour;
    ClrElogVar->Minute = ELogTimeStamp.Minute;
    ClrElogVar->Second = ELogTimeStamp.Second;
    
    //set "System Event Log Cleared" log
    Status = pRS->SetVariable(
                     L"LemClearSysEventLog",
                     &gLEMSysELogVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(ELOG_VARIABLE_STRUC),
                     ClrElogVar
                     ); 
    if(!EFI_ERROR(Status))
        ReInitElogType15AccessMethodAddress(ClrElogVar);
    pSmst->SmmFreePool(ClrElogVar);
       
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
