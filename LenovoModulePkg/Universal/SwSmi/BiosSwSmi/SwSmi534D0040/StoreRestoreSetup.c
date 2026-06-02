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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0040\StoreRestoreSetup.c   2013/11/20 15:40:26   DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/20 15:43:51 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0040\StoreRestoreSetup.c $
//
// 2. 2014/6/12 16:16:52  DerekLun
// [TAG]    LEM_D20140612_CAPSULE0162ERROR
// [Symptom]0162 error will show with command afudos /n /sp /capsule.
//
// 1. 2013/11/20 15:40:19	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: StoreRestoreSetup.c
//
// Description: 
//		Srdos will use this smi .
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
#include <Setup.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <GenericVar.h>
#include <OemExBootOrderCommon.h>
#include <Library\LEMNvramLib.h> 
#include <AMIVfr.h>
#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg\Include\SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#include "AmiModulePkg\SecureBoot\SecureBoot.h"
#endif
#endif

#include <SwSmi534D0040.h>

#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID gExBootManagerGuid;
NVAR* NvGetFirstValid(NVRAM_STORE_INFO *pInfo);

#ifndef AMI_SECURE_BOOT_SETUP_VAR
#define AMI_SECURE_BOOT_SETUP_VAR  L"SecureBootSetup"
#endif
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//typedef struct _STORE_OEMEXBOOTORDER_STRUCT{
//    CHAR16 * VarName;
//    UINTN    VarSize;
//}STORE_OEMEXBOOTORDER_STRUCT;

EFI_GUID AmiDefaultsVariableGuid1 = AMI_DEFAULTS_VAR_GUID;

STORE_OEMEXBOOTORDER_STRUCT OemExBootOrderItemVar[] = {{ExPrimaryBootOrderVarName,0x00, NULL},\
                                                       {ExErrorBootOrderVarName, 0x00, NULL},\
                                                       {ExAutoMaticBootOrderVarName,0x00, NULL},\
                                                       {ExManufactureBootOrderVarName,0x00, NULL},\
                                                       //need save default oemexboot order...
                                                       {ExDefaultPrimayBootSeqVarName, 0x00, NULL},\
                                                       {ExDefaultErrorBootSeqVarName, 0x00, NULL},\
                                                       {ExDefaultAutoMaticBootSeqVarName,0x00, NULL},\
                                                       {ExDefaultManufactureBootSeqVarName,0x00, NULL}\
                                                      };



