//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file SoftKbd.c
    EFI DXE Soft Keyboard Driver

**/ 

//---------------------------------------------------------------------------
#include <Protocol/AMIPostMgr.h>
#include "SoftKbdShape.h"
#include "SoftKbd.h"

//---------------------------------------------------------------------------

#define GLYPH_WIDTH                 8
#define GLYPH_HEIGHT                19
#define KEY_BORDER                  2
#define INVALID_COORDINATE          0xFFFFFFFF
#if DYNAMIC_ALPHABET_KEY
#define NUM_OF_ALPHABET_KEYS        26
#endif
#define MIN_HORZ_RES                800
#define MIN_VERT_RES                600

#if SOFTKBD_DESIGN_SELECTION == 1
EFI_GUID gNumericLayoutGuid        = {0x7ea61cc3, 0x2be8, 0x45e2, {0x84, 0xed, 0x44, 0x62, 0xa2, 0xc7, 0x0c, 0x5f}};
EFI_GUID gPrintableKeyLayoutGuid   = {0xadb6c1bd, 0x5e31, 0x4d8d, {0xa4, 0x86, 0xd3, 0x0b, 0x14, 0xf0, 0xe8, 0x8c}};
EFI_GUID gFullUsKbdLayoutGuid      = {0x0b91234c, 0x00dd, 0x4853, {0xae, 0x76, 0x0b, 0x84, 0x57, 0x87, 0x42, 0x14}};
EFI_GUID gSpecialNumericLayoutGuid = {0xf470f9db, 0xa783, 0x4dab, {0x9d, 0x70, 0xb6, 0x71, 0x7c, 0x64, 0x4d, 0x52}};
EFI_GUID gFunctionalKeyLayoutGuid  = {0xf2bdc908, 0xc4c4, 0x1d25, {0xd1, 0x7b, 0x97, 0x4c, 0x83, 0xf9, 0x68, 0x3d}};
#elif SOFTKBD_DESIGN_SELECTION == 2
EFI_GUID gSingleKeyImageGuid = {0x7ea61cc3, 0x2be8, 0x45e2, {0x84, 0xed, 0x44, 0x62, 0xa2, 0xc7, 0x0c, 0x5f}};
#endif
EFI_GUID    gEfiSoftKbdProtocolGuid        = EFI_SOFT_KBD_PROTOCOL_GUID;
EFI_GUID    gEfiMouseDriverProtocolGuid    = EFI_MOUSE_DRIVER_PROTOCOL_GUID;
EFI_GUID    gSoftKbdKeyPressSoundProtocolGuid = SOFTKBD_KEYPRESS_SOUND_PROTOCOL_GUID;

extern SOFTKEYBOARD                 gSoftKbd;
extern EFI_EXTKEY                   ScanCode_Table[];
SOFT_KBD_DATA                       *SoftKbdData = NULL;
SOFT_KEY_DATA                       gSoftKeyData;
TSE_POST_STATUS                     gTsePostStatus;
SOFT_KBD_RESTORE_PROTOCOL           *gSoftKbdRestoreProtocol;
EFI_GUID                            gSoftKbdRestoreGuid=EFI_SOFT_KBD_RESTORE_PROTOCOL_GUID;
static AMI_POST_MANAGER_PROTOCOL    *pAmiPostMgr = NULL;

#if SOFTKBD_ICON_SUPPORT
EFI_EXTKEY     *extkey;
#endif
    
#if DYNAMIC_ALPHABET_KEY
UINTN gAlphabetKeyIndex = 0;
UINTN gSymbolKeyIndex = 0;
#endif

#if BITLOCKER_SOFTKBD_SUPPORT
BOOLEAN     gSoftKbdIconPressed;
EFI_HANDLE  gSoftKbdKeyHandle[2];
#endif

#if SOFTKBD_DESIGN_SELECTION != 0
UINTN gKeyWidth = 0;
#endif

#if SOFTKBD_DESIGN_SELECTION == 2
typedef struct{
    UINT32 MinHorizontalRes;
    UINT32 MinVerticalRes;
    UINT16 FontSize;
} RESOLUTION_FONT_MAP;
#endif

typedef struct _SOFT_KBD_PRIVATE {
    EFI_SOFTKBD_INITIALIZE                  InitializeSoftKbd;
    EFI_SOFTKBD_SETUP_ICON                  InitSoftKbdDrawSetupBbsIcon;
    EFI_SOFTKBD_DRAW_SETUP_ICON             DrawSoftKbdSetupBbsIcon;
    EFI_SOFTKBD_ACTIVATE                    SoftKbdActivate;
    EFI_SOFTKBD_DEACTIVATE                  SoftKbdDeactivate;
    EFI_SOFTKBD_ACTIVATE_DEACTIVATE_BUTTON  SoftKbdActDeactButton;
    EFI_SOFTKBD_SCREENCHANGE                ScreenChange;
    EFI_SOFTKBD_SET_KEY_LAYOUT              SetKbdLayout;
    EFI_SOFTKBD_GET_DIMENSION               GetDimension;
    EFI_SOFTKBD_SET_POSITION                SetPosition;
    EFI_SOFTKBD_GET_POSITION                GetPosition;
    EFI_SOFTKBD_UPDATE_MOUSE_INTERFACE      UpdateMouseInterface;
    BOOLEAN                                 SoftKbdActive;
    EFI_SOFTKBD_STOP                        StopSoftKbd;
    EFI_SOFTKBD_SET_GOP                     SetSoftKbdGOP;
    EFI_SOFTKBD_UPDATE_SCREEN_BUFFER        UpdateScreenBuffer;
    EFI_SOFTKBD_GET_BUFFER                  GetSoftKBDImageBuffer;
    EFI_SOFTKBD_BOOT_STATUS                 SoftKbdBootStatus;
#if BITLOCKER_SOFTKBD_SUPPORT       
    BOOLEAN                                 BitLockerSoftKbdCalled;
#endif
    EFI_SOFTKBD_KEYTOUCH                    ProcessKeyTouch;

    EFI_HANDLE                      Handle; 
    SOFT_KBD_POST_STATUS            SoftKbdPostStatus;

    EFI_GRAPHICS_OUTPUT_PROTOCOL    *gGop;
    EFI_HII_FONT_PROTOCOL           *HiiFont;
#if DYNAMIC_ALPHABET_KEY
    KEY_POSITION                    AlphabetKeys[26];
    KEY_POSITION                    SpecialKeys[21];
    EFI_FONT_DISPLAY_INFO           *StringInfo;
    EFI_FONT_DISPLAY_INFO           *MultiCharStringInfo;
#endif 
    DXE_MOUSE_PROTOCOL              *PointerDevice;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *SimpleTxtOut;
    SOFTKBD_KEYPRESS_SOUND_PROTOCOL *KeyPressSound;

    UINTN           DisplayStartX;
    UINTN           DisplayStartY;
    UINTN           DisplayEndX;
    UINTN           DisplayEndY;

    EFI_EVENT       ReadyToBootEvent;
    EFI_EVENT       SetupActivatedEvent;
    VOID            *SetupActivatedReg;   
    EFI_EVENT       EvProcessKeyTouch;
#if SOFTKBD_ICON_SUPPORT
    UINT32          SetupIconXStart;
    UINT32          SetupIconYStart;
    BOOLEAN         SetupIconEvent;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *PostBckSetupIcon;
#if SETUP_BBS_POPUP_ENABLE
    UINT32          BbsIconXStart;
    UINT32          BbsIconYStart;
    BOOLEAN         BbsIconEvent;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *PostBckBBSIcon;
#endif
#endif
    UINT32          ActIconColumnStart;
    UINT32          ActIconRowStart;

    UINT32          DeActIconColumnStart;
    UINT32          DeActIconRowStart;
#if ESC_ICON_SUPPORT
    UINT32          EscIconColumnStart;
    UINT32          EscIconRowStart;
#endif
    BOOLEAN         SoftKbdActivateStatus;
    BOOLEAN         SoftKbdInitializeStatus;
    BOOLEAN         SoftKbdScreenActivate;
    UINT32          HorizontalResolution;
    UINT32          VerticalResolution;
#if UPDATE_SOFTKBD_SIZE_DYNAMIC || SOFTKBD_DESIGN_SELECTION == 2
    UINT32          FirstHorizontalResolution;
    UINT32          FirstVerticalResolution;
#endif
    UINTN           MaxRows;
    UINTN           MaxColumns;

    UINTN           SoftKbdResStartX;
    UINTN           SoftKbdResStartY;
    UINTN           SoftKbdResEndX;
    UINTN           SoftKbdResEndY;

    UINTN           DefaultResStartX;
    UINTN           DefaultResStartY;

    UINTN           SoftKbdResWidth;
    UINTN           SoftKbdResHeight;
    UINTN           SoftKbdBufferSize;
    UINTN           ShiftKeyStartX;
    UINTN           ShiftKeyStartY;

    UINTN           AltKeyStartX;
    UINTN           AltKeyStartY;

    UINTN           CtrlKeyStartX;
    UINTN           CtrlKeyStartY;

    UINTN           CapsLockKeyStartX;
    UINTN           CapsLockKeyStartY;
#if BITLOCKER_SOFTKBD_SUPPORT     
    UINTN           WindowsLogoKeyStartX;
    UINTN           WindowsLogoKeyStartY;
    UINTN           WindowsIndex;
#endif
    UINTN           PressStartX;
    UINTN           PressStartY;

    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *OldBltBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *CurrentBltBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *SoftKbdBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *SoftKbdImageBuffer;
    
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *KeyBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *AlpBuffer;
#if DYNAMIC_ALPHABET_KEY
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *CtrlBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *CtrlPressBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *CAPBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *CAPPressBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *AltBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *AltPressBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *ShiftBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *ShiftPressBuffer;
    
    UINTN                           CAPSWidth;
    UINTN                           CtrlWidth;
    UINTN                           AltWidth;
    UINTN                           ShiftWidth;

#if BITLOCKER_SOFTKBD_SUPPORT    
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *WindowsBuffer;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *WindowsPressBuffer;
    UINTN                           WindowsWidth;
#endif

#else
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *ENTKeyBuffer;
    UINT8                           EntKeyIndex;
#endif

    SOFT_KEY_LAYOUT SoftKeyLayout;

    UINTN           KeysInRow;
    UINTN           NumRows;

    UINTN           SoftKeyWidth;
    UINTN           SoftKeyHeight;

    UINTN           CAPSIndex;
    UINTN           CtrlIndex;
    UINTN           AltIndex;
    UINTN           ShiftIndex;

    BOOLEAN         CapsLockKeyPresent;
    BOOLEAN         ShiftKeyPresent;
    BOOLEAN         AltKeyPresent;
    BOOLEAN         GOPUpdated;
    BOOLEAN         KeyPressed;
    BOOLEAN         InRefresh;
    BOOLEAN         PositionChanged;
    
    UINT16          CharWidth;
    UINT16          CharHeight;
    
#if BITLOCKER_SOFTKBD_SUPPORT
    EFI_EVENT           ActDeActEvent;
    EFI_EVENT           SoftKbdExitBootServicesEvent;
    BOOLEAN             OemSoftKbdActive;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *BitLckSfkIcon;
#endif
    BOOLEAN          InScreenChange;
    
#if SOFTKBD_DESIGN_SELECTION == 2
    BLT_PIXEL_DATA   InputPngPixelData;
    BLT_PIXEL_DATA   UpdatedKeyData;
    UINT16           SingleCharFontSize;
    UINT16           MultiCharFontSize;
#endif  
   BOOLEAN           SoftKbdProtocolInstalled;
}SOFT_KBD_PRIVATE;

#if SOFTKBD_DESIGN_SELECTION != 0
extern EFI_STATUS 
ConvertPNGToUgaBlt ( 
    IN VOID *PNGImage, 
    IN UINT32 PNGImageSize, 
    IN OUT VOID **Blt, 
    IN OUT UINTN *BltSize, 
    OUT UINT32 *PixelHeight,
    OUT UINT32 *PixelWidth
);
EFI_STATUS
GetBitMapImageFromFV ( 
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
    IN SOFT_KEY_LAYOUT      SoftKeyLayout
);
#if SOFTKBD_DESIGN_SELECTION == 2
VOID
UpdateKeySizeBasedOnResolution (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
    IN BLT_PIXEL_DATA       *InputKeyData
); 
#endif
#endif
VOID SaveUgaScreen(
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate,
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL       *BltBuffer
);
VOID RestoreUgaScreen(
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate
);

BOOLEAN ScreenCompare (
    IN SOFT_KBD_PRIVATE *SoftKbdPrivate,
    IN UINTN            size
);

static EFI_EVENT    gSimpleTextOutProtocolEvent; 
VOID                *gSimpleTextOutProtocolEventReg;
static EFI_EVENT    gGopProtocolEvent;
VOID                *gGopProtocolEventReg;
static EFI_EVENT    gMouseProtocolEvent; 
VOID                *gMouseProtocolEventReg;

#if SETUP_CLOSE_KEY
static EFI_EVENT    gCloseKeyAdjustmentEvent;
VOID                *gCloseKeyAdjustmentRegistration;
#endif

VOID
PutImageInBuffer (
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate,
    IN UINTN               KeyStartX, 
    IN UINTN               KeyStartY, 
    IN UINTN               KeyWidth, 
    IN UINTN               KeyHeight, 
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL       *Buffer
);

#if SOFTKBD_ICON_SUPPORT
EFI_GUID      gProcessPostKeyProtocolGuid = EFI_PROCESS_POST_KEY_PROTOCOL_GUID;
static EFI_EVENT    gPostKeyEvent;
VOID                *gPostKeyEventRegistration;

EFI_GUID gActivateSoftKeyboardProtocolGuid = EFI_SOFTKEY_ACTIVATE_PROTOCOL_GUID;
static EFI_EVENT    gSoftKbdActEvent;
VOID                *gSoftKbdActRegistration;

EFI_GUID gDeActivateSoftKeyboardProtocolGuid = EFI_SOFTKEY_DEACTIVATE_PROTOCOL_GUID;
static EFI_EVENT    gSoftKbdDeActEvent;
VOID                *gSoftKbdDeActRegistration;

#if ESC_ICON_SUPPORT

EFI_GUID gProcessEscKeyProtocolGuid = EFI_PROCESS_ESC_KEY_PROTOCOL_GUID;
static EFI_EVENT    gSoftKbdEscEvent;
VOID                *gSoftKbdEscRegistration;
#endif
#endif
#if DYNAMIC_ALPHABET_KEY

VOID SetStringInfo (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate
);

BOOLEAN DrawAlphabetKeyDynamically(
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate,
    IN UINT8                Count,
    IN UINTN                KeyXPosition,
    IN UINTN                KeyYPosition
);
#endif

#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
BOOLEAN 
CloseKeySupported (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate
);
#endif

VOID 
DisplaysKey (
    IN SOFT_KBD_PRIVATE               *SoftKbdPrivate, 
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *PixelBuffer,
    IN UINTN                          KeyXPosition,
    IN UINTN                          KeyYPosition,
    IN UINTN                          Count,
    IN BOOLEAN                        PressedKey
);

VOID
UpdateSoftKbdData (
IN SOFT_KBD_PRIVATE     *SoftKbdPrivate
);

VOID
InitializeSoftKbdBuffers (
IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
IN UINTN                KeyWidth,
IN UINTN                KeyHeight
);

VOID 
FreeKeyBuffer (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate 
);

VOID
FreeSoftKbdBuffers (
IN SOFT_KBD_PRIVATE     *SoftKbdPrivate
);

VOID 
HandleKeyPressRelease (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate, 
    IN UINTN                KeyX,
    IN UINTN                KeyY,
    IN UINTN                KeyWidth,
    IN UINTN                KeyHeight,
    IN BOOLEAN              KeyPressed
);

/**@internal
    Installs SOFT_KBD_PROTOCOL once mouse driver protocol available.
           
    @param Event 
    @param Context 

          
    @retval VOID
    @endinternal
**/
VOID
EFIAPI
SoftKbdInstallAfterMouseDiver (
  IN EFI_EVENT                  Event, 
  IN VOID                       *Context 
  )
{
    EFI_STATUS           Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;

   if (SoftKbdPrivate->SoftKbdProtocolInstalled) {
        return;
   }


    // Initilize the Softkeyboard Protocol Functions.
    SoftKbdPrivate->InitializeSoftKbd = InitializeSoftKbd;
    SoftKbdPrivate->InitSoftKbdDrawSetupBbsIcon = InitSoftKbdDrawSetupBbsIcon;
    SoftKbdPrivate->DrawSoftKbdSetupBbsIcon = DrawSoftKbdSetupBbsIcon;
    SoftKbdPrivate->SoftKbdActivate = SoftKbdActivate;
    SoftKbdPrivate->SoftKbdDeactivate = SoftKbdDeactivate;
    SoftKbdPrivate->SoftKbdActDeactButton = SoftKbdActDeactButton;
    SoftKbdPrivate->ScreenChange = ScreenChange;
    SoftKbdPrivate->SetKbdLayout = SetKbdLayout;
    SoftKbdPrivate->GetDimension = GetDimension;
    SoftKbdPrivate->SetPosition = SetPosition;
    SoftKbdPrivate->GetPosition = GetPosition;
    SoftKbdPrivate->UpdateMouseInterface = UpdateMouseInterface;
    SoftKbdPrivate->StopSoftKbd = StopSoftKbd;
    SoftKbdPrivate->SetSoftKbdGOP = SetSoftKbdGOP;
    SoftKbdPrivate->UpdateScreenBuffer = UpdateScreenBuffer;
    SoftKbdPrivate->GetSoftKBDImageBuffer = GetSoftKBDImageBuffer;
    SoftKbdPrivate->SoftKbdBootStatus = SoftKbdBootStatus;
    SoftKbdPrivate->ProcessKeyTouch = ProcessKeyTouch;
    SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_FULL_US_KEYBOARD;
    SoftKbdPrivate->KeysInRow = NUM_OF_ENTRIES_IN_ROW;
    SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS;
    
    //
    //Installing the SoftKbd Protocol
    //
    Status = pBS->InstallProtocolInterface(
                                    &SoftKbdPrivate->Handle,
                                    &gEfiSoftKbdProtocolGuid,
                                    EFI_NATIVE_INTERFACE,
                                    SoftKbdPrivate);
    
    if (EFI_ERROR(Status)) {
        pBS->FreePool(SoftKbdPrivate);
        ASSERT_EFI_ERROR(Status);   
    }
    SoftKbdPrivate->SoftKbdProtocolInstalled = TRUE;
}

/**@internal
    Installs SOFT_KBD_PROTOCOL and registers protocol callback.

           
    @param ImageHandle - Image handle for this driver
    @param SystemTable - Pointer to the EFI system table.

          
    @retval EFI_SUCCESS SoftKbd protocols and callbacks are
                        registered successfully.

    @note  
      Here is the control flow of this function:
          1. Installs EFI_SOFT_KBD_PROTOCOL_GUID.
          2. Registers protocol callback for 
              EFI_SOFTKEY_ACTIVATE_PROTOCOL_GUID
              EFI_SOFTKEY_DEACTIVATE_PROTOCOL_GUID
              EFI_PROCESS_ESC_KEY_PROTOCOL_GUID
              
    @endinternal
**/ 

EFI_STATUS
EFIAPI
SoftKbdEntryPoint (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{
    EFI_STATUS          Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = NULL;
    UINTN               MaxHandles;
    UINTN               HandleListIdx;
    EFI_HANDLE          *HandleList = NULL;
    EFI_GUID            MouseDriverProtocolGuid = EFI_MOUSE_DRIVER_PROTOCOL_GUID;
    
    // Initialize the EFI driver library
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = pBS->AllocatePool (EfiBootServicesData,
                                sizeof(SOFT_KBD_PRIVATE),
                                (VOID**)&SoftKbdPrivate);
    ASSERT_EFI_ERROR(Status);
    
    pBS->SetMem(SoftKbdPrivate, sizeof (SOFT_KBD_PRIVATE), 0);
    Status = RegisterProtocolCallback( 
                                &MouseDriverProtocolGuid, 
                                SoftKbdInstallAfterMouseDiver, 
                                (VOID*)SoftKbdPrivate, 
                                &gMouseProtocolEvent, 
                                &gMouseProtocolEventReg);
    ASSERT_EFI_ERROR(Status);
  
                                   

    // Registers Callback to notify when SoftKbd is activated/deactivated.
#if SOFTKBD_ICON_SUPPORT
    Status = RegisterProtocolCallback(  &gProcessPostKeyProtocolGuid, 
                                         PostIconPressed, 
                                         (VOID*)SoftKbdPrivate, 
                                         &gPostKeyEvent, 
                                         &gPostKeyEventRegistration );
        ASSERT_EFI_ERROR(Status); 
        
    Status = RegisterProtocolCallback( &gActivateSoftKeyboardProtocolGuid, 
                                        SoftKbdDeActButton, 
                                        (VOID*)SoftKbdPrivate, 
                                        &gSoftKbdActEvent, 
                                        &gSoftKbdActRegistration );
    ASSERT_EFI_ERROR(Status);

    Status = RegisterProtocolCallback( &gDeActivateSoftKeyboardProtocolGuid, 
                                        SoftKbdActButton, 
                                        (VOID*)SoftKbdPrivate, 
                                        &gSoftKbdDeActEvent, 
                                        &gSoftKbdDeActRegistration );
    ASSERT_EFI_ERROR(Status);                                        

#if ESC_ICON_SUPPORT
    Status = RegisterProtocolCallback( &gProcessEscKeyProtocolGuid, 
                                        SoftKbdEscButton, 
                                        (VOID*)SoftKbdPrivate, 
                                        &gSoftKbdEscEvent, 
                                        &gSoftKbdEscRegistration );
    ASSERT_EFI_ERROR(Status);                                        
#endif
#endif
    
#if SETUP_CLOSE_KEY
   Status = RegisterProtocolCallback( &gAmiTseSetupEnterGuid, 
                                      CloseKeyAdjustment, 
                                      (VOID*)SoftKbdPrivate, 
                                      &gCloseKeyAdjustmentEvent, 
                                      &gCloseKeyAdjustmentRegistration );
   ASSERT_EFI_ERROR(Status);
#endif

    // Registers Callback to get notified when GOP and SimpleTextOut protocol 
    // Installed/Reinstalled.                                                                       
    Status = RegisterProtocolCallback( &gEfiGraphicsOutputProtocolGuid, 
                                        LocateGopProtocol, 
                                        (VOID*)SoftKbdPrivate, 
                                        &gGopProtocolEvent, 
                                        &gGopProtocolEventReg);
    ASSERT_EFI_ERROR(Status);
    
    // Find the Gop Protocol if already present. 
    LocateGopProtocol(NULL, (VOID*)SoftKbdPrivate);

    Status = RegisterProtocolCallback( &gEfiSimpleTextOutProtocolGuid, 
                                        LocateSimpleTextOutProtocol, 
                                        (VOID*)SoftKbdPrivate, 
                                        &gSimpleTextOutProtocolEvent, 
                                        &gSimpleTextOutProtocolEventReg);
    ASSERT_EFI_ERROR(Status);                                        

    // Locating SimpleTextOut Protocol produced by graphics driver
    // in case when softkbd initialized from shell
    if(SoftKbdPrivate->SimpleTxtOut == NULL) {

        Status = pBS->LocateHandleBuffer(ByProtocol,    
                      &gEfiSimpleTextOutProtocolGuid,
                      NULL,
                      &MaxHandles,
                      &HandleList);

        if( !EFI_ERROR(Status) ){
            //
            // Find the Simpletext out Protocol produced by graphices driver
            //
            for (HandleListIdx = 0; HandleListIdx < MaxHandles; HandleListIdx++) {
                Status = pBS->HandleProtocol(HandleList[HandleListIdx], 
                                            &gEfiSimpleTextOutProtocolGuid, 
                                            (VOID**)&SoftKbdPrivate->SimpleTxtOut);
    
                if(!EFI_ERROR(Status)) {
                    Status = pBS->OpenProtocol( HandleList[HandleListIdx],
                            &gEfiGraphicsOutputProtocolGuid,
                            NULL,
                            NULL,
                            HandleList[HandleListIdx],
                            EFI_OPEN_PROTOCOL_TEST_PROTOCOL);  
                    if(EFI_ERROR(Status)) {
                        continue;
                    } else {
                        break;
                    }
                }
            }
    
            if(HandleListIdx >= MaxHandles) {
                //
                //Unable to Find the SimpleTextout Protocol with GraphicsOutputProtocol Installed.
                //  
                SoftKbdPrivate->SimpleTxtOut=NULL;
                return EFI_NOT_FOUND;
            }
        }  
    }
    return EFI_SUCCESS;
}

/**
    Initializes SoftKbd related events and buffers.

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND    Graphicsoutput or Simplepointer  protocol instance is not found
    @retval EFI_SUCCESS      Softkbd buffers and events are initialized successfully

    @note  
      Here is the control flow of this function:
          1. Allocates SoftKbd related buffers
          2. Installs SimpleTextIn, SimpleTestInExt, AMIKeycode protocol
          3. Registers callback for ReadyToBoot event.

**/ 

EFI_STATUS 
EFIAPI
InitializeSoftKbd (
    IN SOFT_KBD_PROTOCOL    *This )
{

    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;     
    EFI_STATUS          Status;

    // Locating AMI_POST_MANAGER_PROTOCOL 
    if (pAmiPostMgr == NULL) {
        Status = pBS->LocateProtocol( &gAmiPostManagerProtocolGuid,
                                      NULL,
                                      (VOID**)&pAmiPostMgr );

        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    //Find the Graphices output protocol to draw the SoftKeyboard
    if (SoftKbdPrivate->gGop == NULL) {
        Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL,
                                     (VOID**)&SoftKbdPrivate->gGop);  
        if (EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }    
    
#if BITLOCKER_SOFTKBD_SUPPORT
    if (SoftKbdPrivate->BitLockerSoftKbdCalled) {  // Initializing the Softkbd buffers with Bitlocker sized softkbd
        SoftKbdPrivate->SoftKeyWidth = SOFTKBD_KEY_WIDTH_BITLOCKER;
        SoftKbdPrivate->SoftKeyHeight = SOFTKBD_KEY_HEIGHT_BITLOCKER;
#if DYNAMIC_ALPHABET_KEY
        // Clear StringInfo if the font size varies for Bitlocker. New Fontsize will be updated in SoftKbdActivate.
        if (SoftKbdPrivate->StringInfo) {
            if(SoftKbdPrivate->StringInfo->FontInfo.FontSize != FONT_SIZE_BITLOCKER) {
                pBS->FreePool(SoftKbdPrivate->StringInfo);
                SoftKbdPrivate->StringInfo = NULL;
            }   
        }
        
        if (SoftKbdPrivate->MultiCharStringInfo) {
            if(SoftKbdPrivate->MultiCharStringInfo->FontInfo.FontSize != FONT_SIZE_BITLOCKER) {
                pBS->FreePool(SoftKbdPrivate->MultiCharStringInfo);
                SoftKbdPrivate->MultiCharStringInfo = NULL;
            }  
        }
#endif
    }
#endif  

    if(!SoftKbdPrivate->SoftKbdInitializeStatus) {
        
        // if BITLOCKER_SOFTKBD_SUPPORT is enabled SoftKeyWidth and 
        // SoftKeyHeight will be updated above code.
#if ((SOFTKBD_DESIGN_SELECTION == 0) && (BITLOCKER_SOFTKBD_SUPPORT == 0))
        SoftKbdPrivate->SoftKeyWidth = SOFTKBD_KEY_WIDTH_POST;
        SoftKbdPrivate->SoftKeyHeight = SOFTKBD_KEY_HEIGHT_POST;
#endif
        
        // In UpdateSoftKbdData(), FirstHorizontalResolution and FirstVerticalResolution will be update
        // with actual screen resolution.
#if UPDATE_SOFTKBD_SIZE_DYNAMIC
        SoftKbdPrivate->FirstHorizontalResolution = 0;
        SoftKbdPrivate->FirstVerticalResolution = 0;
#endif
    
#if SOFTKBD_DESIGN_SELECTION == 1
        // Get the default Us keyboard Layout data
        Status = GetBitMapImageFromFV(SoftKbdPrivate, SOFT_KEY_LAYOUT_FULL_US_KEYBOARD);  
        if (EFI_ERROR(Status)) {
            return Status;
        }
#elif SOFTKBD_DESIGN_SELECTION == 2
    Status = GetBitMapImageFromFV(SoftKbdPrivate,0);    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    SoftKbdPrivate->FirstHorizontalResolution =
             SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->FirstVerticalResolution   = 
             SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
    UpdateKeySizeBasedOnResolution(SoftKbdPrivate,&SoftKbdPrivate->UpdatedKeyData);
    SoftKbdPrivate->SoftKbdResWidth =  SoftKbdPrivate->KeysInRow *SoftKbdPrivate->UpdatedKeyData.ImageWidth;    
    SoftKbdPrivate->SoftKbdResHeight = SoftKbdPrivate->NumRows * SoftKbdPrivate->UpdatedKeyData.ImageHeight;
#endif
#if SOFTKBD_DESIGN_SELECTION != 0
    if (SoftKbdData == NULL) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    sizeof(gSoftKbdData ), \
                                    (VOID**)&SoftKbdData);
        ASSERT_EFI_ERROR(Status);
        pBS->CopyMem(SoftKbdData, gSoftKbdData, sizeof(gSoftKbdData));
    }
#endif
        // Initializing SoftKbd Buffers,
        // Moved the initialization code to InitializeSoftKbdBuffers()
        InitializeSoftKbdBuffers(SoftKbdPrivate, 
                                SoftKbdPrivate->SoftKeyWidth, 
                                SoftKbdPrivate->SoftKeyHeight);

        // Install SimpleTextIn, SimpleTextInEx, KeycodeInEx
        InstallSimpleTextIn((VOID*)SoftKbdPrivate, NULL);

        // Find the mouse driver to get the simplePointer and absolutePointer devices information
        if (SoftKbdPrivate->PointerDevice == NULL) {
            Status = pBS->LocateProtocol(&gEfiMouseDriverProtocolGuid, NULL, \
                                        (VOID**)&SoftKbdPrivate->PointerDevice);
            if (EFI_ERROR(Status)) {
                return EFI_NOT_FOUND;
            }
        }

        SoftKbdPrivate->SoftKbdInitializeStatus = TRUE;
    }
    return EFI_SUCCESS;
}

/**
    Initialize SoftKbd events for POST icons  like Setup and BBS icons.

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_SUCCESS Events are created for POST icons.

**/ 

EFI_STATUS 
EFIAPI
InitSoftKbdDrawSetupBbsIcon (
    IN SOFT_KBD_PROTOCOL    *This )
{
#if SOFTKBD_ICON_SUPPORT
    SOFT_KBD_PRIVATE    *SoftKbdPrivate=(SOFT_KBD_PRIVATE *)This;       
#endif    
    EFI_STATUS          Status;

    Status = InitializeSoftKbd(This);

    if (EFI_ERROR(Status)) {
        return Status;
    }

#if SOFTKBD_ICON_SUPPORT

    // Check the SetupIcon and BBSIcon Initilization State. If already initlized just draw the 
    // Setup Icon, BBS icon and Mouse Cursor 
    if ( SoftKbdPrivate->SetupIconEvent 
#if SETUP_BBS_POPUP_ENABLE
        && SoftKbdPrivate->BbsIconEvent
#endif
        ) {

        //Draw the Setup&Bbs popup menu Icon
        DrawSoftKbdSetupBbsIcon(This);

        //Setting the Speed of the Mouse. 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
   
        return EFI_SUCCESS;
    }

    //Draw the Setup&Bbs popup menu Icon
    DrawSoftKbdSetupBbsIcon(This);
    //Initializing the Mouse  entire screen resolution /*EIP190656*/
    SoftKbdPrivate->PointerDevice->InitializePointingDevice( SoftKbdPrivate->PointerDevice,0,0, \
                                           SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution, \
                                           SoftKbdPrivate->gGop->Mode->Info->VerticalResolution );
    
    //Setting the Speed of the Mouse. 
    SoftKbdPrivate->PointerDevice->SetMouseSpeed(SoftKbdPrivate->PointerDevice, 5);

    // Create CallBack for the Setup Enter
    Status = pBS->CreateEvent (
                            EVT_NOTIFY_SIGNAL,
                            TPL_CALLBACK,
                            SetupActivated,
                            SoftKbdPrivate,
                            &SoftKbdPrivate->SetupActivatedEvent);

    if (!EFI_ERROR(Status)) {
        Status = pBS->RegisterProtocolNotify (
                            &gAmiTseSetupEnterGuid,
                            SoftKbdPrivate->SetupActivatedEvent,
                            &SoftKbdPrivate->SetupActivatedReg);
        ASSERT_EFI_ERROR(Status);
    }

    SoftKbdPrivate->SetupIconEvent = TRUE;
#if SETUP_BBS_POPUP_ENABLE
    SoftKbdPrivate->BbsIconEvent = TRUE;
#endif
#endif    
    return EFI_SUCCESS;

}   

/**
    Displays Setup and BBS popup Menu Icon

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_SUCCESS  Setup andBBS icons were displayed successfully   

**/ 

EFI_STATUS 
EFIAPI
DrawSoftKbdSetupBbsIcon (
    IN SOFT_KBD_PROTOCOL    *This )
{

    SOFT_KBD_PRIVATE   *SoftKbdPrivate=(SOFT_KBD_PRIVATE *)This;

    // Getting the Resolution
    SoftKbdPrivate->HorizontalResolution = 
               SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->VerticalResolution = 
               SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
    
    // Calculating the DisplayStartX and DisplayStartY
    SoftKbdPrivate->DisplayStartX = (SoftKbdPrivate->HorizontalResolution -
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)) / 2;
    SoftKbdPrivate->DisplayStartY = (SoftKbdPrivate->VerticalResolution - 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT)) / 2;
    
    //Draw Setup Icon
#if SOFTKBD_ICON_SUPPORT
    DrawSoftKbdSetupIcon(This);
    //
    //Draw BBS popup Menu Icon
#if SETUP_BBS_POPUP_ENABLE
    DrawSoftKbdBBSPopupIcon(This);
#endif
#endif

    return EFI_SUCCESS;
}    

