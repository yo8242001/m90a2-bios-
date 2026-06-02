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


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "EFI.h"
#include "AmiLib.h"
#include "AmiDxeLib.h"
#include "minisetup.h"
#include "GenericVar.h"
#include "Timer.h"
#include <Protocol/AmiKeycode.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Guid/LEMPostErrorDetectGuid.h>
#include "Library/OEMEMLib.h"
#include "Library/LnvBeepLib.h"
#include <token.h>
#include <AMIVfr.h>
#include <LEMHddSecurity.h>
#include "LEMTseEsa.h"
#include <Protocol/LEMErrorMessage.h>
#include <Library/LEMBoardIdsLib.h>
#include <Protocol/LenovoGamingFunctionProtocol.h>
#include <Library/LEMTseLib.h> //EIP580229++

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS PostManagerGetCursorPosition(UINTN *pX, UINTN *pY);
EFI_STATUS PostManagerDisplayPostMessage( CHAR16 *message );
UINTN TestPrintLength ( IN CHAR16   *String );
VOID InitPostScreen( VOID );
VOID CleanUpLogo();
VOID POSTFlushLines(UINTN Top, UINTN Bottom);


extern BOOLEAN gQuietBoot;
//LEM_D20150611_CZ_F1Fail Start 
extern  UINT32 gBootFlow;
UINT8   MfgFlag = 0;
//LEM_D20150611_CZ_F1Fail End

//LEM_D20150921_FL_PostScreen Start
extern BOOLEAN PostTABKeyPressed;
BOOLEAN LemPostErrorMessageDone = FALSE;
//LEM_D20150921_FL_PostScreen End

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
POST_ERROR_COUNT            gPostErrorCount = {0,0,0};
extern BOOLEAN      gF2FunctionKey;
BOOLEAN     gAnyKeyPress = FALSE;
UINT8       gHiddenShortcutKey = 0;
BOOLEAN     gInfiniteLoop = FALSE; //J_20091015_015 ++

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    SetWaitTimeout
    Description:  Timer Event call back function. 
        
    @param[in]EFI_EVENT     Event
    @param[in]BOOLEAN *timeout 
    
    @retval VOID
    
**/
VOID 
SetWaitTimeout( 
    IN EFI_EVENT Event, 
    IN BOOLEAN *timeout 
)
{
	if ( timeout != NULL )
		*timeout = TRUE;
}

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199

/**
    Procedure:    LEMClearPostError0199Function
    Description:  Lenovo Desktop POST Error Specification 
                  When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
                  password in the POST ,then this error should be cleared at next boot

    @param[in]VOID
    
    @retval VOID
    
**/
static
void
LEMClearPostError0199Function(
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	EFI_GUID    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
	LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL	*mLemPostF2AndCorrectPassClear0199 = NULL;
	
	Status = pBS->LocateProtocol(&LenovoClearPost0199ErrorGuid, NULL, &mLemPostF2AndCorrectPassClear0199);
	if(EFI_ERROR(Status)) return;

	mLemPostF2AndCorrectPassClear0199->LEMPostF2HotKeyPressed();
	mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

	return;
}
#endif

/**
    Procedure:    AvoidRunDMBM
    Description:  Set POST FLAG AvoidRunDMBM 
        
    @param[in]VOID
    
    @retval VOID
    
**/
void
AvoidRunDMBM()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    UINT8                       DMBMHOTKey = 0;
    UINT8                       AvoidRunDMBM = 0x01;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status) || (PostFlagProtocol == NULL)) PostFlagProtocol = NULL;
    
    if(PostFlagProtocol)
    {
        POST_FLAG_READ_MARCO(PostFlagProtocol, DMBMHOTKey, sizeof(UINT8), &DMBMHOTKey);
        
        if(DMBMHOTKey != 0x08)  //UEFI_DMBM_F2_HOTKEY
        {
            POST_FLAG_WRITE_MARCO(PostFlagProtocol, AvoidRunDMBM, sizeof(UINT8), &AvoidRunDMBM);
        }
    }
    
    return;
}