//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   HandleLenovoBootSequence
    Description: Get boot order size or boot order data.
       
    @param[in] UINTN * AllStoreSize,
    @param[in] UINT8 * DataBuffer ,
    @param[in] UINT8 * BBSNumbers
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SaveLenovoBootSequence(
  IN  UINTN * AllStoreSize,
  IN  UINT8 * DataBuffer ,
  IN  UINT8 * BBSNumbers
)
{
    EFI_STATUS    Status;
    UINT8    Index =0, *BootDataBuffer = NULL;
    UINTN    Size = 0;
  
    //Get oemexbootorder size
        
    if(DataBuffer == NULL){ //Just get size
        
        for(Index =0; Index<sizeof(OemExBootOrderItemVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++){
            OemExBootOrderItemVar[Index].VarSize =0;
            
            Status = pRS->GetVariable(OemExBootOrderItemVar[Index].VarName,
                        &gExBootManagerGuid,
                        NULL,
                        &OemExBootOrderItemVar[Index].VarSize,
                        NULL
                       );

            if(Status != EFI_BUFFER_TOO_SMALL) {OemExBootOrderItemVar[Index].VarSize =0; continue;}
    
            *AllStoreSize += OemExBootOrderItemVar[Index].VarSize;
            
            *BBSNumbers +=1;
        }
    }else{
        BootDataBuffer = DataBuffer;
        for(Index =0; Index<sizeof(OemExBootOrderItemVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++){
            Status = pRS->GetVariable(OemExBootOrderItemVar[Index].VarName,
                        &gExBootManagerGuid,
                        NULL,
                        &OemExBootOrderItemVar[Index].VarSize,
                        BootDataBuffer
                       );

            if(EFI_ERROR(Status))  continue;
    
            BootDataBuffer = BootDataBuffer + OemExBootOrderItemVar[Index].VarSize;
        
            //record the size.
            *(UINTN*)BootDataBuffer = OemExBootOrderItemVar[Index].VarSize;
        
            BootDataBuffer += sizeof(UINTN);
            
            *(UINT16*)BootDataBuffer = (UINT16)Index;  //Record the boot sequence index...
            
            BootDataBuffer += sizeof(UINT16);
                                    
        }
        
    }
    
    return  Status;
}


/**
    Procedure:   lenovoStoreSetupFunction
    Description: Backup all BIOS Setting Value to Data Buffer, and then output the address of data buffer.
       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    DS: ESI = address of data buffer
                    ECX = Data Buffer Size. 400h means 1KB.
                    
    @retval EFI_STATUS
            ECX: real data size
    
**/
EFI_STATUS
lenovoStoreSetupFunction(
	IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    UINT32              CpuEsi, CpuEcx;
    UINT8               *DataBuffer = NULL, Index =0,BootSequenceNumbers=0, *BootDataBuffer = NULL;
    NVAR                *pSetupVar;
    NVRAM_STORE_INFO    BackupStoreInfo;
    EFI_GUID            *pVariableGuid;
    CHAR16              pVariableName[32];
    UINT8               *pTempBuffer, *pTempVariableData = NULL, *pBackupSetupData = NULL;
    UINTN               ExBootOrderSize = 0 ,AllStoreSize =0, VariableSize=0, StdDefaultSize=0, TempVariableDataSize=0, NameLength=0,ii;
    
   
    CpuEcx = pOemSwSmiCpuState->RegECX;
    CpuEsi = pOemSwSmiCpuState->RegESI;
    //Point to data buffer
    DataBuffer = (UINT8*)(CpuEsi); //do not use CpuDs, ESI is phisical address
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] lenovoStoreSetupFunction start \n"));
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    Status = AmiValidateMemoryBuffer((VOID*)DataBuffer, CpuEcx);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
    
    //Get Std Default variable data and size
    StdDefaultSize = 0;
    
    Status = pRS->GetVariable(L"StdDefaults",
        &AmiDefaultsVariableGuid1,
        NULL,
        &StdDefaultSize,
        NULL
        );

    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;        
        goto _lenovoStoreSetupFunctionExit;
    }

    AllStoreSize += StdDefaultSize;
//check if input data size is big enough

    Status = SaveLenovoBootSequence(&AllStoreSize, NULL,&BootSequenceNumbers);
//--------------------------------------------------------------------------------
//  Buffer Structure Std+Blank(UINT8)+OEMEXbootdata+bootdata size(UINTN)+ boot data index(UINT16)+ BBS num(UINT16) +0xaa55
//--------------------------------------------------------------------------------  
  
    AllStoreSize = AllStoreSize + 1 + BootSequenceNumbers*sizeof(UINTN) + BootSequenceNumbers*sizeof(UINT16) + 2 + 2;  //record the signature+bootorder size;

    if(CpuEcx < (UINT32)AllStoreSize) {
        
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        goto _lenovoStoreSetupFunctionExit;
    } 
 
    Status = pRS->GetVariable(L"StdDefaults",
            &AmiDefaultsVariableGuid1,
            NULL,
            &StdDefaultSize,
            DataBuffer
            );
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;  
        goto _lenovoStoreSetupFunctionExit;
    }

    BootDataBuffer = DataBuffer + StdDefaultSize +1;

    Status = SaveLenovoBootSequence(&AllStoreSize, BootDataBuffer,&BootSequenceNumbers);

    BootDataBuffer = DataBuffer + CpuEcx -4;
    
    *((UINT16*)BootDataBuffer) = (UINT16)BootSequenceNumbers;  //save boot sequence number...
    BootDataBuffer += 2;
    
    *((UINT16*)BootDataBuffer) = 0x55AA;

    //init BackupStoreInfo
    BackupStoreInfo.NvramAddress = DataBuffer;
    BackupStoreInfo.NvramSize = StdDefaultSize;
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
        Status = pRS->GetVariable(pVariableName,
                 pVariableGuid,
                 NULL,
                 &VariableSize,
                 NULL
                 );
        if(Status != EFI_BUFFER_TOO_SMALL) continue;
        
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableSize, (VOID**)&pTempVariableData);
        if(EFI_ERROR(Status)) continue;

        Status = pRS->GetVariable(pVariableName,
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

    //at last, return success
    Status = EFI_SUCCESS;

_lenovoStoreSetupFunctionExit:
    pOemSwSmiCpuState->RegECX = (UINT32)AllStoreSize;

    return Status;
}


