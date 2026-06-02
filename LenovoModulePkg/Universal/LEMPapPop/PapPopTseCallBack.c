//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**   Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************

/** @file
  Dispose the password when prompt password edit box.

  @version 1
**/

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMTseEsa.h>
#include "minisetup.h"
#include <minisetupext.h>
#include <PopupPassword.h>
#include <AMIVfr.h>
#include <Guid\LEMPostErrorDetectGuid.h>
#include <Library\LEMPOSTErrorLib.h>
#include <GenericVar.h>
#include <LEMCommonDef.h>

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
/**
  Only allow try limited password set, the variable array is used to record the tried count.
  The array record supervisor, power-on, system management password tried count separately.
 */
GLOBAL_REMOVE_IF_UNREFERENCED   UINT8   InputPswRetryCount[3] = {0} ;

/**
  The count for different password should be separated, the variable represent the 
  password type. The variable will be set as often as run the password form callback.<br>
  0 represent supervisor password.<br>
  1 represent power-on password.<br>
  2 represent system management password.
**/
GLOBAL_REMOVE_IF_UNREFERENCED   UINT8   PswRecordIndex ;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
BOOLEAN TSEPwdSavetoNvram(VOID);    //EIP279163+

#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
UINT8 CheckTseEsaSwitchValue();
#endif //#if defined TseEsaSwitchSetup_SUPPORT && (TseEsaSwitchSetup_SUPPORT == 1)

/**
  Save the password to the non volatile RAM.

  @param[in] popuppassword Point to the password object space.
  @param[in] Curpassword   Point to the buffer stored the current password.

  @return  EFI_STATUS Use the TSE function to return. @todo Need list the status.

**/
EFI_STATUS
StoreSystemPasswd (
    IN  POPUP_PASSWORD_DATA *popuppassword ,
    IN  CHAR16              *Curpassword
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    VOID        *ifrData ;
    UINT32      offset = 0 ;
    UINT32      size = 0 ;
    BOOLEAN     ClearPasswd = FALSE ;
    CHAR16      *saveData = (CHAR16*)NULL ;
    AMITSESETUP *TempSaveData = (AMITSESETUP *)NULL ;
    UINTN       DataSize=0 ;
    
    size        = UefiGetWidth(popuppassword->ControlData.ControlPtr) ;
    ifrData     = popuppassword->ControlData.ControlPtr ;
    offset      = UefiGetQuestionOffset(ifrData) ;
    saveData    = Curpassword ;
    
    if( (NULL == saveData) || (Wcslen(saveData)==0))
    {
        ClearPasswd = TRUE;
        saveData =  (CHAR16*)EfiLibAllocateZeroPool (size +  sizeof (CHAR16));
        if(saveData == NULL)
            return EFI_OUT_OF_RESOURCES;
    }
    else    if( IsPasswordEncodeEnabled(&popuppassword->ControlData) )
    {
        saveData = PasswordUpdate( Curpassword, size);
    }
    
    if((TSEPwdSavetoNvram())&&( VARIABLE_ID_AMITSESETUP == popuppassword->ControlData.ControlVariable ))
    {
        DEBUG((-1, "Set TSEPwdSavetoNvram \n"));


        TempSaveData = (AMITSESETUP *) EfiLibAllocateZeroPool(sizeof(AMITSESETUP));
        DataSize = (UINTN)sizeof(AMITSESETUP);

        TempSaveData =(AMITSESETUP *)VarGetNvram(VARIABLE_ID_AMITSESETUP, &DataSize);
        MemCopy( ((UINT8*)(TempSaveData))+(offset), saveData, size );
        VarSetNvram( VARIABLE_ID_AMITSESETUP, TempSaveData, sizeof(AMITSESETUP));
        MemFreePointer( (VOID **)&TempSaveData );   

    } else {
        DEBUG((-1, "VarSetValue \n"));
    // Get a backup of the current password before checking if the new password given by the user can be set.

    // Now, set the password given by the user to the cache
        Status =  VarSetValue(popuppassword->ControlData.ControlVariable, offset, size, saveData );   // saving password in cache
    }
    
    if((EFI_SUCCESS == Status) &&  TRUE ==  ClearPasswd)
    {
        DEBUG((-1, "FAILED \n"));
        MemFreePointer( (VOID **)&saveData );   
        Status = EFI_NO_MAPPING;
    }
    return Status;
}

