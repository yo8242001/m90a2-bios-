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
// $Header:\Universal\LEMSecureFlash\KeepSetupData\KeepSetupData.c  2014/3/14 11:23:17  IvanHu $
//
// $Revision: 1 $
//
// $Date: 2014/3/14 11:23:17 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMSecureFlash\KeepSetupData\KeepSetupData.c $
//
// 2. 2014/6/12 16:16:52  DerekLun
// [TAG]    LEM_D20140612_CAPSULE0162ERROR
// [Symptom]0162 error will show with command afudos /n /sp /capsule.
//
// 1. 2014/3/14 11:23:17  IvanHu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: KeepSetupData.c
//
// Description: 
//   This file will keep setup data when processing secure flash with capsule mode.
//
//<AMI_FHDR_END>
//******************************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <AmiDxeLib.h>
#include <Token.h>
#include <Setup.h>
#include <GenericVar.h>
#include <OemExBootOrderCommon.h>
#include <NVRAM\NVRAM.h>
#include <Library\LEMNvramLib.h> 
#include <Protocol\LEMPostFlagProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
AMITSESETUP AmiTseData;
UINT32 AmiTseAttr = 0;
BOOLEAN RestoreAmiTseData = TRUE;

EFI_GUID gAmiTseSetupGuid = AMITSESETUP_GUID;
static AMI_NVRAM_CONTROL_PROTOCOL *NvramControl;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
UINT8 *pBackupStdDefaultsData = NULL;
UINTN BackupStdDefaultsSize = 0;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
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
//WFU_20150507_1 +
BOOLEAN CheckWFUFlag();
//WFU_20150507_1 -
 
/**
    Procedure:   RestoreLenovoBootSequenceVar
    Description: This function will restore lenovo boot sequence when /sp command.
    
    @param[in] 
    
    @retval  EFI_STATUS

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
    Description: This function will save lenovo boot sequence when /sp command..
    
    @param[in] 
    
    @retval  EFI_STATUS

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

//WFU_20150507_1 +
static BOOLEAN CheckWFUFlag()
{
#if SUPPORT_ESRT
    EFI_STATUS   	Status;
    UINTN        	VariableSize = 0;
    UINT8        	WFUFlag =0;
//    SETUP_DATA   SetupData;
//    EFI_GUID     gSetupGuid  = SETUP_GUID;
	extern EFI_GUID gAmiGlobalVariableGuid;
                                              
            VariableSize = sizeof(UINT8);
            Status = pRS->GetVariable(
                                L"WinFWUpdate",
                                &gAmiGlobalVariableGuid,
                                NULL,
                                &VariableSize,
                                &WFUFlag
                                );  
	if ((!EFI_ERROR(Status)) && (WFUFlag == 1)) return TRUE;
#endif
	return FALSE;
}
//WFU_20150507_1 -
 
/**
    Procedure:   BeforeSecureFlashStoreSetupFunction
    Description: This function will store setup value before flash.
    
    @param[in] 
    
    @retval  EFI_STATUS

**/
EFI_STATUS
BeforeSecureFlashStoreSetupFunction()
{
	EFI_STATUS          Status;
	
	NVAR                *pSetupVar;
	NVRAM_STORE_INFO    BackupStoreInfo;
	EFI_GUID            *pVariableGuid;
	EFI_GUID            AmiDefaultsVariableGuid = AMI_DEFAULTS_VAR_GUID;
	CHAR16              pVariableName[32];
	UINTN           	TempVariableDataSize,VariableSize,DataSize,StdDefaultSize,NameLength;
	UINT32 		 		Command = 0;	
	UINT8               i=0, ii=0;
	UINT8               *pTempBuffer = NULL, *pTempVariableData = NULL, *pBackupSetupData = NULL;
	
	LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
	UINT32              LEMBootMode = 0xFFFFFFFF;
	
	//1, Check if is capsule mode ? if no return;
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMBootMode, sizeof(UINT32), &LEMBootMode);
    }
    
	if(LEMBootMode != BOOT_ON_FLASH_UPDATE) return EFI_SUCCESS;
	
	NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
	if(NvramControl!=NULL)
	    NvramControl->ShowBootTimeVariables(TRUE);
	
	//2, Check if /sp command
	DataSize = sizeof(UINT32);
	Status = pRS->GetVariable ( LemAfudosCommandVarName, \
	    	                    &gLenovoGlobalVariableGuid, \
	    	                    NULL, \
	    	                    &DataSize, \
	    	                    &Command);
	LEM_DEBUG (( DEBUG_VERBOSE, "\n[LEM] BeforeSecureFlashStoreSetupFunction LemAfudosCommandVarName Command = %x,Status = %r \n",Command, Status));

#if ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT	
//	if(!CheckWFUFlag()) 
	    goto StoreSetupFunExit;  
#else	    
//WFU_20150507_1 +	
	if(((EFI_ERROR(Status)) || !(Command & 0x800))&&(!CheckWFUFlag())) 
//WFU_20150507_1 -
	    goto StoreSetupFunExit;  //#define OFBD_TC_CFG_SETUPRESERVE	BIT11