/**@internal
    Displays the Setup Icon.

         
    @param This SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND    Failed to locate Hii or Gop protocol instance.
    @retval EFI_SUCCESS      Setup icon is displayed successfully
    @endinternal
**/ 
#if SOFTKBD_ICON_SUPPORT
EFI_STATUS 
DrawSoftKbdSetupIcon (
    IN SOFT_KBD_PROTOCOL    *This )
{

    SOFT_KBD_PRIVATE                *SoftKbdPrivate=(SOFT_KBD_PRIVATE *)This;
    EFI_STATUS                      Status;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   BgColor    = U;     
#if SOFTKBD_DESIGN_SELECTION == 0  
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   ForegroundColor    = M;
#else
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   ForegroundColor    = L;
#endif
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   BorderColor = M;  
    EFI_FONT_DISPLAY_INFO           FontDisplayInfo;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   *SetupIconBuffer = NULL;
    EFI_IMAGE_OUTPUT                *Blt = NULL;
    UINTN                           BltX = 0;
    UINTN                           BltY = 0;    
    EFI_HII_ROW_INFO                *RowInfo = NULL;
    UINT16                          HeightCount;
    UINT16                          WidthCount;
    CHAR16                          String[6];
    UINTN                           Index; 
    UINT16                          i; 
    
    UnicodeSPrint(String, sizeof(String), L"Setup");
    
    // Calling GetPostStatus() to check current TSE_POST_STATUS
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    
    if (gTsePostStatus == TSE_POST_STATUS_IN_QUITE_BOOT_SCREEN )  {        
    // Setup Icon X and Y location
#if SETUP_BBS_POPUP_ENABLE
        SoftKbdPrivate->SetupIconXStart =\
                         (SoftKbdPrivate->HorizontalResolution - 
                                        ((SETUP_ICON_WIDTH + SETUP_ICON_WIDTH/2)+ BBS_ICON_WIDTH));
#else        
        SoftKbdPrivate->SetupIconXStart =\
            (SoftKbdPrivate->HorizontalResolution - 
                                             (SETUP_ICON_WIDTH + SETUP_ICON_WIDTH/2));
#endif
        SoftKbdPrivate->SetupIconYStart = SETUP_ICON_HEIGHT/2;
    } else {

#if SETUP_BBS_POPUP_ENABLE
    SoftKbdPrivate->SetupIconXStart = (UINT32)(SoftKbdPrivate->DisplayStartX + 
            (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH) -
            (BBS_ICON_WIDTH + SETUP_ICON_WIDTH + 10));
#else
    SoftKbdPrivate->SetupIconXStart =(UINT32)(SoftKbdPrivate->DisplayStartX + 
            (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH) - 
            (SETUP_ICON_WIDTH + 10));
#endif
    SoftKbdPrivate->SetupIconYStart = (UINT32)SoftKbdPrivate->DisplayStartY + 2;

    }


    // Locating HiiFont Protocol
    if (SoftKbdPrivate->HiiFont == NULL) {
            Status = pBS->LocateProtocol(&gEfiHiiFontProtocolGuid, NULL, \
                                         (VOID**)&SoftKbdPrivate->HiiFont);
            if (EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return EFI_NOT_FOUND;
            }
    }
   
    // The Call to String to Image is for Getting the BLT Dimension in EFI_HII_ROW_INFO
    Status = SoftKbdPrivate->HiiFont->StringToImage (SoftKbdPrivate->HiiFont, 
                                                     EFI_HII_OUT_FLAG_WRAP,
                                                     String, NULL, 
                                                     &Blt, BltX, BltY, 
                                                     &RowInfo, NULL, NULL); //obtain the dimension in row info

    if(EFI_ERROR(Status)) {
        Blt = (EFI_IMAGE_OUTPUT *)NULL;
        RowInfo = (EFI_HII_ROW_INFO *)NULL;
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    
    // Freeing the Buffer allocated - Blt->Image.Bitmap, Blt
    if (Blt->Image.Bitmap != NULL) {
        pBS->FreePool(Blt->Image.Bitmap);
        Blt->Image.Bitmap = NULL;
    }
    
    if(Blt != NULL) {
        pBS->FreePool(Blt);
        Blt = NULL;
    }

    // Allocating Memory for BLT to Assign the Dimension Obtained from EFI_HII_ROW_INFO
    Blt = AllocateZeroPool (sizeof (EFI_IMAGE_OUTPUT));
    if (NULL == Blt) {
        Status = EFI_OUT_OF_RESOURCES;
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
 
    // Allocating Memory for the Blt with the  Dimension Obtained from EFI_HII_ROW_INFO
    if(RowInfo != NULL) {
       Blt->Image.Bitmap = AllocateZeroPool (RowInfo->LineWidth  * RowInfo->LineHeight * sizeof  (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }
    if (NULL == Blt->Image.Bitmap) {
        Status = EFI_OUT_OF_RESOURCES;
        ASSERT_EFI_ERROR(Status);
        pBS->FreePool(Blt);
        Blt = NULL;
        return Status;
    }  
    // Assigning the Dimension 
    Blt->Width = (UINT16)RowInfo->LineWidth;
    Blt->Height = (UINT16)RowInfo->LineHeight;

    ZeroMem (&FontDisplayInfo, sizeof (EFI_FONT_DISPLAY_INFO));
    // Get the Font Display Info for use in StringToImage
    pBS->CopyMem (&FontDisplayInfo.ForegroundColor, &ForegroundColor, sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    pBS->CopyMem (&FontDisplayInfo.BackgroundColor, &BgColor, sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    
    
    // Getting the BLT Information
    Status = SoftKbdPrivate->HiiFont->StringToImage (SoftKbdPrivate->HiiFont, 
                                                     EFI_HII_OUT_FLAG_WRAP, 
                                                     String, &FontDisplayInfo, 
                                                     &Blt, BltX, BltY, 
                                                     NULL, NULL, NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    // Allocating Memory for SetupIconBuffer
    Status = pBS->AllocatePool (EfiBootServicesData,
                               (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL)*(SETUP_ICON_WIDTH*SETUP_ICON_HEIGHT)),
                               (VOID**)&SetupIconBuffer);
    if(EFI_ERROR(Status)) {
          ASSERT_EFI_ERROR(Status);
          return Status;
    }
    
    // Allocating Memory for PostBckSetupIcon, 
    // This buffer will be drawn on screen once ReadyToBoot Event is triggered 
    if(NULL == SoftKbdPrivate->PostBckSetupIcon) { 
        Status = pBS->AllocatePool (EfiBootServicesData,
                                    (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SETUP_ICON_WIDTH * SETUP_ICON_HEIGHT)),
                                    (VOID**)&(SoftKbdPrivate->PostBckSetupIcon));
        if(EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return Status;
        }
    }    
    
    // Creating border and background color for SetupIconBuffer
    for (Index=0; Index<(SETUP_ICON_WIDTH*SETUP_ICON_HEIGHT);Index++) {
        pBS->CopyMem (&SetupIconBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }

    WidthCount = SETUP_ICON_WIDTH;
    for (HeightCount = 2 ; HeightCount < SETUP_ICON_HEIGHT - 2 ; HeightCount++ ) {
        for ( Index = 2; Index < SETUP_ICON_WIDTH - 2  ; Index++) {
            SetupIconBuffer[HeightCount*WidthCount+Index].Red = BgColor.Red;
            SetupIconBuffer[HeightCount*WidthCount+Index].Green = BgColor.Green;
            SetupIconBuffer[HeightCount*WidthCount+Index].Blue = BgColor.Blue;
        }
    }

    // Filling the black spots in the string with background colour
    for (i=0; i< Blt->Height * Blt->Width; i++) {
        if (Blt->Image.Bitmap[i].Red == 0 && 
                Blt->Image.Bitmap[i].Green == 0 && 
                Blt->Image.Bitmap[i].Blue == 0 ) {
                Blt->Image.Bitmap[i].Red = BgColor.Red; 
                Blt->Image.Bitmap[i].Green = BgColor.Green;
                Blt->Image.Bitmap[i].Blue = BgColor.Blue;
        }
    }

    // Copying the String in the centre of the SetupIconBuffer  from pixel map obtained from StringToImage()
    i=0; 
    WidthCount = SETUP_ICON_WIDTH;
    HeightCount = ((SETUP_ICON_HEIGHT - Blt->Height) / 2);
    for (; HeightCount < (((SETUP_ICON_HEIGHT - Blt->Height) / 2) + Blt->Height); HeightCount++) {
        Index = ((SETUP_ICON_WIDTH - Blt->Width) / 2);
        for (; Index < (UINTN)(((SETUP_ICON_WIDTH - Blt->Width) / 2) + Blt->Width); Index++) {
            SetupIconBuffer[HeightCount*WidthCount+Index].Red = Blt->Image.Bitmap[i].Red;
            SetupIconBuffer[HeightCount*WidthCount+Index].Green = Blt->Image.Bitmap[i].Green;
            SetupIconBuffer[HeightCount*WidthCount+Index].Blue = Blt->Image.Bitmap[i].Blue;
            i++;
        }
    } 

    // Locating Graphics Output Protocol
    if (SoftKbdPrivate->gGop == NULL) {
        Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID**)&SoftKbdPrivate->gGop);  
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return EFI_NOT_FOUND;
        }
    }

    //Save the screen
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        SoftKbdPrivate->PostBckSetupIcon, 
                                        EfiBltVideoToBltBuffer,
                                        SoftKbdPrivate->SetupIconXStart,
                                        SoftKbdPrivate->SetupIconYStart,
                                        0, 0,
                                        SETUP_ICON_WIDTH, 
                                        SETUP_ICON_HEIGHT,
                                        0);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    //Draw the Setup Icon
    Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                    SetupIconBuffer,EfiBltBufferToVideo,0,0,
                                    SoftKbdPrivate->SetupIconXStart,
                                    SoftKbdPrivate->SetupIconYStart,SETUP_ICON_WIDTH,
                                    SETUP_ICON_HEIGHT,(UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    ZeroMem (&gSoftKeyData, sizeof (SOFT_KEY_DATA));
    gSoftKeyData.SetupKeyStartX = SoftKbdPrivate->SetupIconXStart;
    gSoftKeyData.SetupKeyEndX   = SoftKbdPrivate->SetupIconXStart + SETUP_ICON_WIDTH;
    gSoftKeyData.SetupKeyStartY = SoftKbdPrivate->SetupIconYStart;
    gSoftKeyData.SetupKeyEndY   = SoftKbdPrivate->SetupIconYStart + SETUP_ICON_HEIGHT;
            
    SoftKbdPrivate->PointerDevice->SetSoftKeyData(SoftKbdPrivate->PointerDevice,&gSoftKeyData);   

    // Create a ReadyToBoot event.
    if(SoftKbdPrivate->ReadyToBootEvent== NULL) {
        Status = CreateReadyToBootEvent(TPL_CALLBACK,
                                        ClearSetupBBSIcon,
                                        This,
                                        &SoftKbdPrivate->ReadyToBootEvent);
        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    
    // Freeing the Memory allocated for RowInfo, Blt->Image.Bitmap, Blt, SetupIconBuffer
    if(RowInfo != NULL) {
        pBS->FreePool(RowInfo);
        RowInfo = NULL;
     }
    if (Blt->Image.Bitmap != NULL) {
        pBS->FreePool(Blt->Image.Bitmap);
        Blt->Image.Bitmap = NULL;
    }
    if(Blt != NULL) {
        pBS->FreePool(Blt);
        Blt = NULL;
    }
    if(SetupIconBuffer != NULL) {
        pBS->FreePool(SetupIconBuffer);
        SetupIconBuffer = NULL;
    }
    return EFI_SUCCESS;
}   

#if SETUP_BBS_POPUP_ENABLE
/**@internal
    Displays BBS menu Icon.

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND    Failed to locate Hii or Gop protocol instance.
    @retval EFI_SUCCESS      BBS icon is displayed successfully
    @endinternal
**/ 

EFI_STATUS 
DrawSoftKbdBBSPopupIcon (
    IN SOFT_KBD_PROTOCOL    *This )
{
    SOFT_KBD_PRIVATE                 *SoftKbdPrivate=(SOFT_KBD_PRIVATE *)This;
    EFI_STATUS                       Status;    
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    BgColor    = U;
#if SOFTKBD_DESIGN_SELECTION == 0  
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   ForegroundColor = M;
#else
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL   ForegroundColor = L;
#endif
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    BorderColor = M;  
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    *BBSIconBuffer = NULL;
    EFI_FONT_DISPLAY_INFO            FontDisplayInfo;
    EFI_IMAGE_OUTPUT                 *Blt = NULL;
    UINTN                            BltX = 0;
    UINTN                            BltY = 0;
    EFI_HII_ROW_INFO                 *RowInfo = NULL;
    UINT16                           HeightCount;
    UINT16                           WidthCount;
    CHAR16                           String[4];
    UINTN                            Index; 
    UINT16                           i;   
    
    UnicodeSPrint(String, sizeof(String), L"BBS");

    // Calling GetPostStatus() to check current TSE_POST_STATUS
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    
    if (gTsePostStatus == TSE_POST_STATUS_IN_QUITE_BOOT_SCREEN )  {
        
        // BBS Icon X and Y location
        SoftKbdPrivate->BbsIconXStart =\
            (SoftKbdPrivate->HorizontalResolution - (BBS_ICON_WIDTH + BBS_ICON_WIDTH/2));
        SoftKbdPrivate->BbsIconYStart =  BBS_ICON_HEIGHT/2;
        
    } else {
        
        // BBS Icon X and Y location
        SoftKbdPrivate->BbsIconXStart = (UINT32)(SoftKbdPrivate->DisplayStartX + 
                                        (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH) - 
                                        (BBS_ICON_WIDTH + 10));
        SoftKbdPrivate->BbsIconYStart = (UINT32)SoftKbdPrivate->DisplayStartY + 2;              
    }
        
    
    // Locating HiiFont Protocol
    if (SoftKbdPrivate->HiiFont == NULL) {
        Status = pBS->LocateProtocol(&gEfiHiiFontProtocolGuid, NULL, \
                                    (VOID**)&SoftKbdPrivate->HiiFont);
        if (EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }
    
    // The Call to String to Image is for Getting the BLT Dimesion in EFI_HII_ROW_INFO
    Status = SoftKbdPrivate->HiiFont->StringToImage (SoftKbdPrivate->HiiFont, 
                                                     EFI_HII_OUT_FLAG_WRAP, String, NULL, 
                                                     &Blt, 
                                                     BltX, 
                                                     BltY, 
                                                     &RowInfo, 
                                                     NULL, 
                                                     NULL);
    if(EFI_ERROR(Status)) {
        Blt = (EFI_IMAGE_OUTPUT *)NULL;
        RowInfo = (EFI_HII_ROW_INFO *)NULL;
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    
    // Freeing the Buffer allocated - Blt->Image.Bitmap, Blt
    if (Blt->Image.Bitmap != NULL) {
        pBS->FreePool(Blt->Image.Bitmap);
        Blt->Image.Bitmap = NULL;
    }         

    if(Blt != NULL) {
        pBS->FreePool(Blt);
        Blt = NULL;
    }

    // Allocating Memory for BLT to Assign the Dimension Obtained from EFI_HII_ROW_INFO
    Blt = AllocateZeroPool (sizeof (EFI_IMAGE_OUTPUT));
    if (NULL == Blt) {
        Status = EFI_OUT_OF_RESOURCES;
        ASSERT_EFI_ERROR(Status);
        return Status;
    }  
    
    // Allocating Memory for the Blt with the  Dimension Obtained from EFI_HII_ROW_INFO
    if(RowInfo != NULL) {
       Blt->Image.Bitmap = AllocateZeroPool (RowInfo->LineWidth  * RowInfo->LineHeight * sizeof  (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }
    if (NULL == Blt->Image.Bitmap) {
        Status = EFI_OUT_OF_RESOURCES;
        ASSERT_EFI_ERROR(Status);
        pBS->FreePool(Blt);
        Blt = NULL;
        return Status;
    }  

    // Assigning the Dimension 
    Blt->Width = (UINT16)RowInfo->LineWidth;
    Blt->Height = (UINT16)RowInfo->LineHeight;

    ZeroMem (&FontDisplayInfo, sizeof (EFI_FONT_DISPLAY_INFO));
    // Get the Font Display Info for use in StringToImage
    pBS->CopyMem (&FontDisplayInfo.ForegroundColor, &ForegroundColor, sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    pBS->CopyMem (&FontDisplayInfo.BackgroundColor, &BgColor, sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    
    // Getting the BLT Information
    Status = SoftKbdPrivate->HiiFont->StringToImage (SoftKbdPrivate->HiiFont, 
                                                     EFI_HII_OUT_FLAG_WRAP, 
                                                     String, 
                                                     &FontDisplayInfo,
                                                     &Blt, BltX, BltY, 
                                                     NULL, NULL, NULL );
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    // Allocating Memory for BBSIconBuffer      
    Status = pBS->AllocatePool (EfiBootServicesData,
                                   (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL)*(BBS_ICON_WIDTH*BBS_ICON_HEIGHT)),
                                   (VOID**)&BBSIconBuffer);
    if(EFI_ERROR(Status))  {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
                  

    // Allocating Memory for PostBckBBSIcon, 
    // This buffer will be drawn on screen once ReadyToBoot Event is triggered 
    if(NULL == SoftKbdPrivate->PostBckBBSIcon) { 
        Status = pBS->AllocatePool (EfiBootServicesData,
                                    (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (BBS_ICON_WIDTH * BBS_ICON_HEIGHT)),
                                    (VOID**)&(SoftKbdPrivate->PostBckBBSIcon));
        if(EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return Status;
        }
    }

    // Creating border and background color for SetupIconBuffer
    for (Index=0; Index<(BBS_ICON_WIDTH*BBS_ICON_HEIGHT);Index++) {
        pBS->CopyMem (&BBSIconBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }

    WidthCount = BBS_ICON_WIDTH;
    for (HeightCount = 2 ; HeightCount < BBS_ICON_HEIGHT - 2 ; HeightCount++ ) {
        for ( Index = 2; Index < BBS_ICON_WIDTH - 2  ; Index++) {
            BBSIconBuffer[HeightCount*WidthCount+Index].Red = BgColor.Red;
            BBSIconBuffer[HeightCount*WidthCount+Index].Green = BgColor.Green;
            BBSIconBuffer[HeightCount*WidthCount+Index].Blue = BgColor.Blue;
        }
    }
    
    // Filling the black spots in the string with background colour    
    for (i=0; i< Blt->Height * Blt->Width; i++) {
        if (Blt->Image.Bitmap[i].Red == 0 && 
                    Blt->Image.Bitmap[i].Green == 0 && 
                    Blt->Image.Bitmap[i].Blue == 0 ) {
                    Blt->Image.Bitmap[i].Red = BgColor.Red; 
                    Blt->Image.Bitmap[i].Green = BgColor.Green;
                    Blt->Image.Bitmap[i].Blue = BgColor.Blue;
        }
    }
    // Copying the String in the centre of the SetupIconBuffer  from pixel map obtained from StringToImage()    
    i=0; 
    WidthCount = BBS_ICON_WIDTH;
    HeightCount = ((BBS_ICON_HEIGHT - Blt->Height) / 2);
    for (; HeightCount < (((BBS_ICON_HEIGHT - Blt->Height) / 2) + Blt->Height); HeightCount++) {
        Index = ((BBS_ICON_WIDTH - Blt->Width) / 2);
        for (; Index < (UINTN)(((BBS_ICON_WIDTH - Blt->Width) / 2) + Blt->Width); Index++) {
            BBSIconBuffer[HeightCount*WidthCount+Index].Red = Blt->Image.Bitmap[i].Red;
            BBSIconBuffer[HeightCount*WidthCount+Index].Green = Blt->Image.Bitmap[i].Green;
            BBSIconBuffer[HeightCount*WidthCount+Index].Blue = Blt->Image.Bitmap[i].Blue;
            i++;
        }
    } 

    // Locating Graphics Output Protocol
    if (SoftKbdPrivate->gGop == NULL) {
        Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID**)&SoftKbdPrivate->gGop);  
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return EFI_NOT_FOUND;
        }
    }

    //Save the screen
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        SoftKbdPrivate->PostBckBBSIcon, 
                                        EfiBltVideoToBltBuffer,
                                        SoftKbdPrivate->BbsIconXStart,
                                        SoftKbdPrivate->BbsIconYStart,
                                        0, 0,
                                        BBS_ICON_WIDTH, 
                                        BBS_ICON_HEIGHT,
                                        0);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    //Draw the BBS Icon
    Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     BBSIconBuffer,
                                     EfiBltBufferToVideo,0,0,
                                     SoftKbdPrivate->BbsIconXStart,
                                     SoftKbdPrivate->BbsIconYStart,
                                     BBS_ICON_WIDTH,
                                     BBS_ICON_HEIGHT,(UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    gSoftKeyData.BbsKeyStartX = SoftKbdPrivate->BbsIconXStart;
    gSoftKeyData.BbsKeyEndX   = SoftKbdPrivate->BbsIconXStart + BBS_ICON_WIDTH;
    gSoftKeyData.BbsKeyStartY = SoftKbdPrivate->BbsIconYStart;
    gSoftKeyData.BbsKeyEndY   = SoftKbdPrivate->BbsIconYStart + BBS_ICON_HEIGHT;
           
    SoftKbdPrivate->PointerDevice->SetSoftKeyData(SoftKbdPrivate->PointerDevice,&gSoftKeyData);   
    // Freeing the Memory allocated for RowInfo, Blt->Image.Bitmap, Blt, SetupIconBuffer
    if(RowInfo != NULL) {
        pBS->FreePool(RowInfo);
        RowInfo = NULL;
     }
    if (Blt->Image.Bitmap != NULL) {
        pBS->FreePool(Blt->Image.Bitmap);
        Blt->Image.Bitmap = NULL;
    }
    if(Blt != NULL) {
        pBS->FreePool(Blt);
        Blt = NULL;
    }
    
    if(BBSIconBuffer != NULL) {
        Status = pBS->FreePool(BBSIconBuffer);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return Status;
        }
    }
    return EFI_SUCCESS;

}
#endif
#endif
#if  SOFTKBD_DESIGN_SELECTION == 2
/**@internal
    Function to update the key buffer based on input height.

         
    @param InputImageData       Pointer to hold Input key buffer data.
    @param NewHeight            New height value  
    @param OutputImagebuffer    Pointer to hold output buffer data, which is updated based on new key height.
        
    
    @retval VOID

    @endinternal
**/ 

VOID   
UpdateKeyHeight (
    IN  BLT_PIXEL_DATA                     *InputImageData,     
    IN  UINTN                               NewHeight,    
    OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL      *OutputImagebuffer                        
){
    UINTN      Index;
    UINTN      Height;
    UINTN      PixelPosition;
    
    if (InputImageData->ImageHeight == NewHeight) {
        pBS->CopyMem(OutputImagebuffer, InputImageData->BltBuffer,InputImageData->BltSize);
        return ;
    }
    
    // Fill the middle portion of new key buffer
    PixelPosition = ((InputImageData->ImageHeight / 2) * InputImageData->ImageWidth);
    for (Height = (InputImageData->ImageHeight / 3); Height < (NewHeight - (InputImageData->ImageHeight / 3)) ;Height ++ ) {
        pBS->CopyMem (&OutputImagebuffer[(Height * InputImageData->ImageWidth)], &InputImageData->BltBuffer[PixelPosition],\
                      (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (InputImageData->ImageWidth )));
    }
    
    // Fill the upper (1/3rd) portion of new key buffer
    Height = 0;
    Index = 0;  
    for (; Height < (InputImageData->ImageHeight / 3) ;Height++,Index++ ) {
        PixelPosition = (Index * InputImageData->ImageWidth);
        pBS->CopyMem (&OutputImagebuffer[(Height * InputImageData->ImageWidth)], &InputImageData->BltBuffer[PixelPosition], \
                     (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (InputImageData->ImageWidth )));
    }

    // Fill the lower (1/3rd) portion of new key buffer
    Height = (NewHeight - (InputImageData->ImageHeight / 3));
    Index = (2 * (InputImageData->ImageHeight / 3));  
    for (; Height < NewHeight ;Height++,Index++ ) {
        PixelPosition = (Index * InputImageData->ImageWidth);
        pBS->CopyMem (&OutputImagebuffer[(Height * InputImageData->ImageWidth)], 
                      &InputImageData->BltBuffer[PixelPosition], 
                      (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (InputImageData->ImageWidth )));
    }
    return;
}
/**@internal
    Function to update the key buffer based on input width.

         
    @param InputImageData       Pointer to hold Input key buffer data.
    @param NewWidth             New Width value    
    @param OutputImagebuffer    Pointer to hold output buffer data, which is updated based on new key width.      
    
    @retval VOID

    @endinternal
**/ 
VOID
UpdateKeyWidth (
    IN  BLT_PIXEL_DATA                     *InputImageData,
    IN  UINTN                              NewWidth,
    OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL      *OutputImagebuffer
)
{
    UINTN    Index;
    UINTN    PixelPosition;
    UINTN    height;

    if (InputImageData->ImageWidth == NewWidth) {
        pBS->CopyMem(OutputImagebuffer,InputImageData->BltBuffer,InputImageData->BltSize);
        return ;
    }
    
    // Fill the middle portion of new key buffer
    PixelPosition = InputImageData->ImageWidth / 2;
    for (height = 0; height < InputImageData->ImageHeight;height++ ) {
        for (Index = (InputImageData->ImageWidth /3); Index < NewWidth - (InputImageData->ImageWidth /3);Index++ ) {
            pBS->CopyMem (&OutputImagebuffer[(height * NewWidth)+ Index], 
                          &InputImageData->BltBuffer[(height * InputImageData->ImageWidth)+ PixelPosition], 
                          sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }
    }
    
    // Fill the upper (1/3rd) portion of new key buffer
    for (height = 0; height < InputImageData->ImageHeight ;height++ ) {
        pBS->CopyMem (&OutputImagebuffer[(height * NewWidth)], 
                      &InputImageData->BltBuffer[(height * InputImageData->ImageWidth)], 
                      (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (InputImageData->ImageWidth /3)));
    }

    // Fill the lower (1/3rd) portion of new key buffer
    Index = NewWidth - (InputImageData->ImageWidth /3);
    PixelPosition = InputImageData->ImageWidth - (InputImageData->ImageWidth /3);
    for (height = 0; height < InputImageData->ImageHeight ;height++ ) {
        pBS->CopyMem (&OutputImagebuffer[(height * NewWidth)+ Index], 
                      &InputImageData->BltBuffer[(height * InputImageData->ImageWidth)+ PixelPosition], 
                      (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (InputImageData->ImageWidth /3)));
    }
    return;
}

/**@internal
    Function to update the single key dynamically based on screen resolution.

         
    @param SoftKbdPrivate    Pointer to SOFT_KBD_PRIVATE data.
    @param InputKeyData      Pointer to actual single key data obtained from Firmware volume.
          
    
    @retval VOID

    @endinternal
**/ 
VOID
UpdateKeySizeBasedOnResolution(
  IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
  IN BLT_PIXEL_DATA       *InputKeyData
) 
{
    EFI_STATUS Status;
    UINT16                         Reminder;
    BLT_PIXEL_DATA TempKeyBuffer = {NULL,0,0,0};
    UINT8 i;
    RESOLUTION_FONT_MAP ResolutionMapArray[] = {
            {1600,800,20},{2600,900,22},{3600,1100,28},{5000,1500,36}
    };
    SoftKbdPrivate->CharWidth = SoftKbdPrivate->InputPngPixelData.ImageWidth;
    SoftKbdPrivate->CharHeight = SoftKbdPrivate->InputPngPixelData.ImageHeight; 
    SoftKbdPrivate->SingleCharFontSize = 0;
    SoftKbdPrivate->MultiCharFontSize = 0;
    
    //Input PNG image pixel for  Single Key is based on 800x600(Width x Height) Resolution,
    //If there is a change in screen resolution then update the Key width and height based on new resolution
    if (SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution  > MIN_HORZ_RES) {
        SoftKbdPrivate->CharWidth = (SoftKbdPrivate->InputPngPixelData.ImageWidth * \
                                     SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution ) / MIN_HORZ_RES; 
        Reminder = SoftKbdPrivate->CharWidth % 10;
        SoftKbdPrivate->CharWidth -= Reminder;
    }
    if (SoftKbdPrivate->gGop->Mode->Info->VerticalResolution  > MIN_VERT_RES) {
        SoftKbdPrivate->CharHeight = (SoftKbdPrivate->InputPngPixelData.ImageHeight * \
                                      SoftKbdPrivate->gGop->Mode->Info->VerticalResolution ) / MIN_VERT_RES; 
        Reminder = SoftKbdPrivate->CharHeight % 5;
        SoftKbdPrivate->CharHeight -= Reminder;
    }
 
    InputKeyData->ImageHeight = SoftKbdPrivate->CharHeight;
    InputKeyData->ImageWidth = SoftKbdPrivate->CharWidth;
    InputKeyData->BltSize = InputKeyData->ImageHeight * InputKeyData->ImageWidth * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) ;
    if (InputKeyData->BltBuffer) {
        pBS->FreePool(InputKeyData->BltBuffer);
        InputKeyData->BltBuffer = NULL;
    }
    Status = pBS->AllocatePool(EfiBootServicesData, 
                               InputKeyData->BltSize, 
                               (VOID**)&InputKeyData->BltBuffer); 
    
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return;
    }
    
    // If there is change in Key Width and Height of Single Key,then frame new key based on the updated on the updated key width and height
    // also update the font size based on resolution
    if ((SoftKbdPrivate->CharHeight != SoftKbdPrivate->InputPngPixelData.ImageHeight) ||
            (SoftKbdPrivate->CharWidth != SoftKbdPrivate->InputPngPixelData.ImageWidth)  ){     
        
        for (i = 0; i < sizeof(ResolutionMapArray)/ sizeof(RESOLUTION_FONT_MAP); i++) {
           if ((SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution >= ResolutionMapArray[i].MinHorizontalRes) &&\
               (SoftKbdPrivate->gGop->Mode->Info->VerticalResolution >= ResolutionMapArray[i].MinVerticalRes)) {                              
               SoftKbdPrivate->SingleCharFontSize = ResolutionMapArray[i].FontSize;
               SoftKbdPrivate->MultiCharFontSize = ResolutionMapArray[i].FontSize;            
           }
        }
    
        TempKeyBuffer.BltSize = sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->InputPngPixelData.ImageWidth * SoftKbdPrivate->CharHeight);
        TempKeyBuffer.ImageHeight = SoftKbdPrivate->CharHeight;
        TempKeyBuffer.ImageWidth = SoftKbdPrivate->InputPngPixelData.ImageWidth;
        if(TempKeyBuffer.BltBuffer == NULL) {
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                       TempKeyBuffer.BltSize, \
                                      (VOID**)&TempKeyBuffer.BltBuffer);
            ASSERT_EFI_ERROR(Status);
        }
        //Modify the height of single key image based on calculated Height.
        UpdateKeyHeight(&SoftKbdPrivate->InputPngPixelData, SoftKbdPrivate->CharHeight, TempKeyBuffer.BltBuffer);
        //Modify the Width of single key image based on calculated Width.
        UpdateKeyWidth(&TempKeyBuffer, SoftKbdPrivate->CharWidth, InputKeyData->BltBuffer);
    } else {
        // If there is no Change in key width and height then copy the Actual Image data.       
        pBS->CopyMem(InputKeyData->BltBuffer,SoftKbdPrivate->InputPngPixelData.BltBuffer,InputKeyData->BltSize);
    }
    SoftKbdPrivate->SoftKeyWidth = SoftKbdPrivate->CharWidth;
    SoftKbdPrivate->SoftKeyHeight = SoftKbdPrivate->CharHeight;
    
    if (TempKeyBuffer.BltBuffer) {
        pBS->FreePool(TempKeyBuffer.BltBuffer);
        TempKeyBuffer.BltBuffer = NULL;
    }  
    
    // Clear StringInfo if the font size varies. New Font size will be updated in SoftKbdActivate.
    if (SoftKbdPrivate->StringInfo) {
        if(SoftKbdPrivate->StringInfo->FontInfo.FontSize != SoftKbdPrivate->SingleCharFontSize) {
            pBS->FreePool(SoftKbdPrivate->StringInfo);
            SoftKbdPrivate->StringInfo = NULL;
        }   
    }    
    if (SoftKbdPrivate->MultiCharStringInfo) {
        if(SoftKbdPrivate->MultiCharStringInfo->FontInfo.FontSize != SoftKbdPrivate->MultiCharFontSize) {
            pBS->FreePool(SoftKbdPrivate->MultiCharStringInfo);
            SoftKbdPrivate->MultiCharStringInfo = NULL;
        }  
    }
    return;
}
#endif
/**
    Displays the SoftKbd and activates SoftKbd related timer events.

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND         Failed to locate Mouseor Hii protocol instance.
    @retval EFI_INVALID_PARAMETER Softkbd co-ordinates exceeds the display screen  
    @retval EFI_SUCCESS           Softbkd is displayed and the the timer input to consume 
                                  input also activated successfully

    @note  
   Here is the control flow of this function
      1. Save the Uga Screen
      2. Draw the Soft Keyboard 
      3. Create Timer event to check for any touch event within the 
         Soft keyboard area.

**/

EFI_STATUS 
EFIAPI
SoftKbdActivate (
    IN SOFT_KBD_PROTOCOL    *This )
{
    SOFT_KBD_PRIVATE               *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    SOFTKEYBOARD                   *SoftKbd = &gSoftKbd;
    EFI_STATUS                     Status = EFI_SUCCESS;

    UINTN                          KBXPosition;
    UINTN                          KBYPosition;
    BOOLEAN                        KeyDrawn = FALSE;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL  *KeyPixelMap = NULL;
    EFI_HANDLE                    *HandleBuffer = NULL;
    UINTN                         KeyIndex;
    UINTN                         MaxHandles;
    UINTN                         i;
#if SOFTKBD_DESIGN_SELECTION == 0
    UINTN                          ColumnValue = 0;
    UINTN                          RowValue;
#elif SOFTKBD_DESIGN_SELECTION == 2
    UINT8                          RowNum = 1;
#endif

    if (SoftKbdPrivate->SoftKbdScreenActivate) {
        return EFI_SUCCESS;
    }

    if ( SoftKbdPrivate->SimpleTxtOut == NULL) {
        return EFI_NOT_FOUND;
   }
    
    // Locating Graphics Output Protocol and Checking whether SimpleTextOutProtocol is Installed in that Handle
    if ((SoftKbdPrivate->gGop == NULL) || (!SoftKbdPrivate->GOPUpdated)) {

        Status = pBS->LocateHandleBuffer(ByProtocol,
                                        &gEfiGraphicsOutputProtocolGuid, 
                                        NULL, 
                                        &MaxHandles, 
                                        &HandleBuffer);
        if (EFI_ERROR(Status)) {
            return Status;
        }
        
        for(i = 0; i < MaxHandles; i++){  
            // Verify Simple Textout Protocol on the Handle
            Status = pBS->HandleProtocol(HandleBuffer[i], &gEfiSimpleTextOutProtocolGuid, (VOID**)&SoftKbdPrivate->SimpleTxtOut);
            if (!EFI_ERROR(Status)) {
            // Locate the GOP protocol for the further use in the SoftKbd.
                Status = pBS->HandleProtocol(HandleBuffer[i], &gEfiGraphicsOutputProtocolGuid, (VOID*)&SoftKbdPrivate->gGop);
                break;
            }
        }   
        pBS->FreePool(HandleBuffer);
    }
    if (EFI_ERROR(Status)) {
        return Status;
    }
        
    // Checking the TSE_POST_STATUS and Updating SoftKbd Buffers accordingly 
    UpdateSoftKbdData(SoftKbdPrivate);
#if SOFTKBD_DESIGN_SELECTION != 0
    // Free the Caps, shift and other key buffers
    FreeKeyBuffer(SoftKbdPrivate);
#endif
    SoftKbdPrivate->HorizontalResolution =
                SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->VerticalResolution   = 
                SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
    
    DEBUG((DEBUG_INFO ,"HorizontalResolution  0x%X.\n", SoftKbdPrivate->HorizontalResolution));
    DEBUG((DEBUG_INFO ,"VerticalResolution 0x%X.\n", SoftKbdPrivate->VerticalResolution));

    // Locate the Mouse Protocol
    if (SoftKbdPrivate->PointerDevice == NULL) {
        Status = pBS->LocateProtocol(&gEfiMouseDriverProtocolGuid, NULL, \
                                     (VOID**)&SoftKbdPrivate->PointerDevice);
        if (EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }

#if DYNAMIC_ALPHABET_KEY

    // Locating Hii Font Protocol
    if (SoftKbdPrivate->HiiFont == NULL) {
        Status = pBS->LocateProtocol(&gEfiHiiFontProtocolGuid, NULL, \
                                     (VOID**)&SoftKbdPrivate->HiiFont);
        if (EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }
#endif

    // Locating SOFTKBD_KEYPRESS_SOUND_PROTOCOL
    if (SoftKbdPrivate->KeyPressSound == NULL) {
        Status = pBS->LocateProtocol(&gSoftKbdKeyPressSoundProtocolGuid, NULL, \
                                     (VOID**)&SoftKbdPrivate->KeyPressSound);
    }

    Status = SoftKbdPrivate->SimpleTxtOut->QueryMode( SoftKbdPrivate->SimpleTxtOut, 
                                                      SoftKbdPrivate->SimpleTxtOut->Mode->Mode, 
                                                      &SoftKbdPrivate->MaxColumns, 
                                                      &SoftKbdPrivate->MaxRows );
    
    DEBUG((DEBUG_INFO ,"MaxColumns  0x%X.\n", SoftKbdPrivate->MaxColumns));
    DEBUG((DEBUG_INFO ,"MaxRows  0x%X.\n", SoftKbdPrivate->MaxRows));
    if (!SoftKbdPrivate->GOPUpdated) {
        // Find where the display starts
        SoftKbdPrivate->DisplayStartX = (SoftKbdPrivate->HorizontalResolution - 
                                        (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)) / 2;
        
        SoftKbdPrivate->DisplayStartY = (SoftKbdPrivate->VerticalResolution - 
                                        (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT)) / 2;
        // Find where the display Ends
        SoftKbdPrivate->DisplayEndX = (SoftKbdPrivate->DisplayStartX + 
                                      (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH));
        
        SoftKbdPrivate->DisplayEndY = (SoftKbdPrivate->DisplayStartY + 
                                      (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT));
    } else {
        //Update to full screen resolution for AMIGSE setup.
        SoftKbdPrivate->DisplayStartX = 0;
        SoftKbdPrivate->DisplayStartY = 0;
        SoftKbdPrivate->DisplayEndX = SoftKbdPrivate->HorizontalResolution;
        SoftKbdPrivate->DisplayEndY = SoftKbdPrivate->VerticalResolution;
    }

    SoftKbdPrivate->DefaultResStartX = ((SoftKbdPrivate->DisplayStartX + SoftKbdPrivate->DisplayEndX)/2) -
                                       ((SoftKbdPrivate->SoftKbdResWidth)/2);

    SoftKbdPrivate->DefaultResStartY = SoftKbdPrivate->DisplayEndY - 
                                       ((SoftKbdPrivate->SoftKbdResHeight) + (2 * GLYPH_HEIGHT));
    
    // Validating current position whether it will fit for current Layout or not. 
    //If it does not fit, then draw Soft Keyboard in Default Position.
    if (!SoftKbdPrivate->PositionChanged ||
       (SoftKbdPrivate->SoftKbdResStartX == INVALID_COORDINATE || 
            SoftKbdPrivate->SoftKbdResStartX > 
                (SoftKbdPrivate->DisplayEndX -SoftKbdPrivate->SoftKbdResWidth)) ||
        SoftKbdPrivate->SoftKbdResStartY == INVALID_COORDINATE || 
            SoftKbdPrivate->SoftKbdResStartY >
                (SoftKbdPrivate->DisplayEndY -SoftKbdPrivate->SoftKbdResHeight)) {
    //SoftKeyboard Starting Resolution for X and Y
        SoftKbdPrivate->SoftKbdResStartX = SoftKbdPrivate->DefaultResStartX;
        SoftKbdPrivate->SoftKbdResStartY = SoftKbdPrivate->DefaultResStartY;
        SoftKbdPrivate->PositionChanged = FALSE;
    }
    
    if ( SoftKbdPrivate->SoftKbdResStartX % GLYPH_WIDTH) {
        SoftKbdPrivate->SoftKbdResStartX = SoftKbdPrivate->SoftKbdResStartX - (SoftKbdPrivate->SoftKbdResStartX % GLYPH_WIDTH);
    }

    //SoftKeyboard End Resolution for X and Y
    SoftKbdPrivate->SoftKbdResEndX = SoftKbdPrivate->SoftKbdResStartX + \
                                     SoftKbdPrivate->SoftKbdResWidth;
    SoftKbdPrivate->SoftKbdResEndY = SoftKbdPrivate->SoftKbdResStartY + \
                                     SoftKbdPrivate->SoftKbdResHeight;

    // Set CapsLockKeyPresent to TRUE if current keyboard Layout
    // contains CAPSLOCK key
    SoftKbdPrivate->CapsLockKeyPresent = FALSE;
    SoftKbdPrivate->ShiftKeyPresent = FALSE;
    SoftKbdPrivate->AltKeyPresent = FALSE;
    
    if ((SoftKbdPrivate->SoftKbdResStartX > SoftKbdPrivate->DisplayEndX) ||
        (SoftKbdPrivate->SoftKbdResStartY > SoftKbdPrivate->DisplayEndY)) {
        return EFI_INVALID_PARAMETER;
    }
    
    //Save the UGA screen before displaying the Softkbd if GOP not overridden
    if ( !SoftKbdPrivate->GOPUpdated) {
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->OldBltBuffer);
    }

    KBXPosition = SoftKbdPrivate->SoftKbdResStartX;
    KBYPosition = SoftKbdPrivate->SoftKbdResStartY;
#if DYNAMIC_ALPHABET_KEY
    gAlphabetKeyIndex = 0;
    gSymbolKeyIndex = 0;
    
    if ( NULL == SoftKbdPrivate->StringInfo || 
         NULL == SoftKbdPrivate->MultiCharStringInfo ) {    
        //Initializes the StringInfo variable
        SetStringInfo(SoftKbdPrivate);
    }   
#else   
    SoftKbdPrivate->EntKeyIndex = 1;
#endif

#if SOFTKBD_DESIGN_SELECTION == 1
    // Draw the full keyboard Layout image
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->SoftKbdImageBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       SoftKbdPrivate->SoftKbdResStartX,
                                       SoftKbdPrivate->SoftKbdResStartY, 
                                       SoftKbdPrivate->SoftKbdResWidth,
                                       SoftKbdPrivate->SoftKbdResHeight, 
                                       (UINTN)NULL);
    pBS->CopyMem( 
            SoftKbdPrivate->SoftKbdBuffer,
            SoftKbdPrivate->SoftKbdImageBuffer,
            SoftKbdPrivate->SoftKbdBufferSize);
#endif
#if SOFTKBD_DESIGN_SELECTION !=0    
    KeyIndex = 0;
    // Loop till the end of key  in the layout 
    while (!((SoftKbdData[KeyIndex].AsciiCode == 0xFF) && (SoftKbdData[KeyIndex].EfiKey == 0xFF))){
#endif
#if SOFTKBD_DESIGN_SELECTION == 1
        // Get the startX and StartY position of the corresponding key
        KBXPosition = SoftKbdPrivate->SoftKbdResStartX + SoftKbdData[KeyIndex].KeyPos.KeyStartX;
        KBYPosition = SoftKbdPrivate->SoftKbdResStartY + SoftKbdData[KeyIndex].KeyPos.KeyStartY;
#elif  SOFTKBD_DESIGN_SELECTION == 2           
        if (SoftKbdData[KeyIndex ].KeyPos.RowNumber > RowNum){
            RowNum = SoftKbdData[KeyIndex ].KeyPos.RowNumber;
            KBXPosition = SoftKbdPrivate->SoftKbdResStartX;
            KBYPosition += SoftKbdPrivate->SoftKeyHeight;
        }
#elif SOFTKBD_DESIGN_SELECTION == 0
    for (ColumnValue = 0; ColumnValue < SoftKbdPrivate->NumRows; ColumnValue++) {
        for (RowValue = 0; RowValue < SoftKbdPrivate->KeysInRow; RowValue++) {
            
            KeyIndex = (UINT8)((ColumnValue*SoftKbdPrivate->KeysInRow)+RowValue);
#endif           
#if DYNAMIC_ALPHABET_KEY            
            KeyDrawn = DrawAlphabetKeyDynamically(SoftKbdPrivate,
                                              (UINT8)KeyIndex,
                                              KBXPosition   ,
                                              KBYPosition);
#endif
            // If KeyDrawn = true, then alphabet keys and special keys are drawn and 
            // if KeyDrawn = false, then the multi char keys are drawn
            if (KeyDrawn == FALSE) {
                KeyPixelMap = SoftKbdData[KeyIndex].KeyDisplay;
            } else {
#if DYNAMIC_ALPHABET_KEY

                if (IsLetter(SoftKbdData[KeyIndex].ScanCode)) {

                    // Displaying alphabet keys depending upon the Caps Key Status.
                    if (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {
                        KeyPixelMap = SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex-1].UCKeyPixelMap;
                    } else {
                        KeyPixelMap = SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex-1].LCKeyPixelMap;
                    }
                } else {
                    //Display the special keys and numbers
                    if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
                        // Display the special keys for SOFT_KEY_LAYOUT_PRINTABLE_KEYS layout.
                        KeyPixelMap = SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex-1].LCKeyPixelMap;
                    } else {
                        //Based on AlpBuffer, display the special keys or shifted special keys for SOFT_KEY_LAYOUT_NUMERIC_SPECIAL layout.
                        KeyPixelMap = SoftKbdPrivate->AlpBuffer;
                    }
                }
#endif
            }
            DisplaysKey(SoftKbdPrivate, \
                        KeyPixelMap, \
                        KBXPosition, KBYPosition,
                        KeyIndex,
                        FALSE);
            // Process ESC key and Other Keys are not in Code_table
            switch (SoftKbdData[KeyIndex].ScanCode) {
                case 0x3A:
                    SoftKbdPrivate->CapsLockKeyPresent = TRUE;
                    SoftKbdPrivate->CapsLockKeyStartX = KBXPosition;
                    SoftKbdPrivate->CapsLockKeyStartY = KBYPosition;
                    SoftKbdPrivate->CAPSIndex = KeyIndex;
#if !DYNAMIC_ALPHABET_KEY                  
                    //
                    // Check whether CAPSLOCK key is ON and display CAPS ON key color in SoftKbd.
                    //
                    if (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {

                        DisplaysKey(SoftKbdPrivate, \
                                    KBPointerPressCAP, \
                                    KBXPosition, KBYPosition,
                                    SoftKbdPrivate->CAPSIndex,
                                    TRUE);   
                    }
#endif                  
                    break;

                case 0x2A:
                    SoftKbdPrivate->ShiftKeyPresent = TRUE;
                    SoftKbdPrivate->ShiftKeyStartX = KBXPosition;
                    SoftKbdPrivate->ShiftKeyStartY = KBYPosition;
                    SoftKbdPrivate->ShiftIndex = KeyIndex;
                    break;

                case 0x38:
                    SoftKbdPrivate->AltKeyPresent = TRUE;
                    SoftKbdPrivate->AltKeyStartX = KBXPosition;
                    SoftKbdPrivate->AltKeyStartY = KBYPosition;
                    SoftKbdPrivate->AltIndex = KeyIndex;
                    break;

                case 0x1D:
                    SoftKbdPrivate->CtrlKeyStartX = KBXPosition;
                    SoftKbdPrivate->CtrlKeyStartY = KBYPosition;
                    SoftKbdPrivate->CtrlIndex = KeyIndex;
                    break;
#if BITLOCKER_SOFTKBD_SUPPORT    
                case 0X5B:
                    SoftKbdPrivate->WindowsLogoKeyStartX = KBXPosition;
                    SoftKbdPrivate->WindowsLogoKeyStartY = KBYPosition;
                    SoftKbdPrivate->WindowsIndex = KeyIndex;
                    break;
#endif
                default:
                    break;
            }
            
#if SOFTKBD_DESIGN_SELECTION == 0
        KBXPosition += SoftKbdPrivate->SoftKeyWidth;
        }
        KBXPosition = SoftKbdPrivate->SoftKbdResStartX;
        KBYPosition += SoftKbdPrivate->SoftKeyHeight;
#elif SOFTKBD_DESIGN_SELECTION == 1
     KeyIndex++;
#elif SOFTKBD_DESIGN_SELECTION == 2
            KBXPosition += gKeyWidth;
            KeyIndex++;
#endif
    }    
#if DYNAMIC_ALPHABET_KEY    
    if (SoftKbdPrivate->AlpBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->AlpBuffer);
        SoftKbdPrivate->AlpBuffer = NULL;
    }
#endif  
#if SOFTKBD_DESIGN_SELECTION != 0
    if (SoftKbdPrivate->KeyBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->KeyBuffer);
        SoftKbdPrivate->KeyBuffer = NULL;
    }
#endif
    //Save the SoftKeyboard Layout Screen if GOP not overridden
    if (!SoftKbdPrivate->GOPUpdated) {
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
    }

    if (SoftKbdPrivate->EvProcessKeyTouch == NULL) {

        //Register Timer Event to Get the input from Mouse driver and process it.
        Status = pBS->CreateEvent ( EFI_EVENT_TIMER | EFI_EVENT_NOTIFY_SIGNAL,
                                    TPL_NOTIFY, 
                                    ProcessKeyTouchCallback, 
                                    SoftKbdPrivate, 
                                    &SoftKbdPrivate->EvProcessKeyTouch);

        if (EFI_ERROR(Status)) {
            return Status;
        }
    }

    Status = pBS->SetTimer ( SoftKbdPrivate->EvProcessKeyTouch, TimerPeriodic, MILLISECOND*20 );
    if (EFI_ERROR(Status)) {
        pBS->CloseEvent(SoftKbdPrivate->EvProcessKeyTouch);
    }
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    
    if (gTsePostStatus != TSE_POST_STATUS_IN_TSE ) { 
        //Initializing the Mouse to whole screen
        SoftKbdPrivate->PointerDevice->SetMouseCoordinates(SoftKbdPrivate->PointerDevice,
                        (INT32)0,
                        (INT32)0,
                        (INT32)SoftKbdPrivate->HorizontalResolution,
                        (INT32)SoftKbdPrivate->VerticalResolution
                        );

    } else {
        //Initializing the Mouse within the current text mode chosen for display
        SoftKbdPrivate->PointerDevice->SetMouseCoordinates(SoftKbdPrivate->PointerDevice,
                        (INT32)SoftKbdPrivate->DisplayStartX,
                        (INT32)SoftKbdPrivate->DisplayStartY,
                        (INT32)SoftKbdPrivate->DisplayEndX,
                        (INT32)SoftKbdPrivate->DisplayEndY
                        );
    }
    // Hide Mouse Pointer when SoftKbd is active based on MOUSE_POINTER_BEHAVIOUR value
    #if MOUSE_POINTER_BEHAVIOR == 3
        SoftKbdPrivate->PointerDevice->UpdateMousePointerProperty(
                                        SoftKbdPrivate->PointerDevice,
                                        MOUSE_POINTER_PROPERTY_HIDE);
    #endif

    SoftKbdPrivate->SoftKbdScreenActivate = TRUE;
    SoftKbdPrivate->SoftKbdActive = TRUE;

    if(gSoftKbdRestoreProtocol == NULL) {
        if(EFI_ERROR(pBS->LocateProtocol(
                    &gSoftKbdRestoreGuid,
                    NULL,
                    (VOID**)&gSoftKbdRestoreProtocol))) {
            return Status;
        }
        
    }
    
    if (gTsePostStatus != TSE_POST_STATUS_IN_TSE ) {
        gSoftKbdRestoreProtocol->SoftKbdRestoreActivate(gSoftKbdRestoreProtocol);
    }
    return Status;

}

/**
    Clears the SoftKbd from screen and deactivates SoftKbd related 
    timer events.

         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND     Softkbd is not active
    @retval EFI_SUCCESS       Cancelled the timer event to capture the Mouse input and
                              Restored tha background screen after deactivating Softkbd
    @note  
    Here is the control flow of this function:
      1. Restore the Uga Screen
      2. Stop the timer event

**/
 
EFI_STATUS 
EFIAPI
SoftKbdDeactivate (
    IN SOFT_KBD_PROTOCOL    *This )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;     

    // if Softkeyboard not active return without doing anything.
    if (!SoftKbdPrivate->SoftKbdScreenActivate) {
        return EFI_NOT_FOUND;
    }
    if ( SoftKbdPrivate->gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    //Stop the Periodic Event to capture the Mouse input
    Status = pBS->SetTimer (SoftKbdPrivate->EvProcessKeyTouch, TimerCancel, 0);

    SoftKbdPrivate->InRefresh = TRUE;
    if (SoftKbdPrivate->KeyPressed) {
        HandleKeyPressRelease(SoftKbdPrivate,
                              SoftKbdPrivate->PressStartX,
                              SoftKbdPrivate->PressStartY,
                              SoftKbdPrivate->SoftKeyWidth,
                              SoftKbdPrivate->SoftKeyHeight,
                              FALSE);
    }

    EndCtrlAltShift();

    // Remove the SoftKeyboard from Screen and Restore the Old data
    if (!SoftKbdPrivate->GOPUpdated){
        RestoreUgaScreen(SoftKbdPrivate);
    } else {

        // Pass Buffer value as NULL to hide the SoftKbd when GOP is overridden
        SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop, 
                                NULL, \
                                EfiBltBufferToVideo, 0, 0, \
                                SoftKbdPrivate->SoftKbdResStartX, \
                                 SoftKbdPrivate->SoftKbdResStartY, \
                                SoftKbdPrivate->SoftKbdResWidth, \
                                SoftKbdPrivate->SoftKbdResHeight, \
                                0); 
    }

    // Display Mouse Pointer when SoftKbd is deactivated based on 
    // MOUSE_POINTER_BEHAVIOUR value
    #if MOUSE_POINTER_BEHAVIOR == 3
        SoftKbdPrivate->PointerDevice->UpdateMousePointerProperty(
                                   SoftKbdPrivate->PointerDevice,
                                   MOUSE_POINTER_PROPERTY_NORMAL);
    #endif

    SoftKbdPrivate->SoftKbdScreenActivate = FALSE;
    SoftKbdPrivate->SoftKbdActive = FALSE;
    SoftKbdPrivate->InRefresh = FALSE;
    if(gSoftKbdRestoreProtocol == NULL){
        if(EFI_ERROR(pBS->LocateProtocol(
                    &gSoftKbdRestoreGuid,
                    NULL,
                    (VOID**)&gSoftKbdRestoreProtocol))) {
            return Status;
        }
        
    }

    gSoftKbdRestoreProtocol->SoftKbdRestoreDeactivate(gSoftKbdRestoreProtocol);
    return Status;
}

