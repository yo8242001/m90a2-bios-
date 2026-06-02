//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemPwdCk.c

Password Check protocol is for BIOS to indicate AFU that BIOS password exists and 
needs to initiate password checking before flashing BIOS. AFU will set OEM_PC_CK 
in dbGetCkSts field and send OFBD data to BIOS to report password checking is 
required or not.
 
If password check function is requested then BIOS should fill out password length 
in dwPwdLen field. Afterward AFU asks user to input password with specified password
length given from BIOS in field dwPwdLen and fill user input password in memory 
buffer after signature of OFBD_EXT_TBL_END for BIOS to do the comparison. 
*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "OemPwdCk.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
//Add PWD check function, when we flash BIOS by afu tools.  Ken+ S 131203
#include <Setup.h>
#include <LmTSECallback.h>
#include <protocol\PasswordEncodeProtocol.h>
#include <SMM.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Flash.h>
#include <GenericVar.h>
#include <OfbdFuncInc.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Library\LEMPOSTErrorLib.h>

//EIP498056:Add check function about MFGdone and password
#include <OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
//EIP498056:Add check function about MFGdone and password

EFI_GUID gEfiSetupGuid = SETUP_GUID;
EFI_GUID gAMITSESetupGuid = AMITSESETUP_GUID;
EFI_GUID gEfiLenovoPasswordEncodeProtocolGuid = EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL_GUID;
EFI_GUID gEfiLenovoPasswordEncodeSmmProtocolGuid = EFI_LENOVO_PASSWORD_ENCODE_SMM_PROTOCOL_GUID;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LenovoPasswordEncodeProtocol;
EFI_GUID gLemPasswordSmmStoreProtocolGuid = LEM_PASSWORD_SMM_STORE_PROTOCOL_GUID;
//Lenovo_eModule_Files_Override End

static int ErrorNum = 0;

//EIP498056:Add check function about MFGdone and password
BOOLEAN
PAPPresent()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMITSESETUP                 AMITSESetupVar;
    UINTN                       VariableSize;
    UINT16                      EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
    
    MemSet((VOID *)EmptyPassword, sizeof(EmptyPassword), 0);
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable (
            L"AMITSESetup",
            &gAMITSESetupGuid,
            NULL,
            &VariableSize,
            &AMITSESetupVar
            );
    if(!EFI_ERROR(Status)){
        if(MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return TRUE;
        //if(MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return TRUE;
    }
    
    return FALSE;
}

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
//EIP498056:Add check function about MFGdone and password

//Lenovo_eModule_Files_Override Start
//LEM_FL_D20150609_EventLogIssue Start
 
/**
    Procedure:   LogHddSecurityError
    Description:  
    
    @param[in] 
    
    @retval   

**/
static
VOID LogSysPwdRetryError()
{
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    EFI_STATUS      Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    UINT8           RtFlashPwdRtyEr = RuntimeFlashSysPwdRetryError;

    LEMLogPswInvalidError();
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status) && SmmPostFlagProtocol){
        POST_FLAG_WRITE_MARCO(SmmPostFlagProtocol, RtFlashPwdRtyEr, sizeof(UINT8), &RtFlashPwdRtyEr);
    }
#endif
    return;
}
//LEM_FL_D20150609_EventLogIssue End

//EIP498056:Add check function about MFGdone and password

//(Inv)(EIP515715)>>>
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   OFBDSceMfgdoneGetHandle
//
// Description: OFBD Mfgdone Get Handle
//
// Input:
//      IN OUT OFBD_HDR *pOFBDHdr
// Output:
//      EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OFBDSceMfgdoneGetHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;
    OFBD_TC_52_PC_STRUCT *PwdCkStructPtr; 

    PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR));
    PwdCkStructPtr->dbRetSts =  OEM_RS_PC_MFG_FLAG;
    PwdCkStructPtr->dwPwdLen = MFGDoneSet()? 1: 0; 

    return(Status);
}

//Add PWD check function, when we used Sce tools with MFGdone.  

