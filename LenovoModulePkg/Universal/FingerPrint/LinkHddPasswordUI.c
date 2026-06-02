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
// $Header:\LenovoPkg\Universal\FingerPrint\FingerPrintPasswordChecking\LinkHddPasswordUI.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\FingerPrintPasswordChecking\LinkHddPasswordUI.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LinkHddPasswordUI.c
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
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\SimpleTextOut.h>
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <LEMHddSecurity.h>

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
static BOOLEAN  gScreenInit = FALSE;

extern LEM_FINGER_PRINT_PROTOCOL   *gFingerPrintProtocol;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  PrepareConsoleOut
    Description: 
    
    @param[in]
    
    @retval    EFI_STATUS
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
    
    @retval EFI_STATUS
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
    
    @param[in]
    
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
VOID LogHddSecurityError()
{
    UINT8   SysPwdInvalidError = 1;

    pRS->SetVariable(L"SysPwdInvalidError",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(UINT8),
                     &SysPwdInvalidError
                     );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]LogHddSecurityError\n"));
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
    
    @param[in]UINTN  X,
    @param[in]UINTN  Y,
    @param[in]UINTN  StrLen   
    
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
    Procedure:  LinkStorageInterfacePasswordUI
    Description: HDP cannot unlocked by password in FingerPrint Device, prompt UI
                 for user input and also do HDP Link function.
    
    @param[in]PASSWORD_POST_STATUS   PostStatus,
    @param[in]UINT8    PrintPort,
    @param[in]UINT8    UnlockwithUICount,
    @param[in]UINT8    MaxInputCount,  
    @param[in][out] UINT32   *BufferSize,
    @param[in][out] UINT8    **Password,
    @param[in][out] UINT8   *HashPolicy  
    
    @retval  EFI_STATUS
