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
// $Header:\LenovoPkg\Universal\LmSmbios\SmbiosElogType15\AccessMethodAddressInit.c   2017/5/10 10:00:15 $
//
// $Revision: 1 $
//
// $Date:2017/5/10 10:03:37  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AccessMethodAddressInit.c
//
// Description: 
//		simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <LEMCommonDef.h>
#include <LEMSystemEventLog.h>
#include <Library\OEMEMLib.h>
#include <Library\BaseLib.h>
#include "SmbiosElogSupport.h"
#include "SmbiosElogType15.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static EFI_GUID             gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   FillGpnvErrorHeaderTimes
    Description:   
    
    @param[in][out]EFI_GPNV_ERROR_EVENT    *Header,
    @param[in]ELOG_VARIABLE_STRUC   *ElogVar
    
    @retval VOID
    
**/
VOID
FillGpnvErrorHeaderTimes(
  IN OUT    EFI_GPNV_ERROR_EVENT    *Header,
  IN        ELOG_VARIABLE_STRUC   *ElogVar
)
{
    Header->Month  = DecimalToBcd8(ElogVar->Month);
    Header->Day    = DecimalToBcd8(ElogVar->Day);
    Header->Hour   = DecimalToBcd8(ElogVar->Hour);
    Header->Minute = DecimalToBcd8(ElogVar->Minute);
    Header->Second = DecimalToBcd8(ElogVar->Second);
    Header->Year   = DecimalToBcd8(ElogVar->Year%100);
    
    return;
}

/**
    Procedure:   AccessMethodAddressInit
    Description:  
    
    @param[in]UINT8      *AccessMethodAddress,
    @param[in]UINT16     TotalLength,
    @param[in]UINT32     *EvtLogPostErrorTotalNum
    
    @retval VOID
    
**/
VOID
AccessMethodAddressInit(
  IN UINT8      *AccessMethodAddress,
  IN UINT16     TotalLength,
  IN UINT32     *EvtLogPostErrorTotalNum
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarNameSize = 2, VariableSize, Result;
    UINTN                       MaxVarNameSize;
    CHAR16                      *VarName = NULL, *OldVarName = NULL;
    UINT8                       *VariableData;
    UINT32                      VariableAttr;
    EFI_GUID                    VarGuid;
    UINT8                       *StartAdd = AccessMethodAddress;
    UINT8                       *CurrentAdd = AccessMethodAddress;
    ALL_GPNV_ERROR              *AllGpnvError = NULL;
    EFI_GPNV_ERROR_EVENT        *EfiGpnvErrorEvent = NULL;
    UINT8                       POSTBit;
    UINT32                      PostErrorTotalNum = 0;
    
    pBS->CopyMem( CurrentAdd, (UINT8*)(&GPNVErrorLogHeaderType1), sizeof(EFI_GPNV_ERROR_HEADER_TYPE1) );
    CurrentAdd = CurrentAdd + sizeof(EFI_GPNV_ERROR_HEADER_TYPE1);
    
    VarNameSize = MaxVarNameSize = 100;
    
    Status = pBS->AllocatePool (
            EfiBootServicesData,
            VarNameSize, &VarName
    );
    if(EFI_ERROR(Status)) return;
    
    // search system event log variable
    VarName[0] = 0;
    do{
        VarNameSize = MaxVarNameSize;
        
        Status = pRS->GetNextVariableName(&VarNameSize,
                        VarName, &VarGuid);
        
        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            // Keep the old variable name for next search
            OldVarName = VarName;
            
            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VarNameSize, &VarName);
            
            if(EFI_ERROR(Status)) return;
            
            MemCpy(VarName, OldVarName, VarNameSize);
            MaxVarNameSize = VarNameSize;
            
            continue;
        }
        else if(!EFI_ERROR(Status))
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
            
            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VariableSize, &VariableData);
            
            if(EFI_ERROR(Status))
                continue;
            
            Status = pRS->GetVariable(VarName, &VarGuid, \
                            &VariableAttr, &VariableSize, \
                            VariableData);
            if(EFI_ERROR(Status))
            {
                pBS->FreePool(VariableData);
                continue;
            }
            
            if(StrCmp(VarName, L"LemClearSysEventLog")){//Check is it normal system event log or "System Event Log Cleared" log
                if((CurrentAdd + sizeof(EFI_GPNV_ERROR_EVENT) + sizeof(POST_RESULTS_BITMAP_DATA) - StartAdd) >= TotalLength) break;
                
                AllGpnvError = (ALL_GPNV_ERROR *)CurrentAdd;
                
                AllGpnvError->Header.EventType = EFI_EVENT_LOG_TYPE_POST_ERROR;
                AllGpnvError->Header.Length = sizeof(EFI_GPNV_ERROR_EVENT) + sizeof(POST_RESULTS_BITMAP_DATA);
                FillGpnvErrorHeaderTimes(&AllGpnvError->Header, (ELOG_VARIABLE_STRUC*)VariableData);
                
                POSTBit = ((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum;
                if(POSTBit > 63) continue;
                if(POSTBit > 31){
                    AllGpnvError->Data.PostResults.Bitmap1 = 0;
                    AllGpnvError->Data.PostResults.Bitmap2 = 1 << (POSTBit - 32);
                }else{
                    AllGpnvError->Data.PostResults.Bitmap2 = 0;
                    AllGpnvError->Data.PostResults.Bitmap1 = 1 << (POSTBit);
                }
                
                AllGpnvError->Data.PostResults.Bitmap1 = AllGpnvError->Data.PostResults.Bitmap1 | 
                                                        EFI_POST_BITMAP_DW1_SECOND_DWORD_VALID;
                
                PostErrorTotalNum++;
                CurrentAdd = CurrentAdd + sizeof(EFI_GPNV_ERROR_EVENT) + sizeof(POST_RESULTS_BITMAP_DATA);
            }else{
                if((CurrentAdd + sizeof(EFI_GPNV_ERROR_EVENT) - StartAdd) >= TotalLength) break;
                
                EfiGpnvErrorEvent = (EFI_GPNV_ERROR_EVENT *)CurrentAdd;
                EfiGpnvErrorEvent->EventType = EFI_EVENT_LOG_TYPE_LOG_AREA_RESET;
                EfiGpnvErrorEvent->Length = sizeof(EFI_GPNV_ERROR_EVENT);
                FillGpnvErrorHeaderTimes(EfiGpnvErrorEvent, (ELOG_VARIABLE_STRUC*)VariableData);
                
                CurrentAdd = CurrentAdd + sizeof(EFI_GPNV_ERROR_EVENT);
            }
            
            pBS->FreePool(VariableData);
        }
        else break;
    }while(Status != EFI_NOT_FOUND);
    
    *EvtLogPostErrorTotalNum = PostErrorTotalNum;
    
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
