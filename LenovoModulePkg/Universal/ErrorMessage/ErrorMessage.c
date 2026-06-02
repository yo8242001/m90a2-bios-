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

//******************************************************************************
// $Header:\LenovoPkg\Universal\ErrorMessage\ErrorMessage.c   2013/11/05 15:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\ErrorMessage.c $
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ErrorMessage.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <token.h>
#include <efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000
CHAR8 LanguageE[] = "en-US";
#include <Protocol/HiiString.h>
#include <Protocol/HiiDatabase.h>
#else
#include <Protocol/Hii.h>
#endif
//LEM_D20110627_UEFI2.1 <<
#include <LmTSECallback.h>
#include <Setup.h> 
#include <Protocol\AssetIDProtocol.h>
#include <Guid\LEMPostErrorDetectGuid.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>
#include <Protocol\LEMErrorMessage.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "Build\ErrorMessage.h"
#include <HOB.h>
#include "AmiHobs.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID guidHII;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_HANDLE  mErrorMessageProtocolHandle = NULL;
SYSTEM_ERROR_MESSAGE    *ErrorMessageHeaderPoint = NULL;
EFI_ERROR_MESSAGE_PROTOCOL  *mErrorMessageProtocol;
#if EFI_SPECIFICATION_VERSION>0x20000
EFI_HII_STRING_PROTOCOL *pHiiString=NULL;
EFI_HII_DATABASE_PROTOCOL *pHiiDatabase=NULL;
#else
EFI_HII_PROTOCOL *pHii = NULL;
#endif
EFI_HII_HANDLE HiiHandle=0;
EFI_HANDLE ThisImageHandle = NULL;
UINTN   mTotalErrorCount = 0;//Total error count.
UINT8   mQuickBoot = 1;

typedef VOID (LEM_ERROR_MESSAGE_FUNCTION)(UINT16 ErrorNumber);
typedef struct{
    UINT16  ErrorNumber;
    LEM_ERROR_MESSAGE_FUNCTION  *Callback;
} LEM_PROGRAM_ERROR_MESSAGE_CALLBACK;

#define LEM_ERROR_MESSAGE_FUNCTION_CALLBACK( ErrorNumber, Callback ) Callback
extern LEM_ERROR_MESSAGE_FUNCTION PROGRAM_ERROR_MESSAGE_FUNCTIONS_CALLBACK EndOfList;
#undef LEM_ERROR_MESSAGE_FUNCTION_CALLBACK

#define LEM_ERROR_MESSAGE_FUNCTION_CALLBACK( ErrorNumber, Callback ) { ErrorNumber, Callback }
LEM_PROGRAM_ERROR_MESSAGE_CALLBACK LemProgramErrorMessageCallback[] =
    { PROGRAM_ERROR_MESSAGE_FUNCTIONS_CALLBACK { (UINT16)(-1), NULL } };

