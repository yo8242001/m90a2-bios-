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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintSystemPasswordChecking\FingerPrintLinkSystemPasswordUI.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintSystemPasswordChecking\FingerPrintLinkSystemPasswordUI.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FingerPrintLinkSystemPasswordUI.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\SimpleTextOut.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\FingerPrintPBAProtocol.h>
#include <Protocol\LEMErrorMessage.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define  SYSTEM_USER_PASSWORD    0
#define  SYSTEM_ADMIN_PASSWORD   1

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINTN  gMaxX = 0, gMaxY = 0;
static UINT32 OriginalScreenMode = 0;

AMI_EFIKEYCODE_PROTOCOL               *pKeyCodeProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol = NULL;

extern LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  PrepareConsoleOut
    Description:   
    
    @param[in] 
    
    @retval EFI_STATUS
**/
static 
EFI_STATUS
PrepareConsoles()
{
    EFI_STATUS   Status = EFI_SUCCESS;
    INT32        i;
    LEM_POST_FLAG_PROTOCOL   *PostFlagProtocol = NULL;
    
    Status = pST->ConOut->Reset( pST->ConOut, FALSE );
    
    OriginalScreenMode = pST->ConOut->Mode->Mode;
    for ( i = 0; i < pST->ConOut->Mode->MaxMode; i++ ){
        Status = pST->ConOut->QueryMode( pST->ConOut, i, &gMaxX, &gMaxY );
        if(EFI_ERROR(Status)) continue;
        
        if( (gMaxX == LEM_POST_TEXT_RESOLUTION_X)  && (gMaxY==LEM_POST_TEXT_RESOLUTION_Y)){
            pST->ConOut->SetMode( pST->ConOut, i );
            break;
        }
    }
    
    // if do not find the screen resolution we want, use the current screen mode
    if(i == pST->ConOut->Mode->MaxMode){
        pST->ConOut->QueryMode(pST->ConOut,pST->ConOut->Mode->Mode, &gMaxX, &gMaxY);
    }

    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:  ClearScreenContent
    Description:   
    
    @param[in] 
    
    @retval  
**/
static
VOID ClearScreenContent()
{
    UINTN  ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
   
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
 }
 
/**
    Procedure:  RestoreScreenMode
    Description:   
    
    @param[in] 
    
    @retval  EFI_STATUS
**/
static
EFI_STATUS
RestoreScreenMode()
{
    pST->ConOut->SetMode( pST->ConOut, OriginalScreenMode );
    return EFI_SUCCESS;
}
 
/**
    Procedure:  WaitForOneKey
    Description:   
    
    @param[in] AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol,        
    @param[in] AMI_EFI_KEY_DATA          *AmiKey       
    
    @retval   
**/
static VOID WaitForOneKey(
  AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol,        
  AMI_EFI_KEY_DATA          *AmiKey
  )
{
    EFI_STATUS Status;

    if ( pKeyCodeProtocol != NULL )
    {
        while(TRUE)
        {
            Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, AmiKey );
            if(! EFI_ERROR( Status )) break;   
        }
    }
}
 
/**
    Procedure:  LogHddSecurityError
    Description:   
    
    @param[in] 
    
    @retval   
**/
static
VOID LogSystemSecurityError()
{
    UINT8   SysPwdInvalidError = 1;

    pRS->SetVariable(L"SysPwdInvalidError",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(UINT8),
                     &SysPwdInvalidError
                     );
}
 
