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
#include <Efi.h>
#include <Token.h>
#include <Dxe.h>
#include <AmiDxeLib.h>
#include <AssetIDLib.h>
#include "pci.h"
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include "Protocol\PciIo.h"
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\LoadedImage.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMComputraceProtocol.h>
#include <Library\LEMComputraceLib.h>
#include "ComputraceSwSmi.h"
#include "..\ComputraceLib.h"
#include "BiosSwSmiCommon.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID  gAbsoluteVendorGuid = ABSOLUTE_VENDOR_GUID ;
EFI_OEM_SWSMI_DISPATCH_PROTOCOL		*SwSmiDispatch = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *gPasswordEncodeSmmProtocol = NULL;
EFI_LENOVO_ASSETID_PROTOCOL         *gAssetIdSmmProtocol = NULL;

EFI_STATUS  RequestFunctionPresent(UINT8 MailBoxBlockID, UINT32 Signature);
VOID        BuildMessageBuffer(ASSETID_MAILBOX_BLOCK_STRUC *Message);
EFI_STATUS  InitComputraceVariable();

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
SMM_COMPUTRACE_MESSAGE    *pSmmComputraceMessage = NULL;  //Variable in module part 
ASSETID_MAILBOX_BLOCK_STRUC    pMailboxBuffer;            //Variable in module part

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8  gLocationValid=0x00;
UINT8  gDisableFunctionRetryCount = 0x00;
UINT8  RetryCount = 0x00;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
LEM_CPT_SWSMI_TBL             ComputraceSwSmiFunTbl[] = {
                                             {GetSetTempKey, NULL},\
                                             {EnableComputrace, NULL},\
                                             {DisableComputrace, NULL},\
                                             {GetComputraceState, NULL},\
                                             {DisableComputraceMsg, NULL},\
                                             {EnableComputraceMsg, NULL},\
                                             {PermanentlyDisableKey, NULL},\
                                             {CheckPermanentlyDisableKey, NULL},\
                                             {HiddenPageKey, NULL}};

#if COMPUTRACE_EN_DIS_OVEROVER == 1
 
/**
    Procedure: GetComputraceStatus
    Description: Get Computrace Status in SMM RAM
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
GetComputraceStatus(
    IN OUT SMM_COMPUTRACE_MESSAGE *Buffer
)
{
    //read status from SMM Ram
    Buffer->ComputraceFlag = pSmmComputraceMessage->ComputraceFlag;
    Buffer->ComputraceDisableKey = pSmmComputraceMessage->ComputraceDisableKey;

    return EFI_SUCCESS;
}
 
/**
    Procedure: EnableComputraceFunction
    Description:  
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
SetComputraceStatus(
    IN SMM_COMPUTRACE_MESSAGE Buffer
)
{
    //set status to Smm ram
    pSmmComputraceMessage->ComputraceFlag = Buffer.ComputraceFlag;
    pSmmComputraceMessage->ComputraceDisableKey = Buffer.ComputraceDisableKey; 

    return EFI_SUCCESS;
}
#endif

/**
    Cpt SmmSw UnRegister

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSmmSwUnRegister(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_STATUS              Status1 = EFI_SUCCESS;  //init
    EFI_OEM_SWSMI_DISPATCH_CONTEXT ComputraceSwSmiContext;
    UINTN                   i = 0;
    
    
    if(SwSmiDispatch != NULL)
    {
        for(i = 0; i < (sizeof(ComputraceSwSmiFunTbl)/(sizeof(LEM_CPT_SWSMI_TBL))); i++) 
        {
            ComputraceSwSmiContext.OemSwSmiValue = ComputraceSwSmiFunTbl[i].SwSmiNum;
            
            if(ComputraceSwSmiFunTbl[i].SwSmiNum == PermanentlyDisableKey) continue;
            if(ComputraceSwSmiFunTbl[i].SwSmiNum == CheckPermanentlyDisableKey) continue;
            
            Status = SwSmiDispatch->UnRegister(SwSmiDispatch, ComputraceSwSmiFunTbl[i].Handle);
            LEM_DEBUG (( DEBUG_INFO, "[computrace] ComputraceSwSmi SwSmiDispatch->UnRegister %x %r \n",ComputraceSwSmiContext.OemSwSmiValue,Status));
            if(EFI_ERROR(Status))
            {
                Status1 = Status;
                continue;
            }
        }
    }
    
    return Status1;
}

/**
    Override Cpt SmmSw UnRegister

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EFIAPI
OverrideCptSmmSwUnRegister (
      IN CONST EFI_GUID  *Protocol,
      IN VOID            *Interface,
      IN EFI_HANDLE      Handle
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    ComputraceProtocol->CptSmmSwUnRegister = CptSmmSwUnRegister;
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] OverrideCptSmmSwUnRegister done \n"));
    
    return Status;
}
 
/**
    Procedure: ComputracePermanentlyRemoval
    Description:  
    
    @param  
            
    @retval   
    
**/
VOID
ComputracePermanentlyRemoval(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
        LEM_DEBUG (( DEBUG_INFO, "[computrace] ComputracePermanentlyRemoval %r \n",Status));
        
//        Status = ComputraceProtocol->SetMtpCmpDisable(ComputraceProtocol);
//        LEM_DEBUG (( DEBUG_INFO, "  SetMtpCmpDisable %r \n",Status));
        
        Status = ComputraceProtocol->CptSmmSwUnRegister(ComputraceProtocol);
        LEM_DEBUG (( DEBUG_INFO, "  CptSmmSwUnRegister %r \n",Status));
    }
    
    return;
}
 