ERROR_STRING_TABLE mErrorStringTable[] =  {
        //ErrorNumber,  //ErrorString,                          //ErrorLevel,  //DisplayMessage //InfiniteLoop //ErrorOccured //ErrorPresence //BeepAndDelay //
     {   0x00CE,         STRING_TOKEN(STR_ERROR_MESSAGE_00CE),   0,              TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0210,         STRING_TOKEN(STR_ERROR_MESSAGE_0210),   MinorLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0135,         STRING_TOKEN(STR_ERROR_MESSAGE_0135),   SeriousLevel,   TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0211,         STRING_TOKEN(STR_ERROR_MESSAGE_0211),   MinorLevel,     FALSE,          FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0164,         STRING_TOKEN(STR_ERROR_MESSAGE_0164),   SeriousLevel,   TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0662,         STRING_TOKEN(STR_ERROR_MESSAGE_0662),   MinorLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x1762,         STRING_TOKEN(STR_ERROR_MESSAGE_1762),   MinorLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x1820,         STRING_TOKEN(STR_ERROR_MESSAGE_1820),   SeriousLevel,   FALSE,          TRUE,         FALSE,          TRUE,           FALSE         }
    ,{   0x1962,         STRING_TOKEN(STR_ERROR_MESSAGE_1962),   SeriousLevel,   FALSE,          FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0162,         STRING_TOKEN(STR_ERROR_MESSAGE_0162),   SeriousLevel,   TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0167,         STRING_TOKEN(STR_ERROR_MESSAGE_0167),   MinorLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0175,         STRING_TOKEN(STR_ERROR_MESSAGE_0175),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0176,         STRING_TOKEN(STR_ERROR_MESSAGE_0176),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0177,         STRING_TOKEN(STR_ERROR_MESSAGE_0177),   SeriousLevel,   TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0189,         STRING_TOKEN(STR_ERROR_MESSAGE_0189),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0197,         STRING_TOKEN(STR_ERROR_MESSAGE_0197),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0198,         STRING_TOKEN(STR_ERROR_MESSAGE_0198),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0190,         STRING_TOKEN(STR_ERROR_MESSAGE_0190),   FatalLevel,     TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0199,         STRING_TOKEN(STR_ERROR_MESSAGE_0199),   SeriousLevel,   TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0301,         STRING_TOKEN(STR_ERROR_MESSAGE_0301),   0,              TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x0302,         STRING_TOKEN(STR_ERROR_MESSAGE_0302),   0,              TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
    ,{   0x1802,         STRING_TOKEN(STR_ERROR_MESSAGE_1802),   FatalLevel,     TRUE,           FALSE,        FALSE,          FALSE,          FALSE         }
    ,{   0x8997,         STRING_TOKEN(STR_ERROR_MESSAGE_8997),   MinorLevel,     TRUE,           FALSE,        FALSE,          FALSE,          FALSE         }
    ,{   0x8998,         STRING_TOKEN(STR_ERROR_MESSAGE_8998),   MinorLevel,     TRUE,           FALSE,        FALSE,          FALSE,          TRUE          }
    ,{   0x8999,         STRING_TOKEN(STR_ERROR_MESSAGE_8999),   MinorLevel,     TRUE,           FALSE,        FALSE,          FALSE,          TRUE          }
    ,{   0x00AA,         STRING_TOKEN(STR_ERROR_MESSAGE_00AA),   0,              TRUE,           FALSE,        FALSE,          FALSE,          FALSE         }
//EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. >>+
	,{   0x1803,         STRING_TOKEN(STR_ERROR_MESSAGE_1803),   0,              TRUE,           FALSE,        FALSE,          TRUE,           FALSE         }
//EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. <<+
};

UINTN   ErrorStringTableSize = sizeof(mErrorStringTable)/sizeof(ERROR_STRING_TABLE);


LENOVO_ERROR_STRING_TABLE_PROTOCOL gLenovoErrorStringTableProtocol = {
        GetSetMatchedErrorLevelFromTable,
        GetSetMatchedErrorPresenceFromTable
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    ErrorBeepStatus
    Description:  Error beep status
        
    @param UINT8 n
    
    @retval VOID
    
**/
VOID 
ErrorBeepStatus(UINT8 n)
{
    if (n)
    {
        UINT8 i;
        for(i=0;i<n;i++){
            //short
            //LemBeep(NULL,4,2,400000);
            LemBeep(NULL,1,2,300000);
            LemDelay(NULL,100000);
        }
    }
}

/**
    Procedure:    FindMatchedErrorFromTable
    Description:  find matched error from table
        
    @param[in]UINT16 ErrorNumber
    
    @retval VOID
    
**/
UINTN
FindMatchedErrorFromTable(
    IN UINT16 ErrorNumber
)
{
    UINTN i;

    for (i=0; i<ErrorStringTableSize; i++) {
        //Found the match one!
        if (ErrorNumber == mErrorStringTable[i].ErrorNumber) 
            return i;
    }

    return 0xff;
}

/**
    Procedure:    GetSetMatchedErrorLevelFromTable
    Description:  Get Or Set matched Error Level from table
        
    @param[in]UINT16 ErrorNumber
    @param[in]BOOLEAN GetOrSet,
    @param[in][out]POST_ERROR_LEVEL *ErrorLevel
    
    @retval VOID
    
**/
VOID
GetSetMatchedErrorLevelFromTable(
    IN UINT16 ErrorNumber,
    IN BOOLEAN GetOrSet,
    IN OUT POST_ERROR_LEVEL *ErrorLevel
)
{
    UINTN i;

    for (i=0; i<ErrorStringTableSize; i++) {
        //Found the match one!
        if (ErrorNumber == mErrorStringTable[i].ErrorNumber){
            if(GetOrSet == TRUE)    //Get
                *ErrorLevel = mErrorStringTable[i].ErrorLevel;
            else    //Set
                mErrorStringTable[i].ErrorLevel = *ErrorLevel;
            
            return;
        }
    }
    
    *ErrorLevel = PostErrorMaxLevel;
    return;
}

/**
    Procedure:    GetSetMatchedErrorPresenceFromTable
    Description:  Check if Error Presence in Error Sting Table
        
    @param[in]UINT16 ErrorNumber
    @param[in]BOOLEAN GetOrSet       ;TRUE for Get  ;FALSE for Set
    @param[in][out]BOOLEAN *TrueOrFalse
    
    @retval VOID
    
**/
VOID
GetSetMatchedErrorPresenceFromTable(
    IN UINT16 ErrorNumber,
    IN BOOLEAN GetOrSet,
    IN OUT BOOLEAN *TrueOrFalse
)
{
    UINTN i;

    for (i=0; i<ErrorStringTableSize; i++) {
        //Found the match one!
        if (ErrorNumber == mErrorStringTable[i].ErrorNumber){
            if(GetOrSet == TRUE)    //Get
                *TrueOrFalse = mErrorStringTable[i].ErrorPresence;
            else
                mErrorStringTable[i].ErrorPresence = *TrueOrFalse;
            
            return;
        }
    }
    
    *TrueOrFalse = FALSE;   //FALSE for Default
    return;
}

/**
    Procedure:    GetHiiString
    Description:  Get error string
        
    @param[in]EFI_HII_HANDLE HiiHandle
    @param[in]STRING_REF     Token   
    
    @retval UINTN          *pDataSize
    @retval EFI_STRING     *ppData  
    
**/
EFI_STATUS GetHiiString(
    IN EFI_HII_HANDLE HiiHandle,
    IN STRING_REF Token, 
    IN OUT UINTN *pDataSize, OUT EFI_STRING *ppData
)
{
	EFI_STATUS Status;
	if (!*ppData) *pDataSize=0;
//LEM_D20110627_UEFI2.1 <<
#if EFI_SPECIFICATION_VERSION>0x20000
    Status = pHiiString->GetString (
                pHiiString,
                (CHAR8*) &LanguageE,
            	HiiHandle,
                Token,
                *ppData,
                pDataSize,
                NULL);
#else
    Status = pHii->GetString(
    	pHii, HiiHandle, Token, TRUE, L"   ", 
    	pDataSize,
        *ppData
    );
#endif
//LEM_D20110627_UEFI2.1 <<
    
	if (!EFI_ERROR(Status)) return Status;
	if (Status==EFI_BUFFER_TOO_SMALL)
    {
    	if (*ppData) pBS->FreePool(*ppData);
    	if (!(*ppData=Malloc(*pDataSize))) return EFI_OUT_OF_RESOURCES;
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000
    Status = pHiiString->GetString (
                pHiiString,
                (CHAR8*) &LanguageE,
                HiiHandle,
                Token,
                *ppData,
                pDataSize,
                NULL);
#else
   Status = pHii->GetString(
            pHii, HiiHandle, Token, TRUE, L"   ", 
            pDataSize, *ppData
        );
#endif
//LEM_D20110627_UEFI2.1 <<
        
    }
	return Status;
}

/**
    Procedure:    AddErrorMessageToList
    Description:  Add error message to list
        
    @param UINT16 ErrorNumber,
    @param POST_ERROR_LEVEL ErrorLevel,
    @param CHAR16  *ErrorString
    
    @retval VOID
    
**/
VOID AddErrorMessageToList(
    UINT16 ErrorNumber,
    POST_ERROR_LEVEL ErrorLevel,
    CHAR16  *ErrorString
)
{
    UINTN                   ErrorNo;
    EFI_STATUS              Status;
    EFI_STRING              pStringBuffer = NULL;
    UINTN                   StringSize = 0;
    SYSTEM_ERROR_MESSAGE    *ErrorMessagePoint, *Temp1, *Temp2;
    static                  FirstError = TRUE;
    
    //find error number.
    ErrorNo = FindMatchedErrorFromTable(ErrorNumber);
    if (ErrorNo == 0xff) return ;

//-    if(FirstError && !mQuickBoot) {
    if(FirstError) {
        //Skip 0x00AA ;Lenovo DO NOT consider 0x00AA to a Error Message but just a Alert!
        if(ErrorNumber == 0x00AA){
        }else{
            ErrorBeepStatus(2); //beep twice to indicate an error has occured.
            FirstError = FALSE;
        }
    }

    //Get error message string!
    Status = GetHiiString(HiiHandle, mErrorStringTable[ErrorNo].ErrorStringToken, &StringSize, &pStringBuffer);
    if (EFI_ERROR(Status)) return ;

    ErrorMessagePoint = ErrorMessageHeaderPoint;
    while(1) {
        Temp1 = ErrorMessagePoint->NextError;
        if (Temp1->ErrorNumber == 0xffff)  break;
        ErrorMessagePoint = Temp1;
    }

    //Allocat new Error message.
    Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(SYSTEM_ERROR_MESSAGE),
            &Temp2);
    if (EFI_ERROR(Status)) return ;

    //if Error already occured, check the ErrorLevel!!!
    if(mErrorStringTable[ErrorNo].ErrorOccured && \
        mErrorStringTable[ErrorNo].ErrorLevel <= ErrorLevel &&
        (ErrorNumber != 0x0135)//Multiple 0x0135 Fan error
        ) {
        pBS->FreePool(Temp2);
        return;
    }

    //Update table ErrorLevel!!!
    if(mErrorStringTable[ErrorNo].ErrorLevel > ErrorLevel) {
        mErrorStringTable[ErrorNo].ErrorLevel = ErrorLevel;
    }

    //Set table Occured flag!
    mErrorStringTable[ErrorNo].ErrorOccured = TRUE;

    //Create a new Error!
    Temp2->ErrorNumber = mErrorStringTable[ErrorNo].ErrorNumber;
    if(ErrorString)
        Temp2->ErrorString = (CHAR16*)ErrorString;
    else
        Temp2->ErrorString = (CHAR16*)pStringBuffer;
    Temp2->ErrorLevel = mErrorStringTable[ErrorNo].ErrorLevel;
    Temp2->DisplayMessage = mErrorStringTable[ErrorNo].DisplayMessage;
    Temp2->InfiniteLoop = mErrorStringTable[ErrorNo].InfiniteLoop; //J_20091015_015 ++
    Temp2->BeepAndDelay = mErrorStringTable[ErrorNo].BeepAndDelay;
    Temp2->NextError = Temp1;

    ErrorMessagePoint->NextError = Temp2;

    mTotalErrorCount++;//increase total error count.

    return ;
}

//**********************************************************************************************
// error detection ...
//**********************************************************************************************
/**
    Procedure:    PostErrorMessageFunction
    Description:  Post error detection
        
    @param VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS PostErrorMessageFunction()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SYSTEM_ERROR_MESSAGE    *ErrorMessageEndPoint;
    UINT16      ErrorNumber;
    BOOLEAN     ErrorPresence = FALSE;
    
    LEM_PROGRAM_ERROR_MESSAGE_CALLBACK *List = LemProgramErrorMessageCallback;
    
    Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(SYSTEM_ERROR_MESSAGE),
        &ErrorMessageEndPoint);
    
    ErrorMessageEndPoint->ErrorNumber = 0xffff;
    ErrorMessageEndPoint->ErrorString = NULL;
    ErrorMessageEndPoint->ErrorLevel = PostErrorMaxLevel;
    ErrorMessageEndPoint->InfiniteLoop = FALSE;
    ErrorMessageEndPoint->BeepAndDelay = FALSE;
    ErrorMessageEndPoint->NextError = NULL;
    ErrorMessageEndPoint->DisplayMessage = TRUE;
    
    Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(SYSTEM_ERROR_MESSAGE),
        &ErrorMessageHeaderPoint);

    ErrorMessageHeaderPoint->ErrorNumber = 0x0000;
    ErrorMessageHeaderPoint->ErrorString = NULL;
    ErrorMessageHeaderPoint->ErrorLevel = PostErrorMaxLevel;
    ErrorMessageHeaderPoint->InfiniteLoop = FALSE;
    ErrorMessageHeaderPoint->BeepAndDelay = FALSE;
    ErrorMessageHeaderPoint->NextError = ErrorMessageEndPoint;
    ErrorMessageEndPoint->DisplayMessage = TRUE;
    
    while(List->Callback){
        ErrorNumber = List->ErrorNumber;
        GetSetMatchedErrorPresenceFromTable(ErrorNumber, TRUE, &ErrorPresence); //Get
        
        if(ErrorPresence) List->Callback(ErrorNumber);
        List++;
    }
    
#if (ErrorLogSubFunction_SUPPORT)
    LEM_DEBUG (( DEBUG_VERBOSE, "check AddOtherErrorLogs \n"));
    AddOtherErrorLogs((UINT16)(-1));
#endif
    
	return EFI_SUCCESS;
}

/**
    Procedure:    PostErrorDetectCallback
    Description:  Call back of post error detection  
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID PostErrorDetectCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{

//We can add some errors need to be detected more later than here ...
#if (AssetId_Error_Detect)
    CheckAssetIdStatusError(0x0189);
#endif
    CheckInvalidSecurityBlockError(0x0175);
    CheckInvalidMailBoxError(0x0190);
    
#if defined FINGER_PRINT_SUPPORT && FINGER_PRINT_SUPPORT == 1
    CheckFingerPrintError(0x1820); 
#endif

//stuck key error
#if STUCK_KEY_Error_Detect
    CheckPostStuckKeyError(0x0210);    
#endif

    if(!mTotalErrorCount && !mQuickBoot)
        ErrorBeepStatus(1); //if no error,beep one to indicate no error occure.

    return;
}

/**
    Procedure:    ErrorMessageMain
    Description:  
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS ErrorMessageMain(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status;
    //stuck key error
    EFI_EVENT   PostErrorDetectEvent;
    VOID        *pPostErrorDetectRegistration;
    UINTN       Size;
    EFI_GUID    SetupGuid = SETUP_GUID;
    SETUP_DATA  SetupData;   
    EFI_GUID    gEfiErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_HANDLE  mErrorStringTableHandle = NULL;
    EFI_GUID    gEfiErrorStringTableProtocolGuid = EFI_ERROR_STRING_TABLE_PROTOCOL_GUID;
    EFI_BOOT_MODE BootMode; 
    LEM_POST_FLAG_PROTOCOL *PostFlagProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "ErrorMessageEntry START !!!\n"));
    
    BootMode = GetBootMode();
    
    if((BootMode == BOOT_ON_FLASH_UPDATE)||(BootMode == BOOT_IN_RECOVERY_MODE))
        return EFI_UNSUPPORTED;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    Size = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
          &SetupGuid,
          NULL,
          &Size,
          &SetupData
          );
#if (Lenovo_Setup_SUPPORT)
    if(EFI_ERROR(Status) || SetupData.QuickBoot == 0 )
        mQuickBoot = 0;
#else
        mQuickBoot = 0;
#endif
//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION>0x20000
  Status = pBS->LocateProtocol( &gEfiHiiStringProtocolGuid, 
                                NULL, 
                                &pHiiString);
  Status = pBS->LocateProtocol( &gEfiHiiDatabaseProtocolGuid, 
                                NULL, 
                                &pHiiDatabase);
#else
	Status = pBS->LocateProtocol(&guidHII, NULL, &pHii);
#endif
//LEM_D20110627_UEFI2.1 <<


    ThisImageHandle = ImageHandle;
    LoadStrings(ThisImageHandle,&HiiHandle);
    
    //OEM can RegisterProtocolNotify this ProtocolInterface
    //to modify mErrorStringTable[]
    Status = pBS->InstallProtocolInterface (
            &mErrorStringTableHandle,
            &gEfiErrorStringTableProtocolGuid,
            EFI_NATIVE_INTERFACE,
            &gLenovoErrorStringTableProtocol);
    
    Status = PostErrorMessageFunction();
    
//FrontUSB halt 20130108 + S
    Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(EFI_ERROR_MESSAGE_PROTOCOL),
        &mErrorMessageProtocol);
    if(EFI_ERROR(Status)) return Status;
// FrontUSB halt 20130108 + E
    mErrorMessageProtocol->ErrorMessageHeader = ErrorMessageHeaderPoint;
    
    Status = pBS->InstallProtocolInterface (
            &mErrorMessageProtocolHandle,
            &gEfiErrorMessageProtocolGuid,
            EFI_NATIVE_INTERFACE,
            mErrorMessageProtocol);

    Status = pBS->CreateEvent(
        EVT_NOTIFY_SIGNAL,TPL_CALLBACK, //Need run checkforkey event!!! 
        PostErrorDetectCallback, NULL, &PostErrorDetectEvent
    );
	if (!EFI_ERROR(Status)){
        pBS->RegisterProtocolNotify(&gLEMPostErrorDetectGuid, PostErrorDetectEvent, &pPostErrorDetectRegistration);
    }

	LEM_DEBUG (( DEBUG_VERBOSE, "ErrorMessageEntry END !!!\n"));

    return Status;
}

/**
    Procedure:    ErrorMessageEntry
    Description:  Entry point .
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS ErrorMessageEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = ErrorMessageMain(ImageHandle, SystemTable);
    
    return Status;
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