/**
    Procedure:    WaitForF1orF2Pressed
    Description:  This function will check if F1&F2&AnyKey Pressed and if have any delay supported.

        
    @param[in]UINT16  Seconds,
    @param[in]BOOLEAN AnyKeyOK,
    @param[in]BOOLEAN EntrySetupOK,
    @param[in]BOOLEAN PressF2OK
    
    @retval VOID
    
**/
VOID
WaitForF1orF2Pressed(
    IN  UINT16  Seconds,
    IN  BOOLEAN AnyKeyOK,
    IN  BOOLEAN EntrySetupOK,
    IN  BOOLEAN PressF2OK
)
{
    EFI_STATUS          Status;
	EFI_EVENT           TimeoutEvent = NULL;
	volatile BOOLEAN    WaitTimeout = FALSE;
    UINT64              TimeValue;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    UINT16              *LEMHotKeyActiveFlag = NULL;

    if (Seconds == 0) 
        return;

	if ( gST->ConIn == NULL )
		return;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status) || (PostFlagProtocol == NULL)) PostFlagProtocol = NULL;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &LEMHotKeyActiveFlag);
    pBS->SetMem(LEMHotKeyActiveFlag,sizeof(UINT16),0);
    
    if(EntrySetupOK) {
        if(IsNecBoardId()) 
            ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F2HotKeyActive = 1;//Active F2 Hot Key for NEC
        else 
            ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F1HotKeyActive = 1;//Active F1 Hot Key 
    }
	
	if(PressF2OK){
	    ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F2HotKeyActive = 1;
	    AvoidRunDMBM();   //LEM_EIP260457_PressF2OnSeriousErrorEnterOKR
	}
	
	if(MfgFlag) ((LEM_HOTKEY_ACTIVE_FLAG*)LEMHotKeyActiveFlag)->F12HotKeyActive = 1;
	
    LEMHotKeyActive(PostFlagProtocol,*LEMHotKeyActiveFlag);
    
    if(LEMHotKeyActiveFlag){
        pBS->FreePool(LEMHotKeyActiveFlag);
    }
	
    if(Seconds != 0xffff) {
        TimeValue = (UINT64) TIMER_ONE_SECOND;
        TimeValue = MultU64x32( TimeValue, (UINT32) Seconds );
        TimeoutEvent = NULL;
        TimerCreateTimer( &TimeoutEvent, SetWaitTimeout, (VOID *)&WaitTimeout, TimerRelative, TimeValue, EFI_TPL_CALLBACK );
    }

//LEM_D20110214_TVT01 >>>
//#if defined LNVTVT_SUPPORT && LNVTVT_SUPPORT == 1
//    if(Seconds == 0xffff){
//        gEnHK_F12 = FALSE;
//    }
//#endif
//<<< LEM_D20110214_TVT01 

	while(!WaitTimeout)
	{
//LEM_D20150611_CZ_F1Fail Start 
	    if(!MfgFlag && (EntrySetupOK || PressF2OK)){
	        gBootFlow = 0;
	    }
//LEM_D20150611_CZ_F1Fail End   
		if(gAnyKeyPress && AnyKeyOK)
            break;

        if(gEnterSetup && EntrySetupOK)
            break;

        if(gF2FunctionKey && PressF2OK)
            break;
  	}

    if(Seconds != 0xffff)
	    TimerStopTimer( &TimeoutEvent );        
    
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
    if(gF2FunctionKey) LEMClearPostError0199Function();
#endif
    
    LEMHotKeyActive(PostFlagProtocol,0xFFFF);//Active all Hot Keys
    
    return ;			
}