/**
    Procedure: BuildMessageBuffer
    Description:  
    
    @param  
            
    @retval   
    
**/
VOID BuildMessageBuffer(ASSETID_MAILBOX_BLOCK_STRUC *Message)
{
    UINT8       Offset = 0x00;
    UINT8       *Buffer;
    
    Buffer = (UINT8 *)Message;
    
    for(Offset=0x00; Offset < sizeof(ASSETID_MAILBOX_BLOCK_STRUC); Offset++, Buffer++)
    {
        *Buffer=0x00;
    }
    
    return;
}

/**
  SR Tool /perdiscpt
**/
EFI_STATUS PermanentlyDisable(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          Attributes = 0;
    UINTN           SetupDataSize;
    SETUP_DATA      gSetupData;
    EFI_GUID        gSetupGuid = SETUP_GUID;
    UINT32	        ChangedEAX = 0x00;
    UINT8           ComputraceFlagRegVal;
#if COMPUTRACE_EN_DIS_OVEROVER == 1
    SMM_COMPUTRACE_MESSAGE          SmmComputraceMess;
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    LEM_PASSWORD_SMM_READ_PROTOCOL  *LenovoPswSmmReadProtocol = NULL;
    UINT32          PAPPOPInstalled = 0;
    BOOLEAN         RetryCountExceed = FALSE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] PermanentlyDisable entry \n"));
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1    
    if(pSmmComputraceMessage)
    {
        MemSet((VOID *)(&SmmComputraceMess), sizeof(SMM_COMPUTRACE_MESSAGE), 0);	//init to 0
        GetComputraceStatus(&SmmComputraceMess);
        ComputraceFlagRegVal = SmmComputraceMess.ComputraceFlag;
        //LEM_DEBUG (( DEBUG_VERBOSE, "\n  ComputraceEnableRegVal %x\n",ComputraceFlagRegVal));
    }
#else
    //Check whether Computrace already enable
    ReWrAssetSts = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &ComputraceFlagRegVal);
    if(EFI_ERROR(ReWrAssetSts))
    {
        ChangedEAX |= BIT31;                                           //function not supported
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error read assetid %r \n",ReWrAssetSts));
        return Status;
    }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    if((ComputraceFlagRegVal & COMPUTRACE_ENABLE_FLAG) == COMPUTRACE_ENABLE_FLAG && (ComputraceFlagRegVal & ~COMPUTRACE_FLAG_MASK) == 0x00)  //Yes
    {
        ChangedEAX |= BIT31;
        pOemSwSmiCpuState->RegEAX = ChangedEAX; //Actived can not Permanently Disable
        LEM_DEBUG (( DEBUG_VERBOSE, "  Actived can not Permanently Disable \n"));
        return Status;
    }
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
        LEM_DEBUG (( DEBUG_VERBOSE, "  error Locate gLemPasswordSmmStoreProtocolGuid %r \n",Status));
        return Status;
    }
    
//    if(LenovoPswSmmReadProtocol) RetryCount = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
    PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
    
    if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
        if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
    }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
        if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
    }
    
    if( RetryCountExceed ){
        pOemSwSmiCpuState->RegEAX |= (BIT1 | BIT30);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Retry Count Exceed \n"));
        return EFI_DEVICE_ERROR;
    }
    	    
    Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  CheckPAPPresentWhenMFGDoneSet %r \n",Status));
        return Status;
    }
    	    
    Status = CheckInputPassword(pOemSwSmiCpuState);
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    if(Status == EFI_SECURITY_VIOLATION){
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        LEM_DEBUG (( DEBUG_VERBOSE, "  error EFI_SECURITY_VIOLATION \n"));
        return Status;
    }
#endif
    if(EFI_ERROR(Status))
    {
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            LenovoPswSmmReadProtocol->PAPRetryCount += 1;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            LenovoPswSmmReadProtocol->POPRetryCount += 1;
        }
        
        RetryCount++;
        pOemSwSmiCpuState->RegEAX |= (BIT0 | BIT30);
//        if(LenovoPswSmmReadProtocol) LenovoPswSmmReadProtocol->SMIPasswordRetryCount = RetryCount;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error input password \n"));
        return Status;
    }
    else{
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            LenovoPswSmmReadProtocol->PAPRetryCount = 0;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            LenovoPswSmmReadProtocol->POPRetryCount = 0;
        }
        
        RetryCount = 0;
    }