/**
    Procedure:   HandleLenovoBootSequence
    Description: Get boot order size or boot order data.
       
    @param[in] UINT8 * DataBuffer ,
    @param[in] UINT32  Size
    
    @retval EFI_STATUS
    
**/
EFI_STATUS RestoreLenovoBootSequence(
  IN  UINT8 * DataBuffer ,
  IN  UINT32  Size
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8   *TempBuffer = NULL;
    UINT16  BbsNumber, i, Index ;
    UINTN   ExBootOrderSize;
//--------------------------------------------------------------------------------
//  Buffer Structure Std+Blank(UINT8)+OEMEXbootdata+bootdata size(UINTN)+ boot data index(UINT16)+ BBS num(UINT16) +0xaa55
//--------------------------------------------------------------------------------  
    
    TempBuffer = (DataBuffer + Size - 4);

    BbsNumber= *(UINT16*)TempBuffer;
        
    for(i =0; i<BbsNumber; i++)
    {
        //Get exbootroder index, size
       TempBuffer -= 2;
       Index = *(UINT16*)TempBuffer;
    
       TempBuffer -= sizeof(UINTN);
       ExBootOrderSize = *(UINTN*)TempBuffer;
       TempBuffer -= ExBootOrderSize;
       
       Status = pRS->SetVariable(
                     OemExBootOrderItemVar[Index].VarName,
                     &gExBootManagerGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     ExBootOrderSize,
                     TempBuffer
                     );
    }
    
    return  Status;
}

