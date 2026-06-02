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
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "ezport.h"
#include "AUTOID.h"
#include "GenericVar.h"
#include <Setup.h>

#include <LEMTseEsa.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMKeyboardLayoutProtocol.h>
#if MultiLanguageSupport_SUPPORT
#include "MultiLanguageSupport.h"
#endif

#include "AMITSEOem.h"
#include <SysMgmtPsw.h>
#include <Library\LEMPOSTErrorLib.h>
#include <Library\PasswordDxeLib.h>


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
BOOLEAN      ECSPressRunIntoSetupFlag = FALSE;
ESCKEYPRESS_FLAG   StoreEscKeyFlag;

/**
  Set the POST flag to mean the user press F12 to select boot device and need
  check password.
**/
UINT32  gPswConfirmFlags = AMI_PASSWORD_ANY ;

#ifndef POST_PASSWORD_SYSTEM_SECURITY_ADMIN
#define POST_PASSWORD_SYSTEM_SECURITY_ADMIN        11
#endif

#ifndef POST_PASSWORD_SYSTEM_SECURITY_POWERON
#define POST_PASSWORD_SYSTEM_SECURITY_POWERON      10
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
extern
EFI_STATUS
EfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  );
//LEM_D201800516_CZ_CusPSWMode Start
//#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT
//extern EFI_STATUS CheckPSWCustomerMode(IN OUT UINT8   *Count,IN OUT BOOLEAN  *CustomPSWdMode);
//#endif
//LEM_D201800516_CZ_CusPSWMode End
BOOLEAN CheckIsAllowedPasswordChar(CHAR16 Char);

VOID        InvalidateStatusInBgrtWrapper (VOID);

#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
UINT8 CheckTseEsaSwitchValue();
#endif //#if defined TseEsaSwitchSetup_SUPPORT && (TseEsaSwitchSetup_SUPPORT == 1)

/**
    Procedure:   QueryUserForPopupSelItem
    Description: This function will Query user for popup sel item, lenovo always 
                 request us to show a message box to end user, if user select 'YES'
                 then item value will be changed, if select 'NO' item will keep same
                 value.
                 This routine only is a hook, specific function module must link
                 their code to here.
    
    @param  IN POPUPSEL_DATA **popupSel

    @retval  BOOLEAN

**/
BOOLEAN
QueryUserForPopupSelItem(
	IN POPUPSEL_DATA **popupSel
)
{
	return	TRUE;
}

/**
    Procedure:   SignalAfterReadyToBootEvent
    Description: This function will trigger AfterReadyToBoot event(Just after readyToBoot event)
    
    @param  

    @retval  

**/
VOID 
SignalAfterReadyToBootEvent()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    //static GUID
    EFI_GUID                    sEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    EFI_GUID                    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SignalAfterReadyToBootEvent entry \n")) ;
    
    Status = pBS->LocateProtocol(&sEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate LEMPostFlagProtocol %r \n",Status)) ;
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
#if defined OemBadging_SUPPORT && OemBadging_SUPPORT == 1
    SetLenovoLogoScreenResolution();
#endif
    
    if(gGOP)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  gGOP Mode %x ResX %d ResY %d \n" , gGOP->Mode->Mode, gGOP->Mode->Info->HorizontalResolution, gGOP->Mode->Info->VerticalResolution )) ;
    }
    
    if(IsNeedInvaldBgrtStatus(PostFlagProtocol))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  InvalidateStatusInBgrtWrapper \n")) ;
        InvalidateStatusInBgrtWrapper ();//Since mode changed invalidating status field in BGRT table. EIP 58954
        Status = ClearInvaldBgrtStatusFlag(PostFlagProtocol);
    }
    
    EfiLibNamedEventSignal(&gAfteReadyToBootGuid); 
}
 
/**
    Procedure:   TSESignalBeforeBootLaunchBootoptionEvent
    Description: This function will trigger AfterReadyToBoot event(Just after readyToBoot event)
    
    @param  

    @retval  

**/
VOID 
TSESignalBeforeBootLaunchBootoptionEvent()
{
//    EFI_GUID  gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
    
    EfiLibNamedEventSignal(&gLEMBeforeBootLaunchBootOptionEventGuid); 
}
 
/**
    Procedure:  gBeforeReadyToBootGuid
    Description:This function will trigger BeforeReadyToBoot event(Just before readyToBoot event)
    
    @param  

    @retval  

**/
VOID 
SignalBeforeReadyToBootEvent()
{
    EFI_GUID  gBeforeReadyToBootGuid = LENOVO_BEFORE_READY_TO_BOOT_GUID;
    
    EfiLibNamedEventSignal(&gBeforeReadyToBootGuid); 
}

VOID POSTFlushLines(UINTN Top, UINTN Bottom)
{
	UINTN Index;
	UINTN ByteStart, ByteEnd;
	UINTN Offset = 0;
	UINTN End = 0;

	UINT8 LastAttrib;
	CHAR16 *String;

	if ( Top >= gMaxRows )
		return;

	if ( Top > Bottom )
	{
		UINTN Swap = Bottom;
		Bottom = Top;
		Top = Swap;
	}

	if ( Bottom >= gMaxRows )
		Bottom = gMaxRows - 1;

	ByteStart = Top * gMaxCols;
	ByteEnd = (Bottom - Top + 1) * gMaxCols + ByteStart;

	String = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );

	if ( String == NULL )
	{
		SlowFlushLines( Top, Bottom );
		return;
	}

	for ( ; Top <= Bottom; Top++ )
	{
		Offset = Top * gMaxCols;
		End = Offset + gMaxCols;

		if ( ( ! EfiCompareMem( &gActiveBuffer->Attribs[Offset], &gFlushBuffer->Attribs[Offset], gMaxCols ) ) &&
				( ! EfiCompareMem( &gActiveBuffer->Chars[Offset], &gFlushBuffer->Chars[Offset], gMaxCols * sizeof(CHAR16) ) ) )
			continue;

		if ( End >= gMaxRows * gMaxCols )
			End = gMaxRows * gMaxCols - 1;

		LastAttrib = gActiveBuffer->Attribs[Offset];

		gST->ConOut->SetCursorPosition( gST->ConOut, 0, Top );

		while ( Offset < End )
		{
			gST->ConOut->SetAttribute( gST->ConOut, LastAttrib );
			
			for ( Index = 0; (gActiveBuffer->Attribs[Offset] == LastAttrib) && (Offset < End); Offset++, Index++ )
			{
				String[Index] = gActiveBuffer->Chars[Offset];

				if(TRUE == IsCharWide(String[Index]))
					Offset++;
			}

			String[Index] = 0;
			LastAttrib = gActiveBuffer->Attribs[Offset];
			gST->ConOut->OutputString( gST->ConOut, String );
		}

	}

	MemCopy( &gFlushBuffer->Attribs[ByteStart], &gActiveBuffer->Attribs[ByteStart], ByteEnd - ByteStart );
	MemCopy( &gFlushBuffer->Chars[ByteStart], &gActiveBuffer->Chars[ByteStart], (ByteEnd - ByteStart) * sizeof(CHAR16) );
	MemFreePointer( (VOID **)&String );
}
 