//    if(LenovoPswSmmReadProtocol) LenovoPswSmmReadProtocol->SMIPasswordRetryCount = RetryCount;
        
    SetupDataSize = sizeof(SETUP_DATA);        
    Status = pRS->GetVariable ( L"Setup",
                                 &gSetupGuid,
                                 &Attributes,
                                 &SetupDataSize,
                                 &gSetupData);
    if(!EFI_ERROR(Status)){
        gSetupData.ComputraceAction = 2;
        Status = pRS->SetVariable ( L"Setup", \
                                    &gSetupGuid, \
                                    Attributes, \
                                    SetupDataSize, \
                                    &gSetupData );
        if(!EFI_ERROR(Status)){
            ComputracePermanentlyRemoval();
            pOemSwSmiCpuState->RegEAX = 0;
        }
        LEM_DEBUG (( DEBUG_VERBOSE, "  [computrace] PermanentlyDisable exit %r \n",Status));
        return Status;
    }
    
    ChangedEAX |= BIT31;                                           //function not supported
    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    LEM_DEBUG (( DEBUG_VERBOSE, "  [computrace] PermanentlyDisable exit %r \n",Status));
    return Status;
    
}

/**
  LenovoSecurityCheckPermanentlyDisableComputrace
  Exit:
    EAX - Bit31:1 = function not supported, 0 = function successful
    ECX - bit0:1 = Computrace not be permanently disabled, 0 =  Computrace be permanently disabled
**/
EFI_STATUS CheckPermanentlyDisableFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          ChangedECX = 0x00;
    
    
    //init
    ChangedECX |= BIT0; //Computrace not be permanently disabled
    
    if(GetPerDisCptInRom())
    {
        ChangedECX &= ~BIT0; //Computrace be permanently disabled
    }
    
    pOemSwSmiCpuState->RegEAX = 0x00;
    pOemSwSmiCpuState->RegECX = ChangedECX;
    
    return EFI_SUCCESS;
}

EFI_STATUS HiddenComputracePage(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    UINT8               Setting ,Request;
    COMPUTRACE_STATE    CptVar;
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    UINT32	            ChangedEAX = 0x00, ChangedECX = 0x00;
    UINTN               VariableSize = sizeof(COMPUTRACE_STATE);
    
    
    Setting = pOemSwSmiCpuState->RegEBX;
    Request = pOemSwSmiCpuState->RegECX;
    
    if(Setting == 0){ //GetStatus
        Status = pRS->GetVariable(L"CptState", 
                          &gLenovoGlobalVariableGuid, 
                          NULL, 
                          &VariableSize, 
                          &CptVar);
        if(!EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegECX = CptVar.PageHidden;	
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
        }else{
            ChangedEAX |= BIT31; 	
            pOemSwSmiCpuState->RegEAX = ChangedEAX;	
        } 
        return Status;
    }else if(Setting == 1){ //Hidden / Visible Computrace item page   
        CptVar.PageHidden = Request; 
        Status = pRS->SetVariable(L"CptState",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VariableSize,
    	                          &CptVar);
        if(!EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
        }
        return Status;
    }
    
    return Status;
}
  
/**
    Procedure: EnableComputraceFunction
    Description:  
    
    @param  
            
    @retval   
    
**/
EFI_STATUS  EnableComputraceFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS    ReWrAssetSts = EFI_SUCCESS, Status = EFI_UNSUPPORTED, VarStatus = EFI_SUCCESS;
    UINT32        DisableKey, ChangedEAX = 0x00;
    UINT8         ComputraceFlagRegVal;
    UINT16        TempWordValue;
    AMITSESETUP   AMITSESetupVar;
    UINTN         VariableSize;
    UINT8         CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + LEM_PASSWORD_LENGTH];   
#if COMPUTRACE_EN_DIS_OVEROVER == 1
    SMM_COMPUTRACE_MESSAGE	SmmComputraceMess;
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    SETUP_DATA              gSetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    UINT32                  Attributes = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] EnableComputraceFunction entry \n"));
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1    
    if(pSmmComputraceMessage)
    {
        MemSet((VOID *)(&SmmComputraceMess), sizeof(SMM_COMPUTRACE_MESSAGE), 0);	//init to 0
        GetComputraceStatus(&SmmComputraceMess);
        ComputraceFlagRegVal = SmmComputraceMess.ComputraceFlag;
        //LEM_DEBUG (( DEBUG_VERBOSE, "\n  ComputraceEnableRegVal %x\n",ComputraceFlagRegVal));
    }