/**
    Procedure: OFBDScePwdGetHandle
    Description: OFBD Password Get Handle

    @param  IN OUT OFBD_HDR *pOFBDHdr

    @retval EFI_STATUS
     
**/
EFI_STATUS
OFBDScePwdGetHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_GUID gEfiGlobalVariableGuid = EFI_GLOBAL_VARIABLE;  //Ken+ 131203
#if OEM_PWDCK_SAMPLE_TEST
    char *DisOemStrPwd1 = "Password";
    char *DisOemStrPwd2 = "Password Retry count exceeded!";
    UINT8 *pOFBDTblEnd;
    OFBD_TC_52_PC_STRUCT *PwdCkStructPtr; 
    
	// No need check PAP when not set PAP
    if(/*!MFGDoneSet() ||*/ !PAPPresent())
        return (EFI_NOT_READY);

    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
    PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR));
    PwdCkStructPtr->dbRetSts =  OEM_RS_PC_REQ;
    PwdCkStructPtr->dwPwdLen = SETUP_PASSWORD_LENGTH;   
    if(ErrorNum < PASSWORD_RETRY_NUM)
    {
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;  
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd1);      
    }
    else
    {
        LogSysPwdRetryError();  //LEM_FL_D20150609_EventLogIssue
        PwdCkStructPtr->dbRetSts |= OEM_RS_PC_TIMES_EXCEEDED;
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;   
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd2);      
    }
#endif

    return(Status);
}
//EIP498056:Add check function about MFGdone and password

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
*/
//LEM_D201800516_CZ_CusPSWMode End
//Add PWD check function, when we flash BIOS by afu tools.  Ken+ E 131203
//Lenovo_eModule_Files_Override End
    