/**
    Procedure:    ClearDustFilterAlertVar
    Description:  Clear TotalBootTime & LastBootTime Variable
        
    @param[in]VOID
    
    @retval VOID
    
**/
void
ClearDustFilterAlertVar()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize = 0;
    UINT32              Attributes = 0;
    UINT64              TotalTime = 0;
    EFI_TIME            LastTime;
    
    VarSize = sizeof(UINT64);
    Status = pRS->GetVariable(DustFilterAlertTotalTimeVarName,
                      &gLenovoGlobalSmiFlashSaveVarGuid,
                      &Attributes,
                      &VarSize,
                      &TotalTime
                  );
    if(!EFI_ERROR(Status)){
        //Clear Variable
        Status = pRS->SetVariable(DustFilterAlertTotalTimeVarName,
                          &gLenovoGlobalSmiFlashSaveVarGuid,
                          Attributes,
                          0,
                          &TotalTime
                      );
    }
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    &Attributes,
                    &VarSize,
                    &LastTime
                  );
    if(!EFI_ERROR(Status)){
        //Clear Variable
        Status = pRS->SetVariable(DustFilterAlertLastTimeVarName,
                &gLenovoGlobalSmiFlashSaveVarGuid,
                Attributes,
                0,
                &LastTime
              );
    }
    
    return;
}

/**
    Procedure:    DustFilterAlertErrorMessage
    Description:  Handle Dust Filter Alert Error Message 0x00AA
        
    @param[in]VOID
    
    @retval VOID
    
**/
void
DustFilterAlertErrorMessage()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   OrgCursorX = 0, OrgCursorY = 0;
    UINTN                   CursorX = 0, CursorY = 0;
    EFI_INPUT_KEY           Key;
//  UINTN                   Index;
#if HANG_DUST_FILTER_ALERT_POST_MESSAGE == 0
    EFI_EVENT               TimeoutEvent = NULL;
    volatile BOOLEAN        WaitTimeout = FALSE;
    UINT64                  TimeValue = 0;
#endif
    UINT16                  DelaySeconds = 10;
    
    LemBeep(NULL,4,2,400000); //short beep * 2
    LemDelay(NULL,100000);  //0.1S
    LemBeep(NULL,4,2,400000); 
    
    //Preserve Original cursor
    Status = PostManagerGetCursorPosition(&OrgCursorX, &OrgCursorY);
    if(EFI_ERROR(Status)) return;
    CursorX = 0; CursorY = gMaxRows - 7;
    Status = PostManagerSetCursorPosition(CursorX, CursorY);
    if(EFI_ERROR(Status)) return;
    
    PostManagerDisplayPostMessage(L"Press \"Y\" to shutdown and maintain");
    PostManagerDisplayPostMessage(L"Press \"N\" to process later");
    PostManagerDisplayPostMessage(L"Press \"O\" if you already clean dust filter");
    
    // flush keyboard buffer
    //while ( gST->ConIn->ReadKeyStroke(gST->ConIn,&Key) == EFI_SUCCESS );
    
#if HANG_DUST_FILTER_ALERT_POST_MESSAGE == 0
    TimeValue = (UINT64) TIMER_ONE_SECOND;
    TimeValue = MultU64x32( TimeValue, (UINT32) DelaySeconds );
    TimeoutEvent = NULL;
    TimerCreateTimer( &TimeoutEvent, SetWaitTimeout, (VOID *)&WaitTimeout, TimerRelative, TimeValue, EFI_TPL_CALLBACK );
#endif
    
    while(TRUE){
#if HANG_DUST_FILTER_ALERT_POST_MESSAGE == 0
        if(WaitTimeout)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DustFilterAlertErrorMessage Timer Event \n"));
            TimerStopTimer( &TimeoutEvent );
            break;
        }
#endif
        
    //    pBS->WaitForEvent( 1, &gST->ConIn->WaitForKey, &Index );
        Status = gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
        if (!EFI_ERROR (Status)) {
            if(Key.UnicodeChar == L'y' || Key.UnicodeChar == L'Y'){
                //ClearDustFilterAlertVar();
                pRS->ResetSystem (EfiResetShutdown, EFI_SUCCESS, 0, NULL);
                EFI_DEADLOOP();
            }
            if(Key.UnicodeChar == L'n' || Key.UnicodeChar == L'N'){
                break;
            }
            if(Key.UnicodeChar == L'o' || Key.UnicodeChar == L'O'){
                ClearDustFilterAlertVar();
                break;
            }
        }
    }
    
    //clear prompt message
    CursorX = 0; CursorY = gMaxRows - 7;
    Status = PostManagerSetCursorPosition(CursorX, CursorY);
    if(EFI_ERROR(Status)) return;
    
  //PostManagerDisplayPostMessage(L"Press \"O\" if you already clean dust filter");
    PostManagerDisplayPostMessage(L"                                                       ");
    PostManagerDisplayPostMessage(L"                                                       ");
    PostManagerDisplayPostMessage(L"                                                       ");
    
    //Restore Original cursor
    Status = PostManagerSetCursorPosition(OrgCursorX, OrgCursorY);
    
    return;
}