#else
    //Check whether Computrace already enable
    ReWrAssetSts = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &ComputraceFlagRegVal);
    if(EFI_ERROR(ReWrAssetSts))
    {
        ChangedEAX |= BIT31;                                           //function not supported
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error, read assetid %r \n",ReWrAssetSts));
        return Status;
    }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup",
                               &gSetupGuid,
                               &Attributes,
                               &VariableSize,
                               &gSetupData);
    
    if(!EFI_ERROR(Status) && gSetupData.ComputraceAction != 1){
        ChangedEAX |= BIT31;                                        //permanently disable    
        pOemSwSmiCpuState->RegEAX = ChangedEAX;    
        
        LEM_DEBUG (( DEBUG_VERBOSE, "  error, setup ComputraceAction is not enable \n"));
        return Status;
    }
    
    if((ComputraceFlagRegVal & COMPUTRACE_ENABLE_FLAG) == COMPUTRACE_ENABLE_FLAG && (ComputraceFlagRegVal & ~COMPUTRACE_FLAG_MASK) == 0x00)  //Yes
    {
        ChangedEAX |= BIT30;     //Computrace already enabled
    }
    else//No
    {
        pMailboxBuffer.MailboxComputrace.ComputraceFeature = COMPUTRACE_IDENTIFY;
        pMailboxBuffer.MailboxComputrace.ComputraceSubID = COMPUTRACE_ROM_ENABLE;
        DisableKey = pOemSwSmiCpuState->RegEBX;
        pMailboxBuffer.MailboxComputrace.ComputraceDisableKey = DisableKey;
        
        //check CRC first
        MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, 0x00);
        MemCpy(CRCBuffer, (UINT8 *)&pMailboxBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2);        
        
        VariableSize = sizeof(AMITSESETUP);
        VarStatus = pRS->GetVariable(L"AMITSESetup",
                                     &gAmiTseSetupVarGuid,
                                     NULL,
                                     &VariableSize,
                                     &AMITSESetupVar);
        
        if(!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH, 0) == FALSE) 
        {
            MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH);
        } 
        else if((!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH, 0) == FALSE)) 
        {
            MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH);
        } 
        else
        {
            MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], LEM_PASSWORD_LENGTH, 0x00);
        }
        
        Status = gPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, &TempWordValue); 
        
        //fill crc 
        pMailboxBuffer.MailboxComputrace.CRC16 = TempWordValue;    
        
        ReWrAssetSts = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&pMailboxBuffer);
        if (EFI_ERROR(ReWrAssetSts))
        {
            ChangedEAX |= BIT31;                                       //function not supported
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
            LEM_DEBUG (( DEBUG_VERBOSE, "  error, write assetid %r \n",ReWrAssetSts));
            return Status;
        }
        Status = EFI_SUCCESS;
        
#if COMPUTRACE_EN_DIS_OVEROVER == 1
		if(pSmmComputraceMessage)
		{
		    SmmComputraceMess.ComputraceFlag = COMPUTRACE_ENABLE_FLAG;
		    SmmComputraceMess.ComputraceDisableKey = DisableKey;
			SetComputraceStatus(SmmComputraceMess);
		}
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    }
    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] EnableComputraceFunction exit %r \n",Status));
    return Status;
}
   
/**
    Procedure: DisableComputraceFunction
    Description:  
    
    @param  
            
    @retval   
    
**/
EFI_STATUS  DisableComputraceFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS    ReWrAssetSts = EFI_SUCCESS, Status = EFI_UNSUPPORTED, VarStatus = EFI_SUCCESS;
    UINT32        DisableKey1, DisableKey2, ChangedEAX = 0x00;
    UINT8         ComputraceFlagRegVal; 
    UINT16        TempWordValue;
    AMITSESETUP   AMITSESetupVar;
    UINTN         VariableSize;
    UINT8         CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE - 2 + LEM_PASSWORD_LENGTH]; 
    SMM_COMPUTRACE_MESSAGE  ComputraceBuffer;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] DisableComputraceFunction entry \n"));
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1    
	//Skip Retry Count check
#else
    if(gDisableFunctionRetryCount == 0x03)
    {
        ChangedEAX |= BIT28;    //Disable key did not match
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error, retry count occur \n"));
        return Status;
    }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1
    if(pSmmComputraceMessage)
    {
        MemSet((VOID *)(&ComputraceBuffer), sizeof(SMM_COMPUTRACE_MESSAGE), 0);	//init to 0
        GetComputraceStatus(&ComputraceBuffer);
        ComputraceFlagRegVal = ComputraceBuffer.ComputraceFlag;
        //LEM_DEBUG (( DEBUG_VERBOSE,"\n  ComputraceEnableRegVal %x\n",ComputraceFlagRegVal));
    }