/**
    Procedure:  _LenovoTseHdpEncode
    Description:This routine will encode the hdp followed lenovo's spec
    
    @param  

    @retval  

**/
EFI_STATUS
_LenovoTseHdpEncode(CHAR16 *Password, UINTN MaxSize, UINT8 *HddSerialNumber)
{
    EFI_STATUS  Status;
    UINT8       pHashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8       pHdpBuffer[LEM_PASSWORD_LENGTH];
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LenovoPasswordEncodeProtocol = NULL;

    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&LenovoPasswordEncodeProtocol);
    if(EFI_ERROR(Status))   return  Status;
    
    MemSet( pHashedBuffer, VALID_HASH_RESULT_LENGTH, 0 ); 
    //fisrt, Storage Value in EEPROM = SHA 256 Hash (Bytes Entered)
    Status = LenovoPasswordEncodeProtocol->EfiLenovoPasswordEncode(
                    Password,
                    MaxSize,
                    pHashedBuffer,
                    VALID_HASH_RESULT_LENGTH
                    );
    if(EFI_ERROR(Status)) return  Status;

    //Store Hash256 HDP for system reset from Windows.

    MemSet( pHdpBuffer, PW_ASSETID_LENGTH, 0 ); 
    Status = LenovoPasswordEncodeProtocol->EfiLenovoHdpEncode(
                    pHashedBuffer,
                    VALID_HASH_RESULT_LENGTH,
                    HddSerialNumber,
                    pHdpBuffer,
                    LEM_PASSWORD_LENGTH
                    );
    if(EFI_ERROR(Status)) return    Status;
    
    MemSet( Password, MaxSize, 0 ); 
    MemCpy( Password, pHdpBuffer, (MaxSize < PW_ASSETID_LENGTH) ? MaxSize : PW_ASSETID_LENGTH);
 
    return Status;
}

/**
  Only invoked by CheckPapBeforePopupMenu function. Run only at F12 key pressed
  to select the boot device and need password at that point.
  Corresponding control item in Setup : BIOS Password At Boot Device List

  @internal
  1. If have checked the supervisor password successfully before, return.
  2. If not detect the supervisor password or system management password, return.
  3. Invoke the CheckSystemPassword interface to check the password.
  @endinternal

**/
VOID
PapCheckSystemPassword (
    VOID
)
{
    EFI_STATUS      Status ;
    UINTN           NoOfRetries ;
    UINT32          PasswordInstalled = AMI_PASSWORD_NONE ;
    UINT32          PasswordCheck = 0;
    UINT8           PasswordCheckBeforeF12List = 0 ;
    LEM_POST_FLAG_PROTOCOL          *PostFlagProtocol = NULL;
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>+
    ESCKEYPRESS_FLAG                        StoreEscKeyFlag;
    UINTN                                   VarSize = sizeof(ESCKEYPRESS_FLAG);
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<+
    
    if ( gPasswordType == AMI_PASSWORD_ADMIN )
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
                "LEM-SelectBootDevice: SVP have been checked\n" )) ;
        return ;  //SVP has been checked.
    }
    PasswordInstalled = PasswordCheckInstalled () ;

    //No need to show the prompt when only POP was installed 
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>*
    if ( !PasswordInstalled && !SMPCheckInstalled() )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] No password installed \n" )) ;
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<*
        return ;  //if PAP not installed and SMP not installed then return..
    }

    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate PostFlagProtocol = %r \n", Status));
    if(EFI_ERROR(Status)) return ;
    
    NoOfRetries = 3 ;
    gPswConfirmFlags = AMI_PASSWORD_NONE ;
    gPswConfirmFlags |= AMI_PASSWORD_ADMIN ;  //only need check pap..
    gPswConfirmFlags |= LEMPSWPOSTFlag ; //Indicate the check action happened at POST phase.

    // The ESC key is not allowed when select boot device, you must input
    // correct password to go to next step.
    // and error password will result hang.
    PasswordCheck = CheckSystemPassword ( AMI_PASSWORD_NONE , &NoOfRetries , NULL ) ;
    //Only when SVP has been checked , POP prompt not need to show .
    //While SMP is checked , PasswordCheck is ADMIN but SMPCheckStatus be TRUE
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]PasswordCheck = %x SMPCheckStatus = %x \n",PasswordCheck,SMPCheckStatus )) ;
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>*
    Status = pRS->GetVariable( SetupPwdEscKeyPressedVarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, &StoreEscKeyFlag);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]ESCKeyPressFlag = %x \n",StoreEscKeyFlag.ESCKeyPressFlag )) ;
    if ( !EFI_ERROR(Status) && !StoreEscKeyFlag.ESCKeyPressFlag  ) //ESC not pressed 
    {
        if( ((PasswordCheck == AMI_PASSWORD_ADMIN) && (SMPCheckStatus == FALSE) )
                || (PasswordCheck == AMI_PASSWORD_USER) )
    {
        PasswordCheckBeforeF12List |= BIT2 ;
    }
    LEM_DEBUG (( DEBUG_VERBOSE , 
            "[LEM]PasswordCheckBeforeF12List = %x \n",PasswordCheckBeforeF12List )) ;
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LnvPasswordCheckBeforeF12List, sizeof(UINT8), &PasswordCheckBeforeF12List);
    }
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<*
	
    SMPCheckStatus = FALSE ;

    gST->ConOut->EnableCursor ( gST->ConOut , FALSE ) ;

    gPswConfirmFlags = AMI_PASSWORD_ANY ;

    return ;
}

// support multiLang >>
/**
    Procedure:  GetHiiString
    Description:This function Reads a String from HII
    
    @param  IN EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
            IN STRING_REF       Token     - String Token
            IN OUT UINTN        *pDataSize - Length of the StringBuffer
            OUT EFI_STRING      *ppData - The buffer to receive the characters in the string.

    @retval  EFI_STATUS - Depending on result

**/
static
EFI_STATUS GetHiiString(
    IN EFI_HII_HANDLE HiiHandle,
    IN STRING_REF Token,
    IN OUT UINTN *pDataSize, OUT EFI_STRING *ppData
)
{
    EFI_STATUS Status;
    
    if (!*ppData) *pDataSize=0;
    
    Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    if (!EFI_ERROR(Status)) return Status;
    //--- If size was too small free pool and try with right size, which was passed
    if (Status==EFI_BUFFER_TOO_SMALL)
    {
        if (*ppData) pBS->FreePool(*ppData);
        
        if (!(*ppData=Malloc(*pDataSize))) return EFI_OUT_OF_RESOURCES;
        
        Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    }
    
    return Status;
}
// support multiLang <<

/**
    Procedure:  LemErrorMessageHaltSystem
    Description:This function will halt system and show error box.
    
    @param IN BOOLEAN UnderSetup

    @retval 

**/
EFI_STATUS 
LemErrorMessageHaltSystem(
    IN BOOLEAN UnderSetup
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       CurrXPos, CurrYPos;
    UINTN                       DlogWidth = 32;
    UINTN                       DlogHeight = 3;
    UINT8                       ColorAttrib;
    CHAR16                      *Str1 = L" Fatal Error... System Halted";
// support multiLang >>
    EFI_STRING                  FatalErrorWarningMessage = NULL;
    UINTN                       StringSize = 0;
    
#if defined TseEsaSwitch_SUPPORT && (TseEsaSwitch_SUPPORT == 1)
    if (CheckTseEsaSwitchValue() != 0 && UnderSetup == TRUE) {   //ESA
        LemPswSetupMessagebox(FATAL_ERROR_MSGBOX);
    }
#endif
    
#if MultiLanguageSupport_SUPPORT
    if(UnderSetup){
        if(gHiiHandle == NULL) return EFI_UNSUPPORTED;
        Status  = GetHiiString(gHiiHandle, SetupStrID_FatalError , &StringSize, &FatalErrorWarningMessage);
        if(EFI_ERROR(Status)) return Status;
        Str1 = (CHAR16*)FatalErrorWarningMessage;
    }
#endif
// support multiLang <<
    
    CurrXPos = (gMaxCols - DlogWidth) / 2;
    CurrYPos = (gMaxRows - DlogHeight) / 2;
    ColorAttrib = (EFI_WHITE << 4) | EFI_RED;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );

    if(!UnderSetup) //Keep current background under setup..
        ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );

    DrawWindow( CurrXPos, CurrYPos, DlogWidth, DlogHeight, ColorAttrib, TRUE, TRUE );

    DrawStringWithAttribute( CurrXPos+1, CurrYPos+1, Str1, ColorAttrib );
    FlushLines( CurrYPos, CurrYPos+DlogHeight );
    DoRealFlushLines();

    LemBeep(NULL,1,2,50000);
    gBS->RaiseTPL( EFI_TPL_HIGH_LEVEL );
    // Halt here !!!
    for(;1;);

    return EFI_SUCCESS;
}