/**
    Procedure:  DrawMaxInputErrorExceed
    Description:   
    
    @param[in] 
    
    @retval   
**/
static
VOID DrawMaxInputErrorExceed()
{
    pST->ConOut->ClearScreen (pST->ConOut);
    pST->ConOut->SetCursorPosition( pST->ConOut, 0, 2 );
    pST->ConOut->OutputString (pST->ConOut, L" Password check failed\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" Fatal Error... System Halted");
}
 
/**
    Procedure:  DrawMaskedPasswordString
    Description:   
    
    @param[in] UINTN  X,
    @param[in] UINTN  Y,
    @param[in] UINTN  StrLen
    
    @retval   
**/
static
VOID DrawMaskedPasswordString(
  IN UINTN  X,
  IN UINTN  Y,
  IN UINTN  StrLen        
)
{
    CHAR16   *ScreenOutputString = NULL;
    CHAR16   *ClearString = NULL;
    UINTN    i;
    
    pBS->AllocatePool(EfiBootServicesData, (StrLen+1)*sizeof(CHAR16), &ScreenOutputString);
    if(!ScreenOutputString) return;
    MemSet((VOID*)ScreenOutputString , (StrLen+1)*sizeof(CHAR16) , 0x00);
    
    pBS->AllocatePool(EfiBootServicesData, gMaxX*sizeof(CHAR16), &ClearString);
    if(!ClearString) return;
    MemSet((VOID*)ClearString , gMaxX*sizeof(CHAR16) , 0x00);    
    
    for(i=0; i<StrLen; i++){
        ScreenOutputString[i] = 0x2591; //display a masked symbols
    }
    
    for(i=0; i<gMaxX-1; i++){
        ClearString[i] = L' ';  //display blanks to clear screen
    }
    
    // clear this line
    pST->ConOut->SetCursorPosition( pST->ConOut, X, Y );
    pST->ConOut->OutputString (pST->ConOut, ClearString);
    
    // output 
    pST->ConOut->SetCursorPosition( pST->ConOut, X, Y );
    pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
    
    pBS->FreePool(ClearString);
    pBS->FreePool(ScreenOutputString);
}
 
/**
    Procedure:  PasswordValidationSaveToFP
    Description:   
    
    @param[in] LEM_PASSWORD_STORE_PROTOCOL   *this,
    @param[in] CHAR16   *InputString,
    @param[in] UINT8    AdminOrUser
    
    @retval   BOOLEAN
**/
BOOLEAN PasswordValidationSaveToFP(
 IN LEM_PASSWORD_STORE_PROTOCOL   *this,
 IN CHAR16   *InputString,
 IN UINT8    AdminOrUser
){

    EFI_STATUS    Status;
    BOOLEAN       IsVerifyPass = FALSE; 
    UINTN         VariableSize = 0;
    UINT8         EncodedBuffer[LEM_PASSWORD_LENGTH];
    AMITSESETUP   AMITSESetupVar;
    LEM_FINGER_PRINT_PROTOCOL     *FingerPrintProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL   *LemPasswordStoreProtocol = NULL;

    Status = pBS->LocateProtocol(&gLEMFingerPrintProtocolGuid,NULL, &FingerPrintProtocol);
    if(EFI_ERROR(Status))  return FALSE;

    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return FALSE;
    
    if(InputString[0] != 0x00)  // input string is valid
    { 
        MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
        
        // Hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPapPopEncode(
                            (CHAR16*)InputString,
                            Wcslen(InputString)*sizeof(CHAR16),
                            EncodedBuffer,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return FALSE; 
        
        // compare encode buffer
        if(AdminOrUser == SYSTEM_ADMIN_PASSWORD ) {
            if(!MemCmp((VOID*)EncodedBuffer , (VOID*)AMITSESetupVar.AdminPassword , LEM_PASSWORD_LENGTH)) {
                IsVerifyPass = TRUE;

                // save it to FingerPrint device
                Status = FingerPrintProtocol->SavePasswordToFingerPrint(SUPERVISOR_PASSWORD_ID, LEM_PASSWORD_LENGTH, EncodedBuffer);
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]SavePAPToFingerPrint=%r\n",Status ));
                
                // PAP match, save it.
                if(LemPasswordStoreProtocol!=NULL){
                    LemPasswordStoreProtocol->SaveSystemPAP( LEM_PASSWORD_LENGTH, (VOID*)EncodedBuffer);
                }
            }
        }
        else if(AdminOrUser == SYSTEM_USER_PASSWORD){
            if(!MemCmp((VOID*)EncodedBuffer , (VOID*)AMITSESetupVar.UserPassword , LEM_PASSWORD_LENGTH)) {
                IsVerifyPass = TRUE;

                // save it to FingerPrint device
                Status = FingerPrintProtocol->SavePasswordToFingerPrint(POWER_ON_PASSWORD_ID, LEM_PASSWORD_LENGTH, EncodedBuffer);
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL]SavePOPToFingerPrint=%r\n",Status ));
                
                // POP match, save it.
                if(LemPasswordStoreProtocol!=NULL){
                    LemPasswordStoreProtocol->SaveSystemPOP( LEM_PASSWORD_LENGTH, (VOID*)EncodedBuffer);
                }
            }
        }
        
        // clear encoded buffer
        MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
    }
    
    return IsVerifyPass;
}
 