#else
    ReWrAssetSts = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &ComputraceFlagRegVal);
    if(EFI_ERROR(ReWrAssetSts))
    {
        ChangedEAX |= BIT31;
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error, read assetid %r \n",ReWrAssetSts));
        return Status;
    }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
    
    if((ComputraceFlagRegVal & COMPUTRACE_ENABLE_FLAG) == COMPUTRACE_ENABLE_FLAG && (ComputraceFlagRegVal & ~COMPUTRACE_FLAG_MASK) == 0x00)
    {
        DisableKey1 = pOemSwSmiCpuState->RegEBX;
        
#if COMPUTRACE_EN_DIS_OVEROVER == 1
        if(pSmmComputraceMessage)
        {
            DisableKey2 = ComputraceBuffer.ComputraceDisableKey;
            //LEM_DEBUG (( DEBUG_VERBOSE,"\n  DisableKey2 %x\n",DisableKey2));
        }
#else
        ReWrAssetSts = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfDisableKey, ASSETID_DWORD_SIZE, &DisableKey2);
        if(EFI_ERROR(ReWrAssetSts))
        {
            ChangedEAX |= BIT31;
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
            LEM_DEBUG (( DEBUG_VERBOSE, "  error, read assetid %r \n",ReWrAssetSts));
            return Status;
        }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
        
        if(DisableKey1 != DisableKey2) 
        {
            ChangedEAX |= BIT28;    //Disable key did not match
            gDisableFunctionRetryCount += 0x01;
        }
        else
        {
            gDisableFunctionRetryCount = 0x00;
            
            pMailboxBuffer.MailboxComputrace.ComputraceFeature = COMPUTRACE_IDENTIFY;
            pMailboxBuffer.MailboxComputrace.ComputraceSubID = COMPUTRACE_ROM_DISABLE;
            
            //check CRC first
            MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, 0x00);
            MemCpy(CRCBuffer, (UINT8 *)&pMailboxBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2);        
            
            VariableSize = sizeof(AMITSESETUP);
            VarStatus = pRS->GetVariable(L"AMITSESetup",
                                     &gAmiTseSetupVarGuid,
                                     NULL,
                                     &VariableSize,
                                     &AMITSESetupVar);
            
            if(!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH, 0) == FALSE) 
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH);
            } 
            else if ((!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH, 0) == FALSE)) 
            {
                MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH);
            } 
            else 
            {
                MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], LEM_PASSWORD_LENGTH, 0x00);
            }
            
            Status = gPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, &TempWordValue); 
            
            pMailboxBuffer.MailboxComputrace.CRC16 = TempWordValue;   
            
            ReWrAssetSts = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&pMailboxBuffer);
            if (EFI_ERROR(ReWrAssetSts))
            {
                ChangedEAX |= BIT31;                                       //function not supported
                pOemSwSmiCpuState->RegEAX = ChangedEAX;
                LEM_DEBUG (( DEBUG_VERBOSE, "  error, write assetid %r \n",ReWrAssetSts));
                return Status;
            }
            Status = EFI_SUCCESS;
#if COMPUTRACE_EN_DIS_OVEROVER == 1
			if(pSmmComputraceMessage)
			{
				ComputraceBuffer.ComputraceFlag = 0x00;
				ComputraceBuffer.ComputraceDisableKey = 0x00000000;
				SetComputraceStatus(ComputraceBuffer);
			}
#endif
        }
    }
    else   //yes 
    {
        ChangedEAX |= BIT29;//Computrace already disabled
    }
    
    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] DisableComputraceFunction exit %r \n",Status));
    return Status;
}
  
/**
    Procedure: GetComputraceStatusFunction
    Description:  Get computrace Software status
    
    @param  
            
    @retval   
    
**/
EFI_STATUS  GetComputraceStatusFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS    ReWrAssetSts = EFI_SUCCESS, Status = EFI_UNSUPPORTED, VarStatus = EFI_SUCCESS;
    UINT32	      ChangedEAX = 0x00;
    UINT8         ComputraceFlagRegVal;
    UINT16        TempWordValue = 0x00;
    AMITSESETUP   AMITSESetupVar = {0};
    UINTN         VariableSize = 0x00;
    UINT8         CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH] = {0};  
    SMM_COMPUTRACE_MESSAGE  SmmComputraceMess;
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1    
    if(pSmmComputraceMessage)
    {
        MemSet((VOID *)(&SmmComputraceMess), sizeof(SMM_COMPUTRACE_MESSAGE), 0);    //init to 0
        GetComputraceStatus(&SmmComputraceMess);
        ComputraceFlagRegVal = SmmComputraceMess.ComputraceFlag;
        //LEM_DEBUG (( DEBUG_VERBOSE,"\n  ComputraceEnableRegVal %x\n",ComputraceFlagRegVal));
    }
#else
    ReWrAssetSts = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &ComputraceFlagRegVal);
    if(EFI_ERROR(ReWrAssetSts))
    {
        ChangedEAX |= BIT31;
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        return Status;
    }
#endif	//#if COMPUTRACE_EN_DIS_OVEROVER == 1

#if COMPUTRACE_EN_DIS_OVEROVER == 1
    if((ComputraceFlagRegVal & COMPUTRACE_ENABLE_FLAG) == COMPUTRACE_ENABLE_FLAG && (ComputraceFlagRegVal & ~COMPUTRACE_FLAG_MASK) == 0x00)
    {
        ChangedEAX |= BIT30;                        //Computrace enabled
        Status = EFI_SUCCESS;
    }    