/**
   	Ofbd (Oem Password Get handle)
	
	This function is used to tell the Afu, the BIOS password length.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDPwdGetHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if OEM_PWDCK_SAMPLE_TEST
    char *DisOemStrPwd1 = "Password";
    char *DisOemStrPwd2 = "Password Retry count exceeded!";
    UINT8 *pOFBDTblEnd;
    OFBD_TC_52_PC_STRUCT *PwdCkStructPtr; 
//Lenovo_eModule_Files_Override Start
    EFI_GUID gEfiGlobalVariableGuid = EFI_GLOBAL_VARIABLE;  //Ken+ 131203
    //Ken+ S 131203
    SETUP_DATA              gSetupData;
    AMITSESETUP             AMITSESetupVar;
    UINTN                   VariableSize;
    UINT16                  EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
//Ken+ E 131203  
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;	
    UINT32                  PAPPOPInstalled = 0;
    BOOLEAN                 RetryCountExceed = FALSE;
    UINT8                   AFUPswFlagValue = 1;


//Ken+ Start	 131203
    //check AdminPassword!!!
        VariableSize = sizeof(AMITSESETUP);
        Status = pRS->GetVariable(
                L"AMITSESetup",
                &gAMITSESetupGuid,
                NULL,
                &VariableSize,
                &AMITSESetupVar
        );
        
        if(EFI_ERROR(Status)) return (EFI_NOT_READY);

        MemSet( (VOID*)EmptyPassword , sizeof(EmptyPassword), 0x00);
        
        if(!MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
            if(!MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return (EFI_NOT_READY);
        }

        //check need psw check!!!        
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable(
                    L"Setup",
                    &gEfiSetupGuid,
                    NULL,
                    &VariableSize,
                    &gSetupData
                   );
      
        if(EFI_ERROR(Status) || (gSetupData.Flashing_Check_PAP_Enable == 0)) {	
            return (EFI_NOT_READY);
        }	        
//Ken+ End
        
        
        //get AFUPswFlag	    
        VariableSize = sizeof(UINT8);
        Status = pRS->GetVariable(
                    L"AFUPswFlag",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &VariableSize,
                    &AFUPswFlagValue
            );
        LEM_DEBUG (( DEBUG_VERBOSE, "\nivan --3-- Status=%x AFUPswFlagValue=%x\n",Status,AFUPswFlagValue));
//LEM_D20140609_IH_ResetAFUPswFlagValue >>>		
        if(!EFI_ERROR(Status) && AFUPswFlagValue == 0){//	   return (EFI_NOT_READY);
            
            AFUPswFlagValue =1;
            Status = pRS->SetVariable (
                                L"AFUPswFlag",
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize,
                                &AFUPswFlagValue
                            );
            return (EFI_NOT_READY);
        }
//LEM_D20140609_IH_ResetAFUPswFlagValue <<<    
//Lenovo_eModule_Files_Override End
    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
    PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
    PwdCkStructPtr->dbRetSts =  OEM_RS_PC_REQ;
    //Lenovo_eModule_Files_Override-- PwdCkStructPtr->dwPwdLen = 7;  //Ken-
//Lenovo_eModule_Files_Override Start
    PwdCkStructPtr->dwPwdLen = SETUP_PASSWORD_LENGTH;   //Ken+
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(!EFI_ERROR(Status)){
//    if(LenovoPswSmmReadProtocol) ErrorNum = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
        PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
        
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
        }
    }
//Lenovo_eModule_Files_Override End
    
//Lenovo_eModule_Files_Override--    if(ErrorNum < PASSWORD_RETRY_NUM)
    if(RetryCountExceed ==  FALSE)    //Lenovo_eModule_Files_Override++
    {
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;  //Lenovo_eModule_Files_Override++
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd1);      //Lenovo_eModule_Files_Override++
    }
    else
    {
        LogSysPwdRetryError();  //LEM_FL_D20150609_EventLogIssue    //Lenovo_eModule_Files_Override++
        PwdCkStructPtr->dbRetSts |= OEM_RS_PC_TIMES_EXCEEDED;
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;   //Lenovo_eModule_Files_Override++
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd2);      //Lenovo_eModule_Files_Override++
    }
#endif

    return(Status);
}

/**
   	Ofbd (Oem Password Check handle)
	
	This function is used to check the user input password, which get from Afu.
	
	@param pOFBDHdr - Ofbd header.

  	@return EFI_STATUS
  	@retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDPwdCheckHandle(
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

#if OEM_PWDCK_SAMPLE_TEST
    char *DisOemStrPwdOK = "Password Comparison successes!";
    char *DisOemStrPwdErr = "Password Comparison error!";
    char *DisOemStrPwdErr2 = "Password Retry count exceeded!";
    //Lenovo_eModule_Files_Override--  char *Password = "0123456";
    UINT8 *pOFBDTblEnd;
//Lenovo_eModule_Files_Override Start
    UINT8                   pHashBuffer[PW_ASSETID_LENGTH]; 
    CHAR16                  TempBuffer[SETUP_PASSWORD_LENGTH];
    CHAR16                  EmptyBuffer[SETUP_PASSWORD_LENGTH];
    UINTN	                ii;
    AMITSESETUP             AMITSESetupVar;
	UINTN                   VariableSize;
	EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol = NULL;
//Lenovo_eModule_Files_Override End
	OFBD_TC_52_PC_STRUCT *PwdCkStructPtr;   

//Lenovo_eModule_Files_Override Start
//LEM_D201800516_CZ_CusPSWMode Start	   
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//    UINT64      MaxRetryCount =0;
//LEM_D201800516_CZ_CusPSWMode End   
    UINT16      EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
    BOOLEAN     PasswordCheck = FALSE;
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    UINT32      PAPPOPInstalled = 0;
    BOOLEAN     RetryCountExceed = FALSE;
//Lenovo_eModule_Files_Override End
    BOOLEAN     bValidPassword = TRUE;
    
    
    PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDHdr + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR)); 
    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + gOFBD_Size);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] OFBDPwdCheckHandle entry \n"));
    
//Lenovo_eModule_Files_Override Start
        MemSet( pHashBuffer, PW_ASSETID_LENGTH, 0 ); 

        MemSet( TempBuffer, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 );
        MemSet( EmptyBuffer, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 );

        if((PwdCkStructPtr->dwPwdLen)>SETUP_PASSWORD_LENGTH)  return EFI_INVALID_PARAMETER;
        for (ii=0; ii<PwdCkStructPtr->dwPwdLen; ii++) {
            if(ii && ii%16 == 0)
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
            }
            
            LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",pOFBDTblEnd[ii]));
	            if(pOFBDTblEnd[ii] == 0/*NULL*/) break; //Invalid Password; NULL terminator 
	            MemCpy(&(TempBuffer[ii]),&(pOFBDTblEnd[ii]),1);
	        }
	    
	    if(!MemCmp((VOID *)TempBuffer, (VOID *)EmptyBuffer, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH))
	    {
	        LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] Invalid Password \n"));
	        bValidPassword = FALSE;
	    }
	    
	    VariableSize = sizeof(AMITSESETUP);
	    Status = pRS->GetVariable(
	                L"AMITSESetup",
	                &gAMITSESetupGuid,
	                NULL,
	                &VariableSize,
	                &AMITSESetupVar
	            );
	    
	    if(EFI_ERROR(Status)) return Status;
	    
	    MemSet( (VOID*)EmptyPassword , sizeof(EmptyPassword), 0x00);
	    
	     Status = pSmst->SmmLocateProtocol (&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &PasswordEncodeProtocol);
	        if(EFI_ERROR(Status)) 
	        {
	        	return Status;
	        }
	        
	        // Hash the input Password
	    if(bValidPassword)
	    {
	        Status =PasswordEncodeProtocol->EfiLenovoPapPopEncode(
                    TempBuffer,
                    sizeof(CHAR16)*SETUP_PASSWORD_LENGTH,
                    pHashBuffer,
                    PW_ASSETID_LENGTH);
                    
	        if(EFI_ERROR(Status)) 
            {
	            return Status;
            }
	    }
	    