VOID OEMDrawPasswordBox(UINT16 PromptToken, 
    UINTN       PasswordLength,
    UINTN       CurrXPos,
    UINTN       CurrYPos,
    EFI_STRING  SubTitle
) 
{
    CHAR16      *PasswordPrompt;
    UINTN       ColorAttrib;
    UINT8       i;
    CHAR16      WinStr1[] = L"                                                                  ";
    CHAR16      *line0 ,*line1, *line2, *line3, *line4, *line5, *line6, *line7;
    
    line0 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line1 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line2 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line3 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line4 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line5 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line6 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line7 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );

    line0[0] = BOXDRAW_DOWN_RIGHT;
    line0[1] = 0x0000;

    line1[0] = BOXDRAW_DOWN_LEFT;
    line1[1] = 0x0000;    

    line2[0] = BOXDRAW_UP_RIGHT;
    line2[1] = 0x0000;    


    line3[0] = BOXDRAW_UP_LEFT;
    line3[1] = 0x0000;    

    //Draw '|'
    line4[0] = BOXDRAW_VERTICAL;
    line4[1] = 0x0000;    

    //Draw '-'
    for(i = 0; i < 66; i++)
        line5[i] = BOXDRAW_HORIZONTAL;
    line5[66] = 0x0000; 

    //Draw '?
    line6[0] = BOXDRAW_VERTICAL_RIGHT;
    line6[1] = 0x0000;    

    //Draw '?
    line7[0] = BOXDRAW_VERTICAL_LEFT;
    line7[1] = 0x0000;    
    
    //Draw password window
    ColorAttrib = EFI_BACKGROUND_BLUE | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib);

    if(SubTitle == NULL) {
        // Draw "_"
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos-3);
        gST->ConOut->OutputString( gST->ConOut, line0);
        gST->ConOut->OutputString( gST->ConOut, line5); 
        gST->ConOut->OutputString( gST->ConOut, line1);
    
        //Draw left and right"|"
        for(i=0; i<4; i++){
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos-2+i);  
            gST->ConOut->OutputString( gST->ConOut, line4);
    
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos+33, CurrYPos-2+i);  
            gST->ConOut->OutputString( gST->ConOut, line4); 
       }
        // Draw "Enter Password" String
        
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-33, CurrYPos-2);
        gST->ConOut->OutputString( gST->ConOut, WinStr1); 
        PasswordPrompt = HiiGetString( gHiiHandle, PromptToken);
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-EfiStrLen(PasswordPrompt)/2, CurrYPos-2);
        gST->ConOut->OutputString( gST->ConOut, PasswordPrompt); 
    
    } else {
        // Draw "_"
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos-4);
        gST->ConOut->OutputString( gST->ConOut, line0);
        gST->ConOut->OutputString( gST->ConOut, line5); 
        gST->ConOut->OutputString( gST->ConOut, line1);
        //Draw left and right"|"
        for(i=0; i<5; i++) {
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos-3+i);
            gST->ConOut->OutputString( gST->ConOut, line4);
            
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos+33, CurrYPos-3+i);
            gST->ConOut->OutputString( gST->ConOut, line4); 
        }
        // Draw the "Enter Password" Prompt String & subtitle string. 
        
        // Draw the "Enter Password" String
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-33, CurrYPos-3);
        gST->ConOut->OutputString( gST->ConOut, WinStr1); 
        PasswordPrompt = HiiGetString( gHiiHandle, PromptToken);
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-EfiStrLen(PasswordPrompt)/2, CurrYPos-3);
        gST->ConOut->OutputString( gST->ConOut, PasswordPrompt); 
        
        // Draw the Subtitle String (Keyboard Layout)
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-33, CurrYPos-2);
        gST->ConOut->OutputString( gST->ConOut, WinStr1); 
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-EfiStrLen(SubTitle)/2, CurrYPos-2);
        gST->ConOut->OutputString( gST->ConOut, SubTitle); 
    }
    // Draw "_"
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos-1);
    gST->ConOut->OutputString( gST->ConOut, line6);  
    gST->ConOut->OutputString( gST->ConOut, line5); 
    gST->ConOut->OutputString( gST->ConOut, line7);
    
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-34, CurrYPos+1);
    gST->ConOut->OutputString( gST->ConOut, line2);
    gST->ConOut->OutputString( gST->ConOut, line5); 
    gST->ConOut->OutputString( gST->ConOut, line3); 

    // Draw Input password space
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib);
    
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-33, CurrYPos);
    gST->ConOut->OutputString( gST->ConOut, WinStr1);
    
    // Draw the Fifth Line:"[    ]"
    ColorAttrib = EFI_BACKGROUND_BLUE | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-33, CurrYPos);
    gST->ConOut->OutputString( gST->ConOut, L"[");
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos+32, CurrYPos);
    gST->ConOut->OutputString( gST->ConOut, L"]");
  
    //  Enable cursor
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-32, CurrYPos);
    gST->ConOut->EnableCursor( gST->ConOut, TRUE );
    
    MemFreePointer( (VOID **)&PasswordPrompt );
    MemFreePointer((VOID **)&line0);
    MemFreePointer((VOID **)&line1);
    MemFreePointer((VOID **)&line2);
    MemFreePointer((VOID **)&line3);
    MemFreePointer((VOID **)&line4);
    MemFreePointer((VOID **)&line5);
    MemFreePointer((VOID **)&line6);
    MemFreePointer((VOID **)&line7);
    return;
}

