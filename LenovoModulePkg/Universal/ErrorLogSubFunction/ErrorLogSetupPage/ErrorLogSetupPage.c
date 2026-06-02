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
// $Header:LenovoPkg\Universal\ErrorLogSubFunction\ErrorLogSetupPage\ErrorLogSetupPage.c   2017/1/10 10:00:15 IvanGu $
//
// $Revision: 1 $
//
// $Date:2017/1/10 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ErrorLogSubFunction\ErrorLogSetupPage\ErrorLogSetupPage.c $
//
// 1. 2017/1/10 10:03:37	IvanGu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ErrorLogSetupPage.c
//
// Description: 
//		simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#if EFI_SPECIFICATION_VERSION>0x20000
#include <Protocol/HiiString.h>
#include <Protocol/HiiDatabase.h>
#else
#include <Protocol/Hii.h>
#endif
#include <Setup.h>
#include <SetupStrDefs.h>
#include <SmbiosElogSetupScreen.h>
#include <GenericVar.h>  //[Add]LEM_D20140613_DL_CLEAREVENTLOG
#include <Library/HiiLib.h>
#include <Guid/MdeModuleHii.h>
#include <Library/AmiHiiUpdateLib.h>
#include <LEMSystemEventLog.h> 

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static EFI_GUID             gLEMSysELogVariableGuid = LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID;
static EFI_GUID             gSecurityFormsetGuid = SECURITY_FORM_SET_GUID;
static EFI_HII_HANDLE       gHiiHandle = NULL;
static EFI_GUID gEfiIfrTianoGuid = EFI_IFR_TIANO_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    LenovoSysEventLogCallback
    Description:  System Event Log Page Callback. 
        
    @param[in]EFI_EVENT Event
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID
LenovoSysEventLogCallback (
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    VOID                *StartOpCodeHandle;
    VOID                *EndOpCodeHandle;
    VOID                *YesNoOneOfOptionOpCodeHandle;
    EFI_IFR_GUID_LABEL  *StartLabel;
    EFI_IFR_GUID_LABEL  *EndLabel;
    EFI_STRING_ID       DateTime;
    EFI_STRING_ID       EventLog;
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarNameSize = 2, VariableSize, Result;
    UINTN               MaxVarNameSize;
    CHAR16              *VarName = NULL, *OldVarName = NULL ,*Str = NULL;
    UINT8               *VariableData;
    UINT32              VariableAttr;
    EFI_GUID            VarGuid;
    ELOG_STRING_STRUC   *ElogStr = NULL;
    UINT8               Index;

    StartOpCodeHandle = HiiAllocateOpCodeHandle ();
    EndOpCodeHandle = HiiAllocateOpCodeHandle ();
    YesNoOneOfOptionOpCodeHandle = HiiAllocateOpCodeHandle ();

    // Create Hii Extended Label OpCode as the start and end opcode
    StartLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            StartOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    StartLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;

    EndLabel = (EFI_IFR_GUID_LABEL *) HiiCreateGuidOpCode (
            EndOpCodeHandle, &gEfiIfrTianoGuid, NULL, sizeof (EFI_IFR_GUID_LABEL));
    EndLabel->ExtendOpCode = EFI_IFR_EXTEND_OP_LABEL;

    StartLabel->Number = LENOVO_SYSTEM_EVENT_LOG_DYNAMIC_ITEM_START;
    EndLabel->Number = LENOVO_SYSTEM_EVENT_LOG_DYNAMIC_ITEM_END;
    
    VarNameSize = MaxVarNameSize = 100;
  
    Status = pBS->AllocatePool (
            EfiBootServicesData,
            VarNameSize, &VarName
    );
    if(EFI_ERROR(Status)) return;
    
    // search system event log variable
    VarName[0] = 0;
    do{
        VarNameSize = MaxVarNameSize;
        Status = pRS->GetNextVariableName(&VarNameSize,
                        VarName, &VarGuid);

        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            // Keep the old variable name for next search
            OldVarName = VarName;
            
            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VarNameSize, &VarName);
            
            if(EFI_ERROR(Status)) return;
            
            MemCpy(VarName, OldVarName, VarNameSize);
            MaxVarNameSize = VarNameSize;
            
            continue;
        }
        else if(!EFI_ERROR(Status))
        {
            Result = guidcmp(&gLEMSysELogVariableGuid, &VarGuid);
            if (Result != 0)
            {
                continue;
            }

            VariableSize = 0;
            Status = pRS->GetVariable(VarName, &VarGuid,
                                      &VariableAttr, &VariableSize, NULL);

            if(Status != EFI_BUFFER_TOO_SMALL)
                continue;

            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VariableSize, &VariableData);

            if(EFI_ERROR(Status))
                continue;

            Status = pRS->GetVariable(VarName, &VarGuid, \
                            &VariableAttr, &VariableSize, \
                            VariableData);
            if(EFI_ERROR(Status))
            {
                pBS->FreePool(VariableData);
                continue;
            }
                       
            Status = pBS->AllocatePool (EfiBootServicesData, 0x50, &Str);
            if(EFI_ERROR(Status)) break;
            MemSet(Str, 0x50, 0);
            Swprintf(Str, L"%02d/%02d/%04d         %02d:%02d:%02d", ((ELOG_VARIABLE_STRUC*)VariableData)->Month, \
                                                                    ((ELOG_VARIABLE_STRUC*)VariableData)->Day, \
                                                                    ((ELOG_VARIABLE_STRUC*)VariableData)->Year, \
                                                                    ((ELOG_VARIABLE_STRUC*)VariableData)->Hour, \
                                                                    ((ELOG_VARIABLE_STRUC*)VariableData)->Minute, \
                                                                    ((ELOG_VARIABLE_STRUC*)VariableData)->Second);
            DateTime = HiiSetString(gHiiHandle, 0, Str, NULL);
            pBS->FreePool(Str);
            
            if(StrCmp(VarName, L"LemClearSysEventLog")){//Check is it normal system event log or "System Event Log Cleared" log
                ElogStr = EventLogString;
                for(Index = 0;Index < System_Event_Log_Count;Index++, ElogStr++){
                    if(ElogStr->ELogNum == ((ELOG_VARIABLE_STRUC*)VariableData)->ELogNum){
                        EventLog = HiiSetString(gHiiHandle, 0, ElogStr->ElogString, NULL);
                        break;
                    }
                }
                
                if(Index == System_Event_Log_Count) continue;
            }else{
                EventLog = HiiSetString(gHiiHandle, 0, L"System Event Log Cleared", NULL);//
            }
            
            HiiCreateTextOpCode(StartOpCodeHandle,
                    DateTime,
                    STRING_TOKEN(STR_EMPTY),
                    EventLog
            );  
            
            pBS->FreePool(VariableData);
        }
        else break;
    }while(Status != EFI_NOT_FOUND);

    //We are done!!
    HiiUpdateForm (
      gHiiHandle,
      &gSecurityFormsetGuid,
      VIEW_EVENT_LOG_FORM_ID,
      StartOpCodeHandle,
      EndOpCodeHandle
    );

    if (StartOpCodeHandle != NULL)
    {
        HiiFreeOpCodeHandle (StartOpCodeHandle);
        HiiFreeOpCodeHandle (EndOpCodeHandle);
        HiiFreeOpCodeHandle (YesNoOneOfOptionOpCodeHandle);
    }
    
    return;
}