///Ken+ E 131203
//LEM_D201800516_CZ_CusPSWMode Start	    
//    Status = CheckPSWCustomerMode(&RetryCount,&CustomerMode);    
//LEM_D201800516_CZ_CusPSWMode End	
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(EFI_ERROR(Status)) return Status;
    
//    if(LenovoPswSmmReadProtocol) ErrorNum = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
    PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
    
//Lenovo_eModule_Files_Override-- if(!MemCmp(pOFBDTblEnd, Password, PwdCkStructPtr->dwPwdLen))
    if(bValidPassword)
    {
        if(MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
            if(!MemCmp(pHashBuffer, AMITSESetupVar.AdminPassword, PW_ASSETID_LENGTH)) PasswordCheck = TRUE;
        }else if(MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
            if(!MemCmp(pHashBuffer, AMITSESetupVar.UserPassword, PW_ASSETID_LENGTH)) PasswordCheck = TRUE;
        }
    }
    else
    {
        PasswordCheck = FALSE;
    }
//Lenovo_eModule_Files_Override End
    
//Lenovo_eModule_Files_Override--	if(!MemCmp(pOFBDTblEnd, Password, PwdCkStructPtr->dwPwdLen))
    if(PasswordCheck)  //Lenovo_eModule_Files_Override++
    {
//Lenovo_eModule_Files_Override Start
        ErrorNum = 0;
        
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            LenovoPswSmmReadProtocol->PAPRetryCount = 0;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            LenovoPswSmmReadProtocol->POPRetryCount = 0;
        }
//Lenovo_eModule_Files_Override End
        
        PwdCkStructPtr->dbRetSts |= OEM_RS_PC_CK_OK;
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;  //Lenovo_eModule_Files_Override++
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwdOK);   //Lenovo_eModule_Files_Override++
    }
    else
    {
        ErrorNum++;
        
//Lenovo_eModule_Files_Override Start
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            LenovoPswSmmReadProtocol->PAPRetryCount += 1;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            LenovoPswSmmReadProtocol->POPRetryCount += 1;
        }
        
        if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
            if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
        }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
            if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
        }
//Lenovo_eModule_Files_Override End
        
		PwdCkStructPtr->dbRetSts |= 0;
//Lenovo_eModule_Files_Override Start
//LEM_D201800516_CZ_CusPSWMode Start		
//		if(CustomerMode){
//		    if(RetryCount == 2){
//		        MaxRetryCount = ~1;    
//		    }else if(RetryCount == 0){
//		        MaxRetryCount = 100;
//		    }else{
//		        MaxRetryCount = RetryCount;  
//		    }
//		}else{
//		    MaxRetryCount = 3;
//		}
		
//        if(ErrorNum < MaxRetryCount)
//LEM_D201800516_CZ_CusPSWMode End		
//Lenovo_eModule_Files_Override End
		
//Lenovo_eModule_Files_Override--        if(ErrorNum < PASSWORD_RETRY_NUM)
        if(RetryCountExceed == FALSE)    //Lenovo_eModule_Files_Override++
        {   	
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;    //Lenovo_eModule_Files_Override++
            Strcpy((char *)pOFBDTblEnd,  DisOemStrPwdErr);   //Lenovo_eModule_Files_Override++
        }
        else
        {
            LogSysPwdRetryError();  //LEM_FL_D20150609_EventLogIssue    //Lenovo_eModule_Files_Override++
            PwdCkStructPtr->dbRetSts |= OEM_RS_PC_TIMES_EXCEEDED;
            pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;   //Lenovo_eModule_Files_Override++
            Strcpy((char *)pOFBDTblEnd, DisOemStrPwdErr2); //Lenovo_eModule_Files_Override++
        }
	}
