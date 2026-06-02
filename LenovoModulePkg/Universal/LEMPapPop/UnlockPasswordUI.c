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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <HOB.h>
#include "AmiHobs.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library\HobLib.h>
#include <GenericVar.h>
#include <LEMTseEsa.h>
#include <Library\OEMEMLib.h>
#if defined(LnvBeepLib_SUPPORT) && (LnvBeepLib_SUPPORT == 1)
#include <Library\LnvBeepLib.h>
#endif
#include <Protocol\AmiKeycode.h>
#include <Protocol\SimpleTextOut.h>
#include <Guid/CapsuleVendor.h>
#include <Protocol\LEMKeyboardLayoutProtocol.h>
#include <Library\LEMPOSTErrorLib.h>
#include <Library\BaseMemoryLib.h>
#include "minisetup.h"
#include "AMITSEOem.h"
#include <SysMgmtPsw.h>
#include "PostUnlockPasswordLcl.h"
#include <Setup.h>
#include "AMITSEStrTokens.h"
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define  PASSWORD_MAX_INPUT_COUNT    3

#ifndef POST_PASSWORD_SYSTEM_SECURITY_POWERON
#define POST_PASSWORD_SYSTEM_SECURITY_POWERON      10
#endif
#ifndef POST_PASSWORD_SYSTEM_SECURITY_ADMIN
#define POST_PASSWORD_SYSTEM_SECURITY_ADMIN        11
#endif

EFI_RESET_SYSTEM   OldReset;

extern EFI_GUID     gAmiGlobalVariableGuid;

extern UINTN            CurrentScreenresolutionX, CurrentScreenresolutionY; 
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINTN  gMaxX = 0, gMaxY = 0;
static UINT32 OriginalScreenMode = 0;
static BOOLEAN  gScreenInit = FALSE;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
BOOLEAN CheckIsAllowedPasswordChar(CHAR16 Char);

/**
    PrepareConsoles
    
    @param 
    
    @retval EFI_STATUS
    
**/
static 
EFI_STATUS
PrepareConsoles()
{
    EFI_STATUS   Status = EFI_SUCCESS;
    INT32        i;
    LEM_POST_FLAG_PROTOCOL   *PostFlagProtocol = NULL;
    EFI_GRAPHICS_OUTPUT_PROTOCOL            *GOP = NULL;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL           mEfiColors = {0x00, 0x00, 0x00, 0x00};
    UINT32 HorizontalResolution = 0;
    UINT32 VerticalResolution = 0;
    UINT8                    LogoIndex = LogoIndexDefaultLogo;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(PostFlagProtocol != NULL)
    {
        POST_FLAG_READ_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
        if(LogoIndex == LogoIndexRomholeLogo)
        {//image is romhole logo, don't show energystar logo
            Status = pBS->LocateProtocol(
                              &gEfiGraphicsOutputProtocolGuid,
                              NULL, 
                              &GOP );
            if(GOP != NULL)
            {
                HorizontalResolution = GOP->Mode->Info->HorizontalResolution;
                VerticalResolution = GOP->Mode->Info->VerticalResolution;
                Status = GOP->Blt(GOP,&mEfiColors,EfiBltVideoFill,0,0,0,0,HorizontalResolution,VerticalResolution,HorizontalResolution); 
            }
        }
    }
    
    Status = pST->ConOut->Reset( pST->ConOut, FALSE );
    
    OriginalScreenMode = pST->ConOut->Mode->Mode;
    for ( i = 0; i < pST->ConOut->Mode->MaxMode; i++ )
    {
        Status = pST->ConOut->QueryMode( pST->ConOut, i, &gMaxX, &gMaxY );
        if(EFI_ERROR(Status)) continue;
        
        if( (gMaxX == LEM_POST_TEXT_RESOLUTION_X)  && (gMaxY==LEM_POST_TEXT_RESOLUTION_Y)){
            pST->ConOut->SetMode( pST->ConOut, i );
            break;
        }
    }
    
    // if do not find the screen resolution we want, use the current screen mode
    if(i == pST->ConOut->Mode->MaxMode)
    {
        pST->ConOut->QueryMode(pST->ConOut,pST->ConOut->Mode->Mode, &gMaxX, &gMaxY);
    }
    
    if(PostFlagProtocol != NULL) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
    
    return EFI_SUCCESS;
}