/**
    Procedure:   lenovoReStoreSetupFunction
    Description: Point to the address of the Values which wants to set, and then restore the BIOS set by the data buffer
       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    DS: ESI = address of data buffer
                    ECX = Data Buffer Size. 400h means 1KB.
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
lenovoReStoreSetupFunction(
	IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    EFI_STATUS          Status2 = EFI_SUCCESS;  //Any Status Error ,return <bit 30    = 1 if SMI failed>
    UINT32              CpuEsi, CpuEcx;
    UINT8               *DataBuffer = NULL;
    UINT8               *pNewStdDefaultsData = NULL;
    NVAR                *pSetupVar,*pBackupSetupVar;
    NVRAM_STORE_INFO    BackupStoreInfo,CurrentStoreInfo;
    EFI_GUID            *pVariableGuid1,*pVariableGuid2;
    CHAR16              pVariableName[32];
    UINT8               *pTempBuffer,*pTempBuffer1, *pTempBuffer2, *pTempVariableData = NULL,*pCurrentSetupData = NULL,*pBackupSetupData = NULL;
    UINTN               NewStdDefaultsSize,TempVariableDataSize1,TempVariableDataSize2,NameLength1,NameLength2,allsize=0;
    UINT8               ii;
    UINT8               SetupDataChecksumErrorFlag;
    UINT8               RestoreSetupDataFlag;
    UINTN               VariableSize;
//    EFI_GUID            guidEfiVar = EFI_GLOBAL_VARIABLE;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    EFI_GUID            gSetupGuid = SETUP_GUID;
    SETUP_DATA          SetupData;
    UINTN               VarSize = sizeof(SETUP_DATA);
#endif
    char    * NvarSig = "NVAR";
    UINT32              Attributes = 0;
    EFI_GUID            AmiTseSetupguid = AMITSESETUP_GUID;
    

    CpuEcx = pOemSwSmiCpuState->RegECX;
    CpuEsi = pOemSwSmiCpuState->RegESI;

    //Point to data buffer
    DataBuffer = (UINT8*)(CpuEsi); ////do not use CpuDs, ESI is phisical address
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] lenovoReStoreSetupFunction start \n"));
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    Status = AmiValidateMemoryBuffer((VOID*)DataBuffer, CpuEcx);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
    
    if((MemCmp(NvarSig, DataBuffer, 4)) || (*(UINT16*)(DataBuffer + CpuEcx - 2)!=0x55aa)){
        pOemSwSmiCpuState->RegEAX |= 0x00000010; 
        return  Status;
    }
    
    Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
    if(EFI_ERROR(Status)) return Status;
    
    Status  = RestoreLenovoBootSequence(DataBuffer,CpuEcx);
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000; 
        goto _lenovoReStoreSetupFunctionExit;
    }
    
    //check input data size
    NewStdDefaultsSize = 0;
    Status = pRS->GetVariable(L"StdDefaults",
                &AmiDefaultsVariableGuid1,
                NULL,
                &NewStdDefaultsSize,
                NULL
                );

    if(Status != EFI_BUFFER_TOO_SMALL) {
        pOemSwSmiCpuState->RegEAX = 0x80000000; 
        goto _lenovoReStoreSetupFunctionExit;
    }
        
    pNewStdDefaultsData = NULL;
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, NewStdDefaultsSize, (VOID**)&pNewStdDefaultsData);

    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000; 
        goto _lenovoReStoreSetupFunctionExit;
    }

    Status = pRS->GetVariable(L"StdDefaults",
            &AmiDefaultsVariableGuid1,
            NULL,
            &NewStdDefaultsSize,
            pNewStdDefaultsData
            );

    if(EFI_ERROR(Status)) {
        pSmst->SmmFreePool(pNewStdDefaultsData);
        pNewStdDefaultsData = NULL;
        pOemSwSmiCpuState->RegEAX = 0x80000000; 
        goto _lenovoReStoreSetupFunctionExit; 
    }
    
    //init BackupStoreInfo
    BackupStoreInfo.NvramAddress = DataBuffer;
	BackupStoreInfo.NvramSize = (UINTN)NewStdDefaultsSize; ///////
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
        if(EFI_ERROR(Status)){
            Status2 = Status; continue;
        }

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
        
        if((MemCmp(pVariableName, L"AMITSESetup", Wcslen(L"AMITSESetup")*sizeof(CHAR16)) == 0)
//                && (MemCmp(pVariableGuid1, &AmiTseSetupguid, sizeof(EFI_GUID)) == 0)
                  && (TempVariableDataSize1 == sizeof(AMITSESETUP))
                ) continue;
        
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
        //if backup TPM chip is different from current TPM chip,TPM related setup item can't be restored.
        if( !Wcscmp(pVariableName,L"Setup") && !guidcmp(pVariableGuid1,&gSetupGuid)){
            Status = pRS->GetVariable (L"Setup",
                            &gSetupGuid,
                            NULL,
                            &VarSize,
                            &SetupData
                            );
            if(!EFI_ERROR(Status)){
                if(((SETUP_DATA*)pTempVariableData)->TpmHWPresent != SetupData.TpmHWPresent){
                    ((SETUP_DATA*)pTempVariableData)->TpmHWPresent = SetupData.TpmHWPresent;
                    ((SETUP_DATA*)pTempVariableData)->TpmSupport = SetupData.TpmSupport;
                    ((SETUP_DATA*)pTempVariableData)->TpmEnable = SetupData.TpmEnable;
                }
//LEM_D201800516_CZ_CusPSWMode Start
                if(((SETUP_DATA*)pTempVariableData)->CustomPasswordMode != SetupData.CustomPasswordMode){
                    ((SETUP_DATA*)pTempVariableData)->CustomPasswordMode = SetupData.CustomPasswordMode; 
                    ((SETUP_DATA*)pTempVariableData)->MaxPasswordRetry = SetupData.MaxPasswordRetry; 
                    ((SETUP_DATA*)pTempVariableData)->PasswordChangeTime = SetupData.PasswordChangeTime;
                }
//LEM_D201800516_CZ_CusPSWMode End
            }
        }
#endif
        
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

    //no the checksum error occured.
    SetupDataChecksumErrorFlag = 0; //If run afudos /sp,no error occured.
    VariableSize = sizeof(UINT8);
//[Add]LEM_D20140612_CAPSULE0162ERROR Start    
//    Status = pRS->SetVariable(
//                    LemSetupCheckSumErrorFlagVarName,
//                    &gLenovoGlobalVariableGuid,
//                    VARATTRIBUTES_NV_BS_RS,
//                    VariableSize,
//                    &SetupDataChecksumErrorFlag
//		            );
    if(EFI_ERROR(Status)) Status2 = Status;
//    Status = pRS->SetVariable(
//                    L"SetupDataChecksumError",
//                    &guidEfiVar,
//                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//                    VariableSize,
//                    &SetupDataChecksumErrorFlag
//		            );
    
//Add a flag for restore Setup Data. ++
    RestoreSetupDataFlag = 1; 
	VariableSize = sizeof(UINT8);
//    Status = pRS->SetVariable(
//                    L"RestoreSetupDataFlag",
//                    &guidEfiVar,
//                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//                    VariableSize,
//                    &RestoreSetupDataFlag
//		            );
    Status = pRS->SetVariable(
    		        LEMRestoreSetupSettingVarName,
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VariableSize,
                    &RestoreSetupDataFlag
		            );
    if(EFI_ERROR(Status)) Status2 = Status;
//[Add]LEM_D20140612_CAPSULE0162ERROR End

    //at last, return success
    Status = EFI_SUCCESS;

_lenovoReStoreSetupFunctionExit:
    CpuEcx = pOemSwSmiCpuState->RegECX = (UINT32)CpuEcx;
    
    if(EFI_ERROR(Status2)) return Status2;
    else return Status;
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
