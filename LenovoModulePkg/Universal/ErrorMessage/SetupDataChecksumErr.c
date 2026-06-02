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
// $Header:\Universal\ErrorMessage\SetupDataChecksumErr.c   2013/8/26 15:42:03   DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/8/26 15:42:38 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\ErrorMessage\SetupDataChecksumErr.c $
//
// 2. 2014/6/12 16:16:52  DerekLun
// [TAG]    LEM_D20140612_CAPSULE0162ERROR
// [Symptom]0162 error will show with command afudos /n /sp /capsule.
//
// 1. 2013/8/26 15:42:42	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetupDataChecksumErr.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <Setup.h>
#include <LEMTseEsa.h>
#include <GenericVar.h>
#include <OA2RomHoleData.h>
#include <Include\LmTSECallback.h>
#include <Library\OEMEMLib.h>
#include <LemProductType.h>
#include <Protocol\LEMPostFlagProtocol.h>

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
//[Add]LEM_D20140612_CAPSULE0162ERROR Start
EFI_STATUS
ComputeandUpdateNvRamCheckSum(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupData;
    UINTN  VariableSize = 0;
    UINT16  SetupCheckSum = 0;
    
    //Now we only support setup var.
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
            &gEfiSetupGuid,
            NULL,
            &VariableSize,
            &SetupData
            );
    if(EFI_ERROR(Status))  return  Status;
    
    SetupCheckSum = CalculateChecksumWord(&SetupData,VariableSize);

    Status = pRS->SetVariable( LemSetupCheckSum,&gLenovoGlobalVariableGuid, VARATTRIBUTES_NV_BS_RS, sizeof(UINT16), &SetupCheckSum);

    return Status;
}
//[Add]LEM_D20140612_CAPSULE0162ERROR End

/**
    Procedure:   SetupDataChecksumErrorCallback
    Description:  
        
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID SetupDataChecksumErrorCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status;
    UINTN                   VarSize;
    UINT8                   SetupDataChecksumErrorFlag = 0;


    //recal Setup Checksum!!!
    ComputeandUpdateNvRamCheckSum();
    
    //Check Error Flag
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(LemSetupCheckSumErrorFlagVarName,
                &gLenovoGlobalVariableGuid,
                NULL,
                &VarSize,
                &SetupDataChecksumErrorFlag
    );
    if( EFI_ERROR(Status) || (SetupDataChecksumErrorFlag == 1)) {
        //Clear Error Flag
        SetupDataChecksumErrorFlag = 0;
	    VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(LemSetupCheckSumErrorFlagVarName,
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &SetupDataChecksumErrorFlag
		            );
    }

    return;
}

/**
    Procedure:   CheckSetupDataChecksumError
    Description:  
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID CheckSetupDataChecksumError(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    UINT8               SetupDataChecksumErrorFlag = 0, SetupChecksumBad = 0xff;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;  
//LEM_D201500714_FL_0162RemoveMfgChk-    UINTN                   DataSize;
//LEM_D201500714_FL_0162RemoveMfgChk-    LE_SLP20_ROMHOLE_DATA   *RomHoleData_K0 = NULL;
//LEM_D201500714_FL_0162RemoveMfgChk-    UINT8                   ProductType ;
//LEM_D20140723_FL_EIP176109 -s
    BOOLEAN             RecoveryFail = FALSE;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    IoWrite8(0x72,CMOS_RECOVERY_0162_ERROR); 
    RecoveryFail = (IoRead8(0x73) == CMOS_RECOVERY_0162_ERROR) ? TRUE : FALSE;
    if(RecoveryFail){
        IoWrite8(0x72,CMOS_RECOVERY_0162_ERROR); IoWrite8(0x73,0);
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo POST Error][0162] RecoveryFail = %x \n" ,RecoveryFail));
//LEM_D20140723_FL_EIP176109 -e
    
    //firstly, need to register calback function to clear error status when press F10 in SETUP
    Status = pBS->CreateEvent(
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK, //Need to execute END!!!
                    SetupDataChecksumErrorCallback, 
                    NULL, 
                    &Event
                    );
    if (!EFI_ERROR(Status)) {
        Status = pBS->RegisterProtocolNotify(
                    &gLemTseSetupSaveAndResetEventGuid,
                    Event,
                    &pRegistration
                    );
    }
    
    //Under manufacture mode, 0162 error will not show .
//    if(IsLEMManufacturingMode()) {
    //if first time we get here, check SetupDataChecksumError var
        VarSize = sizeof(UINT8);
        Status = pRS->GetVariable(LemSetupCheckSumErrorFlagVarName,
            &gLenovoGlobalVariableGuid,
            NULL,
            &VarSize,
            &SetupDataChecksumErrorFlag
        );

        if(Status == EFI_NOT_FOUND) {
            //if not found, set SetupDataChecksumError to none
            SetupDataChecksumErrorFlag = 0x00;
            VarSize = sizeof(UINT8);
            Status = pRS->SetVariable(LemSetupCheckSumErrorFlagVarName,
                    &gLenovoGlobalVariableGuid,
                    VARATTRIBUTES_NV_BS,
                    VarSize,
                    &SetupDataChecksumErrorFlag
                    );
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  SetupDataChecksumError NOT FOUND, init to value 0 status = %r \n", Status));
        }
        //if in MFG mode, do not record system fan error, return
//        return;
//    }

    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
//#if defined NVRAMWrapper_SUPPORT && NVRAMWrapper_SUPPORT
//#else
        POST_FLAG_READ_MARCO(PostFlagProtocol, SetupChecksumBad, sizeof(UINT8),&SetupChecksumBad);
//#endif
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  PostFlag SetupChecksumBad = %x \n" ,SetupChecksumBad));
    
    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( LemSetupCheckSumErrorFlagVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &VarSize,\
                               &SetupDataChecksumErrorFlag);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable LemSetupCheckSumErrorFlagVarName %r value %x \n" ,Status, SetupDataChecksumErrorFlag));
    
    if(
//            EFI_ERROR(Status) ||
            (SetupChecksumBad == 0x55)
            || SetupDataChecksumErrorFlag
            || RecoveryFail//LEM_D20140723_FL_EIP176109
    ) {
        SetupDataChecksumErrorFlag = 1; //If first boot,error occured.
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(LemSetupCheckSumErrorFlagVarName,
                    &gLenovoGlobalVariableGuid, \
                    VARATTRIBUTES_NV_BS, \
                    VarSize, \
                    &SetupDataChecksumErrorFlag \
                    );
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo POST Error][0162] error occur \n"));
    }

    if (SetupDataChecksumErrorFlag == 1) {
        //report error!!!
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
// when 0162 error occured , Serail Num Style need load default, so when change this rooting 
// Please update SetupDataChecksumErrOccur.c also.        
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
        LenovoELogStatusCodeReportWorker(5);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 5, 0, NULL, NULL); //bit 29 for Lenovo define
//<<<< Add Event Log Function
#endif              
    }
    return;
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