VOID _OEMDrawPasswordWindow_Setup(UINT16 PromptToken, UINTN PasswordLength, UINTN CurrXPos, UINTN CurrYPos,EFI_STRING SubTitle)
{
    UINTN   OEMCurrXPos = 0x00, OEMCurrYPos = 0x00;
    UINTN   ColorAttrib;

    CO_ORD_ATTRIBUTE Attribute = CA_AttributeLeftBottom;
    CHAR16 *Message=NULL;
    UINT8   i;

    CHAR16  HeaderTitle[] = L"Lenovo BIOS Setup Utility";
    CHAR16 *line0 ,*line1, *line2, *line3, *line4, *line5;


    #ifndef STANDALONE_APPLICATION
        if ( gConsoleControl != NULL )
            gConsoleControl->SetMode( gConsoleControl, EfiConsoleControlScreenText );
    #endif

    // Clear the Screen
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_BLACK );

    //Set desired Mode.
    SetDesiredTextMode();

    //Draw ""
    ColorAttrib = EFI_BACKGROUND_LIGHTGRAY | EFI_LIGHTGRAY;

    if ((gMaxCols==100)&&(gMaxRows==31)){
         for (i = 1; i <= 28; i++){
                OEMCurrXPos = 0;
    //-            OEMCurrYPos = i;
                gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
                gST->ConOut->SetCursorPosition( gST->ConOut, OEMCurrXPos, OEMCurrYPos+i);   
                gST->ConOut->OutputString( gST->ConOut, L"                                                                                                    ");
            }
    }else if ((gMaxCols==80)&&(gMaxRows==25)){
         for (i = 1; i <= 22; i++){
              OEMCurrXPos = 0;
    //-            OEMCurrYPos = i;
              gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
              gST->ConOut->SetCursorPosition( gST->ConOut, OEMCurrXPos, OEMCurrYPos+i);   
              gST->ConOut->OutputString( gST->ConOut, L"                                                                                ");
         }
    }

    line0 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line1 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line2 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line3 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line4 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line5 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );

    line0[0] = BOXDRAW_DOWN_RIGHT;
    line0[1] = 0x0000;

    for(i = 0; i < gMaxCols-2; i++)
        line1[i] = BOXDRAW_HORIZONTAL;
        line1[gMaxCols] = 0x0000;    

    line2[0] = BOXDRAW_DOWN_LEFT;
    line2[1] = 0x0000;    

    line3[0] = BOXDRAW_UP_RIGHT;
    line3[1] = 0x0000;    


    line4[0] = BOXDRAW_UP_LEFT;
    line4[1] = 0x0000;    

    //Draw '|'
    line5[0] = BOXDRAW_VERTICAL;
    line5[1] = 0x0000;    

    ColorAttrib = EFI_BACKGROUND_LIGHTGRAY | EFI_BLUE;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    OEMCurrXPos = 0;
    OEMCurrYPos = 0;
    gST->ConOut->SetCursorPosition( gST->ConOut, OEMCurrXPos, OEMCurrYPos+1);   
    gST->ConOut->OutputString( gST->ConOut, line0);
    gST->ConOut->OutputString( gST->ConOut, line1);
    gST->ConOut->OutputString( gST->ConOut, line2);

    gST->ConOut->SetCursorPosition( gST->ConOut, OEMCurrXPos, gMaxRows-3);   
    gST->ConOut->OutputString( gST->ConOut, line3);
    gST->ConOut->OutputString( gST->ConOut, line1);
    gST->ConOut->OutputString( gST->ConOut, line4);

    for(i=0; i< gMaxRows-5; i++) {
        gST->ConOut->SetCursorPosition( gST->ConOut, 0, 2 + i); 
        gST->ConOut->OutputString( gST->ConOut, line5);

        gST->ConOut->SetCursorPosition( gST->ConOut, gMaxCols-1, 2 + i); 
        gST->ConOut->OutputString( gST->ConOut, line5);
    }

    //Draw "Enter and ESC"

    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_CYAN;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    gST->ConOut->SetCursorPosition( gST->ConOut, gMaxCols/2 - 6, gMaxRows-2); 

    gST->ConOut->OutputString( gST->ConOut, L"Enter");

    gST->ConOut->SetCursorPosition( gST->ConOut, gMaxCols/2 - 6, gMaxRows-1); 
    gST->ConOut->OutputString( gST->ConOut, L"ESC");

    //Draw "Accept" and "Cancel"
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    gST->ConOut->SetCursorPosition( gST->ConOut, gMaxCols/2, gMaxRows-2);   
    gST->ConOut->OutputString( gST->ConOut, L"Accept");

    gST->ConOut->SetCursorPosition( gST->ConOut, gMaxCols/2, gMaxRows-1);   
    gST->ConOut->OutputString( gST->ConOut, L"Cancel");

    //Draw "Lenovo BIOS Setup Utility"
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos- EfiStrLen(HeaderTitle)/2, 0);

    gST->ConOut->OutputString( gST->ConOut, HeaderTitle);
    
    OEMDrawPasswordBox(PromptToken,PasswordLength,CurrXPos,CurrYPos,SubTitle);
    
    MemFreePointer((VOID **)&line0);
    MemFreePointer((VOID **)&line1);
    MemFreePointer((VOID **)&line2);
    MemFreePointer((VOID **)&line3);
    MemFreePointer((VOID **)&line4);
    MemFreePointer((VOID **)&line5);
    return;
}

VOID DrawPswFailWarningBox_Setup()
{
    EFI_INPUT_KEY Key;
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
    AMI_EFIKEYCODE_PROTOCOL *pKeyCodeProtocol;
    AMI_EFI_KEY_DATA        KeyData;
#endif

    EFI_STATUS Status = EFI_SUCCESS;
    UINTN   OEMDrawCurrXPos= gMaxCols/2, OEMDrawCurrYPos= gMaxRows/2;

    CHAR16 *line0;
    CHAR16 *line1;
    CHAR16 *line2;
    CHAR16 *line3;
    CHAR16 *line4;
    CHAR16 *line5;
    CHAR16 *line6;
    CHAR16 *line7;

    UINTN   ColorAttrib;
    UINT8   i;

    CHAR16  HeardForWarning[] = L"     Setup Warning     ";
    CHAR16  WarningContext[] = L"Password Check Failed. ";
    CHAR16  BlankStr[] = L"                       ";
    CHAR16  BlankStr1[] = L"                         ";
    CHAR16  ContinueStr[] = L"[Continue]";

    line0 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line1 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line2 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line3 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line4 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line5 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line6 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );
    line7 = EfiLibAllocateZeroPool( (gMaxCols + 1) * sizeof(CHAR16) );

// Disable cursor
    gST->ConOut->EnableCursor( gST->ConOut, FALSE );

//Draw '?
    line0[0] = BOXDRAW_DOWN_RIGHT;
    line0[1] = 0x0000;

//Draw '-'
    for(i = 0; i < 23; i++)
    line1[i] = BOXDRAW_HORIZONTAL;
    line1[23] = 0x0000;    

//Draw '?'
    line2[0] = BOXDRAW_DOWN_LEFT;
    line2[1] = 0x0000;    

//Draw '|'
    line3[0] = BOXDRAW_VERTICAL;
    line3[1] = 0x0000;    

//Draw '?'
    line4[0] = BOXDRAW_UP_RIGHT;
    line4[1] = 0x0000;    

//Draw '?'
    line5[0] = BOXDRAW_UP_LEFT;
    line5[1] = 0x0000;    

//Draw '?
    line6[0] = BOXDRAW_VERTICAL_RIGHT;
    line6[1] = 0x0000;    

