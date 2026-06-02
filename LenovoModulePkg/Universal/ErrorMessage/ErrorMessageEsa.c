//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "EFI.h"
#include <Uefi.h>
#include <AmiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Token.h>
#include <Include/Protocol/AMIPostMgr.h>
#include <Library/OEMEMLib.h>
#include "minisetup.h"
#include <Protocol/TseInterfacesUsedOnLEMProtocol.h>
#include "LEMTseEsa.h"
#include <Protocol/LEMErrorMessage.h>
#include <Library/LEMTseLib.h>
#include <Protocol/EsaTseInterfaces.h>
#include <Protocol/LenovoGamingFunctionProtocol.h>
#include "Library/LnvBeepLib.h"
#include <Protocol/LEMPostFlagProtocol.h>

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//refer to mErrorStringTable[], there are currently 26 types of errors
#define MAX_POST_ERROR_COUNT  0x20 

extern EFI_HII_HANDLE gHiiHandle;

extern BOOLEAN gQuietBoot;

extern BOOLEAN PostTABKeyPressed;
extern BOOLEAN LemPostErrorMessageDone;

extern void OverrideLenovoGamingFunctionProtocol();
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199

/**
    Procedure:    LEMClearPostError0199Function
    Description:  Lenovo Desktop POST Error Specification 
                  When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
                  password in the POST ,then this error should be cleared at next boot

    @param[in]VOID
    
    @retval VOID
    
**/
void
LEMClearPostError0199Function(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
    LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL    *mLemPostF2AndCorrectPassClear0199 = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "LEMClearPostError0199Function \n"));
    
    Status = pBS->LocateProtocol(&LenovoClearPost0199ErrorGuid, NULL, &mLemPostF2AndCorrectPassClear0199);
    LEM_DEBUG (( DEBUG_VERBOSE , "LocateProtocol LEMClearPostError0199Function %r\n",Status));
    if(EFI_ERROR(Status)) return;
    
    mLemPostF2AndCorrectPassClear0199->LEMPostF2HotKeyPressed();
    mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

    return;
}
#endif

/**
    Procedure:  EsaShowPostErrorMessage
    Description:  This function will show post error UI In ESA mode.
        
    @param[in]
    
    @retval 
    
**/
void EsaShowPostErrorMessage(void)
{   
    EFI_STATUS                           Status;
    EFI_GUID                             gEfiPostErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;
    EFI_ERROR_MESSAGE_PROTOCOL           *mPostErrorMessage = NULL;
    SYSTEM_ERROR_MESSAGE                 *ErrorMessage = NULL;
    UINTN                                TotalErrorCount = 0;
    UINT8                                FatalErrorCount = 0,SeriousErrorCount = 0,MinorErrorCount = 0;
    POSTMENU_TEMPLATE                    *PreItems = NULL;
    UINT16                               ItemCount = 0, HotKeyIndex = 0; 
    UINT16                               Selection = 4; //default
    UINT16                               TitleToken = 0;
    UINT16                               HelpToken = 0;
    EFI_BOOT_MODE                        BootMode;
    BOOLEAN                              BeepAndDelay = FALSE; 
    BOOLEAN                              Error8997Presence = FALSE;
    BOOLEAN                              Error00AAPresence = FALSE;
    LEM_POST_FLAG_PROTOCOL               *PostFlagProtocol = NULL;
    UINT8                                ManufactureMode = 0;
    BOOLEAN                              ErrorPresent = FALSE;
    UINT16                               LEMHotKeyActiveFlag = 0;
    UINT8                                ADPFlag = 0;  //EIP618217 [USI][Lenovo-AIO][M90a-2] New I5/I7 CPU detect power adaptor function test fail.>>+ 
    
    //In TSE MODE, Post error info will be shown in ShowPostErrorMessage()
    if( !GetSetupModeSelect() ) return ; 
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] EsaShowPostErrorMessage Entry \n"));
    
    BootMode = GetBootMode();
    if(BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE) return;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    //signal call back event that some errors need to be detected here
    LEMEfiLibNamedEventSignal(&gLEMPostErrorDetectGuid); 
    
    //Init
    gBS->AllocatePool(EfiBootServicesData, sizeof( POSTMENU_TEMPLATE ) * MAX_POST_ERROR_COUNT, &PreItems);
    gBS->SetMem(PreItems, sizeof( POSTMENU_TEMPLATE ) * MAX_POST_ERROR_COUNT, 0); 
        
    Status = pBS->LocateProtocol(
            &gEfiPostErrorMessageProtocolGuid,
            NULL,
            &mPostErrorMessage
            );
    if (EFI_ERROR(Status)) goto Exit;
    
    //Get error messages
    ErrorMessage = mPostErrorMessage->ErrorMessageHeader;
    while(ErrorMessage->NextError != NULL) {
        if((ErrorMessage->ErrorNumber != 0x0000) && 
            (ErrorMessage->ErrorNumber != 0xffff) && 
            (ErrorMessage->ErrorString != NULL)) {
                //Get the total error count
                TotalErrorCount++;
                                    
                PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, ErrorMessage->ErrorString ); 
                PreItems[ItemCount].Callback = (VOID*)NULL ;
                PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
                PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
                ItemCount ++;
                
                switch (ErrorMessage->ErrorLevel)  {
                    case FatalLevel :
                        FatalErrorCount++;
                        if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                        break;
                        
                    case SeriousLevel :
                        SeriousErrorCount++; 
                        if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                        break;
                        
                    case MinorLevel :
                        MinorErrorCount++; 
                        if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                        break;
                        
                    default ://eg: Error 00CE
                        if(ErrorMessage->BeepAndDelay) BeepAndDelay = TRUE;
                        break;  
                }
        }
        if( ErrorMessage->ErrorNumber == 0x8997 ) Error8997Presence = TRUE;
        if( ErrorMessage->ErrorNumber == 0x00AA ) Error00AAPresence = TRUE;
        if( ErrorMessage->ErrorNumber == 0x1803 ) ADPFlag = TRUE; //EIP618217 [USI][Lenovo-AIO][M90a-2] New I5/I7 CPU detect power adaptor function test fail.>>+ 
        ErrorMessage = ErrorMessage->NextError;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] TotalErrorCount: %x \n",TotalErrorCount));
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] FatalErrorCount: %x ,SeriousErrorCount: %x ,MinorErrorCount: %x \n",
                                       FatalErrorCount,SeriousErrorCount,MinorErrorCount)); 
    
    if( FatalErrorCount || SeriousErrorCount || MinorErrorCount ) ErrorPresent = TRUE;
    
    //Check is MFG mode!?
    POST_FLAG_READ_MARCO(PostFlagProtocol,ManufactureMode, sizeof(UINT8),&ManufactureMode);    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  HandleErrorMessageHotkey manufacture mode is %x \n",ManufactureMode));
