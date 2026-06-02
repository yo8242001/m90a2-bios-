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

//******************************************************************************
// $Header:\Universal\LEMOFBD\OemSetup\OFBDStoreRestoreSetup.c   2013/8/6 19:20:03    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/8/6 19:20:10 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMOFBD\OemSetup\OFBDStoreRestoreSetup.c $
//
// 1. 2013/8/6 19:20:20	 DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OFBDStoreRestoreSetup.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <efi.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <SMM.h>
#include "OEMSETUP.h"
#include <GenericVar.h>
#include <OemExBootOrderCommon.h>
#include <Library\LEMNvramLib.h>
#include <OfbdFuncInc.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
NVAR* NvGetFirstValid(NVRAM_STORE_INFO *pInfo);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8 *pBackupStdDefaultsData = NULL;
UINTN BackupStdDefaultsSize = 0;
EFI_GUID AmiDefaultsVariableGuid1 = AMI_DEFAULTS_VAR_GUID;


STORE_OEMEXBOOTORDER_STRUCT OemExBootOrderItemVar[] = \
                            {{ExPrimaryBootOrderVarName,0x00,NULL},\
                             {ExErrorBootOrderVarName, 0x00,NULL},\
                             {ExAutoMaticBootOrderVarName,0x00,NULL},\
                             {ExManufactureBootOrderVarName,0x00,NULL},\
                             //need save default oemexboot order...
                             {ExDefaultPrimayBootSeqVarName, 0x00,NULL},\
                             {ExDefaultErrorBootSeqVarName, 0x00,NULL},\
                             {ExDefaultAutoMaticBootSeqVarName,0x00,NULL},\
                             {ExDefaultManufactureBootSeqVarName,0x00,NULL}\
                            };
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   RestoreLenovoBootSequenceVar
    Description:This function will restore lenovo boot sequence when /sp command..
    
    @param[in] 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
RestoreLenovoBootSequenceVar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8  Index;
    
    for(Index =0; Index<sizeof(OemExBootOrderItemVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++)
    {
        if(OemExBootOrderItemVar[Index].VarSize ==0)    continue;
        
        Status = pRS->SetVariable( \
                     OemExBootOrderItemVar[Index].VarName,\
                     &gExBootManagerGuid,\
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,\
                     OemExBootOrderItemVar[Index].VarSize,\
                     OemExBootOrderItemVar[Index].VarAddr\
                     );    
    }
    return  Status;        
}
 
