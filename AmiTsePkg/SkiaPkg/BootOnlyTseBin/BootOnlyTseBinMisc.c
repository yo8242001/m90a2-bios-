//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		BootOnlyTseBinMisc.c
//
// Description:	This file is Helper file for Boot only TSE module
// 				This functions may be overridden by Other Advanced TSE module.
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifdef TSE_FOR_APTIO_4_50

#include "Token.h" 
#include <Efi.h> 
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/EfiOemBadging.h> 
//#include <Protocol/Hii.h>
#include <Protocol/AMIPostMgr.h>
#include "AMITSEStrTokens.h"
#include "setupdata.h"
//#include "protocol.h"
#include <AmiDxeLib.h>
#include "Protocol/EsaTseInterfaces.h"
//#include "variable.h"

VOID *
EfiLibAllocateZeroPool (
  IN  UINTN   AllocationSize
  );

#else //#ifdef TSE_FOR_APTIO_4_50

#include "minisetup.h"

#endif //#ifdef TSE_FOR_APTIO_4_50

#if TSE_CLANG_SUPPORT
CHAR16 *TseHiiGetString( VOID* handle, UINT16 token );
#define HiiGetString TseHiiGetString
#else
CHAR16 *HiiGetString( VOID* handle, UINT16 token );
#endif


#include "commonoem.h"
#include "LogoLib.h"
#include "mem.h" 
#include "HiiLib.h"
#include "PwdLib.h"
#include "boot.h"
#include "bootflow.h"
#include "AMIVfr.h"
#include "AMITSEOem.h"
#include "Library/AmiRomLayoutLib.h"

//#include EFI_PROTOCOL_DEFINITION(LegacyBios)

extern EFI_BOOT_SERVICES *gBS;
extern EFI_SYSTEM_TABLE *gST;
extern EFI_RUNTIME_SERVICES *gRT;
//extern BOOLEAN gEnterSetup;
extern BOOLEAN gQuietBoot;
//extern STYLECOLORS  Colors;
VOID *VarGetNvramName( CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size );
extern EFI_STATUS EfiLibReportStatusCode (
  IN EFI_STATUS_CODE_TYPE     Type,
  IN EFI_STATUS_CODE_VALUE    Value,
  IN UINT32                   Instance,
  IN EFI_GUID                 *CallerId OPTIONAL,
  IN EFI_STATUS_CODE_DATA     *Data     OPTIONAL  
  );
EFI_STATUS EFIAPI PostManagerDisplayMenu (
    IN VOID	*HiiHandle, 	
    IN UINT16 	TitleToken, 
    IN UINT16 	LegendToken,	  
    IN POSTMENU_TEMPLATE *MenuData,
    IN UINT16 	MenuCount,
    OUT UINT16  *pSelection
);
CHAR16 *StrDup( CHAR16 *string );

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckEnableQuietBoot
//
// Description:	Function to check the quick boot enable option
//
// Input:	void
//
// Output:	void
//
// Notes		:	if NVRAM variable field AMISilentBoot = 0, then disable silent
//					mode else enable In case of error reading the Setup variable,
//					then return as silent boot disable
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID GetAMITSEVariable(VOID **mSysConf, UINT8 **setup, UINTN *VarSize);
BOOLEAN ItkSupport(VOID);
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

		if ( ( Cols == ModeCols ) && ( Rows == ModeRows ) )
			return i;
	}

	// return MaxMode if the mode wasn't found
	return i;
}



EFI_STATUS	InitApplicationData(EFI_HANDLE ImageHandle)
{

	// Init the Application data
	//gApplicationData = ;

	return EFI_SUCCESS;
}