/**
  Save the password to the non volatile RAM.

  @param[in] popuppassword Point to the password object space.
  @param[in] Text          Point to the buffer stored the current password.

  @return  EFI_STATUS Use the TSE function to return. @todo Need list the status.

**/
VOID
LemGenericSavePswToVar (
    IN  POPUP_PASSWORD_DATA    *popuppassword ,
    IN  CHAR16                 *Text )
{
    EFI_STATUS  Status ;
    EFI_GUID    gAmiTsePapPopUpdateGuid = LENOVO_TSE_PAPPOP_UPDATE_GUID ;
    #if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    UINTN       VariableSize;
    UINT8       BIOSPWDChangedFlag;
    UINT8       BIOSSetupDataChangedFlag;
    #endif //ErrorLogSubFunction_SUPPORT

    Status = StoreSystemPasswd(popuppassword,Text);    //EIP279163+

#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    VariableSize = sizeof(BIOSPWDChangedFlag);
    BIOSPWDChangedFlag = 0x01; 
    Status = gRT->SetVariable (
                            LEMPassWordChangedVarName ,
                            &gLenovoGlobalVariableGuid ,
                            EFI_VARIABLE_NON_VOLATILE |
                            EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                            VariableSize, 
                            &BIOSPWDChangedFlag
                            ) ;

    BIOSSetupDataChangedFlag = 0x01 ;
    Status = gRT->SetVariable (
                            LEMSetUpdataChangedVarName,
                            &gLenovoGlobalVariableGuid ,
                            EFI_VARIABLE_NON_VOLATILE |
                            EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                            sizeof(UINT8) ,
                            &BIOSSetupDataChangedFlag
                            ) ;
#endif //ErrorLogSubFunction_SUPPORT

    EfiLibNamedEventSignal(&gAmiTsePapPopUpdateGuid);  //signal PAP/POP update callback event
    LEM_DEBUG (( DEBUG_VERBOSE , "  Lenovo Generic Update PAP/SMP/POP Password To Var \n" )) ;
    EfiLibNamedEventSignal(&gLenovoPasswordUpdateGuid);

    return ;
}

/**
  Confirm old password, it will only run when password is present and need check.

  @param[in] pControlData    Point to the buffer that store control information.
  @param[in] PasswordData    Point to the buffer that store the password object.

  @return LEM_PASSWORD_CHECK_STATUS return the status if password is valid.
**/
LEM_PASSWORD_CHECK_STATUS
ConfirmOldPsw (
    IN  VOID                    *pControlData ,
    IN  POPUP_PASSWORD_DATA     *PasswordData
)
{
    EFI_STATUS  Status ;
    CHAR16      *Text1 = NULL ,
                *Text2 = NULL ;

    //Get old password..
    Status = LemPswSetupPopupEdit(pControlData,SINGLE_POPUP_EDIT,0,&Text1,&Text2);
    if(Status == EFI_UNSUPPORTED) return LemPasswordInvalid;    //"ESC" Key
    if((Text1 == NULL) || (Wcslen(Text1) == 0)) return LemPasswordCheckNotMatch;
    if(EFI_ERROR(Status))   return  LemPasswordCheckNotMatch;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "the input password is %S\n", Text1 )) ;
    if(!PopupPasswordAuthenticate( PasswordData, Text1 ))   return  LemPasswordCheckNotMatch;
    
    return  LemPasswordCheckMatch ;
}