/**@internal
    Displays SoftKbd Activate Icon.

         
    @param Event 
    @param Context 

          
    @retval VOID
    @endinternal
**/
#if SOFTKBD_ICON_SUPPORT 
VOID 
EFIAPI
SoftKbdActButton (
    IN EFI_EVENT    Event,
    IN VOID         *Context )
{
    
    EFI_STATUS      Status;
    SOFT_KBD_PRIVATE  *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)Context; 

     //Return if the Values were not initialised in SoftKbdActDeactButton()
    if(!(gSoftKeyData.ActivateKeyEndX && gSoftKeyData.ActivateKeyEndY) ){
        return;
    }

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    // Stop updating the Mouse Pointer in the Screen 
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

    //Draw the Activation Icon
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     ActivateButton,EfiBltBufferToVideo,
                                     0,0,
                                     SoftKbdPrivate->ActIconRowStart,
                                     SoftKbdPrivate->ActIconColumnStart,
                                     ACTDEACT_ICON_WIDTH,
                                     ACTDEACT_ICON_HEIGHT, (UINTN)NULL);
    ASSERT_EFI_ERROR(Status);

    SoftKbdPrivate->SoftKbdActivateStatus = FALSE;

    // Refresh the the Mouse Pointer in the Screen
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);    

    return;
}

/**@internal
    Function gets called when setup icon pressed in POST

         
    @param Event 
    @param Context 

          
    @retval VOID
    @endinternal
**/
VOID
EFIAPI
PostIconPressed (
     IN EFI_EVENT    Event,
     IN VOID         *Context )
{
#if SETUP_BBS_POPUP_ENABLE
    UINTN   XCoordinate = 0,YCoordinate = 0,ZCoordinate = 0;
    SOFT_KBD_PRIVATE  *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)Context;
         
    // Getting Mouse Pointer Position
    SoftKbdPrivate->PointerDevice->GetCoordinates(SoftKbdPrivate->PointerDevice,
                                                        (INT32*)&XCoordinate,
                                                        (INT32*)&YCoordinate,
                                                        (INT32*)&ZCoordinate); 
        
    // Check for the BBS popup menu Icon click
        if (XCoordinate >= SoftKbdPrivate->BbsIconXStart && 
            XCoordinate <= (SoftKbdPrivate->BbsIconXStart + BBS_ICON_WIDTH)) {
            if (YCoordinate >= SoftKbdPrivate->BbsIconYStart && 
                YCoordinate <= (SoftKbdPrivate->BbsIconYStart + BBS_ICON_HEIGHT)) {
                for (extkey = ScanCode_Table; extkey->makecode != 0xFF; extkey++) {
                    if (extkey->efi_scancode == POPUP_MENU_ENTRY_SCAN) {
                        DEBUG((DEBUG_INFO ,"Scan code from SoftKeyboard  0x%X.\n", extkey->makecode));
                        SoftKbdProcessScanCode(&gSoftKbd, extkey->makecode);
                        return;
                    }
                }  

                DEBUG((DEBUG_INFO ,"Scan code from SoftKeyboard  0x%X.\n", POPUP_MENU_ENTRY_SCAN));
                
                //Send the BBS popup Menu scan code to SimpleTextin
                SoftKbdProcessScanCode(&gSoftKbd, POPUP_MENU_ENTRY_SCAN);
                return;
                        
            }
        }
#endif

    for (extkey = ScanCode_Table; extkey->makecode != 0xFF; extkey++) {
        if (extkey->efi_scancode == SETUP_ENTRY_SCAN) {
            DEBUG((DEBUG_INFO ,"Scan code from SoftKeyboard  0x%X.\n", extkey->makecode));
            SoftKbdProcessScanCode(&gSoftKbd, extkey->makecode);
            pBS->CloseEvent(Event);
            return;
        }
    }
 
    DEBUG((DEBUG_INFO ,"Scan code from SoftKeyboard(SETUP_ENTRY_SCAN) 0x%X.\n", SETUP_ENTRY_SCAN));

    //Send the Setup Scan code to SimpleTextin
    SoftKbdProcessScanCode(&gSoftKbd, SETUP_ENTRY_SCAN);
    pBS->CloseEvent(Event);
    return;
  
}

/**@internal
    Displays SoftKbd DeActivate Icon
    
    @param Event 
    @param Context 
       
    @retval VOID
    @endinternal
**/
 
VOID 
EFIAPI
SoftKbdDeActButton (
    IN EFI_EVENT    Event,
    IN VOID         *Context )
{
    
    EFI_STATUS      Status;
    SOFT_KBD_PRIVATE  *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)Context; 
    
    //Return if the Values were not initialised in SoftKbdActDeactButton()
    if(!(gSoftKeyData.DeActivateKeyEndX && gSoftKeyData.DeActivateKeyEndY) ){
            return;
    }
    
    if ( SoftKbdPrivate->gGop == NULL) {
        return;
    }
    
    // Stop updating the Mouse Pointer in the Screen 
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

    //Draw the Deactivation Icon
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     DeActivateButton,EfiBltBufferToVideo,
                                     0,0,
                                     SoftKbdPrivate->ActIconRowStart,
                                     SoftKbdPrivate->ActIconColumnStart,
                                     ACTDEACT_ICON_WIDTH,
                                     ACTDEACT_ICON_HEIGHT, (UINTN)NULL);
    ASSERT_EFI_ERROR(Status);

    SoftKbdPrivate->SoftKbdActivateStatus = TRUE;

    // Refresh the the Mouse Pointer in the Screen
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    
    return;
}
#endif
/**@internal
    Cancels timer events for Ctrl / Alt / Shift keys while
    deactivating the SoftKbd.
         
    @param VOID
          
    @retval VOID
    @endinternal
**/
 
VOID 
EndCtrlAltShift (VOID)
{

    SOFTKEYBOARD* SoftKbd = &gSoftKbd;  

    // Stop the Ctrl / Alt / Shift key Timer Events
    if (SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & (RIGHT_SHIFT_PRESSED | LEFT_SHIFT_PRESSED)) {
        DeActivateShiftKey(SoftKbd);
    }

    if (SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_CONTROL_PRESSED ) {
        DeActivateCtrlKey(SoftKbd);
    }

    if (SoftKbd->SoftKbdKeyData.KeyState.KeyShiftState & RIGHT_ALT_PRESSED ) {
        DeActivateAltKey(SoftKbd);
    }

    return;
}

#if ESC_ICON_SUPPORT
/**@internal
    Process Esc Icon press.
         
    @param Event 
    @param Context 
          
    @retval VOID
    @endinternal
**/
 
VOID 
EFIAPI
SoftKbdEscButton(
    IN EFI_EVENT    Event,
    IN VOID         *Context )
{
    
    SOFT_KBD_PRIVATE  *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)Context; 

    // Stop updating the Mouse Pointer in the Screen 
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
    
    // Process ESC key, send ESC key scan code
    SoftKbdProcessScanCode(&gSoftKbd, 0x01);

    // Refresh the the Mouse Pointer in the Screen
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);

    return;
}
#endif

/**
    Displays SoftKbd Activate and Deactivate icon.
         
    @param This - SOFT_KBD_PROTOCOL instance
          
    @retval EFI_NOT_FOUND   - Failed to locate Simplepointer,absolute pointer or Gop
                              protocol instance
    @retval EFI_SUCCESS     - Softkbd activate and deactivate icon is displayed.
**/

EFI_STATUS 
EFIAPI
SoftKbdActDeactButton(
    IN SOFT_KBD_PROTOCOL    *This )
{

    SOFT_KBD_PRIVATE                *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This; 
    EFI_STATUS                      Status;
    UINTN                           XCoordinate = 0;
    UINTN                           YCoordinate = 0;
    UINTN                           ZCoordinate = 0;

    if (SoftKbdPrivate->SimpleTxtOut == NULL) {
        return EFI_NOT_FOUND;
    }


    if ( SoftKbdPrivate->gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    // Find the mouse driver to get the simplePointer and absolutePointer devices information
    if (SoftKbdPrivate->PointerDevice == NULL) {
        Status = pBS->LocateProtocol(&gEfiMouseDriverProtocolGuid, NULL, (VOID**)&SoftKbdPrivate->PointerDevice);
        if (EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }

    SoftKbdPrivate->HorizontalResolution = SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->VerticalResolution = SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;

    // Stop Mouse Cursor before refreshing ESC and ACT/DEACT icons
    SoftKbdPrivate->PointerDevice->GetCoordinates(SoftKbdPrivate->PointerDevice,
                                                  (INT32*)&XCoordinate,
                                                  (INT32*)&YCoordinate,
                                                  (INT32*)&ZCoordinate);
        if (( XCoordinate >= 
#if ESC_ICON_SUPPORT
              (SoftKbdPrivate->EscIconRowStart - 11)
#else
              (SoftKbdPrivate->ActIconRowStart - 11)
#endif
        ) && (YCoordinate <= 
#if ESC_ICON_SUPPORT
              (SoftKbdPrivate->EscIconColumnStart + ESC_ICON_HEIGHT)
#else
              (SoftKbdPrivate->ActIconColumnStart + ACTDEACT_ICON_HEIGHT)
#endif 
        )) {
            // Stop the Mouse device
            SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
        }

    // Query the Mode again inside the Setup
    Status = SoftKbdPrivate->SimpleTxtOut->QueryMode(SoftKbdPrivate->SimpleTxtOut, 
                                                    SoftKbdPrivate->SimpleTxtOut->Mode->Mode, 
                                                    &SoftKbdPrivate->MaxColumns, 
                                                    &SoftKbdPrivate->MaxRows );
    ASSERT_EFI_ERROR(Status);
    
    // Find where the display starts
    SoftKbdPrivate->DisplayStartX = (SoftKbdPrivate->HorizontalResolution - 
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)) / 2;
    SoftKbdPrivate->DisplayStartY = (SoftKbdPrivate->VerticalResolution - 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT)) / 2;

    // Setup Icon X and Y location
    if (SoftKbdPrivate->GOPUpdated) {

        // When in AMIGSE setup
        SoftKbdPrivate->ActIconColumnStart =(ACTDEACT_ICON_HEIGHT*2) - 3;
        SoftKbdPrivate->ActIconRowStart = (UINT32)(SoftKbdPrivate->HorizontalResolution - 
                                                  (ACTDEACT_ICON_HEIGHT + (ACTDEACT_ICON_HEIGHT/2)+ 2));
    } else {

        // When in AMITSE setup
        SoftKbdPrivate->ActIconColumnStart = (UINT32)SoftKbdPrivate->DisplayStartY + 2  ;
        SoftKbdPrivate->ActIconRowStart = (UINT32)(SoftKbdPrivate->DisplayStartX +
                                          (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)- (ACTDEACT_ICON_WIDTH+6));        
    }

    if(SoftKbdPrivate->SoftKbdActivateStatus) {

        //Draw the Activation Icon
        Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     DeActivateButton,EfiBltBufferToVideo,0,0,
                                      SoftKbdPrivate->ActIconRowStart,
                                      SoftKbdPrivate->ActIconColumnStart,ACTDEACT_ICON_WIDTH,
                                      ACTDEACT_ICON_HEIGHT,(UINTN)NULL);
    } else {

        //Draw the Activation Icon
        Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     ActivateButton,EfiBltBufferToVideo,0,0,
                                      SoftKbdPrivate->ActIconRowStart,
                                      SoftKbdPrivate->ActIconColumnStart,ACTDEACT_ICON_WIDTH,
                                      ACTDEACT_ICON_HEIGHT,(UINTN)NULL);
        ASSERT_EFI_ERROR(Status);
    }
    ZeroMem (&gSoftKeyData, sizeof (SOFT_KEY_DATA));
    // Inform Mouse driver about activate and deactivate Button
    gSoftKeyData.ActivateKeyStartX =SoftKbdPrivate->ActIconRowStart;
    gSoftKeyData.ActivateKeyStartY =SoftKbdPrivate->ActIconColumnStart;
    gSoftKeyData.ActivateKeyEndX =SoftKbdPrivate->ActIconRowStart+ACTDEACT_ICON_WIDTH;
    gSoftKeyData.ActivateKeyEndY =SoftKbdPrivate->ActIconColumnStart+ACTDEACT_ICON_HEIGHT;

    gSoftKeyData.DeActivateKeyStartX = SoftKbdPrivate->ActIconRowStart;
    gSoftKeyData.DeActivateKeyStartY = SoftKbdPrivate->ActIconColumnStart;
    gSoftKeyData.DeActivateKeyEndX = SoftKbdPrivate->ActIconRowStart+ACTDEACT_ICON_WIDTH;
    gSoftKeyData.DeActivateKeyEndY = SoftKbdPrivate->ActIconColumnStart+ACTDEACT_ICON_HEIGHT;

#if ESC_ICON_SUPPORT
    if (SoftKbdPrivate->GOPUpdated) {

        // Setting ESC icon position when in AMIGSE setup
        SoftKbdPrivate->EscIconColumnStart = (UINT32)(ESC_ICON_HEIGHT*2) - 3;
        SoftKbdPrivate->EscIconRowStart = (UINT32)(SoftKbdPrivate->HorizontalResolution - 
                                                  (ESC_ICON_HEIGHT + (ESC_ICON_HEIGHT/2)+ 6 + ESC_ICON_WIDTH));
    } else {

        // Setting ESC icon position when in AMITSE setup
        SoftKbdPrivate->EscIconColumnStart = (UINT32)SoftKbdPrivate->DisplayStartY + 2  ;
        SoftKbdPrivate->EscIconRowStart = (UINT32)(SoftKbdPrivate->DisplayStartX + 
                                          (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH) -
                                          (ACTDEACT_ICON_WIDTH + ESC_ICON_WIDTH + 10));
    }        

    // Draw the Esc Icon
    Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                     EscButton,EfiBltBufferToVideo,0,0,
                                     SoftKbdPrivate->EscIconRowStart,
                                     SoftKbdPrivate->EscIconColumnStart,ESC_ICON_WIDTH,
                                     ESC_ICON_HEIGHT,(UINTN)NULL);
    ASSERT_EFI_ERROR(Status);

    gSoftKeyData.EscKeyStartX = SoftKbdPrivate->EscIconRowStart;
    gSoftKeyData.EscKeyStartY = SoftKbdPrivate->EscIconColumnStart;
    gSoftKeyData.EscKeyEndX = SoftKbdPrivate->EscIconRowStart + ESC_ICON_WIDTH;
    gSoftKeyData.EscKeyEndY = SoftKbdPrivate->EscIconColumnStart + ESC_ICON_HEIGHT;