/**
 Procedure:   Get Lenovo Boot Device Type
 
 @param   UINT8 *BootDeviceType
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED ;  not GamingProduct
                          EFI_NOT_FOUND ; no Gaming Boot Sequence found
                          EFI_SUCCESS ; if both strings are obtained successfully.
**/
EFI_STATUS
OverrideGetBootDeviceType(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT8 *BootDeviceType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    UINT8                       CurrentBootSequence = 0;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] OverrideGetBootDeviceType start \n"));
    
    //if not GamingProduct, return
    if(!This->GamingProduct)
    {
        LEM_DEBUG((DEBUG_VERBOSE,"  not GamingProduct \n"));
        return EFI_UNSUPPORTED;
    }
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status))
    {
        //0 - Primary Boot Sequence
        //1 - Auto boot sequence
        //2 - Error Boot Sequence
        //3 - Manufacturing Boot Sequence
        POST_FLAG_READ_MARCO(PostFlagProtocol, CurrentBootSequence, sizeof(UINT8), &CurrentBootSequence);
        
        switch(CurrentBootSequence)
        {
        case 0:
            *BootDeviceType = GAMING_BOOTDEVICE_PRIMARY;
            LEM_DEBUG((DEBUG_VERBOSE, "  Primary Boot Sequence \n"));
            break;
            
        case 3:
            *BootDeviceType = GAMING_BOOTDEVICE_MANUFACTURE;
            LEM_DEBUG((DEBUG_VERBOSE, "  Manufacturing Boot Sequence \n"));
            break;
            
        default:
            LEM_DEBUG((DEBUG_VERBOSE, "  error!!! Gaming only support Primary and Manufacturing Boot Sequence \n"));
            return EFI_NOT_FOUND;
        }
        
        return EFI_SUCCESS;
    }
    
    return EFI_NOT_FOUND;
}

/**
    Override LenovoGamingFunctionProtocol

    @param void
    
    @retval void
    
**/
void
OverrideLenovoGamingFunctionProtocol()
{
    EFI_STATUS                          Status;
    LENOVO_GAMING_FUNCTION_PROTOCOL     *pLenovoGamingFunctionProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLenovoGamingFunctionProtocolGuid, NULL, &pLenovoGamingFunctionProtocol);
    if(!EFI_ERROR(Status))
    {
        pLenovoGamingFunctionProtocol->GetBootDeviceType = OverrideGetBootDeviceType;
    }
    
    return;
}

/**
    HandleErrorMessageHotkey
        Handle Hotkey for Error Message
        update CurrentBootSequence

    @param void
    
    @retval void
    
**/
void HandleErrorMessageHotkey(void)
{
    EFI_STATUS                  Status;
    BOOLEAN                     ErrorPresent = FALSE, WakeUpMode = FALSE;
    UINT8                       CurrentBootSequence = 0, ProductType =0xff;
//    UINTN    Size;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
//LEM_D20150921_FL_PostScreen Start
    EFI_GUID                    gEfiPostErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_ERROR_MESSAGE_PROTOCOL  *mPostErrorMessage;
    SYSTEM_ERROR_MESSAGE        *ErrorMessage;
    UINTN                       TotalErrorCount = 0; //J_20091110_037 ++
    BOOLEAN                     BeepAndDelay = FALSE; 
    BOOLEAN                     Error8997Presence = FALSE;
    BOOLEAN                     Error00AAPresence = FALSE;
    BOOLEAN                     BoardIdNEC = FALSE;
    UINT8                       ADPFlag = 0;  //EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. >>+

    
    //LEM_D20140804_FL_EIP178315 -start
    EFI_BOOT_MODE               BootMode;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] HandleErrorMessageHotkey entry \n"));