/**
    ClearScreenContent
    
    @param 
    
    @retval VOID
    
**/
VOID ClearScreenContent()
{
    UINTN  ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
   
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );
 }

/**
    RestoreScreenMode
    
    @param 
    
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
    WaitForOneKey
    
    @param AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol,
    @param AMI_EFI_KEY_DATA          *AmiKey
    
    @retval VOID
    
**/
static VOID WaitForOneKey(
  AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol,
  AMI_EFI_KEY_DATA          *AmiKey
  )
{
    EFI_STATUS Status;
    UINTN      Index = 1;
    
    pBS->WaitForEvent( 1, &pKeyCodeProtocol->WaitForKeyEx, &Index );
    if ( pKeyCodeProtocol != NULL )
    {
        while(TRUE)
        {
            Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, AmiKey );
            if( !EFI_ERROR( Status ) ) break;
        }
    }
}

/**
    DrawMaxInputErrorExceed
    
    @param 
    
    @retval VOID
    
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
    DrawMaskedPasswordString
    
    @param IN UINTN  X,
    @param IN UINTN  Y,
    @param IN UINTN  StrLen
    
    @retval VOID
    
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
    
    pBS->AllocatePool(EfiBootServicesData, 2*gMaxX*sizeof(CHAR16), &ClearString); // Clear two line because the 128 byte password may show in 2 line.
    if(!ClearString) return;
    MemSet((VOID*)ClearString , 2*gMaxX*sizeof(CHAR16) , 0x00); // Clear two line because the 128 byte password may show in 2 line.
    
    for(i=0; i<StrLen; i++){
        ScreenOutputString[i] = L'*'; //display a masked symbols
    }
    
    for(i=0; i<2*gMaxX-1; i++){ // Clear two line because the 128 byte password may show in 2 line.
        ClearString[i] = L' ';  //display blanks to clear screen
    }
    
    // clear this line
    pST->ConOut->SetCursorPosition( pST->ConOut, X, Y );
    pST->ConOut->OutputString (pST->ConOut, ClearString);
    
    // output 
    pST->ConOut->SetCursorPosition( pST->ConOut, X, Y );
    pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
    
    if(ClearString) pBS->FreePool(ClearString);
    if(ScreenOutputString) pBS->FreePool(ScreenOutputString);
}

/**
    SetWFUPAPErrorFlag
    
    @param 
    
    @retval VOID
    
**/
static
VOID SetWFUPAPErrorFlag()
{
	EFI_STATUS  Status = EFI_SUCCESS;
	UINT8       WFUPAPErrorFlag =1;
	
	
	Status = pRS->SetVariable(
		    L"WFUPAPError",
		    &gAmiGlobalVariableGuid,
		    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
		    sizeof(UINT8),
		    &WFUPAPErrorFlag
    	);
	
    return;
}

//WFU_20151126_1 +
/**
    This function is to replace pRS->ResetSystem to clear "CapsuleUpdateData" in
	case of being involed in capsule reset dead loop when you press ALT+Ctrl+Del
	before PAP input screen in Windows firmware update for BIOS.

    @retval SYSTEM RESET
**/
VOID
EfiLenovoWFUResetSystem (
  IN EFI_RESET_TYPE           ResetType,
  IN EFI_STATUS               ResetStatus,
  IN UINTN                    DataSize,
  IN VOID                     *ResetData OPTIONAL
)
{
  EFI_GUID          gEfiCapsuleVendorGuid = EFI_CAPSULE_VENDOR_GUID;
  UINTN             Size = sizeof(EFI_PHYSICAL_ADDRESS);
  UINT32            Attributes;
  UINTN             VarSize = 0;
  
  
  switch (ResetType) {
    case EfiResetWarm:
    //Clear EFI_CAPSULE_VARIABLE_NAME in case of being involved in capsule reset dead loop.
        if( pRS->GetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, &Attributes, &VarSize, NULL) == EFI_BUFFER_TOO_SMALL )
        {
            pRS->SetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, Attributes,0,NULL);
        }
        break;
      
    default:
        break;
  }
  
  OldReset(ResetType,ResetStatus,DataSize,ResetData);
}