/**
  Confirm old password, and get the password for changing or deleting password from customer.
  It will only run when the password is present and need check. 
  And get the input for changing or deleting password from customer.

  @param[in] pControlData    Point to the buffer that store control information.
  @param[in] PasswordData    Point to the buffer that store the password object.
  @param[in] MessageBoxType  Specify the message box type, it used to show interface
                             to the user.

  @return LEM_PASSWORD_CHECK_STATUS return the status if password is valid.
**/
LEM_PASSWORD_CHECK_STATUS
ConfirmOldPswEx ( 
        IN  VOID                    *pControlData ,
        IN  POPUP_PASSWORD_DATA     *PasswordData ,
        IN  UINT8                   MessageBoxType ,
        IN OUT CHAR16 **Text1,
        IN OUT CHAR16 **Text2
)
{
    EFI_STATUS  Status ;
    CHAR16      *OldPwdText = NULL;

    LEM_DEBUG (( DEBUG_VERBOSE , "ConfirmOldPswEx Entry\n")) ;

    //Get old password..
    Status = LemPswSetupPopupEditEx(pControlData,MessageBoxType,&OldPwdText, Text1, Text2);
    if(Status == EFI_UNSUPPORTED) return LemPasswordInvalid;    //"ESC" Key
    if((OldPwdText == NULL) || (Wcslen(OldPwdText) == 0)) return LemPasswordCheckNotMatch;
    if(EFI_ERROR(Status))   return  LemPasswordCheckNotMatch;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "the input Old password is %S\n", OldPwdText )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "the input New password is %S\n", *Text1 )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "the input Confirm password is %S\n", *Text2 )) ;
    if(!PopupPasswordAuthenticate( PasswordData, OldPwdText ))   return  LemPasswordCheckNotMatch;

    LEM_DEBUG (( DEBUG_VERBOSE , "ConfirmOldPswEx Exit\n")) ;

    return  LemPasswordCheckMatch ;
}