/**
    Procedure:    LEMClearEventLogCallback
    Description:  Clear System Event Log Callback.
        
    @param[in]EFI_EVENT Event
    @param[in]VOID *Context
    
    @retval VOID
    
**/
VOID
EFIAPI
LEMClearEventLogCallback (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
    ELOG_VARIABLE_STRUC *ClrElogVar = NULL;
    UINTN               VarSize;
    SYS_EVT_LOG_STYLE   *ClearEventLogFlag = NULL;
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_TIME            ELogTimeStamp;
    UINT8               i,EvtLogCount = 0;
    CHAR16              *Str = NULL;
    UINT32              VarAttribute;
    
    Status = pBS->AllocatePool (EfiBootServicesData, sizeof(ELOG_VARIABLE_STRUC), &ClrElogVar);
    MemSet(ClrElogVar, sizeof(ELOG_VARIABLE_STRUC), 0);
    
    pRS->GetTime(&ELogTimeStamp,NULL);
    
    ClrElogVar->Month = ELogTimeStamp.Month;
    ClrElogVar->Day = ELogTimeStamp.Day;
    ClrElogVar->Year = ELogTimeStamp.Year;
    ClrElogVar->Hour = ELogTimeStamp.Hour;
    ClrElogVar->Minute = ELogTimeStamp.Minute;
    ClrElogVar->Second = ELogTimeStamp.Second;
    
    InitString(gHiiHandle, STRING_TOKEN(STR_CLEAR_ELOG_DATE_TIME), L"%02d/%02d/%04d         %02d:%02d:%02d",
                    ClrElogVar->Month,ClrElogVar->Day,ClrElogVar->Year,
                    ClrElogVar->Hour,ClrElogVar->Minute,ClrElogVar->Second);
    
    VarSize = sizeof(SYS_EVT_LOG_STYLE);
    //Set System Event Log Page Style
    pBS->AllocatePool(EfiBootServicesData, VarSize, &ClearEventLogFlag);
    
    Status = HiiLibGetBrowserData(
                &VarSize, 
                ClearEventLogFlag,
                &gLenovoGlobalVariableGuid, 
                L"LemSysEventLogStyle"
                );
    
    if (!EFI_ERROR(Status)) {
        
        ClearEventLogFlag->ELOG_HIDE_FLAG = 0;//clear style
    
        Status = HiiLibSetBrowserData( 
                    VarSize,
                    ClearEventLogFlag,
                    &gLenovoGlobalVariableGuid,
                    L"LemSysEventLogStyle");
    }

    //clear all system event log variable
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(  L"SysEventLogCount",\
                                &gLenovoGlobalSmiFlashSaveVarGuid,\
                                &VarAttribute, \
                                &VarSize, \
                                &EvtLogCount);
    if(EFI_ERROR(Status)) return;
    
    for( i = 0; i < EvtLogCount; i++ ){
        Status = pBS->AllocatePool(EfiBootServicesData, 5*sizeof(CHAR16), &Str);
        if(EFI_ERROR(Status)) break;
        pBS->SetMem(Str, 5*sizeof(CHAR16), 0);
        Swprintf(Str,L"SEL%02x",i);
        
        Status = pRS->SetVariable(
                            Str,
                            &gLEMSysELogVariableGuid,
                            0,
                            0,
                            NULL
                         );
        if(Str) pBS->FreePool(Str);        
    }
    
    //reset EvtLogCount = 0
    EvtLogCount = 0;
    Status = pRS->SetVariable (
                        L"SysEventLogCount",
                        &gLenovoGlobalSmiFlashSaveVarGuid,
                        VarAttribute,
                        VarSize,
                        &EvtLogCount);
    
    //set "System Event Log Cleared" log
    Status = pRS->SetVariable(
                     L"LemClearSysEventLog",
                     &gLEMSysELogVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(ELOG_VARIABLE_STRUC),
                     ClrElogVar
                     ); 

    return;
}