/**
    Procedure:   SaveLenovoBootSequenceVar
    Description: This function will save lenovo boot sequence when /sp command.
    
    @param[in] 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
SaveLenovoBootSequenceVar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8  Index;
  
    for(Index =0; Index<sizeof(OemExBootOrderItemVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++)
    {
        OemExBootOrderItemVar[Index].VarSize =0;
        
        Status = pRS->GetVariable(
                    OemExBootOrderItemVar[Index].VarName,
                    &gExBootManagerGuid,
                    NULL,
                    &OemExBootOrderItemVar[Index].VarSize,
                    NULL
                   );

        if(Status != EFI_BUFFER_TOO_SMALL) {OemExBootOrderItemVar[Index].VarSize =0; continue;}

        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, OemExBootOrderItemVar[Index].VarSize, (void**)&(OemExBootOrderItemVar[Index].VarAddr));
       
        Status = pRS->GetVariable(
                    OemExBootOrderItemVar[Index].VarName,
                    &gExBootManagerGuid,
                    NULL,
                    &OemExBootOrderItemVar[Index].VarSize,
                    OemExBootOrderItemVar[Index].VarAddr
                   );
        if(EFI_ERROR(Status)){
            OemExBootOrderItemVar[Index].VarSize =0;
            //MemFreePointer((VOID**) &(OemExBootOrderItemVar[Index].VarAddr));
        }
    }
    return  Status;
}
  
/**
    Procedure:   LemOfbdStoreSetupFunction
    Description: This function will support /sp command,save the bios setting.
    
    @param[in] 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
LemOfbdStoreSetupFunction()
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    NVAR                *pSetupVar;
    NVRAM_STORE_INFO    BackupStoreInfo;
    EFI_GUID            *pVariableGuid;
    CHAR16              pVariableName[32];
    UINT8               *pTempBuffer, *pTempVariableData = NULL, *pBackupSetupData = NULL;
    UINTN               VariableSize, StdDefaultSize,TempVariableDataSize,NameLength;
    UINT8               i=0, ii=0;
    
    //Get Std Default variable data and size
    StdDefaultSize = 0;
    Status = pRS->GetVariable(
		L"StdDefaults",
		&AmiDefaultsVariableGuid1,
		NULL,
		&StdDefaultSize,
		NULL
		);
    if(Status != EFI_BUFFER_TOO_SMALL)
        goto Exit;

    BackupStdDefaultsSize = StdDefaultSize; //record the last Std Default variable buffer size

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BackupStdDefaultsSize, (VOID**)&pBackupStdDefaultsData);
    if(EFI_ERROR(Status)) goto Exit;
        
    Status = pRS->GetVariable(
		    L"StdDefaults",
		    &AmiDefaultsVariableGuid1,
		    NULL,
		    &BackupStdDefaultsSize,
		    pBackupStdDefaultsData
		    );
    if(EFI_ERROR(Status)) {
        pSmst->SmmFreePool(pBackupStdDefaultsData);
        pBackupStdDefaultsData = NULL;
        goto Exit;
    }

    //init BackupStoreInfo
    BackupStoreInfo.NvramAddress = pBackupStdDefaultsData;
    BackupStoreInfo.NvramSize = BackupStdDefaultsSize;
    BackupStoreInfo.pEndOfVars = BackupStoreInfo.NvramAddress + BackupStoreInfo.NvramSize;
    BackupStoreInfo.pFirstVar = BackupStoreInfo.NvramAddress;
    BackupStoreInfo.NvramGuidsAddress = (EFI_GUID*)(BackupStoreInfo.pEndOfVars - sizeof(EFI_GUID));

    //Get and Update them to real Nvram Data
    pSetupVar = NvGetFirstValid(&BackupStoreInfo);
	for(; pSetupVar; pSetupVar=NvGetNextValid(pSetupVar,&BackupStoreInfo)) {
        pVariableGuid = NvGetGuid(pSetupVar,&BackupStoreInfo);
        pTempBuffer = (UINT8*)NvGetName(pSetupVar);
        NameLength = Strlen(pTempBuffer) + 1;
        for(ii=0; ii<32; ii++) pVariableName[ii] = 0x00; //clear buffer to 0
        for(ii=0; ii<32 && *pTempBuffer; ii++, pTempBuffer++) pVariableName[ii] = (CHAR16)(*pTempBuffer);

        //point to the real data
        pBackupSetupData = (UINT8*)NvGetData(pSetupVar,NameLength,&TempVariableDataSize,&BackupStoreInfo); 
        if(pBackupSetupData == NULL) continue;

        VariableSize = 0x00;
        Status = pRS->GetVariable(
                 pVariableName,
                 pVariableGuid,
		         NULL,
		         &VariableSize,
		         NULL
		         );
        if(Status != EFI_BUFFER_TOO_SMALL) continue;

        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableSize, (VOID**)&pTempVariableData);
        if(EFI_ERROR(Status)) continue;

        Status = pRS->GetVariable(
                     pVariableName,
                     pVariableGuid,
                     NULL,
                     &VariableSize,
                     pTempVariableData
                     );
        if(!EFI_ERROR(Status)) {
            //update to current setup setting...
            MemCpy((VOID*)pBackupSetupData, (VOID*)pTempVariableData, ((TempVariableDataSize<VariableSize) ?  TempVariableDataSize : VariableSize));
        }

        if(pTempVariableData != NULL) {
            pSmst->SmmFreePool(pTempVariableData);
            pTempVariableData = NULL;
        }
    }
	
	Status = SaveLenovoBootSequenceVar();

Exit:
    //at last, return success
    Status = EFI_SUCCESS;
    
    return Status;
}
 
/**
    Procedure:   LemOfbdReStoreSetupFunction
    Description: This function will support /sp command,restore the bios setting.
    
    @param[in] 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
LemOfbdReStoreSetupFunction()
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    UINT8               *pNewStdDefaultsData = NULL;
    NVAR                *pSetupVar,*pBackupSetupVar;
    NVRAM_STORE_INFO    BackupStoreInfo,CurrentStoreInfo;
    EFI_GUID            *pVariableGuid1,*pVariableGuid2;
    CHAR16              pVariableName[32];
    UINT8               *pTempBuffer,*pTempBuffer1, *pTempBuffer2, *pTempVariableData = NULL,*pCurrentSetupData = NULL,*pBackupSetupData = NULL;
    UINTN               NewStdDefaultsSize,TempVariableDataSize1,TempVariableDataSize2,NameLength1,NameLength2;
    UINT8               i=0, ii=0;
    UINT8               SetupDataChecksumErrorFlag;
    UINTN               VariableSize;
//    EFI_GUID            guidEfiVar = EFI_GLOBAL_VARIABLE;
    
// >>
//Add a flag for restore Setup Data.Update ++
    UINT8               RestoreSetupDataFlag;
// <<
    UINT32              Attributes = 0;

    //Point to data buffer
    if(pBackupStdDefaultsData == NULL) goto Exit;
    
    //check input data size
    NewStdDefaultsSize = 0;
    Status = pRS->GetVariable(
		L"StdDefaults",
		&AmiDefaultsVariableGuid1,
		NULL,
		&NewStdDefaultsSize,
		NULL
		);
    if(Status != EFI_BUFFER_TOO_SMALL) 
        goto Exit;

    pNewStdDefaultsData = NULL;
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, NewStdDefaultsSize, (VOID**)&pNewStdDefaultsData);
    if(EFI_ERROR(Status)) goto Exit;

    Status = pRS->GetVariable(
		    L"StdDefaults",
		    &AmiDefaultsVariableGuid1,
		    NULL,
		    &NewStdDefaultsSize,
		    pNewStdDefaultsData
		    );
    if(EFI_ERROR(Status)) {
        pSmst->SmmFreePool(pNewStdDefaultsData);
        pNewStdDefaultsData = NULL;
        goto Exit;
    }
    
    //init BackupStoreInfo
    BackupStoreInfo.NvramAddress = pBackupStdDefaultsData;
    BackupStoreInfo.NvramSize = BackupStdDefaultsSize;
    BackupStoreInfo.pEndOfVars = BackupStoreInfo.NvramAddress + BackupStoreInfo.NvramSize;
    BackupStoreInfo.pFirstVar = BackupStoreInfo.NvramAddress;
    BackupStoreInfo.NvramGuidsAddress = (EFI_GUID*)(BackupStoreInfo.pEndOfVars - sizeof(EFI_GUID));

    //init CurrentStoreInfo
    CurrentStoreInfo.NvramAddress = pNewStdDefaultsData;
    CurrentStoreInfo.NvramSize = NewStdDefaultsSize;
    CurrentStoreInfo.pEndOfVars = CurrentStoreInfo.NvramAddress + CurrentStoreInfo.NvramSize;
    CurrentStoreInfo.pFirstVar = CurrentStoreInfo.NvramAddress;
    CurrentStoreInfo.NvramGuidsAddress = (EFI_GUID*)(CurrentStoreInfo.pEndOfVars - sizeof(EFI_GUID));

    pSetupVar = NvGetFirstValid(&CurrentStoreInfo);
	for(; pSetupVar; pSetupVar=NvGetNextValid(pSetupVar,&CurrentStoreInfo)) {
        pVariableGuid1 = NvGetGuid(pSetupVar,&CurrentStoreInfo);
        pTempBuffer = (UINT8*)NvGetName(pSetupVar);
        pTempBuffer1 = pTempBuffer;
        for(ii=0; ii<32; ii++) pVariableName[ii] = 0x00; //clear buffer to 0
        for(ii=0; ii<32 && *pTempBuffer; ii++, pTempBuffer++) pVariableName[ii] = (CHAR16)(*pTempBuffer);

        //point to the real data in CurrentStoreInfo.
        NameLength1 = Strlen(pTempBuffer1) + 1;
        pCurrentSetupData = NULL;
        pCurrentSetupData = (UINT8*)NvGetData(pSetupVar,NameLength1,&TempVariableDataSize1,&CurrentStoreInfo); 
        if(pCurrentSetupData == NULL) continue;

        //reach match Var in BackupStoreInfo.
        pBackupSetupVar = NvGetFirstValid(&BackupStoreInfo);
	    for(; pBackupSetupVar; pBackupSetupVar=NvGetNextValid(pBackupSetupVar,&BackupStoreInfo)) {
            //compare GUID.
            pVariableGuid2 = NvGetGuid(pBackupSetupVar,&BackupStoreInfo);
            if(MemCmp(pVariableGuid1,pVariableGuid2,sizeof(EFI_GUID)) != 0) continue;

            //compare NAME..
            pTempBuffer2 = (UINT8*)NvGetName(pBackupSetupVar);
            if(Strcmp(pTempBuffer1,pTempBuffer2) != 0) continue;

            //GET real data in BackupStoreInfo
            NameLength2 = Strlen(pTempBuffer2) + 1;
            pBackupSetupData = NULL;
            pBackupSetupData = (UINT8*)NvGetData(pBackupSetupVar,NameLength2,&TempVariableDataSize2,&BackupStoreInfo);  
            break;  
        }
        
        //cann't found match Var.
        if(pBackupSetupVar == NULL) continue;
        
        //try to restore previous setting
        pTempVariableData = NULL;
		
		//Mutiple language >>>
        //if(IsVarPlatformLangCH(pTempBuffer2,pBackupSetupData))
        //    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, TempVariableDataSize1+1, (VOID**)&pTempVariableData);
        //else
		//Mutiple language <<<

        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, TempVariableDataSize1, (VOID**)&pTempVariableData);
        if(EFI_ERROR(Status)) continue;

        if(pCurrentSetupData != NULL ) {
            MemCpy(pTempVariableData,pCurrentSetupData,TempVariableDataSize1);
            pCurrentSetupData = NULL;
        }

        if(pBackupSetupData != NULL ) {
            MemCpy(pTempVariableData,pBackupSetupData,((TempVariableDataSize1<TempVariableDataSize2) ? TempVariableDataSize1 : TempVariableDataSize2));
		    //Mutiple language >>>
            //if(IsVarPlatformLangCH(pTempBuffer2,pBackupSetupData)) {
            //    pTempVariableData[TempVariableDataSize2] = 0; //NULL
            //    TempVariableDataSize1++; //7 characters for ch
            //}
		    //Mutiple language <<<
            pBackupSetupData = NULL;
        }
        
        {
            UINT8 *TempVariableData = NULL;
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, TempVariableDataSize1, (VOID**)&TempVariableData);
            if(!EFI_ERROR(Status)){
                //Get Variable Attributes
                Status = pRS->GetVariable(pVariableName, pVariableGuid1, &Attributes, &TempVariableDataSize1, TempVariableData);
                if(EFI_ERROR(Status)){
                    NvGetAttributesFromNvar(pSetupVar,&CurrentStoreInfo,&Attributes);
                    Attributes |= EFI_VARIABLE_NON_VOLATILE;
                }
                //Free Pool
                if(TempVariableData != NULL) {
                    pSmst->SmmFreePool(TempVariableData);
                    TempVariableData = NULL;
                }
            }
        }
        
        Status = pRS->SetVariable(
                       pVariableName,
                       pVariableGuid1,
                       Attributes,
                       TempVariableDataSize1,
                       pTempVariableData
                      );

        if(pTempVariableData != NULL) {
            pSmst->SmmFreePool(pTempVariableData);
            pTempVariableData = NULL;
        }

    }

    //free pNewStdDefaultsData pointer
    if(pNewStdDefaultsData != NULL) { 
        pSmst->SmmFreePool(pNewStdDefaultsData);
        pNewStdDefaultsData = NULL;
    }

    //free pBackupStdDefaultsData pointer
    if(pBackupStdDefaultsData != NULL) { 
        pSmst->SmmFreePool(pBackupStdDefaultsData);
        pBackupStdDefaultsData = NULL;
    }

    BackupStdDefaultsSize = 0;

    Status = RestoreLenovoBootSequenceVar();
    
    //no the checksum error occured.
    SetupDataChecksumErrorFlag = 0; //If run afudos /sp,no error occured.
	VariableSize = sizeof(UINT8);
//    Status = pRS->SetVariable(
//                    LemSetupCheckSumErrorFlagVarName,
//                    &gLenovoGlobalVariableGuid,
//                    VARATTRIBUTES_NV_BS_RS,
//                    VariableSize,
//                    &SetupDataChecksumErrorFlag
//		            );

// >>
//Add a flag for restore Setup Data.Update ++
    RestoreSetupDataFlag = 1; 
	VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
                    L"RestoreSetupDataFlag",
                    &gLenovoGlobalVariableGuid,
                    VARATTRIBUTES_NV_BS_RS,
                    VariableSize,
                    &RestoreSetupDataFlag
		            );

Exit:
    //at last, return success
    Status = EFI_SUCCESS;
    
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