#endif

    SoftKbdPrivate->PointerDevice->SetSoftKeyData(SoftKbdPrivate->PointerDevice,&gSoftKeyData);

    return EFI_SUCCESS;

}

/**
    Compares the Old and Current Screen Buffer and returns the result.
       
    @param This - Pointer to SOFT_KBD_PROTOCOL structure

    @retval 0    - Old and current screen buffer contents are same
    @retval 1    - Old and current screen buffer contents are different
                    
    @note  
     Here is the control flow of this function
       1. Save Current Screen Value.
       2. Compares it with Old Screen Value.

**/

BOOLEAN 
EFIAPI
ScreenChange (
    IN SOFT_KBD_PROTOCOL    *This )
{

    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    BOOLEAN     Changed = FALSE;

    SoftKbdPrivate->InScreenChange = TRUE;     // Flag to avoid ProcessKeyTouchEvent triggering during ScreenChange
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
    
    // Save current screen
    SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->CurrentBltBuffer);

    if (SoftKbdPrivate->OldBltBuffer != NULL) {
        Changed = ScreenCompare(SoftKbdPrivate, (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) \
                                            * SoftKbdPrivate->SoftKbdResWidth \
                                            * SoftKbdPrivate->SoftKbdResHeight));
    }

    return Changed;
}

/**
    Sets the Keyboard Layout value.
        
    @param This Pointer to SOFT_KBD_PROTOCOL structure
    @param SoftKeyLayout Layout value.

    @retval EFI_NOT_FOUND     Failed to locate Gop protocol instance
    @retval EFI_SUCCESS       Updated the softkbd buffers for selected keyboard layout 
**/

EFI_STATUS 
EFIAPI
SetKbdLayout (
    IN SOFT_KBD_PROTOCOL    *This,
    IN SOFT_KEY_LAYOUT     SoftKeyLayout )
{

    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    EFI_STATUS          Status;
    UINTN               BufferSize = (UINTN)NULL;
    BOOLEAN             LayoutDeactivate = FALSE;
    
    // Locating Graphics Output Protocol
    if (SoftKbdPrivate->gGop == NULL) {
        
        Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID**)&SoftKbdPrivate->gGop);  
         if(EFI_ERROR(Status)) {
            return EFI_NOT_FOUND;
        }
    }
    if ( SoftKeyLayout == SoftKbdPrivate->SoftKeyLayout ) {
        return EFI_SUCCESS;
    } 

    // If SoftKbd is active restore the screen back
    if (SoftKbdPrivate->SoftKbdScreenActivate) {
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
        ScreenChange((SOFT_KBD_PROTOCOL*)This);
        Status = SoftKbdDeactivate(This);
        LayoutDeactivate = TRUE;
    } 

#if SOFTKBD_DESIGN_SELECTION == 0 || SOFTKBD_DESIGN_SELECTION == 2
    
    switch (SoftKeyLayout)
    {
    case SOFT_KEY_LAYOUT_FUNCTION_KEYS:                
                SoftKbdPrivate->KeysInRow = 4;
                SoftKbdPrivate->NumRows = 4;
                break; 
#if WINDOWS8_KEYBOARD_LAYOUT
        case SOFT_KEY_LAYOUT_NUMERIC_SPECIAL:
                SoftKbdPrivate->KeysInRow = 12;
                SoftKbdPrivate->NumRows = 4;
                break;
#endif
        case 3: // SOFT_KEY_LAYOUT_PRINTABLE_KEYS
                SoftKbdPrivate->KeysInRow = 13;
                SoftKbdPrivate->NumRows = 4;
                break;
        case 2: // SOFT_KEY_LAYOUT_ALPHA_NUMERIC
                SoftKbdPrivate->KeysInRow = 10;
                SoftKbdPrivate->NumRows = 4;
                break;
        case 1: // SOFT_KEY_LAYOUT_NUMERIC
                SoftKbdPrivate->KeysInRow = 4;
                SoftKbdPrivate->NumRows = 5;
                break;
        case 0: // SOFT_KEY_LAYOUT_FULL_US_KEYBOARD
        default: 
                SoftKbdPrivate->KeysInRow = NUM_OF_ENTRIES_IN_ROW;
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                if(CloseKeySupported(SoftKbdPrivate)) {
                    SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS+1;
                }else {
                    SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS;
                }
#else
                SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS;
#endif
                break;

    }

    // Checking Softkbd buffers according to change in screen resolution 
    UpdateSoftKbdData(SoftKbdPrivate);
    
    //Softkeyboard Length and Width resolution
    SoftKbdPrivate->SoftKbdResWidth = SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->KeysInRow;
    SoftKbdPrivate->SoftKbdResHeight = SoftKbdPrivate->SoftKeyHeight * SoftKbdPrivate->NumRows;

#elif SOFTKBD_DESIGN_SELECTION == 1
    // Update SoftKbdImageBuffer,Width and height based on the input layout image. 
    Status = GetBitMapImageFromFV(SoftKbdPrivate, SoftKeyLayout); 
#endif

    BufferSize = (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * SoftKbdPrivate->SoftKbdResWidth \
                                        * SoftKbdPrivate->SoftKbdResHeight);
#if SOFTKBD_DESIGN_SELECTION == 0
    // Reinitialize the Screen buffers if the layout size increases
    if ( (SoftKbdPrivate->KeysInRow * SoftKbdPrivate->NumRows) > 
         (NUM_OF_ENTRIES_IN_ROW * KEYBOARD_NUM_OF_ROWS) ) {
#endif
        if (SoftKbdPrivate->OldBltBuffer != NULL) {
            pBS->FreePool(SoftKbdPrivate->OldBltBuffer);
            SoftKbdPrivate->OldBltBuffer = NULL;
        }
        if (SoftKbdPrivate->CurrentBltBuffer != NULL) {
            pBS->FreePool(SoftKbdPrivate->CurrentBltBuffer);
            SoftKbdPrivate->CurrentBltBuffer = NULL;
        }
        if (SoftKbdPrivate->SoftKbdBuffer != NULL) {
            pBS->FreePool(SoftKbdPrivate->SoftKbdBuffer);
            SoftKbdPrivate->SoftKbdBuffer = NULL;
        }
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   BufferSize, \
                                   (VOID**)&SoftKbdPrivate->OldBltBuffer);
        ASSERT_EFI_ERROR(Status);
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   BufferSize, \
                                   (VOID**)&SoftKbdPrivate->CurrentBltBuffer);
        ASSERT_EFI_ERROR(Status);
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   BufferSize, \
                                   (VOID**)&SoftKbdPrivate->SoftKbdBuffer);
        ASSERT_EFI_ERROR(Status);
#if SOFTKBD_DESIGN_SELECTION == 0
    }
#endif
    if (SoftKbdData != NULL) {
        pBS->FreePool(SoftKbdData);
        SoftKbdData = NULL;
    }
    switch (SoftKeyLayout)
    {
#if WINDOWS8_KEYBOARD_LAYOUT
        case SOFT_KEY_LAYOUT_FUNCTION_KEYS:                
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gFuncKeySoftKbdData), (VOID**)&SoftKbdData);
                ASSERT_EFI_ERROR(Status);            
                pBS->CopyMem(SoftKbdData, gFuncKeySoftKbdData, \
                                      sizeof(gFuncKeySoftKbdData) );
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_FUNCTION_KEYS;
                break; 
        case SOFT_KEY_LAYOUT_NUMERIC_SPECIAL:
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gSpecialNumericData), (VOID**)&SoftKbdData);
                ASSERT_EFI_ERROR(Status);            
                pBS->CopyMem(SoftKbdData, gSpecialNumericData, \
                                          sizeof(gSpecialNumericData) );
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_NUMERIC_SPECIAL;
                break;
#endif    
        case 3: // SOFT_KEY_LAYOUT_PRINTABLE_KEYS
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gPrintKeysSoftKbdData), (VOID**)&SoftKbdData);
                ASSERT_EFI_ERROR(Status);            
                pBS->CopyMem(SoftKbdData, gPrintKeysSoftKbdData, \
                                          sizeof(gPrintKeysSoftKbdData) );
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_PRINTABLE_KEYS;
                break; 
#if SOFTKBD_DESIGN_SELECTION == 0
        case 2: // SOFT_KEY_LAYOUT_ALPHA_NUMERIC
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gAlphaNumericSoftKbdData), (VOID**)&SoftKbdData);
                ASSERT_EFI_ERROR(Status);            
                pBS->CopyMem(SoftKbdData, gAlphaNumericSoftKbdData, \
                                          sizeof(gAlphaNumericSoftKbdData) );
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_ALPHA_NUMERIC;
                break; 
#endif
        case 1: // SOFT_KEY_LAYOUT_NUMERIC
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gNumericSoftKbdData), (VOID**)&SoftKbdData);
                ASSERT_EFI_ERROR(Status);            
                pBS->CopyMem(SoftKbdData, gNumericSoftKbdData, \
                                          sizeof(gNumericSoftKbdData) );
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_NUMERIC;
                break;          
        case 0: // SOFT_KEY_LAYOUT_FULL_US_KEYBOARD
        default:
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(gSoftKbdData), (VOID**)&SoftKbdData);
            ASSERT_EFI_ERROR(Status);  
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                if(CloseKeySupported(SoftKbdPrivate)) {
                    pBS->CopyMem(SoftKbdData, gSoftKbdData, 
                                  sizeof(gSoftKbdData) );
                } else {
                    pBS->CopyMem(SoftKbdData, &gSoftKbdData[SoftKbdPrivate->KeysInRow], 
                                  sizeof(gSoftKbdData)-(sizeof(SOFT_KBD_DATA) * SoftKbdPrivate->KeysInRow));
                }
#else
                pBS->CopyMem(SoftKbdData, gSoftKbdData, 
                                          sizeof(gSoftKbdData) );
#endif
                SoftKbdPrivate->SoftKeyLayout = SOFT_KEY_LAYOUT_FULL_US_KEYBOARD;
                break;
    
    }
     
    SoftKbdPrivate->HorizontalResolution =
                SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->VerticalResolution   = 
                SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
    
    Status = SoftKbdPrivate->SimpleTxtOut->QueryMode( SoftKbdPrivate->SimpleTxtOut, 
                                                      SoftKbdPrivate->SimpleTxtOut->Mode->Mode, 
                                                      &SoftKbdPrivate->MaxColumns, 
                                                      &SoftKbdPrivate->MaxRows );
    // Find where the display starts
    if (!SoftKbdPrivate->GOPUpdated) {
        SoftKbdPrivate->DisplayStartX = (SoftKbdPrivate->HorizontalResolution -
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)) / 2;
        SoftKbdPrivate->DisplayStartY = (SoftKbdPrivate->VerticalResolution - 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT)) / 2;

        SoftKbdPrivate->DisplayEndX = SoftKbdPrivate->DisplayStartX + 
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH);
        SoftKbdPrivate->DisplayEndY =  SoftKbdPrivate->DisplayStartY + 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT);

    } else {
        //Update to full screen resolution for AMIGSE setup.
        SoftKbdPrivate->DisplayStartX = 0;
        SoftKbdPrivate->DisplayStartY = 0;
        SoftKbdPrivate->DisplayEndX = SoftKbdPrivate->HorizontalResolution;
        SoftKbdPrivate->DisplayEndY = SoftKbdPrivate->VerticalResolution;
    }

    SoftKbdPrivate->SoftKbdResStartX = ((SoftKbdPrivate->DisplayStartX + SoftKbdPrivate->DisplayEndX)/2) -
                                       ((SoftKbdPrivate->SoftKbdResWidth)/2);

    SoftKbdPrivate->SoftKbdResStartY = SoftKbdPrivate->DisplayEndY - 
                                       ((SoftKbdPrivate->SoftKbdResHeight) + (2 * GLYPH_HEIGHT));

    SoftKbdPrivate->DefaultResStartX = SoftKbdPrivate->SoftKbdResStartX;
    SoftKbdPrivate->DefaultResStartY = SoftKbdPrivate->SoftKbdResStartY;
    
    if (LayoutDeactivate) {
        Status = SoftKbdActivate(This);
        ASSERT_EFI_ERROR(Status);
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }    
    return EFI_SUCCESS;
}


/**
    Get the dimension of the current Keyboard Layout.
            
    @param This     Pointer to SOFT_KBD_PROTOCOL structure
    @param Width    Width of the keyboard in pixels
    @param Height   Height of the keyboard in pixels

    @retval EFI_SUCCESS      Current layout dimensions are updated successfully
**/

EFI_STATUS 
EFIAPI
GetDimension (
    IN  SOFT_KBD_PROTOCOL    *This,
    OUT UINT32             *Width,
    OUT UINT32             *Height )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;

    *Width = (UINT32)(SoftKbdPrivate->SoftKbdResWidth);
    *Height = (UINT32)(SoftKbdPrivate->SoftKbdResHeight);

    return EFI_SUCCESS;
}

/**
    Sets the Starting Position for the keyboard layout display            
        
    @param                  This Pointer to SOFT_KBD_PROTOCOL structure
    @param DefaultPosition  TRUE - sets default SoftKbd position values.
                            FALSE - Sets current input position values
    @param Top              Keyboard Y-axis start position in pixels
    @param Left             Keyboard X-axis start position in pixels 
           
    @retval EFI_INVALID_PARAMETER Input StartX and startY  exceeds the display area
    @retval EFI_SUCCESS            Starting positions for keyboard display were updated successfully.

**/

EFI_STATUS 
EFIAPI
SetPosition (
    IN SOFT_KBD_PROTOCOL    *This,
    IN BOOLEAN              DefaultPosition,
    IN UINT32                 Top,
    IN UINT32                 Left )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    BOOLEAN PositionDeactivate = FALSE;
    EFI_STATUS  Status;

    // Validate the input values
    if ((Left == INVALID_COORDINATE || Left > (SoftKbdPrivate->DisplayEndX - 
                             SoftKbdPrivate->SoftKbdResWidth)) ||
         Top == INVALID_COORDINATE || Top > (SoftKbdPrivate->DisplayEndY - 
                           SoftKbdPrivate->SoftKbdResHeight)) {
        return EFI_INVALID_PARAMETER;
    }

    if (SoftKbdPrivate->SoftKbdResStartX == (UINTN)Left && 
        SoftKbdPrivate->SoftKbdResStartY == (UINTN)Top) {
        return EFI_SUCCESS;
    }

    // If SoftKbd is active restore the screen back
    if (SoftKbdPrivate->SoftKbdScreenActivate) {
        // Stop updating the Mouse Pointer in the Screen 
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
        ScreenChange((SOFT_KBD_PROTOCOL*)This);
        Status = SoftKbdDeactivate(This);
        ASSERT_EFI_ERROR(Status);
        PositionDeactivate = TRUE;
    }
    if (DefaultPosition) {
        SoftKbdPrivate->SoftKbdResStartX = SoftKbdPrivate->DefaultResStartX;
        SoftKbdPrivate->SoftKbdResStartY = SoftKbdPrivate->DefaultResStartY;
        SoftKbdPrivate->PositionChanged = FALSE;
    } else {
        SoftKbdPrivate->SoftKbdResStartX = (UINTN)Left;
        SoftKbdPrivate->SoftKbdResStartY = (UINTN)Top;
        SoftKbdPrivate->PositionChanged = TRUE;
    }

    if (PositionDeactivate) {
        Status = SoftKbdActivate(This);
        ASSERT_EFI_ERROR(Status);
        // Refresh the the Mouse Pointer in the Screen
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }

    return EFI_SUCCESS;
}

/**
    Returns the Keyboard Layout display Starting Position
                  
    @param This Pointer to SOFT_KBD_PROTOCOL structure
    @param DefaultPosition 
        TRUE - returns default SoftKbd position values.
        FALSE - returns current position values
    @param Top Keyboard Y-axis start position in pixels
    @param Left Keyboard X-axis start position in pixels

    @retval EFI_SUCCESS Starting position of keyboard layouts were updated successfully

**/

EFI_STATUS 
EFIAPI
GetPosition (
    IN SOFT_KBD_PROTOCOL    *This,
    IN BOOLEAN              DefaultPosition,
    OUT UINT32            *Top,
    OUT UINT32            *Left )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    
    if (DefaultPosition) {
        *Top = (UINT32)SoftKbdPrivate->DefaultResStartY;
        *Left = (UINT32)SoftKbdPrivate->DefaultResStartX;
    } else {
        *Top = (UINT32)SoftKbdPrivate->SoftKbdResStartY;
        *Left = (UINT32)SoftKbdPrivate->SoftKbdResStartX;
    }

    return EFI_SUCCESS;
}

/**
    Update the mouse interface from other application and use 
    updated mouse inteface from now.

        
    @param This Pointer to SOFT_KBD_PROTOCOL structure
    @param MouseProtocol MouseProtocol instance.

         
    @retval EFI_INVALID_PARAMETER Input Mouse interface is null.
    @retval EFI_SUCCESS           Mouse interface is updated successfully.

**/

EFI_STATUS 
EFIAPI
UpdateMouseInterface ( 
    IN SOFT_KBD_PROTOCOL    *This,
    IN DXE_MOUSE_PROTOCOL     *MouseProtocol )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;    
    
    if (MouseProtocol == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    SoftKbdPrivate->PointerDevice = MouseProtocol;
    return EFI_SUCCESS;
}

/**
    This function will close the events and free the buffers

         
    @param This SOFT_KBD_PROTOCOL instance

    @retval  EFI_SUCCESS Sofkbd events are stopped and the allocated buffers were
                         freed

    @note  
   Here is the control flow of this function
       1. Frees SoftKbd related buffer memory
       2. Uninstalls SimpleTextIn, SimpleTestInExt, AMIKeycode protocol

**/

EFI_STATUS 
EFIAPI
StopSoftKbd (
    IN SOFT_KBD_PROTOCOL    *This )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)This;

    if(SoftKbdPrivate->SoftKbdInitializeStatus) {

        // if Softkeyboard active then deactivate.
        SoftKbdPrivate->SoftKbdDeactivate((SOFT_KBD_PROTOCOL*)SoftKbdPrivate);

        if (SoftKbdPrivate->EvProcessKeyTouch != NULL) {

            //Stop the Periodic Event to capture the Mouse input
            pBS->SetTimer(SoftKbdPrivate->EvProcessKeyTouch, TimerCancel, 0);
            pBS->CloseEvent(SoftKbdPrivate->EvProcessKeyTouch);
            SoftKbdPrivate->EvProcessKeyTouch = NULL;
        }

        // Free up Screen Buffers
        // Moved code for freeing the buffers to FreeSoftKbdBuffers() function
        FreeSoftKbdBuffers(SoftKbdPrivate);
#if SOFTKBD_DESIGN_SELECTION == 2
        if (SoftKbdData != NULL) {
            pBS->FreePool(SoftKbdData);
            SoftKbdData = NULL;
        }
#endif
#if BITLOCKER_SOFTKBD_SUPPORT == 0
        //Uninstall the SimpleTextin, SimpleTextinExt and AmiKeycode protocol.
        UnInstallSimpleTextIn(NULL, NULL);
#endif
        SoftKbdPrivate->SoftKbdInitializeStatus=FALSE;
    }

    return EFI_SUCCESS;
}

/**
    Updates GOP instance from other application 
         
    @param This                              - SoftKbd protocol instance
    @param EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP - GOP instance from application
    @param RestoreOptimization               - is set when application 
                                                overrides default GOP instance
                                                
    @retval EFI_STATUS EFI_SUCCESS        Gop instance is updated  

**/

EFI_STATUS 
EFIAPI
SetSoftKbdGOP (
    IN SOFT_KBD_PROTOCOL               *This,
    IN EFI_GRAPHICS_OUTPUT_PROTOCOL    *GOP,
    IN BOOLEAN                         RestoreOptimization )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)This;
    EFI_STATUS Status = EFI_SUCCESS;

    if (GOP == NULL) {
        SoftKbdPrivate->gGop = NULL;
        SoftKbdPrivate->GOPUpdated = FALSE;
    } else {
        SoftKbdPrivate->gGop = GOP;
        SoftKbdPrivate->GOPUpdated = RestoreOptimization;
    }

    return Status;
}

/**
    Update Screen Buffer with SoftKbd
         
    @param This - SOFT_KBD_PROTOCOL instance

    @retval EFI_SUCCESS   Updated screen buffer with Softkbd

**/

EFI_STATUS 
EFIAPI
UpdateScreenBuffer (
    IN SOFT_KBD_PROTOCOL    *This )
{
    EFI_STATUS           Status = EFI_SUCCESS;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;


    if ( SoftKbdPrivate->gGop == NULL) {
        return EFI_NOT_FOUND;
    }
    
    // Write the SoftKbd
    SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop, 
                              SoftKbdPrivate->SoftKbdBuffer, \
                              EfiBltBufferToVideo, 0, 0, \
                              SoftKbdPrivate->SoftKbdResStartX, \
                              SoftKbdPrivate->SoftKbdResStartY, \
                              SoftKbdPrivate->SoftKbdResWidth, \
                              SoftKbdPrivate->SoftKbdResHeight, \
                              0); 

    return Status;
}

/**
    Returns the Softkbd Layout buffer
         
    @param This          - SOFT_KBD_PROTOCOL instance
    @param SoftKBDBuffer - SoftKBD image buffer

    @retval EFI_INVALID_PARAMETER Softkbd image buffer is NULL
              
**/

EFI_STATUS 
EFIAPI
GetSoftKBDImageBuffer (
    IN SOFT_KBD_PROTOCOL    *This ,
    OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL       **SoftKBDBuffer )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    EFI_STATUS          Status = EFI_SUCCESS;

    if (SoftKBDBuffer == NULL || *SoftKBDBuffer ==NULL){
        return EFI_INVALID_PARAMETER;
    }

    pBS->CopyMem(*SoftKBDBuffer, SoftKbdPrivate->SoftKbdBuffer,
                                 sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL ) \
                                 * SoftKbdPrivate->SoftKbdResWidth \
                                 * SoftKbdPrivate->SoftKbdResHeight);

    return Status ;
}

/**@internal
    Saves the Screen pixel values into buffer.
         
    @param SoftKbdPrivate - Pointer to SOFT_KBD_PRIVATE structure
    @param BltBuffer      - Buffer to store the screen pixels            
    @retval VOID
    
    @endinternal
**/
 
VOID 
SaveUgaScreen (
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate,
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL       *BltBuffer )
{
    EFI_STATUS  Status;

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    if (BltBuffer != NULL) {

        //Save the screen
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        BltBuffer, EfiBltVideoToBltBuffer,
                                        (SoftKbdPrivate->SoftKbdResStartX),
                                        SoftKbdPrivate->SoftKbdResStartY,
                                        0, 0,
                                        (SoftKbdPrivate->SoftKbdResWidth), 
                                        (SoftKbdPrivate->SoftKbdResHeight),
                                        0);
        ASSERT_EFI_ERROR(Status);
    }
    return;
}

/**@internal
    Restores the screen pixel values from buffer onto screen.
         
    @param SoftKbdPrivate - Pointer to SOFT_KBD_PRIVATE structure

    @retval VOID
    @endinternal
**/
 
VOID 
RestoreUgaScreen(
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate )
{

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    if (SoftKbdPrivate->OldBltBuffer != NULL){

        //Restore the UGA screen
        SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop, 
                                SoftKbdPrivate->OldBltBuffer, 
                                EfiBltBufferToVideo, 0, 0, 
                                SoftKbdPrivate->SoftKbdResStartX, 
                                SoftKbdPrivate->SoftKbdResStartY, 
                                SoftKbdPrivate->SoftKbdResWidth, 
                                SoftKbdPrivate->SoftKbdResHeight, 
                                0); 

    }
    return;
}
#if SETUP_CLOSE_KEY
VOID 
EFIAPI
CloseKeyAdjustment(
    IN EFI_EVENT    Event,
    IN VOID         *Context)
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;
    
    if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_FULL_US_KEYBOARD) {
        SoftKbdPrivate->StopSoftKbd((SOFT_KBD_PROTOCOL *)SoftKbdPrivate);
        SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS+1;
        SoftKbdPrivate->InitializeSoftKbd((SOFT_KBD_PROTOCOL *)SoftKbdPrivate);
    }
    
    return;
}
#endif

#if SOFTKBD_ICON_SUPPORT
/**@internal
    Callback when the system enter into Setup
                   
    @param Event - Event to signal
    @param Context - Event specific context (pointer to SoftKbd device)
        
    @retval VOID
    @internal
**/

VOID 
EFIAPI
SetupActivated (
    IN  EFI_EVENT Event,
    IN  VOID      *Context )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;      

    //Stop the Periodic Event to capture the Mouse input
    pBS->SetTimer (SoftKbdPrivate->EvProcessKeyTouch, TimerCancel, 0);

    //Stop the Setup and BBS popup Menu ICON capture
    SoftKbdPrivate->SetupIconEvent = FALSE;
#if SETUP_BBS_POPUP_ENABLE
    SoftKbdPrivate->BbsIconEvent = FALSE;
#endif

    return;

}
#endif //SOFTKBD_ICON_SUPPORT

/**@internal
    Callback function to consume input from Softkbd
                 
    @param Event - Event to signal
    @param Context - Event specific context (pointer to SoftKbd
        device)
         
    @retval VOID
    @endinternal
**/
 
VOID 
EFIAPI
ProcessKeyTouchCallback(
    EFI_EVENT Event,
    VOID      *Context )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;  

    //Avoid getting input during ScreenChange()
    if(!SoftKbdPrivate->InScreenChange) {   
        ProcessKeyTouch( (SOFT_KBD_PROTOCOL *) Context );
   }
    
    return;
}

/**@internal
    Function to consume input from Softkbd
                   
    @param Event - Event to signal
    @param Context - Event specific context (pointer to SoftKbd device)
         
    @retval VOID
    @endinternal
**/

VOID 
EFIAPI
ProcessKeyTouch (
    IN SOFT_KBD_PROTOCOL                 *This )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;
    INT32   Button_Status = 0;
    UINTN   XCoordinate = 0,YCoordinate = 0,ZCoordinate = 0;
    UINT8   ScanCodeData = 0;
    UINTN   SoftKbdX, SoftKbdY; 
    UINTN    KeyIndex = 0;
    
#if WINDOWS8_KEYBOARD_LAYOUT    
    UINT8   Index = 0;
    UINT8   NumericSpecialKeyCount = NUMERIC_SPECIAL_KEY_COUNT;
    UINT8   AlphaSpecialKeyCount = ALPHA_SPECIAL_KEY_COUNT;
#endif
    
    // Getting Mouse Pointer Position
    SoftKbdPrivate->PointerDevice->GetCoordinates(SoftKbdPrivate->PointerDevice,
                                                  (INT32*)&XCoordinate,
                                                  (INT32*)&YCoordinate,
                                                  (INT32*)&ZCoordinate); 
#if BITLOCKER_SOFTKBD_SUPPORT
    if (TRUE == SoftKbdPrivate->BitLockerSoftKbdCalled) {
        // Getting Mouse Button Status
        // Restrict the call to Button status if mouse click is outside Softkbd coordinates
        if((( XCoordinate >= (INT32)SoftKbdPrivate->SoftKbdResStartX)&&
           ( YCoordinate >= (INT32)SoftKbdPrivate->SoftKbdResStartY))&&
           (( XCoordinate <= (INT32)(SoftKbdPrivate->SoftKbdResStartX + SoftKbdPrivate->SoftKbdResWidth)) &&
           ( YCoordinate <= (INT32)(SoftKbdPrivate->SoftKbdResStartY + SoftKbdPrivate->SoftKbdResHeight)))) {
            SoftKbdPrivate->PointerDevice->GetButtonStatus(
                                           SoftKbdPrivate->PointerDevice,
                                           &Button_Status);
        }        
    } else {
        SoftKbdPrivate->PointerDevice->GetButtonStatus(
                                       SoftKbdPrivate->PointerDevice,
                                       &Button_Status);
    }
#else
    SoftKbdPrivate->PointerDevice->GetButtonStatus(
                                   SoftKbdPrivate->PointerDevice,
                                   &Button_Status);    
#endif
    
    // Handle if Key is pressed and mouse cursor 
    // moved out of SoftKbd boundary before it is released.
    if ( !((( XCoordinate >= (INT32)SoftKbdPrivate->SoftKbdResStartX)&&
       (  YCoordinate >= (INT32)SoftKbdPrivate->SoftKbdResStartY))&&
       (( XCoordinate <= (INT32)(SoftKbdPrivate->SoftKbdResStartX + SoftKbdPrivate->SoftKbdResWidth)) &&
       (  YCoordinate <= (INT32)(SoftKbdPrivate->SoftKbdResStartY + SoftKbdPrivate->SoftKbdResHeight)))) ) {
        if (SoftKbdPrivate->KeyPressed) {
            HandleKeyPressRelease(SoftKbdPrivate,
                                  SoftKbdPrivate->PressStartX,
                                  SoftKbdPrivate->PressStartY,
                                  SoftKbdPrivate->SoftKeyWidth,
                                  SoftKbdPrivate->SoftKeyHeight,
                                  FALSE);
            return;
        }
    }    

    // Hide Mouse Pointer when it is on SoftKbd based on
    // MOUSE_POINTER_BEHAVIOUR SDL token.
    #if MOUSE_POINTER_BEHAVIOR == 2
       if((( XCoordinate > (INT32)SoftKbdPrivate->SoftKbdResStartX)&&
           ( YCoordinate > (INT32)SoftKbdPrivate->SoftKbdResStartY))&&
          (( XCoordinate < (INT32)(SoftKbdPrivate->SoftKbdResStartX + SoftKbdPrivate->SoftKbdResWidth)) &&
           ( YCoordinate < (INT32)(SoftKbdPrivate->SoftKbdResStartY + SoftKbdPrivate->SoftKbdResHeight)))) {

             SoftKbdPrivate->PointerDevice->UpdateMousePointerProperty(
                                        SoftKbdPrivate->PointerDevice,
                                        MOUSE_POINTER_PROPERTY_HIDE);
       } else {
             SoftKbdPrivate->PointerDevice->UpdateMousePointerProperty(
                                        SoftKbdPrivate->PointerDevice,
                                        MOUSE_POINTER_PROPERTY_NORMAL);
       }
    #endif

    if (XCoordinate < 0 || YCoordinate < 0) {
        return;
    }

    //  Both Left Click and Double Click are checked
    if (Button_Status == TSEMOUSE_LEFT_CLICK || Button_Status == TSEMOUSE_LEFT_DCLICK ||
        Button_Status == TSEMOUSE_LEFT_DOWN || Button_Status == TSEMOUSE_LEFT_UP) {

        SoftKbdX = XCoordinate;
        SoftKbdY = YCoordinate;

        //Check for soft keyboard  boundary limits
        if (SoftKbdPrivate->SoftKbdScreenActivate) {
            if (SoftKbdX >= SoftKbdPrivate->SoftKbdResStartX  &&
                SoftKbdX < SoftKbdPrivate->SoftKbdResEndX ) {  
                if (SoftKbdY >= SoftKbdPrivate->SoftKbdResStartY  && 
                    SoftKbdY < SoftKbdPrivate->SoftKbdResEndY){
#if  SOFTKBD_DESIGN_SELECTION == 0 ||  SOFTKBD_DESIGN_SELECTION == 1
                    //Get the co-ordinates wrt the keyboard start X,Y CoOrdinate
                    SoftKbdX -= SoftKbdPrivate->SoftKbdResStartX;
                    SoftKbdY -= SoftKbdPrivate->SoftKbdResStartY;
#endif

#if SOFTKBD_DESIGN_SELECTION != 0
                     // Get the keyindex based on the pressed X,Y coordinate
                     do {
                        if (SoftKbdX >= SoftKbdData[KeyIndex].KeyPos.KeyStartX &&
                            SoftKbdX < SoftKbdData[KeyIndex].KeyPos.KeyEndX ) {  
                            if (SoftKbdY >= SoftKbdData[KeyIndex].KeyPos.KeyStartY && 
                                SoftKbdY < SoftKbdData[KeyIndex].KeyPos.KeyEndY){
                                break;
                            }
                       }
                       KeyIndex++;
                    } while (!((SoftKbdData[KeyIndex].AsciiCode == 0xFF) && (SoftKbdData[KeyIndex].EfiKey == 0xFF)));                                    
#else
                    //Get the Co-ordinate wrt absolue tow and column in Scan_Code array w.r.t to the row and column
                    SoftKbdX = SoftKbdX/SoftKbdPrivate->SoftKeyWidth;
                    SoftKbdY = SoftKbdY/SoftKbdPrivate->SoftKeyHeight;
                    KeyIndex = (SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX;
#endif
                    switch(Button_Status)
                    {
                        case TSEMOUSE_LEFT_DOWN:
                           if (SoftKbdPrivate->KeyPressed == FALSE) {
#if SOFTKBD_DESIGN_SELECTION == 2
                               SoftKbdPrivate->PressStartX = SoftKbdData[KeyIndex].KeyPos.KeyStartX ;
                               SoftKbdPrivate->PressStartY = SoftKbdData[KeyIndex].KeyPos.KeyStartY;
#elif SOFTKBD_DESIGN_SELECTION == 1
                               SoftKbdPrivate->PressStartX = SoftKbdPrivate->SoftKbdResStartX + SoftKbdX;
                               SoftKbdPrivate->PressStartY = SoftKbdPrivate->SoftKbdResStartY + SoftKbdY;                          
#elif SOFTKBD_DESIGN_SELECTION == 0                            
                               SoftKbdPrivate->PressStartX = SoftKbdPrivate->SoftKbdResStartX + (SoftKbdPrivate->SoftKeyWidth * (SoftKbdX));
                               SoftKbdPrivate->PressStartY = SoftKbdPrivate->SoftKbdResStartY + (SoftKbdPrivate->SoftKeyHeight * (SoftKbdY));
#endif
                               HandleKeyPressRelease(SoftKbdPrivate,
                                                 SoftKbdPrivate->PressStartX,
                                                 SoftKbdPrivate->PressStartY,
                                                 SoftKbdPrivate->SoftKeyWidth,
                                                 SoftKbdPrivate->SoftKeyHeight,
                                                 TRUE );
                           }
                           break;
                        case TSEMOUSE_LEFT_UP:
                        case TSEMOUSE_LEFT_CLICK:
                        case TSEMOUSE_LEFT_DCLICK:
                            if (SoftKbdPrivate->KeyPressed) {
                                HandleKeyPressRelease(SoftKbdPrivate,                                            
                                                 SoftKbdPrivate->PressStartX,
                                                 SoftKbdPrivate->PressStartY,
                                                 SoftKbdPrivate->SoftKeyWidth,
                                                 SoftKbdPrivate->SoftKeyHeight,
                                                 FALSE);
                            }
                            break;
                        default:
                            break;
                    }

#if WINDOWS8_KEYBOARD_LAYOUT
                    if (Button_Status == TSEMOUSE_LEFT_CLICK || Button_Status == TSEMOUSE_LEFT_DCLICK) {
#if SOFTKBD_DESIGN_SELECTION == 0
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                        if(CloseKeySupported(SoftKbdPrivate)) {
                            if(SoftKbdData[(SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX].ScanCode == 0xFE ) {
                                SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
                                SoftKbdPrivate->SoftKbdDeactivate((SOFT_KBD_PROTOCOL *)SoftKbdPrivate);
                                SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
#if SOFTKBD_ICON_SUPPORT
                                SignalProtocolEvent(&gDeActivateSoftKeyboardProtocolGuid);
#endif
#if BITLOCKER_SOFTKBD_SUPPORT
                                gSoftKbdIconPressed = FALSE;
#endif
                                return;
                            }
                        }
#endif
                        // Handle Special keys
                        // 1. In SOFT_KEY_LAYOUT_FULL_US_KEYBOARD key NUMERIC_SPECIAL_KEY_COUNT
                        //    activates SOFT_KEY_LAYOUT_NUMERIC_SPECIAL Layout
                        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_FULL_US_KEYBOARD) {
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                            if(CloseKeySupported(SoftKbdPrivate))   
                                NumericSpecialKeyCount += NUM_OF_ENTRIES_IN_ROW;
#endif
                            if(((SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX+1) == NumericSpecialKeyCount) {
                                SoftKbdPrivate->SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_NUMERIC_SPECIAL);
                                return;
                            }
                        }
                        // 2. In SOFT_KEY_LAYOUT_NUMERIC_SPECIAL key ALPHA_SPECIAL_KEY_COUNT
                        //    activates SOFT_KEY_LAYOUT_FULL_US_KEYBOARD Layout
                        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_NUMERIC_SPECIAL) {
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                            if(CloseKeySupported(SoftKbdPrivate))
                                NumericSpecialKeyCount += NUM_OF_ENTRIES_IN_ROW;
#endif
                            if(((SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX+1) == AlphaSpecialKeyCount) {
                                SoftKbdPrivate->SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_FULL_US_KEYBOARD);
                                return;
                            }
                        }
#else
                        ScanCodeData = SoftKbdData[KeyIndex].ScanCode;
                        if (SoftKbdData[KeyIndex].ScanCode == 0xFF) {
                             if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_FULL_US_KEYBOARD) {                                
                                 SoftKbdPrivate->SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_NUMERIC_SPECIAL);
                                 return;
                             }
                        
                        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_NUMERIC_SPECIAL) {
                            SoftKbdPrivate->SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_FULL_US_KEYBOARD);
                            return;
                        }
                        }     
#endif   
                        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_NUMERIC_SPECIAL) {

                            // If Shift case characters then pass Shift Key scan code first.
                            for (Index=0;Index<19;Index++) {
                                if (SoftKbdData[KeyIndex].AsciiCode == Shift_Key_Table[Index]) {
                                    SoftKbdProcessScanCode(&gSoftKbd, 0x2A);
                                    break;
                                }
                            }
                        }
                        ScanCodeData= SoftKbdData[KeyIndex].ScanCode;

                        SoftKbdProcessScanCode(&gSoftKbd, ScanCodeData);
                        if ( SoftKbdPrivate->KeyPressSound ) { // To Produce "beep" sound
                            // The implementation of this protocol API SoftKbdKeyPressSound has to be done by OEM
                            SoftKbdPrivate->KeyPressSound->SoftKbdKeyPressSound(
                                                           SoftKbdPrivate->KeyPressSound, 
                                                           SoftKbdData[KeyIndex].AsciiCode,
                                                           ScanCodeData );
                        }
                    }