/**
    Procedure:    InitLenovoErrorLogStrings
    Description:  This function will initialize the related resource for Event Log function.
        
    @param[in]EFI_HII_HANDLE HiiHandle,
    @param[in]UINT16 Class
    
    @retval VOID
    
**/
VOID InitLenovoErrorLogStrings(EFI_HII_HANDLE HiiHandle, UINT16 Class)
{
    EFI_STATUS	Status = EFI_SUCCESS;
    VOID *SetupRegistration;
    VOID *ClearRegistration;
    EFI_EVENT SetupEnterEvent;
    EFI_EVENT ClearEvent;
    void *Interface = NULL;
    EFI_GUID SetupEnterGuid = AMITSE_SETUP_ENTER_GUID;
    EFI_GUID gEfiLemClearEventProtocolGuid = LEM_CLEAR_EVENT_LOG_PROTOCOL_GUID;
    UINTN VarSize = sizeof(SYS_EVT_LOG_STYLE);
    SYS_EVT_LOG_STYLE *ClearEventLogFlag = NULL;

    gHiiHandle = HiiHandle;
    
    if ( Class != SECURITY_FORM_SET_CLASS ) return;
    
    //Set System Event Log Page Style
    Status = pBS->AllocatePool (EfiBootServicesData, VarSize, &ClearEventLogFlag);
    MemSet(ClearEventLogFlag, VarSize, 0);

    ClearEventLogFlag->ELOG_HIDE_FLAG = 1;//normal Style
    
    Status = pRS->SetVariable(
                     L"LemSysEventLogStyle",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_BOOTSERVICE_ACCESS,
                     VarSize,
                     ClearEventLogFlag
                     ); 
      
    Status = pBS->LocateProtocol (&SetupEnterGuid, NULL, &Interface);
    if (!EFI_ERROR(Status)) {
        LenovoSysEventLogCallback(NULL, NULL);//Iniinitialize System Event Log Page in Setup
    }else{
        // Register callback on Setup Enter event to initialize System Event Log Page in Setup
        RegisterProtocolCallback(
            &SetupEnterGuid, LenovoSysEventLogCallback,
            NULL, &SetupEnterEvent, &SetupRegistration
        );
    }
    
    //Register callback function for clear system event log
    RegisterProtocolCallback (
        &gEfiLemClearEventProtocolGuid,LEMClearEventLogCallback,
        NULL,&ClearEvent,&ClearRegistration
    );
	
    return  ;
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