/**
    ReplaceResetService
    
    @param 
    
    @retval VOID
    
**/
VOID ReplaceResetService(
)
{   
    OldReset = pRS->ResetSystem;
    pRS->ResetSystem = EfiLenovoWFUResetSystem;
}

/**
    RestoreResetService
    
    @param 
    
    @retval VOID
    
**/
VOID RestoreResetService(
)
{   
    pRS->ResetSystem = OldReset;
}

/**
    Set LnvWfuRequireSvpVarName
    
    @param 
    
    @retval VOID
    
**/
VOID SetLnvWfuRequireSvpVar()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       LnvWfuRequireSvp = 1;
    
    
    Status = pRS->SetVariable( LnvWfuRequireSvpVarName,
                      &gLenovoGlobalVariableGuid,
                      LNV_WFU_REQUIRE_SVP_VAR_ATTRIBUTES,
                      sizeof(UINT8),
                      &LnvWfuRequireSvp );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable LnvWfuRequireSvpVar %r \n",Status )) ;
    
    return;
}

/**
    PostUnlockPasswordUI
        UI to unlock Password
        Both User and Admin password can unlock POP
        
    When we use the power-on password type to unlock UI ,we only
    verify PAP&POP.
    But when we call the function using AdminPassword type , we verify 
    the password with highest level among SVP(PAP) SMP POP .
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw that contained password information.
    @param IN UINT8 PasswordType       PasswordType
    @param IN AMITSESETUP              A pointer to the AMITSESETUP VAR that contained code.
    
    @retval EFI_INVALID_PARAMETER   Without password intalled.
    @retval EFI_SUCCESS             Unlock UI successfully.
    @retval EFI_UNSUPPORTED         Password not match.
**/
EFI_STATUS
PostUnlockPasswordUI(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
  IN UINT8 PasswordType,
  IN AMITSESETUP *AMITSESetupVar
)
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    CHAR16                                  *InputStr = NULL;
    CHAR16                                  *StringTail = NULL;
    UINTN                                   size = 0;
    UINTN                                   InputCount = 0;
    BOOLEAN                                 ExceedMaxInputCount = FALSE;
    BOOLEAN                                 IsPasswordMatch = FALSE;
    BOOLEAN                                 ShowCheckFail = FALSE;
    UINT8                                   EncodedBuffer[LEM_PASSWORD_LENGTH];
    UINTN                                   MaxInputSize = SETUP_PASSWORD_LENGTH * sizeof(CHAR16);
    AMI_EFI_KEY_DATA                        AmiKey;
    AMI_EFIKEYCODE_PROTOCOL                 *pKeyCodeProtocol = NULL;
    UINTN                                   PasswordCheck = 0;    //AMI_PASSWORD_NONE;
    LEM_POST_FLAG_PROTOCOL                  *PostFlagProtocol = NULL;
    LEM_KEYBOARD_LAYOUT_PROTOCOL  *LEMKeyboardLayoutProtocol = NULL;
    CHAR16                        *KeyboardLayout= NULL;
    CHAR16                        ScreenOutputString[50];
//20200219 SMPACL cover MEBx start
    EFI_GUID           SetupGuid = SETUP_GUID;
    SETUP_DATA         SetupData;
    UINTN              SetupDataSize = sizeof(SETUP_DATA);