EFI_STATUS VarLoadVariables( VOID **list, VOID *temp )
{
	return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MiniSetupUIExit
//
// Description:	Freesup UI related resources.
//
// Input:		none
//
// Output:		none
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN TseDebugDisableApplicationDestructor (VOID);
VOID MiniSetupUIExit(VOID)
{
	
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MiniSetupEntry
//
// Description:	This function prepares system so that setup can be
//              launched. Preparation mainly includes Setup data
//              fixup and variable details gathering.
//
// Input:		VOID
//
// Output:		Return Status based on errors that occurred in library
//              functions.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS MiniSetupEntry(VOID)
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS MainSetupLoop( VOID )
{
	return EFI_SUCCESS;
}

VOID BootOnlyUpdateVersionString( VOID );
VOID StyleUpdateVersionString( VOID )
{
	BootOnlyUpdateVersionString();
}

EFI_STATUS UefiFormCallbackNVRead(CHAR16 *name, EFI_GUID *guid, UINT32 *attributes, UINTN *size, VOID **buffer)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS UefiFormCallbackNVWrite(CHAR16 *name, EFI_GUID *guid, UINT32 attributes, VOID *buffer, UINTN size)
{
    return EFI_UNSUPPORTED;
}

//Needed for boot flow

VOID InitgProgress( VOID );
VOID InitGlobalPointers( VOID )
{
	InitgProgress();
}

EFI_STATUS VarSetNvramName( CHAR16 *name, EFI_GUID *guid, UINT32 attributes, VOID *buffer, UINTN size );

VOID UpdateLegacyDevVariable(UINT16 NoOfLegacyGroups)
{
	extern EFI_GUID gLegacyDevGuid;

	VarSetNvramName( L"LegacyDev", &gLegacyDevGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS, &NoOfLegacyGroups, sizeof(NoOfLegacyGroups) );
}

EFI_STATUS HiiExtendedInitializeProtocol()
{
  return EFI_SUCCESS;
}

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

UINTN StyleGetClearScreenColor(VOID)
{
	return STYLE_CLEAR_SCREEN_COLOR;
}

EFI_STATUS 	InstallFormBrowserProtocol(EFI_HANDLE Handle)
{
	return EFI_SUCCESS;
}

VOID UnInstallFormBrowserProtocol(EFI_HANDLE Handle)
{
}

EFI_STATUS ShowPostMsgBox(IN CHAR16  *MsgBoxTitle,IN CHAR16  *Message,IN UINT8  MsgBoxType, UINT8 *pSelection)
{
    return EFI_UNSUPPORTED;
}

EFI_STATUS ShowInfoBox(IN CHAR16  *InfoBoxTitle, IN CHAR16  *Message, IN UINTN   TimeLimit, EFI_EVENT  *RetEvent)
{
    return EFI_UNSUPPORTED;
}

extern int gNumOfDev ;
extern UINT16 gBBSPopupSel ;
BOOLEAN IsBootDeviceEnabled( UINT16 value, BOOLEAN ShowAllBBSDev, BOOLEAN TseBootNowInBootOrde, BOOLEAN FromSetup);
extern BOOLEAN	gEnterSetup;
extern UINT32 	gBootFlow;
BOOLEAN BootNowInBootOrderSupport();
VOID ProcessProceedToBootHook(VOID);
extern EFI_GUID _gBootFlowGuid;
BOOLEAN gPopupMenuHideDisableBootOptions = POPUP_MENU_HIDE_DISABLE_BOOT_OPTIONS;

EFI_STATUS DrawBbsPopupMenu( VOID )
{
	EFI_STATUS Status = EFI_SUCCESS;
	UINT16  i=0, ItemCount=0, u16BootCount = (UINT16)gNumOfDev  ;
	CHAR16 *BootStr;
	POSTMENU_TEMPLATE *BootMenu = NULL; 
	UINT16	Title, Legend, sel = 0 ;
		
	ItemCount = u16BootCount;

#if POPUP_MENU_ENTER_SETUP
	ItemCount++;
#endif
	BootMenu = EfiLibAllocateZeroPool( sizeof( POSTMENU_TEMPLATE ) * ItemCount);

	for ( i = 0; i < u16BootCount; i++ )
	{

	    BootStr = BootGetBootNowName(i, gPopupMenuShowAllBbsDev, BootNowInBootOrderSupport());

	//Depending on the value of the token hide of the disabled boot options is done
		if((gPopupMenuHideDisableBootOptions && IsBootDeviceEnabled(i,gPopupMenuShowAllBbsDev,BootNowInBootOrderSupport(),0))||
            (gLoadOptionHidden &&(NULL == BootStr)))
		{
			BootMenu[i].ItemToken = 1;
			BootMenu[i].Callback = (VOID*)NULL ;
    		BootMenu[i].CallbackContext = (VOID*)NULL;
		   continue;
		}

	    BootMenu[i].ItemToken = HiiAddString( gHiiHandle, BootStr );
	    BootMenu[i].Callback = (VOID*)NULL ;
	    BootMenu[i].CallbackContext = (VOID*)NULL ;
		BootMenu[i].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
		BootMenu[i].Key.Key.ScanCode = 0 ;
		BootMenu[i].Key.Key.UnicodeChar = 0 ;
		BootMenu[i].Key.KeyShiftState = 0 ;
	}

#if POPUP_MENU_ENTER_SETUP
	BootMenu[u16BootCount].ItemToken = STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP);
	BootMenu[u16BootCount].Callback = (VOID*)NULL ;
	BootMenu[u16BootCount].CallbackContext = (VOID*)NULL ;
	BootMenu[u16BootCount].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
	BootMenu[u16BootCount].Key.Key.ScanCode = 0 ;
	BootMenu[u16BootCount].Key.Key.UnicodeChar = 0 ;
	BootMenu[u16BootCount].Key.KeyShiftState = 0 ;
#endif

	Title = STRING_TOKEN(STR_BBS_POPUP_TITLE_STRING) ;
	Legend = STRING_TOKEN(STR_ESA_BBS_POPUP_HELP_STRING);

	gBBSPopupSel = 0 ;

// Check ItemCount	before displaying boot menu
	if(ItemCount)
	{
		Status = PostManagerDisplayMenu(gHiiHandle, Title, Legend, BootMenu, ItemCount, &sel);
		
		// Check ESC key before setting boot selection 		
		if((Status == EFI_ABORTED)||(Status != EFI_SUCCESS))
		{
			if ( EFI_ABORTED == Status )
				ProcessProceedToBootHook();// When ESC pressed in the BBS popup menu 
			gBBSPopupSel = 0 ;
			goto DONE;
		}	

#if POPUP_MENU_ENTER_SETUP
		if(BootMenu[sel].ItemToken == STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP))
		{
			gEnterSetup = TRUE;
		}
		else
#endif
		   gBBSPopupSel = sel ;

	}

DONE:
	gBootFlow = BOOT_FLOW_CONDITION_NORMAL;			// BBS popup flow also, should behave normally on entering into setup. Fixed for root page ordering
	Status = pRS->SetVariable (L"BootFlow", 
					&_gBootFlowGuid, 
					EFI_VARIABLE_BOOTSERVICE_ACCESS,
					sizeof (gBootFlow),
					&gBootFlow);
	if(BootMenu)//For Memoryleak Fix[Freeing The memory allocated for BootMenu for BBS menu]
	{
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer((void **)&BootMenu);
		BootMenu = NULL;
	}
	return Status;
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

VOID UpdateBootVariables ()
{
}

VOID UpdateDriverVariables ()
{
}

void UpdateAddDeleteDriverVar (void)
{
}

EFI_STATUS VarSetValue (UINT32 variable, UINT32 offset, UINTN size, VOID *buffer)
{
	return EFI_UNSUPPORTED;
}

EFI_STATUS VarGetValue (UINT32 variable, UINT32 offset, UINTN size, VOID *buffer)
{
	return EFI_UNSUPPORTED;
}

////////////////////Boot flow functionalities starts/////////////////////////////////////
EFI_STATUS InitEsaTseInterfaces (void);		//EIP162708
VOID _BootFlowSetActivePage( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;
	
	Status =	InitEsaTseInterfaces ();
	if (!EFI_ERROR (Status))
	{
		Status = gEsaInterfaceForTSE->BootFlowOperations (ACTIVEPAGE, bootFlowPtr);
		if (!EFI_ERROR (Status))
		{
			gEnterSetup = TRUE;
		}
	}
}

VOID _BootFlowSetActiveControl( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;

	Status =	InitEsaTseInterfaces ();
	if (!EFI_ERROR (Status))
	{
		Status = gEsaInterfaceForTSE->BootFlowOperations (ACTIVECONTROL, bootFlowPtr);
	}
}

VOID _BootFlowShowMessageBox( BOOT_FLOW *bootFlowPtr )
{	
	EFI_STATUS Status = EFI_SUCCESS;

	Status =	InitEsaTseInterfaces ();
	if (!EFI_ERROR (Status))
	{
		Status = gEsaInterfaceForTSE->BootFlowOperations (MESSAGEBOX, bootFlowPtr);
	}
}
////////////////////Boot flow functionalities ends/////////////////////////////////////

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
	return FALSE;
}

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
}

