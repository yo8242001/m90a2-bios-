//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
 

#include "Efi.h"
#include "setupdata.h"
#include "AMITSEElinks.h"
#include "TseElinks.h"
#include "Include/Protocol/AMIPostMgr.h"
#include "LogoLib.h"
#include "Token.h"
#include "Include/AMIVfr.h"
#include "variable.h"

#if TSE_BUILD <= 0x1275
// GOP Splitter supported starting AMI_MODULE_PKG_VERSION >= 48 
#ifdef GraphicsSplitter_SUPPORT
#include "Protocol/AmiGraphicsSplitterModeChange.h"
EFI_GUID gAmiGraphicsSplitterModeChangeProtocolGuid = AMI_GRAPHICS_SPLITTER_MODE_CHANGE_PROTOCOL_GUID;
#else  
EFI_GUID gAmiGraphicsSplitterModeChangeProtocolGuid = { 0xc9a2603a, 0xd5d6, 0x4b64, { 0x83, 0x2b, 0x1a, 0xc, 0xb2, 0x41, 0x96, 0x69 } };
#endif
//GOP splitter is unsupported, update to TSE_1276
BOOLEAN IsSetupUseGopSplitter(void) {return 0;}
#endif

VOID *gApp =NULL;

UINT16 GetSpecialCtrlToken(VOID* handle, CHAR16 *String);

#if TSE_BUILD <= 0x1269
BOOLEAN IsEvaluateDefaults4FirstBoot = FALSE;
BOOLEAN UpdateDefaults4FirstBoot = FALSE;
#endif

#ifndef TSE_CACHE_PLATFORM_LANG  // to avoid build error with TSE modules lower than 1259.

CHAR16  gCachePlatformLang[20];
BOOLEAN   IsTseCachePlatformLang (VOID)
{
	return FALSE;
}

#endif

#ifndef DEFAULT_CONDITIONAL_EXPRESSION_SUPPORT // to avoid build error with TSE modules lower than 1256.

BOOLEAN IsDefaultConditionalExpression(VOID)
{
	return FALSE;
}

#endif

#ifndef TSE_UEFI_26_FEATURES_SUPPORT
BOOLEAN IsTseUefi26FeaturesSupport(void)
{
	return FALSE;
}
#endif

#ifndef TSE_DEVICE_PATH_TO_TEXT_PROTOCOL_SUPPORT
BOOLEAN IsTseDevicePathToTextProtocolSupport(void)
{
	return FALSE;
}
#endif

//////ESA boot only porting starts/////////////


BOOLEAN DoBootDelBootOption (VOID *popupSel)
{
	return FALSE;
}

BOOLEAN DoDriverDelDriverOption(VOID *popupSel)
{
	return FALSE;
}

#if TSE_BUILD < 0x1259

typedef struct _DYNAMIC_PAGE_GROUP
{
    UINT16  Count;
}DYNAMIC_PAGE_GROUP;

DYNAMIC_PAGE_GROUP *gDynamicPageGroup = (DYNAMIC_PAGE_GROUP *)NULL ;
UINT16 gCurrDynamicPageGroup = 0 ;
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	_SpecialFixupAddBootOption
//
// Description:	function to fixup the adding of a boot device option
//
// Input:		CONTROL_INFO *control,
//
// Output:		None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
typedef struct _FS_DATA
{
	CHAR16	*FsId;
    EFI_DEVICE_PATH_PROTOCOL *FsPath;
}
FS_DATA;
extern UINT8 UefiGetIfrLength(VOID *IfrPtr);
extern UINTN 	gFsCount;
extern VOID* UefiCreateOneOfWithOptionsTemplate(UINTN OptionCount, CONTROL_INFO *CtrlInfo);
extern VOID UefiUpdateControlVarOffset(VOID *IfrPtr, UINT16 Value);
#define	STRUCT_OFFSET(type, field)	(UINTN)&(((type *)0)->field)
extern UINT16 HiiAddString( VOID* handle, CHAR16 *string );
extern VOID MemCopy( VOID *dest, VOID *src, UINTN size );
extern VOID UefiSetOneOfOption(VOID *IfrPtr, UINT64 Value, UINT32 Size, UINT8 Flag, UINT16 Option);
extern VOID UefiAddEndOp(VOID *IfrPtr);
extern UINT16 UefiGetHelpField(VOID *IfrPtr);
extern FS_DATA *gFsList;
#define BOOT_OPTION_SIZE sizeof(UINT16)
VOID _SpecialFixupAddBootOption( CONTROL_INFO *control)
{
	VOID *ifrPtr, *templatePtr, *oneOf;
	VOID *tempPtr;
	UINTN i,  length = 0;

	ifrPtr = (VOID *)control->ControlPtr;
   	length = UefiGetIfrLength(ifrPtr);
  	//Create one one_of_option for each file sys
	tempPtr = UefiCreateOneOfWithOptionsTemplate( gFsCount, control );
	if ( tempPtr == NULL )
		return;

	UefiUpdateControlVarOffset(control, STRUCT_OFFSET(NEW_BOOT_OPTION, SelFs));

	templatePtr = (UINT8*)ifrPtr + length;
	oneOf = (UINT8*)tempPtr + length;
  	length = UefiGetIfrLength(templatePtr);

	for ( i = 0; i < gFsCount; i++)
	{
    UINT16 option = 0;
    UINT8 flag = 0;

    MemCopy( oneOf, templatePtr, length );
    // Add one of option
		option = GetSpecialCtrlToken( control->ControlHandle, gFsList[i].FsId);
    UefiSetOneOfOption(oneOf, (UINT16)i, BOOT_OPTION_SIZE, flag, option);
     	oneOf = (UINT8*)oneOf +length;

	}

  // Add an End op to close scope of the One of control
  UefiAddEndOp(oneOf);
	ifrPtr = control->ControlPtr;
	control->ControlHelp = UefiGetHelpField(ifrPtr);
}