//Draw '?
    line7[0] = BOXDRAW_VERTICAL_LEFT;
    line7[1] = 0x0000; 

    ColorAttrib = EFI_WHITE << 4 | EFI_RED;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );

    gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos-1)-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-4);   
    gST->ConOut->OutputString( gST->ConOut, line0);
    gST->ConOut->OutputString( gST->ConOut, line1);
    gST->ConOut->OutputString( gST->ConOut, line2);

    for (i = 0; i < 5; i++){
    gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos-1)-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-3+i);   
    gST->ConOut->OutputString( gST->ConOut, line3);

    gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos+1)+EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-3+i);   
    gST->ConOut->OutputString( gST->ConOut, line3);
    }

    gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos-1)-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos+2);   
    gST->ConOut->OutputString( gST->ConOut, line4);
    gST->ConOut->OutputString( gST->ConOut, line1);
    gST->ConOut->OutputString( gST->ConOut, line5);

    gST->ConOut->SetCursorPosition( gST->ConOut, OEMDrawCurrXPos-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-3);   
    gST->ConOut->OutputString( gST->ConOut, L"     Setup Warning     ");

    gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos-1)-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-2);   
    gST->ConOut->OutputString( gST->ConOut, line6);
    gST->ConOut->OutputString( gST->ConOut, line1);
    gST->ConOut->OutputString( gST->ConOut, line7);

    gST->ConOut->SetCursorPosition( gST->ConOut, OEMDrawCurrXPos-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos-1);   
    gST->ConOut->OutputString( gST->ConOut, WarningContext);

    gST->ConOut->SetCursorPosition( gST->ConOut, OEMDrawCurrXPos-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos);   
    gST->ConOut->OutputString( gST->ConOut, BlankStr);

    gST->ConOut->SetCursorPosition( gST->ConOut, OEMDrawCurrXPos-EfiStrLen(HeardForWarning)/2, OEMDrawCurrYPos+1);   
    gST->ConOut->OutputString( gST->ConOut, BlankStr);

    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_WHITE;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    gST->ConOut->SetCursorPosition( gST->ConOut, OEMDrawCurrXPos-EfiStrLen(ContinueStr)/2, OEMDrawCurrYPos+1);   
    gST->ConOut->OutputString( gST->ConOut, ContinueStr);

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
    Status = gBS->HandleProtocol(gST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
#endif
    Key.UnicodeChar = 0;

    do
    {
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
        Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, &KeyData );
        Key = KeyData.Key;
#else
        Status = gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
#endif
        if ( ( Key.UnicodeChar == CHAR_NULL ) && ( Key.ScanCode == EFI_SCAN_ESC) ){         //ESC key
            break;
        }else if(( Key.UnicodeChar == CHAR_CARRIAGE_RETURN ) && ( Key.ScanCode == EFI_SCAN_NULL )){
             break;
            }
    } while(1);

    
    // Clear the drawn warning message box.
    ColorAttrib = EFI_BACKGROUND_LIGHTGRAY | EFI_LIGHTGRAY;
    gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    for(i = 0; i <= 6; i++) {
        gST->ConOut->SetCursorPosition( gST->ConOut, (OEMDrawCurrXPos-1)-EfiStrLen(HeardForWarning)/2,OEMDrawCurrYPos-4+i);
        gST->ConOut->OutputString( gST->ConOut, BlankStr1);
    }

    MemFreePointer((VOID **)&line0);
    MemFreePointer((VOID **)&line1);
    MemFreePointer((VOID **)&line2);
    MemFreePointer((VOID **)&line3);
    MemFreePointer((VOID **)&line4);
    MemFreePointer((VOID **)&line5);
    MemFreePointer((VOID **)&line6);
    MemFreePointer((VOID **)&line7);
    
    return;
}

VOID _LEMReportInBox(
        UINTN PasswordLength,
        UINT16 BoxToken,
        UINTN CurrXPos,
        UINTN CurrYPos,
        BOOLEAN bWaitForReturn
        )
{
    EFI_INPUT_KEY Key;
    CHAR16 *BoxStr = L"Invalid Password!!Exceed 3 Times,System Will Be Locked.";
//LEM_D201800516_CZ_CusPSWMode Start	
//    CHAR16 *BoxStr2 = L"Invalid Password!!";
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT
//    CheckPSWCustomerMode(&RetryCount,&CustomerMode);
//    if(CustomerMode){
//        BoxStr = BoxStr2;  
//    }
//#endif
//LEM_D201800516_CZ_CusPSWMode End	
//    DrawBox( CurrXPos, CurrYPos-2,  PasswordLength, 1, EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );

    //Draw Box string
//    if(BoxToken != INVALID_TOKEN)
//    {
//        BoxStr = HiiGetString( gHiiHandle, BoxToken );
//        DrawString( CurrXPos, CurrYPos, BoxStr);
//    }

//    POSTFlushLines( CurrYPos - 2, CurrYPos - 2 );
    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
    gST->ConOut->OutputString( gST->ConOut, BoxStr);

    MemFreePointer((VOID **)&BoxStr);

    if(bWaitForReturn)
    {
        BoxStr = EfiLibAllocateZeroPool((PasswordLength + 1)*sizeof(CHAR16));
        MemFillUINT16Buffer(BoxStr, PasswordLength, L' ');

        Key.UnicodeChar = 0;
        do
        {
            gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
        } while( Key.UnicodeChar != CHAR_CARRIAGE_RETURN );
        
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
        gST->ConOut->OutputString( gST->ConOut, BoxStr);
        gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
        MemFreePointer((VOID **) &BoxStr);
    }
}

