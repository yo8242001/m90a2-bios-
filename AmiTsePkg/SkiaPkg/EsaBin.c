//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//*****************************************************************//
//<AMI_FHDR_START>
//
// Name:		EsaBin.c
//
//<AMI_FHDR_END>
//**********************************************************************
#include "Token.h"  
#include "mem.h"
#include "Efi.h" 
#include "setupdata.h"
#include "variable.h"
#include "AMIVfr.h"
#include "Protocol/AMIPostMgr.h"
#include "PwdLib.h"
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include "AMITSEStrTokens.h"
#include "HotKeyElinks.h"
#include "commonoem.h"
#include "LogoLib.h"
#include <Protocol/LoadedImage.h>
#include "AMITSEOem.h"
#include <TimeStamp.h>
#include "ImageDecoder.h"

// For the string compatibility with binary builds
#include "EsaAutoId.h"
#include "LayoutsBin.h"
#include "GraphicsLibBin.h"

#if Frontpage_SUPPORT
#include "FrontPageElinks.h"
#include "ESABBSElinks.h"
#include "BootOptionNodeAttribElinks.h"
#endif

#include "ESAElinks1.h"
#include "MsgBoxElinks.h"
#include "PWDElinks.h"
#include "ProgressBarNodesElinks.h"
#include "BootPathElinks.h"
#include "InfoBoxNodesElinks.h"
#include "TextBoxNodesElinks.h"
#include "POSTPWDElinks1.h"
#include "FileBrowserNodeElinks2.h"

#include "AutoId.h"
#include <Library/DebugLib.h>
///
//----------------------------------------------------------------------------
//Added because minisetup.h is not available

#ifndef EFI_BROWSER_ACTION_REQUEST_NONE
#define EFI_BROWSER_ACTION_REQUEST_NONE   0
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_RESET
#define EFI_BROWSER_ACTION_REQUEST_RESET  1
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_SUBMIT
#define EFI_BROWSER_ACTION_REQUEST_SUBMIT 2
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_EXIT
#define EFI_BROWSER_ACTION_REQUEST_EXIT   3
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_FORM_SUBMIT_EXIT
#define EFI_BROWSER_ACTION_REQUEST_FORM_SUBMIT_EXIT  4
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD_EXIT
#define EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD_EXIT 5
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_FORM_APPLY
#define EFI_BROWSER_ACTION_REQUEST_FORM_APPLY        6
#endif
#ifndef EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD
#define EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD      7
#endif

#include "esa.h"


#define   Str2No(A)	(A - '0')
VOID InitAmiLib( IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable);
typedef UINTN EFI_BROWSER_ACTION_REQUEST;
extern UINT32* gProcessedForms;
extern VOID ProcessUIInitHookHook(VOID);
BOOLEAN IsEsaExtendedImageSupportEnabled(void) ;
VOID ESAProcessUIInitHook(VOID);
UINT32 SetupGetCurrentPage(void );
VOID EsaUIUpdateCallback(VOID * Handle, UINT32 OldVariableCount);
extern EFI_STATUS InitEsaTseInterfaces (void);	
void CheckandDeactivateSoftkbd(); 
extern VOID InvalidateStatusInBgrtWrapper(VOID);
extern VOID MouseDestroy (VOID);
extern VOID MouseInit(VOID);
extern EFI_STATUS PrntScrnKeyHandleaction();
BOOLEAN gGraphicsEntry = FALSE;
/////Page navigation history support starts//////////////////////
UINTN gEsaMaxNavDepth = ESA_MAX_NAVIGATION_DEPTH;			//Handling from Binary
/////Page navigation history support ends//////////////////////
EFI_STATUS InstallEsaInterfacesForTse(void);
EFI_STATUS InstallEsaImageDecoderProtocol(void);
extern EFI_STATUS Install_Protocol_ESA_Driver() ;
BOOLEAN IsControlReConnect(UINT32 PgIndex, UINT32 CtrlIndex);
extern EFI_STATUS HiiInitializeProtocol( VOID );
// called from ESAEntryPoint
extern VOID ESADriverEntryHookHook(VOID);
// Definitions to resolve string compatibility with binary builds
//
typedef struct _IFR_MSGBOX
{ // this structure is, in some way, following EFI_IFR structures
	UINT8	Opcode, Length;
	UINT16	Title;
	/*EFI_HII_HANDLE*/VOID * 	TextHandle;
	UINT16	Text;
}AMI_IFR_MSGBOX;
#ifndef INVALID_HANDLE
#define	INVALID_HANDLE	((VOID*)(UINTN)-1)
#endif
AMI_IFR_MSGBOX _InvalidOldPasswordFailMsgBox = { 0, 0, STRING_TOKEN(STR_ERROR),(VOID*) INVALID_HANDLE, STRING_TOKEN(STR_ERROR_OLD_PSWD) };
AMI_IFR_MSGBOX _InvalidIntOldPasswordFailMsgBox = { 0, 0, STRING_TOKEN(STR_ERROR),(VOID*) INVALID_HANDLE, STRING_TOKEN(STR_ERROR_OLD_PSWD_1) };
AMI_IFR_MSGBOX _NoListMsgBox = { 0, 0, STRING_TOKEN(STR_ERROR),(VOID*) INVALID_HANDLE, STRING_TOKEN(STR_NO_FILES) };

#if Frontpage_SUPPORT
//For the Front page layout
extern EFI_STATUS FPFontPageDragCallback (VOID *CtrlHandle);
extern EFI_STATUS _BootOS( VOID *ControlHandle );
extern EFI_STATUS _LaunchShell(VOID *ControlHandle);
extern EFI_STATUS _SetupEntry(VOID *ControlHandle);
extern EFI_STATUS _BootOptionsDisplay (VOID *ControlHandle);
extern EFI_STATUS _BBSMenuDisplay (VOID *ControlHandle);