//EIP580229>>++
    // In ESA MODE, Post Screen info should be skipped
    if(GetSetupModeSelect()) return;
//EIP580229<<++    
    //Get BootMode!!!
    BootMode = GetBootMode();
    if(BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE) return;
    //LEM_D20140804_FL_EIP178315 -end
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    //signal call back event that some errors need to be detected here
    LEMEfiLibNamedEventSignal(&gLEMPostErrorDetectGuid); 
    
    Status = pBS->LocateProtocol(
            &gEfiPostErrorMessageProtocolGuid,
            NULL,
            &mPostErrorMessage
            );
    if (EFI_ERROR(Status)) return;
    
    //Check Error message!!!
    ErrorMessage = mPostErrorMessage->ErrorMessageHeader;
    while(ErrorMessage->NextError != NULL) {
        if((ErrorMessage->ErrorNumber != 0x0000) && 
            (ErrorMessage->ErrorNumber != 0xffff) && 
            (ErrorMessage->ErrorString != NULL)) {
                //Count the error count!!!
                TotalErrorCount++;

                switch (ErrorMessage->ErrorLevel) {
                    case FatalLevel :
                            gPostErrorCount.FataErrorCount++;  
                            if(ErrorMessage->DisplayMessage) gHiddenShortcutKey = 0xff;
                            if(gHiddenShortcutKey != 0xff) {
                                if(!ErrorMessage->DisplayMessage) gHiddenShortcutKey = 1;
                            }
                            if(ErrorMessage->InfiniteLoop) gInfiniteLoop = TRUE; //J_20091015_015 ++
                            if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                            break;              
                    case SeriousLevel :
                            gPostErrorCount.SeriousErrorCount++; 
                            if(ErrorMessage->DisplayMessage) gHiddenShortcutKey = 0xff;
                            if(gHiddenShortcutKey != 0xff) {
                                if(!ErrorMessage->DisplayMessage) gHiddenShortcutKey = 2;
                            }
                            if(ErrorMessage->InfiniteLoop) gInfiniteLoop = TRUE; //J_20091015_015 ++
                            if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                            break;
                    case MinorLevel :
                            gPostErrorCount.MinorErrorCount++; 
                            if(ErrorMessage->DisplayMessage) gHiddenShortcutKey = 0xff;
                            if(gHiddenShortcutKey != 0xff) {
                                if(!ErrorMessage->DisplayMessage ) gHiddenShortcutKey = 3;
                            }
                            if(ErrorMessage->InfiniteLoop) gInfiniteLoop = TRUE; //J_20091015_015 ++
                            if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                            break;
                    default :
                            if(ErrorMessage->InfiniteLoop) gInfiniteLoop = TRUE;
                            if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                            break;
                }
            }
        
        if( ErrorMessage->ErrorNumber == 0x8997 ) Error8997Presence = TRUE;
        if( ErrorMessage->ErrorNumber == 0x00AA ) Error00AAPresence = TRUE;
        if( ErrorMessage->ErrorNumber == 0x1803 ) ADPFlag = TRUE;  //EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. >>+

        ErrorMessage = ErrorMessage->NextError;
    }
//LEM_D20150921_FL_PostScreen End
    
    BoardIdNEC = IsNecBoardId();
    
    if(gPostErrorCount.FataErrorCount || gPostErrorCount.SeriousErrorCount || gPostErrorCount.MinorErrorCount)
    	ErrorPresent = TRUE;
    
    //Read the boot sequence order...
//    POST_FLAG_READ_MARCO(PostFlagProtocol,CurrentBootSequence, sizeof(UINT8),&CurrentBootSequence);    

    //Check is MFG mode!?
    POST_FLAG_READ_MARCO(PostFlagProtocol,ManufactureMode, sizeof(UINT8),&MfgFlag);    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  HandleErrorMessageHotkey manufacture mode is %x \n",MfgFlag));
