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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiVfr.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <AssetIdLib.h>
#include <Library\OEMEMLib.h>
#include <OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif
//LEM_D201800516_CZ_CusPSWMode Start
#include <Setup.h>
//LEM_D201800516_CZ_CusPSWMode End

extern BOOLEAN MFGDoneSet();

/**
    Procedure:   LRSLoaded
    Description: 

    @param VOID
                        
    @retval BOOLEAN
            
**/
BOOLEAN
LRSLoaded()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL          *SmmPostFlagProtocol = NULL;
    UINT8                           LRSNotLoaded = 0;
    EFI_GUID                        mEfiLEMPostFlagSmmProtocolGuid = EFI_LEM_POST_FLAG_SMM_PROTOCOL_GUID;
    
    
    Status = pSmst->SmmLocateProtocol(&mEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status) && SmmPostFlagProtocol){
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LRSNotLoaded, sizeof(UINT8), &LRSNotLoaded);
        
        if(LRSNotLoaded){
            return FALSE;
        }else{
            return TRUE;
        }
    }
    
    return FALSE;
}


/**
    Procedure:   CheckInputPassword
    Description: Check input password before handling smi service.

    @param[in] EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
                        
    @retval EFI_STATUS
            
**/
EFI_STATUS
CheckInputPassword(
    IN EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
//    EFI_GUID                gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP             AMITSESetupVar;
    UINTN                   VariableSize;
    UINT8                   *InputBuffer;
    UINT32                  CpuEDI;
    UINTN                   i;

    CpuEDI = OemSwSmiCpuState->RegEDI;
    //EDI = 32-bit physical address of the hashed Supervisor password buffer whose
    //size is 32 bytes. If no password is set, this buffer should be filled wit 0.
    if(CpuEDI == 0)
    {
        LEM_DEBUG (( DEBUG_ERROR,"[LEM] Error! EDI SVP physical address is 0 \n"));
        return EFI_DEVICE_ERROR;
    }
    
    InputBuffer =  (UINT8*)CpuEDI;

    //Get PAP
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable ( L"AMITSESetup",
                                &gAmiTseSetupVarGuid,
                                NULL,
                                &VariableSize,
                                &AMITSESetupVar
                                );
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0)== FALSE) {

        //check the input PAP is right?
        if(MemCmp(InputBuffer, AMITSESetupVar.AdminPassword, LEM_PASSWORD_LENGTH))
        {
            //Clear EDI input buffer.
            MemSet(InputBuffer,LEM_PASSWORD_LENGTH, 0x00);
            return EFI_DEVICE_ERROR;
        }
    }/* else if ((!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword,LEM_PASSWORD_LENGTH,0) == FALSE)) {
     // New password require no verify POP
        //check the input POP is right if no PAP?
        if(MemCmp(InputBuffer, AMITSESetupVar.UserPassword, LEM_PASSWORD_LENGTH))
        {
            //Clear EDI input buffer.
            MemSet(InputBuffer,LEM_PASSWORD_LENGTH, 0x00);
            return EFI_DEVICE_ERROR;
        }
    } */else {
        for(i=0;i<LEM_PASSWORD_LENGTH;i++) {
            if(InputBuffer[i] != 0) {
                //Clear EDI input buffer.
                MemSet(InputBuffer,LEM_PASSWORD_LENGTH, 0x00);
                return EFI_DEVICE_ERROR;
            }
        }
    }

    //Clear EDI input buffer.
    MemSet(InputBuffer,LEM_PASSWORD_LENGTH, 0x00);

    return EFI_SUCCESS;
}

//LEM_D201800516_CZ_CusPSWMode Start
/*
EFI_STATUS
CheckPSWCustomerMode(IN OUT UINT8   *Count,IN OUT BOOLEAN  *CustomPSWdMode)
{
    SETUP_DATA              SetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    EFI_STATUS              Status = EFI_SUCCESS; 
    UINTN                   VariableSize = 0;
    UINT32                  SetupAttr = 0;
    AMITSESETUP             AMITSESetupVar;
    UINT16                  EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
    BOOLEAN                 PAPInstalled = FALSE;
    
    MemSet((VOID *)EmptyPassword, sizeof(EmptyPassword), 0);
      
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable (L"AMITSESetup",
                               &gAmiTseSetupVarGuid,
                               NULL,
                               &VariableSize,
                               &AMITSESetupVar
                              );
    if(!EFI_ERROR(Status)){
        if(MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
            PAPInstalled = TRUE;
        }else if(MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
            PAPInstalled = TRUE;
        }
    }
    if(PAPInstalled){
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable( L"Setup",
                               &gSetupGuid,
                               &SetupAttr,
                               &VariableSize,
                               &SetupData
                              );
    
        if(EFI_ERROR(Status))    return    Status;
    
        if(SetupData.CustomPasswordMode){
            *Count =SetupData.MaxPasswordRetry ;
            *CustomPSWdMode = TRUE;
            return EFI_SUCCESS;
        }else{
            return EFI_UNSUPPORTED; 
        }
    }
    return EFI_SUCCESS;
}
*/
//LEM_D201800516_CZ_CusPSWMode End