ESA_CONTROL_NODE gFPElinkNodes[ ] = { FRONT_PAGE_NODE_LIST };
UINTN gFPNodeCount = sizeof(gFPElinkNodes) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS FPBBSBackButtonCallback (VOID *CtrlHandle);

ESA_CONTROL_NODE gBBSMenuPageElinkNodes[ ] = { BBS_MENU_PAGE_NODE_LIST };
UINTN gBBSPageNodeCount = sizeof(gBBSMenuPageElinkNodes) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS FPBootOrderDragCallback (VOID *CtrlHandle);
extern EFI_STATUS FPBootBackButtonCallback (VOID *CtrlHandle);

ESA_CONTROL_NODE gBOPageElinkNodes[ ] = { BOOT_OPTIONS_PAGE_NODE_LIST };
UINTN gBOPageNodeCount = sizeof(gBOPageElinkNodes) / sizeof (ESA_CONTROL_NODE);
#endif

extern EFI_STATUS _GuiMenuCallback (void *);
extern EFI_STATUS _GuiBackButtonCallback (void *);
extern EFI_STATUS _GuiPreviousValuesCallback (void *);
extern EFI_STATUS _GuiOptimizedDefaultsCallback (void *);
extern EFI_STATUS _GuiSaveandExitCallback (void *);
extern EFI_STATUS _GuiBackButtonCallback (void *ControlHandle);
#if SoftKbd_SUPPORT
extern EFI_STATUS _GuiSoftkbdCallback (VOID *ControlHandle );
#endif
extern EFI_STATUS _GuiSetupPageGamingBackButtonCallback(void *ControlHandle);
ESA_CONTROL_NODE gLayoutElinkNodes[] = {LAYOUT_NODE_LIST};
UINTN gLayoutCtrlNodeCount = sizeof(gLayoutElinkNodes) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS MsgBoxOkCallbackHook(VOID *ControlHandle);
extern EFI_STATUS MsgBoxCancelCallbackHook(VOID *ControlHandle);

#if (messagebox_SUPPORT)
ESA_CONTROL_NODE gMsgBoxElinkNodes[ ] = {MESSAGE_BOX_NODE_LIST };
UINTN gMsgBoxNodeCount = sizeof(gMsgBoxElinkNodes) / sizeof (ESA_CONTROL_NODE);
#else
ESA_CONTROL_NODE gMsgBoxElinkNodes[ ] = {0};
UINTN gMsgBoxNodeCount = 0;
#endif

//[AMIASP_MOD]+ >>>
#if ESA_CUSTOM_SUPPORT
extern EFI_STATUS PostPasswordPopupPageOkCallback (VOID *);
extern EFI_STATUS PostPasswordPopupPageCancelCallback (VOID *);
#endif
//[AMIASP_MOD]+ <<<

extern EFI_STATUS PopupPasswordOkCallback (VOID *);
extern EFI_STATUS PopupPasswordCancelCallback (VOID *);

ESA_CONTROL_NODE  gPopupPasswordNodeList[ ] = { POP_UP_PASSWORD_NODE_LIST };
UINTN gPopupPwdNodeCount = sizeof(gPopupPasswordNodeList) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS AddBootPathListBoxOkCallback (VOID  *ControlHandle);
extern EFI_STATUS AddBootPathListBoxCancelCallback (VOID *ControlHandle);
extern EFI_STATUS PostMgrTextBoxPageExitCallback (VOID *ControlHandle);

ESA_CONTROL_NODE  gProgressBarElinkNodeList[ ] = { PROGRESS_BAR_NODE_LIST };
ESA_CONTROL_NODE  gListControlNodeList[ ] = { LIST_CONTROL_ADD_PATH };
ESA_CONTROL_NODE  gInfoBoxElinkNodeList[ ] = { INFOBOX_NODE_LIST };
ESA_CONTROL_NODE  gTextBoxElinkNodeList[ ] = { TEXTBOX_NODE_LIST };

UINTN gProgressNodeCount = sizeof(gProgressBarElinkNodeList) / sizeof (ESA_CONTROL_NODE);
UINTN gListControlNodeCount = sizeof(gListControlNodeList) / sizeof (ESA_CONTROL_NODE);
UINTN gInfoBoxNodeCount = sizeof(gInfoBoxElinkNodeList) / sizeof (ESA_CONTROL_NODE);
UINTN gTextBoxNodeCount = sizeof(gTextBoxElinkNodeList) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS PostPwdButtonSubmitCallback(VOID *ControlHandle); //[ASP_MOD]

ESA_CONTROL_NODE  gPostPasswordNodeList[ ] = { POST_PASSWORD_NODE_LIST };
UINTN gPostPwdNodeCount = sizeof(gPostPasswordNodeList) / sizeof (ESA_CONTROL_NODE);

extern EFI_STATUS FileBrowserBackButton();
extern EFI_STATUS FileBrowserOkCallback ();
extern EFI_STATUS FileBrowserCancelCallback ();

ESA_CONTROL_NODE  gFileBrowserNodeList[] = { FILE_BROWSER_POP_UP_NODE_LIST };
UINTN gFileBrowserCount = sizeof(gFileBrowserNodeList)/sizeof(ESA_CONTROL_NODE);
CHAR16 *StrDup( CHAR16 *string );