//20200219 SMPACL cover MEBx end
//LEM_D20150731_FL_UsbKbdHotPlug Start
    EFI_TPL                                 CurrentTpl = 0;
    UINT32                                  Attributes;
    UINTN                                   VarSize = 0;
    UINTN                                   NoOfRetries = 3;
    ESCKEYPRESS_FLAG                        StoreEscKeyFlag;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL     *pTseInterfacesUsedOnLEM = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "******PostUnlockPasswordUI ENTRY****** \n" )) ;
    
    if(PostUnlockPsw == NULL) return EFI_INVALID_PARAMETER;
    if(
       (PasswordType != LEM_ADMINISTRATOR_PASSWORD)
    && (PasswordType != LEM_POWER_ON_PASSWORD)
      ) return EFI_INVALID_PARAMETER;
    
    CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
    pBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
    
    PrepareConsoles();  //the function will also invalid BGRT
    
//WFU_20151126_1 +    
    if(PostUnlockPsw->PAP.WindowsFirmwareUpdate)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Windows Firmware Update \n" )) ;
        ReplaceResetService();
        
        SetLnvWfuRequireSvpVar();
    }
//WFU_20151126_1 -
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    LEMHotKeyInactive(PostFlagProtocol);
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) {
        pTseInterfacesUsedOnLEM = NULL;
    }else{  
        //Indicate it is the unlock screen now, avoid hot key be accepted 
        Status = pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    }

    Status = InitEsaTseInterfaces ();
    if (!EFI_ERROR (Status))
    {
        Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
        MemSet( (VOID *)&StoreEscKeyFlag , sizeof(ESCKEYPRESS_FLAG) , 0x00); //init
        Status = pRS->SetVariable( SetupPwdEscKeyPressedVarName, &gLenovoGlobalVariableGuid, Attributes, sizeof(ESCKEYPRESS_FLAG), &StoreEscKeyFlag);
        LEM_DEBUG (( DEBUG_VERBOSE , "  init var SetupPwdEscPressed %r \n" ,Status )) ;
        
        SetBootPhase ( 1 ) ; // 1 mean that the current boot phase is the boot authentication.
        //not allowed press ESC to break
        
        while(1)
        {
            // ESC key should not in Retry count
            LEM_DEBUG (( DEBUG_VERBOSE , "  before CheckSystemPassword process \n" )) ;
            
            if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                PasswordCheck = gEsaInterfaceForTSE->CheckSystemPassword (POST_PASSWORD_SYSTEM_SECURITY_ADMIN, &NoOfRetries, NULL);
            else if( PasswordType == LEM_POWER_ON_PASSWORD )
                PasswordCheck = gEsaInterfaceForTSE->CheckSystemPassword (POST_PASSWORD_SYSTEM_SECURITY_POWERON, &NoOfRetries, NULL);
            
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  CheckSystemPassword return %x, NoOfRetries %x \n" , PasswordCheck, NoOfRetries )) ;
            IsPasswordMatch = TRUE;
            
            VarSize = sizeof(ESCKEYPRESS_FLAG);
            Status = pRS->GetVariable( SetupPwdEscKeyPressedVarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, &StoreEscKeyFlag);
            if( (PostUnlockPsw->PAP.WindowsFirmwareUpdate) && (StoreEscKeyFlag.ESCKeyPressFlag) )   //ESC Pressed
            {
                SetWFUPAPErrorFlag();
                
                //WFU_20150706_1 +
                //Clear EFI_CAPSULE_VARIABLE_NAME in case of being involved in capsule reset dead loop.
                VarSize = 0;
                if(pRS->GetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, &Attributes, &VarSize, NULL) == EFI_BUFFER_TOO_SMALL)
                {
                    pRS->SetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, Attributes, 0, NULL);
                }
                //WFU_20150706_1 -
                
                LEM_DEBUG (( DEBUG_VERBOSE, "  WFU PAP Promote ESA Pressed, reset here ! \n"));
                
                //WFU_20150701_1 +
                // Do a cold reset.
                IoWrite8(0xcf9,0x0e);//Do not use "pRS->ResetSystem" any way in case fail in different platform.
                //WFU_20150701_1 -
                
                EFI_DEADLOOP()
            }
            
            if( (!EFI_ERROR(Status)) && (StoreEscKeyFlag.ESCKeyPressFlag) ) //ESC Pressed
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "  ESC Pressed \n" )) ;
                
                Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
                MemSet( (VOID *)&StoreEscKeyFlag , sizeof(ESCKEYPRESS_FLAG) , 0x00); //reset
                Status = pRS->SetVariable( SetupPwdEscKeyPressedVarName, &gLenovoGlobalVariableGuid, Attributes, sizeof(ESCKEYPRESS_FLAG), &StoreEscKeyFlag);
                LEM_DEBUG (( DEBUG_VERBOSE , "  reset var SetupPwdEscPressed %r \n" ,Status )) ;
            }
            else
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "  CheckSystemPassword success \n" )) ;
                break;
            }
            
            //Since ESA CheckSystemPassword() calls GraphhicsLibExit() to release memories, to terminate GUI view and else.
            //If the relevant init function is not called before re-entering ESA CheckSystemPassword(), it will access the variable that has a NULL point and cause the CPU Exception.
            Status = InitEsaTseInterfaces ();
        }
        
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#if defined OemBadging_SUPPORT && OemBadging_SUPPORT == 1
        SetLenovoLogoScreenResolution();