**/
EFI_STATUS 
LinkStorageInterfacePasswordUI(
  IN     PASSWORD_POST_STATUS   PostStatus,
  IN     UINT8    PrintPort,
  IN     UINT8    UnlockwithUICount,  // count to call link UI on each hdd , 0 based.
  IN     UINT8    MaxInputCount,      // max count to call link UI on each hdd
  IN OUT UINT32   *BufferSize,        // size in byte of password buffer
  IN OUT UINT8    **Password,         // password buffer pointer
  IN OUT UINT8   *HashPolicy          // password is hashed once / double hashed
)
{
    EFI_STATUS                              Status = EFI_UNSUPPORTED;
    CHAR16                                  ScreenOutputString[100];
    CHAR16                                  *InputStr = NULL;
    CHAR16                                  *StringTail = NULL;
    UINTN                                   size = 0;
    UINT8                                   SingleHashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8                                   *OutBuffer = NULL;  
    UINTN                                   MaxInputSize = HDD_SETUP_PASSWORD_LENGTH * sizeof(CHAR16);
    AMI_EFI_KEY_DATA                        AmiKey;
    AMI_EFIKEYCODE_PROTOCOL                 *pKeyCodeProtocol = NULL;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *PasswordEncodeProtocol = NULL;
    LEM_POST_FLAG_PROTOCOL                  *PostFlagProtocol = NULL;
    
    
    if(!( PostStatus == PASSWORD_POST_STATUS_POST_HDP ||
          PostStatus == PASSWORD_POST_STATUS_POST_NVMEP )
      )
        return EFI_INVALID_PARAMETER;
    
    gFingerPrintProtocol->FPLinkHDPRunCount++;
    
    if(!gScreenInit){
        PrepareConsoles();
    }
    
    ClearScreenContent();
    
    // check input count 
    if(UnlockwithUICount >= MaxInputCount){
        LogHddSecurityError();
        DrawMaxInputErrorExceed();
        pBS->RaiseTPL( TPL_HIGH_LEVEL );
        while(1);
        EFI_DEADLOOP();
    }
    
    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(CHAR16)+MaxInputSize ,  &InputStr); 
    if(EFI_ERROR(Status)) return Status;
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
    MemSet( (VOID*)ScreenOutputString , sizeof(ScreenOutputString), 0x00 );
    StringTail = InputStr;
    
    *HashPolicy = PASSWORD_NO_HASHED;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    LEMHotKeyInactive(PostFlagProtocol);
    
    //
    // output screen
    //
    if(UnlockwithUICount>0){
        pST->ConOut->SetCursorPosition( pST->ConOut, 0, 2 );
        pST->ConOut->OutputString (pST->ConOut, L" Password Incorrect.  Try again.\n\r");
    }
    pST->ConOut->SetCursorPosition( pST->ConOut, 0, 3 );
    pST->ConOut->OutputString (pST->ConOut, L" Fingerprint reader has an either incorrect or\n\r");
    
    if(PostStatus == PASSWORD_POST_STATUS_POST_HDP)
        Swprintf(ScreenOutputString, L" missing Hard Disk Password for SATA Drive: %d \n\r", PrintPort);
    if(PostStatus == PASSWORD_POST_STATUS_POST_NVMEP)
        Swprintf(ScreenOutputString, L" missing M.2 SSD Password for M.2 Drive: %d \n\r", PrintPort);

    pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
    if(PostStatus == PASSWORD_POST_STATUS_POST_HDP)
    {
        pST->ConOut->OutputString (pST->ConOut, L" Type the Hard Disk Password followed by the\n\r");
        pST->ConOut->OutputString (pST->ConOut, L" <Enter> key. If you do not know the Hard Disk Password\n\r");
    }
    if(PostStatus == PASSWORD_POST_STATUS_POST_NVMEP)
    {
        pST->ConOut->OutputString (pST->ConOut, L" Type the M.2 SSD Password followed by the\n\r");
        pST->ConOut->OutputString (pST->ConOut, L" <Enter> key. If you do not know the M.2 SSD Password\n\r");
    }
    pST->ConOut->OutputString (pST->ConOut, L" press the <Enter> key.\n\n\r ");
    
    do 
    {
        
        WaitForOneKey(pKeyCodeProtocol, &AmiKey);
        //LEM_DEBUG (( DEBUG_VERBOSE, "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x\n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));
        
        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
        {
            break;
        }
        else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) )
        {
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
            Status = EFI_UNSUPPORTED;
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
                if( Wcslen(InputStr)< HDD_SETUP_PASSWORD_LENGTH){   //MAX input length is 64 
                    *StringTail = AmiKey.Key.UnicodeChar;
                    StringTail++;
                }
            }
            
            DrawMaskedPasswordString( 2, 9 , Wcslen(InputStr));
        }
    }while(TRUE);

    ClearScreenContent();
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
    
    LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    
    if(*InputStr != 0x00)  // input string is valid
    { 
        MemSet((UINT8*)SingleHashedBuffer, sizeof(SingleHashedBuffer), 0x00);
        
        // 1.Hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)InputStr,
                            Wcslen(InputStr)*sizeof(CHAR16),
                            SingleHashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        
        Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &OutBuffer); 
        if(!EFI_ERROR(Status)){
            MemSet(OutBuffer, VALID_HASH_RESULT_LENGTH ,0x00);
            MemCpy(OutBuffer, (VOID*)SingleHashedBuffer,  VALID_HASH_RESULT_LENGTH); 
        }
        // out the double hashed buffer
        *BufferSize = LEM_PASSWORD_LENGTH;    //VALID_HASH_RESULT_LENGTH;
        *Password = OutBuffer;
        *HashPolicy = PASSWORD_SINGLE_HASHED;
        Status = EFI_SUCCESS;
    }
    else
    { 
        // if input string is invalid or esc or just press enter key
        Status = EFI_UNSUPPORTED;
        *BufferSize = 0;
        *Password = NULL;
    }
    
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
    pBS->FreePool(InputStr);
    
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