//LEM_D20150921_FL_PostScreen Start
#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT      
   if ( ManufactureMode || (TotalErrorCount != 0) || PostTABKeyPressed ) {
        if(gQuietBoot) {
			gQuietBoot = FALSE;
        	CleanUpLogo();
		}else
		    LemPostErrorMessageDone = TRUE;
    }else{
        LemPostErrorMessageDone = TRUE;
        goto Exit;
    }
#endif   
    
    //Lenovo Desktop POST Error Specification
    //When error happens, BIOS should beep 4 times and each beep's duration is 1s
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
    
    //Setup hot keys
    PreItems[HotKeyIndex].Key.Key.ScanCode = SCAN_F1;
    PreItems[HotKeyIndex].Key.Key.UnicodeChar = 0 ;
    PreItems[HotKeyIndex].Key.KeyShiftState = 0 ;
    HotKeyIndex++;
    LEMHotKeyActiveFlag |= BIT1;//F1HotKeyActive = 1
//EIP618217 [USI][Lenovo-AIO][M90a-2] New I5/I7 CPU detect power adaptor function test fail.>>* 
    //if( ManufactureMode ){
    if( ManufactureMode  || (!ErrorPresent && !gQuietBoot)){
//EIP618217 [USI][Lenovo-AIO][M90a-2] New I5/I7 CPU detect power adaptor function test fail.<<*         
        Selection = 4;
        HelpToken = STRING_TOKEN(STR_POST_ERROR_F1F12_STRING);
        PreItems[HotKeyIndex].Key.Key.ScanCode = SCAN_F12; // Display Boot Menu
        PreItems[HotKeyIndex].Key.Key.UnicodeChar = 0 ;
        PreItems[HotKeyIndex].Key.KeyShiftState = 0 ;
        LEMHotKeyActiveFlag |= BIT12;//F12HotKeyActive = 1;
        HotKeyIndex++;
    }
    else if(FatalErrorCount){//Exist fatal error, could enter Setup and F10 Diagnostics
        Selection = 5;
        HelpToken = STRING_TOKEN(STR_POST_ERROR_F1_STRING);
    } 
    else if(SeriousErrorCount){ 
        Selection = 5;
        HelpToken = STRING_TOKEN(STR_POST_ERROR_F1F2_STRING);
        PreItems[HotKeyIndex].Key.Key.ScanCode = SCAN_F2; // Resume boot,bypass this error
        PreItems[HotKeyIndex].Key.Key.UnicodeChar = 0 ;
        PreItems[HotKeyIndex].Key.KeyShiftState = 0 ;
        HotKeyIndex++;
    }
    else if(MinorErrorCount){
        Selection = 4;
        HelpToken = STRING_TOKEN(STR_POST_ERROR_F1F2_STRING);
        PreItems[HotKeyIndex].Key.Key.ScanCode = SCAN_F2; 
        PreItems[HotKeyIndex].Key.Key.UnicodeChar = 0 ;
        PreItems[HotKeyIndex].Key.KeyShiftState = 0 ;
        HotKeyIndex++;
    }
    else{
        return ; //if no error occur
    }

    Status = InitEsaTseInterfaces ();
    if (EFI_ERROR(Status)) goto Exit;
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] InitEsaTse Status = %r, HandleAddr = %x\n",Status,gHiiHandle));
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Selection is %x \n",Selection));
    
    if(HotKeyIndex > ItemCount) ItemCount = HotKeyIndex;
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    if(PostFlagProtocol) LEMHotKeyActive(PostFlagProtocol, LEMHotKeyActiveFlag);
    
    TitleToken = STRING_TOKEN(STR_POST_ERROR_TITLE_STRING);
    Status = gEsaInterfaceForTSE->DisplayPostMenu (
                gHiiHandle,
                TitleToken, 
                HelpToken,
                PreItems,
                ItemCount,
                &Selection
            );              
    
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
    if(PreItems[Selection].Key.Key.ScanCode == SCAN_F2)
    {
        LEMClearPostError0199Function();
    }
#endif
    
    //Allow hot keys
    if(PostFlagProtocol) LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
Exit:
    MemFreePointer((VOID**)&PreItems);

    OverrideLenovoGamingFunctionProtocol();
    
    return ;
}


