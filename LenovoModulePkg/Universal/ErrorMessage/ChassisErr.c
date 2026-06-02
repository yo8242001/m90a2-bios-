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

//******************************************************************************
// $Header:\LenovoPkg\Universal\ErrorMessage\ChassisErr.c   2013/11/05 17:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\ChassisErr.c $
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChassisErr.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Library\LEMCSPLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <LEMTseEsa.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMBoardLib.h>
#include <LEMChassisIntrusionLibSample.h>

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

/**
    Procedure:   ChassisErrorCallback
    Description: Clear chassis error when save & exit.  
        
    @param [in]  EFI_EVENT Event,                     
    @param [in]   VOID *Context                    
    
    @retval VOID
    
**/
VOID ChassisErrorCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS	            Status;
    UINTN                   VarSize;
    UINT8                   ChassisErrorFlag = 0;

//J_200900708_002 >>
    UINTN               VariableSize;
    SYSTEM_ACCESS       SystemAccessVar;
    AMITSESETUP         AMITSESetupVar;
    EFI_GUID            gSysAccessGuid = SYSTEM_ACCESS_GUID;   
    EFI_GUID            gAMITSESetupGuid = AMITSESETUP_GUID;

    VariableSize = sizeof(SYSTEM_ACCESS);
    Status = pRS->GetVariable(L"SystemAccess",
        &gSysAccessGuid,
        NULL,
        &VariableSize,
        &SystemAccessVar
    );
    if(EFI_ERROR(Status)) SystemAccessVar.Access = SYSTEM_PASSWORD_USER;  //assume user access

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(L"AMITSESetup",
        &gAMITSESetupGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) AMITSESetupVar.AdminPassword[0] = 0;  //assume Admin password not set

//LEM_SK_D20150625_ClearChassisErr >>>
    if((SystemAccessVar.Access == SYSTEM_PASSWORD_USER) && (CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE))
        return;
    // check if clear bit or not, only admin access can clear this bit
    //SK-- if((SystemAccessVar.Access == SYSTEM_PASSWORD_ADMIN) && (CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE)) {  
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMClearChassisIntrusionRoutine();
#else
    Status = ClearChassisIntrusionRoutine();
#endif
#if LENOVO_ASSERT_EFI_ERROR
        ASSERT_EFI_ERROR(Status);
#endif
    //SK-- }
//LEM_SK_D20150625_ClearChassisErr <<<
//J_200900708_002 <<

    //Check chassis error flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"ChassisErrorFlag",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &ChassisErrorFlag
    );
    if( EFI_ERROR(Status) || \
        (!(EFI_ERROR(Status)) && (ChassisErrorFlag != 0x00))) {
        //Clear chassis error flag!
        ChassisErrorFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(
                    L"ChassisErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &ChassisErrorFlag
                    );
    }
    return;
}

/**
    Procedure:   CheckChassisIntrusionDetect
    Description: Error detection check if Chassis Intrusion is Detected 
        
    @param [in]  UINT16 ErrorNumber               
    
    @retval VOID
    
**/
VOID CheckChassisIntrusionDetect(
    IN UINT16 ErrorNumber
)
{
    EFI_EVENT           Event;
	VOID                *pRegistration;
    EFI_STATUS          Status;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    UINTN               VariableSize;
    SETUP_DATA          gSetupData;
    BOOLEAN             ChassisIntrusionFlag = FALSE;
    UINT8               ChassisErrorFlag = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    //firstly, need to register calback function to clear error status when press F10 in SETUP
    RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, ChassisErrorCallback,
        NULL,&Event, &pRegistration
        );

    //is enable?
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
        &gEfiSetupGuid,
        NULL,
        &VariableSize,
        &gSetupData
    );
#if (LemChassisIntrusio_SUPPORT)
    if ( EFI_ERROR(Status) || (gSetupData.Chassis_Intrusion_Enable == 0)) {
        ChassisErrorFlag = 0;
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"ChassisErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(UINT8),
                    &ChassisErrorFlag
                    );
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMClearChassisIntrusionRoutine();
#else
    Status = ClearChassisIntrusionRoutine();
#endif
#if LENOVO_ASSERT_EFI_ERROR
        ASSERT_EFI_ERROR(Status);
#endif
        return;
    }
#endif

    //Get Chassisintrusiong Stauts!!!
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#else
    Status = CheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#endif
#if LENOVO_ASSERT_EFI_ERROR
    ASSERT_EFI_ERROR(Status);
#endif
    if(EFI_ERROR(Status)) ChassisIntrusionFlag = FALSE;

    //Get Chassis Error Flag!!!
	VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable(L"ChassisErrorFlag",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                &ChassisErrorFlag
    );
    if (EFI_ERROR(Status)) {
        ChassisErrorFlag = 0;  
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(
                    L"ChassisErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(UINT8),
                    &ChassisErrorFlag
                    );          
    }
        
    if (ChassisIntrusionFlag || (ChassisErrorFlag == 1) ) {
        //set variable to record chassis error independently for later use
        ChassisErrorFlag = 1;
        VariableSize = sizeof(UINT8);
        Status = pRS->SetVariable(
                    L"ChassisErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    sizeof(UINT8),
                    &ChassisErrorFlag
                    );
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
        LenovoELogStatusCodeReportWorker(29);
        LenovoELogStatusCodeReportWorker(33);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 33, 0, NULL, NULL); //bit 29 for Lenovo define
//<<<< Add Event Log Function
#endif
    }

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
