//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file SoftKbd.h
    Soft Keyboard driver

**/

#ifndef _SOFT_KBD_DRIVER_H_
#define _SOFT_KBD_DRIVER_H_

//---------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/AmiKeycode.h>
#include <Protocol/SimplePointer.h>
#include <Protocol/SoftKbdProtocol.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/MouseProtocol.h>
#include <Protocol/SoftKbdRestoreProtocols.h>
#include <Protocol/HiiFont.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
//---------------------------------------------------------------------------

#define MILLISECOND     10000
#define BUFFER_SIZE  16

#ifndef EFI_MOUSE_DRIVER_PROTOCOL_GUID
#ifdef AMI_MOUSE_PROTOCOL_GUID
#define EFI_MOUSE_DRIVER_PROTOCOL_GUID AMI_MOUSE_PROTOCOL_GUID
#endif
#endif

typedef struct {
    UINT8 makecode;
    UINT8 efi_scancode;
    UINT8 efi_key;
} EFI_EXTKEY;


typedef struct {
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL iSimpleIn;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL iSimpleInEx;
    AMI_EFIKEYCODE_PROTOCOL iKeycodeInEx;
    AMI_EFI_KEY_DATA    SoftKbdKeyData;
    EFI_HANDLE          SoftKeyHandle;
    BOOLEAN             KeyIsReady;
    UINT8               ScannerState;
    AMI_EFI_KEY_DATA*   KeyBufHead;
    AMI_EFI_KEY_DATA*   KeyBufTail;
    AMI_EFI_KEY_DATA*   KeyBufStart;
    AMI_EFI_KEY_DATA*   KeyBufEnd;
    VOID*               SoftKbdPrivate;   
} SOFTKEYBOARD;