/**
    Procedure:  CheckSystemPassword
    Description:Function to check the system password
    
    @param Function to check the system password

    @retval PasswordCheck

**/
BOOLEAN IsMouseSupported(VOID);
BOOLEAN IsSoftKbdSupported(VOID);
UINT32 CheckSystemPassword_LEMWrapper(UINT32 EmptyPasswordType, UINTN *NoOfRetries, UINTN *TimeOut)
{
    UINTN PasswordCheck = AMI_PASSWORD_NONE;
    UINTN CurrXPos, CurrYPos;
    CHAR16 *PasswordEntered;
    UINT32 PasswordInstalled;
    SCREEN_BUFFER *TempScreenBuffer = NULL;
    CHAR16 *BoxStr=NULL;
    UINTN BoxLength = TsePasswordLength;
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8  ColorAttrib;
//LEM_D201800516_CZ_CusPSWMode Start	
//    UINT8       RetryCount = 0;
//    BOOLEAN     CustomerMode = FALSE;
//LEM_D201800516_CZ_CusPSWMode End
    EFI_GUID AmitsePasswordPromptEnterGuid = AMITSE_PASSWORD_PROMPT_ENTER_GUID;
    EFI_GUID AmitsePasswordPromptExitGuid = AMITSE_PASSWORD_PROMPT_EXIT_GUID;
    EFI_GUID gAmiTseUserPasswordValidGuid = AMITSE_USER_PASSWORD_VALID_GUID;
    EFI_GUID gAmiTseAdminPasswordValidGuid = AMITSE_ADMIN_PASSWORD_VALID_GUID;
    EFI_GUID AmitseInvalidPasswordGuid = AMITSE_INVALID_PASSWORD_GUID;
    LEM_KEYBOARD_LAYOUT_PROTOCOL    *LEMKeyboardLayoutProtocol = NULL;
    CHAR16                          *KeyboardLayout= NULL;
    CHAR16                          *ScreenOutputString = NULL;

    EFI_GUID           SetupGuid = SETUP_GUID;
         SETUP_DATA         SetupData;
         UINTN              SetupDataSize = sizeof(SETUP_DATA);
         
    EfiLibNamedEventSignal (&AmitsePasswordPromptEnterGuid);
    // Report the Status code DXE_SETUP_VERIFYING_PASSWORD
    EfiLibReportStatusCode(EFI_PROGRESS_CODE, DXE_SETUP_VERIFYING_PASSWORD,0,NULL,NULL);

    CheckForKeyHook( (EFI_EVENT)NULL, NULL );
    if( IsMouseSupported() && IsSoftKbdSupported())
        CheckForClickHook( (EFI_EVENT)NULL, NULL );//EIP 62763 : Checking for mouse and softkbd.

    gST->ConIn->Reset( gST->ConIn, FALSE );
//LEM_D20170526_CZ_StopMousewhencheckPW Start	
    MouseStop();
 //LEM_D20170526_CZ_StopMousewhencheckPW End	
    
    Status = InitEsaTseInterfaces ();
    if (!EFI_ERROR (Status))
    {
        UINTN NoOfRetries = 3;

        if (gPswConfirmFlags & LEMPSWPOSTFlag)
        {
            if( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ADMIN )
                PasswordCheck = gEsaInterfaceForTSE->CheckSystemPassword (POST_PASSWORD_SYSTEM_SECURITY_ADMIN, &NoOfRetries, NULL);
            else
                PasswordCheck = gEsaInterfaceForTSE->CheckSystemPassword (POST_PASSWORD_SYSTEM_SECURITY_POWERON, &NoOfRetries, NULL);
        }
        else
        {
             PasswordCheck = gEsaInterfaceForTSE->CheckSystemPassword (AMI_PASSWORD_USER, &NoOfRetries, NULL);
        }
            
        gPasswordType = (UINT32)PasswordCheck; // setting the gPasswordType in Esa Boot Only.
        if ( SMPCheckStatus == TRUE ) gPasswordType |= AMI_PASSWORD_ADMIN ;
    }
    else
    {
    
        // Copy the contents of Active buffer so password code can use it
        TempScreenBuffer = EfiLibAllocateZeroPool( sizeof(SCREEN_BUFFER) );
        if(TempScreenBuffer != NULL)
            MemCopy(TempScreenBuffer, gActiveBuffer, sizeof(SCREEN_BUFFER));
    
        BoxStr = HiiGetString( gHiiHandle, STRING_TOKEN(STR_ERROR_PSWD));
        if ( BoxStr ){
            if ((TestPrintLength( BoxStr ) / NG_SIZE) > BoxLength ){
                BoxLength = TestPrintLength( BoxStr ) / NG_SIZE;
            }
        }
        MemFreePointer((VOID**) &BoxStr );
    
        //lenvo style password start
        CleanUpLogo();
        ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
        SetDesiredTextMode();
        
    //    Status = SetInvaldBgrtStatusFlag();
    
        Status = pBS->LocateProtocol(&gLenovoKeyboardLayoutProtocolGuid, \
                                                 NULL,\
                                                 &LEMKeyboardLayoutProtocol);
        if(!EFI_ERROR(Status)) {
            KeyboardLayout = LEMKeyboardLayoutProtocol->LenovoGetKeyboardLayoutLang(LEMKeyboardLayoutProtocol);
            LEM_DEBUG((DEBUG_VERBOSE,"\n KeyboardLayout:%s", KeyboardLayout));
            if(KeyboardLayout != NULL) {
                ScreenOutputString = EfiLibAllocatePool(50*sizeof(CHAR16));
                MemSet( (VOID*)ScreenOutputString , 50*sizeof(CHAR16), 0x00);
                Swprintf(ScreenOutputString, L"Keyboard Layout: %s",KeyboardLayout);
				if(KeyboardLayout != NULL) {
                	pBS->FreePool(KeyboardLayout);
            	}
            }
        }
        //Draw password window    
    
        if (gPswConfirmFlags & LEMPSWPOSTFlag) {
    #ifndef STANDALONE_APPLICATION
        if ( gConsoleControl != NULL )
            gConsoleControl->SetMode( gConsoleControl, EfiConsoleControlScreenText );
    #endif
    //-     gMaxRows = 31; gMaxCols = 100;
            ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
            SetDesiredTextMode();
    
            CurrXPos = 0;   CurrYPos = 0;
    
            ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
            gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );
    
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);
    
            if( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ADMIN ) {
                gST->ConOut->OutputString( gST->ConOut, L"System Security: Supervisor Password Required");
                gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos+1);
                if(ScreenOutputString != NULL) {
                    pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
                    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos+2);
                }
                gST->ConOut->OutputString( gST->ConOut, L"Enter System Supervisor Password and Press <Enter>:");
        
            } else {
                gST->ConOut->OutputString( gST->ConOut, L"System Security: Power-On Password Required");
                gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos+1);
                if(ScreenOutputString != NULL ) {
                    pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
                    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos+2);
                }
                gST->ConOut->OutputString( gST->ConOut, L"Enter System Power-On Password and Press <Enter>:");
            }
            CurrXPos = 0;   CurrYPos = (ScreenOutputString != NULL) ? 3 : 2;
    
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);
            gST->ConOut->EnableCursor( gST->ConOut, TRUE );
    
        } else {
            //Draw password window
            //---_DrawPasswordWindow(STRING_TOKEN(STR_PASSWORD_PROMPT), BoxLength, &CurrXPos, &CurrYPos);
            CurrXPos = gMaxCols/2;   CurrYPos = gMaxRows/2;
            if (gMaxRows == 24) gMaxRows = 25;
            
            _OEMDrawPasswordWindow_Setup(STRING_TOKEN(STR_PASSWORD_PROMPT), SETUP_PASSWORD_LENGTH, CurrXPos, CurrYPos, ScreenOutputString);
            //end
        }
    
        PasswordEntered = EfiLibAllocatePool((TsePasswordLength + 1)*sizeof(CHAR16));
        PasswordInstalled = PasswordCheckInstalled();
        PasswordCheck = AMI_PASSWORD_NONE;
    //LEM_D201800516_CZ_CusPSWMode Start	
    //#if defined LEMPapPop_SUPPORT && LEMPapPop_SUPPORT
    //    Status = CheckPSWCustomerMode(&RetryCount,&CustomerMode);
    //    
    //    if(CustomerMode){
    //        if(RetryCount == 2){
    //           *NoOfRetries = ~1;    
    //        }else{
    //            *NoOfRetries = RetryCount;  
    //        }
    //    }   
    //#endif
    //LEM_D201800516_CZ_CusPSWMode End	 
        //Give retries based on NoOfRetries
        while(*NoOfRetries)
        {
            //In case that input SVP but need POP check when select boot device .
            PasswordCheck = AMI_PASSWORD_NONE;
            SMPCheckStatus = FALSE ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] TSE Password check process entry \n" )) ;
        //EIP:51621 Handling ESC key for the the input password
            Status = _LemGetPassword (PasswordEntered, TsePasswordLength, CurrXPos, CurrYPos, TimeOut);
            if (EFI_ABORTED == Status)      //Status should be aborted, success or timeout. If time out we should not go for another iteration
            {                               //If user presses ESC TSE handle that as invalid case so let it for another iteration.  
                break;//continue;                   
            }
            else if (EFI_TIMEOUT == Status)
            {
                break;                      //EIP 62754; Breaking if time out occurs
            }
            PasswordCheck = PasswordAuthenticate( PasswordEntered );
            if(PasswordCheck != AMI_PASSWORD_ADMIN){//Check SMP only when SVP check failed  ,
                if(SMPAuthenticate(PasswordEntered)){//Also for the case that SMP&SVP are the same
                    SMPCheckStatus = TRUE;          //Two situations was considered
                    PasswordCheck = AMI_PASSWORD_NONE;
                }
            }
            PasswordCheck &= PasswordInstalled;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PasswordCheck = %x ,SMPCheckStatus = %x \n",PasswordCheck,SMPCheckStatus )) ;
            if((PasswordEntered[0] == L'\0') && (AMI_PASSWORD_NONE == PasswordCheck))
            {
                //Honour EmptyPasswordType
                if(
                    (!(PasswordInstalled & AMI_PASSWORD_USER ))&&
                    (EmptyPasswordType & AMI_PASSWORD_USER)
                    )
                    PasswordCheck = AMI_PASSWORD_USER;
                if(//SVP not installed , up the password privilege 
                    (!(PasswordInstalled & AMI_PASSWORD_ADMIN ))&&
                    (EmptyPasswordType & AMI_PASSWORD_ADMIN)
                    )
                    PasswordCheck = AMI_PASSWORD_ADMIN;
            }
    
    //LEM_D20150701_FL_ReqPapBeforePopupMenu Start
            /*if( ( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ADMIN )
                    && ( (AMI_PASSWORD_ADMIN == PasswordCheck) || SMPCheckStatus ) )
                break;*/
            Status = pRS->GetVariable ((CHAR16 *)L"Setup",
                            &SetupGuid,
                            NULL,
                            &SetupDataSize,
                            &SetupData
                            ) ;
            LEM_DEBUG (( DEBUG_ERROR, " GetVariable Setup = %r \n",Status));
            LEM_DEBUG (( DEBUG_VERBOSE , 
                       "[LEM]PasswordCheck = %x ,SMPCheckStatus = %x\n" ,PasswordCheck, SMPCheckStatus)) ;
            
            if( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ADMIN )
            {
                //UINTN PasswordCheckForF12 = AMI_PASSWORD_NONE;
                //PasswordCheckForF12 = PasswordAuthenticate( PasswordEntered );
                if ((PasswordInstalled & AMI_PASSWORD_ADMIN ))
                {
                    if( AMI_PASSWORD_ADMIN == PasswordCheck ) break ;
                    //if( (SMPCheckStatus == TRUE) && (SetupData.AccessSecuritySettings == 1) ) break;
                }
                else if ( SMPCheckInstalled() )
                {
                    if( SMPCheckStatus == TRUE ) break;
                }
                else if ( PasswordInstalled & AMI_PASSWORD_USER )
                {
                    if( AMI_PASSWORD_USER == PasswordCheck ) break ;
                }
                
                if ((1 == *NoOfRetries) && (AMI_PASSWORD_USER == PasswordAuthenticate(PasswordEntered)) )
                {
                    EFI_INPUT_KEY  Key;
                    CHAR16         *BoxStr  = L"Supervisor Password required but Power-On Password input.Press Enter to switch back normal boot.";
                    UINT16         PcdLnvRequirePswAtReadyToBoot = 0;
                    PasswordCheck = AMI_PASSWORD_USER ;
                    PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
                    if( PcdLnvRequirePswAtReadyToBoot & BIT0 )
                    {
                        PcdLnvRequirePswAtReadyToBoot |= BIT3 ; 
                        PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
                    }
                    gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
                    gST->ConOut->OutputString( gST->ConOut, BoxStr);
                    Key.UnicodeChar = 0;
                    do
                    {
                        gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
                    } while( Key.UnicodeChar != CHAR_CARRIAGE_RETURN );
                    break;
                }
            }
            else if( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_USER && AMI_PASSWORD_USER == PasswordCheck )
                break;
            else if( (gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ANY && AMI_PASSWORD_NONE != PasswordCheck )
                break;
    //        if(AMI_PASSWORD_NONE != PasswordCheck)
    //            break;
    //LEM_D20150701_FL_ReqPapBeforePopupMenu End
            else if((gPswConfirmFlags & AMI_PASSWORD_ANY) != AMI_PASSWORD_ADMIN && SMPCheckStatus ) 
                break;
            //else{ //delete the else due to the Increase in the first if content
                LEM_DEBUG (( DEBUG_VERBOSE , "  [LEM] Doesn't meet any request , report error \n" )) ;
                SMPCheckStatus = FALSE ;
                PasswordCheck = AMI_PASSWORD_NONE;  //LEM_D20150701_FL_ReqPapBeforePopupMenu
                //lenovo style password start
                //if (1 == *NoOfRetries) // Do not wait for key if it is the lastest try
                //    _ReportInBox( TsePasswordLength, STRING_TOKEN(STR_ERROR_PSWD), CurrXPos, CurrYPos, FALSE);
                //else
                //    _ReportInBox( TsePasswordLength, STRING_TOKEN(STR_ERROR_PSWD), CurrXPos, CurrYPos, TRUE);
                if(1 == *NoOfRetries)  break;//retry conunt is exceed
                
                
                if (gPswConfirmFlags & LEMPSWPOSTFlag) {
                    _LEMReportInBox( TsePasswordLength, STRING_TOKEN(STR_ERROR_PSWD), CurrXPos, CurrYPos, TRUE);
                } else {  
                    DrawPswFailWarningBox_Setup();
                    OEMDrawPasswordBox(STRING_TOKEN(STR_PASSWORD_PROMPT), SETUP_PASSWORD_LENGTH, CurrXPos, CurrYPos, ScreenOutputString);
                } //end
                
            //}
              
            (*NoOfRetries)--;
        }

        MemFreePointer((VOID **)&PasswordEntered);
        
        if(ScreenOutputString != NULL) {
            pBS->FreePool(ScreenOutputString);
        }
        
        StoreEscKeyFlag.ESCKeyPressFlag = 0x00;

        if (ECSPressRunIntoSetupFlag){        
             PasswordCheck = AMI_PASSWORD_USER;
             
             StoreEscKeyFlag.ESCKeyPressFlag = 0x01;
             if((gPswConfirmFlags & AMI_PASSWORD_ANY) == AMI_PASSWORD_ADMIN)
             {
                 UINT16          PcdLnvRequirePswAtReadyToBoot = 0;
                 PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
                 PcdLnvRequirePswAtReadyToBoot |= BIT3 ; 
                 PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
             }
        }                                    

        //Also set this var as some setup items will use it.
        LEM_DEBUG (( DEBUG_VERBOSE , "  [TXT] StoreEscKeyFlag = %x \n" , StoreEscKeyFlag.ESCKeyPressFlag )) ;
        Status = gRT->SetVariable( SetupPwdEscKeyPressedVarName ,&gLenovoGlobalVariableGuid,EFI_VARIABLE_BOOTSERVICE_ACCESS,sizeof(ESCKEYPRESS_FLAG),&StoreEscKeyFlag);
        if ( StoreEscKeyFlag.ESCKeyPressFlag == 0x1 )
        {
            GetPswOperPrivilege (
                    ConvertPswLevel ( AMI_PASSWORD_NONE , FALSE ) ,
                    ConvertStoredPswSts ( PasswordInstalled ,
                            SMPCheckInstalled() )
                                    ) ;
        }
        else
        {
            GetPswOperPrivilege (
                    ConvertPswLevel ( PasswordCheck , SMPCheckStatus ) ,
                    ConvertStoredPswSts ( PasswordInstalled ,
                            SMPCheckInstalled() )
                                    ) ;
        }

        if(AMI_PASSWORD_NONE == PasswordCheck && !SMPCheckStatus)
        {
            EfiLibNamedEventSignal (&AmitseInvalidPasswordGuid);
            EfiLibReportStatusCode(EFI_ERROR_CODE| EFI_ERROR_MAJOR, DXE_INVALID_PASSWORD,0,NULL,NULL);

            //lenovo style passwrod start
            LEMLogPswInvalidError();
            SetDesiredTextMode();
            gST->ConOut->EnableCursor( gST->ConOut, FALSE );              
            LemErrorMessageHaltSystem(FALSE);
            //Report Invalid password
    //        _ReportInBox( TsePasswordLength, STRING_TOKEN(STR_ERROR_PSWD), CurrXPos, CurrYPos, FALSE);
            //end
        }
        else
        {
            MouseStop();
            ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
            DoRealFlushLines();
            MouseRefresh();
    //LEM_D20140504_IG_EscPOPIssue Start
            if (!ECSPressRunIntoSetupFlag){  
                if ( !(PasswordInstalled & AMI_PASSWORD_ADMIN) && !SMPCheckInstalled() )
                    PasswordCheck = AMI_PASSWORD_ADMIN;
            }
    //LEM_D20140504_IG_EscPOPIssue End
            if ( SetEnterWithSysMgmtPsw() ) PasswordCheck = AMI_PASSWORD_ADMIN ;
            SetPasswordType( (UINT32)PasswordCheck );
            if ( SMPCheckStatus == TRUE ) gPasswordType |= AMI_PASSWORD_ADMIN ;

            if(AMI_PASSWORD_ADMIN == PasswordCheck)
                EfiLibNamedEventSignal (&gAmiTseAdminPasswordValidGuid);

            if(AMI_PASSWORD_USER == PasswordCheck)
                EfiLibNamedEventSignal (&gAmiTseUserPasswordValidGuid);
        }

        EfiLibNamedEventSignal (&AmitsePasswordPromptExitGuid);

        //Copy the original active buffer contents
        if(TempScreenBuffer != NULL)
        {
            MemCopy(gActiveBuffer, TempScreenBuffer, sizeof(SCREEN_BUFFER));
            MemFreePointer((VOID **) &TempScreenBuffer);
        }
    //LEM_D20170526_CZ_StopMousewhencheckPW Start    
        MouseRefresh();
    //LEM_D20170526_CZ_StopMousewhencheckPW End  
    }

    return ((UINT32)PasswordCheck);
}
 
