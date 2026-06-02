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
// $Header:LenovoPkg\Universal\ErrorMessage\OtherErrorLog.c   2013/11/06 09:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/06 09:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorMessage\OtherErrorLog.c $
//
// 1. 2013/11/06 09:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OtherErrorLog.c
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
#include <Protocol\LEMErrorMessage.h>
 //LEM_CZ_D20140522_EventLog_Add Start
#include <GenericVar.h>
 //LEM_CZ_D20140522_EventLog_Add End

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
 //LEM_CZ_D20140522_EventLog_Add Start
 /*
// {AD5F2A7F-E5CE-4d33-8BB8-09124696700D}
#define  GUID_PWD_EVENT_LOG_GUID   {0xad5f2a7f, 0xe5ce, 0x4d33, 0x8b, 0xb8, 0x9, 0x12, 0x46, 0x96, 0x70, 0xd}

// {3FAA879C-67A8-44b9-83D4-B1524411B90F}
#define  GUID_SETUP_DATA_CHANGED_EVENT_LOG_GUID {0x3faa879c, 0x67a8, 0x44b9, 0x83, 0xd4, 0xb1, 0x52, 0x44, 0x11, 0xb9, 0xf}

// {75101588-21F9-4efb-9F46-34F5732F522B}
#define  GUID_HDP_PWD_CHANGED_EVENT_LOG_GUID {0x75101588, 0x21f9, 0x4efb, 0x9f, 0x46, 0x34, 0xf5, 0x73, 0x2f, 0x52, 0x2b}

// {001DAE89-A757-4380-BFF0-5756CF65C349}
#define GUID_BIOS_UPDATE_EVENT_LOG_GUID {0x1dae89, 0xa757, 0x4380, 0xbf, 0xf0, 0x57, 0x56, 0xcf, 0x65, 0xc3, 0x49}
*/
 //LEM_CZ_D20140522_EventLog_Add End
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   AddOtherErrorLogs
    Description: Add some other error logs. 
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
VOID
AddOtherErrorLogs(
    IN UINT16 ErrorNumber
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           BIOSPWDChangedFlag = 0x00, BIOSSetupDataChangedFlag = 0x00, HardDiskPwdChangedFlag = 0x00;      
    UINTN           VariableSize;
 //LEM_CZ_D20140522_EventLog_Add Start	
 /*
    EFI_GUID        BIOSPasswordChangedEventLogGUID = GUID_PWD_EVENT_LOG_GUID;
    EFI_GUID        BIOSSetupDataChangedEventLogGUID = GUID_SETUP_DATA_CHANGED_EVENT_LOG_GUID;
    EFI_GUID        HardDiskPwdChangedEventLogGUID = GUID_HDP_PWD_CHANGED_EVENT_LOG_GUID;
    EFI_GUID        BIOSUpdateEventLogGUID = GUID_BIOS_UPDATE_EVENT_LOG_GUID;
*/
 //LEM_CZ_D20140522_EventLog_Add End	
    UINT8           BIOSUpdateNVRAMFlag = 0x00;

    VariableSize = sizeof(UINT8);
    
// "BIOS password changed" Event Log.
        Status = pRS->GetVariable(LEMPassWordChangedVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
            &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End
            NULL,
            &VariableSize,
            &BIOSPWDChangedFlag
      );
 
    if (!EFI_ERROR(Status) && (BIOSPWDChangedFlag == 0x01)) {
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(31);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 31, 0, NULL, NULL); //bit 31 for Lenovo define	      
#endif
        BIOSPWDChangedFlag = 0x00; 
        Status = pRS->SetVariable(LEMPassWordChangedVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End						 
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                         VariableSize,
                         &BIOSPWDChangedFlag
                         );
      }
//BIOS Setup data changed.
        Status = pRS->GetVariable(LEMSetUpdataChangedVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End						 
                          NULL,
                          &VariableSize,
                          &BIOSSetupDataChangedFlag
                          );

    if (!EFI_ERROR(Status) && (BIOSSetupDataChangedFlag == 0x01)) {
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(32);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 32, 0, NULL, NULL); //bit 31 for Lenovo define	      
#endif
        BIOSSetupDataChangedFlag = 0x00; 
        Status = pRS->SetVariable(
 //LEM_CZ_D20140522_EventLog_Add Start			
        		LEMSetUpdataChangedVarName,
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End							 
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                         sizeof(UINT8),
                         &BIOSSetupDataChangedFlag
                         );
    }

//Hard Disk Password changed
        Status = pRS->GetVariable(LEMHDPChangedFlagVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End							 
                         NULL,
                         &VariableSize,
                         &HardDiskPwdChangedFlag
                       );

    if (!EFI_ERROR(Status) && (HardDiskPwdChangedFlag == 0x01)) {
#if ERROR_LOG_SUB_FUNCTION
       LenovoELogStatusCodeReportWorker(38);
       LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 38, 0, NULL, NULL); //bit 31 for Lenovo define	      
#endif
       HardDiskPwdChangedFlag = 0x00; 

       Status = pRS->SetVariable(
 //LEM_CZ_D20140522_EventLog_Add Start		   
		                 LEMHDPChangedFlagVarName,
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End							 
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                         sizeof(UINT8),
                         &HardDiskPwdChangedFlag
                         );
      }

//BIOS Update Event Log.

        Status = pRS->GetVariable(LEMBIOSUpdatedVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
                            &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End								
                            NULL,
                            &VariableSize,
                            &BIOSUpdateNVRAMFlag
                            );

    if(!EFI_ERROR(Status) && (BIOSUpdateNVRAMFlag == 0xAA)) {
        BIOSUpdateNVRAMFlag = 0x00;

        Status = pRS->SetVariable(LEMBIOSUpdatedVarName,
 //LEM_CZ_D20140522_EventLog_Add Start
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End							 
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                         sizeof(UINT8),
                         &BIOSUpdateNVRAMFlag
                         );
#if ERROR_LOG_SUB_FUNCTION
        LenovoELogStatusCodeReportWorker(36);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 36, 0, NULL, NULL);
#endif
    }else if(Status == EFI_NOT_FOUND){
        //Variable not found, Init to 0x00
        BIOSUpdateNVRAMFlag = 0x00;

        Status = pRS->SetVariable(
 //LEM_CZ_D20140522_EventLog_Add Start          
                         LEMBIOSUpdatedVarName,
                         &gLenovoGlobalVariableGuid,
 //LEM_CZ_D20140522_EventLog_Add End                             
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                         sizeof(UINT8),
                         &BIOSUpdateNVRAMFlag
                         );
    }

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
