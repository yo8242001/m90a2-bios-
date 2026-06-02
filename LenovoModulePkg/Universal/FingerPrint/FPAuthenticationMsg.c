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
// $Header:\LenovoPkg\Universal\FingerPrint\FPAuthenticationMsg.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FPAuthenticationMsg.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: FPAuthenticationMsg.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINTN  gMaxX = 0, gMaxY = 0;
static UINT32 OriginalScreenMode = 0;
extern LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol;
extern FINGER_PRINT_PBA_PROTOCOL   *gFingerPrintPBAProtocol;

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
    UINTN        ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    LEM_POST_FLAG_PROTOCOL    *PostFlagProtocol = NULL;
    AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol = NULL;

    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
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
    
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );

    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
    
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:  RestoreScreenMode
    Description:   
    
    @param[in]
    
    @retval EFI_STATUS
**/
static 
EFI_STATUS
RestoreScreenMode()
{
    pST->ConOut->SetAttribute( pST->ConOut, EFI_BACKGROUND_BLACK | EFI_WHITE);
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    pST->ConOut->SetMode( pST->ConOut, OriginalScreenMode );
    return EFI_SUCCESS;
}
 
/**
    Procedure:  SingleNumToUnicode
    Description:   
    
    @param[in]UINT8 Number
    
    @retval EFI_STATUS
**/
CHAR16 SingleNumToUnicode(
  IN UINT8 Number
  )
{
    CHAR16 StrNum = L'0';
    
    if(Number>9) return StrNum; 
    
    StrNum += Number;
    
    return StrNum;
}
 
/**
    Procedure:  FingerprintCallBackHandle
    Description:   
    
    @param[in]AMI_EFI_KEY_DATA    AmiKey
    
    @retval 
**/
VOID FingerprintCallBackHandle(
  IN AMI_EFI_KEY_DATA    AmiKey
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    BOOLEAN                 FingerPrintMessageNotShow = FALSE;
    UINT8                   LEMEnterSetup = 0;
    
    if(( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == SCAN_F1 )) {
        // F1 to enter BIOS Setup Utility to set passwords
        Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
        if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return;
        
        // set the POST flag for EnterSetup
        LEMEnterSetup = LEM_ENTER_SETUP_FLAG_VALUE;
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMEnterSetup, sizeof(UINT8),&LEMEnterSetup);
        
        //if require to enter setup, we should do a REQ_CLEAR_AUTHENTICATE for next cold boot
        Status = gFingerPrintPBAProtocol->Deactivate (gFingerPrintPBAProtocol);
        
        return;
    }
    else if(( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == SCAN_F3 )) {
        // F3 to not show this message again and continue
        // set NV variable "FPNOMSG" to record it 
        FingerPrintMessageNotShow = TRUE;
        Status = pRS->SetVariable(L"FPNOMSG",
                              &gLenovoGlobalVariableGuid ,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              sizeof(UINT8),
                              &FingerPrintMessageNotShow);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]FingerPrintMessageNotShow=%x\n", FingerPrintMessageNotShow));
        
        return;
    }
    else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) ){
        // ESC to continue
        return;
    }
}
 
/**
    Procedure:  DrawStrings
    Description:   
    
    @param[in]UINTN  X,
    @param[in]UINTN  ,
    @param[in]CHAR16 *Str
    
    @retval 
**/
VOID DrawStrings(
  IN UINTN  X,
  IN UINTN  Y,
  IN CHAR16 *Str
  )
{
    // print lines
    pST->ConOut->SetCursorPosition( pST->ConOut, X, Y);  
    pST->ConOut->OutputString( pST->ConOut, Str);
}
 