/**
    Procedure:  _GetPassword
    Description:Function to get password from the user
    
    @param CHAR16 *PasswordEntered, UINTN PasswordLength, UINTN CurrXPos,
            UINTN CurrYPos, UINTN *pTimeOut

    @retval  

**/
EFI_STATUS _LemGetPassword(
        CHAR16 *PasswordEntered,
        UINTN PasswordLength,
        UINTN CurrXPos,
        UINTN CurrYPos,
        UINTN *pTimeOut
        )
{
    EFI_INPUT_KEY Key = {0,0};
    UINTN StrIndex;
    CHAR16 *StrStar;
    UINTN i;
    volatile BOOLEAN bTimeOut = FALSE;
    UINTN TimeOutValue;
    EFI_EVENT timer;
    EFI_STATUS Status;

    UINTN   ColorAttrib;
    CHAR16  WinStr3[] = L"                                                                ";
    BOOLEAN POSTPOPCheckFlag =FALSE;
    UINTN   Index;
    EFI_TPL CurrentTpl = 0; //LEM_D20150731_FL_UsbKbdHotPlug

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL

    AMI_EFI_KEY_DATA    KeyData;
    AMI_EFIKEYCODE_PROTOCOL *pKeyCodeProtocol;

    Status = gBS->HandleProtocol(gST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if (EFI_ERROR(Status)) return Status;
#endif  

    MemSet( PasswordEntered, (PasswordLength + 1)*sizeof(CHAR16), 0 );
    StrStar = EfiLibAllocatePool((PasswordLength + 1)*sizeof(CHAR16));
    StrIndex = 0;

    do
    {
        TimeOutValue = pTimeOut ? *pTimeOut : 0;

        if(TimeOutValue)
        {
            timer = NULL;
            Status = TimerCreateTimer( &timer, SetPwdTimeOut, (VOID *)&bTimeOut, TimerRelative, TimeOutValue * TIMER_ONE_SECOND, EFI_TPL_NOTIFY );
        }

//LEM_D20150731_FL_UsbKbdHotPlug Start
        CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
        pBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
        
        // While the timeout has not expired
        while ( ! bTimeOut )
        {
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
         gBS->WaitForEvent( 1, &pKeyCodeProtocol->WaitForKeyEx, &Index );
         Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, &KeyData );
         Key = KeyData.Key;
#else
         gBS->WaitForEvent( 1, &gST->ConIn->WaitForKey, &Index );
         Status = gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
#endif
            if ( !(EFI_ERROR(Status)) )
                break;
        }
        
//LEM_D20150731_FL_UsbKbdHotPlug Start
        pBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
        pBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
        
        if(TimeOutValue)
            TimerStopTimer( &timer );

        if(bTimeOut)
        {
            Status = gST->ConIn->Reset( gST->ConIn, FALSE );
            MemFreePointer((VOID **)&StrStar);
            PasswordEntered[0] = L'\0';
            break;
        }

        switch (Key.UnicodeChar)
        {
            case CHAR_NULL:
                if (Key.ScanCode == SCAN_ESC) 
                {
                    Status = gST->ConIn->Reset( gST->ConIn, FALSE );
                    
                    ECSPressRunIntoSetupFlag = TRUE;
                    
                    MemFreePointer((VOID **)&StrStar);
                    PasswordEntered[0] = L'\0';
                    return EFI_ABORTED;
                }
                break;

            case CHAR_CARRIAGE_RETURN:
                Status = gST->ConIn->Reset( gST->ConIn, FALSE );
                MemFreePointer((VOID **)&StrStar);
                return EFI_SUCCESS;

            case CHAR_BACKSPACE:
                if ( StrIndex != 0 )
                    PasswordEntered[--StrIndex] = L'\0';    
                break;
            
            default:

#if (TSE_USE_AMI_EFI_KEYCODE_PROTOCOL && SETUP_STORE_EFI_KEY_PASSWORD)
          if ( StrIndex < PasswordLength  )
                PasswordEntered[StrIndex++] = (0x8000)^(CHAR16)(KeyData.EfiKey);
#else
//need to mask Alt & Ctrl combination key for Lenovo
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
          //-if(ShiftCtrlIsPressed(KeyData))   break;
#endif //TSE_USE_AMI_EFI_KEYCODE_PROTOCOL 

          if ( /*CharIsAlphaNumeric*/CheckIsAllowedPasswordChar(Key.UnicodeChar) && ( StrIndex < PasswordLength ) )
                    PasswordEntered[StrIndex++] = Key.UnicodeChar;
#endif
                break; 
        }
        LEM_DEBUG (( DEBUG_VERBOSE , "Input Char is %c\nInput Password is %s\nInput Password Length is %d\n" ,
                    Key.UnicodeChar , PasswordEntered , StrIndex )) ;

        //Draw stars for entered characters
        for ( i = 0; i < PasswordLength; i++ )
            StrStar[i] = (i<StrIndex) && (i<LEM_PASSWORD_VISIBLE_LENGTH) ? L'*': L'\0';
            StrStar[PasswordLength] = L'\0';
            
        if (gPswConfirmFlags & LEMPSWPOSTFlag){
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
            gST->ConOut->OutputString( gST->ConOut, L"                                                                ");
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos, CurrYPos);   
            gST->ConOut->OutputString( gST->ConOut, StrStar);
        }else{
            ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
            gST->ConOut->SetAttribute( gST->ConOut, ColorAttrib );

            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-32, CurrYPos);   
            gST->ConOut->OutputString( gST->ConOut, WinStr3);
  
            gST->ConOut->SetCursorPosition( gST->ConOut, CurrXPos-32, CurrYPos);   
            gST->ConOut->OutputString( gST->ConOut, StrStar);
        }
         
    }
    while( 1 );

    *pTimeOut = 0;
    return EFI_TIMEOUT;
}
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