/**
    Procedure:  DrawPasswordIncorrect
    Description:   
    
    @param[in]BOOLEAN DrawString     
    
    @retval    
**/
VOID DrawPasswordIncorrect(
 IN  BOOLEAN DrawString        
)
{
    pST->ConOut->SetCursorPosition( pST->ConOut, 0, 2 );
    
    if(DrawString){
        pST->ConOut->OutputString (pST->ConOut, L" Password Incorrect.  Try again.\n\r");
    } else{
        pST->ConOut->OutputString (pST->ConOut, L"                                    ");
    }
}

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
 
/**
    Procedure:  LEMClearPostError0199Function
    Description:  Lenovo Desktop POST Error Specification 
                  When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
                  password in the POST ,then this error should be cleared at next boot
     
    @param[in]
    
    @retval    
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

	mLemPostF2AndCorrectPassClear0199->LEMCorrectPasswordInput();
	mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

	return;
}
#endif
 
/**
    Procedure:  FingerPrintLinkUserPassword
    Description: 
    
    @param[in]
    
    @retval    
**/
VOID FingerPrintLinkUserPassword(){
    EFI_STATUS  Status;
    CHAR16      *InputStr = NULL;
    CHAR16      *StringTail = NULL;
    CHAR8       InputCount = 0;
    BOOLEAN     IsPasswordValid = FALSE;
    UINTN       InputStringSize =  SETUP_PASSWORD_LENGTH * sizeof(CHAR16); 
    AMI_EFI_KEY_DATA    AmiKey;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL *gLEMPasswordStoreProtocol = NULL;
    
    ClearScreenContent();
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    pST->ConOut->SetCursorPosition( pST->ConOut, 0, 3 );
    pST->ConOut->OutputString (pST->ConOut, L" Fingerprint reader has an either incorrect or\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" missing Power-on Password.\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" Type the Power-on Password followed by the <Enter> key.\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" If you do not know the Power-on Password,\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" press the <Enter> key.\n\n\r ");
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(CHAR16)+InputStringSize ,  &InputStr); 
    if(EFI_ERROR(Status)) return;
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00); 
    StringTail = InputStr;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    LEMHotKeyInactive(PostFlagProtocol);
    
    do {
        WaitForOneKey(pKeyCodeProtocol, &AmiKey);
        //LEM_DEBUG (( DEBUG_VERBOSE, "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x\n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));
        
        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
        {
            InputCount++;
            if(*InputStr != 0x00){
                IsPasswordValid = PasswordValidationSaveToFP(gLEMPasswordStoreProtocol,InputStr, SYSTEM_USER_PASSWORD);
                if(IsPasswordValid) break;
                
                if(InputCount >= 3 ){
                    LogSystemSecurityError();
                    DrawMaxInputErrorExceed();
                    pBS->RaiseTPL( TPL_HIGH_LEVEL );
                    while(1);
                    EFI_DEADLOOP();
                }
                
                DrawPasswordIncorrect(TRUE);
            }
            else
            {
                break;
            }
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
            StringTail = InputStr;
        }
        else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) )
        {
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
            StringTail = InputStr;
            
            break;
        }
        //EIP273591 >>>
        else if ( ( AmiKey.KeyState.KeyShiftState & ( RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED ) &&
                    AmiKey.KeyState.KeyShiftState & ( RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED ) &&
                    AmiKey.Key.ScanCode == EFI_SCAN_DEL ) )
        {
            pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
			EFI_DEADLOOP();
        }
        //EIP273591 <<<
        else
        {
            if(AmiKey.Key.UnicodeChar == CHAR_BACKSPACE){
                if( StringTail > InputStr){
                    StringTail--;
                }
                *StringTail = 0x00;
            }
            else if(AmiKey.Key.UnicodeChar != 0){  // Key.UnicodeChar > 0x20
                if( Wcslen(InputStr)< SETUP_PASSWORD_LENGTH){   //MAX input length
                    *StringTail = AmiKey.Key.UnicodeChar;
                    StringTail++;
                }
            }
            
            // draw the masked password symbol
            DrawPasswordIncorrect(FALSE);
            DrawMaskedPasswordString( 2, 9 , Wcslen(InputStr));
        }
    }while(TRUE);
    
    ClearScreenContent();
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
    pBS->FreePool(InputStr);
    
    if(IsPasswordValid){
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
    	LEMClearPostError0199Function();
#endif
    }
}
 