#else
                    if (Button_Status == TSEMOUSE_LEFT_CLICK || Button_Status == TSEMOUSE_LEFT_DCLICK) {
                        ScanCodeData= SoftKbdData[(SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX].ScanCode;
                        SoftKbdProcessScanCode(&gSoftKbd, ScanCodeData);
                        if ( SoftKbdPrivate->KeyPressSound ) { // To Produce "beep" sound 
                            // The implementation of this protocol API SoftKbdKeyPressSound has to be done by OEM
                            SoftKbdPrivate->KeyPressSound->SoftKbdKeyPressSound(
                                                           SoftKbdPrivate->KeyPressSound, 
                                                           SoftKbdData[(SoftKbdY*SoftKbdPrivate->KeysInRow)+ SoftKbdX].AsciiCode,
                                                           ScanCodeData );
                        }
                    }
#endif
                }
            }
        }
    }
 
    return;
}

/**@internal
    Update the key buffer with shift state keys.

    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
       1. Changes SoftKbd Shift key color to press state.
       2. Sets the timer with the Shift key time out.
   @endinternal
**/ 

VOID 
ShiftKeyActivated(
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
    UINT8               AlphabetIndex;
    EFI_STATUS          Status;     
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    if (SoftKbdPrivate->ShiftKeyPresent) {
        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);


#if DYNAMIC_ALPHABET_KEY
        //Draw the Shift Key Pressed Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->ShiftPressBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->ShiftKeyStartX,
                                           SoftKbdPrivate->ShiftKeyStartY, 
                                           SoftKbdPrivate->ShiftWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->ShiftKeyStartX, \
                        SoftKbdPrivate->ShiftKeyStartY, \
                        SoftKbdPrivate->ShiftWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->ShiftPressBuffer);
#else
        //Draw the Shift Key Pressed Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerPressShift, \
                    SoftKbdPrivate->ShiftKeyStartX, 
                    SoftKbdPrivate->ShiftKeyStartY,
                    SoftKbdPrivate->ShiftIndex,
                    TRUE);
#endif

#if DYNAMIC_ALPHABET_KEY
        // Redrawing the alphabet keys with changed case 
        if (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {
            for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].LCKeyPixelMap, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                           FALSE);
            }
        } else {
            for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].UCKeyPixelMap, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
        // Redrawing the symbol keys with changed case
        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
            for (AlphabetIndex = 0; AlphabetIndex < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].UCKeyPixelMap, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#endif        
    
        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    
    }
    return;

}

/**@internal 
    Update the keybuffer after shift deactivate.
        
    @param SoftKbd - Pointer to SOFTKEYBOARD structure 
         
    @retval VOID

    @note  
      1. Changes SoftKbd Shift key color to release state.
      2. Clears the Shift key set timer.
   @endinternal
**/

VOID 
DeActivateShiftKey (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;       
#if DYNAMIC_ALPHABET_KEY
    EFI_STATUS          Status;
    UINT8           AlphabetIndex;
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    //
    // if Softkeyboard active Draw the Shift Key
    //
    if (SoftKbdPrivate->SoftKbdScreenActivate && SoftKbdPrivate->ShiftKeyPresent) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Shift Key Release Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->ShiftBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->ShiftKeyStartX,
                                           SoftKbdPrivate->ShiftKeyStartY, 
                                           SoftKbdPrivate->ShiftWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->ShiftKeyStartX, \
                        SoftKbdPrivate->ShiftKeyStartY, \
                        SoftKbdPrivate->ShiftWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->ShiftBuffer);
#else
        //Draw the Shift Key Release Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerShift, \
                    SoftKbdPrivate->ShiftKeyStartX,
                    SoftKbdPrivate->ShiftKeyStartY,
                    SoftKbdPrivate->ShiftIndex,
                    FALSE);
#endif


#if DYNAMIC_ALPHABET_KEY

        // Redrawing the alphabet keys with changed case 
        if (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {
            for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].UCKeyPixelMap, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                            FALSE);   
            }
        } else {
            for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].LCKeyPixelMap, \
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
        // Redrawing the symbol keys with changed case     
        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
            for (AlphabetIndex = 0; AlphabetIndex < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].LCKeyPixelMap, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#endif

        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }

    //Insert the Shift Key Breakcode.
    SoftKbdProcessScanCode(&gSoftKbd, 0xAA);

    return;

}


/**@internal
    Update the individual key buffer with ALT state keys

         
    @param SoftKbd - Pointer to SOFTKEYBOARD structure

         
    @retval VOID

    @note  
      1. Changes SoftKbd Alt key color to press state.
      2. Sets the timer with the Alt key time out.
   @endinternal
**/ 

VOID 
AltKeyActivated (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
#if DISPLAY_ALT_SPECIAL_CHAR
    UINT8           AlphabetIndex;
#endif
    EFI_STATUS      Status;     
#endif
    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    if (SoftKbdPrivate->AltKeyPresent) {
        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Alt Key Pressed Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->AltPressBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       SoftKbdPrivate->AltKeyStartX,
                                       SoftKbdPrivate->AltKeyStartY, 
                                       SoftKbdPrivate->AltWidth,
                                       SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                       

       // Update the key buffer to SoftKbdBuffer
       PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->AltKeyStartX, \
                        SoftKbdPrivate->AltKeyStartY, \
                        SoftKbdPrivate->AltWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->AltPressBuffer);
#else
        //Draw the Alt Key Pressed Image
        DisplaysKey(SoftKbdPrivate, \
                KBPointerPressAlt, \
                SoftKbdPrivate->AltKeyStartX,
                SoftKbdPrivate->AltKeyStartY,
                SoftKbdPrivate->AltIndex,
                TRUE);
#endif
#if DISPLAY_ALT_SPECIAL_CHAR

        // Redrawing the alphabet keys with ALT state characters.
        for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
            DisplaysKey(SoftKbdPrivate, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].ALTKeyPixelMap, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                        FALSE);   
        }
            
        // Redrawing the symbol keys with ALT state characters. ALT state characters for special characters 
        // is supported only in SOFT_KEY_LAYOUT_PRINTABLE_KEYS layout.     
        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
            for (AlphabetIndex = 0; AlphabetIndex < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].ALTKeyPixelMap, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
            
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#endif        
              
    // Refresh the Mouse Cursor 
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);

    }
    return;

}

/**@internal
    Update the individual key buffer after ALT state deactivate.
     
    @param       SoftKbd - Pointer to SOFTKEYBOARD structure 
         
    @retval VOID

    @note  
      1. Changes SoftKbd Alt key color to release state.
      2. Clears the Alt key set timer.
    @endinternal
**/

VOID 
DeActivateAltKey (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;       
#if DYNAMIC_ALPHABET_KEY
#if DISPLAY_ALT_SPECIAL_CHAR
    UINT8           AlphabetIndex;
#endif
    EFI_STATUS          Status; 
#endif  
    
    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    // if Softkeyboard active Draw the Alt Key
    if (SoftKbdPrivate->SoftKbdScreenActivate && SoftKbdPrivate->AltKeyPresent) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Alt Key Release Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->AltBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->AltKeyStartX,
                                           SoftKbdPrivate->AltKeyStartY, 
                                           SoftKbdPrivate->AltWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->AltKeyStartX, \
                        SoftKbdPrivate->AltKeyStartY, \
                        SoftKbdPrivate->AltWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->AltBuffer);
#else
        //Draw the Alt Key Release Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerAlt, \
                    SoftKbdPrivate->AltKeyStartX,
                    SoftKbdPrivate->AltKeyStartY,
                    SoftKbdPrivate->AltIndex,
                    FALSE);
#endif

#if DISPLAY_ALT_SPECIAL_CHAR
        // Redrawing the alphabet keys.
        for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
            DisplaysKey(SoftKbdPrivate, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].LCKeyPixelMap, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                        FALSE);
        }
        
        // Redrawing the symbol keys.     
        if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
            for (AlphabetIndex = 0; AlphabetIndex < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); AlphabetIndex++) {
                DisplaysKey(SoftKbdPrivate, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].LCKeyPixelMap, \
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartX,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].StartY,
                            SoftKbdPrivate->SpecialKeys[AlphabetIndex].Index,
                            FALSE);
            }
        }
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#endif
        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }

    //Insert the Alt Key Breakcode.
    SoftKbdProcessScanCode(&gSoftKbd, 0xB8);

    return;
}


/**@internal
    Function to handle Windows Logo Key press.
         
    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
        1. Changes SoftKbd Windows key color to press state.
   @endinternal
**/ 
#if BITLOCKER_SOFTKBD_SUPPORT    
VOID 
ActivateWindowsLogoKey(
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
    EFI_STATUS          Status;
#endif  

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    // Stop the Mouse device
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
    //Draw the Windows Key Pressed Image
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->WindowsPressBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       SoftKbdPrivate->WindowsLogoKeyStartX,
                                       SoftKbdPrivate->WindowsLogoKeyStartY, 
                                       SoftKbdPrivate->WindowsWidth,
                                       SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return;
    }

    // Update the key buffer to SoftKbdBuffer
    PutImageInBuffer(SoftKbdPrivate,
                    SoftKbdPrivate->WindowsLogoKeyStartX, \
                    SoftKbdPrivate->WindowsLogoKeyStartY, \
                    SoftKbdPrivate->WindowsWidth, 
                    SoftKbdPrivate->SoftKeyHeight, \
                    SoftKbdPrivate->WindowsPressBuffer);
#else
    //Draw the Windows Key Pressed Image
    DisplaysKey(SoftKbdPrivate, \
                KBWinkeyPress, \
                SoftKbdPrivate->WindowsLogoKeyStartX,
                SoftKbdPrivate->WindowsLogoKeyStartY,
                SoftKbdPrivate->WindowsIndex,
                TRUE);
#endif
    // Refresh the Mouse Cursor 
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    return;
}

/**@internal
    Handles Windows Logo Key release event.         
    @param Event 
    @param Context 
        
    @retval VOID

    @note  
        1. Changes SoftKbd Windows Logo key color to release state.
   @internal
**/

VOID 
DeActivateWindowsLogoKey(
   IN SOFTKEYBOARD *SoftKbd)
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY    
    EFI_STATUS          Status;
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
   
    // if Softkeyboard active Draw the Windows Key
    if (SoftKbdPrivate->SoftKbdScreenActivate) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Windows Key Release Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->WindowsBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->WindowsLogoKeyStartX,
                                           SoftKbdPrivate->WindowsLogoKeyStartY, 
                                           SoftKbdPrivate->WindowsWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->WindowsLogoKeyStartX, \
                        SoftKbdPrivate->WindowsLogoKeyStartY, \
                        SoftKbdPrivate->WindowsWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->WindowsBuffer);
#else
        //Draw the Windows Key Release Image
        DisplaysKey(SoftKbdPrivate, \
                    KBWinkey, \
                    SoftKbdPrivate->WindowsLogoKeyStartX,
                    SoftKbdPrivate->WindowsLogoKeyStartY,
                    SoftKbdPrivate->WindowsIndex,
                    FALSE);
#endif
        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }
    //Insert the Windows Key Breakcode.
    SoftKbdProcessScanCode(&gSoftKbd, 0xDB);
    return;

}
#endif

/**@internal
    Handles Ctrl Key press event.
         
    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
       1. Changes SoftKbd Ctrl key color to press state.
       2. Sets the timer with the Ctrl key time out.
   @endinternal
**/ 

VOID 
CtrlKeyActivated (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
    EFI_STATUS          Status;
#endif  

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    // Stop the Mouse device
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
    //Draw the Ctrl Key Pressed Image
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->CtrlPressBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       SoftKbdPrivate->CtrlKeyStartX,
                                       SoftKbdPrivate->CtrlKeyStartY, 
                                       SoftKbdPrivate->CtrlWidth,
                                       SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return;
    }                                        

    // Update the key buffer to SoftKbdBuffer
    PutImageInBuffer(SoftKbdPrivate,
                    SoftKbdPrivate->CtrlKeyStartX, \
                    SoftKbdPrivate->CtrlKeyStartY, \
                    SoftKbdPrivate->CtrlWidth, 
                    SoftKbdPrivate->SoftKeyHeight, \
                    SoftKbdPrivate->CtrlPressBuffer);
#else
    //Draw the Ctrl Key Pressed Image
    DisplaysKey(SoftKbdPrivate, \
                KBPointerPressCtrl, \
                SoftKbdPrivate->CtrlKeyStartX,
                SoftKbdPrivate->CtrlKeyStartY,
                SoftKbdPrivate->CtrlIndex,
                TRUE);
#endif
    // Refresh the Mouse Cursor 
    SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);

    return;
}

/**@internal
    Handles Ctrl Key release event.
         
    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
       1. Changes SoftKbd Ctrl key color to release state.
       2. Clears the Ctrl key set timer.
   @endinternal
**/

VOID 
DeActivateCtrlKey (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY    
    EFI_STATUS          Status;
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    // if Softkeyboard active Draw the Ctrl Key
    if (SoftKbdPrivate->SoftKbdScreenActivate) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Ctrl Key Release Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->CtrlBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->CtrlKeyStartX,
                                           SoftKbdPrivate->CtrlKeyStartY, 
                                           SoftKbdPrivate->CtrlWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->CtrlKeyStartX, \
                        SoftKbdPrivate->CtrlKeyStartY, \
                        SoftKbdPrivate->CtrlWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->CtrlBuffer);
#else
        //Draw the Ctrl Key Release Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerCtrl, \
                    SoftKbdPrivate->CtrlKeyStartX,
                    SoftKbdPrivate->CtrlKeyStartY,
                    SoftKbdPrivate->CtrlIndex,
                    FALSE);
#endif
        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }

    //Insert the Ctrl Key Breakcode.
    SoftKbdProcessScanCode(&gSoftKbd, 0x9D);

    return;

}

/**@internal
    Handles CapsLock Key press event.
         
    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
        1. Changes SoftKbd CAPS key color to press state.
   
   @endinternal
**/ 

VOID 
CapsLockKeyActivated (
    IN SOFTKEYBOARD *SoftKbd )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
    EFI_STATUS          Status;
    UINT8               AlphabetIndex;  
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    if (SoftKbdPrivate->SoftKbdScreenActivate &&
        SoftKbdPrivate->CapsLockKeyPresent ) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the Caps Key Pressed Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->CAPPressBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->CapsLockKeyStartX,
                                           SoftKbdPrivate->CapsLockKeyStartY, 
                                           SoftKbdPrivate->CAPSWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->CapsLockKeyStartX, \
                        SoftKbdPrivate->CapsLockKeyStartY, \
                        SoftKbdPrivate->CAPSWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->CAPPressBuffer);

        // Redrawing the alphabet keys in UpperCase
        for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
            DisplaysKey(SoftKbdPrivate, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].UCKeyPixelMap, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                        FALSE);   
        }
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#else
        //Draw the Caps Key Pressed Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerPressCAP, \
                    SoftKbdPrivate->CapsLockKeyStartX,
                    SoftKbdPrivate->CapsLockKeyStartY,
                    SoftKbdPrivate->CAPSIndex,
                    TRUE);
#endif
        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }
    return;
}

/**@internal
    Handles Caps lock Key release event.
        
    @param SoftKbd - Pointer to SOFTKEYBOARD structure
         
    @retval VOID

    @note  
       1. Changes SoftKbd CAPS key color to release state.
   
   @endinternal
**/

VOID 
DeActivateCapsLockKey (
    IN SOFTKEYBOARD *SoftKbd )
{

    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE*)SoftKbd->SoftKbdPrivate;
#if DYNAMIC_ALPHABET_KEY
    EFI_STATUS          Status;
    UINT8               AlphabetIndex;
#endif

    if ( SoftKbdPrivate->gGop == NULL) {
        return;
    }
    
    if (SoftKbdPrivate->SoftKbdScreenActivate &&
        SoftKbdPrivate->CapsLockKeyPresent ) {

        // Stop the Mouse device
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);

#if DYNAMIC_ALPHABET_KEY
        //Draw the CapsLock Key Release Image
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                           SoftKbdPrivate->CAPBuffer,
                                           EfiBltBufferToVideo,0,0,
                                           SoftKbdPrivate->CapsLockKeyStartX,
                                           SoftKbdPrivate->CapsLockKeyStartY, 
                                           SoftKbdPrivate->CAPSWidth,
                                           SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }                                           

        // Update the key buffer to SoftKbdBuffer
        PutImageInBuffer(SoftKbdPrivate,
                        SoftKbdPrivate->CapsLockKeyStartX, \
                        SoftKbdPrivate->CapsLockKeyStartY, \
                        SoftKbdPrivate->CAPSWidth, 
                        SoftKbdPrivate->SoftKeyHeight, \
                        SoftKbdPrivate->CAPBuffer);

        // Redrawing the alphabet keys in Lower Case
        for (AlphabetIndex = 0; AlphabetIndex < NUM_OF_ALPHABET_KEYS; AlphabetIndex++) {
            DisplaysKey(SoftKbdPrivate, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].LCKeyPixelMap, \
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartX,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].StartY,
                        SoftKbdPrivate->AlphabetKeys[AlphabetIndex].Index,
                        FALSE);   
        }
        SaveUgaScreen(SoftKbdPrivate, SoftKbdPrivate->SoftKbdBuffer);
#else
        //Draw the CapsLock Key Release Image
        DisplaysKey(SoftKbdPrivate, \
                    KBPointerCAP, \
                    SoftKbdPrivate->CapsLockKeyStartX,
                    SoftKbdPrivate->CapsLockKeyStartY,
                    SoftKbdPrivate->CAPSIndex,
                    FALSE); 
#endif

        // Refresh the Mouse Cursor 
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }
    return;
}

/**@internal
    Compares the Old and Current Screen Buffer and updates it
    if the values are changed.
        
    @param SoftKbdPrivate - Pointer to SOFT_KBD_PRIVATE Structure
    @param size - Size of the Buffers to compare
         
    @retval 0 When Buffer contents are not different
    @retval 1 When Buffer contents are different
                    
    @note  
        1. Compare Old and Current Screen Buffer.
        2. If Current Screen data resembles softkbd drawn, restore it
         with Old Screen data.
        3. Else Current Screen data will be the new value drawn by TSE
        4. Restore the Old Screen Buffer with updated Current Screen data.
      
    @endinternal
**/

BOOLEAN
ScreenCompare (
    IN SOFT_KBD_PRIVATE *SoftKbdPrivate,
    IN UINTN            size )
{
    UINTN i;
    UINT8 *tmpOld = (UINT8 *)SoftKbdPrivate->OldBltBuffer;
    UINT8 *tmpCurrent = (UINT8 *)SoftKbdPrivate->CurrentBltBuffer;
    UINT8 *tmpSoftKbd = (UINT8 *)SoftKbdPrivate->SoftKbdBuffer;
    BOOLEAN Changed = FALSE;
    EFI_TPL OldTpl;

    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);         //Changes to avoid ScreenCorruption.
    SoftKbdPrivate->InScreenChange = FALSE;
    
    for ( i = 0; i < size; i += sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL)) {
        if ((tmpCurrent[i] == tmpSoftKbd[i]) &&      // Pixel.Blue
            (tmpCurrent[i+1] == tmpSoftKbd[i+1]) &&  // Pixel.Green
            (tmpCurrent[i+2] == tmpSoftKbd[i+2])) {  // Pixel.Red
            tmpCurrent[i] = tmpOld[i];
            tmpCurrent[i+1] = tmpOld[i+1];
            tmpCurrent[i+2] = tmpOld[i+2];
        } else {
            Changed = TRUE;
        }
    }
    pBS->CopyMem(tmpOld, tmpCurrent, size);
    pBS->RestoreTPL(OldTpl);

    return Changed;
}
/**@internal
    Notification Function which Locates the GOP Protocol   
    every time it is installed.

         
    @param Event 
    @param Context 

         
    @retval VOID
   @endinternal
**/
 
VOID
EFIAPI
LocateGopProtocol (
    IN EFI_EVENT   Event, 
    IN VOID       *Context )
{
    EFI_STATUS           Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;

    Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL,(VOID**)&SoftKbdPrivate->gGop); 

    if (EFI_ERROR(Status)) {
        SoftKbdPrivate->gGop = NULL;
    }

    return;
}

/**@internal
    Notification Function which Locates the SimpleTextOut Protocol   
    everytime it is Installed.
         
    @param Event 
    @param Context 
         
    @retval VOID
   @endinternal
**/
 
VOID
EFIAPI
LocateSimpleTextOutProtocol (
    IN EFI_EVENT   Event, 
    IN VOID       *Context )
{
    EFI_STATUS           Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;
    UINTN               MaxHandles;
    UINTN               Index;
    EFI_HANDLE          *HandleBuffer = NULL;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *TempSimpleTxtOut = NULL;
    
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                     &gEfiGraphicsOutputProtocolGuid, 
                                     NULL, 
                                     &MaxHandles, 
                                     &HandleBuffer);

    if (EFI_ERROR(Status)) { 
        return;
    }
    for(Index = 0; Index < MaxHandles; Index++){

    // Locate SimpleTextout protocol installed on Handle
        Status = pBS->HandleProtocol(HandleBuffer[Index], &gEfiSimpleTextOutProtocolGuid, (VOID**)&TempSimpleTxtOut);
    
        if (EFI_ERROR(Status)) {
            continue;
        }
    
        // Verify Simple Textout is installed on GOP
        Status = pBS->OpenProtocol( HandleBuffer[Index],
                                    &gEfiGraphicsOutputProtocolGuid,
                                    NULL,
                                    NULL,
                                    HandleBuffer[Index],   
                                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL);  
              
        if (!EFI_ERROR(Status)) {
            SoftKbdPrivate->SimpleTxtOut=TempSimpleTxtOut;
            break;
        }
    }
    pBS->FreePool(HandleBuffer);
    return;
}

/**@internal
    Internal function that installs/uninstalls protocol with a specified 
    GUID and NULL interface. Such protocols can be used as event 
    signaling mechanism.
              
    @param ProtocolGuid - Pointer to the protocol GUID
         
    @retval VOID
    @endinternal
**/

VOID 
SignalProtocolEvent (
    IN EFI_GUID *ProtocolGuid )
{
    EFI_HANDLE  Handle = NULL;
    pBS->InstallProtocolInterface (
                            &Handle, ProtocolGuid, EFI_NATIVE_INTERFACE, NULL
                            );
    pBS->UninstallProtocolInterface (
                            Handle, ProtocolGuid, NULL
                            );
    return;
}

/**@internal
    Updates input key buffer to SoftKbdBuffer
      
    @param SoftKbdPrivate - SOFT_KBD_PRIVATE instance
    @param KeyStartX - Key X-axis start position
    @param KeyStartY - Key Y-axis start position
    @param KeyWidth - Width of the key
    @param KeyHeight - Height of the key
    @param Buffer - Input Key Buffer
          
    @retval VOID
   @endinternal
**/

VOID 
PutImageInBuffer (
    IN SOFT_KBD_PRIVATE    *SoftKbdPrivate,
    IN UINTN               KeyStartX,
    IN UINTN               KeyStartY,
    IN UINTN               KeyWidth,
    IN UINTN               KeyHeight,
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL       *Buffer )
{
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       * pSoftKBDBuffer = NULL ;
    UINTN               LineCounter = 0;

    if (Buffer == NULL){
        return ;
    }

    if (KeyStartX < SoftKbdPrivate->SoftKbdResStartX ||
        KeyStartY < SoftKbdPrivate->SoftKbdResStartY ||
        KeyStartX > (SoftKbdPrivate->SoftKbdResStartX+SoftKbdPrivate->SoftKbdResWidth)||
        KeyStartY > (SoftKbdPrivate->SoftKbdResStartY+SoftKbdPrivate->SoftKbdResHeight)) {
        return ;
    }

    KeyStartY = KeyStartY - SoftKbdPrivate->SoftKbdResStartY ;
    KeyStartX = KeyStartX - SoftKbdPrivate->SoftKbdResStartX ;

    pSoftKBDBuffer = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)(SoftKbdPrivate->SoftKbdBuffer + (KeyStartY * SoftKbdPrivate->SoftKbdResWidth) + KeyStartX);

    for (LineCounter = 0; LineCounter < KeyHeight; LineCounter ++) {
        pBS->CopyMem(pSoftKBDBuffer, Buffer, KeyWidth* sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        pSoftKBDBuffer = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)(pSoftKBDBuffer + SoftKbdPrivate->SoftKbdResWidth);
        Buffer = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *) (Buffer + KeyWidth) ;
    }

}

#if DYNAMIC_ALPHABET_KEY
/**@internal
    This Function is called by SoftKbdActivate to draw the alphabet key 
    on softkbd using GetGlyph function
   
    @param SoftKbdPrivate Pointer to SOFT_KBD_PRIVATE structure
    @param Count          Key index of SoftKbd
    @param KeyXPosition - Current X position
    @param KeyYPosition - Current Y position

    @retval 1 - Character is updated
            0 - Character is not udated
   @endinternal
**/

BOOLEAN
DrawAlphabetKeyDynamically(
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
    IN UINT8                Count,
    IN UINTN                KeyXPosition,
    IN UINTN                KeyYPosition )
{
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       BgColor    = C;        // Font the background color
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       BorderColor = U;
    EFI_IMAGE_OUTPUT                    *BltPixel = NULL;
    CHAR16                              Character = 0;
    UINT8                               CaseIndex = 1, SymbolCaseIndex = 1;
    EFI_STATUS                          Status, Status1;
    UINT16                              HeightCount;
    UINT16                              WidthCount;
    UINTN                               Index, i;
    AMI_EFI_KEY_DATA                    TempKey = {{0}};
    
    // Checking Ascii code for alphabet keys, if not found then return from function
    if ((SoftKbdData[Count].AsciiCode == 0)) {
        return FALSE;
    }
        
    Character = SoftKbdData[Count].AsciiCode;
#if SOFTKBD_DESIGN_SELECTION == 1    
    // Update keywidth and key height   
    SoftKbdPrivate->CharWidth = (UINT16)(SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX);
    SoftKbdPrivate->CharHeight = (UINT16)(SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY);
#elif SOFTKBD_DESIGN_SELECTION == 2
    if (SoftKbdData[Count].KeyPos.KeyProportion) {
        SoftKbdPrivate->CharWidth  = (SoftKbdPrivate->UpdatedKeyData.ImageWidth * SoftKbdData[Count].KeyPos.KeyProportion)/ 100;
    } else {
        SoftKbdPrivate->CharWidth  = SoftKbdPrivate->UpdatedKeyData.ImageWidth;
    }
    SoftKbdPrivate->CharHeight = SoftKbdPrivate->UpdatedKeyData.ImageHeight;
#endif
#if SOFTKBD_DESIGN_SELECTION ==  0  
    if (SoftKbdPrivate->AlpBuffer == NULL && gAlphabetKeyIndex == 0) {
#else 
        if (SoftKbdPrivate->AlpBuffer) {
            pBS->FreePool(SoftKbdPrivate->AlpBuffer);
            SoftKbdPrivate->AlpBuffer = NULL;
        }
#endif
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->AlpBuffer);
        ASSERT_EFI_ERROR(Status);
#if SOFTKBD_DESIGN_SELECTION == 0
    }
#endif
    TempKey.EfiKey = SoftKbdData[Count].EfiKey;
    TempKey.KeyState.KeyShiftState = 0x80000000;
    
    // Enable the shift state for shifted characters of special keys and numbers
    for (Index = 0;Index < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS));Index++) {
        if (SoftKbdData[Count].AsciiCode == gSymbolCharacter[Index].UCaseAsciiCode) {
            TempKey.KeyState.KeyShiftState = 0x80000001;
            break;
        }
    }

    // Enable the shift state to get upper case letters
    if (IsLetter(SoftKbdData[Count].ScanCode)) {
        TempKey.KeyState.KeyShiftState = 0x80000001;
    }
    
#if SOFTKBD_DESIGN_SELECTION != 0
    //Based on key width and Height, allocate Alphabet keys and special keys pixel map
    if (IsLetter(SoftKbdData[Count].ScanCode)) {
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                       sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                       (VOID**)&SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].UCKeyPixelMap);
            ASSERT_EFI_ERROR(Status);

            Status = pBS->AllocatePool(EfiBootServicesData, \
                                       sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                       (VOID**)&SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].LCKeyPixelMap);
            ASSERT_EFI_ERROR(Status);
    #if DISPLAY_ALT_SPECIAL_CHAR       
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                        sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                        (VOID**)&SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].ALTKeyPixelMap);
            ASSERT_EFI_ERROR(Status);
    #endif
    }
    // For number and special symbols
    if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
        if (CheckKeyType(SoftKbdData[Count].ScanCode) == 0) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].UCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);

        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].LCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);        
#if DISPLAY_ALT_SPECIAL_CHAR         
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].ALTKeyPixelMap);
        ASSERT_EFI_ERROR(Status);
#endif
        }
    }
#endif    

FindGlyphChar:

    //Maps the current Efikey code into Unicode value using the key descriptor table
    // defined in Keyboards layout module.
    Status1 = ProcessMultiLanguage(&TempKey); 

    if (!EFI_ERROR(Status1)) {
        //Assign the unicode value retieved from key descriptor table.
        Character = TempKey.Key.UnicodeChar;
    }