/**
  Check the input password and create or change or delete password.
  It prompt password edit box, get the input from customer, authenticate
  it and do corresponding action.

  @param[in] ControlData     Point to the buffer that store control information.
  @param[in] MessageBoxType  Specify the message box type, it used to show interface
                             to the user.
  @param[in] Key             Used to identify password type, include supervisor
                             password, power-on password, system management password.
  @param[in] Flags           Used to classify form callback flag, i don't know the
                             specific meaning, need study.
                             @todo Need study the meaning about callback flag.

  @return   EFI_STATUS       Follow TSE function. @todo Need list the status.

**/
EFI_STATUS
DisposeInputPassword (
    IN  VOID    *ControlData ,
    IN  UINT8   MessageBoxType ,
    IN  UINT16  Key ,
    IN  UINT8   Flags
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    EFI_STATUS                  Status2 = EFI_SUCCESS ;
    UINTN                       Offset ;
    UINT8                       RetValue ;
    POPUP_PASSWORD_DATA         *popuppassword ;
    CHAR16                      *Text1 = NULL ,
                                *Text2 = NULL ,
                                *EncodeText1 = NULL ,
                                *EncodeText2 = NULL ;
    LEM_PASSWORD_CHECK_STATUS   PapPopChkSts = LemPasswordInvalid ;
    SYSTEM_ACCESS               *SystemAccessValue = NULL ;
    UINTN                       Variablesize  = 0 ;
    EFI_GUID                    gSystemAccessGuid  = SYSTEM_ACCESS_GUID ;

    Offset = (UINTN)&((POPUP_PASSWORD_DATA*)0)->ControlData ;
    popuppassword = (POPUP_PASSWORD_DATA*)((UINTN)ControlData-Offset) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "DisposeInputPassword Entry \n "  )) ;
    
    //1, Check is password is installed?
    //if yes, confirm old password firstly, then set new password.
    if( PopupPasswordCheckInstalled(popuppassword) )
    {
        PapPopChkSts = ConfirmOldPsw ( ControlData , popuppassword ) ;
        if ( PapPopChkSts == LemPasswordCheckNotMatch )
        {
            //record the retry count;
            InputPswRetryCount[PswRecordIndex]++ ;
            //Password confirm fail ,then show message box.
            RetValue = LemPswSetupMessagebox ( HDP_CHECKEC_FAIL_MSGBOX ) ;

            if ( InputPswRetryCount[PswRecordIndex] >= 3 )
            {
                LEMLogPswInvalidError();
                LemErrorMessageHaltSystem ( TRUE ) ;
            }

            return  Status;
        }
        else if ( PapPopChkSts == LemPasswordInvalid )
        {
            return Status;
        }
    }

    //2, install new password.
    Status = LemPswSetupPopupEdit (
                    ControlData ,
                    MessageBoxType ,0,
                    &Text1 ,
                    &Text2
                    ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "Current input password and confirm password as below: \n %s \n %s \n" ,
                Text1 , Text2 )) ;
    //if press ESC key, return 
    if( EFI_ERROR(Status) ) return  Status ;
    
    //Encode the text code..
    if( IsPasswordEncodeEnabled(&popuppassword->ControlData) )
        EncodeText1 = PasswordUpdate ( Text1 ,
                (UINT8)UefiGetMaxValue(popuppassword->ControlData.ControlPtr) * sizeof(CHAR16) ) ;

    if( IsPasswordEncodeEnabled(&popuppassword->ControlData) )
        EncodeText2 = PasswordUpdate( Text2 ,
                (UINT8)UefiGetMaxValue(popuppassword->ControlData.ControlPtr) * sizeof(CHAR16) ) ;

    if( (!EFI_ERROR(Status)) &&
            ( ( EfiStrLen(Text1) != EfiStrLen(Text2) ) ||
                EfiStrCmp(EncodeText1, EncodeText2) ) )
    {
        //new password and confirm password is not match, show error message box.
        RetValue = LemPswSetupMessagebox ( HDP_SET_PASSWORD_FAIL_MSGBOX ) ;
        LEM_DEBUG (( DEBUG_ERROR , "[LEM] Two times password differ \n "  )) ;
        return  Status ;
    }

    SystemAccessValue = VarGetNvramName ( L"SystemAccess" ,
                            &gSystemAccessGuid , NULL , &Variablesize ) ;
    if( !(EfiStrLen(Text1)) && (SystemAccessValue!=NULL) &&
            (SystemAccessValue->Access == SYSTEM_PASSWORD_USER) )
    {
        //Report warning message box . only PAP can clear pop.
        //20200318 When PAP is not installed , SMP has the same authority as PAP
        RetValue = LemPswSetupMessagebox ( DONT_CLEAR_POP_UNDER_USERMODE_MSGBOX ) ;
        LEM_DEBUG (( DEBUG_ERROR , "[LEM] Admin password needed when change POP \n "  )) ;
        return  Status ;
    }

    RetValue = LemPswSetupMessagebox ( CHANGES_HAVE_BEEN_SAVED ) ;//Ken+
    LemGenericSavePswToVar ( popuppassword , Text1 ) ;