// End definitions to resolve string compatibility

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   	ESAExitPoint
//
// Description:  	Exit point for ESA.
//
// Input:   		EFI_HANDLE
//
// Output:  		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS UninstallESAProtocols ();
EFI_STATUS ESAExitPoint (EFI_HANDLE ImageHandle)
{
	return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   	ESAEntryPoint
//
// Description:  	Entry point for ESA.
//
// Input:   		EFI_HANDLE, EFI_SYSTEM_TABLE *
//
// Output:  		EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS ESAEntryPoint (
		EFI_HANDLE ImageHandle,
		EFI_SYSTEM_TABLE *SystemTable )
{
    EFI_STATUS 						Status = EFI_SUCCESS;
	EFI_LOADED_IMAGE_PROTOCOL 	*Image;
	EFI_GUID 						LoadedImageProtocol = EFI_LOADED_IMAGE_PROTOCOL_GUID;
	InitAmiLib ( ImageHandle, SystemTable );
	Status = gBS->HandleProtocol (ImageHandle, &LoadedImageProtocol, (VOID **)&Image);
	if (!EFI_ERROR (Status))
	{
		Image->Unload = ESAExitPoint;
		Status = InstallEsaInterfacesForTse ();
#if ESAGUIDriverBin_SUPPORT
		Status = Install_Protocol_ESA_Driver() ;
#endif
	}
	Status = HiiInitializeProtocol ();
	ESADriverEntryHookHook();
	return Status;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   ESAProcessUIInitHook 
//
// Description: This function is a called just before creating
//                  the ESA setup application for oem customizations.
//
// Input:       VOID
//
// Output:      VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
extern VOID ProcessUIInitHookHook(VOID);
VOID ESAProcessUIInitHook(VOID)
{
    //Hook after pressing F2 key and before showing setup menu.
    ProcessUIInitHookHook();
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   MainSetupLoopInitHook
//
// Description:  Set OVERRIDE_MainSetupLoopInitHook to 1, ESA Overrides this function, it will call ESAMainSetupLoopInit,
//				which will do event signal for AMITSE_SETUP_ENTER_GUID, and validate for Admin Password set in POST.
//				Already overriden by ESA so it cant be overriden by other module.
// Input:   VOID
//
// Output:  VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if OVERRIDE_MainSetupLoopInitHook

VOID ESAMainSetupLoopInit(VOID);
VOID MainSetupLoopInitHook ( VOID )
{	//Modified MainSetupLoopInit as module hook for ESA

	if (IsEsaExtendedImageSupportEnabled()) {
		InstallEsaImageDecoderProtocol ();
	}

	ESAMainSetupLoopInit();
}

#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   IsEsaGroupDynamicPagesByClass
//
// Description: Returns token value GROUP_DYNAMIC_PAGES_BY_CLASSCODE
//      
// Input:       VOID
//
// Output:      BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsEsaGroupDynamicPagesByClass (void)
{
#if GROUP_DYNAMIC_PAGES_BY_CLASSCODE
    return 1;
#else
    return 0;
#endif  
}


/////Page navigation history support starts//////////////////////
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsEsaLinkHistorySupport
//
// Description:	Returns token value ESA_LINK_HISTORY_SUPPORT
//
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsEsaLinkHistorySupport (void)
{
#ifdef ESA_LINK_HISTORY_SUPPORT
	return ESA_LINK_HISTORY_SUPPORT;
#else
	return 0;
#endif  
}
/////Page navigation history support ends//////////////////////
/////Page navigation history support ends//////////////////////
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsSoftkbdMgrBinSupported
//
// Description: Returns token value SoftkbdMgr_SUPPORT 
//              SoftkbdMgrBin_Supported - is removed, so SoftkbdMgr_SUPPORT is used instead
//
// Input:		VOID
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsSoftkbdMgrBinSupported (void)
{
//[AMIASP_MOD] *>>>
//#ifdef SoftkbdMgr_SUPPORT
//    return SoftkbdMgr_SUPPORT;
//#else
//    return 0;
//#endif

#if ESA_CUSTOM_SUPPORT
#ifdef ESACustom_ESC_SOFTKBD_Button_SUPPORT
    return ESACustom_ESC_SOFTKBD_Button_SUPPORT;
#else
    return 0;
#endif
#else
#ifdef SoftkbdMgr_SUPPORT
    return SoftkbdMgr_SUPPORT;
#else
    return 0;
#endif
#endif
//[AMIASP_MOD]* <<<
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsLoadImageFromFS
//
// Description:	Returns token value ESA_LOAD_IMAGE_FROM_FILESYSTEM_OR_ROM
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int IsLoadImageFromFS(void)
{
#ifdef ESA_LOAD_IMAGE_FROM_FILESYSTEM_OR_ROM
	return ESA_LOAD_IMAGE_FROM_FILESYSTEM_OR_ROM;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetMouseCursorInactiveTime
//
// Description:	Returns token value MOUSE_CURSOR_INACTIVE_TIME
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetMouseCursorInactiveTime(void)
{
#ifdef MOUSE_CURSOR_INACTIVE_TIME
	return MOUSE_CURSOR_INACTIVE_TIME;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsHideMouseCursor
//
// Description:	Returns token value HIDE_MOUSE_CURSOR
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsHideMouseCursor(void)
{
#ifdef HIDE_MOUSE_CURSOR
	return HIDE_MOUSE_CURSOR;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetTimerTickIntervals
//
// Description:	Returns token value TIMER_TICK_INTERVALS_MS
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetTimerTickIntervals(void)
{
#ifdef TIMER_TICK_INTERVALS_MS
	return TIMER_TICK_INTERVALS_MS;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetMouseWheelStepCount
//
// Description:	Returns token value ESA_MOUSE_WHEEL_STEP_COUNT
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetMouseWheelStepCount(void)
{
#ifdef ESA_MOUSE_WHEEL_STEP_COUNT
	return ESA_MOUSE_WHEEL_STEP_COUNT;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsESABuildAsSeparateDriver
//
// Description:	Returns token value ESA_BUILD_AS_SEPARATE_DRIVER
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsESABuildAsSeparateDriver(void)
{
#ifdef ESA_BUILD_AS_SEPARATE_DRIVER
	return ESA_BUILD_AS_SEPARATE_DRIVER;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsTSEROMHOLESupport
//
// Description:	Returns token value TSE_ROMHOLE_SUPPORT
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsTSEROMHOLESupport(void)
{
#ifdef TSE_ROMHOLE_SUPPORT
	return TSE_ROMHOLE_SUPPORT;
#else
	return 0;
#endif  
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsEsaScalingResolutionSupported
//
// Description:	Returns token value of ESA_SCALING_RESOLUTION_SUPPORT
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsEsaScalingResolutionSupported(void)
{
#ifdef ESA_SCALING_RESOLUTION_SUPPORT
	return ESA_SCALING_RESOLUTION_SUPPORT;
#else
	return 0;
#endif  
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetEsaHorizontalResolution
//
// Description:	Returns token value of ESA_HORIZONTAL_RESOLUTION
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetEsaHorizontalResolution(void)
{
#ifdef ESA_HORIZONTAL_RESOLUTION
	return ESA_HORIZONTAL_RESOLUTION;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetEsaVerticalResolution
//
// Description:	Returns token value of ESA_VERTICAL_RESOLUTION
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetEsaVerticalResolution(void)
{
#ifdef ESA_VERTICAL_RESOLUTION
	return ESA_VERTICAL_RESOLUTION;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetEsaMaxVisibleListOptions
//
// Description:	Returns token value of ESA_MAX_VISIBLE_LIST_OPTIONS
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetEsaMaxVisibleListOptions(void)
{
#ifdef ESA_MAX_VISIBLE_LIST_OPTIONS
	return ESA_MAX_VISIBLE_LIST_OPTIONS;
#else
	return 0;
#endif  
}

extern VOID* gHiiHandle;
extern CHAR16 *HiiGetString (VOID* handle, UINT16 token);
extern	EFI_STATUS PostManagerDisplayPostMessage( CHAR16 *message );
HOTKEY_TEMPLATE gHotKeyInfo[] = { HOTKEY_LIST };
UINT32 gHotKeyCount = sizeof(gHotKeyInfo) / sizeof(HOTKEY_TEMPLATE);
BOOLEAN TseCheckShiftState(AMI_EFI_KEY_DATA ActionKey, UINT32 HotkeyState);
INTN
EfiCompareMem (
  IN VOID     *MemOne,
  IN VOID     *MemTwo,
  IN UINTN    Length
  );
//<AMI_PHDR_START>
//--------------------------------------------------------------------------
//
// Name:	    GetHotKeyIndex
//
// Description: Checks whether the pressed key is in the HotKeyList 
//
// Input:		AMI_EFI_KEY_DATA Key
//
// Output:		INT16 
//
//--------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetHotKeyIndex(AMI_EFI_KEY_DATA Key)
{
    UINT16 index=0;
    for(index=0; index < gHotKeyCount; index++)
    {
        if( !EfiCompareMem(&Key, &gHotKeyInfo[index], sizeof(EFI_INPUT_KEY)) && TseCheckShiftState(Key, gHotKeyInfo[index].KeySftSte) )
            return index;
    }
    return -1;	//Key not found
}

//<AMI_PHDR_START>
//--------------------------------------------------------------------------
//
// Name:        EsaCheckKeyinHotKeysList
//
// Description: For Inconsistence condition checking for Hotkeys pressed to show the popup
//
// Input:       AMI_EFI_KEY_DATA Key
//
// Output:      BOOLEAN 
//
//--------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN EsaCheckKeyinHotKeysList(AMI_EFI_KEY_DATA Key)
{
    int index = GetHotKeyIndex(Key);
    
    if(index != -1)	//If the Key exists in the HotKeyList then call the callback
    {
        gHotKeyInfo[index].Callback(NULL, NULL, NULL);
        return TRUE;
    }
    return FALSE;
}

////////////Save and Exit page options starts//////////////////
VOID HandleSaveWithoutExit()
{
	ESAHandleSaveWithoutExit ();
}

VOID HandleResetSys()
{
	ESAHandleResetSys ();
}

VOID HandleRestoreUserDefaults(VOID)
{
	ESAHandleRestoreUserDefaults ();
}

VOID HandleLoadOptimalDefaults()
{
	ESAHandleLoadOptimalDefaults ();
}

VOID HandleBootAddBootOption(VOID)
{
	ESAHandleBootAddBootOption ();
}

VOID HandleSaveAndReset()
{
	ESAHandleSaveAndReset ();
}

VOID HandleLoadPreviousValues()
{
	ESAHandleLoadPreviousValues ();
}

VOID HandleLaunchFileSystem(VOID)
{
	ESALaunchFileSystemForAddBootOption ();
}

VOID HandleDriverAddDriverOption(VOID)
{
	ESAHandleDriverAddDriverOption ();
}

VOID HandleLaunchFileSystemDriver(VOID)
{
	ESALaunchFileSystemForAddDriverOption ();
}

VOID HandleExitApplication()
{
	ESAHandleExitApplication();
}

VOID HandleSaveUserDefaults()
{
	ESAHandleSaveUserDefaults ();
}

VOID HandleSaveAndExit()
{
	ESAHandleSaveAndExit ();
}

////////////Save and Exit page options ends//////////////////

////////////Hot key option starts////////////////////////////
VOID HandleEscKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandleExitWithoutSaveKey( app, hotkey, cookie );
}

VOID HandleHelpKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandleHelpKey( app, hotkey, cookie );
}

VOID HandlePrevValuesKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandleLoadPreviousValuesKey( app, hotkey, cookie );
}

VOID HandleOptimalKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandleLoadOptimalDefaultsKey( app, hotkey, cookie );
}

VOID HandleSaveExitKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandleSaveAndExitKey( app, hotkey, cookie );
}

VOID HandlePrnScrnKey( VOID *app, VOID *hotkey, VOID *cookie )
{
	ESAHandlePrnScrnKey( app, hotkey, cookie );
}

VOID SetupShowDebugScreen( VOID  *app, VOID *hotkey, VOID *cookie )
{
	ESASetupShowDebugScreenKey (app, hotkey, cookie);
}

VOID PrntScrnKeyNotification(VOID *app, VOID *hotkey, VOID *cookie )
{
	PrntScrnKeyHandleaction(); //Print screen support for ESA
}
VOID HandleGetScreenBuffer(VOID *app, VOID *hotkey, VOID *cookie )
{
    ESAGetScreenBuffer(); //Print screen support for ESA
}
#if ESA_CUSTOM_SUPPORT
//[ASP_MOD] +>>> support LEM Hotkey
VOID HandleSaveResetKey( VOID *app, VOID *hotkey, VOID *cookie )
{
    ESAHandleSaveResetKey( app, hotkey, cookie );
}

VOID HandleResetSysKey( VOID *app, VOID *hotkey, VOID *cookie )
{
    ESAHandleResetSysKey( app, hotkey, cookie );
}
//[ASP_MOD] <<<+ support LEM Hotkey

//[ASP_MOD] + support CTRL+Q to switch performance mode >>>
VOID HandleComboKeyCtrlQ( VOID *app, VOID *hotkey, VOID *cookie )
{
    ESAHandleComboKeyCtrlQ( app, hotkey, cookie );
}
//[ASP_MOD] + support CTRL+Q to switch performance mode <<<
#endif
/////////////Hot key option ends/////////////////////////////

//<AMI_PHDR_START>
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Procedure:   ESAInitFvHook
//
// Description: If ESA_BUILD_AS_SEPARATE_DRIVER is set to 0, 
//				then OVERRIDE_ESAInitFvHook is enabled, 
//				and this ESAInitFvHook will be used to install ESA Interfaces 
// 			
// Input:   VOID
//
// Output:  EFI_STATUS
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
#if OVERRIDE_ESAInitFvHook && !ESA_BUILD_AS_SEPARATE_DRIVER
EFI_STATUS InstallEsaInterfacesForTse (void);
EFI_STATUS ESAInitFvHook (void)
{
	InstallEsaInterfacesForTse ();
	return EFI_SUCCESS;
}
#endif

VOID TSEMouseInitHook (VOID);
VOID TSEMouseInitHookWrapper (VOID)
{
#if MINISETUP_MOUSE_SUPPORT
	TSEMouseInitHook ();
#endif	
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LegacyBootFailHook
//
// Description:	Board module hook for LegacyBootFailHook function
//				ESA overrides this function and it will be called 
//				when secure boot failed for legacy boot option.
//				Overriden by ESA so cant be overriden by other modules TSE_BUILD <= 0x1264.
//
// Input:		EFI_STATUS => Status returned from CsmBBSLaunchDevicePath
//
// Output:		VOID 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if (OVERRIDE_LegacyBootFailHook && TSE_BUILD <= 0x1264)
VOID LegacyBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if(EFI_SECURITY_VIOLATION == Status)
	{
		CheckandDeactivateSoftkbd (); // Disabling any softkbd activated while showing msgbox
		
		Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_OK,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		if(Title) //For MemoryLeak Fix [Memory Allocated By Title not Freed]
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message) //For MemoryLeak Fix [Memory Allocated By Title not Freed]
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
	} 
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	UefiBootFailHook
//
// Description:	Board module hook for UefiBootFailHook function
//				ESA overrides this function and it will be called 
//				when secure boot failed for EFI boot option.
//				Overriden by ESA so cant be overriden by other modules if TSE_BUILD <= 0x1264.
//
// Input:		EFI_STATUS => Status returned from LoadImage
//
// Output:		VOID 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if (OVERRIDE_UefiBootFailHook && TSE_BUILD <= 0x1264)
VOID UefiBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if ((EFI_SECURITY_VIOLATION == Status) || (EFI_ACCESS_DENIED == Status))
	{
		CheckandDeactivateSoftkbd (); //Disabling any softkbd activated while showing msgbox
		Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_OK,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		InvalidateStatusInBgrtWrapper ();					//Since mode changed invalidating status field in BGRT table. 
		if(Title) //For MemoryLeak Fix [Memory Allocated By Title not Freed]
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message)//For MemoryLeak Fix [Memory Allocated By Title not Freed]
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
	} 
}
#endif

#if TSE_BUILD <= 0x1243	
//<AMI_PHDR_START>
//------------------------------------------------------------------------------------------------------------------------------
//
// Name:	InitEsaTseInterfaces
//
// Description:	Loads ESA FV and inits the ESA_INTERFACES_FOR_TSE protocol
//               
// Input:    	VOID	
//
// Output: 	VOID 
//
//-------------------------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS GraphicsLibEntry (EFI_HANDLE ImageHandle , EFI_SYSTEM_TABLE * ptrST);
extern "C" struct _filexref  _FILEXREF_ESA[];
EFI_STATUS InitEsaTseInterfaces (void)
{
	return GraphicsLibEntry (gImageHandle, gST);
}
#endif


#if OVERRIDE_PopupPwdHandleActionOverRide
EFI_STATUS _EsaPopupPasswordHandleAction( VOID *popuppassword, VOID *Data);
EFI_STATUS 	PopupPwdHandleActionOverRide(VOID *popuppassword, VOID *Data)
{
	return _EsaPopupPasswordHandleAction(popuppassword, Data);
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsAddBootOptionEnabled
//
// Description:	Returns token value SETUP_SUPPORT_ADD_BOOT_OPTION
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsAddBootOptionEnabled(void)
{
#ifdef SETUP_SUPPORT_ADD_BOOT_OPTION
	return SETUP_SUPPORT_ADD_BOOT_OPTION;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsAddDriverOptionEnabled
//
// Description:	Returns token value SETUP_SUPPORT_ADD_DRIVER_OPTION
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsAddDriverOptionEnabled(void)
{
#ifdef SETUP_SUPPORT_ADD_DRIVER_OPTION
	return SETUP_SUPPORT_ADD_DRIVER_OPTION;
#else
	return 0;
#endif  
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   MainSetupLoopHook
//
// Description:  Set OVERRIDE_MainSetupLoopHook to 1,ESA overrides this functionality.
//				In this function we will check for EsaTseInterface, initialize the graphicslib
//				and call Enter_Setup which will show the front page of ESA(depends on boot flow).
//				Overriden by ESA and cant be overriden by other board module.
//
// Input:   VOID
//
// Output:  EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#if OVERRIDE_MainSetupLoopHook
EFI_STATUS MainSetupLoop( VOID );
EFI_STATUS EFIAPI Enter_Setup();
EFI_STATUS InitEsaTseInterfaces (void);
VOID StopClickEvent(VOID);
BOOLEAN FormBrowserHandleValid(VOID);
BOOLEAN IsESASetupFormBrowserSupport(VOID);
void SendFormSetupLoop();
extern BOOLEAN gEnterSetup;
#if SETUPLOOP_OVERRIDE_SUPPORT
void LemPreSetupLoopHook();
extern BOOLEAN gLemEnterSetup;
#endif
EFI_STATUS MainSetupLoopHook( VOID )
{// Modified MainSetupLoop as board module hook
	
	EFI_STATUS Status = EFI_SUCCESS;
	
	Status = InitEsaTseInterfaces ();
	
	if (!EFI_ERROR (Status))
	{
	    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][ESA Mode] EsaBin.c MainSetupLoopHook entry \n"));
#if SETUPLOOP_OVERRIDE_SUPPORT
	    // add a LEM hook before SetupLoop 
	    LemPreSetupLoopHook();

	    if(gLemEnterSetup == FALSE){
	        gEnterSetup = FALSE;
	        return EFI_SUCCESS;
	    }
#endif
	    StopClickEvent();
	    if(IsESASetupFormBrowserSupport() && FormBrowserHandleValid())
	        SendFormSetupLoop();
	    else
	        Enter_Setup();
	}
	return EFI_SUCCESS;
}

#endif

//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------------------------
// Procedure:	GetESABuildVersion
//
// Description:	Function to fill the ESA build information. Fetched value from SDL tokens
//
// Input:	    UINTN *ESAMajor, UINTN *ESAMinor, UINTN *ESABuild
//
// Output:      VOID 
//
//-------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID GetESABuildVersion(UINTN *ESAMajor, UINTN *ESAMinor, UINTN *ESABuild)
{
	*ESAMajor = ESA_MAJOR;
	*ESAMinor = ESA_MINOR;
	*ESABuild = ESA_BUILD;
}

//<AMI_PHDR_START>
//--------------------------------------------------------------------------------------------------------------------
// Procedure:	GetCopyRightYear
//
// Description:	Get CopyRight Year from TimeStamp.h which is same as Build Year
//
// Input:		UINT16 * 
//					
// Output:		VOID
//
//-------------------------------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID GetCopyRightYear(UINT16 *CopyRightYear)
{
	//Get the Build Year from TimeStamp.h
	CHAR8 BuildYear[5] = FOUR_DIGIT_YEAR;
	//convert the BuildYear which is in String format to UINT16 format
	*CopyRightYear = (Str2No(BuildYear[0])*0x1000 + Str2No(BuildYear[1]) * 0x100 + Str2No(BuildYear[2]) * 0x10 + Str2No(BuildYear[3]));	
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsEsaTransition2DEnabled
//
// Description:	Returns token value of ESA_TRANSITION_2D
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsEsaTransition2DEnabled(void)
{
#ifdef ESA_TRANSITION_2D
	return ESA_TRANSITION_2D;
#else
	return 0;
#endif  
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetEsaSlideAnimatePageDuration
//
// Description:	Returns token value of SLIDE_ANIMATE_PAGE_DURATION
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetEsaSlideAnimatePageDuration(void)
{
#ifdef SLIDE_ANIMATE_PAGE_DURATION
	return SLIDE_ANIMATE_PAGE_DURATION;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetEsaSlideAnimateMovingDuration
//
// Description:	Returns token value of SLIDE_ANIMATE_MOVING_DURATION
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetEsaSlideAnimateMovingDuration(void)
{
#ifdef SLIDE_ANIMATE_MOVING_DURATION
	return SLIDE_ANIMATE_MOVING_DURATION;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsEsaExtendedImageSupportEnabled
//
// Description:	Returns TRUE if any one of SETUP_GIF_LOGO_SUPPORT, SETUP_JPEG_LOGO_SUPPORT and SETUP_PCX_LOGO_SUPPORT enabled.
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsEsaExtendedImageSupportEnabled(void)
{
	//return 1;
#if SETUP_GIF_LOGO_SUPPORT
	return SETUP_GIF_LOGO_SUPPORT;
#elif SETUP_JPEG_LOGO_SUPPORT
	return SETUP_JPEG_LOGO_SUPPORT;
#elif SETUP_PCX_LOGO_SUPPORT
	return SETUP_PCX_LOGO_SUPPORT;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsSetupPNGLogoSupportEnabled
//
// Description:	Returns token value of SETUP_PNG_LOGO_SUPPORT
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsSetupPNGLogoSupportEnabled(void)
{
#ifdef SETUP_PNG_LOGO_SUPPORT
	return SETUP_PNG_LOGO_SUPPORT;
#else
	return 0;
#endif  
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_COPYRIGHT
//
// Description:	Returns token value of STR_COPYRIGHT
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_COPYRIGHT(void)
{
	return STRING_TOKEN(STR_COPYRIGHT);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_NO_ITEMS
//
// Description:	Returns token value of STR_NO_ITEMS
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_NO_ITEMS(void)
{
	return STRING_TOKEN(STR_NO_ITEMS);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_EFI_FILES
//
// Description:	Returns token value of STR_EFI_FILES
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_EFI_FILES(void)
{
	return STRING_TOKEN(STR_EFI_FILES);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_ALL_FILES
//
// Description:	Returns token value of STR_ALL_FILES
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT16 GetSTR_ALL_FILES(void)
{
	return STRING_TOKEN(STR_ALL_FILES);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_XML_FILES
//
// Description:	Returns token value of STR_XML_FILES
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT16 GetSTR_XML_FILES(void)
{
	return STRING_TOKEN(STR_XML_FILES);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_LIB_FILES
//
// Description:	Returns token value of STR_LIB_FILES
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT16 GetSTR_LIB_FILES(void)
{
	return STRING_TOKEN(STR_LIB_FILES);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FS_ERROR_USE_ANOTHERFILE
//
// Description:	Returns token value of STR_FS_ERROR_USE_ANOTHERFILE
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT16 GetSTR_FS_ERROR_USE_ANOTHERFILE(void)
{
	return STRING_TOKEN(STR_FS_ERROR_USE_ANOTHERFILE);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FS_ERROR_GOBACK
//
// Description:	Returns token value of STR_FS_ERROR_GOBACK
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT16 GetSTR_FS_ERROR_GOBACK(void)
{
	return STRING_TOKEN(STR_FS_ERROR_GOBACK);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FS_ERROR_INPUTFILE_NOTPRESENT
//
// Description:	Returns token value of STR_FS_ERROR_INPUTFILE_NOTPRESENT
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_FS_ERROR_INPUTFILE_NOTPRESENT(void)
{
	return STRING_TOKEN(STR_FS_ERROR_INPUTFILE_NOTPRESENT);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FS_ERROR_NOFILE
//
// Description:	Returns token value of STR_FS_ERROR_NOFILE
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_FS_ERROR_NOFILE(void)
{
	return STRING_TOKEN(STR_FS_ERROR_NOFILE);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FILE_BROWSER_OPEN
//
// Description:	Returns token value of STR_FILE_BROWSER_OPEN
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_FILE_BROWSER_OPEN(void)
{
	return STRING_TOKEN(STR_FILE_BROWSER_OPEN);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_FILE_BROWSER_SAVE
//
// Description:	Returns token value of STR_FILE_BROWSER_SAVE
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_FILE_BROWSER_SAVE(void)
{
	return STRING_TOKEN(STR_FILE_BROWSER_SAVE);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_INSTALLED
//
// Description:	Returns token value of STR_INSTALLED
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_INSTALLED(void)
{
	return STRING_TOKEN(STR_INSTALLED);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_NOT_INSTALLED
//
// Description:	Returns token value of STR_NOT_INSTALLED
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_NOT_INSTALLED(void)
{
	return STRING_TOKEN(STR_NOT_INSTALLED);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetSTR_BMP_FILES
//
// Description:	Returns token value of STR_BMP_FILES
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT16 GetSTR_BMP_FILES(void)
{
	return STRING_TOKEN(STR_BMP_FILES);
}

/**
    Returns token TSE_ISOLATE_SETUP_DATA value for checking Isolating SetupData
	 Feature is enabled or not

    @param VOID

    @retval BOOLEAN

**/


BOOLEAN   EsaIsIsolateSetupDataSupported (VOID)
{
#ifdef TSE_ISOLATE_SETUP_DATA
	return TSE_ISOLATE_SETUP_DATA;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsCursorBlinkEnabled
//
// Description:	Returns token value of ESA_CURSOR_BLINK_TIMER
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int IsCursorBlinkEnabled(void)
{
#ifdef ESA_CURSOR_BLINK_TIMER
	return ESA_CURSOR_BLINK_TIMER;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsCursorMovementEnabled
//
// Description:	Returns token value of ESA_CURSOR_MOVEMENT_SUPPORT
//
// Input:		void
//
// Output:		boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsCursorMovementEnabled(void)
{
#ifdef ESA_CURSOR_MOVEMENT_SUPPORT
	return ESA_CURSOR_MOVEMENT_SUPPORT;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetESACursorWidth
//
// Description:	Returns token value of ESA_CURSOR_WIDTH
//
// Input:		void
//
// Output:		int
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
int GetESACursorWidth(void)
{
#ifdef ESA_CURSOR_WIDTH
	return ESA_CURSOR_WIDTH;
#else
	return 0;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsTseAnsiEscCodeSupported
//
// Description:	Returns token value of TSE_ANSI_ESC_CODE_SUPPORT
//
// Input:		void
//
// Output:		BOOLEAN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsTseAnsiEscCodeSupported()
{
#if TSE_ANSI_ESC_CODE_SUPPORT
	return TSE_ANSI_ESC_CODE_SUPPORT;
#else
	return 0;
#endif
}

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
/**
    Returns token ESA_VERTICAL_SCROLL_STEP_COUNT value to override default scrolling step
    for vertical scrollviews/scrollbar, if not set, defaults will be used

    @param VOID

    @retval int

**/

int GetVerticalScrollStepCount(void)
{
#ifdef ESA_VERTICAL_SCROLL_STEP_COUNT
	return ESA_VERTICAL_SCROLL_STEP_COUNT;
#else
	return 0;
#endif  
}

/**
    Returns token ESA_HORIZONTAL_SCROLL_STEP_COUNT value to override default scrolling step
    for horizontal scrollviews/scrollbar, if not set, defaults will be used

    @param VOID

    @retval int

**/

int GetHorizontalScrollStepCount(void)
{
#ifdef ESA_HORIZONTAL_SCROLL_STEP_COUNT
	return ESA_HORIZONTAL_SCROLL_STEP_COUNT;
#else
	return 0;
#endif  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetESA_LEFT_TRIM_STRING
//
// Description:	function to know trim will perform on string
//
// Input:		VOID
//
// Output:	Boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

BOOLEAN GetESA_LEFT_TRIM_STRING(void)
{
	#ifdef ESA_LEFT_TRIM_STRING
		return ESA_LEFT_TRIM_STRING;
	#else
		return FALSE;
	#endif
}

BOOLEAN IsEfiTimestampSupported(void)
{
	#ifdef EFI_TIMESTAMP_SERVICE_SUPPORTED
		return EFI_TIMESTAMP_SERVICE_SUPPORTED;
	#else
		return 0;
	#endif
}

/**
Returns POPUP_MENU_ENTER_SETUP token value

@param      VOID

@retval     BOOLEAN

**/
BOOLEAN IsESAPopupMenuEnterSetup(void)
{
#if POPUP_MENU_ENTER_SETUP 
	return TRUE;
#else
	return FALSE;
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsESAControlReConnect
//
// Description:	Check For ReconnectFlag was Set or Not
//
// Input:		UINT32 PgIndex, UINT32 CtrlIndex
//
// Output:	Boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

BOOLEAN IsESAControlReConnect(UINT32 PgIndex, UINT32 CtrlIndex)
{
	#ifdef ESA_RECONNECT_SUPPORT
			return IsControlReConnect(PgIndex,CtrlIndex);
	#else
			return FALSE;
	#endif
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsESAControlReConnectSupport
//
// Description:	Check For Reconnect Support Enable or Disable
//
// Input:		VOID
//
// Output:	Boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsESAControlReConnectSupport(void)
{
	#ifdef ESA_RECONNECT_SUPPORT
			return TRUE;
	#else
			return FALSE;
	#endif
}

#ifndef ESA_RECONNECT_SUPPORT
EFI_STATUS DoReConnectPageHandles(void)
{
	return EFI_SUCCESS;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	IsESADumpMemoryInUseSupport
//
// Description:	Check For memory dump in use support Enable or Disable
//						if it is enabled,Will print the memory allocated from SkNEW/SkNEW_ARGS/SkNEW_ARRAY but not freed.
//						if it is Disabled,won't print. 
// Input:		VOID
//
// Output:	Boolean
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN IsESADumpMemoryInUseSupport(void)
{
#ifdef ESA_DUMP_MEMORY_PTR_IN_USE
	return ESA_DUMP_MEMORY_PTR_IN_USE;
#else
	return FALSE;
#endif
}

#if !TSE_FOR_EDKII_SUPPORT
#if !defined(MDE_PKG_VERSION) ||  (MDE_PKG_VERSION < 10)
char *strcpy(char *  s1, const char *  s2);
VOID EfiStrCpy(IN CHAR16 *Destination, IN CHAR16 *Source);
VOID MemCpy(VOID* pDestination, VOID* pSource, UINTN Length);
UINTN EfiStrLen (IN CHAR16   *String);
UINTN
EFIAPI
AsciiStrLen ( IN      CONST CHAR8               *String);
EFI_STATUS EFIAPI AsciiStrCpyS (
    OUT CHAR8        *Destination,
    IN  UINTN        DestMax,
    IN  CONST CHAR8  *Source
  )
{
    if(DestMax <  AsciiStrLen(Source))
    {
        MemCpy(Destination,(VOID*)Source,(DestMax * sizeof(CHAR16)));
        Destination[DestMax] =L'\0';
    }
    else
        strcpy(Destination,Source);
    return EFI_SUCCESS;
}

EFI_STATUS EFIAPI StrCpyS (
  OUT CHAR16       *Destination,
  IN  UINTN        DestMax,
  IN  CONST CHAR16 *Source
  )
{  
    
    if(DestMax <  EfiStrLen((CHAR16 *)Source))
    {
        MemCpy(Destination,(VOID*)Source,(DestMax * sizeof(CHAR16)));
        Destination[DestMax] =L'\0';
    }
    else
        EfiStrCpy(Destination,(CHAR16 *)Source);
    
    return EFI_SUCCESS;
}
#endif
#endif

#if TSE_BUILD > 0x1274
extern EFI_STATUS SetupReentryHookHook(VOID);
#endif

EFI_STATUS SetupReentry(VOID)
{
#if TSE_BUILD > 0x1274
    SetupReentryHookHook();
#endif
    return EFI_SUCCESS;
}

/**

This is dummy hook function called from ESADriverEntryHookHook().

@param[in] VOID

@retval VOID.

*/
VOID ESADriverEntryHook(VOID){}

//[AMIASP_MOD]+ >>> Returns  SYSTEM_SUMMARY_FORM_ID  value from  AutoId.h
#if ESA_CUSTOM_SUPPORT
int GetSystemSummaryFormId(void)
{
#ifdef SYSTEM_SUMMARY_FORM_ID
    return SYSTEM_SUMMARY_FORM_ID;
#else
    return 0;
#endif  
}
#endif
//[AMIASP_MOD]+ <<<

//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2011, American Megatrends, Inc.    **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                     Phone: (770)-246-8600                   **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