/**
    Procedure:  FingerPrintLinkAdminPassword
    Description: 
    
    @param[in]
    
    @retval    
**/
VOID FingerPrintLinkAdminPassword(){
    EFI_STATUS  Status;
    CHAR16      *InputStr = NULL;
    CHAR16      *StringTail = NULL;
    CHAR8       InputCount = 0;
    BOOLEAN     IsPasswordValid = FALSE;
    UINTN       InputStringSize =  SETUP_PASSWORD_LENGTH * sizeof(CHAR16); 
    AMI_EFI_KEY_DATA    AmiKey;
    LEM_PASSWORD_STORE_PROTOCOL *gLEMPasswordStoreProtocol = NULL;

    ClearScreenContent();
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    pST->ConOut->SetCursorPosition( pST->ConOut, 0, 3 );
    pST->ConOut->OutputString (pST->ConOut, L" Fingerprint reader has an either incorrect or\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" missing Administrator Password.\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" Type the Administrator Password followed by the\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" <Enter> key. If you do not know the Administrator Password\n\r");
    pST->ConOut->OutputString (pST->ConOut, L" press the <Enter> key.\n\n\r ");    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(CHAR16)+InputStringSize ,  &InputStr); 
    if(EFI_ERROR(Status)) return;
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00); 
    StringTail = InputStr;
    
    do {
        WaitForOneKey(pKeyCodeProtocol, &AmiKey);
        //LEM_DEBUG (( DEBUG_VERBOSE, "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x\n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));
        
        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
        {
            InputCount++;
            if(*InputStr != 0x00){
                IsPasswordValid = PasswordValidationSaveToFP(gLEMPasswordStoreProtocol,InputStr, SYSTEM_ADMIN_PASSWORD);
                if(IsPasswordValid) break;
                
                if(InputCount >= 3 ){
                    LogSystemSecurityError();
                    DrawMaxInputErrorExceed();
                    pBS->RaiseTPL( TPL_HIGH_LEVEL );
                    while(1);
                    EFI_DEADLOOP();
                }

                DrawPasswordIncorrect(TRUE);
            } 
            else
            {
                break;
            }

            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
            StringTail = InputStr;
        }
        else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) )
        {
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
            StringTail = InputStr;
            
            break;
        }
        //EIP273591 >>>
        else if ( ( AmiKey.KeyState.KeyShiftState & ( RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED ) &&
                    AmiKey.KeyState.KeyShiftState & ( RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED ) &&
                    AmiKey.Key.ScanCode == EFI_SCAN_DEL ) )
        {
            pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
			EFI_DEADLOOP();
        }
        //EIP273591 <<<
        else
        {
            if(AmiKey.Key.UnicodeChar == CHAR_BACKSPACE){
                if( StringTail > InputStr){
                    StringTail--;
                }
                *StringTail = 0x00;
            }
            else if(AmiKey.Key.UnicodeChar != 0){  // Key.UnicodeChar > 0x20
                if( Wcslen(InputStr)< SETUP_PASSWORD_LENGTH){   //MAX input length
                    *StringTail = AmiKey.Key.UnicodeChar;
                    StringTail++;
                }
            }
            
            // draw the masked password symbol
            DrawPasswordIncorrect(FALSE);
            DrawMaskedPasswordString( 2, 9 , Wcslen(InputStr));
        }
    }while(TRUE);
    
    ClearScreenContent();
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+InputStringSize , 0x00);
    pBS->FreePool(InputStr);
    
    if(IsPasswordValid){
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
    	LEMClearPostError0199Function();
#endif
    }
}
 