// Clear RSVP remote flag>>
{
    
 typedef struct _LENOVO_DATA {
              UINT8  ClientSalt[32];
              UINT8  SVPHash[32];
              UINT8  LastUpdateTime[7];
              UINT8  Respond;
              UINT8  SystemSVPStatus;
              UINT8  Flags;
  } LENOVO_DATA;
  
    if((!EFI_ERROR(Status))&&(MessageBoxType==4)){//if change svp success by setup,clear RSVP remote flag
        LENOVO_DATA             Data;
        UINTN                   Size=sizeof(LENOVO_DATA);
        EFI_GUID mLenovoExtendedMessageGuid = { 0x1764daf5, 0x6a8e, 0x4b2f, { 0x97, 0x81, 0x1e, 0x1d, 0x16, 0x81, 0xc8, 0x34 } };
        Status2 = gRT->GetVariable(L"RSVPdata",
                                    &mLenovoExtendedMessageGuid,
                                    NULL,
                                    &Size,
                                    &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
        LEM_ABT_DEBUG((DEBUG_ERROR, "Get SystemRSvpDatareturn %r\n", Status)); 
#endif
        MemSet( (VOID*)Data.SVPHash , sizeof(Data.SVPHash), 0x00);
        
        if( (!EFI_ERROR(Status2)) && (Data.SystemSVPStatus&BIT1) ){
               Data.SystemSVPStatus=Data.SystemSVPStatus&0xfd;
               Status2 = gRT->SetVariable(L"RSVPdata",
                                         &mLenovoExtendedMessageGuid,
                                         EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                         sizeof(LENOVO_DATA),
                                         &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
               LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Clear RSVP remote flag :%r \n ", Status)) ;
#endif
     }
   }
 }
// Clear RSVP remote flag<<
    return  Status ;
}

/**
  Check the input password and create or change or delete password.
  It prompt password edit box, get the input from customer, authenticate
  it and do corresponding action.

  @param[in] ControlData     Point to the buffer that store control information.
  @param[in] MessageBoxType  Specify the message box type, it used to show interface
                             to the user.
  @param[in] InstalledMessageBoxType
                             Specify the message box type for password installed, it used to show interface
                             has "3 edit boxes" to the user.
  @param[in] Key             Used to identify password type, include supervisor
                             password, power-on password, system management password.
  @param[in] Flags           Used to classify form callback flag, i don't know the
                             specific meaning, need study.
                             @todo Need study the meaning about callback flag.

  @return   EFI_STATUS       Follow TSE function. @todo Need list the status.

**/
EFI_STATUS
DisposeInputPasswordEx (
    IN  VOID    *ControlData ,
    IN  UINT8   MessageBoxType ,
    IN  UINT8   InstalledMessageBoxType ,
    IN  UINT16  Key ,
    IN  UINT8   Flags
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    EFI_STATUS                  Status2 = EFI_SUCCESS ;
    UINTN                       Offset ;
    UINT8                       RetValue ;
    POPUP_PASSWORD_DATA         *popuppassword ;
    CHAR16                      *Text1 = NULL ,
                                *Text2 = NULL ,
                                *EncodeText1 = NULL ,
                                *EncodeText2 = NULL;
    LEM_PASSWORD_CHECK_STATUS   PapPopChkSts = LemPasswordInvalid ;
    SYSTEM_ACCESS               *SystemAccessValue = NULL ;
    UINTN                       Variablesize  = 0 ;
    EFI_GUID                    gSystemAccessGuid  = SYSTEM_ACCESS_GUID ;
    UINT8                       MsgType = 0;

    Offset = (UINTN)&((POPUP_PASSWORD_DATA*)0)->ControlData ;
    popuppassword = (POPUP_PASSWORD_DATA*)((UINTN)ControlData-Offset) ;

    LEM_DEBUG (( DEBUG_VERBOSE , "DisposeInputPasswordEx Entry \n "  )) ;
    
    //1, Check is password is installed?
    //if yes, confirm old password firstly, then set new password.
    if( PopupPasswordCheckInstalled(popuppassword) )
    {
        PapPopChkSts = ConfirmOldPswEx ( ControlData , popuppassword, InstalledMessageBoxType, &Text1, &Text2) ;

        if ( PapPopChkSts == LemPasswordCheckNotMatch )
        {
            //record the retry count;
            InputPswRetryCount[PswRecordIndex]++ ;
            //Password confirm fail ,then show message box.
            RetValue = LemPswSetupMessagebox ( HDP_CHECKEC_FAIL_MSGBOX ) ;

            if ( InputPswRetryCount[PswRecordIndex] >= 3 )
            {
                LEMLogPswInvalidError();
                LemErrorMessageHaltSystem ( TRUE ) ;
            }

            return  Status;
        }
        else if ( PapPopChkSts == LemPasswordInvalid )
        {
            return Status;
        }
    }

    //2, install new password.
    if(PapPopChkSts != LemPasswordCheckMatch)
    {
        Status = LemPswSetupPopupEdit (
                        ControlData ,
                        MessageBoxType ,0,
                        &Text1 ,
                        &Text2
                        ) ;
        LEM_DEBUG (( DEBUG_VERBOSE ,
                    "Current input password and confirm password as below: \n %s \n %s \n" ,
                    Text1 , Text2 )) ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
                    "Current input password and confirm password as below: \n %s \n %s \n" ,
                    Text1 , Text2 )) ;
    }

    //if press ESC key, return 
    if( EFI_ERROR(Status) ) return  Status ;
    
    //Encode the text code..
    if( IsPasswordEncodeEnabled(&popuppassword->ControlData) )
        EncodeText1 = PasswordUpdate ( Text1 ,
                (UINT8)UefiGetMaxValue(popuppassword->ControlData.ControlPtr) * sizeof(CHAR16) ) ;

    if( IsPasswordEncodeEnabled(&popuppassword->ControlData) )
        EncodeText2 = PasswordUpdate( Text2 ,
                (UINT8)UefiGetMaxValue(popuppassword->ControlData.ControlPtr) * sizeof(CHAR16) ) ;

    if( (!EFI_ERROR(Status)) &&
            ( ( EfiStrLen(Text1) != EfiStrLen(Text2) ) ||
                EfiStrCmp(EncodeText1, EncodeText2) ) )
    {
        //new password and confirm password is not match, show error message box.
        RetValue = LemPswSetupMessagebox ( HDP_SET_PASSWORD_FAIL_MSGBOX ) ;
        LEM_DEBUG (( DEBUG_ERROR , "[LEM] Two times password differ \n "  )) ;
        return  Status ;
    }

    SystemAccessValue = VarGetNvramName ( L"SystemAccess" ,
                            &gSystemAccessGuid , NULL , &Variablesize ) ;
    if( !(EfiStrLen(Text1)) && (SystemAccessValue!=NULL) &&
            (SystemAccessValue->Access == SYSTEM_PASSWORD_USER) )
    {
        //Report warning message box . only PAP can clear pop.
        //20200318 When PAP is not installed , SMP has the same authority as PAP
        RetValue = LemPswSetupMessagebox ( DONT_CLEAR_POP_UNDER_USERMODE_MSGBOX ) ;
        LEM_DEBUG (( DEBUG_ERROR , "[LEM] Admin password needed when change POP \n "  )) ;
        return  Status ;
    }

    RetValue = LemPswSetupMessagebox ( CHANGES_HAVE_BEEN_SAVED ) ;//Ken+
    LemGenericSavePswToVar ( popuppassword , Text1 ) ;