//LEM_D20150921_FL_PostScreen Start
#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT      
   if ((MfgFlag || (TotalErrorCount != 0) || PostTABKeyPressed) && gQuietBoot) {
        gQuietBoot = FALSE;
        CleanUpLogo();
        SwitchToPostScreenHook();//EIP-111415 SwitchToPostScreenHook
        InitPostScreen();
    }else{
        LemPostErrorMessageDone = TRUE;
    }
#endif   
//LEM_D20150921_FL_PostScreen End
   
   if(Error00AAPresence) DustFilterAlertErrorMessage();
   
   //Lenovo Desktop POST Error Specification
   //When error happens, BIOS should beep 4 times and each beep¡¯s duration is 1s
   //BIOS must display this error message on screen over 5s.
   if(BeepAndDelay == TRUE){
       UINT8    i;
       UINT8    TotalBeepTimes = 4;
       
       for(i=0; i<TotalBeepTimes; i++){ //beep 4 times
           LemBeep(NULL,4,2,400000); //short beep
           LemDelay(NULL,1000000);   //each beep's duration is 1s
       }
       
       LemDelay(NULL,1000000);    //total display 5s
   }else{
       //Lenovo Desktop POST Error Specification
       //8997 - System firmware has detected the system configuration may exceed the power supply capacity
       //The message should be displayed for a minimum of 5 seconds and then continue with a normal boot.
       
       //if BeepAndDelay TRUE ,will Delay 5s
       if(Error8997Presence == TRUE) LemDelay(NULL,5000000);    //total display 5s
   }
   
   if( MfgFlag || (!ErrorPresent && !gQuietBoot)) {
       if(BoardIdNEC == TRUE)
       {
           DrawStringWithAttribute(
                                   0,
                                   gMaxRows - 2,
                                   L"Press F2 to enter Setup, F12 to display Boot Menu                           ",
                                   EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                   );
           DrawStringWithAttribute( 6, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);
           DrawStringWithAttribute( 25, gMaxRows - 2, L"F12", EFI_BACKGROUND_BLACK | EFI_WHITE);     
       }else{
           DrawStringWithAttribute(
                                   0,
                                   gMaxRows - 2,
                                   L"Press F1 to enter Setup, F12 to display Boot Menu                           ",
                                   EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                   );
           DrawStringWithAttribute( 6, gMaxRows - 2, L"F1", EFI_BACKGROUND_BLACK | EFI_WHITE);
           DrawStringWithAttribute( 25, gMaxRows - 2, L"F12", EFI_BACKGROUND_BLACK | EFI_WHITE);
       }
       POSTFlushLines( gMaxRows-2, gMaxRows -2 ); //LEM_D20110322_FlushLine01
       
       if(MfgFlag) {
           CurrentBootSequence = 3;//Manufacturing Boot Sequence!!!
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
#else
           PostManagerDisplayPostMessage(L"Manufacturing Boot Sequence will be taken if no selection is made.");
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++          
           if(BoardIdNEC == TRUE)
               WaitForF1orF2Pressed(3,FALSE,TRUE,TRUE);//wait 3 second for key press
           else
               WaitForF1orF2Pressed(3,FALSE,TRUE,FALSE);//wait 3 second for key press
       }
       
   }else if( gPostErrorCount.FataErrorCount != 0){
       //Check dead loop
       if(gInfiniteLoop == TRUE) {
           gEnterSetup = TRUE;//For Don't show message:Entering Setup...
           WaitForF1orF2Pressed(0xffff,FALSE,FALSE,FALSE);
       }

       if(gHiddenShortcutKey != 1) {
           //Fatal Error Happen!!!
           if(BoardIdNEC == TRUE)
           {
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F2 to enter Setup                                                     ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);             
           }else{
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F1 to enter Setup                                                     ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F1", EFI_BACKGROUND_BLACK | EFI_WHITE);
           }
           POSTFlushLines( gMaxRows-2, gMaxRows -2 ); //LEM_D20110322_FlushLine01
       }
       if(BoardIdNEC == TRUE)
           WaitForF1orF2Pressed(0xffff,FALSE,TRUE,TRUE);//until wait for key press //J_20090916_007
       else
           WaitForF1orF2Pressed(0xffff,FALSE,TRUE,FALSE);//until wait for key press //J_20090916_007

    }else if ( gPostErrorCount.SeriousErrorCount != 0){
       //Check dead loop
       if(gInfiniteLoop == TRUE) {
           gEnterSetup = TRUE;//For Don't show message:Entering Setup...
           WaitForF1orF2Pressed(0xffff,FALSE,FALSE,FALSE);
       }

       if(gHiddenShortcutKey != 2) {
           //Serious Error Happen!!!
           if(BoardIdNEC == TRUE)
           {
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F2 to enter Setup                                                     ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);
           }else{
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F1 to enter Setup, F2 to resume                                       ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F1", EFI_BACKGROUND_BLACK | EFI_WHITE);
               DrawStringWithAttribute( 25, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);
           }
           POSTFlushLines( gMaxRows-2, gMaxRows -2 ); //LEM_D20110322_FlushLine01
       }

       //until wait for key F1 F2 press
       WaitForF1orF2Pressed(0xffff,FALSE,TRUE,TRUE);
       if(gF2FunctionKey) CurrentBootSequence = 0; //Primary Boot Sequence!!!

   } else if( gPostErrorCount.MinorErrorCount != 0) {
       if(gInfiniteLoop == TRUE) {
           gEnterSetup = TRUE;//For Don't show message:Entering Setup...
           WaitForF1orF2Pressed(0xffff,FALSE,FALSE,FALSE);
       }

       if(gHiddenShortcutKey != 3) {
           //Minor Error Happen!!!
           if(BoardIdNEC == TRUE)
           {
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F2 to enter Setup                                                     ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);
           }else{
               DrawStringWithAttribute(
                                       0,
                                       gMaxRows - 2,
                                       L"Press F1 to enter Setup, F2 to resume                                       ",
                                       EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
                                       );
               DrawStringWithAttribute( 6, gMaxRows - 2, L"F1", EFI_BACKGROUND_BLACK | EFI_WHITE);
               DrawStringWithAttribute( 25, gMaxRows - 2, L"F2", EFI_BACKGROUND_BLACK | EFI_WHITE);
           }
           POSTFlushLines( gMaxRows-2, gMaxRows -2 ); //LEM_D20110322_FlushLine01
       }

       WaitForF1orF2Pressed(3,FALSE,TRUE,TRUE);//wait 3 second for key press

       if(gF2FunctionKey) CurrentBootSequence = 0; //Primary Boot Sequence!!!

       //No Key press!!
       if(!gF2FunctionKey && !gEnterSetup) {
       //Check product type and select correct boot sequence..
           POST_FLAG_READ_MARCO(PostFlagProtocol,LemProductType, sizeof(UINT8),&ProductType);    
           if((ProductType == LNV_PRODUCT_COMMERCILA) || (ProductType == LNV_PRODUCT_YT) || (ProductType == LNV_PRODUCT_WS)){
               
               CurrentBootSequence = 2; //Error Boot Sequence!!! //J_20090916_007
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
#else
               PostManagerDisplayPostMessage(L"Error Boot Sequence will be taken if no selection is made."); 
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
               
           }else if (ProductType == LNV_PRODUCT_CONSUMER) //consume platform only have mfg and primary boot sequence.
               CurrentBootSequence = 0;

       }
   } 

//EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. >>+

	if(ADPFlag == 1)
	{
		LemDelay(NULL,5000000);
		ADPFlag = 0;
	}
//EIP574499 [USI][Lenovo-AIO][M90a-2] Add support "Detect Power Adaptor" function. >>+

   
   
   if(CurrentBootSequence == 0){  //Primary Boot Sequence ? 
      POST_FLAG_READ_MARCO(PostFlagProtocol,WakeUpMode, sizeof(BOOLEAN),&WakeUpMode);
   }

//[Add]LEM_D20140605_DL_BOOTSEQUENCE Start
   //if "Manufacturing Boot Sequence" present, use "Manufacturing Boot Sequence" as default
   //else
   //    if is wakeup mode, then use user setting..
  if((!WakeUpMode)||((UINT8)WakeUpMode == POST_FLAG_DEFAULT_VALUE))
      POST_FLAG_WRITE_MARCO(PostFlagProtocol, CurrentBootSequence, sizeof(UINT8), &CurrentBootSequence);    
//[Add]LEM_D20140605_DL_BOOTSEQUENCE End   
  
  //0 - Primary Boot Sequence
  //1 - Auto boot sequence
  //2 - Error Boot Sequence
  //3 - Manufacturing Boot Sequence
  POST_FLAG_READ_MARCO(PostFlagProtocol, CurrentBootSequence, sizeof(UINT8), &CurrentBootSequence);
  LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentBootSequence is %a \n",
         ((CurrentBootSequence == 0) ? "Primary Boot Sequence" :
         ((CurrentBootSequence == 1) ? "Auto boot sequence" : 
        (((CurrentBootSequence == 2) ? "Error Boot Sequence" : "Manufacturing Boot Sequence"))))
          ));
  
  OverrideLenovoGamingFunctionProtocol();
  
   //singal Boot Sequence update callback event