typedef struct _BLT_PIXEL_DATA {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL *BltBuffer;
    UINTN                         BltSize;
    UINT32                        ImageHeight;
    UINT32                        ImageWidth;
} BLT_PIXEL_DATA;
//
// SOFT_KBD_PROTOCOL protocol functions
//
EFI_STATUS 
EFIAPI
InitializeSoftKbd ( 
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
InitSoftKbdDrawSetupBbsIcon (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
DrawSoftKbdSetupBbsIcon (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SoftKbdActivate (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SoftKbdDeactivate (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SoftKbdActDeactButton (
    IN SOFT_KBD_PROTOCOL    *This 
);

BOOLEAN 
EFIAPI
ScreenChange ( 
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SetKbdLayout (
    IN SOFT_KBD_PROTOCOL    *This,
    IN SOFT_KEY_LAYOUT	   SoftKeyLayout 
);

EFI_STATUS 
EFIAPI
GetDimension ( 
    IN  SOFT_KBD_PROTOCOL    *This,
    OUT UINT32	           *Width,   // In pixels
    OUT UINT32	           *Height   // In pixels 
);

EFI_STATUS 
EFIAPI 
SetPosition ( 
    IN SOFT_KBD_PROTOCOL    *This,
    IN BOOLEAN              DefaultPosition,
    IN UINT32	              Top,  // In pixels
    IN UINT32	              Left  // In pixels
); 


EFI_STATUS 
EFIAPI 
GetPosition ( 
    IN SOFT_KBD_PROTOCOL    *This,
    IN BOOLEAN              DefaultPosition,
    OUT UINT32	          *Top,    // In pixels
    OUT UINT32	          *Left    // In pixels
);

EFI_STATUS 
EFIAPI
UpdateMouseInterface ( 
    IN SOFT_KBD_PROTOCOL    *This,
    IN DXE_MOUSE_PROTOCOL	  *MouseProtocol 
);

EFI_STATUS 
EFIAPI
StopSoftKbd ( 
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SetSoftKbdGOP (
    IN SOFT_KBD_PROTOCOL               *This,
    IN EFI_GRAPHICS_OUTPUT_PROTOCOL    *GOP,
    IN BOOLEAN                         RestoreOptimization 
);

EFI_STATUS 
EFIAPI
UpdateScreenBuffer (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
GetSoftKBDImageBuffer (
    IN SOFT_KBD_PROTOCOL                 *This ,
    OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL    **SoftKBDBuffer 
);

VOID 
EFIAPI
ProcessKeyTouch (
    IN SOFT_KBD_PROTOCOL                 *This 
);

EFI_STATUS 
EFIAPI
SoftKbdBootStatus (
    IN SOFT_KBD_PROTOCOL    *This,
    IN SOFT_KBD_POST_STATUS PostStatus
);

//
// SOFTKEYBOARD SimpleTextIn functions
//
EFI_STATUS 
EFIAPI
SoftKbdReset (
    IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,   
    IN BOOLEAN ExtendedVerification 
);

EFI_STATUS 
EFIAPI
SoftKbdReadKey (
    IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    OUT EFI_INPUT_KEY *key 
);

EFI_STATUS 
EFIAPI
SoftKbdResetEx ( 
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,  
    IN BOOLEAN ExtendedVerification 
);

EFI_STATUS 
EFIAPI
SoftKbdReadKeyEx (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    OUT EFI_KEY_DATA *KeyData 
);

EFI_STATUS 
EFIAPI
SoftKbdReadEfiKeyEx (
    IN AMI_EFIKEYCODE_PROTOCOL *This,
    OUT AMI_EFI_KEY_DATA *KeyData 
);

EFI_STATUS 
EFIAPI
SetState (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_KEY_TOGGLE_STATE *KeyToggleState 
);

EFI_STATUS 
EFIAPI
RegisterKeyNotify (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_KEY_DATA *KeyData,
    IN EFI_KEY_NOTIFY_FUNCTION KeyNotificationFunction,
    OUT EFI_HANDLE *NotifyHandle 
);

EFI_STATUS 
EFIAPI
UnRegisterKeyNotify (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    IN EFI_HANDLE NotificationHandle 
);

VOID
EFIAPI
OnWaitingOnSoftKey (
    IN EFI_EVENT   Event, 
    IN VOID        *Context 
);

//
// Module Private functions
//
EFI_STATUS
EFIAPI
SoftKbdEntryPoint (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable 
);

EFI_STATUS	
InstallSimpleTextIn (
    IN VOID                 *SoftKbdPrivate,
    IN EFI_SYSTEM_TABLE     *SystemTable 
);

VOID 
UnInstallSimpleTextIn (
    IN EFI_EVENT Event, 
    IN VOID *Context 
);

EFI_STATUS 
DrawSoftKbdBBSPopupIcon (
    IN SOFT_KBD_PROTOCOL    *This 
);

EFI_STATUS 
DrawSoftKbdSetupIcon (
    IN SOFT_KBD_PROTOCOL    *This 
);

VOID 
EFIAPI
ProcessKeyTouchCallback (
    IN EFI_EVENT Event, 
    IN VOID *Context 
);

EFI_STATUS
InitSoftKbdBuffer ( VOID );

VOID 
EFIAPI
SetupActivated (
	EFI_EVENT Event,
	VOID      *Context 
);

VOID 
ShiftKeyActivated (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
DeActivateShiftKey (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
AltKeyActivated (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
DeActivateAltKey (
    IN SOFTKEYBOARD *SoftKbd  
);

VOID 
CtrlKeyActivated (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
DeActivateCtrlKey (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
CapsLockKeyActivated (
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
DeActivateCapsLockKey (
    IN SOFTKEYBOARD *SoftKbd 
);
#if BITLOCKER_SOFTKBD_SUPPORT
VOID 
ActivateWindowsLogoKey(
    IN SOFTKEYBOARD *SoftKbd 
);

VOID 
DeActivateWindowsLogoKey(
   IN SOFTKEYBOARD *SoftKbd
);
#endif

VOID
EndCtrlAltShift (VOID);

BOOLEAN
IsLetter (
    UINT8   data 
);

EFI_STATUS
SoftCheckKeyNotify (
    IN AMI_EFI_KEY_DATA    *Key
);

EFI_STATUS
SoftKbdProcessScanCode (
    IN SOFTKEYBOARD *SoftKbd,
    IN UINT8         ScanCode 
);

EFI_STATUS
InsertKeyToBuffer (
    IN SOFTKEYBOARD *SoftKbd,
    IN AMI_EFI_KEY_DATA    *Key 
);

EFI_STATUS
GetKeyFromBuffer (
    IN SOFTKEYBOARD *SoftKbd,
    VOID        *Key,
    UINT8       KeySize 
);

EFI_STATUS
SoftKbdCheckPartialKey (
    IN SOFTKEYBOARD *SoftKbd,
    EFI_KEY_DATA    *Key 
);

EFI_STATUS
CheckShiftState (     
    IN SOFTKEYBOARD *SoftKbd
);

BOOLEAN
FindScanCodeAndUnicode (
    IN SOFTKEYBOARD *SoftKbd,
    IN UINT8         ScanCode
);

EFI_STATUS 
ProcessMultiLanguage (
    IN OUT  AMI_EFI_KEY_DATA    *KeyData
);

VOID 
SignalProtocolEvent (
    IN EFI_GUID *ProtocolGuid
);

VOID EFIAPI LocateGopProtocol(
    IN  EFI_EVENT    Event,
    IN  VOID         *Context
);

VOID EFIAPI LocateSimpleTextOutProtocol(
    EFI_EVENT   Event, 
    VOID       *Context
);
#if DYNAMIC_ALPHABET_KEY

UINT8
CheckKeyType (
    UINT8   data 
);

VOID
CreateModifierKeys (
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    *data,
    UINTN   Width,
    UINTN   Height 
);
#endif

#if SOFTKBD_ICON_SUPPORT

VOID EFIAPI PostIconPressed (
     IN EFI_EVENT    Event,
     IN VOID         *Context );

VOID EFIAPI SoftKbdActButton(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);

VOID EFIAPI SoftKbdDeActButton(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);

VOID EFIAPI SoftKbdEscButton(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);

VOID
EFIAPI
ClearSetupBBSIcon(
    EFI_EVENT Event,
    VOID      *Context 
);
#endif

#if SOFTKBD_DESIGN_SELECTION == 2
VOID   
UpdateKeyHeight (
    IN    BLT_PIXEL_DATA                     *InputImageData,        
    IN    UINTN                              NewHeight,
    OUT   EFI_GRAPHICS_OUTPUT_BLT_PIXEL      *OutputImagebuffer                  
);
VOID
UpdateKeyWidth (
    IN     BLT_PIXEL_DATA                      *InputImageData,
    IN     UINTN                                NewWidth,
    OUT    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       *OutputImagebuffer
);
#endif
#if SETUP_CLOSE_KEY
VOID EFIAPI CloseKeyAdjustment(
    IN EFI_EVENT    Event,
    IN VOID         *Context
);
#endif
#if BITLOCKER_SOFTKBD_SUPPORT
VOID 
EFIAPI
ActDeActIconNotify(
    EFI_EVENT Event,
    VOID      *Context 
);

VOID 
EFIAPI
StopSoftKbdOnExitBoot(
    EFI_EVENT Event,
    VOID      *Context 
);

BOOLEAN OemActivateSoftKbd(VOID);

EFI_STATUS
EFIAPI 
SoftKbdCheckForKey(
    IN  EFI_KEY_DATA *Key
);

EFI_STATUS 
ActivateSoftKbdForBitLocker (
    IN  VOID     *This 
);

#endif //End of BITLOCKER_SOFTKBD_SUPPORT



#endif


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