#endif
	
	//3, Get Std Default variable data and size
	StdDefaultSize = 0;
	Status = pRS->GetVariable(
			L"StdDefaults",
			&AmiDefaultsVariableGuid,
			NULL,
			&StdDefaultSize,
			NULL);
	if(Status != EFI_BUFFER_TOO_SMALL)
		goto StoreSetupFunExit;
	
	BackupStdDefaultsSize = StdDefaultSize; //record the last Std Default variable buffer size

	Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, BackupStdDefaultsSize, (VOID**)&pBackupStdDefaultsData);
	
	Status = pRS->GetVariable(
			    L"StdDefaults",
			    &AmiDefaultsVariableGuid,
			    NULL,
			    &BackupStdDefaultsSize,
			    pBackupStdDefaultsData
			    );
	if(EFI_ERROR(Status)) {
	    pBackupStdDefaultsData = NULL;
	    goto StoreSetupFunExit;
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
    
    VariableSize = sizeof(AMITSESETUP);
    MemSet(&AmiTseData, VariableSize , 0);
    Status = pRS->GetVariable ( 
                        L"AMITSESetup", 
                        &gAmiTseSetupGuid, 
                        &AmiTseAttr, 
                        &VariableSize, 
                        &AmiTseData );
    if(EFI_ERROR(Status)) RestoreAmiTseData = FALSE;
    
    //boot sequence store, restore handle by FlashKeepSpecialItems.c when PLDM module enabled
    //RestoreBootSequenceVar SaveBootSequenceVar
    Status = SaveLenovoBootSequenceVar();
    
StoreSetupFunExit:
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(FALSE);
    //At last return
    return EFI_SUCCESS;
}
 
/**
    Procedure:   AfterSecureFlashReStoreSetupFunction
    Description: This function will restore setup value after flash.
    
    @param[in] 
    
    @retval  EFI_STATUS

**/
EFI_STATUS
AfterSecureFlashReStoreSetupFunction()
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
    UINT32              Attributes = 0;

    //Point to data buffer
    if(pBackupStdDefaultsData == NULL){ 
//        return EFI_SUCCESS;
        goto ReStoreSetupFunExit;
    }
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(TRUE);
    
    //check input data size
    NewStdDefaultsSize = 0;
    Status = pRS->GetVariable(
		L"StdDefaults",
		&AmiDefaultsVariableGuid,
		NULL,
		&NewStdDefaultsSize,
		NULL
		);
    if(Status != EFI_BUFFER_TOO_SMALL) 
        goto ReStoreSetupFunExit;

    pNewStdDefaultsData = NULL;
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, NewStdDefaultsSize, (VOID**)&pNewStdDefaultsData);
    if(EFI_ERROR(Status)) goto ReStoreSetupFunExit;    

    Status = pRS->GetVariable(
		    L"StdDefaults",
		    &AmiDefaultsVariableGuid,
		    NULL,
		    &NewStdDefaultsSize,
		    pNewStdDefaultsData
		    );
    if(EFI_ERROR(Status)) {
        pSmst->SmmFreePool(pNewStdDefaultsData);
        pNewStdDefaultsData = NULL;
        goto ReStoreSetupFunExit;  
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
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, TempVariableDataSize1, (VOID**)&pTempVariableData);
        if(EFI_ERROR(Status)) continue;

        if(pCurrentSetupData != NULL ) {
            MemCpy(pTempVariableData,pCurrentSetupData,TempVariableDataSize1);
            pCurrentSetupData = NULL;
        }

        if(pBackupSetupData != NULL ) {
            MemCpy(pTempVariableData,pBackupSetupData,((TempVariableDataSize1<TempVariableDataSize2) ? TempVariableDataSize1 : TempVariableDataSize2));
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

    //no the checksum error occured.
    SetupDataChecksumErrorFlag = 0; //If run afudos /sp,no error occured.
	VariableSize = sizeof(UINT8);
//[Add]LEM_D20140612_CAPSULE0162ERROR Start    
//        Status = pRS->SetVariable(
//                        LemSetupCheckSumErrorFlagVarName,
//                        &gLenovoGlobalVariableGuid,
//                        VARATTRIBUTES_NV_BS_RS,
//                        VariableSize,
//                        &SetupDataChecksumErrorFlag
//    		            );
//[Add]LEM_D20140612_CAPSULE0162ERROR End

    VariableSize = sizeof(AMITSESETUP);
    if(RestoreAmiTseData == TRUE)
        Status = pRS->SetVariable ( 
                    L"AMITSESetup", 
                    &gAmiTseSetupGuid, 
                    AmiTseAttr, 
                    VariableSize, 
                    &AmiTseData );
    
    //boot sequence store, restore handle by FlashKeepSpecialItems.c when PLDM module enabled
    //RestoreBootSequenceVar SaveBootSequenceVar
    Status = RestoreLenovoBootSequenceVar();
    
ReStoreSetupFunExit:
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(FALSE);
    
    return EFI_SUCCESS;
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