/**
    Procedure:   HandleInputPassword
    Description: Check input password before handling smi service.

    @param[in][out] EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState,
    @param[in]      BOOLEAN                 Report0199Error,
    @param[in][out] UINT8                    *RetryCount
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
HandleInputPassword(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState,
    IN BOOLEAN                      Report0199Error,
    IN OUT UINT8                    *RetryCount,
    IN OUT UINT8                    *MaxRetryCount
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       VarSize = 0;
	UINT8       SysPwdInvalidError = 0x03;
//LEM_D201800516_CZ_CusPSWMode Start	
//    UINT8       SetupDefCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//    UINT64      MaxCount = 0;
//LEM_D201800516_CZ_CusPSWMode End    
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    UINT32      PAPPOPInstalled = 0;
    BOOLEAN     RetryCountExceed = FALSE;
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    UINT8       *InputBuffer;
    UINT32      CpuEDI;
    
    // Validate the buffer
    CpuEDI = pOemSwSmiCpuState->RegEDI;
    if(CpuEDI != 0){ 
        InputBuffer = (UINT8*)CpuEDI;
    
        Status = AmiValidateMemoryBuffer((VOID*)InputBuffer, LEM_PASSWORD_LENGTH);
        if (EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegEAX |= BIT2;
            return EFI_SECURITY_VIOLATION;
        }
    }
#endif
    
//  if(!MFGDoneSet()) return EFI_SUCCESS; //Without Mfgdone, SR ignore PAP check even enter wrong PAP
    
    if(LRSLoaded()) return EFI_SUCCESS; //in LRS, ignore PAP/POP password check 
//LEM_D201800516_CZ_CusPSWMode Start	
//	Status = CheckPSWCustomerMode(&SetupDefCount,&CustomerMode);
//    if(CustomerMode){
//        if(SetupDefCount == 2){
//            MaxCount = ~1;    
//        }else if(RetryCount == 0){
//            MaxCount = 100;
//        }else{
//            MaxCount = SetupDefCount;  
//        }
//    }else{
//        MaxCount = *MaxRetryCount;
//    }
//    if(*RetryCount >= *MaxRetryCount)
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
//    if(EFI_ERROR(Status)) LenovoPswSmmReadProtocol = NULL;
//    if(LenovoPswSmmReadProtocol) *RetryCount = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
    if(EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
        return Status;
    }
    
    PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
    
    if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
        if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
    }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
    // New Password require no verify POP
    //      if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
    }
    
//    if(*RetryCount >= MaxCount)
    if(RetryCountExceed)
//LEM_D201800516_CZ_CusPSWMode End	
    {
        pOemSwSmiCpuState->RegEAX |= (BIT1 | BIT30);
        if(Report0199Error)
        {
        	VarSize = sizeof(UINT8);
        	Status = pRS->SetVariable(
                			L"SysPwdInvalidError",
                			&gLenovoGlobalVariableGuid,
                			EFI_VARIABLE_NON_VOLATILE | \
                            EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                            EFI_VARIABLE_RUNTIME_ACCESS,
                			VarSize,
                			&SysPwdInvalidError
		        		);
        }
    	Status = EFI_ACCESS_DENIED;
    }
    else
    {
        Status = CheckInputPassword(pOemSwSmiCpuState);
        if(EFI_ERROR(Status))
        {
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                LenovoPswSmmReadProtocol->PAPRetryCount += 1;
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            // New password require no verify POP
            //    LenovoPswSmmReadProtocol->POPRetryCount += 1;
            }
            
            *RetryCount = *RetryCount + 1;          
            pOemSwSmiCpuState->RegEAX |= (BIT0 | BIT30);            
        }
        else{
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                LenovoPswSmmReadProtocol->PAPRetryCount = 0;
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            // New password require no verify POP
            //    LenovoPswSmmReadProtocol->POPRetryCount = 0;
            }
            
            *RetryCount = 0;
        }
    }
//    if(LenovoPswSmmReadProtocol) LenovoPswSmmReadProtocol->SMIPasswordRetryCount = *RetryCount;

    return Status;
}


/**
    Procedure:   PAPPresent
    Description: PAP Present, if no PAP ,pop consider as PAP

    @param NULL
    
    @retval BOOLEAN
            
**/
BOOLEAN
PAPPresent()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMITSESETUP                 AMITSESetupVar;
    UINTN                       VariableSize;
    UINT16                      EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
    
    MemSet((VOID *)EmptyPassword, sizeof(EmptyPassword), 0);
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable (L"AMITSESetup",
            &gAmiTseSetupVarGuid,
            NULL,
            &VariableSize,
            &AMITSESetupVar
            );
    if(!EFI_ERROR(Status)){
        if(MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return TRUE;
        // New password require no verify POP
        // if(MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return TRUE;
    }
    
    return FALSE;
}


/**
    Procedure:   MFGDoneSet
    Description: MFGDone Set or not

    @param NULL
    
    @retval BOOLEAN
            
**/
BOOLEAN
MFGDoneSet()
{
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pSmst->SmmLocateProtocol (&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            return (BOOLEAN)(SysManuSetting.MFGDone);
        }
    }
    
    return FALSE;
}


/**
    Procedure:   CheckPAPPresentWhenMFGDoneSet
    Description: CheckPAPPresent when MFGDone Set.
    
    @param NULL
    
    @retval BOOLEAN
            
**/
EFI_STATUS
CheckPAPPresentWhenMFGDoneSet(
  IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    if(MFGDoneSet() && !LRSLoaded()){
        if(!PAPPresent())
        {
            pOemSwSmiCpuState->RegEAX |= BIT0;  //password check failed
            return EFI_NOT_READY;
        }
    }
    
    return EFI_SUCCESS;
}


/**
    Procedure:   CheckDeploymentMode
    Description: PAP Present,if no PAP ,pop consider as PAP

    @param NULL
    
    @retval BOOLEAN
            
**/
BOOLEAN
CheckDeploymentMode()
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN VariableSize;
    BOOLEAN DeploymentBootMode = FALSE;
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"DeploymentMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &DeploymentBootMode);
    LEM_DEBUG (( DEBUG_ERROR,"[LEM] GetVariable DeploymentBootMode %x \n",DeploymentBootMode));
    if(Status == EFI_SUCCESS && DeploymentBootMode) return TRUE;
    
    return FALSE;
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