/**
    Procedure:  LinkSystemPasswordUI
    Description: check if need to Link System password , if yes, prompt UI.
    
    @param[in]
    
    @retval    EFI_STATUS
**/
EFI_STATUS 
LinkSystemPasswordUI()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VariableSize = 0;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH];
    BOOLEAN       HavePOP = FALSE;
    BOOLEAN       HavePAP = FALSE;
    BOOLEAN       RequireLinkPAP = FALSE;
    BOOLEAN       RequireLinkPOP = FALSE;
    AMITSESETUP   AMITSESetupVar;
    LEM_PASSWORD_STORE_PROTOCOL   *LemPasswordStoreProtocol = NULL;
//LEM_D20140703_CZ_FPPAPUnlockPOP Start
    BOOLEAN       PAPStored = FALSE;
//LEM_D20140703_CZ_FPPAPUnlockPOP End  
    
    // if already run , do not run it again
    if(gFingerPrintProtocol->FPLinkSTPRunCount > 0){
        return EFI_ALREADY_STARTED;
    }
    
    gFingerPrintProtocol->FPLinkSTPRunCount++;
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return Status;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePOP = TRUE;
    if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) HavePAP = TRUE;
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol);
    
    if(HavePAP)
    {
        // check Finger print PAP with AMITSESetupVar.AdminPassword
        RequireLinkPAP = TRUE;
        if( gFingerPrintProtocol->SuervisorPasswordLength == LEM_PASSWORD_LENGTH \
              && !MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)gFingerPrintProtocol->SuervisorPassword, LEM_PASSWORD_LENGTH ))
        {
            RequireLinkPAP = FALSE;
            
            // PAP match, save it.
            if(LemPasswordStoreProtocol!=NULL){
                LemPasswordStoreProtocol->SaveSystemPAP(gFingerPrintProtocol->SuervisorPasswordLength, (VOID*)gFingerPrintProtocol->SuervisorPassword);
            }
//LEM_D20140703_CZ_FPPAPUnlockPOP Start            
            PAPStored = TRUE;
    	    if(HavePOP){
                LemPasswordStoreProtocol->SaveSystemPOP(gFingerPrintProtocol->PowerOnPasswordLength, (VOID*)gFingerPrintProtocol->SuervisorPassword);	
    	    }
//LEM_D20140703_CZ_FPPAPUnlockPOP End  
        }
    }

    if(HavePOP){
        // check Finger print POP with AMITSESetupVar.UserPassword
        RequireLinkPOP = TRUE;
        if( gFingerPrintProtocol->PowerOnPasswordLength == LEM_PASSWORD_LENGTH \
              && !MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)gFingerPrintProtocol->PowerOnPassword, LEM_PASSWORD_LENGTH ))
        {
            RequireLinkPOP = FALSE;
            
            // POP match, save it.
            if(LemPasswordStoreProtocol!=NULL){
                LemPasswordStoreProtocol->SaveSystemPOP(gFingerPrintProtocol->PowerOnPasswordLength, (VOID*)gFingerPrintProtocol->PowerOnPassword);
            }
        }
    }
//LEM_D20140703_CZ_FPPAPUnlockPOP Start
    if(PAPStored) return Status;
//LEM_D20140703_CZ_FPPAPUnlockPOP End
    if(!RequireLinkPOP && !RequireLinkPAP) return Status;
    
    PrepareConsoles();

    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    if(RequireLinkPOP) FingerPrintLinkUserPassword();
    if(RequireLinkPAP) FingerPrintLinkAdminPassword();
    
    RestoreScreenMode();
    
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