/**
    Procedure:  DrawAuthenticationMessageUI
    Description:   
    
    @param[in] 
    
    @retval 
**/
VOID
DrawAuthenticationMessageUI()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    CHAR16      Message0[]      = L"|-------------------------------------------------------|";     
    CHAR16      Message1[]      = L"|              Fingerprint Authentication               |"; 
    CHAR16      Message2[]      = L"|-------------------------------------------------------|"; 
    CHAR16      Message3[]      = L"| Fingerprint reader has been set up to support         |";
    CHAR16      Message4[]      = L"| BIOS passwords but no BIOS passwords are set.         |";
    CHAR16      Message5[]      = L"| Press one of the following keys to continue:          |";
    CHAR16      Message6[]      = L"|                                                       |";
    CHAR16      Message7[]      = L"|   F1 to enter BIOS Setup Utility to set passwords     |";
    CHAR16      Message8[]      = L"|   F3 to not show this message again and continue      |";
    CHAR16      Message9[]      = L"|   ESC to continue                                     |";
    CHAR16      Message10[]     = L"|                                                       |";
    CHAR16      Message11[]     = L"| Press ENTER to pause ...                              |";
    CHAR16      Message12[]     = L"|                                                       |";
    CHAR16      Message13[]     = L"|_________________________9_____________________________|";
    UINTN       MessageNum = 14;
    BOOLEAN     StopCounting = FALSE;
    BOOLEAN     KeyPressed = FALSE;
    EFI_TIME    FistTime;
    EFI_TIME    SecondTime;
    UINT8       Counter = 9;
    UINTN       StrSize = 0;
    UINTN       i,StrLen = 0;
    UINTN       ColorAttrib = EFI_BACKGROUND_BLUE|EFI_WHITE; 
    UINTN       X =0, Y=0;
    AMI_EFI_KEY_DATA    AmiKey;
    AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol = NULL;
    
    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if(EFI_ERROR(Status)) return;
    
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    
    // get the MAX String Length
    StrSize = sizeof(Message0);
    StrLen = StrSize/sizeof(CHAR16)-1; //-1 for double zero terminal

    X = (gMaxX-StrLen)/2;
    Y = (gMaxY-MessageNum)/2;
    
    for(i=0; i<StrLen; i++){
        Message0[i] = BOXDRAW_HORIZONTAL;
    }
    
    // update header line messages0
    for(i=0; i<StrLen; i++) Message0[i] = BOXDRAW_HORIZONTAL;
    Message0[0] = BOXDRAW_DOWN_RIGHT;
    Message0[StrLen-1] = BOXDRAW_DOWN_LEFT;
    
    // update message2
    for(i=0; i<StrLen;i++) Message2[i] = BOXDRAW_HORIZONTAL;
    
    // update messages
    Message1[0] = BOXDRAW_VERTICAL;
    Message2[0] = BOXDRAW_VERTICAL;
    Message3[0] = BOXDRAW_VERTICAL;
    Message4[0] = BOXDRAW_VERTICAL;
    Message5[0] = BOXDRAW_VERTICAL;
    Message6[0] = BOXDRAW_VERTICAL;
    Message7[0] = BOXDRAW_VERTICAL;
    Message8[0] = BOXDRAW_VERTICAL;
    Message9[0] = BOXDRAW_VERTICAL;
    Message10[0] = BOXDRAW_VERTICAL;
    Message11[0] = BOXDRAW_VERTICAL;
    Message12[0] = BOXDRAW_VERTICAL;
    Message1[StrLen-1] = BOXDRAW_VERTICAL;
    Message2[StrLen-1] = BOXDRAW_VERTICAL;    
    Message3[StrLen-1] = BOXDRAW_VERTICAL;    
    Message4[StrLen-1] = BOXDRAW_VERTICAL;    
    Message5[StrLen-1] = BOXDRAW_VERTICAL;    
    Message6[StrLen-1] = BOXDRAW_VERTICAL;    
    Message7[StrLen-1] = BOXDRAW_VERTICAL;    
    Message8[StrLen-1] = BOXDRAW_VERTICAL;    
    Message9[StrLen-1] = BOXDRAW_VERTICAL;    
    Message10[StrLen-1] = BOXDRAW_VERTICAL;    
    Message11[StrLen-1] = BOXDRAW_VERTICAL;    
    Message12[StrLen-1] = BOXDRAW_VERTICAL;    
    
    // update bottom messages13
    for(i=0; i<StrLen; i++) Message13[i] = BOXDRAW_HORIZONTAL;
    Message13[0] = BOXDRAW_UP_RIGHT;
    Message13[StrLen-1] = BOXDRAW_UP_LEFT;
    
    
    DrawStrings(X, Y+0 , Message0 );
    DrawStrings(X, Y+1 , Message1 );
    DrawStrings(X, Y+2 , Message2 );
    DrawStrings(X, Y+3 , Message3 );
    DrawStrings(X, Y+4 , Message4 );
    DrawStrings(X, Y+5 , Message5 );
    DrawStrings(X, Y+6 , Message6 );
    DrawStrings(X, Y+7 , Message7 );
    DrawStrings(X, Y+8 , Message8 );
    DrawStrings(X, Y+9 , Message9 );
    DrawStrings(X, Y+10, Message10);
    DrawStrings(X, Y+11, Message11);
    DrawStrings(X, Y+12, Message12);
    

    // update bottom messages13 counter string
    Counter = 9;
    Message13[StrLen/2] = SingleNumToUnicode(Counter);
    DrawStrings(X, Y+13, Message13);
    
    pRS->GetTime (&FistTime, NULL);
    do {
        Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, &AmiKey);
        //LEM_DEBUG (( DEBUG_VERBOSE, "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x\n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));

        if(! EFI_ERROR( Status )){
            if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN){
                StopCounting = ~StopCounting;
                pRS->GetTime (&FistTime, NULL);
            }
            else if(( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == SCAN_F1 )) {
                KeyPressed = TRUE;
                break;
            }
            else if(( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == SCAN_F3 )) {
                KeyPressed = TRUE;
                break;
            }
            else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) ){
                KeyPressed = TRUE;
                break;
            }
        }
        
        pRS->GetTime (&SecondTime, NULL);
        
        if(!StopCounting){
            if(SecondTime.Second != FistTime.Second) {
                Counter--;
                
                Message13[StrLen/2] = SingleNumToUnicode(Counter);
                DrawStrings(X, Y+13, Message13); 
            }
        }
        
        FistTime.Second = SecondTime.Second; 
        
        if(Counter==0) break;
    }while(TRUE);
    
    if(KeyPressed) FingerprintCallBackHandle(AmiKey);
}
 
/**
    Procedure:  DisplayAuthenticationMessage
    Description:   
    
    @param[in] 
    
    @retval EFI_STATUS
**/
EFI_STATUS DisplayAuthenticationMessage()
{
    EFI_STATUS Status = EFI_SUCCESS;   
    
    if(!gFingerPrintProtocol) return EFI_NOT_FOUND;
    
    // record the run count
    gFingerPrintProtocol->DisplayMessageRunCount++;
    
    Status = PrepareConsoles();
    if(EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "[FP]DisplayAuthenticationMessage PrepareConsoles Failed =%r\n",Status ));
        return Status;
    }
    
    DrawAuthenticationMessageUI();
    
    RestoreScreenMode();
    
    return Status;  
}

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
