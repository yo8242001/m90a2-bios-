//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file SoftKbdProtocol.h
    Efi Soft Keyboard protocol
    
    This protocol provides set of services to activate, deactivate and consume
    input from a virtual onscreen keyboard.
**/

#ifndef __SOFT_KBD_PROTOCOL_H__
#define __SOFT_KBD_PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <Protocol/MouseProtocol.h>
#define EFI_SOFT_KBD_PROTOCOL_GUID \
    {0x96fd60f3, 0xbc8, 0x4a11,{ 0x84, 0xf1, 0x2e, 0xb1, 0xcb, 0x5b, 0xa5, 0xa3 }}

#define EFI_FONT_SIZE_PROTOCOL_GUID \
    {0x365c7b31, 0xea68, 0x4c82,{ 0xbb, 0x0, 0x65, 0x39, 0x2f, 0x47, 0x78, 0x3b }}

#define SOFTKBD_KEYPRESS_SOUND_PROTOCOL_GUID \
    {0x9dd0a4dc, 0xefa3, 0x4caf,{ 0xa0, 0x1e, 0x28, 0x95, 0xb, 0x1, 0x17, 0x74 }}


typedef struct _SOFT_KBD_PROTOCOL SOFT_KBD_PROTOCOL;
typedef struct _SOFTKBD_KEYPRESS_SOUND_PROTOCOL SOFTKBD_KEYPRESS_SOUND_PROTOCOL;

//
// SoftKeyboard Layouts
//
typedef enum _SOFT_KEY_LAYOUT {
    SOFT_KEY_LAYOUT_FULL_US_KEYBOARD = 0,
    SOFT_KEY_LAYOUT_NUMERIC, 
    SOFT_KEY_LAYOUT_ALPHA_NUMERIC,
    SOFT_KEY_LAYOUT_PRINTABLE_KEYS,
#if WINDOWS8_KEYBOARD_LAYOUT
    SOFT_KEY_LAYOUT_NUMERIC_SPECIAL,
#endif
    SOFT_KEY_LAYOUT_FUNCTION_KEYS
} SOFT_KEY_LAYOUT;

typedef enum _SOFT_KBD_POST_STATUS {
    BOOT_UEFI_OS = 1
} SOFT_KBD_POST_STATUS;

//
//Soft Kbd Protocol Functions
//

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_INITIALIZE)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_SETUP_ICON)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_DRAW_SETUP_ICON)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_ACTIVATE)( 
  IN SOFT_KBD_PROTOCOL    *This
 );

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_DEACTIVATE)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_ACTIVATE_DEACTIVATE_BUTTON)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef BOOLEAN (EFIAPI *EFI_SOFTKBD_SCREENCHANGE)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_SET_KEY_LAYOUT)( 
  IN SOFT_KBD_PROTOCOL    *This,
  IN SOFT_KEY_LAYOUT	   SoftKeyLayout
 );

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_GET_DIMENSION)( 
  IN  SOFT_KBD_PROTOCOL    *This,
  OUT UINT32	           *Width,
  OUT UINT32	           *Height
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_SET_POSITION)( 
  IN SOFT_KBD_PROTOCOL    *This,
  IN BOOLEAN              DefaultPosition,
  IN UINT32	              Top,
  IN UINT32	              Left
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_GET_POSITION)( 
  IN SOFT_KBD_PROTOCOL    *This,
  IN BOOLEAN              DefaultPosition,
  OUT UINT32	          *Top,
  OUT UINT32	          *Left
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_UPDATE_MOUSE_INTERFACE)( 
  IN SOFT_KBD_PROTOCOL    *This,
  IN DXE_MOUSE_PROTOCOL	  *MouseProtocol
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_STOP)( 
  IN SOFT_KBD_PROTOCOL    *This
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_SET_GOP)(
    IN SOFT_KBD_PROTOCOL               *This,
    IN EFI_GRAPHICS_OUTPUT_PROTOCOL    *GOP,
    IN BOOLEAN                         RestoreOptimization
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_UPDATE_SCREEN_BUFFER)(
    IN SOFT_KBD_PROTOCOL    *This 
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_GET_BUFFER)( 
    IN SOFT_KBD_PROTOCOL                 *This,
    OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL    **SoftKBDBuffer
);

typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_BOOT_STATUS)( 
  IN SOFT_KBD_PROTOCOL      *This,
  IN SOFT_KBD_POST_STATUS   PostStatus
 );

typedef VOID (EFIAPI *EFI_SOFTKBD_KEYTOUCH)( 
    IN SOFT_KBD_PROTOCOL                 *This
);

typedef struct _SOFT_KBD_PROTOCOL {
  EFI_SOFTKBD_INITIALIZE            InitializeSoftKbd;
  EFI_SOFTKBD_SETUP_ICON            InitSoftKbdDrawSetupBbsIcon;
  EFI_SOFTKBD_DRAW_SETUP_ICON       DrawSoftKbdSetupBbsIcon;
  EFI_SOFTKBD_ACTIVATE              SoftKbdActivate;
  EFI_SOFTKBD_DEACTIVATE            SoftKbdDeactivate;
  EFI_SOFTKBD_ACTIVATE_DEACTIVATE_BUTTON    SoftKbdActDeactButton;  
  EFI_SOFTKBD_SCREENCHANGE          ScreenChange;
  EFI_SOFTKBD_SET_KEY_LAYOUT        SetKbdLayout;
  EFI_SOFTKBD_GET_DIMENSION         GetDimension;
  EFI_SOFTKBD_SET_POSITION          SetPosition;
  EFI_SOFTKBD_GET_POSITION          GetPosition;
  EFI_SOFTKBD_UPDATE_MOUSE_INTERFACE UpdateMouseInterface;
  BOOLEAN                           SoftKbdActive;
  EFI_SOFTKBD_STOP                  StopSoftKbd;
  EFI_SOFTKBD_SET_GOP               SetSoftKbdGOP;
  EFI_SOFTKBD_UPDATE_SCREEN_BUFFER  UpdateScreenBuffer;
  EFI_SOFTKBD_GET_BUFFER            GetSoftKBDImageBuffer;
  EFI_SOFTKBD_BOOT_STATUS           SoftKbdBootStatus;
#if BITLOCKER_SOFTKBD_SUPPORT
  BOOLEAN                           BitLockerSoftKbdCalled;
#endif
  EFI_SOFTKBD_KEYTOUCH              ProcessKeyTouch;
} SOFT_KBD_PROTOCOL;

typedef struct _FONT_SIZE_CHECK_PROTOCOL {
    UINT16          NumOfFonts;
    UINT16          *FontSizeCollection;
} FONT_SIZE_CHECK_PROTOCOL;

//
// Protocol to produce sound when any key is pressed on softkbd
//
typedef EFI_STATUS (EFIAPI *EFI_SOFTKBD_KEYPRESS_SOUND)(
    IN  SOFTKBD_KEYPRESS_SOUND_PROTOCOL  *This,
    IN  UINT8                            AsciiCode,
    IN  UINT8                            ScanCode);

typedef struct _SOFTKBD_KEYPRESS_SOUND_PROTOCOL {
    EFI_SOFTKBD_KEYPRESS_SOUND           SoftKbdKeyPressSound; // Implementation of this API has to be done by OEM.
} SOFTKBD_KEYPRESS_SOUND_PROTOCOL;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