// Clear RSVP remote flag>>
{
    
 typedef struct _LENOVO_DATA {
              UINT8  ClientSalt[32];
              UINT8  SVPHash[32];
              UINT8  LastUpdateTime[7];
              UINT8  Respond;
              UINT8  SystemSVPStatus;
              UINT8  Flags;
  } LENOVO_DATA;
  
    if((!EFI_ERROR(Status))&&(MessageBoxType==4)){//if change svp success by setup,clear RSVP remote flag
        LENOVO_DATA             Data;
        UINTN                   Size=sizeof(LENOVO_DATA);
        EFI_GUID mLenovoExtendedMessageGuid = { 0x1764daf5, 0x6a8e, 0x4b2f, { 0x97, 0x81, 0x1e, 0x1d, 0x16, 0x81, 0xc8, 0x34 } };
        Status2 = gRT->GetVariable(L"RSVPdata",
                                    &mLenovoExtendedMessageGuid,
                                    NULL,
                                    &Size,
                                    &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
        LEM_ABT_DEBUG((DEBUG_ERROR, "Get SystemRSvpDatareturn %r\n", Status)); 
#endif
        MemSet( (VOID*)Data.SVPHash , sizeof(Data.SVPHash), 0x00);
        
        if( (!EFI_ERROR(Status2)) && (Data.SystemSVPStatus&BIT1) ){
               Data.SystemSVPStatus=Data.SystemSVPStatus&0xfd;
               Status2 = gRT->SetVariable(L"RSVPdata",
                                         &mLenovoExtendedMessageGuid,
                                         EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                         sizeof(LENOVO_DATA),
                                         &Data);
#if defined LEM_ABT_DEBUG_ENABLE && LEM_ABT_DEBUG_ENABLE == 1
               LEM_ABT_DEBUG (( DEBUG_VERBOSE , "Clear RSVP remote flag :%r \n ", Status)) ;
#endif
     }
   }
 }
// Clear RSVP remote flag<<
LEM_DEBUG (( DEBUG_VERBOSE , "DisposeInputPasswordEx Exit \n "  )) ;

    return  Status ;
}

