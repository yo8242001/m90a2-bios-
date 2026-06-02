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
// $Header:LenovoPkg\Universal\ErrorMessage\TpmErr.c   2013/11/06 09:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/06 09:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\TpmErr.c $
//
// 1. 2013/11/06 09:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: TpmErr.c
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
#include <Library\LEMCSPLib.h>
#include <Library\LEMBoardLib.h>
#include <AmiHobs.h>
#include <Protocol\LEMErrorMessage.h>
#include <LEMTCGLibSample.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define TPM_ERROR_STATUS_HOB_GUID \
    {  0x68c4ead6, 0x34d7, 0x4c4d, 0xa9, 0xee, 0x6e, 0xf5, 0x71, 0xa5, 0x78, 0xd6   }
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
typedef struct {
    EFI_HOB_GUID_TYPE   Header;
    BOOLEAN             TPMSelftestError;
} TPM_ERROR_STATUS_HOB;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    checkTPMPostErr
    Description:  Get hob data to check if TPM error. 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID
checkTPMPostErr(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                gHobListGuid = HOB_LIST_GUID;
    VOID                    *pHobList = NULL;
    TPM_ERROR_STATUS_HOB    *pHob;
    EFI_GUID                guidTPMHob = TPM_ERROR_STATUS_HOB_GUID;
    POST_ERROR_LEVEL        ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);

    // Get Hob List
    pHobList = GetEfiConfigurationTable(pST, &gHobListGuid);
    if(pHobList) {
        // Find TPM Error Hob.
        pHob = (TPM_ERROR_STATUS_HOB*)pHobList;
        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &pHob)))
       {
           if (guidcmp(&pHob->Header.Name, &guidTPMHob)==0) {
               if(pHob->TPMSelftestError){
                   AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); 
#if ERROR_LOG_SUB_FUNCTION
                   LenovoELogStatusCodeReportWorker(29);
                   LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
#endif
               }
               break;
           }
       }
    }
 

    return;
}

/**
    Procedure:    checkTPMPresent
    Description:  Check is board have TPM routine. 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID
checkTPMPresent(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize;
    UINT8                   TPMPresentFlag;
    BOOLEAN                 BoardhaveTPMFlag = FALSE;
    POST_ERROR_LEVEL        ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
//init system fan var to none
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"TPMPresentFlag",
            &gLenovoGlobalVariableGuid,
            NULL,
            &VarSize,
            &TPMPresentFlag
    );
    if( EFI_ERROR(Status) ) return; 
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckIsBoardhaveTPMRoutine(&BoardhaveTPMFlag);
#else
    Status = CheckIsBoardhaveTPMRoutine(&BoardhaveTPMFlag);
#endif
#if LENOVO_ASSERT_EFI_ERROR
    ASSERT_EFI_ERROR(Status);
#endif
    
    if(!TPMPresentFlag && BoardhaveTPMFlag ){
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL);
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110328_EventLog01
#endif
    }
    
    return;
}

/**
    Procedure:    TPMFWSwitchErrorCallback
    Description:  Clear TPM FW Switch Error flag when save & exit. 
        
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID TPMFWSwitchErrorCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS              Status;
    UINTN                   VarSize;
    UINT8                   TPMFWSwitchErrorFlag = 0;
    
    //clear error status.
    TPMFWSwitchErrorFlag = 0;
    VarSize = sizeof(UINT8);
    Status = pRS->SetVariable(L"TPMFWSwitchErrorFlag",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                VarSize,
                &TPMFWSwitchErrorFlag
                );
    return;
}

/**
    Procedure:    TPMFWSwitchErrorDetect
    Description:  Error detection check if TPM FW Switch Erroris Detected 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID TPMFWSwitchErrorDetect(
    IN UINT16 ErrorNumber
)
{
    EFI_EVENT           Event;
    VOID                *pRegistration;
    EFI_STATUS          Status;
    UINTN               VariableSize;
    UINT8               TPMFWSwitchErrorFlag = 0;
    POST_ERROR_LEVEL    ErrorLevel;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);

    //Get TPMFWSwitch Error Flag!!!
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"TPMFWSwitchErrorFlag",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                &TPMFWSwitchErrorFlag
    );
    if (!EFI_ERROR(Status) && TPMFWSwitchErrorFlag == 1) {
        //need to register calback function to clear error status when press F10 in SETUP
        RegisterProtocolCallback(
            &gLemTseSetupSaveAndResetEventGuid, TPMFWSwitchErrorCallback,
            NULL,&Event, &pRegistration
            );
        
        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL); //LEM_D20140916_ErrorLevel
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