#endif
#endif
            
    }
    else
    {
        ClearScreenContent();
        
        Status = pBS->LocateProtocol(&gLenovoKeyboardLayoutProtocolGuid, NULL, &LEMKeyboardLayoutProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLenovoKeyboardLayoutProtocolGuid %r \n" ,Status )) ;
        if(!EFI_ERROR(Status))
        {
            KeyboardLayout = LEMKeyboardLayoutProtocol->LenovoGetKeyboardLayoutLang(LEMKeyboardLayoutProtocol);
            if(KeyboardLayout != NULL)
            {
                MemSet( (VOID*)ScreenOutputString , sizeof(ScreenOutputString), 0x00);
                Swprintf(ScreenOutputString, L"Keyboard Layout: %s\n\r",KeyboardLayout);
            }
        }
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(CHAR16)+MaxInputSize ,  &InputStr); 
        if(EFI_ERROR(Status)) goto Exit;
        MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
        StringTail = InputStr;
        
        do 
        {
            CHAR16 *pStringDisplay = NULL ;
            //
            // output screen
            //
            pST->ConOut->SetCursorPosition( pST->ConOut, 0, 0 );
            if(ShowCheckFail)
            {
                pST->ConOut->OutputString (pST->ConOut, L"                                                     ");
                pST->ConOut->SetCursorPosition( pST->ConOut, 0, 0 );
    //-            pST->ConOut->OutputString (pST->ConOut, L"Password check failed\n\r");
                pStringDisplay = HiiGetString( gHiiHandle, STRING_TOKEN(STR_LEM_TSE_ERROR_PSWD));
                pST->ConOut->OutputString (pST->ConOut, pStringDisplay);
                
            }
            else
            {
                if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                {
                    pStringDisplay = HiiGetString( gHiiHandle, STRING_TOKEN(STR_TSE_POST_PASSWORD_ADMIN_LABEL));
                    pST->ConOut->OutputString (pST->ConOut, pStringDisplay);
                }
                else if( PasswordType == LEM_POWER_ON_PASSWORD )
                {
                    pStringDisplay = HiiGetString( gHiiHandle, STRING_TOKEN(STR_TSE_POST_PASSWORD_POWERON_LABEL));
                    pST->ConOut->OutputString (pST->ConOut, pStringDisplay );
                    LEM_DEBUG (( DEBUG_VERBOSE , "  System Security: Power-On Password Required \n" )) ;
                }
            }
            
            if(KeyboardLayout != NULL) {
                pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
            }
            
            if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
            {
                pStringDisplay = HiiGetString( gHiiHandle, STRING_TOKEN(STR_TSE_POST_PASSWORD_ADMIN_TITLE));
                pST->ConOut->OutputString (pST->ConOut, pStringDisplay);
            }
            else if( PasswordType == LEM_POWER_ON_PASSWORD )
            {   
                pStringDisplay = HiiGetString( gHiiHandle, STRING_TOKEN(STR_TSE_POST_PASSWORD_POWERON_TITLE));
                pST->ConOut->OutputString (pST->ConOut, pStringDisplay);
                LEM_DEBUG (( DEBUG_VERBOSE , "  Enter System Power-On Password and Press <Enter> \n" ));
            }
            
            Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
            if(EFI_ERROR(Status)) continue;
            
            WaitForOneKey(pKeyCodeProtocol, &AmiKey);
            LEM_DEBUG (( DEBUG_VERBOSE, "  Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x, Key.KeyShiftState = %x \n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode, AmiKey.KeyState.KeyShiftState));
            
            if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
            {
                InputCount++;
                
                // Verify SystemPassword 
                if(*InputStr != 0x00)  // input string is valid
                { 
                    MemSet((UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
                    
                    // Hash the input Password
                    Status = pLnvPasswordEncodeProtocol->EfiLenovoPapPopEncode(
                                            (CHAR16*)InputStr,
                                            Wcslen(InputStr)* sizeof(CHAR16),
                                            EncodedBuffer,
                                            LEM_PASSWORD_LENGTH
                                            );
											
//------------old password unlock type
              /*      if(!EFI_ERROR(Status))
                    {
                        if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword,  LEM_PASSWORD_LENGTH)){
                            IsPasswordMatch = TRUE;
                            break;
                        }
                        
                        if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                        {
                            if(PostUnlockPsw->PAP.POPEqualToPAP)
                            {
                                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword,  LEM_PASSWORD_LENGTH)){
                                    IsPasswordMatch = TRUE;
                                    break;
                                }
                            }
                        }
                        
                        else if( PasswordType == LEM_POWER_ON_PASSWORD )
                        {
                            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword,  LEM_PASSWORD_LENGTH)){
                                IsPasswordMatch = TRUE;
                                break;
                            }
                        }
                    }*/
					
//20200219 SMPACL cover MEBx start
                    Status = pRS->GetVariable (L"Setup",
                                    &SetupGuid,
                                    NULL,
                                    &SetupDataSize,
                                    &SetupData
                                    ) ;
//20200219 SMPACL cover MEBx end

//------------old password unlock type
                    
//LEN : Replace old password unlock type with below 
                    //New password policy from here , verify higher level password for AdminPassword type,
                    // and only Svp&Pop for UserPassword type .
                    if(!EFI_ERROR(Status))
                    {
                        if( PasswordType == LEM_POWER_ON_PASSWORD )
                        {
                            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword,  LEM_PASSWORD_LENGTH))
                                {IsPasswordMatch = TRUE;  break;}
                            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword,  LEM_PASSWORD_LENGTH))
                                {IsPasswordMatch = TRUE;  break;}
                        }
                        if( PasswordType == LEM_ADMINISTRATOR_PASSWORD )
                        {
                            if( PostUnlockPsw->PAP.Installed )
                            {
                                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword,  LEM_PASSWORD_LENGTH))
                                    {IsPasswordMatch = TRUE;  break;}
//20200219 SMPACL cover MEBx start
#if LEM_SMP_SUPPORT
                                if(SetupData.AccessSecuritySettings == 1)
                                {
                                    if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->SystemPassword,  LEM_PASSWORD_LENGTH))
                                    {
                                        LEM_DEBUG (( DEBUG_VERBOSE , "[SMP] ACL enable SMP comparing successfully \n" )) ;
                                        IsPasswordMatch = TRUE;  
                                        break;
                                    }
                                }
#endif
//20200219 SMPACL cover MEBx end
                            }
#if LEM_SMP_SUPPORT
                            else if ( PostUnlockPsw->SMP.Installed )
                            {
                                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->SystemPassword,  LEM_PASSWORD_LENGTH))
                                {
                                    LEM_DEBUG (( DEBUG_VERBOSE , "  memory compare result \n" )) ;
                                    IsPasswordMatch = TRUE;  
                                    break;
                                }
                                
                            }