#if SOFTKBD_DESIGN_SELECTION == 0
    // Creating border and background color for AlpBuffer
    for (Index=0; Index<(UINTN)(SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight);Index++) {
        pBS->CopyMem (&SoftKbdPrivate->AlpBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }
    

    for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->CharHeight - 2); HeightCount++ ) {
        for (WidthCount = SoftKbdPrivate->CharWidth, Index = 2; Index < (UINTN)(SoftKbdPrivate->CharWidth - KEY_BORDER); Index++) {
            pBS->CopyMem (&SoftKbdPrivate->AlpBuffer[HeightCount*WidthCount+Index], &BgColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }
    }  
#elif SOFTKBD_DESIGN_SELECTION == 1
    // Read the key buffer from video
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        SoftKbdPrivate->AlpBuffer, 
                                        EfiBltVideoToBltBuffer,
                                        KeyXPosition,
                                        KeyYPosition,
                                        0, 0,
                                        SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX,
                                        SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY, 
                                        0);
#elif SOFTKBD_DESIGN_SELECTION == 2
    pBS->CopyMem (SoftKbdPrivate->AlpBuffer, SoftKbdPrivate->UpdatedKeyData.BltBuffer, SoftKbdPrivate->UpdatedKeyData.BltSize);     
#endif    
    // Get the pixel map for valid characters (unicode value is not zero).                    
    if (Character) {
        // Calling GetGlyph to obtain the pixel map of Character.
        Status = SoftKbdPrivate->HiiFont->GetGlyph(SoftKbdPrivate->HiiFont,
                                               Character, SoftKbdPrivate->StringInfo,
                                               &BltPixel, NULL);
        if (EFI_ERROR(Status)) {
            return FALSE;
        }

        // Drawing the character in the centre of the key using pixel map obtained from GetGlyph
        i=0;
        WidthCount = SoftKbdPrivate->CharWidth;
        HeightCount = ((SoftKbdPrivate->CharHeight - BltPixel->Height) / 2);
        for (; HeightCount < (((SoftKbdPrivate->CharHeight - BltPixel->Height) / 2) + BltPixel->Height); HeightCount++) {
            Index = ((SoftKbdPrivate->CharWidth - BltPixel->Width) / 2);
            for (; Index < (UINTN)(((SoftKbdPrivate->CharWidth - BltPixel->Width) / 2) + BltPixel->Width); Index++) {
                if (BltPixel->Image.Bitmap[i].Red == SoftKbdPrivate->StringInfo->ForegroundColor.Red && 
                    BltPixel->Image.Bitmap[i].Green == SoftKbdPrivate->StringInfo->ForegroundColor.Green && 
                    BltPixel->Image.Bitmap[i].Blue == SoftKbdPrivate->StringInfo->ForegroundColor.Blue ) {
                    
                    SoftKbdPrivate->AlpBuffer[HeightCount*WidthCount+Index].Red = BltPixel->Image.Bitmap[i].Red;
                    SoftKbdPrivate->AlpBuffer[HeightCount*WidthCount+Index].Green = BltPixel->Image.Bitmap[i].Green;
                    SoftKbdPrivate->AlpBuffer[HeightCount*WidthCount+Index].Blue = BltPixel->Image.Bitmap[i].Blue;
                }
                i++;
            }
        }
    }
    
    if (IsLetter(SoftKbdData[Count].ScanCode)) {

        // Storing pixel map of Upper and Lower case alphabet keys
        // When CaseIndex is 1 then, Pixel map for alphabets in upper case is saved
        // and when CaseIndex is 2 then, Pixel map for alphabets in lower case is saved
        // and when CaseIndex is 3 then, Pixel map for alphabets in ALT case is saved
        if (CaseIndex == 1) {

            // Saving the alphabet keys X and Y position and the pixel map
            // If CaseIndex is 1, then pixel map for upper case alphabets is stored
            // and if CaseIndex is 2, then pixel map for lower case alphabets is stored
            SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].StartX = KeyXPosition;
            SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].StartY = KeyYPosition;
            SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].Index = Count;
            //Store  the Upper case pixel map of Alphabets
            pBS->CopyMem(SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].UCKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                            sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
            
            if (!EFI_ERROR(Status1)) {
                // Disable the Shift state to get the Ascii code for lower case alphabets.
                TempKey.KeyState.KeyShiftState = 0x80000000;
            } else {
                // Adding 32 to get the Ascii code for lower case alphabets
                Character += 32;                
            }
            CaseIndex++;
            if (BltPixel != NULL) {
                pBS->FreePool(BltPixel);
                BltPixel = NULL;
            }
            goto FindGlyphChar;
            
        } else if (CaseIndex == 2){
            //Store  the Lower case pixel map of Alphabets
            pBS->CopyMem(SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].LCKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                            sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
#if DISPLAY_ALT_SPECIAL_CHAR
            if (!EFI_ERROR(Status1)) {
                //Enable ALT key state to get ALT case characters.
                TempKey.KeyState.KeyShiftState = 0x80000010;
            } else {
                // Initialize ALT case unicode value as zero. Since default english layout does not support ALT key combination 
                Character = 0;
            }
            CaseIndex++;
            if (BltPixel != NULL) {
                pBS->FreePool(BltPixel);
                BltPixel = NULL;
            }
            goto FindGlyphChar;
        //Store the ALT case pixel map of Alphabets.
        } else if (CaseIndex == 3) {
            pBS->CopyMem(SoftKbdPrivate->AlphabetKeys[gAlphabetKeyIndex].ALTKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                             sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
#endif
        }  
        gAlphabetKeyIndex++;
        return TRUE;
    }
    
    // For number and special symbols
    if (SoftKbdPrivate->SoftKeyLayout == SOFT_KEY_LAYOUT_PRINTABLE_KEYS ) {
        if (CheckKeyType(SoftKbdData[Count].ScanCode) == 0) {
            if (SymbolCaseIndex == 1) {
                SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].StartX = KeyXPosition;
                SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].StartY = KeyYPosition;
                SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].Index = Count;
                //Store  the pixel map of shifted special keys.
                pBS->CopyMem(SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].UCKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                                sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
                
                if (!EFI_ERROR(Status1)) {
                    // Disable the Shift state to get the Ascii code for special characters.
                    TempKey.KeyState.KeyShiftState = 0x80000000;                    
                } else {
                    //Get the Ascii code for the special characters from gSymbolCharacter array.                
                    for ( Index = 0; Index < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); Index++ ) {
                        if ( SoftKbdData[Count].ScanCode == gSymbolCharacter[Index].ScanCode )  {
                            Character = gSymbolCharacter[Index].LCaseAsciiCode;                           break;
                        }
                    }
                }
                SymbolCaseIndex++;
                if (BltPixel != NULL) {
                    pBS->FreePool(BltPixel);
                    BltPixel = NULL;
                }
                goto FindGlyphChar;
    
            } else if (SymbolCaseIndex == 2){
                //Store  the pixel map of special keys.
                pBS->CopyMem(SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].LCKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                                sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
                
                // ALT key support for special keys will be functional only in SOFT_KEY_LAYOUT_PRINTABLE_KEYS layout.                       
#if DISPLAY_ALT_SPECIAL_CHAR
                if (!EFI_ERROR(Status1)) {
                    //Enable ALT key state to get ALT case characters.
                    TempKey.KeyState.KeyShiftState = 0x80000010;
                } else {
                    // Initialize ALT case unicode value as zero. Since default english layout does not support ALT combination 
                    Character = 0;
                }
                SymbolCaseIndex++;
                if (BltPixel != NULL) {
                    pBS->FreePool(BltPixel);
                    BltPixel = NULL;
                }
                goto FindGlyphChar;
                //Store the ALT case pixel map of Special keys.
            } else if (SymbolCaseIndex == 3) {
                pBS->CopyMem(SoftKbdPrivate->SpecialKeys[gSymbolKeyIndex].ALTKeyPixelMap, SoftKbdPrivate->AlpBuffer, \
                                 sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight));
#endif
            }
            gSymbolKeyIndex++;
            return TRUE;
        }
    }
          
    if (BltPixel != NULL) {
        pBS->FreePool(BltPixel);
        BltPixel = NULL;
    }

    return TRUE;
}
#endif

/**@internal
    This Function will copy the pixel map of old key to create a larger 
    key for size as in sdl token and displays the keys

         
    @param SoftKbdPrivate - Pointer to SOFT_KBD_PRIVATE structure
    @param PixelBuffer    - Contains the key pixel buffer
    @param KeyXPosition - Key X position
    @param KeyYPosition - Key Y position
    @param Count - Key Index
    @param PressedKey - If 0 then draw key with default background color.
                        If 1 then draw key with pressed background color.          
          
    @retval VOID
   @endinternal
**/

VOID 
DisplaysKey(
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate, 
    IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL        *PixelBuffer,
    IN UINTN                KeyXPosition,
    IN UINTN                KeyYPosition,
    IN UINTN                Count,
    IN BOOLEAN              PressedKey )
{
    UINTN               HeightCount;
    UINTN               WidthCount;
    UINTN               CenterAlignWidth;
    UINTN               CenterAlignHeight;
    UINT16              i;
    UINTN               Index;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       BackGroundColor = C;
#if DYNAMIC_ALPHABET_KEY == 0
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       ForeGroundColor = M;        // Also for Key Pressed Background Color
#endif    
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       BorderColor = U;
    EFI_STATUS          Status;
    UINT16              CharWidth  = SOFTKBD_CHAR_WIDTH;
    UINT16              CharHeight = SOFTKBD_CHAR_HEIGHT;
#if DYNAMIC_ALPHABET_KEY
    SOFTKEYBOARD        *SoftKbd = &gSoftKbd;   
    CHAR16              String[15] = {0};
    EFI_IMAGE_OUTPUT    *BltA = NULL;
    UINT32              Flag = EFI_HII_OUT_FLAG_WRAP;
    UINTN               KeyWidth = SoftKbdPrivate->SoftKeyWidth;
    UINTN               BltX = 0;
    UINTN               BltY = 0;    
    EFI_HII_ROW_INFO    *RowInfo = NULL;

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
#if SOFTKBD_DESIGN_SELECTION == 1
    // Update keywidth and key height based on key co-ordinates
    SoftKbdPrivate->SoftKeyWidth = SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX;
    SoftKbdPrivate->SoftKeyHeight = SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY;
    KeyWidth = SoftKbdPrivate->SoftKeyWidth;
#elif SOFTKBD_DESIGN_SELECTION == 2
    if (SoftKbdData[Count].KeyPos.KeyProportion)
        KeyWidth = (UINTN)((SoftKbdPrivate->UpdatedKeyData.ImageWidth * SoftKbdData[Count].KeyPos.KeyProportion)/ 100);
    else 
        KeyWidth = SoftKbdPrivate->UpdatedKeyData.ImageWidth;
#endif
    // Draws the Sigle char keys and Arrow keys.
    // If CheckKeyType returns 0 for numeric, symbol keys.
    // and CheckKeyType return 0xFF for arrow keys, alphabet keys.
    if ( 0xFF == CheckKeyType(SoftKbdData[Count].ScanCode) ||
            0 == CheckKeyType(SoftKbdData[Count].ScanCode) ) {

        // Update the Char width and height for valid unicode char
        if (SoftKbdData[Count].AsciiCode != 0) {
            CharWidth  = SoftKbdPrivate->CharWidth;
            CharHeight = SoftKbdPrivate->CharHeight;
        }
        
#if SOFTKBD_DESIGN_SELECTION != 0
    if (KeyWidth!= gKeyWidth ) {
    if (SoftKbdPrivate->KeyBuffer != NULL) {
            pBS->FreePool(SoftKbdPrivate->KeyBuffer);
            SoftKbdPrivate->KeyBuffer = NULL;
         }
    }
                 
#endif
        if (SoftKbdPrivate->KeyBuffer == NULL) {
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                       sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * SoftKbdPrivate->SoftKeyHeight) , \
                                       (VOID**)&(SoftKbdPrivate->KeyBuffer));
            ASSERT_EFI_ERROR(Status);
       }

#if SOFTKBD_DESIGN_SELECTION == 0
        // Intializing allocated memory with key Border color
        for (Index=0; Index<(SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->SoftKeyHeight);Index++) {
            pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }
#elif SOFTKBD_DESIGN_SELECTION == 1
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                            SoftKbdPrivate->KeyBuffer, 
                                            EfiBltVideoToBltBuffer,
                                            KeyXPosition,
                                            KeyYPosition,
                                            0, 0,
                                            SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX,
                                            SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY, 
                                            0); 
#elif SOFTKBD_DESIGN_SELECTION == 2
        if (SoftKbdData[Count].ScanCode ==0 && SoftKbdData[Count].AsciiCode ==0) { // for Blank Keys
            for (Index=0; Index<(KeyWidth * SoftKbdPrivate->SoftKeyHeight);Index++) {
                pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[Index], &SoftKbdPrivate->UpdatedKeyData.BltBuffer[0], sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
            }
        }
#endif          
        if (PressedKey == FALSE) {

            // Check if blank key
            if (SoftKbdData[Count].ScanCode!=0 || SoftKbdData[Count].AsciiCode!=0) {
#if SOFTKBD_DESIGN_SELECTION == 0
                // Creating background for key
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
                if(CloseKeySupported(SoftKbdPrivate)) {
                    if( SoftKbdData[Count].ScanCode != 0xFE && SoftKbdData[Count].ScanCode != 0xFD ) {
                        for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
                            for (WidthCount = SoftKbdPrivate->SoftKeyWidth, Index = 2; Index < (SoftKbdPrivate->SoftKeyWidth - KEY_BORDER); Index++) {
                                pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                            }
                        }
                    }
                } else {
                    for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
                        for (WidthCount = SoftKbdPrivate->SoftKeyWidth, Index = 2; Index < (SoftKbdPrivate->SoftKeyWidth - KEY_BORDER); Index++) {
                            pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                        }
                    }
                }
#else
                for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
                    for (WidthCount = SoftKbdPrivate->SoftKeyWidth, Index = 2; Index < (SoftKbdPrivate->SoftKeyWidth - KEY_BORDER); Index++) {
                        pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                    }
                }
#endif
#endif
#if SOFTKBD_DESIGN_SELECTION != 0
                          
                if (SoftKbdData[Count].AsciiCode == 0){
#if SOFTKBD_DESIGN_SELECTION == 2
                    if (SoftKbdData[Count].KeyPos.KeyProportion) {
                        UpdateKeyWidth(&SoftKbdPrivate->UpdatedKeyData,KeyWidth , SoftKbdPrivate->KeyBuffer);
                    } else {
                        pBS->CopyMem (SoftKbdPrivate->KeyBuffer,SoftKbdPrivate->UpdatedKeyData.BltBuffer, (KeyWidth * SoftKbdPrivate->SoftKeyHeight) * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                    }
#endif
                    i=0;
                    WidthCount = KeyWidth;
                    HeightCount = ((SoftKbdPrivate->SoftKeyHeight - ARROW_KEY_HEIGHT) / 2);
                    for (; HeightCount < (((SoftKbdPrivate->SoftKeyHeight - ARROW_KEY_HEIGHT) / 2) + ARROW_KEY_HEIGHT); HeightCount++) {
                        Index = ((KeyWidth - ARROW_KEY_WIDTH) / 2);
                        for (; Index < (((KeyWidth - ARROW_KEY_WIDTH) / 2) + ARROW_KEY_WIDTH); Index++) {
                            if (PixelBuffer[i].Red == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Red && 
                                PixelBuffer[i].Green == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Green && 
                                PixelBuffer[i].Blue == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Blue ) {
                                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = PixelBuffer[i].Red;
                                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = PixelBuffer[i].Green;
                                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = PixelBuffer[i].Blue;
                            }
                            i++;
                        }
                    }   
                             
                } else {
                    pBS->CopyMem (SoftKbdPrivate->KeyBuffer, PixelBuffer, (KeyWidth * SoftKbdPrivate->SoftKeyHeight) * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                }
#else    // Copies the old key pixel map to large size key
                    i=CharWidth * 4 + 4;
                    WidthCount = SoftKbdPrivate->SoftKeyWidth;
                    CenterAlignHeight = ((SoftKbdPrivate->SoftKeyHeight - (CharHeight-8))/2)-4;
                    CenterAlignWidth = ((SoftKbdPrivate->SoftKeyWidth - (CharWidth-8))/2)-4;
                    for (HeightCount = (KEY_BORDER * 2) + CenterAlignHeight;
                         HeightCount < ((CharHeight - 4) + CenterAlignHeight);
                         HeightCount++) {
                        for (Index = 4 + CenterAlignWidth;
                            Index < ((CharWidth - 4) + CenterAlignWidth);
                            Index++) {
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = PixelBuffer[i].Red;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = PixelBuffer[i].Green;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = PixelBuffer[i].Blue;
                            i++;
                        }
                        i+= KEY_BORDER * 4;
                    }
#endif
            } // End if Blank Key check
        } // End If (PressedKey == FALSE)
    } // End If (CheckKeyType == FF)


    // Draws the Multi char keys and Arrow keys.
    // If CheckKeyType returns 1,then the key is a multichar key like shift, enter etc
    if (1 == CheckKeyType(SoftKbdData[Count].ScanCode)) {
        if ( SoftKbdData[Count].String[0] == 0 )  return;
        pBS->CopyMem (String, SoftKbdData[Count].String, sizeof(CHAR16)*10);
        
#if SOFTKBD_DESIGN_SELECTION == 0        
        //Increase the keywidth for larger keys.
        if( Count < ((SoftKbdPrivate->KeysInRow * SoftKbdPrivate->NumRows) - 1)) {
            for ( Index = 1; Index <= 5; Index++ ) {
                if ( SoftKbdData[Count].ScanCode == SoftKbdData[Count+Index].ScanCode &&
                    SoftKbdData[Count].AsciiCode == SoftKbdData[Count+Index].AsciiCode ) {
                    KeyWidth += SoftKbdPrivate->SoftKeyWidth;
                }
            }
        }

#endif

        // Allocating buffer for drawing multi char keys
        if (SoftKbdPrivate->KeyBuffer == NULL) {
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                       sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * SoftKbdPrivate->SoftKeyHeight) , \
                                       (VOID**)&(SoftKbdPrivate->KeyBuffer));
            ASSERT_EFI_ERROR(Status);
        }

#if SOFTKBD_DESIGN_SELECTION == 0  

        // If the key size is bigger than previous key, than reallocate buffer as per new size
        if (KeyWidth!=SoftKbdPrivate->SoftKeyWidth) {
#else
        if (KeyWidth != gKeyWidth ) {
#endif
            if (SoftKbdPrivate->KeyBuffer != NULL) {
                pBS->FreePool(SoftKbdPrivate->KeyBuffer);
                SoftKbdPrivate->KeyBuffer = NULL;
            }
                   
            if (SoftKbdPrivate->KeyBuffer == NULL) {
                Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->KeyBuffer));
                ASSERT_EFI_ERROR(Status);
            }   
        }

#if SOFTKBD_DESIGN_SELECTION == 0
        // Intializing allocated memory with key Border color
        for (Index=0; Index<(KeyWidth * SoftKbdPrivate->SoftKeyHeight);Index++) {
            pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }

        // Creating background for key
        for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
            for (WidthCount = KeyWidth, Index = 2; Index < (KeyWidth - KEY_BORDER); Index++) {
                pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
            }
        }
#elif SOFTKBD_DESIGN_SELECTION == 1
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                                        SoftKbdPrivate->KeyBuffer, 
                                                        EfiBltVideoToBltBuffer,
                                                        KeyXPosition,
                                                        KeyYPosition,
                                                        0, 0,
                                                        SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX,
                                                        SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY, 
                                                        0);     
        if (EFI_ERROR(Status)) {
            return;
        }
#else
        if (SoftKbdData[Count].KeyPos.KeyProportion) {
            UpdateKeyWidth(&SoftKbdPrivate->UpdatedKeyData, KeyWidth, SoftKbdPrivate->KeyBuffer);
        } else {
            pBS->CopyMem (SoftKbdPrivate->KeyBuffer,SoftKbdPrivate->UpdatedKeyData.BltBuffer, (KeyWidth * SoftKbdPrivate->SoftKeyHeight) * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }
#endif
        // Obtaininig String Pixel map
        Status = SoftKbdPrivate->HiiFont->StringToImage(SoftKbdPrivate->HiiFont, Flag, String, 
                                                        SoftKbdPrivate->MultiCharStringInfo, 
                                                        &BltA, BltX, BltY, 
                                                        &RowInfo, NULL, NULL); //obtain the dimension in row info
        

        if(EFI_ERROR(Status)) {
            BltA = (EFI_IMAGE_OUTPUT *)NULL;
            RowInfo = (EFI_HII_ROW_INFO *)NULL;
            ASSERT_EFI_ERROR(Status);
            return;
        }
        
        // Freeing the Buffer allocated - Blt->Image.Bitmap, Blt
        if (BltA->Image.Bitmap != NULL) {
            pBS->FreePool(BltA->Image.Bitmap);
            BltA->Image.Bitmap = NULL;
        }
        
        if(BltA != NULL) {
            pBS->FreePool(BltA);
            BltA = NULL;
        }

        // Allocating Memory for BLT to Assign the Dimension Obtained from EFI_HII_ROW_INFO
        BltA = AllocateZeroPool (sizeof (EFI_IMAGE_OUTPUT));
        if (NULL == BltA) {
            Status = EFI_OUT_OF_RESOURCES;
            ASSERT_EFI_ERROR(Status);
            return;
        }
     
        // Allocating Memory for the Blt with the  Dimension Obtained from EFI_HII_ROW_INFO
        BltA->Image.Bitmap = AllocateZeroPool (RowInfo->LineWidth  * RowInfo->LineHeight * sizeof  (EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        if (NULL == BltA->Image.Bitmap) {
            Status = EFI_OUT_OF_RESOURCES;
            ASSERT_EFI_ERROR(Status);
            return;
        }  

        // Assigning the Dimension 
        BltA->Width = (UINT16)RowInfo->LineWidth;
        BltA->Height = (UINT16)RowInfo->LineHeight;
        
        Status = SoftKbdPrivate->HiiFont->StringToImage(SoftKbdPrivate->HiiFont, Flag, String, 
                                                        SoftKbdPrivate->MultiCharStringInfo, 
                                                        &BltA, BltX, BltY, 
                                                        NULL, NULL, NULL); //obtain the dimension in row info
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }

        // Filling the black spots in the string with background color
        for (i=0; i< BltA->Height * BltA->Width; i++) {
            if (BltA->Image.Bitmap[i].Red == 0 && 
                BltA->Image.Bitmap[i].Green == 0 && 
                BltA->Image.Bitmap[i].Blue == 0 ) {
                BltA->Image.Bitmap[i].Red = BackGroundColor.Red; 
                BltA->Image.Bitmap[i].Green = BackGroundColor.Green;
                BltA->Image.Bitmap[i].Blue = BackGroundColor.Blue;
            }
        }

        // Copying the String in the center of the KeyBuffer from pixel map obtained from StringToImage()
        i=0;
        WidthCount = KeyWidth;
        HeightCount = ((SoftKbdPrivate->SoftKeyHeight - BltA->Height) / 2);
        for (; HeightCount < (((SoftKbdPrivate->SoftKeyHeight - BltA->Height) / 2) + BltA->Height); HeightCount++) {
            Index = ((KeyWidth - BltA->Width) / 2);
            for (; Index < (((KeyWidth - BltA->Width) / 2) + BltA->Width); Index++) {
                if (BltA->Image.Bitmap[i].Red == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Red && 
                    BltA->Image.Bitmap[i].Green == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Green && 
                    BltA->Image.Bitmap[i].Blue == SoftKbdPrivate->MultiCharStringInfo->ForegroundColor.Blue ) {
                        SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = BltA->Image.Bitmap[i].Red;
                        SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = BltA->Image.Bitmap[i].Green;
                        SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = BltA->Image.Bitmap[i].Blue;
                }
                i++;
            }
        }
        if ( NULL == BltA ) {
            pBS->FreePool(BltA);
            BltA = NULL;
        }

        switch(SoftKbdData[Count].ScanCode) 
        {
            case 0x1D: //CTRL key
                if (SoftKbdPrivate->CtrlBuffer == NULL && SoftKbdPrivate->CtrlPressBuffer == NULL) {
                    SoftKbdPrivate->CtrlWidth = KeyWidth;

                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->CtrlBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->CtrlPressBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    pBS->CopyMem (SoftKbdPrivate->CtrlBuffer, 
                                  SoftKbdPrivate->KeyBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
    
                    pBS->CopyMem (SoftKbdPrivate->CtrlPressBuffer, 
                                  SoftKbdPrivate->CtrlBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
                    CreateModifierKeys(SoftKbdPrivate->CtrlPressBuffer, KeyWidth, SoftKbdPrivate->SoftKeyHeight);    
                }
    
                break;
    
            case 0x3A: // CAP key
                if (SoftKbdPrivate->CAPBuffer == NULL && SoftKbdPrivate->CAPPressBuffer == NULL) {
                    SoftKbdPrivate->CAPSWidth = KeyWidth;

                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->CAPBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->CAPPressBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    pBS->CopyMem (SoftKbdPrivate->CAPBuffer, 
                                  SoftKbdPrivate->KeyBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
    
                    pBS->CopyMem (SoftKbdPrivate->CAPPressBuffer, 
                                  SoftKbdPrivate->CAPBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);

                    CreateModifierKeys(SoftKbdPrivate->CAPPressBuffer, KeyWidth, SoftKbdPrivate->SoftKeyHeight);
                }

                // IF CAPS LOCK active then draw Highlighted image
                if (SoftKbd->SoftKbdKeyData.KeyState.KeyToggleState & CAPS_LOCK_ACTIVE) {
                    pBS->CopyMem (SoftKbdPrivate->KeyBuffer, 
                                  SoftKbdPrivate->CAPPressBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
                }
                break;
    
            case 0x38: // ALT key
                if (SoftKbdPrivate->AltBuffer == NULL && SoftKbdPrivate->AltPressBuffer == NULL) {
                    SoftKbdPrivate->AltWidth = KeyWidth;

                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->AltBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->AltPressBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    pBS->CopyMem (SoftKbdPrivate->AltBuffer, 
                                  SoftKbdPrivate->KeyBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
    
                    pBS->CopyMem (SoftKbdPrivate->AltPressBuffer, 
                                  SoftKbdPrivate->AltBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);

                    CreateModifierKeys(SoftKbdPrivate->AltPressBuffer, KeyWidth, SoftKbdPrivate->SoftKeyHeight);
                }
                break;
#if BITLOCKER_SOFTKBD_SUPPORT    
             case 0x5B: //Windows key
                if (SoftKbdPrivate->WindowsBuffer == NULL && SoftKbdPrivate->WindowsPressBuffer == NULL) {
                    SoftKbdPrivate->WindowsWidth = KeyWidth;

                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->WindowsBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->WindowsPressBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    pBS->CopyMem (SoftKbdPrivate->WindowsBuffer, 
                                  SoftKbdPrivate->KeyBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
    
                    pBS->CopyMem (SoftKbdPrivate->WindowsPressBuffer, 
                                  SoftKbdPrivate->WindowsBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
                    CreateModifierKeys(SoftKbdPrivate->WindowsPressBuffer, KeyWidth, SoftKbdPrivate->SoftKeyHeight);    
                }
                break;
#endif
            case 0x2A: // SHIFT key
                if (SoftKbdPrivate->ShiftBuffer == NULL && SoftKbdPrivate->ShiftPressBuffer == NULL) {
                    SoftKbdPrivate->ShiftWidth = KeyWidth;

                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->ShiftBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    Status = pBS->AllocatePool(EfiBootServicesData, \
                                           sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (KeyWidth * 
                                           SoftKbdPrivate->SoftKeyHeight) , \
                                           (VOID**)&(SoftKbdPrivate->ShiftPressBuffer));

                    ASSERT_EFI_ERROR (Status);
    
                    pBS->CopyMem (SoftKbdPrivate->ShiftBuffer, 
                                  SoftKbdPrivate->KeyBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);
    
                    pBS->CopyMem (SoftKbdPrivate->ShiftPressBuffer, 
                                  SoftKbdPrivate->ShiftBuffer, 
                                  sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * 
                                  KeyWidth *
                                  SoftKbdPrivate->SoftKeyHeight);

                    CreateModifierKeys(SoftKbdPrivate->ShiftPressBuffer, KeyWidth, SoftKbdPrivate->SoftKeyHeight);
                }
                break;
        }
    }
#if SOFTKBD_DESIGN_SELECTION != 0
    gKeyWidth = KeyWidth;
#endif

#if SOFTKBD_DESIGN_SELECTION == 2
    SoftKbdData[Count].KeyPos.KeyStartX = KeyXPosition;
    SoftKbdData[Count].KeyPos.KeyStartY = KeyYPosition;
    SoftKbdData[Count].KeyPos.KeyEndX = KeyXPosition + KeyWidth;
    SoftKbdData[Count].KeyPos.KeyEndY = KeyYPosition + SoftKbdPrivate->SoftKeyHeight;
#endif    

    // Drawing the Key
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->KeyBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       KeyXPosition,
                                       KeyYPosition, KeyWidth,
                                       SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return;
    }                                       

    // Update the key buffer to SoftKbdBuffer
    PutImageInBuffer(SoftKbdPrivate,
                     KeyXPosition, \
                     KeyYPosition, \
                     KeyWidth, SoftKbdPrivate->SoftKeyHeight, \
                     SoftKbdPrivate->KeyBuffer);

    return;

#else  // Below code part will be executed in case of DYNAMIC_ALPHABET_KEY = 0

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    
    // Allocating Buffer for key size as per Sdl token
    if (SoftKbdPrivate->KeyBuffer == NULL) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->SoftKeyHeight) , \
                                   (VOID **)&(SoftKbdPrivate->KeyBuffer));
    }

    // Update the Char width and height for valid unicode char
    if (SoftKbdData[Count].AsciiCode != 0) {
        CharWidth  = SoftKbdPrivate->CharWidth;
        CharHeight = SoftKbdPrivate->CharHeight;
    }
    // Intializing allocated memory with key Border color
    for (Index=0; Index<(SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->SoftKeyHeight);Index++) {
        pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
    }

    // Allocating buffer for Enter key
    if (SoftKbdPrivate->ENTKeyBuffer == NULL) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->SoftKeyHeight * 2) , \
                                   (VOID **)&(SoftKbdPrivate->ENTKeyBuffer));

        // Initializing allocated memory with key Border color
        for (Index=0; Index<(SoftKbdPrivate->SoftKeyWidth * SoftKbdPrivate->SoftKeyHeight * 2);Index++) {
            pBS->CopyMem (&SoftKbdPrivate->ENTKeyBuffer[Index], &BorderColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
        }

        // Filling ENTKeyBuffer with background color
        for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
            for (WidthCount = SoftKbdPrivate->SoftKeyWidth * 2, Index = 2; Index < ((SoftKbdPrivate->SoftKeyWidth * 2) - KEY_BORDER); Index++) {
                pBS->CopyMem (&SoftKbdPrivate->ENTKeyBuffer[HeightCount*WidthCount+Index], \
                              &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
            }
        }
    
        // Writing BigENTKey pixel map to ENTKeyBuffer
        i=0;
        WidthCount = SoftKbdPrivate->SoftKeyWidth * 2;
        CenterAlignHeight = ((SoftKbdPrivate->SoftKeyHeight - (CharHeight-8))/2)-4;
        CenterAlignWidth = ((SoftKbdPrivate->SoftKeyWidth*2 - (CharWidth*2-8))/2)-4;
        for (HeightCount = KEY_BORDER * 2 + CenterAlignHeight;
             HeightCount < ((CharHeight - 4) + CenterAlignHeight);
             HeightCount++) {
            for (Index = 4 + CenterAlignWidth;
                 Index < (((CharWidth - 4) * 2) + 4 + CenterAlignWidth);
                 Index++) {
                SoftKbdPrivate->ENTKeyBuffer[HeightCount*WidthCount+Index].Red = BigENTKey[i].Red;
                SoftKbdPrivate->ENTKeyBuffer[HeightCount*WidthCount+Index].Green = BigENTKey[i].Green;
                SoftKbdPrivate->ENTKeyBuffer[HeightCount*WidthCount+Index].Blue = BigENTKey[i].Blue;
                i++;
            }
        }
    }

    // Handling enter key, if Big Enter key has to be drawn.
    if ((SoftKbdData[Count].ScanCode == 0x1C) && \
        (SoftKbdData[Count+1].ScanCode == 0x1C || \
        SoftKbdData[Count-1].ScanCode == 0x1C)) {
        if (SoftKbdPrivate->EntKeyIndex == 1) {
            Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                               SoftKbdPrivate->ENTKeyBuffer,
                                               EfiBltBufferToVideo,0,0,
                                               KeyXPosition,
                                               KeyYPosition, SoftKbdPrivate->SoftKeyWidth * 2,
                                               SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
            ASSERT_EFI_ERROR(Status);
            // Update the Enter key buffer to SoftKbdBuffer
            PutImageInBuffer(SoftKbdPrivate,
                             KeyXPosition, \
                             KeyYPosition, \
                             SoftKbdPrivate->SoftKeyWidth * 2, SoftKbdPrivate->SoftKeyHeight, \
                             SoftKbdPrivate->ENTKeyBuffer);        
            SoftKbdPrivate->EntKeyIndex = 2;
            return;
        } else if (SoftKbdPrivate->EntKeyIndex == 2) {
            return;
        } 
    }    

    if (PressedKey == FALSE) {
        // Check if blank key
        if (SoftKbdData[Count].ScanCode!=0 || SoftKbdData[Count].AsciiCode!=0) {
            // Creating background for key
            for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
                for (WidthCount = SoftKbdPrivate->SoftKeyWidth, Index = 2; Index < (SoftKbdPrivate->SoftKeyWidth - KEY_BORDER); Index++) {
                    pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &BackGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
                }
            }  
            // Copies the old key pixel map to large size key
            i=CharWidth * 4 + 4;
            WidthCount = SoftKbdPrivate->SoftKeyWidth;
            CenterAlignHeight = ((SoftKbdPrivate->SoftKeyHeight - (CharHeight-8))/2)-4;
            CenterAlignWidth = ((SoftKbdPrivate->SoftKeyWidth - (CharWidth-8))/2)-4;
            for (HeightCount = (KEY_BORDER * 2) + CenterAlignHeight;
                 HeightCount < ((CharHeight - 4) + CenterAlignHeight);
                 HeightCount++) {
                for (Index = 4 + CenterAlignWidth;
                     Index < ((CharWidth - 4) + CenterAlignWidth);
                     Index++) {
                    SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = PixelBuffer[i].Red;
                    SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = PixelBuffer[i].Green;
                    SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = PixelBuffer[i].Blue;
                    i++;
                }
                i += KEY_BORDER * 4;
            }

            // Space bar and Backspace key occupies 2 and 3 keys space which
            // a border check after creating bigger key buffer
            if (SoftKbdData[Count].ScanCode == 0x0E || SoftKbdData[Count].ScanCode == 0x39) {
                // Border check. some keys does not have borders so handle it
                // after merging. If it matches with key color then there is no
                // border.

                // Check for right border 
                if (PixelBuffer[(CharWidth * 5) - KEY_BORDER].Blue == BackGroundColor.Blue && 
                    PixelBuffer[(CharWidth * 5) - KEY_BORDER].Green == BackGroundColor.Green &&
                    PixelBuffer[(CharWidth * 5) - KEY_BORDER].Red == BackGroundColor.Red) {

                    WidthCount = SoftKbdPrivate->SoftKeyWidth;
                    for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - KEY_BORDER); HeightCount++ ) {
                        for (Index = SoftKbdPrivate->SoftKeyWidth - KEY_BORDER; Index <SoftKbdPrivate->SoftKeyWidth; Index++) {
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = BackGroundColor.Red;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = BackGroundColor.Green;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = BackGroundColor.Blue;
                        }
                    }
                }

                // Check for left border 
                if (PixelBuffer[(CharWidth * 4)].Blue == BackGroundColor.Blue && 
                    PixelBuffer[(CharWidth * 4)].Green == BackGroundColor.Green &&
                    PixelBuffer[(CharWidth * 4)].Red == BackGroundColor.Red) {
            
                    WidthCount = SoftKbdPrivate->SoftKeyWidth;
                    for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - KEY_BORDER); HeightCount++ ) {
                        for (Index = 0; Index < KEY_BORDER; Index++) {
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = BackGroundColor.Red;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = BackGroundColor.Green;
                            SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = BackGroundColor.Blue;
                        }
                    }
                }
            }
        }
    } else {

        // Creating background for Pressed Key
        for (HeightCount = KEY_BORDER; HeightCount < (SoftKbdPrivate->SoftKeyHeight - 2); HeightCount++ ) {
            for (WidthCount = SoftKbdPrivate->SoftKeyWidth, Index = 2; Index < (SoftKbdPrivate->SoftKeyWidth - KEY_BORDER); Index++) {
                pBS->CopyMem (&SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index], &ForeGroundColor, sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL));
            }
        }

        // Copies the old key pixel map to large size key with pressed key background color
        i=CharWidth * 4 + 4;
        CenterAlignHeight = ((SoftKbdPrivate->SoftKeyHeight - (CharHeight-8))/2)-4;
        CenterAlignWidth = ((SoftKbdPrivate->SoftKeyWidth - (CharWidth-8))/2)-4;
        WidthCount = SoftKbdPrivate->SoftKeyWidth;
        for (HeightCount = KEY_BORDER * 2 + CenterAlignHeight; 
             HeightCount < ((CharHeight - 4) + CenterAlignHeight);
             HeightCount++) {
            for (Index = 4 + CenterAlignWidth; 
                 Index < ((CharWidth - 4) + CenterAlignWidth); 
                 Index++) {
                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Red = PixelBuffer[i].Red;
                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Green = PixelBuffer[i].Green;
                SoftKbdPrivate->KeyBuffer[HeightCount*WidthCount+Index].Blue = PixelBuffer[i].Blue;
                i++;
            }
            i += KEY_BORDER * 4;
        }
    }

    // Drawing the Key
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       SoftKbdPrivate->KeyBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       KeyXPosition,
                                       KeyYPosition, SoftKbdPrivate->SoftKeyWidth,
                                       SoftKbdPrivate->SoftKeyHeight, (UINTN)NULL);
    ASSERT_EFI_ERROR(Status);

    // Update the key buffer to SoftKbdBuffer
    PutImageInBuffer(SoftKbdPrivate,
                    KeyXPosition, \
                    KeyYPosition, \
                    SoftKbdPrivate->SoftKeyWidth, SoftKbdPrivate->SoftKeyHeight, \
                    SoftKbdPrivate->KeyBuffer);
