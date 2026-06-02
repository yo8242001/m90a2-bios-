//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2011, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		esa.h
//
// Description:	Header file for esa functionalities.
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _ESABIN_H_
#define	_ESABIN_H_
#ifndef EFI_BROWSER_ACTION_REQUEST_RECONNECT
#define EFI_BROWSER_ACTION_REQUEST_RECONNECT      8
#endif
VOID ESAHandleSaveAndExit(VOID);
VOID ESAHandleExitApplication(VOID);
VOID ESAHandleExitApplicationNoMsg (VOID);
VOID ESAHandleSaveAndReset(VOID);
VOID ESAHandleResetSys(VOID);
VOID ESAHandleSaveWithoutExit(VOID);
VOID ESAHandleLoadPreviousValues(VOID);
VOID ESAHandleLoadOptimalDefaults(VOID);

VOID ESAHandleSaveUserDefaults(VOID);
VOID ESAHandleRestoreUserDefaults(VOID);
VOID ESAHandleBootAddBootOption(VOID);
EFI_STATUS ESALaunchFileSystemForAddBootOption(VOID);   //File browser support in AddBootOption
EFI_STATUS ESALaunchFileSystemForAddDriverOption (VOID);
EFI_STATUS ESALaunchFileSystem (UINT32 Variable);
VOID ESAHandleDriverAddDriverOption (VOID);
VOID ESASaveUserDefaultsSilently(VOID);
VOID ESALoadUserDefaultsSilently(VOID);
VOID ESAHandleExitWithoutSave(VOID);
VOID ESAHandleFailsafeKey( VOID );
VOID ESASetupShowDebugScreen(VOID);
VOID ESAGetScreenBuffer(VOID);

VOID EsaLoadOptimalDefaults( UINTN gMsgBoxData );

//To Maintain compatibility with Ezport
VOID ESAHandleSaveAndExitKey(VOID *vapp, VOID *hotkey, VOID *cookie);
VOID ESAHandleExitApplicationKey(VOID *vapp, VOID *hotkey, VOID *cookie);
VOID ESAHandleLoadPreviousValuesKey(VOID *vapp, VOID *hotkey, VOID *cookie);
VOID ESAHandleLoadOptimalDefaultsKey( VOID *vapp, VOID *hotkey, VOID *cookie);
VOID ESAHandleExitWithoutSaveKey( VOID *vapp, VOID  *hotkey, VOID *cookie  );
VOID ESAHandlePrnScrnKey( VOID *vapp, VOID *hotkey, VOID *cookie  );
VOID ESAHandleHelpKey (VOID *vapp, VOID *hotkey, VOID *cookie );
VOID ESASetupShowDebugScreenKey(VOID *vapp, VOID *hotkey, VOID *cookie );
VOID ESAHandleSaveResetKey (VOID *vapp, VOID *hotkey, VOID *cookie ); //[ASP_MOD] + support LEM Hotkey
VOID ESAHandleResetSysKey (VOID *vapp, VOID *hotkey, VOID *cookie ); //[ASP_MOD] + support LEM Hotkey
VOID ESAHandleComboKeyCtrlQ (VOID *vapp, VOID *hotkey, VOID *cookie ); //[ASP_MOD] + support CTRL+Q to switch performance mode
//ESA hooks definitions for control customization
void CreateNodeAttributesHook(void* GUIAttributeList, void* AttribTable);
void CreateControlByTypeHook(void *CtrlNode, void *Parent, void** GUICtrl);
void GetValueHook (void* ControlHandle,  void** Value, UINT32* ByteLength );
void GetDataSrcHook (void* ControlHandle, void** DataSrcStruct);
void GetStateHook (void* ControlHandle, UINT8* State);
void GetFocusableHook(void* ControlHandle, BOOLEAN* Focusable);
EFI_STATUS ControlCallbackHandlerHook (void* ControlHandle, void* Action, void* Value);
EFI_STATUS MsgBoxEscCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxOkCallback (VOID *ControlHandle);
EFI_STATUS MsgBoxCancelCallback (VOID *ControlHandle);
EFI_STATUS MsgBoxPWDOkCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxPWDCancelCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxPWDEscCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxPostOKCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxPostCancelCallback(VOID *ControlHandle);
EFI_STATUS MsgBoxPostEscCallback(VOID *ControlHandle);
EFI_STATUS FileBrowserEscCallback(VOID *ControlHandle);
void ShowSetupStartingPage();
void InitNodesAndViews();
void FreePageTreeNodes();
void ESADriverEntryHook();
extern VOID SetupShowDebugScreen(VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleEscKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleHelpKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandlePrevValuesKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleFailsafeKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleOptimalKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleSaveExitKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandlePrnScrnKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID	PrntScrnKeyNotification(VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleGetScreenBuffer(VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleComboKeyCtrlQ( VOID *app, VOID *hotkey, VOID *cookie ); //[ASP_MOD] + support CTRL+Q to switch performance mode
EFI_STATUS EFIAPI AsciiStrCpyS (
    OUT CHAR8        *Destination,
    IN  UINTN        DestMax,
    IN  CONST CHAR8  *Source
  );
EFI_STATUS EFIAPI StrCpyS (
    OUT CHAR16 *Destination,
    IN UINTN DestMax,
    IN CONST CHAR16 *Source
);


BOOLEAN IsValidFileExtension(CHAR16 *Filename, CHAR16 *Extension);
#endif /* _ESABIN_H_ */


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