#endif
                            else if( PostUnlockPsw->POP.Installed )
                            {
                                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword,  LEM_PASSWORD_LENGTH))
                                    {IsPasswordMatch = TRUE;  break;}
                            }
                        }
                    }
                }
                
                if(InputCount >= PASSWORD_MAX_INPUT_COUNT) {
                    if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword,  LEM_PASSWORD_LENGTH))
                    {
                        //Enter system with POP at the third time , set PCD bit 3 to prevent entering MEBX
                        UINT16          PcdLnvRequirePswAtReadyToBoot = 0;
                        PcdLnvRequirePswAtReadyToBoot  = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
                        PcdLnvRequirePswAtReadyToBoot |= ( 1 << 3 ) ; 
                        PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
                        //Make sure the PCD has been set
                        PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
                        LEM_DEBUG (( DEBUG_VERBOSE , "  current PcdLnvRequirePswAtReadyToBoot = %x \n",PcdLnvRequirePswAtReadyToBoot )) ;
                        
                        IsPasswordMatch = TRUE;  
                        ClearScreenContent();
                        //Password warning for the third Pop input, and wait for the <enter> key
                        pST->ConOut->SetCursorPosition( pST->ConOut, 0, 0 );
                        pST->ConOut->OutputString (pST->ConOut, L"Password Warning: \n\r");
                        pST->ConOut->OutputString (pST->ConOut, L"Supervisor password required but power on password input. \n\r");
                        pST->ConOut->OutputString (pST->ConOut, L"Press <Enter> to switchback normal boot \n\r");
                        while(1)
                        {
                            WaitForOneKey(pKeyCodeProtocol, &AmiKey);
                            if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN) 
                                break;
                        }
                        
                    }
                    else 
                        ExceedMaxInputCount = TRUE;
                    break;
                }
 //LEN : Replace old password unlock type with below          
       
                // Clear all input String
                MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                StringTail = InputStr;
                ShowCheckFail = TRUE;

                pST->ConOut->SetCursorPosition( pST->ConOut, 0, 2 );
                // Borrow the InputStr to clean the password printed in the screen.
                SetMem16 ( (VOID*)InputStr , MaxInputSize , L' ' ) ; // temporarily set the buffer with empty string, no touch the null-terminated char.
                pST->ConOut->OutputString ( pST->ConOut, InputStr ) ;
                SetMem16 ( (VOID*)InputStr , MaxInputSize , 0x0 ) ; // clear the buffer to the original value.
            }
            else if ( ( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC) )
            {
                // Clear all input String
                MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                StringTail = InputStr;
                
                if(PostUnlockPsw->PAP.WindowsFirmwareUpdate)
                {
                    SetWFUPAPErrorFlag();
                    //WFU_20150706_1 +          
                    //Clear EFI_CAPSULE_VARIABLE_NAME in case of being involved in capsule reset dead loop.
                    VarSize = 0;
                    if( pRS->GetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, &Attributes, &VarSize, NULL) == EFI_BUFFER_TOO_SMALL )
                    {
                        pRS->SetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, Attributes,0,NULL);
                    }
                    //WFU_20150706_1 -
                    
                    //WFU_20150701_1 +
                    // Do a cold reset.
                    IoWrite8(0xcf9,0x0e);//Do not use "pRS->ResetSystem" any way in case fail in different platform.
                    //WFU_20150701_1 -
                    
                    EFI_DEADLOOP()
                }
                
                break;
            }
            //EIP273591 >>>
            else if ( ( AmiKey.KeyState.KeyShiftState & ( RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED ) &&
                        AmiKey.KeyState.KeyShiftState & ( RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED ) &&
                        AmiKey.Key.ScanCode == EFI_SCAN_DEL ) )
            {
                if(!PostUnlockPsw->PAP.WindowsFirmwareUpdate)
                {
                    pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
                    EFI_DEADLOOP()
                }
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
                else if( (AmiKey.Key.UnicodeChar != 0) /*&&(!ShiftCtrlIsPressed(AmiKey))*/ && /*CharIsAlphaNumeric*/CheckIsAllowedPasswordChar(AmiKey.Key.UnicodeChar) ){  // Key.UnicodeChar > 0x20
                    if( Wcslen(InputStr)< SETUP_PASSWORD_LENGTH){
                        *StringTail = AmiKey.Key.UnicodeChar;
                        StringTail++;
                    }
                }
//                else
//                    LemBeep(NULL,1,2,50000);
                
                LEM_DEBUG (( DEBUG_VERBOSE , "  Current Input Password: %S \n" , InputStr )) ;
                //DrawMaskedPasswordString( 0, 2 , Wcslen(InputStr));
                DrawMaskedPasswordString(0, (KeyboardLayout != NULL) ? 3: 2, Wcslen(InputStr));
            }
        }while(TRUE);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UnlockPasswordUI while(TRUE) \n"  )) ;
        ClearScreenContent();
        pST->ConOut->EnableCursor( pST->ConOut, FALSE );
        
        // check input count 
        if(ExceedMaxInputCount)
        {
            LEMLogPswInvalidError();
            //-DrawMaxInputErrorExceed();
            
            LemBeep(NULL,1,2,50000);
            
            pBS->RaiseTPL( TPL_HIGH_LEVEL );
            if(PostUnlockPsw->PAP.WindowsFirmwareUpdate)
            {
                SetWFUPAPErrorFlag();
                
                //WFU_20150706_1 +      
                        //Clear EFI_CAPSULE_VARIABLE_NAME in case of being involved in capsule reset dead loop.
                VarSize = 0;
                if( pRS->GetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, &Attributes, &VarSize, NULL) == EFI_BUFFER_TOO_SMALL )
                {
                    pRS->SetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, Attributes,0,NULL);
                }
                //WFU_20150706_1 -
                
                //WFU_20150701_1 +
                // Do a cold reset.
                IoWrite8(0xcf9,0x0e);//Do not use "pRS->ResetSystem" any way in case fail in different platform.
                //WFU_20150701_1 -
            }
            
            LemErrorMessageHaltSystem(FALSE);
            EFI_DEADLOOP()
            
            //never come here
            return EFI_UNSUPPORTED;
        }
    }
    
Exit:
    // clear Buffer
    MemSet( (UINT8*)EncodedBuffer, sizeof(EncodedBuffer), 0x00);
    if(InputStr)
    {
        pBS->FreePool(InputStr);
    }
    if(KeyboardLayout) {
        pBS->FreePool(KeyboardLayout);
    }
    
    LEMHotKeyActive(PostFlagProtocol, 0xFFFF);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
//LEM_D20150731_FL_UsbKbdHotPlug Start
    pBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
    pBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
    
    if(PostUnlockPsw->PAP.WindowsFirmwareUpdate)
    {
        RestoreResetService();
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsPasswordMatch = %x \n", IsPasswordMatch));
    LEM_DEBUG (( DEBUG_VERBOSE , "******PostUnlockPasswordUI END****** \n" )) ;
    if(IsPasswordMatch)
    {
        return EFI_SUCCESS;
    }
    
    //password not match
    return EFI_UNSUPPORTED;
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