VOID DoAddBootOptionFixup( CONTROL_INFO *newControlInfo )
{
	_SpecialFixupAddBootOption(newControlInfo);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	_SubMenuAmiCallback
//
// Description:	Function implemented to handle the Exit page 
//				options using Elinks.
//
// Input:		UINT16 value - index of the exit page option
//
// Output:		TRUE
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EXIT_PAGE_OPTIONS gExitPageOptions[END_OF_EXIT_PAGE_OPTION_LIST];
BOOLEAN _SubMenuAmiCallback( UINT16 value )
{
	UINT8 idx=0;

	for(idx=0;idx<(sizeof(gExitPageOptions)/sizeof(EXIT_PAGE_OPTIONS));idx++)
	{
		if( gExitPageOptions[idx].OptIdx == END_OF_EXIT_PAGE_OPTION_LIST ) {
			break;
		}
		else if(value == gExitPageOptions[idx].OptIdx) {
			gExitPageOptions[idx].ExitPageCallBack();
			break;
		}
	}

	return TRUE;
}

EFI_STATUS ShowDriverHealthConfigForm (PAGE_INFO *pageInfo)
{
	return EFI_UNSUPPORTED;
}

VOID StyleOverRideComponent(VOID){}

void SendFormSetupLoop(void);
BOOLEAN IsESASetupFormBrowserSupport(VOID);
EFI_STATUS MainSetupLoop( VOID )
{
	if(IsESASetupFormBrowserSupport())
	    SendFormSetupLoop(); // for SendForm before setup
	return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:		ShowPostMenu
//
// Description:		Function to show menu 
//				
// Input:		IN CHAR16 *Title, IN POSTMENU_TEMPLATE *MenuData, IN UINT32 menucount, OUT UINT16  *pSelection
//
// Output:		STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ShowPostMenu(
	IN VOID		*HiiHandle, 	
    	IN UINT16 	TitleToken, 
    	IN UINT16 	LegendToken,	  
    	IN POSTMENU_TEMPLATE *MenuData,
    	IN UINT16 	MenuCount,
    	OUT UINT16  	*pSelection
)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS ShowPostMsgBox(IN CHAR16  *MsgBoxTitle,IN CHAR16  *Message,IN UINT8  MsgBoxType, UINT8 *pSelection)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS ShowInfoBox(IN CHAR16  *InfoBoxTitle, IN CHAR16  *Message, IN UINTN   TimeLimit, EFI_EVENT  *RetEvent)
{
    return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//--------------------------------------------------------------------------
//
// Name:	     ShowPostTextBox
//
// Description:  Function to display text entry interface
// 
//
// Input:   IN VOID    *HiiHandle,
//    		IN UINT16 	TitleToken,
//    		IN TEXT_INPUT_TEMPLATE *InputData,
//          IN UINT16 	ItemCount,
//          IN DISPLAY_TEXT_KEY_VALIDATE ValidateKeyFunc
//
// Output: EFI_STATUS 
//
//--------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ShowPostTextBox(
    IN VOID	    *HiiHandle, 	
    IN UINT16 	TitleToken, 
    IN TEXT_INPUT_TEMPLATE *InputData,
    IN UINT16 	ItemCount,
    IN DISPLAY_TEXT_KEY_VALIDATE FilterKeyFunc
)
{
    return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ShowPostMsgBoxEx
//
// Description:	Function to show messagebox 
//				
// Input:		IN CHAR16  *MsgBoxTitle,IN CHAR16  *Message,IN UINT8  MsgBoxType, UINT8 *pSelection
//
// Output:		STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ShowPostMsgBoxEx(
IN CHAR16			*Title,
    IN CHAR16			*Message,
    IN CHAR16			*Legend,
    IN MSGBOX_EX_CATAGORY	MsgBoxExCatagory,
    IN UINT8	 		MsgBoxType,
    IN UINT16			*OptionPtrTokens,	
    IN UINT16	 		OptionCount,		
    IN AMI_POST_MGR_KEY		*HotKeyList, 		
    IN UINT16 			HotKeyListCount, 
    OUT UINT8			*MsgBoxSel,
    OUT AMI_POST_MGR_KEY	*OutKey
)
{
    return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ShowPostProgress
//
// Description:	Function to display the progress bar 
//
// Input:	IN UINT8	ProgressBoxState - Progress bar state 
//    		IN CHAR16	*Title		 - Progress bar title 	
//    		IN CHAR16	*Message,	 - Progress bar message string
//    		IN CHAR16	*Legend,	 - Progress bar legend string
//    		IN UINTN 	Percent,	 - Percent Complete (0 - 100)
//    		IN OUT VOID	**Handle,	 - HANDLE. Valid Handle for update and close
//    		OUT AMI_POST_MGR_KEY	*OutKey  - Out Key
//
// Output:	EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ShowPostProgress(
    IN UINT8			ProgressBoxState, 
    IN CHAR16			*Title,
    IN CHAR16			*Message,
    IN CHAR16			*Legend,	
    IN UINTN 			Percent,	
    IN OUT VOID			**Handle,	
    OUT AMI_POST_MGR_KEY	*OutKey
)
{
    return EFI_UNSUPPORTED;
}

VOID BootOnlyUpdateVersionString( VOID );
VOID StyleUpdateVersionString( VOID )
{
	BootOnlyUpdateVersionString();
}

/*
 VOID MiniSetupUIExit(VOID)
{
}
*/

#ifndef STYLE_STD_MAX_ROWS
#define	STYLE_STD_MAX_ROWS	24
#endif

#ifndef STYLE_STD_MAX_COLS
#define	STYLE_STD_MAX_COLS	80
#endif

#ifndef STYLE_CLEAR_SCREEN_COLOR
#define	STYLE_CLEAR_SCREEN_COLOR	(EFI_BACKGROUND_BLACK | EFI_WHITE)
#endif

UINTN StyleGetStdMaxRows(VOID)
{
	return STYLE_STD_MAX_ROWS;
}

UINTN StyleGetStdMaxCols(VOID)
{
	return STYLE_STD_MAX_COLS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckEnableQuietBoot
//
// Description:	This function Enables/Disables QuietBoot Based on
//              TSE_BOOT_ONLY_SPLASH_LOGO_SUPPORT SDL Token. 
//				Only Part for BootOnly TSE Binary	
// Input:		None
//
// Output:		none
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern BOOLEAN gQuietBoot;
BOOLEAN ItkSupport(VOID);
VOID GetAMITSEVariable(VOID **mSysConf, UINT8 **setup, UINTN *VarSize);
VOID MemFreePointer (VOID **ptr);
#define	STRUCT_OFFSET(type, field)	(UINTN)&(((type *)0)->field)
VOID CheckEnableQuietBoot( VOID )
{
#ifndef STANDALONE_APPLICATION
	if(ItkSupport())
	    gQuietBoot = TRUE;
	else
	{
		UINT8 *setupvar=NULL;
		UINT8 *setup=NULL;
		UINTN size = 0;
		UINTN offset;
	
		GetAMITSEVariable((VOID**)&setup,&setupvar,&size);
	
		offset = STRUCT_OFFSET( AMITSESETUP, AMISilentBoot );
		if ( ( setup == NULL ) || ( size < offset ) )
			gQuietBoot = FALSE;
		else
			gQuietBoot = (BOOLEAN)setup[offset];
	
		if(setupvar)
//cppcheck-suppress autovarInvalidDeallocation
			MemFreePointer( (VOID **)&setupvar );
		else
//cppcheck-suppress autovarInvalidDeallocation
			MemFreePointer( (VOID **)&setup );
	}
#endif //#ifndef STANDALONE_APPLICATION
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	StyleGetTextMode
//
// Description:	to get the test mode
//
// Input:		Rows - Max. row number
//				Cols - Max. Column number
//
// Output:	Text Mode
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern EFI_SYSTEM_TABLE *gST;
UINTN StyleGetTextMode( UINTN Rows, UINTN Cols )
{
	EFI_STATUS Status;
	INT32 i;
	UINTN ModeRows, ModeCols;

	for ( i = 0; i < gST->ConOut->Mode->MaxMode; i++ )
	{
		Status = gST->ConOut->QueryMode( gST->ConOut, i, &ModeCols, &ModeRows );
		if ( EFI_ERROR( Status ) )
			continue;

		if ( ( Cols <= ModeCols ) && ( Rows <= ModeRows ) )
			return i;
	}

	// return MaxMode if the mode wasn't found
	return i;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	StyleGetDateFormat	
//
// Description:	Function to get date format
//
// Input:		VOID
//
// Output:		BOOLEAN 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINTN StyleGetDateFormat(VOID)
{
	#ifdef STYLE_OEM_DATE_FOMAT
   		return OEMStyleGetDateFormat();
	#else
   		return STYLE_DATE_FORMAT;
	#endif
}




BOOLEAN SetupDebugKeyHandler(UINT16 ItemIndex, UINT16 Unicode, CHAR16 *Value)
{
	return FALSE;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SupportPrintScreenEvent
//
// Description:	function to check the print screen supprot event.
//
// Input:		UINT16 ScanCode
//
// Output:		TRUE/FALSE
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN SupportPrintScreenEvent(UINT16 ScanCode)
{
	if( ScanCode == TSE_PRN_SCRN_KEY_SCAN )
		return 1;
	else 
		return 0;
}

#define AMITSE_PRINT_SCREEN_PRESS_GUID \
{ 0x71030b81, 0xf72, 0x4b48, {0xb5, 0xe8, 0xbc, 0xcd, 0x51, 0x78, 0x60, 0x9e }}
EFI_STATUS EfiLibNamedEventSignal (IN EFI_GUID  *Name );
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SupportPrintScreen
//
// Description:	function to support the print screen.
//
// Input:		None
//
// Output:		None
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SupportPrintScreen()
{
	EFI_GUID guid = AMITSE_PRINT_SCREEN_PRESS_GUID;
	// Install the PrintScreen Notification. 
    EfiLibNamedEventSignal (&guid);
}

EFI_STATUS TSEMouseListBoxScrollBarMove(  void *listbox, BOOLEAN bScrollUp, UINT16 Size )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseListBoxHandleAction( void *listbox, void *Data)
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseFrameHandleAction( void *frame, void *action, void **control )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseScrollBarMove( void *frame, BOOLEAN bScrollUp, UINT32 Size )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseMenuHandleAction( void *menu, void *Data )
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS TSEMouseMsgBoxHandleAction( void *msgbox, void *Data,BOOLEAN * pRedraw)
{
	return EFI_UNSUPPORTED;
}

#ifndef VARIABLE_ID_DYNAMIC_PAGE_GROUP_CLASS
UINT16 gCurrDynamicPageGroupClass;
UINT16 GetMaxBasedOnClassCode(CONTROL_INFO *controlInfo, UINT16 *Offset)
{
	return 0;
}
#endif


BOOLEAN IsESASetupFormBrowserSupport(VOID)
{
#if ESA_SETUP_FORM_BROWSER_SUPPORT 
	return 1;
#else
	return 0;
#endif
}

#ifndef TSE_EFI_BROWSER_ACTION_FORM_OPEN_ON_PAGE_NAVIGATION_SUPPORT
BOOLEAN IsTseCallFormOpenOnPgChangeSupport(void)
{
	return 0;
}
VOID UEFICallSetupFormCallBackForm(UINT16 PageID, UINTN Action ){}
#endif

#ifndef SETUP_FORM_BROWSER_NESTED_SEND_FORM_SUPPORT
EFI_STATUS GetSfStartPageId(UINT16 *StartPageId)
{
	return EFI_UNSUPPORTED;
}
#endif

VOID UpdatePasswordType(VOID){}

#if TSE_BUILD < 0x1272
VOID EvalauteDisableifControlsInFormset(EFI_HII_HANDLE Handle){}
VOID EvalauteDisableifExpressionOverControls(VOID){}

#endif

#if TSE_BUILD < 0x1274
UINT16 gDisableFlag = 2;
const UINTN TsePasswordVariableLength = SETUP_PASSWORD_LENGTH;
#endif

#if TSE_BUILD < 0x1274
VOID HandleReadOpOnRetrieve(){}
VOID HandleWriteOpOnChanged(CONTROL_INFO *ControlInfo){}
VOID HandleReadOpOnChanged(UINT32 CurrentPage){}
#endif

#if TSE_BUILD < 0x1275
EFI_STATUS ExportSetupNVLockPassword(CHAR16* Password)
{
    return EFI_SUCCESS;
}
#endif

#if TSE_BUILD < 0x1274
BOOLEAN CheckIsAllowedPasswordCharCombination(CHAR16 *string)
{
return TRUE;
}
#endif

//*****************************************************************************
//*****************************************************************************
//**                                                                  							**
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         	**
//**                                                                  							**
//**                       All Rights Reserved.                       					**
//**                                                                  							**
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 **
//**                                                                  							**
//**                       Phone: (770)-246-8600                      					**
//**                                                                  							**
//*****************************************************************************
//*****************************************************************************