#else
    if((ComputraceFlagRegVal & COMPUTRACE_ENABLE_FLAG) == COMPUTRACE_ENABLE_FLAG && (ComputraceFlagRegVal & ~COMPUTRACE_FLAG_MASK) == 0x00)
    {
        ChangedEAX |= BIT30;                        //Computrace enabled

        pMailboxBuffer.MailboxComputrace.ComputraceFeature = COMPUTRACE_IDENTIFY;
        pMailboxBuffer.MailboxComputrace.ComputraceSubID = COMPUTRACE_ROM_GET_STS;

    	//check CRC first
        MemSet(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, 0x00);
        MemCpy(CRCBuffer, (UINT8 *)&pMailboxBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2);        

    	VariableSize = sizeof(AMITSESETUP);
    	VarStatus = pRS->GetVariable(L"AMITSESetup",
    	                             &gAmiTseSetupVarGuid,
    	                             NULL,
    	                             &VariableSize,
    	                             &AMITSESetupVar);
    	
        if(!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH, 0) == FALSE) 
        {
            MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH);
        } 
        else if ((!EFI_ERROR(VarStatus) && CmpBufferData(AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH, 0) == FALSE)) 
        {
            MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH);
        } 
        else
        {
            MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], LEM_PASSWORD_LENGTH, 0x00);
        }

        Status = gPasswordEncodeSmmProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + LEM_PASSWORD_LENGTH, &TempWordValue); 

        pMailboxBuffer.MailboxComputrace.CRC16 = TempWordValue;
        
        ReWrAssetSts = gAssetIdSmmProtocol->WriteAssetIDData(ASSETID_BLOCK_7, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&pMailboxBuffer);
        if(EFI_ERROR(ReWrAssetSts))
        {
            ChangedEAX |= BIT31;                                       //function not supported
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
            return Status;
        }
        Status = EFI_SUCCESS;
    }
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1

    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    
    return Status;
}
  
/**
    Procedure: DisableComputraceMessageFunction
    Description: Disable computrace Software message in setup
    
    @param  
            
    @retval   
    
**/
EFI_STATUS  DisableComputraceMessageFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{   
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    UINT8                   ShowComputraceMessage = 0x00;
    UINT32                  ChangedEAX = 0x00;
    
    
    Status = pRS->SetVariable(L"CptMessageFlag",
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      sizeof(UINT8),
                      &ShowComputraceMessage);
    if(EFI_ERROR(Status))  ChangedEAX |= BIT31; 
    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    
    return Status;
}
   
/**
    Procedure: EnableComputraceMessageFunction
    Description:Enable computrace Software message in setup
    
    @param  
            
    @retval   
    
**/
EFI_STATUS  EnableComputraceMessageFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_UNSUPPORTED;
    UINT8               ShowComputraceMessage = 1;
    UINT32	            ChangedEAX = 0x00;
    
    
    Status = pRS->SetVariable(L"CptMessageFlag",
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      sizeof(UINT8),
                      &ShowComputraceMessage);
    
    if(EFI_ERROR(Status))  ChangedEAX |= BIT31; 
    pOemSwSmiCpuState->RegEAX = ChangedEAX;
    
    return Status;
}
 
/**
    Procedure: GetSetTempKeyFunction
    Description: 
    
    @param  
            
    @retval   
    
**/
EFI_STATUS GetSetTempKeyFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
	EFI_STATUS 		    Status = EFI_UNSUPPORTED;
    UINTN               VariableSize;
    UINT32              NewKey;
    TEMP_KEY_INIT_DATA  pTempKeyInitData;
    
    
    NewKey = pOemSwSmiCpuState->RegEBX;
    
    pTempKeyInitData.tkey = NewKey;
    
    VariableSize = sizeof(pTempKeyInitData);
    Status = pRS->SetVariable(L"TempKey",
                              &gAbsoluteVendorGuid,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              VariableSize,
                              &pTempKeyInitData);
    
    return Status;
}
 