#endif
}

#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
/**@internal
    This Function checks the TSE_POST_STATUS and BitLockerSoftKbdCalled
    to return True if close key support is required else returns false

    @param SoftKbdPrivate - Pointer to Softkbd private structure

    @retval TRUE - Close key required
    @retval FALSE - Close key not required
          
    @retval VOID
   @endinternal
**/
BOOLEAN 
CloseKeySupported (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate )
{
#if SETUP_CLOSE_KEY
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
#endif
#if ((BITLOCKER_CLOSE_KEY==1) && (SETUP_CLOSE_KEY==0))
    if (SoftKbdPrivate->BitLockerSoftKbdCalled) {
#elif ((BITLOCKER_CLOSE_KEY==0) && (SETUP_CLOSE_KEY==1))
    if ((gTsePostStatus == TSE_POST_STATUS_IN_TSE) || (gTsePostStatus == TSE_POST_STATUS_ENTERING_TSE) ) {
#elif((SETUP_CLOSE_KEY==1) && (BITLOCKER_CLOSE_KEY==1))
    if((gTsePostStatus == TSE_POST_STATUS_IN_TSE ) || (gTsePostStatus == TSE_POST_STATUS_ENTERING_TSE) || (SoftKbdPrivate->BitLockerSoftKbdCalled)) {
#endif
        return TRUE;
    } else {
        return FALSE;
    }
}
#endif

/**@internal
    This Function checks the TSE_POST_STATUS and calls 
    InitializeSoftKbdBuffers() and FreeSoftKbdBuffers() function to
    Initialize and free softkbd buffers according to the value of 
    TSE_POST_STATUS

    @param SoftKbdPrivate 

    @retval 
        SoftKeyWidth and SoftKeyHeight
       
    @retval VOID
    @endinternal
**/
VOID UpdateSoftKbdData(
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate )
{
#if UPDATE_SOFTKBD_SIZE_DYNAMIC || SOFTKBD_DESIGN_SELECTION == 2
    // Updating SoftKbd KeyWidth and KeyHeight depending upon current screen resolution
    if ( (SoftKbdPrivate->FirstHorizontalResolution !=
          SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution) ||
          (SoftKbdPrivate->FirstVerticalResolution != 
            SoftKbdPrivate->gGop->Mode->Info->VerticalResolution) ) {
            SoftKbdPrivate->FirstHorizontalResolution =
                     SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
            SoftKbdPrivate->FirstVerticalResolution   = 
                     SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
            FreeSoftKbdBuffers(SoftKbdPrivate);
#if SOFTKBD_DESIGN_SELECTION == 0            
            SoftKbdPrivate->SoftKeyWidth  = SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution / (SoftKbdPrivate->KeysInRow * 2) ;
            SoftKbdPrivate->SoftKeyHeight = SoftKbdPrivate->gGop->Mode->Info->VerticalResolution / (SoftKbdPrivate->NumRows * 3);
#elif SOFTKBD_DESIGN_SELECTION == 2
            //Update the key buffers based on screen resolution
            UpdateKeySizeBasedOnResolution(SoftKbdPrivate,&SoftKbdPrivate->UpdatedKeyData);
            SoftKbdPrivate->SoftKbdResWidth =  SoftKbdPrivate->KeysInRow *SoftKbdPrivate->UpdatedKeyData.ImageWidth;    
            SoftKbdPrivate->SoftKbdResHeight = SoftKbdPrivate->NumRows * SoftKbdPrivate->UpdatedKeyData.ImageHeight;
#endif
            InitializeSoftKbdBuffers(SoftKbdPrivate, SoftKbdPrivate->SoftKeyWidth, SoftKbdPrivate->SoftKeyHeight);
    }
#else
    UINTN                               KeyWidth;
    UINTN                               KeyHeight;

    // Calling GetPostStatus() to check current TSE_POST_STATUS
    gTsePostStatus = pAmiPostMgr->GetPostStatus();

    // Updating the SoftKbd KeyWidth and KeyHeight depending upon the gTsePostStatus value
    if (gTsePostStatus == TSE_POST_STATUS_IN_TSE ) {
#if DYNAMIC_ALPHABET_KEY == 1   
       // Clear StringInfo if the font size varies for Setup. New Fontsize will be updated in SoftKbdActivate.
        if (SoftKbdPrivate->StringInfo) {
            if(SoftKbdPrivate->StringInfo->FontInfo.FontSize != FONT_SIZE_SETUP) {
                pBS->FreePool(SoftKbdPrivate->StringInfo);
                SoftKbdPrivate->StringInfo = NULL;
            }   
        }
        
        if (SoftKbdPrivate->MultiCharStringInfo) {
            if(SoftKbdPrivate->MultiCharStringInfo->FontInfo.FontSize != FONT_SIZE_SETUP) {
                pBS->FreePool(SoftKbdPrivate->MultiCharStringInfo);
                SoftKbdPrivate->MultiCharStringInfo = NULL;
            }  
        }
#endif
        KeyWidth  = SOFTKBD_KEY_WIDTH;
        KeyHeight = SOFTKBD_KEY_HEIGHT;
#if SOFTKBD_DESIGN_SELECTION == 0
        if (KeyWidth != SoftKbdPrivate->SoftKeyWidth || 
            KeyHeight != SoftKbdPrivate->SoftKeyHeight) {
            FreeSoftKbdBuffers(SoftKbdPrivate);
            InitializeSoftKbdBuffers(SoftKbdPrivate, KeyWidth, KeyHeight);
        }         
        SoftKbdPrivate->SoftKeyWidth  = KeyWidth;
        SoftKbdPrivate->SoftKeyHeight = KeyHeight;
#endif
    }
#endif
    return;
}

/**@internal
    This Function Initializes the softkbd buffers, and also initilizes
    the SoftKbdPrivate data members
        
    @param SoftKbdPrivate  Pointer to SOFT_KBD_PRIVATE structure
    @param KeyWidth        Width of individual key
    @param KeyHeight       Height of individual key

    @retval 
        Initializes Softkbd Private structure data members
          
    @retval VOID
    @endinternal
**/
VOID
InitializeSoftKbdBuffers (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate,
    IN UINTN                KeyWidth,
    IN UINTN                KeyHeight )
{
    EFI_STATUS          Status;
    UINTN               BufferSize;
#if SOFTKBD_DESIGN_SELECTION == 0  
#if DYNAMIC_ALPHABET_KEY
    UINT8               Index = 0;

    if( NULL == SoftKbdPrivate->SimpleTxtOut ) {
        return;
    }
    
    if (gTsePostStatus == TSE_POST_STATUS_IN_TSE ) {
        SoftKbdPrivate->CharWidth = SOFTKBD_KEY_WIDTH;
        SoftKbdPrivate->CharHeight = SOFTKBD_KEY_HEIGHT;
    } else {
        SoftKbdPrivate->CharWidth = SOFTKBD_KEY_WIDTH_POST;
        SoftKbdPrivate->CharHeight = SOFTKBD_KEY_HEIGHT_POST;
    }
#else
    SoftKbdPrivate->CharWidth = SOFTKBD_CHAR_WIDTH;
    SoftKbdPrivate->CharHeight = SOFTKBD_CHAR_HEIGHT;
#endif

    //Softkeyboard Length and Width resolution
    SoftKbdPrivate->SoftKbdResWidth = KeyWidth * SoftKbdPrivate->KeysInRow;
    SoftKbdPrivate->SoftKbdResHeight = KeyHeight * SoftKbdPrivate->NumRows;
#endif
    // Allocate Screen Buffers
    BufferSize = sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * SoftKbdPrivate->SoftKbdResWidth \
                                       * SoftKbdPrivate->SoftKbdResHeight;
    if (SoftKbdPrivate->OldBltBuffer == NULL) {
        // Buffer to save OLD screen
        Status = pBS->AllocatePool(EfiBootServicesData, \
                               BufferSize, \
                               (VOID**)&(SoftKbdPrivate->OldBltBuffer));
        ASSERT_EFI_ERROR(Status);
    }

    if (SoftKbdPrivate->CurrentBltBuffer == NULL) {
        // Buffer to save the CURRENT screen
        Status = pBS->AllocatePool(EfiBootServicesData, \
                           BufferSize, \
                           (VOID**)&(SoftKbdPrivate->CurrentBltBuffer));
        ASSERT_EFI_ERROR(Status);
    }

    if (SoftKbdPrivate->SoftKbdBuffer == NULL) {
        // Buffer to save the SOFTKBD LAYOUT
        Status = pBS->AllocatePool(EfiBootServicesData, \
                               BufferSize, \
                               (VOID**)&(SoftKbdPrivate->SoftKbdBuffer));
        ASSERT_EFI_ERROR(Status);

    }
#if SOFTKBD_DESIGN_SELECTION == 0 
    if (SoftKbdData == NULL) {
#if BITLOCKER_CLOSE_KEY || SETUP_CLOSE_KEY
        if(CloseKeySupported(SoftKbdPrivate)) {
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                         sizeof(gSoftKbdData ), \
                                         (VOID**)&SoftKbdData);
            ASSERT_EFI_ERROR(Status);
            pBS->CopyMem(SoftKbdData, gSoftKbdData, sizeof(gSoftKbdData) );
        }else{
            Status = pBS->AllocatePool(EfiBootServicesData, \
                                         sizeof(gSoftKbdData)-(sizeof(SOFT_KBD_DATA) * SoftKbdPrivate->KeysInRow), \
                                         (VOID**)&SoftKbdData);
            ASSERT_EFI_ERROR(Status);
            pBS->CopyMem(SoftKbdData, &gSoftKbdData[SoftKbdPrivate->KeysInRow], 
                           sizeof(gSoftKbdData)-(sizeof(SOFT_KBD_DATA) * SoftKbdPrivate->KeysInRow));
        }
#else
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                     sizeof(gSoftKbdData ), \
                                     (VOID**)&SoftKbdData);
        ASSERT_EFI_ERROR(Status);
        pBS->CopyMem(SoftKbdData, gSoftKbdData, sizeof(gSoftKbdData));
#endif
    }
#if DYNAMIC_ALPHABET_KEY

    // Allocating memory for AlphabetKeys Buffer
    for ( Index = 0; Index < NUM_OF_ALPHABET_KEYS; Index++) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->AlphabetKeys[Index].UCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);

        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->AlphabetKeys[Index].LCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);
#if DISPLAY_ALT_SPECIAL_CHAR       
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                    (VOID**)&SoftKbdPrivate->AlphabetKeys[Index].ALTKeyPixelMap);
        ASSERT_EFI_ERROR(Status);
#endif
    }
    // Allocating memory for Specialkeys Buffer    
    for ( Index = 0; Index < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); Index++) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[Index].UCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);

        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[Index].LCKeyPixelMap);
        ASSERT_EFI_ERROR(Status);        
#if DISPLAY_ALT_SPECIAL_CHAR         
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                   sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (SoftKbdPrivate->CharWidth * SoftKbdPrivate->CharHeight) , \
                                   (VOID**)&SoftKbdPrivate->SpecialKeys[Index].ALTKeyPixelMap);
        ASSERT_EFI_ERROR(Status);
#endif
    }
#endif
#endif    
    // QueryMode will return current screen mode
    Status = SoftKbdPrivate->SimpleTxtOut->QueryMode( SoftKbdPrivate->SimpleTxtOut, 
                                                  SoftKbdPrivate->SimpleTxtOut->Mode->Mode, 
                                                  &SoftKbdPrivate->MaxColumns, 
                                                  &SoftKbdPrivate->MaxRows );
    ASSERT_EFI_ERROR(Status);

    // Initializing SoftKbd variables
    SoftKbdPrivate->HorizontalResolution = 
               SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution;
    SoftKbdPrivate->VerticalResolution = 
               SoftKbdPrivate->gGop->Mode->Info->VerticalResolution;
    
    if (!SoftKbdPrivate->GOPUpdated) {
        SoftKbdPrivate->DisplayStartX = (SoftKbdPrivate->HorizontalResolution -
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH)) / 2;
        SoftKbdPrivate->DisplayStartY = (SoftKbdPrivate->VerticalResolution - 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT)) / 2;

        SoftKbdPrivate->DisplayEndX = SoftKbdPrivate->DisplayStartX + 
                                    (SoftKbdPrivate->MaxColumns*GLYPH_WIDTH);
        SoftKbdPrivate->DisplayEndY =  SoftKbdPrivate->DisplayStartY + 
                                    (SoftKbdPrivate->MaxRows*GLYPH_HEIGHT);

    } else {
        //Update to full screen resolution for AMIGSE setup.
        SoftKbdPrivate->DisplayStartX = 0;
        SoftKbdPrivate->DisplayStartY = 0;
        SoftKbdPrivate->DisplayEndX = SoftKbdPrivate->HorizontalResolution;
        SoftKbdPrivate->DisplayEndY = SoftKbdPrivate->VerticalResolution;
    }

    SoftKbdPrivate->SoftKbdResStartX = ((SoftKbdPrivate->DisplayStartX + SoftKbdPrivate->DisplayEndX)/2) -
                                       ((SoftKbdPrivate->KeysInRow * KeyWidth)/2);

    SoftKbdPrivate->SoftKbdResStartY = SoftKbdPrivate->DisplayEndY - 
                                       ((SoftKbdPrivate->NumRows * KeyHeight) + (2 * GLYPH_HEIGHT));

    SoftKbdPrivate->DefaultResStartX = SoftKbdPrivate->SoftKbdResStartX;
    SoftKbdPrivate->DefaultResStartY = SoftKbdPrivate->SoftKbdResStartY;
 
    return;
}

/**@internal
    Function to free the individual key buffer such as ALT,CAPS and Shift 

    @param SoftKbdPrivate  Pointer to SOFT_KBD_PRIVATE structure
   
    @retval VOID

   @endinternal
**/
VOID
FreeKeyBuffer (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate 
) {
    
#if DYNAMIC_ALPHABET_KEY
    UINT8               Index;
#endif
    
#if DYNAMIC_ALPHABET_KEY
    if (SoftKbdPrivate->CtrlBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->CtrlBuffer);
        SoftKbdPrivate->CtrlBuffer = NULL;
    }
    if (SoftKbdPrivate->CtrlPressBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->CtrlPressBuffer);
        SoftKbdPrivate->CtrlPressBuffer = NULL;
    }
    if (SoftKbdPrivate->CAPBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->CAPBuffer);
        SoftKbdPrivate->CAPBuffer = NULL;
    }
    if (SoftKbdPrivate->CAPPressBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->CAPPressBuffer);
        SoftKbdPrivate->CAPPressBuffer = NULL;
    }
    if (SoftKbdPrivate->AltBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->AltBuffer);
        SoftKbdPrivate->AltBuffer = NULL;
    }
    if (SoftKbdPrivate->AltPressBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->AltPressBuffer);
        SoftKbdPrivate->AltPressBuffer = NULL;
    }
    if (SoftKbdPrivate->ShiftBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->ShiftBuffer);
        SoftKbdPrivate->ShiftBuffer = NULL;
    }
    if (SoftKbdPrivate->ShiftPressBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->ShiftPressBuffer);
        SoftKbdPrivate->ShiftPressBuffer = NULL;
    }
#if BITLOCKER_SOFTKBD_SUPPORT    
    if (SoftKbdPrivate->WindowsBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->WindowsBuffer);
        SoftKbdPrivate->WindowsBuffer = NULL;
    }
    if (SoftKbdPrivate->WindowsPressBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->WindowsPressBuffer);
        SoftKbdPrivate->WindowsPressBuffer = NULL;
    }
#endif
    if (SoftKbdPrivate->AlphabetKeys[0].UCKeyPixelMap != NULL) {
        for (Index = 0; Index < NUM_OF_ALPHABET_KEYS; Index++) {
            if (SoftKbdPrivate->AlphabetKeys[Index].UCKeyPixelMap != NULL) {
                pBS->FreePool(SoftKbdPrivate->AlphabetKeys[Index].UCKeyPixelMap);
                SoftKbdPrivate->AlphabetKeys[Index].UCKeyPixelMap = NULL;
            }
            if (SoftKbdPrivate->AlphabetKeys[Index].LCKeyPixelMap != NULL) {
                pBS->FreePool(SoftKbdPrivate->AlphabetKeys[Index].LCKeyPixelMap);
                SoftKbdPrivate->AlphabetKeys[Index].LCKeyPixelMap = NULL;
            }
#if DISPLAY_ALT_SPECIAL_CHAR 
            if (SoftKbdPrivate->AlphabetKeys[Index].ALTKeyPixelMap != NULL) {
                  pBS->FreePool(SoftKbdPrivate->AlphabetKeys[Index].ALTKeyPixelMap);
                  SoftKbdPrivate->AlphabetKeys[Index].ALTKeyPixelMap = NULL;
            }
#endif
        }
    }

    if (SoftKbdPrivate->SpecialKeys[0].UCKeyPixelMap != NULL) {
        for (Index = 0; Index < (sizeof(gSymbolCharacter)/sizeof(SYMBOL_CHARACTERS)); Index++) {
            if (SoftKbdPrivate->SpecialKeys[Index].UCKeyPixelMap != NULL) {
                pBS->FreePool(SoftKbdPrivate->SpecialKeys[Index].UCKeyPixelMap);
                SoftKbdPrivate->SpecialKeys[Index].UCKeyPixelMap = NULL;
            }
            if (SoftKbdPrivate->SpecialKeys[Index].LCKeyPixelMap != NULL) {
                pBS->FreePool(SoftKbdPrivate->SpecialKeys[Index].LCKeyPixelMap);
                SoftKbdPrivate->SpecialKeys[Index].LCKeyPixelMap = NULL;
            }
#if DISPLAY_ALT_SPECIAL_CHAR 
            if (SoftKbdPrivate->SpecialKeys[Index].ALTKeyPixelMap != NULL) {
                pBS->FreePool(SoftKbdPrivate->SpecialKeys[Index].ALTKeyPixelMap);
                SoftKbdPrivate->SpecialKeys[Index].ALTKeyPixelMap = NULL;
            }
#endif
        }
    }
#endif
}
/**@internal
    This Function free's the softkbd image buffers

    @param SoftKbdPrivate Pointer to SOFT_KBD_PRIVATE structure
          
    @retval VOID

   @endinternal
**/
VOID
FreeSoftKbdBuffers (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate )
{

    // Freeing SoftKbd Buffers
#if SOFTKBD_DESIGN_SELECTION != 2
    if (SoftKbdData != NULL) {
        pBS->FreePool(SoftKbdData);
        SoftKbdData = NULL;
    }
#endif
    if (SoftKbdPrivate->OldBltBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->OldBltBuffer);
        SoftKbdPrivate->OldBltBuffer = NULL;
    }
    if (SoftKbdPrivate->CurrentBltBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->CurrentBltBuffer);
        SoftKbdPrivate->CurrentBltBuffer = NULL;
    }
    if (SoftKbdPrivate->SoftKbdBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->SoftKbdBuffer);
        SoftKbdPrivate->SoftKbdBuffer = NULL;
    }
    if (SoftKbdPrivate->KeyBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->KeyBuffer);
        SoftKbdPrivate->KeyBuffer = NULL;
    }
    
    FreeKeyBuffer (SoftKbdPrivate);
#if DYNAMIC_ALPHABET_KEY
    if (SoftKbdPrivate->StringInfo != NULL) {
        pBS->FreePool(SoftKbdPrivate->StringInfo);
        SoftKbdPrivate->StringInfo = NULL;
    }   
    
    if (SoftKbdPrivate->MultiCharStringInfo != NULL) {
        pBS->FreePool(SoftKbdPrivate->MultiCharStringInfo);
        SoftKbdPrivate->MultiCharStringInfo = NULL;
    }   
#else
    if (SoftKbdPrivate->ENTKeyBuffer != NULL) {
        pBS->FreePool(SoftKbdPrivate->ENTKeyBuffer);
        SoftKbdPrivate->ENTKeyBuffer = NULL;
    }
#endif
    return;
}

/**@internal
    This Function changes key color when it is pressed and released.
    It draws the updated buffer on screen.
         
    @param SoftKbdPrivate Pointer to SOFT_KBD_PRIVATE structure
    @param KeyX - Key X position
    @param KeyY - Key Y position
    @param KeyWidth - Key width
    @param KeyHeight - Key height 
    @param PressKey 0 - Handles key press
                    1 - Handles key release         

    @retval VOID
    @endinternal
**/

VOID 
HandleKeyPressRelease (
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate, 
    IN UINTN                KeyX,
    IN UINTN                KeyY,
    IN UINTN                KeyWidth,
    IN UINTN                KeyHeight,
    IN BOOLEAN              PressKey )
{
    EFI_STATUS Status;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL BgColor = C;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL KeyPressColor = K;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL FontColor = M;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL *KeyBuffer = NULL;

#if SOFTKBD_DESIGN_SELECTION == 0
    UINTN Row,Column;

#endif    
    UINT8         Count = 0;
    UINTN         Index = 0;

    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }

    // Validate input x,y is within SoftKbd Layout
    if (KeyX >= SoftKbdPrivate->SoftKbdResStartX + SoftKbdPrivate->SoftKbdResWidth || 
        KeyX < SoftKbdPrivate->SoftKbdResStartX ||
        KeyY >= SoftKbdPrivate->SoftKbdResStartY + SoftKbdPrivate->SoftKbdResHeight ||
        KeyY < SoftKbdPrivate->SoftKbdResStartY ) {
        return;
    }
#if SOFTKBD_DESIGN_SELECTION == 1
    //Get the co-ordinates wrt the keyboard start X,Y CoOrdinate
    KeyX -= SoftKbdPrivate->SoftKbdResStartX;
    KeyY -= SoftKbdPrivate->SoftKbdResStartY;
#endif
#if SOFTKBD_DESIGN_SELECTION != 0
    while (!((SoftKbdData[Count].AsciiCode == 0xFF) && (SoftKbdData[Count].EfiKey == 0xFF))){
        if (KeyX >= SoftKbdData[Count].KeyPos.KeyStartX &&
                KeyX < SoftKbdData[Count].KeyPos.KeyEndX ) {  
            if (KeyY >= SoftKbdData[Count].KeyPos.KeyStartY && 
                    KeyY < SoftKbdData[Count].KeyPos.KeyEndY){

#if SOFTKBD_DESIGN_SELECTION == 1
                KeyX = SoftKbdPrivate->SoftKbdResStartX + SoftKbdData[Count].KeyPos.KeyStartX;
                KeyY = SoftKbdPrivate->SoftKbdResStartY + SoftKbdData[Count].KeyPos.KeyStartY;
#endif
                break;
            }
       }
       Count++;
    }
#else
    


    // Calculate Key row, column and count in layout to handle bigger keys
    Row = (SoftKbdPrivate->PressStartX - SoftKbdPrivate->SoftKbdResStartX) /SoftKbdPrivate->SoftKeyWidth;
    Column = (SoftKbdPrivate->PressStartY - SoftKbdPrivate->SoftKbdResStartY) / SoftKbdPrivate->SoftKeyHeight;

    Count = (UINT8)((Column*SoftKbdPrivate->KeysInRow)+Row);
#endif
    // Do not process blank key press/release
    if (SoftKbdData[Count].ScanCode == 0 && SoftKbdData[Count].AsciiCode == 0) {
        return;
    }

    // Do not process CAP,SHIFT,ALT,CTRL key press/release as events will handle it.
    if (SoftKbdData[Count].ScanCode == 0x3A || // CAP
        SoftKbdData[Count].ScanCode == 0x2A || // SHIFT
        SoftKbdData[Count].ScanCode == 0x1D || // CTRL
        SoftKbdData[Count].ScanCode == 0x38  // ALT
#if BITLOCKER_SOFTKBD_SUPPORT    
         || SoftKbdData[Count].ScanCode == 0x5B 
#endif
        ) { 
        return;
    }
#if SOFTKBD_DESIGN_SELECTION != 0
    KeyWidth = SoftKbdData[Count].KeyPos.KeyEndX - SoftKbdData[Count].KeyPos.KeyStartX;
    KeyHeight = SoftKbdData[Count].KeyPos.KeyEndY - SoftKbdData[Count].KeyPos.KeyStartY;
#else
    // Increase KeyWidth for bigger keys
    if ( SoftKbdData[Count].ScanCode == 0x39 || 
         SoftKbdData[Count].ScanCode == 0x0E ||
         SoftKbdData[Count].ScanCode == 0x1C ) {
        for ( Index = 1; Index < 5; Index++ ) {
            if ( SoftKbdData[Count].ScanCode == SoftKbdData[Count-Index].ScanCode && 
                 SoftKbdData[Count].AsciiCode == SoftKbdData[Count-Index].AsciiCode ) {
                KeyX -= SoftKbdPrivate->SoftKeyWidth;
                KeyWidth += SoftKbdPrivate->SoftKeyWidth;
            }
            if ( SoftKbdData[Count].ScanCode == SoftKbdData[Count+Index].ScanCode &&
                 SoftKbdData[Count].AsciiCode == SoftKbdData[Count+Index].AsciiCode ) {
                KeyWidth += SoftKbdPrivate->SoftKeyWidth;
            }
        }
    }
#endif
    Status = pBS->AllocatePool(EfiBootServicesData, 
                               sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * KeyWidth * KeyHeight,
                               (VOID**)&KeyBuffer);
    ASSERT_EFI_ERROR(Status);

    if (SoftKbdPrivate->PointerDevice != NULL) {
        SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
    }

    //Save the screen
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        KeyBuffer, EfiBltVideoToBltBuffer,
                                        KeyX, KeyY,
                                        0, 0,
                                        KeyWidth, KeyHeight,
                                        0);
    ASSERT_EFI_ERROR(Status);
    
#if SOFTKBD_DESIGN_SELECTION == 0   
    
    for (Index = 0; Index < KeyHeight * KeyWidth; Index++) {
        if (PressKey) {

            // if KeyPressed is TRUE then change BgColor to KeyPressColor
            // and FontColor to BgColor
            if ((KeyBuffer[Index].Red == BgColor.Red) &&
                (KeyBuffer[Index].Green == BgColor.Green) &&
                (KeyBuffer[Index].Blue == BgColor.Blue) ){

                KeyBuffer[Index].Red   =  KeyPressColor.Red;
                KeyBuffer[Index].Green =  KeyPressColor.Green;
                KeyBuffer[Index].Blue  =  KeyPressColor.Blue;
            } else if ((KeyBuffer[Index].Red == FontColor.Red) &&
                (KeyBuffer[Index].Green == FontColor.Green) &&
                (KeyBuffer[Index].Blue == FontColor.Blue) ){

                KeyBuffer[Index].Red   =  BgColor.Red;
                KeyBuffer[Index].Green =  BgColor.Green;
                KeyBuffer[Index].Blue  =  BgColor.Blue;
            }
        } else {

            // if KeyPressed is FALSE then change KeyPressColor [Background] to BgColor
            // and BgColor [Font] to FontColor
            if ((KeyBuffer[Index].Red == KeyPressColor.Red) &&
                (KeyBuffer[Index].Green == KeyPressColor.Green) &&
                (KeyBuffer[Index].Blue == KeyPressColor.Blue) ){

                KeyBuffer[Index].Red   =  BgColor.Red;
                KeyBuffer[Index].Green =  BgColor.Green;
                KeyBuffer[Index].Blue  =  BgColor.Blue;
            } else if ((KeyBuffer[Index].Red == BgColor.Red) &&
                (KeyBuffer[Index].Green == BgColor.Green) &&
                (KeyBuffer[Index].Blue == BgColor.Blue) ){

                KeyBuffer[Index].Red   =  FontColor.Red;
                KeyBuffer[Index].Green =  FontColor.Green;
                KeyBuffer[Index].Blue  =  FontColor.Blue;
            }
        }
    }
     
#else
         
    for (Index = 0; Index < KeyHeight * KeyWidth; Index++) {
        // Invert the colour for key pressed
        if (PressKey) {
            KeyBuffer[Index].Red   =  (KeyBuffer[Index].Red  >> 1) ^ 0xFF;
            KeyBuffer[Index].Green =  (KeyBuffer[Index].Green >> 1) ^ 0xFF ;
            KeyBuffer[Index].Blue  =  (KeyBuffer[Index].Blue >> 1) ^ 0xFF;
    
        } else {
            KeyBuffer[Index].Red   =  (KeyBuffer[Index].Red ^ 0xFF) << 1;
            KeyBuffer[Index].Green =  (KeyBuffer[Index].Green ^ 0xFF) << 1;
            KeyBuffer[Index].Blue  =  (KeyBuffer[Index].Blue ^ 0xFF) << 1;

        }
    }
#endif
    // Draw the updated Key on screen
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                       KeyBuffer,
                                       EfiBltBufferToVideo,0,0,
                                       KeyX, KeyY, 
                                       KeyWidth, KeyHeight, (UINTN)NULL);
    ASSERT_EFI_ERROR(Status);

    // Update the modified key buffer to SoftKbdBuffer
    PutImageInBuffer (SoftKbdPrivate, KeyX, KeyY,
                      KeyWidth, KeyHeight, KeyBuffer);
 
    SoftKbdPrivate->KeyPressed = PressKey;

    // Restricting the call to RefreshMouseCursor() when called from SoftKbdDeactivate()
    // to avoid mouse pointer corruption when arrow key is pressed repeatedly #EIP14227
    if (SoftKbdPrivate->PointerDevice && !SoftKbdPrivate->InRefresh) {
        SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
    }
 
    if (KeyBuffer != NULL) {
       pBS->FreePool(KeyBuffer);
       KeyBuffer = NULL;
    }

    return;
}
#if DYNAMIC_ALPHABET_KEY
/**@internal
    This Function initializes the String information passed to GetGlyph
 
    @param SoftKbdPrivate Pointer to SOFT_KBD_PRIVATE structure

    @retval VOID
   @endinternal
**/