/**
  It is callback function for password, the password include supervisor password,
  power-on password, system management password.
  It will be invoked when prompt password edit box.

  @param[in] pControlData    Point to the buffer that store control information.
  @param[in] Key             Used to identify password type, include supervisor
                             password, power-on password, system management password.
  @param[in] Flags           Used to classify form callback flag, i don't know the
                             specific meaning, need study.
                             @todo Need study the meaning about callback flag.

  @return   EFI_STATUS       Follow TSE function. @todo Need list the status.

**/
EFI_STATUS
PapPopFormCallback (
    IN  VOID    *pControlData ,
    IN  UINT16  Key ,
    IN  UINT8   Flags
)
{
    EFI_STATUS  Status = EFI_NOT_FOUND ;
    UINT8 SeupUIMode = 0;

    switch ( Key )
    {
    case LEM_PAP_KEY :
        PswRecordIndex = 0 ;
        break ;
    case LEM_POP_KEY :
        PswRecordIndex = 1 ;
        break ;
    case LEM_SMP_KEY :
        PswRecordIndex = 2 ;
        break ;
    default :
        return Status ;
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "Dispose the input password\n " )) ;

#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
    SeupUIMode = CheckTseEsaSwitchValue();
#endif

    LEM_DEBUG (( DEBUG_VERBOSE , "SeupUIMode = %d\n " , SeupUIMode)) ;
	LEM_DEBUG (( DEBUG_VERBOSE , "PapPopFormCallback key = %x \n " , Key)) ;
    switch(Key)
    {
        case LEM_PAP_KEY:
            if(SeupUIMode == 0)
                Status = DisposeInputPassword ( pControlData , DUAL_POPUP_EDIT_SET_PAP ,
                            Key , Flags ) ;
            else
                Status = DisposeInputPasswordEx ( pControlData , DUAL_POPUP_EDIT_SET_PAP, TRIPLE_POPUP_EDIT_SET_SVP ,
                            Key , Flags ) ;
            break;

        case LEM_POP_KEY:
            if(SeupUIMode == 0)
                Status = DisposeInputPassword ( pControlData , DUAL_POPUP_EDIT_SET_POP ,
                            Key , Flags ) ;
            else
                Status = DisposeInputPasswordEx ( pControlData , DUAL_POPUP_EDIT_SET_POP, TRIPLE_POPUP_EDIT_SET_POP ,
                            Key , Flags ) ;
            break;

        case LEM_SMP_KEY:
            if(SeupUIMode == 0)
                Status = DisposeInputPassword ( pControlData , DUAL_POPUP_EDIT_SET_SMP ,
                            Key , Flags ) ;
            else
                Status = DisposeInputPasswordEx ( pControlData , DUAL_POPUP_EDIT_SET_SMP, TRIPLE_POPUP_EDIT_SET_SMP ,
                            Key , Flags ) ;
            break;

        default:
            return  Status ;
    }

    return  Status ;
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