//EIP162708 starts
//<AMI_PHDR_START>
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Procedure:   ESAInitFvHook
//
// Description: When ESA_BUILD_AS_SEPARATE_DRIVER is set to 1, 
//				OVERRIDE_ESAInitFvHook is enabled 
// 				ESAInitFvHook will publish Optional FV specified in ESA_OPTIONAL_FV_OFFSET,
// 				read ESA image from the optional FV and then load and start ESA driver
//				ESA driver should be placed in a separate FV using EsaFdfFileStatement
//
// Input:   VOID
//
// Output:  EFI_STATUS
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
#if !OVERRIDE_ESAInitFvHook
#define ESA_DRIVER_GUID {0xA2DF5376, 0xC2ED, 0x49C0, {0x90, 0xFF, 0x8B, 0x17, 0x3B, 0x0F, 0xD0, 0x66}}
#define ESA_FV_GUID {0x71B0E26E, 0x49B3, 0x4BE6, {0x95, 0xC9, 0x23, 0x66, 0x1F, 0x4D, 0x38, 0x18}}
EFI_STATUS AMI_LIB_FW_ReadSection( EFI_GUID *SearchedGuid, VOID **Buffer, UINTN *ReadSize,EFI_DEVICE_PATH_PROTOCOL **path);
EFI_STATUS ESAInitFvHook (void)
{
	    EFI_STATUS                    Status;

	 	EFI_GUID EsaDriverGuid = ESA_DRIVER_GUID;
	    EFI_GUID EsaFvGuid = ESA_FV_GUID;
	 	
	 	EFI_HANDLE			Handle;
	 	EFI_DEVICE_PATH 	*DevicePath;
	 	CHAR16				*Buffer = NULL;
	 	UINTN				BufferSize = 0;
	 	
	 	
	 	if( FV_ESA_OFFSET == 0 )
	 		return EFI_UNSUPPORTED;

	 	Status = AmiPublishFv(&EsaFvGuid);
	 	if (EFI_ERROR (Status)){		
	 		return EFI_NOT_FOUND;
	 	}
	 	Status = AMI_LIB_FW_ReadSection( &EsaDriverGuid, (VOID**)&Buffer, &BufferSize,&DevicePath);
	 	if( 0 != BufferSize )
	 	{
	 		// While loading the image we need to install the device path.Then only we can able to get the guid for the FFS using loaded image protcol.
	 		// Guid for the FFS is used for reading the string packs from firmware.
	 	    EfiLibReportStatusCode(EFI_PROGRESS_CODE, PcdGet32 (PcdProgressCodeOsLoaderLoad),0,NULL,NULL);
	 		Status = gBS->LoadImage( TRUE, gImageHandle, DevicePath, Buffer, BufferSize, &Handle );
	 		if ( ! EFI_ERROR(Status) )
	 		{
	 		    EfiLibReportStatusCode(EFI_PROGRESS_CODE, PcdGet32 (PcdProgressCodeOsLoaderStart),0,NULL,NULL);
	 			gBS->StartImage( Handle, NULL, NULL );
	 		}
	 	}
	 	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------------
// Procedure:		AMI_LIB_FW_ReadSection()
//
// Description:	Reads the file from the firmware 
//
// Parameter:		EFI_GUID of the file to which the data to be read,
//						 	Buffer to return the read data,
//								Size of the read buffer to return
//
// Return Value:	EFI_SUCCESS - If file able to read from the firmware
//							EFI_NOT_FOUND - If file not able to read from the firmware
//
//----------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_DEVICE_PATH_PROTOCOL *_BootBuildFVDevicePath( UINT32 *index, EFI_GUID *guidPtr );
EFI_STATUS AMI_LIB_FW_ReadSection( EFI_GUID *SearchedGuid, VOID **Buffer, UINTN *ReadSize,EFI_DEVICE_PATH_PROTOCOL **path)
{
	EFI_FIRMWARE_VOLUME_PROTOCOL 	*FVInstance;
	EFI_STATUS 							Status = EFI_SUCCESS;
	UINTN									NoOfHandles;
	EFI_HANDLE 							*Handles;
	UINT32									Index = 0;
	UINT32 								Authentication;
	UINTN									BufferSize = 0;
	EFI_DEVICE_PATH_PROTOCOL *devpath;
	EFI_GUID 			 FFSGuid = *SearchedGuid;

	Status = gBS->LocateHandleBuffer( ByProtocol, &gEfiFirmwareVolume2ProtocolGuid, NULL, &NoOfHandles, &Handles );
	if( EFI_SUCCESS != Status )
	{
		return EFI_NOT_FOUND;
	}

	for( Index = 0; Index  < NoOfHandles; Index ++ )
	{
		Status = gBS->HandleProtocol( Handles[ Index ], &gEfiFirmwareVolume2ProtocolGuid, ( VOID * )&FVInstance );
		if( EFI_SUCCESS != Status )
		{
			continue;
		}
		else
		{
			Status = FVInstance->ReadSection( FVInstance, SearchedGuid, EFI_SECTION_PE32, 0, ( VOID ** )Buffer, &BufferSize,
				&Authentication );
			if( EFI_SUCCESS != Status )
			{
				continue;
			}				
			else
			{
				devpath = _BootBuildFVDevicePath(&Index ,&FFSGuid);
				gBS->FreePool( Handles );
				*path = devpath;
				*ReadSize = BufferSize;
				return EFI_SUCCESS;
			}	
		}
	}
	if( Handles )
	{
		gBS->FreePool( Handles );
	}
	return EFI_NOT_FOUND;
}
 
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetANSIEscapeCode
//
// Description:	UINTN Escape code length (in CHAR16), 0 if not an escape code
//			Bold, Foreground, Background - Filled with -1 if value not found in Escape Code
//
// Input:		CHAR16 *String, UINT8 *Bold, UINT8 *Foreground, UINT8 *Background
//
// Output:	UINTN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINTN GetANSIEscapeCode(CHAR16 *String, UINT8 *Bold, UINT8 *Foreground, UINT8 *Background)
{
	CHAR16 *TempStr;
	UINTN i;
	BOOLEAN Bld=FALSE,Fg=FALSE;
	UINT8 Num=0xff;

	//Is ESC Code
	if((String[0]==L'\x1b')&&(String[1]==L'['))
	{	
		TempStr = &String[2];

		//  ESC [ x ; x x ; x x  m 	= Color esc code format
		//	  0 1 2 3 4 5 6 7 8  9 
		//	Check till Code m or Upto 10 char

		for(i=2;(*TempStr!=L'm')&&(i<10);i++,TempStr++)
		{
			if(*TempStr == L';')
			{
				if(!Bld)
				{	
					*Bold = Num; 
					Num = 0xFF; 
					Bld = TRUE;
				}
				else if(!Fg)
				{
					*Foreground = Num; 
					Num = 0xFF; 
					Fg = TRUE;
				}
			}	
			else
			{
				if(Num==0xFF)
					Num =(UINT8)(*TempStr-L'0');
				else
					Num = (Num*10)+(UINT8)(*TempStr-L'0');
			}
			if(TempStr[1]==L'm')
				*Background=Num;
		}
		if(*TempStr==L'm')
			return (TempStr-String);
	}

	return 0;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SkipEscCode
//
// Description:	function to perform the esc key removal operation
//
// Input:		CHAR16 *String
//
// Output:	CHAR16 *
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
CHAR16 *SkipEscCode(CHAR16 *String)
{
	CHAR16 	  *TempString;
	UINTN	  i=0,j=0;

	if (NULL == String) {
		return NULL;	
	}
	// Check For escape Code and remove that from the string
	TempString = StrDup(String);
	while(String[i])
	{
		if((String[i] == 0x001b) && (String[i+1] == L'[')) // ESC Code
		{	
			while(String[i] != L'm')i++;
			i++;
		}
		TempString[j] = String[i];
		i++; j++;
	}
	TempString[j]=0;	

	return TempString;
}
 