//	if(LenovoPswSmmReadProtocol) LenovoPswSmmReadProtocol->SMIPasswordRetryCount = ErrorNum;    //Lenovo_eModule_Files_Override++

#endif
    return(Status);
}
//Lenovo_eModule_Files_Override Start

//Add PWD check function, when we update TPM firmware by DevCapWIN.EXE tools.
 
/**
    Procedure:   OFBDDCUPwdGetHandle
    Description:  OFBD Device Capsule Update Password Get Handle
    
    @param[in][out]OFBD_HDR *pOFBDHdr
    
    @retval   EFI_STATUS

**/
EFI_STATUS
OFBDDCUPwdGetHandle( 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_GUID gEfiGlobalVariableGuid = EFI_GLOBAL_VARIABLE;  //Ken+ 131203
#if OEM_PWDCK_SAMPLE_TEST
    char *DisOemStrPwd1 = "Password";
    char *DisOemStrPwd2 = "Password Retry count exceeded!";
    UINT8 *pOFBDTblEnd;
    OFBD_TC_52_PC_STRUCT *PwdCkStructPtr; 
    //Ken+ S 131203
    SETUP_DATA              gSetupData;
    AMITSESETUP             AMITSESetupVar;
    UINTN                   VariableSize;
    UINT16                  EmptyPassword[SETUP_PASSWORD_LENGTH] = {0};
//Ken+ E 131203  
    LEM_PASSWORD_SMM_READ_PROTOCOL *LenovoPswSmmReadProtocol = NULL;
    UINT32      PAPPOPInstalled = 0;
    BOOLEAN     RetryCountExceed = FALSE;
    UINT8                   AFUPswFlagValue = 1;
//LEM_D201800516_CZ_CusPSWMode Start	
//    UINT8       RetryCount = 0;
//     BOOLEAN     CustomerMode = FALSE;
//     UINT64      MaxRetryCount =0;
//LEM_D201800516_CZ_CusPSWMode End
//Ken+ Start     131203
    //check AdminPassword!!!
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
                    L"AMITSESetup",
                    &gAMITSESetupGuid,
                    NULL,
                    &VariableSize,
                    &AMITSESetupVar
    );

    if(EFI_ERROR(Status)) return (EFI_NOT_READY);

    MemSet( (VOID*)EmptyPassword , sizeof(EmptyPassword), 0x00);
    
    if(!MemCmp((VOID *)(&(AMITSESetupVar.AdminPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))){
        if(!MemCmp((VOID *)(&(AMITSESetupVar.UserPassword[0])), (VOID *)EmptyPassword, sizeof(EmptyPassword))) return (EFI_NOT_READY);
    }

    //check need psw check!!!        
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
                    L"Setup",
                    &gEfiSetupGuid,
                    NULL,
                    &VariableSize,
                    &gSetupData
                    );
                  
    if(EFI_ERROR(Status)) {  
        return (EFI_NOT_READY);
    }           
//Ken+ End

    //get AFUPswFlag        
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
                    L"AFUPswFlag",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &VariableSize,
                    &AFUPswFlagValue
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "\nivan --3-- Status=%x AFUPswFlagValue=%x\n",Status,AFUPswFlagValue));
//LEM_D20140609_IH_ResetAFUPswFlagValue >>>     
    if(!EFI_ERROR(Status) && AFUPswFlagValue == 0){//      return (EFI_NOT_READY);
        AFUPswFlagValue =1;
        Status = pRS->SetVariable (
                        L"AFUPswFlag",
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        VariableSize,
                        &AFUPswFlagValue
                        );
        return (EFI_NOT_READY);
    }
//LEM_D20140609_IH_ResetAFUPswFlagValue <<<    
    pOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + (pOFBDHdr->OFBD_Size));
    PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDHdr + pOFBDHdr->OFBD_HDR_SIZE + sizeof(OFBD_EXT_HDR)); 
    PwdCkStructPtr->dbRetSts =  OEM_RS_PC_REQ;
     // PwdCkStructPtr->dwPwdLen = 7;  //Ken-
    PwdCkStructPtr->dwPwdLen = SETUP_PASSWORD_LENGTH;   //Ken+
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(EFI_ERROR(Status)) return Status;
    