/**
    Procedure: ComputraceSwSmiHandle
    Description: ComputraceSwSmi's entry 
    
    @param  
            
    @retval   
    
**/
EFI_STATUS
ComputraceSwSmiHandle(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  NewKey, ChangedEAX = 0x00;
    UINT8                   MailboxAttribute = 0;
    EFI_STATUS              ReWrAssetSts;
    
    
    NewKey = pOemSwSmiCpuState->RegEAX;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputraceSwSmiHandle entry \n"));
    
    ReWrAssetSts = gAssetIdSmmProtocol->GetAssetIDAttribute(ASSETID_MAILBOX_BLOCK, &MailboxAttribute);
    if(EFI_ERROR(ReWrAssetSts) || MailboxAttribute == ASSETID_ATTRIBUTE_LOCK)
    {
        ChangedEAX |= BIT31;
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        LEM_DEBUG (( DEBUG_VERBOSE, "  error, get assetid fail or assetid be lock \n"));
        return ReWrAssetSts;
    }
    
    if (gLocationValid == 0x00)
    {
        ChangedEAX |= BIT31;                                       //function not supported
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        goto exit;
    }

    //Modify to follow spec of Lenovo Mailbox Porting Guide V1.3.
	/*
    ReWrAssetSts = RequestFunctionPresent(ASSETID_MAILBOX_BLOCK, MESSAGE_BLOCK_SIGNATURE);
    if (!EFI_ERROR(ReWrAssetSts))
    {
        ChangedEAX |= BIT31;                                       //function not supported
        pOemSwSmiCpuState->RegEAX = ChangedEAX;
        goto exit;
    }
    */
    
    if(GetPerDisCptInRom())
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  CptPerDisInRom \n"));
        switch(NewKey)
        {
            case PermanentlyDisableKey:
                ChangedEAX = 0x00;  //successful
                pOemSwSmiCpuState->RegEAX = ChangedEAX;
                return EFI_SUCCESS;
                
            case CheckPermanentlyDisableKey:
                break;
            
            default:
                ChangedEAX = 0x00;  //successful
                ChangedEAX |= BIT31;    //Not Supported
                pOemSwSmiCpuState->RegEAX = ChangedEAX;
                return EFI_SUCCESS;
        }
    }
    
    BuildMessageBuffer(&pMailboxBuffer);

    Status = EFI_UNSUPPORTED;
    switch(NewKey)
    {
        case EnableComputrace:
            Status = EnableComputraceFunction(pOemSwSmiCpuState);
            break;
            
        case DisableComputrace:
            Status = DisableComputraceFunction(pOemSwSmiCpuState);
            break;
            
        case GetComputraceState:
            Status = GetComputraceStatusFunction(pOemSwSmiCpuState);
            break;
            
        case DisableComputraceMsg:
            Status = DisableComputraceMessageFunction(pOemSwSmiCpuState);
            break;
            
        case EnableComputraceMsg:
            Status = EnableComputraceMessageFunction(pOemSwSmiCpuState);
            break;
            
        case GetSetTempKey:
            Status = GetSetTempKeyFunction(pOemSwSmiCpuState);
            break;
            
        case PermanentlyDisableKey:
            Status = PermanentlyDisable(pOemSwSmiCpuState);
            break;
            
        case CheckPermanentlyDisableKey:
            Status = CheckPermanentlyDisableFunction(pOemSwSmiCpuState);
            break;
        
        case HiddenPageKey:
            Status = HiddenComputracePage(pOemSwSmiCpuState);
            break;
        
        default:
            break;
    }
    if (!EFI_ERROR(Status)) MailboxAttribute = ASSETID_ATTRIBUTE_LOCK;
    