VOID SetStringInfo(
    IN SOFT_KBD_PRIVATE     *SoftKbdPrivate )
{
    EFI_STATUS                          Status;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       FgColor    = M;        // Font Foreground color
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL       BgColor    = C;        // Font the background color
    EFI_GUID                            gFontSizeGuid = EFI_FONT_SIZE_PROTOCOL_GUID;
    FONT_SIZE_CHECK_PROTOCOL            *FontSizeChk = NULL;
    UINTN                               Index;
    UINT16                              FontSize,MultiCharFontSize;                               
    
    // Locating FONT_SIZE_CHECK_PROTOCOL to Check the font sizes available
    Status = pBS->LocateProtocol(&gFontSizeGuid, 0, \
                                     (VOID**)&FontSizeChk);  
    if(EFI_ERROR(Status)) {
        return;
    }

#if  SOFTKBD_DESIGN_SELECTION == 2
    FontSize = SoftKbdPrivate->SingleCharFontSize;
    MultiCharFontSize = SoftKbdPrivate->MultiCharFontSize;    
#else
    if (gTsePostStatus == TSE_POST_STATUS_IN_TSE ) {
        FontSize = FONT_SIZE_SETUP;
        MultiCharFontSize = MULTICHAR_FONT_SIZE_SETUP;
    } else {
        FontSize = FONT_SIZE_POST;
        MultiCharFontSize = MULTICHAR_FONT_SIZE_POST;
    }
#if BITLOCKER_SOFTKBD_SUPPORT
    if (SoftKbdPrivate->BitLockerSoftKbdCalled) {
        FontSize = FONT_SIZE_BITLOCKER;
        MultiCharFontSize = MULTICHAR_FONT_SIZE_BITLOCKER;
    }
#endif 
#endif  
    if (SoftKbdPrivate->StringInfo == NULL) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    sizeof(EFI_FONT_DISPLAY_INFO),\
                                    (VOID**)&SoftKbdPrivate->StringInfo);
        ASSERT_EFI_ERROR(Status);

        SoftKbdPrivate->StringInfo->ForegroundColor = FgColor;
        SoftKbdPrivate->StringInfo->BackgroundColor = BgColor;
        SoftKbdPrivate->StringInfo->FontInfoMask = EFI_FONT_INFO_SYS_FONT|EFI_FONT_INFO_SYS_SIZE;                

        for (Index = 0; Index < FontSizeChk->NumOfFonts; Index++) {
            if (FontSize == FontSizeChk->FontSizeCollection[Index]) {
                SoftKbdPrivate->StringInfo->ForegroundColor = FgColor;
                SoftKbdPrivate->StringInfo->BackgroundColor = BgColor;
                SoftKbdPrivate->StringInfo->FontInfoMask = EFI_FONT_INFO_ANY_FONT|EFI_FONT_INFO_ANY_STYLE;
                SoftKbdPrivate->StringInfo->FontInfo.FontSize = FontSize;
            }        
        }
    }

    if (SoftKbdPrivate->MultiCharStringInfo == NULL) {
        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    sizeof(EFI_FONT_DISPLAY_INFO),\
                                    (VOID**)&SoftKbdPrivate->MultiCharStringInfo);
        ASSERT_EFI_ERROR(Status);

        SoftKbdPrivate->MultiCharStringInfo->ForegroundColor = FgColor;
        SoftKbdPrivate->MultiCharStringInfo->BackgroundColor = BgColor;
        SoftKbdPrivate->MultiCharStringInfo->FontInfoMask = EFI_FONT_INFO_SYS_FONT|EFI_FONT_INFO_SYS_SIZE;                

        for (Index = 0; Index < FontSizeChk->NumOfFonts; Index++) {
            if (MultiCharFontSize == FontSizeChk->FontSizeCollection[Index]) {
                SoftKbdPrivate->MultiCharStringInfo->ForegroundColor = FgColor;
                SoftKbdPrivate->MultiCharStringInfo->BackgroundColor = BgColor;
                SoftKbdPrivate->MultiCharStringInfo->FontInfoMask = EFI_FONT_INFO_ANY_FONT|EFI_FONT_INFO_ANY_STYLE;
                SoftKbdPrivate->MultiCharStringInfo->FontInfo.FontSize = MultiCharFontSize;
            }        
       }
    }
    
    return;
}

/**@internal
    Returns TRUE if the given make code belongs to the
    number or symbol, otherwise returns FALSE.

    @param     UINT8 data - The character to test

    @retval 0 For Symbol keys
    @retval 1 For helping keys, like Shift, enter, alt etc.
    @endinternal
**/

UINT8
CheckKeyType (
    UINT8   data )
{
    if ( (data >= 0x2   &&  data <= 0x0D) ||    // 1,2..9,0,-,=
         (data >= 0x33  &&  data <= 0x35) ||    // ',' '.' '/'
         (data >= 0x27  &&  data <= 0x29) || 
         (data == 0x1A) || (data == 0x1B) || 
         (data == 0x2B) ) {
        return 0;
    }
    else if ( (data >= 0x3B  &&  data <= 0x44) ||    // F1-F10
              (data == 0x57) || (data == 0x58) ||    // F11-F12
              (data == 0x38) || (data == 0x39) ||    // Alt, Space
              (data == 0x01) || (data == 0x0E) ||    // Esc, Backspace
              (data == 0x0F) || (data == 0x3A) ||    // Tab, Caps Lock
              (data == 0x49) || (data == 0x2A) ||    // PgUp, Shift
              (data == 0x1C) || (data == 0x51) ||    // Enter, PgDn
              (data == 0x1D) || (data == 0x52) ||    // Ctrl, Insert
              (data == 0x47) || (data == 0x53) ||    // Home, Delete
              (data == 0x2B) || (data == 0xFF)      // End, "123" and "abc" key
#if BITLOCKER_SOFTKBD_SUPPORT    
              || (data == 0x5B) 
#endif
              ) {                     // Windows Key 
        return 1;
    }

    return 0xFF;
}


/**@internal
    This function fills the buffer allocated for modifier 
    keys like Ctrl, Alt, Shift and CAPS

    @param  data   Pointer to key buffer
    @param  Width
    @param  Height

    @retval VOID
   @endinternal
**/

VOID
CreateModifierKeys (
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    *data,
    UINTN   Width,
    UINTN   Height )
{
#if SOFTKBD_DESIGN_SELECTION == 0
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    BackGroundColor = C;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL    ForeGroundColor = M;
#endif
    UINTN                            i=0;

    for (i=0; i< Width * Height; i++) {     
#if SOFTKBD_DESIGN_SELECTION == 0    
        if ((data[i].Red == BackGroundColor.Red) &&
            (data[i].Green == BackGroundColor.Green) &&
            (data[i].Blue == BackGroundColor.Blue) ){
        
            data[i].Red   =  ForeGroundColor.Red;
            data[i].Green =  ForeGroundColor.Green;
            data[i].Blue  =  ForeGroundColor.Blue;
        } else if ((data[i].Red == ForeGroundColor.Red) &&
            (data[i].Green == ForeGroundColor.Green) &&
            (data[i].Blue == ForeGroundColor.Blue) ){
                
            data[i].Red   =  BackGroundColor.Red;
            data[i].Green =  BackGroundColor.Green;
            data[i].Blue  =  BackGroundColor.Blue;
        }
#else
        data[i].Red   =  (data[i].Red  >> 1) ^ 0xFF;
        data[i].Green =  (data[i].Green >> 1) ^ 0xFF ;
        data[i].Blue  =  (data[i].Blue >> 1) ^ 0xFF;
#endif
    }
    return;
}
#endif

/**
     This API is used to inform the Softkbd driver about the BIOS POST status.
     
     @param *This       Pointer to SOFT_KBD_PROTOCOL structure
     @param  PostStatus 

     @retval EFI_SUCCESS  Updated POST status
     
**/
     
EFI_STATUS 
EFIAPI
SoftKbdBootStatus (
    IN SOFT_KBD_PROTOCOL    *This,
    IN SOFT_KBD_POST_STATUS PostStatus
)
{
    SOFT_KBD_PRIVATE            *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;     
#if BITLOCKER_SOFTKBD_SUPPORT == 1
    SoftKbdPrivate->SoftKbdPostStatus = PostStatus;
    //Reset variable for every boot status update from StartImage()
    SoftKbdPrivate->OemSoftKbdActive = FALSE;

#else    
    SoftKbdPrivate->SoftKbdPostStatus = 0;
#endif    
    return EFI_SUCCESS;
}

#if SOFTKBD_ICON_SUPPORT

/**@internal
    This function will be called on ReadyToBoot and it will
    Clear the SETUP and BBS Icon drawn in SCREEN.

    @param Event 
    @param *Context

    @retval VOID
    @internal
**/ 
VOID 
EFIAPI
ClearSetupBBSIcon (
    EFI_EVENT Event,
    VOID      *Context )
{
    EFI_STATUS          Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;      
    
    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    //Draw the original backgorund behind Setup Icon
    Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                      SoftKbdPrivate->PostBckSetupIcon,
                                      EfiBltBufferToVideo,0,0,
                                      SoftKbdPrivate->SetupIconXStart,
                                      SoftKbdPrivate->SetupIconYStart,SETUP_ICON_WIDTH,
                                      SETUP_ICON_HEIGHT,(UINTN)NULL);
    if(EFI_ERROR(Status)) {
        return;
    }
#if SETUP_BBS_POPUP_ENABLE
    //Draw the original backgorund behind BBS Icon
    Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                      SoftKbdPrivate->PostBckBBSIcon,
                                      EfiBltBufferToVideo,0,0,
                                      SoftKbdPrivate->BbsIconXStart,
                                      SoftKbdPrivate->BbsIconYStart,BBS_ICON_WIDTH,
                                      BBS_ICON_HEIGHT,(UINTN)NULL);
    if(EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
        return;
    }
#endif
    if (SoftKbdPrivate->PostBckSetupIcon != NULL) {
        pBS->FreePool(SoftKbdPrivate->PostBckSetupIcon);
    }
#if SETUP_BBS_POPUP_ENABLE
    if (SoftKbdPrivate->PostBckBBSIcon != NULL) {
        pBS->FreePool(SoftKbdPrivate->PostBckBBSIcon);
    }
#endif
    if (SoftKbdPrivate->ReadyToBootEvent != NULL){
        pBS->CloseEvent(SoftKbdPrivate->ReadyToBootEvent);
        SoftKbdPrivate->ReadyToBootEvent = NULL;
    }
    return;
}
#endif
#if BITLOCKER_SOFTKBD_SUPPORT 
/**@internal
     The Function is called to activate the Softkbd For the OS BitLocker Screen. SoftKbd activated only after OS is launched
     no physical Keyboard is connected in the platform. 

    @param *This - SOFT_KBD_PROTOCOL instance

    @retval EFI_NOT_FOUND   PostStaus is not updated or the control is in Setup
    @retval EFI_SUCCESS     Softkbd activated in Bitlocker screen
  @endinternal
**/

EFI_STATUS 
ActivateSoftKbdForBitLocker (
    IN VOID     *This 
)
{
    UINTN                       MaxHandles; 
    UINTN                       HandleListIdx; 
    EFI_HANDLE                  *HandleList = NULL;
    VOID                        *LoadedImage = NULL;
    UINTN                       HandleCount=0;
    EFI_STATUS                  Status;
    SOFT_KBD_PRIVATE            *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)This;     
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEX = NULL;
    EFI_KEY_DATA                Key[] = {{0, 0x0D, SHIFT_STATE_VALID, 0},
                                         {0x17, 0, SHIFT_STATE_VALID, 0}};

    if( !(SoftKbdPrivate->SoftKbdPostStatus == BOOT_UEFI_OS) || SoftKbdPrivate->OemSoftKbdActive ) {
        return EFI_NOT_FOUND;
    }
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    // Return if control is in Setup.
    if (gTsePostStatus == TSE_POST_STATUS_IN_TSE ) {    
        return EFI_NOT_FOUND;
    }
    SoftKbdPrivate->OemSoftKbdActive =TRUE;   
    // Check for the presence of physical softkbd
    Status = pBS->LocateHandleBuffer (
                 ByProtocol,
                 &gEfiSimpleTextInProtocolGuid,
                 NULL,
                 &MaxHandles, 
                 &HandleList
                 );
    
    if (!EFI_ERROR (Status)) {
        for (HandleListIdx = 0; HandleListIdx < MaxHandles; HandleListIdx++) {

         Status = pBS->HandleProtocol (
                    HandleList[HandleListIdx],
                    &gEfiDevicePathProtocolGuid,
                    &LoadedImage
                    );
            if (!EFI_ERROR (Status)) {
                HandleCount++;
            }
        }
    }

    if(HandleCount == 0 ) {
        if(SoftKbdPrivate->gGop == NULL) {
            Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL,(VOID**) &SoftKbdPrivate->gGop);
            if(EFI_ERROR(Status)) {
                SoftKbdPrivate->gGop=NULL;
                return Status;
            }
        }
    
        if (SoftKbdPrivate->PointerDevice == NULL) {
            Status = pBS->LocateProtocol(&gEfiMouseDriverProtocolGuid, NULL, \
                                        (VOID**)&SoftKbdPrivate->PointerDevice);
            if (EFI_ERROR(Status)) {
                SoftKbdPrivate->PointerDevice = NULL;
                return Status;
            }
        }
    
        SoftKbdPrivate->BitLockerSoftKbdCalled = TRUE;

#if BITLOCKER_CLOSE_KEY
        StopSoftKbd(This);
        SoftKbdPrivate->NumRows = KEYBOARD_NUM_OF_ROWS+1;
#endif

        // Intialize SoftKbd
        InitializeSoftKbd(This);
        SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_FULL_US_KEYBOARD);
        // Intiliaze the SoftKbd Icon Co-ordinates
        SoftKbdPrivate->ActIconRowStart = SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution - ACTDEACT_ICON_WIDTH - 10;
        SoftKbdPrivate->ActIconColumnStart = 10;
    
        // Intialize Mouse
        SoftKbdPrivate->PointerDevice->InitializePointingDevice( SoftKbdPrivate->PointerDevice,0,0, \
                                       SoftKbdPrivate->gGop->Mode->Info->HorizontalResolution, \
                                       SoftKbdPrivate->gGop->Mode->Info->VerticalResolution );
    
        SoftKbdPrivate->PointerDevice->SetCoordinates( SoftKbdPrivate->PointerDevice, \
                                                       SoftKbdPrivate->ActIconRowStart,
                                                       SoftKbdPrivate->ActIconColumnStart);
    
        // Allocating Memory for BitLckSfkIcon, 
        // This buffer will save the background before drawing Bitlocker softkbd icon
        if(NULL == SoftKbdPrivate->BitLckSfkIcon) { 
            Status = pBS->AllocatePool (EfiBootServicesData,
                                        (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (ACTDEACT_ICON_WIDTH * ACTDEACT_ICON_HEIGHT)),
                                        (VOID**)&(SoftKbdPrivate->BitLckSfkIcon));
            if(EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return Status;
            }
        }
    
        //Save the background screen
        Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                            SoftKbdPrivate->BitLckSfkIcon, 
                                            EfiBltVideoToBltBuffer,
                                            SoftKbdPrivate->ActIconRowStart,
                                            SoftKbdPrivate->ActIconColumnStart,
                                            0, 0,
                                            ACTDEACT_ICON_WIDTH, 
                                            ACTDEACT_ICON_HEIGHT,
                                            0);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return Status;
        }
        
        // If Oem wants to activate softkbd the IsOemActivatedSoftkbd will be TRUE
        if ( OemActivateSoftKbd() ) {
            SoftKbdActivate(This);
        } else {
        // Create a timer based event that will refresh the softkbd icon and activates softkbd
            if(SoftKbdPrivate->ActDeActEvent== NULL) {
                Status = pBS->CreateEvent ( EFI_EVENT_TIMER | EFI_EVENT_NOTIFY_SIGNAL,
                                            TPL_NOTIFY, 
                                            ActDeActIconNotify, 
                                            This, 
                                            &SoftKbdPrivate->ActDeActEvent);
                if (EFI_ERROR(Status)) {
                     return Status;
                }
                Status = pBS->SetTimer ( SoftKbdPrivate->ActDeActEvent, TimerPeriodic, 300000 );
                if (EFI_ERROR(Status)) {
                    return Status;
               }
            }
        }
    
        // Create a ExitBootService event.
        if(SoftKbdPrivate->SoftKbdExitBootServicesEvent== NULL) {
            Status = pBS->CreateEvent (
                      EFI_EVENT_SIGNAL_EXIT_BOOT_SERVICES,
                      TPL_CALLBACK,
                      StopSoftKbdOnExitBoot,
                      This,
                      &SoftKbdPrivate->SoftKbdExitBootServicesEvent
                      );
    
            if (EFI_ERROR(Status)) {
                return Status;
            }
        }
    
        // Registering the notification for ENTER and ESC key
        Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gEfiSimpleTextInputExProtocolGuid, (void*)&SimpleTextInEX);
    
        if (EFI_ERROR(Status)) { 
            return Status;
        }
    
        Status = SimpleTextInEX->RegisterKeyNotify (SimpleTextInEX, &Key[0], &SoftKbdCheckForKey, &gSoftKbdKeyHandle[0]);
        if (EFI_ERROR(Status)) {
            return Status;
        }
        Status = SimpleTextInEX->RegisterKeyNotify (SimpleTextInEX, &Key[1], &SoftKbdCheckForKey, &gSoftKbdKeyHandle[1]);
        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    return Status;
}

/**
     It is the timer event function that will redraw the 
     softkeyboard icon periodically

    @param Event 
           *Context

    @retval EFI_STATUS

    Modified: 

    Referrals: 

    Notes:
**/

VOID 
EFIAPI
ActDeActIconNotify(
    EFI_EVENT Event,
    VOID      *Context )
{
    EFI_STATUS          Status;
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;      
    UINT8               *tmpCurrent = NULL;
    UINT8               *tmpCurrentIcon = NULL;
    UINTN               i;
    BOOLEAN             Changed = FALSE, MouseOverSoftkbdIcon = FALSE;
    UINT32              MouseX=0, MouseY=0, MouseZ=0, MouseButtonStatus=0;
    EFI_UGA_PIXEL       *CurrentIconBuffer = NULL;

    if ( SoftKbdPrivate->gGop == NULL) {
        return;
    }
    
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    // Return if control is in Setup.
    if (gTsePostStatus == TSE_POST_STATUS_IN_TSE ) {    
        return;
    }
    
    Status = pBS->AllocatePool (EfiBootServicesData,
                                (sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL) * (ACTDEACT_ICON_WIDTH * ACTDEACT_ICON_HEIGHT)),
                                (VOID**)&CurrentIconBuffer);
    ASSERT_EFI_ERROR(Status);
    //Save the screen
    Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        CurrentIconBuffer, 
                                        EfiBltVideoToBltBuffer,
                                        SoftKbdPrivate->ActIconRowStart,
                                        SoftKbdPrivate->ActIconColumnStart,
                                        0, 0,
                                        ACTDEACT_ICON_WIDTH, 
                                        ACTDEACT_ICON_HEIGHT,
                                        0);
    if (EFI_ERROR(Status)) {
        pBS->FreePool(CurrentIconBuffer);
        ASSERT_EFI_ERROR(Status);
        return;
    }

    tmpCurrent = (UINT8 *)CurrentIconBuffer;
    // Redraw the Softkbd icon if screen gets changed
    for ( i = 0; i < (sizeof(EFI_UGA_PIXEL) * ACTDEACT_ICON_WIDTH * ACTDEACT_ICON_HEIGHT); i += sizeof(EFI_UGA_PIXEL)) {
        if (gSoftKbdIconPressed) {
            tmpCurrentIcon = (UINT8 *)DeActivateButton;
            if ((tmpCurrent[i] != tmpCurrentIcon[i]) &&      // Pixel.Blue
                (tmpCurrent[i+1] != tmpCurrentIcon[i+1]) &&  // Pixel.Green
                (tmpCurrent[i+2] != tmpCurrentIcon[i+2])) {  // Pixel.Red
                Changed = TRUE;
            } 
        } else {
            tmpCurrentIcon = (UINT8 *)ActivateButton;
            if ((tmpCurrent[i] != tmpCurrentIcon[i]) &&      // Pixel.Blue
                (tmpCurrent[i+1] != tmpCurrentIcon[i+1]) &&  // Pixel.Green
                (tmpCurrent[i+2] != tmpCurrentIcon[i+2])) {  // Pixel.Red
                Changed = TRUE;
            }
        }
    }

    SoftKbdPrivate->PointerDevice->GetCoordinates(SoftKbdPrivate->PointerDevice, &MouseX, &MouseY, &MouseZ);
    
    // If mouse cursor lies over the SoftKbd icon then keep refreshing mouse cursor.
    if ( (( MouseX >= (INT32)SoftKbdPrivate->ActIconRowStart)&&
       ( MouseY >= (INT32)SoftKbdPrivate->ActIconColumnStart))&&
       (( MouseX <= (INT32)(SoftKbdPrivate->ActIconRowStart + ACTDEACT_ICON_WIDTH)) &&
       ( MouseY <= (INT32)(SoftKbdPrivate->ActIconColumnStart + ACTDEACT_ICON_HEIGHT))) ) {
        MouseOverSoftkbdIcon = TRUE;
    }
    
    if (Changed) {
        if (gSoftKbdIconPressed) {
        //Draw the Activation Icon
            if (TRUE == MouseOverSoftkbdIcon){
                SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
            }
            Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                               DeActivateButton,EfiBltBufferToVideo,
                                               0,0,
                                               SoftKbdPrivate->ActIconRowStart,
                                               SoftKbdPrivate->ActIconColumnStart,
                                               ACTDEACT_ICON_WIDTH,
                                               ACTDEACT_ICON_HEIGHT, (UINTN)NULL);
            if (TRUE == MouseOverSoftkbdIcon){
                SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
            }
            if (EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return;
            }
        } else {
            if (TRUE == MouseOverSoftkbdIcon){
                SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
            }
            Status = SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                               ActivateButton,EfiBltBufferToVideo,
                                               0,0,
                                               SoftKbdPrivate->ActIconRowStart,
                                               SoftKbdPrivate->ActIconColumnStart,
                                               ACTDEACT_ICON_WIDTH,
                                               ACTDEACT_ICON_HEIGHT, (UINTN)NULL); 
            if (TRUE == MouseOverSoftkbdIcon){
                SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
            }
            if (EFI_ERROR(Status)) {
                ASSERT_EFI_ERROR(Status);
                return;
            }
        }
    }

    SoftKbdPrivate->PointerDevice->GetCoordinates(SoftKbdPrivate->PointerDevice, &MouseX, &MouseY, &MouseZ);

    // Restrict the call to Button status if mouse click is inside Softkb boundary
    if (SoftKbdPrivate->SoftKbdScreenActivate) {
        if ( !((( MouseX >= (INT32)SoftKbdPrivate->SoftKbdResStartX)&&
           ( MouseY >= (INT32)SoftKbdPrivate->SoftKbdResStartY))&&
           (( MouseX <= (INT32)(SoftKbdPrivate->SoftKbdResStartX + SoftKbdPrivate->SoftKbdResWidth)) &&
           ( MouseY <= (INT32)(SoftKbdPrivate->SoftKbdResStartY + SoftKbdPrivate->SoftKbdResHeight)))) ) {
            SoftKbdPrivate->PointerDevice->GetButtonStatus(SoftKbdPrivate->PointerDevice, &MouseButtonStatus);
        }
    } else {
        SoftKbdPrivate->PointerDevice->GetButtonStatus(SoftKbdPrivate->PointerDevice, &MouseButtonStatus);
    }

    // Check whether the Softkbd icon is clicked
    if ( (( MouseX >= (INT32)SoftKbdPrivate->ActIconRowStart)&&
       ( MouseY >= (INT32)SoftKbdPrivate->ActIconColumnStart))&&
       (( MouseX <= (INT32)(SoftKbdPrivate->ActIconRowStart + ACTDEACT_ICON_WIDTH)) &&
       ( MouseY <= (INT32)(SoftKbdPrivate->ActIconColumnStart + ACTDEACT_ICON_HEIGHT))) )  {
        if (MouseButtonStatus == TSEMOUSE_LEFT_CLICK || 
            MouseButtonStatus == TSEMOUSE_LEFT_UP || 
            MouseButtonStatus == TSEMOUSE_LEFT_DCLICK) {
            SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
            if (gSoftKbdIconPressed) {
                SoftKbdDeactivate((SOFT_KBD_PROTOCOL*)Context);
                gSoftKbdIconPressed = FALSE;
            } else {
                SoftKbdActivate((SOFT_KBD_PROTOCOL*)Context);
                gSoftKbdIconPressed = TRUE;
            }
            SoftKbdPrivate->PointerDevice->RefreshMouseCursor(SoftKbdPrivate->PointerDevice);
        }
    } 
    // Set the Softkbd layout to FULL_US after it's deactivated.
    if (SoftKbdPrivate->SoftKbdScreenActivate == FALSE && 
        gSoftKbdIconPressed == FALSE ) {
        SetKbdLayout((SOFT_KBD_PROTOCOL*)SoftKbdPrivate, SOFT_KEY_LAYOUT_FULL_US_KEYBOARD);        
    }
  
    pBS->FreePool(CurrentIconBuffer);
    return;
}

/**
        This is a notification function which will be triggered when
              the user will press ESC or ENTER key. This function will
              deactivate the softkbd from screen.

    @param *Key

    @retval EFI_STATUS

**/

EFI_STATUS 
EFIAPI 
SoftKbdCheckForKey(
  IN EFI_KEY_DATA *Key )
{
    DXE_MOUSE_PROTOCOL  *PointerDevice = NULL;
    SOFT_KBD_PROTOCOL   *SoftKeyBoard = NULL;
    EFI_GUID            SoftKbdProtocolGuid = EFI_SOFT_KBD_PROTOCOL_GUID;
    EFI_STATUS          Status;
    

    Status = pBS->LocateProtocol(&gEfiMouseDriverProtocolGuid, NULL, \
                                (VOID**) &PointerDevice);
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }

    Status = pBS->LocateProtocol(&SoftKbdProtocolGuid, NULL, \
                                 (VOID**) &SoftKeyBoard);
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }

    PointerDevice->StopUpdatingMouseCursor(PointerDevice);
#if SOFTKBD_RESTORE_SUPPORT

    if(gSoftKbdRestoreProtocol == NULL){
        if(EFI_ERROR(pBS->LocateProtocol(
                    &gSoftKbdRestoreGuid,
                    NULL,
                    (VOID**) &gSoftKbdRestoreProtocol))) {
            return Status;
        }
        
    }

    gSoftKbdRestoreProtocol->SoftKbdRestoreDeactivate(gSoftKbdRestoreProtocol);
#endif
    SoftKbdDeactivate((SOFT_KBD_PROTOCOL*)SoftKeyBoard);
    gSoftKbdIconPressed = FALSE;    

    return EFI_SUCCESS;
}

/**
    This function will be called on ExitBootservices and it will
    deactivate mouse and softkbd and free up all the resorces.

    @param IN EFI_EVENT   Event 
           IN VOID        *Context

    @retval VOID

**/
VOID 
EFIAPI
StopSoftKbdOnExitBoot(
    EFI_EVENT Event,
    VOID      *Context )
{
    SOFT_KBD_PRIVATE    *SoftKbdPrivate = (SOFT_KBD_PRIVATE *)Context;      
    EFI_STATUS          Status;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *SimpleTextInEX = NULL;
    
    if ( SoftKbdPrivate->gGop == NULL) {
        return ;
    }
    gTsePostStatus = pAmiPostMgr->GetPostStatus();
    if (gTsePostStatus != TSE_POST_STATUS_IN_TSE ) {
        //Draw the original backgorund behind Bitlocker Softkbd Icon
        Status=SoftKbdPrivate->gGop->Blt(SoftKbdPrivate->gGop,
                                        SoftKbdPrivate->BitLckSfkIcon,
                                        EfiBltBufferToVideo,0,0,
                                        SoftKbdPrivate->ActIconRowStart,
                                        SoftKbdPrivate->ActIconColumnStart,
                                        ACTDEACT_ICON_WIDTH,
                                        ACTDEACT_ICON_HEIGHT,0);
        if(EFI_ERROR(Status)) {
            ASSERT_EFI_ERROR(Status);
            return;
        }
    }

    // Unregistering the notification for ENTER and ESC key
    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gEfiSimpleTextInputExProtocolGuid, (void*)&SimpleTextInEX);
    if (EFI_ERROR(Status)) return;
    
    SimpleTextInEX->UnregisterKeyNotify (SimpleTextInEX, gSoftKbdKeyHandle[0]);
    SimpleTextInEX->UnregisterKeyNotify (SimpleTextInEX, gSoftKbdKeyHandle[1]);
    FreeSoftKbdBuffers(SoftKbdPrivate);
#if SOFTKBD_DESIGN_SELECTION == 2
    if (SoftKbdData) {
        pBS->FreePool(SoftKbdData);
        SoftKbdData = NULL;
    }
#endif
    if (SoftKbdPrivate->BitLckSfkIcon != NULL) {    
        pBS->FreePool(SoftKbdPrivate->BitLckSfkIcon);
    }
    //Uninstall the SimpleTextin, SimpleTextinExt and AmiKeycode protocol.
    UnInstallSimpleTextIn(NULL, NULL);
    SoftKbdPrivate->SoftKbdInitializeStatus=FALSE;    
    SoftKbdPrivate->PointerDevice->StopUpdatingMouseCursor(SoftKbdPrivate->PointerDevice);
    SoftKbdPrivate->PointerDevice->StopPointingDevice(SoftKbdPrivate->PointerDevice);
    SoftKbdPrivate->BitLockerSoftKbdCalled = FALSE;
    gSoftKbdIconPressed = FALSE;
    
    if (SoftKbdPrivate->ActDeActEvent != NULL) {
        Status = pBS->SetTimer(SoftKbdPrivate->ActDeActEvent, TimerCancel, 0);
        ASSERT_EFI_ERROR(Status);
        pBS->CloseEvent(SoftKbdPrivate->ActDeActEvent);
        SoftKbdPrivate->ActDeActEvent = NULL;
    }
    
    if (SoftKbdPrivate->EvProcessKeyTouch != NULL) {
        Status = pBS->SetTimer(SoftKbdPrivate->EvProcessKeyTouch, TimerCancel, 0);
        ASSERT_EFI_ERROR(Status);
        pBS->CloseEvent(SoftKbdPrivate->EvProcessKeyTouch);
        SoftKbdPrivate->EvProcessKeyTouch = NULL;
    }
}
#endif
/**
   Function to get the SoftKbdImageBuffer for the correspoding 
   layout selected.

    @param IN SOFT_KBD_PRIVATE    *SoftKbdPrivate 
           IN SOFT_KEY_LAYOUT        SoftKeyLayout

    @retval EFI_STATUS

**/

#if SOFTKBD_DESIGN_SELECTION != 0
EFI_STATUS
GetBitMapImageFromFV ( 
    IN  SOFT_KBD_PRIVATE     *SoftKbdPrivate,
    IN SOFT_KEY_LAYOUT       SoftKeyLayout
)
{
    EFI_STATUS               Status;
    UINTN                    NumberOfFvHandles = 0;
    EFI_HANDLE              *FvHandles = NULL;
    UINTN                    i;
    UINT32                   AuthStatus;
    UINTN                    ImageSize = 0;
    UINT8*                   ImageData = ( UINT8 * ) NULL;
    EFI_GUID                 LayoutGuid;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *Fv = NULL;

    
#if SOFTKBD_DESIGN_SELECTION == 1    
    // Update the layout guid based on selected layout
    switch (SoftKeyLayout)
    {
#if WINDOWS8_KEYBOARD_LAYOUT
        case SOFT_KEY_LAYOUT_NUMERIC_SPECIAL:
                LayoutGuid = gSpecialNumericLayoutGuid;
                break;
#endif
        case SOFT_KEY_LAYOUT_FUNCTION_KEYS:
                LayoutGuid = gFunctionalKeyLayoutGuid;
                break;            
        case 3: // SOFT_KEY_LAYOUT_PRINTABLE_KEYS
                LayoutGuid = gPrintableKeyLayoutGuid;
                break;
        case 1: // SOFT_KEY_LAYOUT_NUMERIC
                LayoutGuid = gNumericLayoutGuid;
                break;
        case 0: // SOFT_KEY_LAYOUT_FULL_US_KEYBOARD
        default: 
                LayoutGuid = gFullUsKbdLayoutGuid;
                break;
    }
#elif  SOFTKBD_DESIGN_SELECTION == 2
    LayoutGuid = gSingleKeyImageGuid;
#endif
    
    Status = pBS->LocateHandleBuffer (
                  ByProtocol, 
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,  
                  &NumberOfFvHandles, 
                  &FvHandles );
    if (EFI_ERROR(Status)) {
        return Status;
    }
   // Read the corresponding layout image from FFS
    for(i=0; i < NumberOfFvHandles; i++)
    {
        Status = pBS->HandleProtocol(FvHandles[i], 
                                    &gEfiFirmwareVolume2ProtocolGuid, 
                                    (VOID**)&Fv);
        if (EFI_ERROR(Status)) continue;
        Status = Fv->ReadSection(
                           Fv, 
                           &LayoutGuid,
                           EFI_SECTION_RAW,
                           0, 
                           &ImageData, 
                           &ImageSize,
                           &AuthStatus
                           );
        if (!EFI_ERROR (Status))
        {
#if SOFTKBD_DESIGN_SELECTION == 1
            // Convert PNG image to Blt buffer
            Status = ConvertPNGToUgaBlt (
                          ImageData,
                          (UINT32)ImageSize,
                          (VOID **) &SoftKbdPrivate->SoftKbdImageBuffer,
                          &SoftKbdPrivate->SoftKbdBufferSize,
                          (UINT32*)&SoftKbdPrivate->SoftKbdResHeight,
                          (UINT32*)&SoftKbdPrivate->SoftKbdResWidth
                          );            
#else 
                    Status = ConvertPNGToUgaBlt (
                                  ImageData,
                                  (UINT32)ImageSize,
                                  (VOID **) &SoftKbdPrivate->InputPngPixelData.BltBuffer,
                                  &SoftKbdPrivate->InputPngPixelData.BltSize,
                                  (UINT32*)&SoftKbdPrivate->InputPngPixelData.ImageHeight,
                                  (UINT32*)&SoftKbdPrivate->InputPngPixelData.ImageWidth
                                  );        
#endif          
         
            if(FvHandles != NULL) {
                pBS->FreePool(FvHandles);
                FvHandles = NULL;
            }
            return EFI_SUCCESS;
        }
        else if (Status == EFI_BUFFER_TOO_SMALL)
        {
            if(FvHandles != NULL) {
                pBS->FreePool(FvHandles);
                FvHandles = NULL;
            }
            return EFI_BUFFER_TOO_SMALL;
        }
    }
    
    if(FvHandles != NULL) {
        pBS->FreePool(FvHandles);
        FvHandles = NULL;
    }
    return EFI_NOT_FOUND;
}
#endif