//    if(LenovoPswSmmReadProtocol) ErrorNum = LenovoPswSmmReadProtocol->SMIPasswordRetryCount;
    PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
    
    if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
        if(LenovoPswSmmReadProtocol->PAPRetryCount >= LenovoPswSmmReadProtocol->PAPMaximumRetryCount) RetryCountExceed = TRUE;
    }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
        if(LenovoPswSmmReadProtocol->POPRetryCount >= LenovoPswSmmReadProtocol->POPMaximumRetryCount) RetryCountExceed = TRUE;
    }
    
//LEM_D201800516_CZ_CusPSWMode Start	
//    if(CustomerMode){
//        if(RetryCount == 2){
//            MaxRetryCount = ~1;    
//        }else{
//            MaxRetryCount = RetryCount;  
//        }
//    }else{
//        MaxRetryCount = 3;
//    }
//    if(ErrorNum < MaxRetryCount)
//LEM_D201800516_CZ_CusPSWMode End	
    if(RetryCountExceed == FALSE)
    {
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;  //Ken+
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd1);      //Ken+     
    }
    else
    {
        LogSysPwdRetryError();  //LEM_FL_D20150609_EventLogIssue
        PwdCkStructPtr->dbRetSts |= OEM_RS_PC_TIMES_EXCEEDED;
        pOFBDHdr->OFBD_RS |= OFBD_RS_DIS_OEMSTR;   //Ken+
        Strcpy((char *)pOFBDTblEnd, DisOemStrPwd2);      //Ken+
    }
#endif

    return(Status);
}
//Lenovo_eModule_Files_Override End

/**
   	This function is Ofbd Oem Password Check function entry point

	@param[in]       Buffer           - Ofbd header.
  	@param[in][out]  pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 

VOID OEMPWDCKEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
    OFBD_HDR *pOFBDHdr;
    OFBD_EXT_HDR *pOFBDExtHdr; 
    VOID *pOFBDTblEnd;
    OFBD_TC_52_PC_STRUCT *PwdCkStructPtr;    

//Lenovo_eModule_Files_Override--    if(*pOFBDDataHandled == 0)
    if(1)//in case CRB use OFBD_FS_PWD too    //Lenovo_eModule_Files_Override++
    {
        pOFBDHdr = (OFBD_HDR *)Buffer;
        pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
        PwdCkStructPtr = (OFBD_TC_52_PC_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
        pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    

        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDHdr address is:%x ------\n",pOFBDHdr));
        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDTblEnd address is:%x ------\n",*(UINT64 *)((UINT8 *)pOFBDTblEnd -sizeof(OFBD_END))));
        
        if(pOFBDHdr->OFBD_FS & OFBD_FS_PWD)
        {   
            //Check Type Code ID
            if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_PWD)
            {  
                //IoWrite32(0x300, *(UINT32 *)((UINT8 *)pOFBDTblEnd -4)); //debug
                if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_OPC_GET)
                {
                    if(OFBDPwdGetHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }
                else if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_OPC_CHECK)
                {
                    if(OFBDPwdCheckHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }
                //Lenovo_eModule_Files_Override Start
                /*if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_DEV_OPC_GET)
                {
                    if(OFBDDCUPwdGetHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }*/
                /*else if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_DEV_OPC_CHECK)
                {
                    if(OFBDPwdCheckHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }*/
//Lenovo_eModule_Files_Override End
//EIP498056:Add check function about MFGdone and password start
                else if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_SCE_GET)
                {
                    if(OFBDScePwdGetHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                                }
                else if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_SCE_CHECK)
                {
                    if(OFBDPwdCheckHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }
				else if(PwdCkStructPtr->dbGetCkSts == OFBD_TC_SCE_GET_MFG_FLAG)
                {
                    if(OFBDSceMfgdoneGetHandle(pOFBDHdr) == EFI_SUCCESS)
                    {
                        //OEM ROM ID Data Handled.
                        *pOFBDDataHandled = 0xFF;      
                        return;
                    }
                }
//(Inv)(EIP515715)<<<
//EIP498056:Add check function about MFGdone and password end
                

                /*//Not OEM ROM ID Data.
                *pOFBDDataHandled = 0;          
                return;*/
            } 
            //else
            //{
                 //Error occured
                *pOFBDDataHandled = 0xFE;          
                return;
            //}
        }  
    }

    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