exit:
    
    if(MailboxAttribute != ASSETID_ATTRIBUTE_RW)
    {  	
#if COMPUTRACE_EN_DIS_OVEROVER == 1
        switch(NewKey)
        {
            case EnableComputrace:
            case DisableComputrace:
            case GetComputraceState:
    		case PermanentlyDisableKey:
    		case CheckPermanentlyDisableKey:
                ReWrAssetSts = EFI_SUCCESS;
                break;
            default:
    			ReWrAssetSts = EFI_SUCCESS;
         //       ReWrAssetSts = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_MAILBOX_BLOCK, &MailboxAttribute);
                break;
        }
#else
        ReWrAssetSts = gAssetIdSmmProtocol->SetAssetIDAttribute(ASSETID_MAILBOX_BLOCK, &MailboxAttribute);
#endif  //#if COMPUTRACE_EN_DIS_OVEROVER == 1
        
        if(EFI_ERROR(ReWrAssetSts))
        {
            ChangedEAX |= BIT31;                                       //function not supported
            pOemSwSmiCpuState->RegEAX = ChangedEAX;
            LEM_DEBUG (( DEBUG_VERBOSE, "  error, set assetid %r \n",ReWrAssetSts));
            return ReWrAssetSts;
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputraceSwSmiHandle exit %r \n",Status));
    
    return Status;
}
 
/**
    Procedure: InitComputraceVariable
    Description:  
    
    @param  
            
    @retval   
    
**/
EFI_STATUS InitComputraceVariable()
{
    EFI_STATUS 			Status = EFI_UNSUPPORTED;
    UINTN               VariableSize = 0;
    TEMP_KEY_INIT_DATA  gTempKeyInitData = {0xfaa6c6b8,{ 'T', 'I', 'M', ':', '2', '0', '0', '6', '0', '2', '0', '1', '1', '6', '2', '0' }};
    //ASSETID_SECURITY_BLOCK_STRUC    temp;
    
    
    VariableSize = sizeof(gTempKeyInitData);
    Status = pRS->SetVariable(L"TempKey",
                             &gAbsoluteVendorGuid,
                             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                             VariableSize,
                             &gTempKeyInitData);
    
	//OffsetOfComputraceFlag = (UINT8)((UINT8 *)&temp.ComputraceFlag - (UINT8 *)&temp);
	//OffsetOfDisableKey = (UINT8)((UINT8 *)&temp.ComputraceDisableKey - (UINT8 *)&temp);

    //if (OffsetOfComputraceFlag >= 0x80 || OffsetOfDisableKey >= 0x80)
    //	return  EFI_UNSUPPORTED;
    
    gLocationValid = 0x01;
    
    return  EFI_SUCCESS;
}

/**
    Procedure: InSmmFunction
    Description: Install computrace Software SMI Handle
    
    @param  
            
    @retval   
    
**/
EFI_STATUS InSmmFunction(
    EFI_HANDLE          ImageHandle,
    EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS        Status;
    UINTN             i;
#if COMPUTRACE_EN_DIS_OVEROVER == 1
    UINT8             ComputraceFlagRegVal = 0;
    UINT32            DisableKey = 0;
    UINT8             ComputraceFeature = 0;
    UINT8             ComputraceSubID = 0;
#endif
    UINTN             VarSize = sizeof(ASSETID_MAILBOX_BLOCK_STRUC);
    EFI_OEM_SWSMI_DISPATCH_CONTEXT ComputraceSwSmiContext;
    ASSETID_MAILBOX_BLOCK_STRUC    TempBlockBuffer;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    VOID              *Register = NULL;
    
    
    InitAmiSmmLib(ImageHandle, SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] Computrace 1.0 SwSmi entry \n"));
    
    //if(GetPerDisCptInRom())
    //{
    //    LEM_DEBUG (( DEBUG_VERBOSE, "  IsCptPerDisInRom, Smi not support \n"));
    //    return EFI_UNSUPPORTED;
    //}
    
    Status = pSmst->SmmLocateProtocol(&gEfiOemSwSmiDispatchProtocolGuid, NULL, &SwSmiDispatch);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pSmst->SmmLocateProtocol(&gAssetIDSmmProtocolGuid, NULL, &gAssetIdSmmProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &gPasswordEncodeSmmProtocol);
    if(EFI_ERROR(Status)) return Status;
    
#if COMPUTRACE_EN_DIS_OVEROVER == 1
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(SMM_COMPUTRACE_MESSAGE), &pSmmComputraceMessage);
    if(!EFI_ERROR(Status))
    {
        MemSet((VOID*)pSmmComputraceMessage, sizeof(SMM_COMPUTRACE_MESSAGE), 0x00);
        
        Status = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&TempBlockBuffer);
        if(!EFI_ERROR(Status))
        {
            ComputraceFeature = TempBlockBuffer.MailboxComputrace.ComputraceFeature;
            ComputraceSubID = TempBlockBuffer.MailboxComputrace.ComputraceSubID;
            if(ComputraceFeature == COMPUTRACE_IDENTIFY && (ComputraceSubID == COMPUTRACE_ROM_ENABLE || ComputraceSubID == COMPUTRACE_ROM_DISABLE))
            {
            	DisableKey = TempBlockBuffer.MailboxComputrace.ComputraceDisableKey;
            	
                if(ComputraceSubID == COMPUTRACE_ROM_ENABLE) pSmmComputraceMessage->ComputraceFlag = COMPUTRACE_ENABLE_FLAG;
                if(ComputraceSubID == COMPUTRACE_ROM_DISABLE) pSmmComputraceMessage->ComputraceFlag = !COMPUTRACE_ENABLE_FLAG;
            }
            else
            {
            	Status = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceFlag), ASSETID_BYTE_SIZE, &ComputraceFlagRegVal);
            	Status = gAssetIdSmmProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, EFI_FIELD_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,ComputraceDisableKey), ASSETID_WORD_SIZE+ASSETID_WORD_SIZE, (UINT8*)&DisableKey);
                
                pSmmComputraceMessage->ComputraceFlag = ComputraceFlagRegVal;
            }
            
            pSmmComputraceMessage->ComputraceDisableKey = DisableKey;
            //LEM_DEBUG (( DEBUG_VERBOSE,"\n  pSmmComputraceMessage EnableFlag %x, DisableKey %x\n",pSmmComputraceMessage->ComputraceFlag,pSmmComputraceMessage->ComputraceDisableKey));
        }
    }
#endif
    
    //Register GetSetTempKey software SMI
    for(i = 0; i < (sizeof(ComputraceSwSmiFunTbl)/(sizeof(LEM_CPT_SWSMI_TBL))); i++) 
    {
        ComputraceSwSmiContext.OemSwSmiValue = ComputraceSwSmiFunTbl[i].SwSmiNum;
        ComputraceSwSmiContext.SwSmiValueWidth = OemSwSmiValueWidthDword;
        ComputraceSwSmiContext.OemSwSmiHandler = ComputraceSwSmiHandle;
        
        Status  = SwSmiDispatch->Register(SwSmiDispatch, &ComputraceSwSmiContext, &(ComputraceSwSmiFunTbl[i].Handle));
        LEM_DEBUG (( DEBUG_INFO, "  ComputraceSwSmi SwSmiDispatch->Register %x %r \n",ComputraceSwSmiContext.OemSwSmiValue,Status));
        if(EFI_ERROR(Status)) return EFI_SUCCESS;
    }
    
    Status = InitComputraceVariable();
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    if (!EFI_ERROR(Status)) {
        OverrideCptSmmSwUnRegister(NULL, NULL, NULL);
    } else {
        Status = pSmst->SmmRegisterProtocolNotify(
                            &gLEMComputraceSmmProtocolGuid,
                            OverrideCptSmmSwUnRegister,
                            &Register);
        ASSERT_EFI_ERROR(Status);
    }
    
    return Status;
}
 
/**
    Procedure: EnableDisableInterface
    Description:SMM Computrace driver entry point
    
    @param  
            
    @retval   
    
**/
EFI_STATUS CptSwSmi_EntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