//   EfiLibNamedEventSignal(&guidSetupBootSequenceUpdate);
}

/**
    Procedure: ShowPostErrorMessage
    Description:This function will Handle Error Message feature.

    @param  

    @retval 
     
**/
void ShowPostErrorMessage(void)
{
    EFI_STATUS                  Status;
    EFI_GUID                    gEfiPostErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_ERROR_MESSAGE_PROTOCOL  *mPostErrorMessage;
    SYSTEM_ERROR_MESSAGE        *ErrorMessage;

    //stuck key error
//    EFI_GUID                    guidPostErrorDetect = AMITSE_SETUP_POST_ERROR_DETECT_GUID;
//    POST_ERROR_COUNT            mPostErrorCount = {0,0,0};
    UINTN                       TotalErrorLineCount = 0; //J_20091110_037 ++
    BOOLEAN                     DisplayBlankLine = TRUE;
    UINTN                       SavepX,SavepY; 
    
    Status = pBS->LocateProtocol(
            &gEfiPostErrorMessageProtocolGuid,
            NULL,
            &mPostErrorMessage
            );
    if (EFI_ERROR(Status)) return;

    //Check Error message!!!
    ErrorMessage = mPostErrorMessage->ErrorMessageHeader;
    while(ErrorMessage->NextError != NULL) {
        if((ErrorMessage->ErrorNumber != 0x0000) && 
            (ErrorMessage->ErrorNumber != 0xffff) && 
            (ErrorMessage->ErrorString != NULL)) {

                //Count the error display line!!!
                TotalErrorLineCount += ((TestPrintLength(ErrorMessage->ErrorString)/NG_SIZE)/gMaxCols + 1); //J_20091110_037 ++
            }
        ErrorMessage = ErrorMessage->NextError;
    }
    
    //store Cursor
    PostManagerGetCursorPosition(&SavepX,&SavepY);  
    if(SavepY>(gMaxRows - 2 - TotalErrorLineCount - 1)) { 
        PostManagerSetCursorPosition(SavepX,(gMaxRows - 2 - TotalErrorLineCount - 1));  
    } 

    //Display Error message!!!
    ErrorMessage = mPostErrorMessage->ErrorMessageHeader;
    while(ErrorMessage->NextError != NULL) {
        if((ErrorMessage->ErrorNumber != 0x0000) && 
            (ErrorMessage->ErrorNumber != 0xffff) && 
            (ErrorMessage->ErrorString != NULL)) {
                if(DisplayBlankLine) {
                    PostManagerDisplayPostMessage(L"                    ");
                    DisplayBlankLine = FALSE;
                }
                PostManagerDisplayPostMessage(ErrorMessage->ErrorString);
            }
        ErrorMessage = ErrorMessage->NextError;
    }

    return ;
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
