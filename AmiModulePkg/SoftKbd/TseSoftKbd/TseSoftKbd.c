//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file TseSoftKbd.c
    Tse Elink and Hook functions for the SoftKeyboard 

**/

//---------------------------------------------------------------------------

#include "TseSoftKbd.h"
#if MINISETUP_MOUSE_SUPPORT 
#include "Include/Protocol/MouseProtocol.h"
#endif
#ifdef TSE_FOR_APTIO_4_50
#include "Include/AMIVfr.h"
#else
#include "AMIVfr.h"
#endif
#include <Protocol/AMIPostMgr.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/SimpleTextOut.h>

//---------------------------------------------------------------------------

// Redefining the MACRO's to use in TSEGetSoftKbdIconDimensions()
// These MACRO's are originally defined in SoftKbdShape.h
#if SOFTKBD_ICON_SUPPORT
#define         ACTDEACT_ICON_WIDTH            54
#define         ACTDEACT_ICON_HEIGHT           40
#define         ESC_ICON_WIDTH                 54
#define         ESC_ICON_HEIGHT                40
#endif

#ifndef EFI_MOUSE_DRIVER_PROTOCOL_GUID
#ifdef AMI_MOUSE_PROTOCOL_GUID
#define EFI_MOUSE_DRIVER_PROTOCOL_GUID AMI_MOUSE_PROTOCOL_GUID
#endif
#endif

#if DYNAMIC_ALPHABET_KEY
EFI_HII_HANDLE TSEInsertNewPackage(UINT8* NewPack, EFI_GUID Guid);
EFI_STATUS TSEInsertProportionalFonts();
EFI_STATUS TSECreateFontTable();
EFI_STATUS TSERemovePackByType( UINT8 PackType );
VOID SoftKbdFontInitHook(VOID);
 
EFI_HII_PACKAGE_LIST_HEADER *
EFIAPI
TSEPrepareHiiPackageList (
  IN UINTN                    NumberOfPackages,
  IN EFI_GUID                 *GuidId,
  ...
  );
EFI_STATUS
GetSoftKbdFontDataFromFV ( 
    IN EFI_GUID *FileNameGuid,
    IN OUT VOID **Image,
    IN OUT UINTN *ImageSize
);

//---------------------------------------------------------------------------
// Variables
//---------------------------------------------------------------------------
APP_FONT_TABLE SoftKbdFontTable[] = {	
#if FONT1_SUPPORT
	// Size - 22
	{FONT_1, NULL, L"SoftKbdFont1.pkg", 0, 0,
        // {196DDAB1-8869-4a7a-9C78-04F4E3357F4E}
        {0x196ddab1, 0x8869, 0x4a7a, { 0x9c, 0x78, 0x4, 0xf4, 0xe3, 0x35, 0x7f, 0x4e} }, //inf guid
        // {41083346-BC00-4bcc-BB7F-9011173582E4}
        {0x41083346, 0xbc00, 0x4bcc, { 0xbb, 0x7f, 0x90, 0x11, 0x17, 0x35, 0x82, 0xe4} },
        NULL, NULL
    },
#endif
#if FONT2_SUPPORT
	// Size - 20
	{FONT_2, NULL, L"SoftKbdFont2.pkg", 0, 0,
        //{D73DB4F7-8E0C-4447-807A-BB62214E4610}
        {0xd73db4f7, 0x8e0c, 0x4447, { 0x80, 0x7a, 0xbb, 0x62, 0x21, 0x4e, 0x46, 0x10} },
        // {4E66F608-783C-4a36-8D81-B1F3642D7C4F}
        {0x4e66f608, 0x783c, 0x4a36, { 0x8d, 0x81, 0xb1, 0xf3, 0x64, 0x2d, 0x7c, 0x4f} },
        NULL, NULL
    },
#endif
#if FONT3_SUPPORT
	// Size - 28
	{FONT_3, NULL, L"SoftKbdFont3.pkg", 0, 0,
        // {9F1D46C5-9AC8-4e28-8D51-4EC0C6A5B8FA}
        {0x9f1d46c5, 0x9ac8, 0x4e28, { 0x8d, 0x51, 0x4e, 0xc0, 0xc6, 0xa5, 0xb8, 0xfa} },
        // {307D4C1B-2088-4311-92F4-1DD54D6BCF14}
        {0x307d4c1b, 0x2088, 0x4311, { 0x92, 0xf4, 0x1d, 0xd5, 0x4d, 0x6b, 0xcf, 0x14} },
        NULL, NULL
    },
#endif
#if FONT4_SUPPORT
	// Size - 36
    {FONT_4, NULL, L"SoftKbdFont4.pkg", 0, 0,
        // {85EFE237-E80C-4714-B730-3BC034A07D7F}
        { 0x85efe237, 0xe80c, 0x4714, { 0xb7, 0x30, 0x3b, 0xc0, 0x34, 0xa0, 0x7d, 0x7f} },
        // {7483C3AA-1602-4924-BE9D-061DAE2E64DA}
        { 0x7483c3aa, 0x1602, 0x4924, { 0xbe, 0x9d, 0x6, 0x1d, 0xae, 0x2e, 0x64, 0xda} },
        NULL, NULL
    },
#endif
    {
        0xFF, 0, 0, 0xFF, 0xFF,
        {0xFFFFFFFF, 0xFFFF, 0xFFFF, { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} }, 
        {0xFFFFFFFF, 0xFFFF, 0xFFFF, { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} }, 
        0, 0
    }
};

const UINT16 SoftKbdFontTableSz = sizeof( SoftKbdFontTable );

FONT_SIZE_CHECK_PROTOCOL *FontSizeChk;
#endif

EFI_GUID gActivateSoftKeyboardProtocolGuid = EFI_SOFTKEY_ACTIVATE_PROTOCOL_GUID;
EFI_GUID gDeActivateSoftKeyboardProtocolGuid = EFI_SOFTKEY_DEACTIVATE_PROTOCOL_GUID;
EFI_GUID gSoftKbdProtocolDriverGuid = EFI_SOFT_KBD_PROTOCOL_GUID;

SOFT_KBD_PROTOCOL    *TSESoftKbd=NULL;

EFI_EVENT   ActivateSoftKeyboardEvent = NULL;
VOID        *ActivateSoftKeyboardReg;
EFI_EVENT   DeActivateSoftKeyboardEvent = NULL;
VOID        *DeActivateSoftKeyboardReg;

BOOLEAN     gSoftKbdActivated=FALSE;
BOOLEAN     StringEntrySoftKbd=FALSE;
BOOLEAN     gTseSoftKbdActivated = FALSE;
UINT32      gRestoreSoftKbdX = 0;
UINT32      gRestoreSoftKbdY = 0;
DXE_MOUSE_PROTOCOL *MouseDevice=NULL;

extern UINTN gPostStatus;

VOID SignalProtocolEvent(IN EFI_GUID *ProtocolGuid);

/**@internal
    Function to display the Setup and PopUp Icon on the Screen 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSEDrawSetupBBSIcon(VOID)
{
    EFI_STATUS  Status;
    if(TSESoftKbd == NULL) {
       Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID **)&TSESoftKbd);
       if(EFI_ERROR(Status)) { 
          TSESoftKbd=NULL;
            return;
        }
     } 
        
#if SOFTKBD_ICON_SUPPORT
     if(TSESoftKbd != NULL) {
        TSESoftKbd->InitSoftKbdDrawSetupBbsIcon(TSESoftKbd);
     }
#endif
     return;
}

/**@internal
    Draws the Setup & BBS icon once
    after the Mouseprotocol got installed.

    @param  Event,
     @param      *Context

    @retval VOID
  @endinternal
**/

VOID WaitforMouseProtocol (
    IN  EFI_EVENT Event,
    IN  VOID      *Context )
{
   TSEDrawSetupBBSIcon();
   pBS->CloseEvent(Event);
   return;
}


/**@internal
    It displays the Setup and PopUp Icon on the Screen 

    @param VOID

    @retval VOID
   @endinternal
**/

VOID TSESoftKbdSetupBbsIconInit(VOID)
{
    EFI_STATUS  Status;
    EFI_GUID    MouseDriverGuid = EFI_MOUSE_DRIVER_PROTOCOL_GUID;
    VOID       *CheckEventReg = NULL;
    EFI_EVENT   CheckEvent=NULL;

    if(MouseDevice == NULL) {
        Status = gBS->LocateProtocol(&MouseDriverGuid, 
                                     NULL, 
                                    (VOID **)&MouseDevice);
        if(Status == EFI_NOT_FOUND) {
              Status=pBS->CreateEvent(EFI_EVENT_NOTIFY_SIGNAL,
                                      TPL_NOTIFY,
                                      WaitforMouseProtocol,
                                      NULL,
                                      &CheckEvent);

              if(!EFI_ERROR(Status)) {
                 Status=pBS->RegisterProtocolNotify(&MouseDriverGuid,
                                                    CheckEvent,
                                                    &CheckEventReg);

                 if(EFI_ERROR(Status))
                    return;
              }
           return;
       }
    }
    TSEDrawSetupBBSIcon();
    return;
}

#if OVERRIDE_TSEMouseStartHook
/**@internal
    Draw the SoftKeyboard in the Screen  and activate 
    the SoftKeyboard 

    @param VOID

    @retval VOID
  @endinternal
**/
VOID TSEMouseStartHook(VOID)
{

    if(gSoftKbdActivated) {
        TSESoftKbdActivate();
    }

    return;
}
#endif 

#if OVERRIDE_TSEMouseStopHook
/**@internal
    Removed the SoftKeyboard from the Screen and Deactivate 
    the SoftKeyboard 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSEMouseStopHook(VOID)
{
    return;
}
#endif

#if OVERRIDE_TSEMouseRefreshHook
/**@internal
    Redraw the SoftKeyboard Activate and DeActivate button 
    in the screen. If the SoftKeyboard already activated
    Draw the SoftKeyboard also in the screen. 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSEMouseRefreshHook(VOID)
{

    BOOLEAN Changed;
    EFI_STATUS Status;

    if (TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID**) &TSESoftKbd);
        if (EFI_ERROR(Status)) {
            TSESoftKbd = NULL;
            return;
        }    
    }

#if SOFTKBD_ICON_SUPPORT
    if (gPostStatus == TSE_POST_STATUS_IN_TSE) {
        TSESoftKbdDrawActDeactButton();
    }
#endif
    if (gSoftKbdActivated) {
        //
        // Check whether Setup Page has been changed before deactivating,
	    // this avoids flickering of SoftKeyboard when there is no change
	    // on setup screen.
        //
        Changed = TSESoftKbd->ScreenChange(TSESoftKbd);
        if (Changed) {
            TSESoftKbdDeactivate();
            TSESoftKbdActivate();
        }
    }

    return;

}
#endif

#if OVERRIDE_TSEMouseDestoryHook
/**@internal 
    Remove the SoftKeyboard from the Screen as the system going
    to boot to OS 

    @param VOID

    @retval VOID
  @endinternal
**/
VOID TSEMouseDestroyHook(VOID)
{

    EFI_STATUS Status;

    if(TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID**) &TSESoftKbd);
        if(EFI_ERROR(Status)) { 
            TSESoftKbd=NULL;
            return;
        }    
    }  

    //
    // Closing the events for Softkbd Act/Deact Icon
    //
    if (ActivateSoftKeyboardEvent != NULL){
         gBS->CloseEvent(ActivateSoftKeyboardEvent);
         ActivateSoftKeyboardEvent = NULL;
    }
    if (DeActivateSoftKeyboardEvent != NULL){
         gBS->CloseEvent(DeActivateSoftKeyboardEvent);
         DeActivateSoftKeyboardEvent = NULL;
    }
    TSESoftKbd->StopSoftKbd(TSESoftKbd);
}
#endif 

#if OVERRIDE_TSEMouseIgnoreMouseActionHook
/**@internal
    Return the SoftKeyboard Status.Initilize the SoftKeyboard Driver

    @param VOID

    @retval FALSE SoftKeyboard not Activated
    @retval TRUE SoftKeyboard Activated
  @endinternal
**/
BOOLEAN TSEMouseIgnoreMouseActionHook(VOID)
{
    return gSoftKbdActivated;    
}
#endif

#if OVERRIDE_TSEStringReadLoopEntryHook
/**@internal
    Before password prompt SoftKeyboard activated automatically 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSEStringReadLoopEntryHook(VOID)
{

    if(!gSoftKbdActivated) {

        if (gPostStatus == TSE_POST_STATUS_IN_TSE) {
            //SoftKbd get activated from TSE control
            gTseSoftKbdActivated = TRUE;
            SignalProtocolEvent(&gActivateSoftKeyboardProtocolGuid);
        } else {

            //
            //Stop Updating the Mouse Cursor
            //
            if (NULL == MouseDevice) {
                return;                
            }
            MouseDevice->StopUpdatingMouseCursor(MouseDevice);
            TSESoftKbdActivate();
            //
            //Refresh the Mouse Cursor on the Screen 
            //
            MouseDevice->RefreshMouseCursor(MouseDevice);
        }
        StringEntrySoftKbd=TRUE;             
    }

    return;
}
#endif

#if OVERRIDE_TSEStringReadLoopExitHook
/**@internal
    if the SoftKeyboard activated automatically by 
    TSEStringReadLoopEntryHook function it will be deactivated here 

    @param VOID

    @retval VOID
  @endinternal            
**/
VOID TSEStringReadLoopExitHook(VOID)
{

    if(StringEntrySoftKbd) {

		if (gPostStatus == TSE_POST_STATUS_IN_TSE) {
            //
            // Signal SoftKbdDeactivate
            //
            SignalProtocolEvent(&gDeActivateSoftKeyboardProtocolGuid);
        } else {
            //
            //Stop Updating the Mouse Cursor
            //
            if (NULL == MouseDevice) {
                return;                
            }
            MouseDevice->StopUpdatingMouseCursor(MouseDevice);
    
            TSESoftKbdDeactivate();
            //
            //Refresh the Mouse Cursor on the Screen 
            //
            MouseDevice->RefreshMouseCursor(MouseDevice);
        }
        StringEntrySoftKbd=FALSE;         
    }

    return;

}
#endif

/**@internal
    Draw the SoftKeyboard in the Screen  and activate 
    the SoftKeyboard 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSESoftKbdActivate(VOID)
{
    EFI_STATUS Status;

    if(TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID **)&TSESoftKbd);
        if(EFI_ERROR(Status)) { 
            TSESoftKbd=NULL;
            return;
        }    
    } 
    if (NULL == MouseDevice) {
        return;                
    }
    if(TSESoftKbd != NULL) {
        // If SoftKbd is activated through SoftKbdIcon, then draw it in default position.
	// Before initializing with default position store its current position. 
        if((!gTseSoftKbdActivated)) {
	    TSESoftKbd->GetPosition(TSESoftKbd, FALSE, &gRestoreSoftKbdY, &gRestoreSoftKbdX);
	    TSESoftKbd->SetPosition(TSESoftKbd, TRUE, 0, 0);
        }        
        MouseDevice->StopUpdatingMouseCursor(MouseDevice);
        TSESoftKbd->SoftKbdActivate(TSESoftKbd);
        MouseDevice->RefreshMouseCursor(MouseDevice);
        gSoftKbdActivated=TRUE;
    }    
    
    return; 
}

/**@internal
    Removed the SoftKeyboard from the Screen and Deactivate 
    the SoftKeyboard 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSESoftKbdDeactivate(VOID)
{
    EFI_STATUS Status;

    if(TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID **)&TSESoftKbd);
        if(EFI_ERROR(Status)) { 
            TSESoftKbd=NULL;
            return;
        }    
    } 
    if (NULL == MouseDevice) {
        return;                
    }
    if(TSESoftKbd != NULL) {
        MouseDevice->StopUpdatingMouseCursor(MouseDevice);
        TSESoftKbd->SoftKbdDeactivate(TSESoftKbd);
        MouseDevice->RefreshMouseCursor(MouseDevice);
        gSoftKbdActivated=FALSE;
        
        //Restore the previous position, Which was stored before activating through SoftKbdIcon
        if((!gTseSoftKbdActivated)) {
            TSESoftKbd->SetPosition(TSESoftKbd, FALSE, gRestoreSoftKbdY, gRestoreSoftKbdX);
        }       
        gTseSoftKbdActivated = FALSE;        
    } 
    return;    
}

#if SOFTKBD_ICON_SUPPORT
/**@internal
    Redraw the SoftKeyboard Activate and DeActivate button 
    in the screen. If the SoftKeyboard already activated
    Draw the SoftKeyboard also in the screen. 

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSESoftKbdDrawActDeactButton(VOID)
{
    EFI_STATUS Status;

    if(TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID**) &TSESoftKbd);
        if(EFI_ERROR(Status)) { 
            TSESoftKbd=NULL;
            return;
        }    
    } 

    if(TSESoftKbd != NULL) {
        TSESoftKbd->SoftKbdActDeactButton(TSESoftKbd);
    }   

    return;  
}
#endif //#if SOFTKBD_ICON_SUPPORT

#if OVERRIDE_TSEMouseInitHook
/**@internal
    Initialize the SoftKeyboard Driver

    @param VOID

    @retval VOID
   @endinternal
**/
VOID TSEMouseInitHook(VOID)
{

    EFI_STATUS  Status;
    EFI_GUID    MouseDriverGuid = EFI_MOUSE_DRIVER_PROTOCOL_GUID;

    if (MouseDevice == NULL) {
        Status = gBS->LocateProtocol(&MouseDriverGuid, NULL, (VOID**) &MouseDevice);
        if(EFI_ERROR(Status)) { 
            MouseDevice=NULL;
            return;
        }    
    } 

    if (TSESoftKbd == NULL) {
        Status = gBS->LocateProtocol(&gSoftKbdProtocolDriverGuid, NULL, (VOID**) &TSESoftKbd);
        if(EFI_ERROR(Status)) { 
            TSESoftKbd=NULL;
            return;
        }    
    } 

    Status = TSESoftKbd->InitializeSoftKbd(TSESoftKbd);
    if(EFI_ERROR(Status)) {
        return;
    }

    
    //
    // Create ACT and DEACT icon events only when AMITSE setup is launched
    //
    if ( ((gPostStatus == TSE_POST_STATUS_ENTERING_TSE) || (gPostStatus == TSE_POST_STATUS_IN_TSE)) && 
         (ActivateSoftKeyboardEvent == NULL) &&
         (DeActivateSoftKeyboardEvent == NULL)) {
        //
        // Create a Callback when the SoftKeyboard Activate button pressed
        //
        Status = gBS->CreateEvent(
                        EFI_EVENT_NOTIFY_SIGNAL,
                        TPL_CALLBACK,
                        ActivateSoftKeyboard,
                        NULL,
                        &ActivateSoftKeyboardEvent
                        );
    
        if (!(EFI_ERROR(Status))) {
    
             Status = gBS->RegisterProtocolNotify(
                        &gActivateSoftKeyboardProtocolGuid,
                        ActivateSoftKeyboardEvent,
                        &ActivateSoftKeyboardReg
                        );
             if ( EFI_ERROR(Status) ) {
                 return;
             }
        }
    
        //
        // Create a Callback when the SoftKeyboard Deactivate button pressed
        //
    
        Status = gBS->CreateEvent(
                EFI_EVENT_NOTIFY_SIGNAL,
                TPL_CALLBACK,
                DeActivateSoftKeyboard,
                NULL,
                &DeActivateSoftKeyboardEvent
        );
    
        if (!(EFI_ERROR(Status))) {
            Status = gBS->RegisterProtocolNotify(
                        &gDeActivateSoftKeyboardProtocolGuid,
                        DeActivateSoftKeyboardEvent,
                        &DeActivateSoftKeyboardReg
                        );
            if ( EFI_ERROR(Status) ) {
                return;
            }
        }
    }

   if (gSoftKbdActivated){
   //
   // Restore SoftKbd layout if it was activated before boot.
   //
        TSESoftKbdActivate();
   }

    return;
}    
#endif

/**@internal
    Draw the SoftKeyboard in the Screen  and activate 
    the SoftKeyboard 

    @param EFI_EVENT Event,
        VOID      *Context

    @retval VOID
   @endinternal
**/
VOID ActivateSoftKeyboard (
    EFI_EVENT Event,
    VOID      *Context)
{

    TSESoftKbdActivate();
    return;
}

/**@internal
    Removed the SoftKeyboard from the Screen and Deactivate 
    the SoftKeyboard 

    @param EFI_EVENT Event,
        VOID      *Context

    @retval VOID
   @endinternal
**/
VOID DeActivateSoftKeyboard (
    EFI_EVENT Event,
    VOID      *Context)
{
    TSESoftKbdDeactivate();
    return;
}

/**@internal
    Internal function that installs/uninstalls protocol with a specified 
    GUID and NULL interface. Such protocols can be used as event 
    signaling mechanism.
                
    @param ProtocolGuid Pointer to the protocol GUID
      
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

#if SOFTKBD_ICON_SUPPORT
/**@internal
    Returns the Softkbd icons width, height and X, Y Positions

                
    @param SoftKbdIconWidth 
    @param SoftKbdIconHeight 
    @param SoftKbdIconXPos 
    @param SoftKbdIconYPos 
    @param EscIconXPos 
    @param EscIconYPos 
      
    @retval VOID
   @endinternal
**/

VOID 
TSEGetSoftKbdIconDimensions (
    OUT INT32               *SoftKbdIconWidth,
    OUT INT32               *SoftKbdIconHeight,
    OUT INT32               *SoftKbdIconXPos,
    OUT INT32               *SoftKbdIconYPos,
    OUT INT32               *EscIconXPos,
    OUT INT32               *EscIconYPos )
{
    static EFI_GRAPHICS_OUTPUT_PROTOCOL     *gGop = NULL;
    static EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL  *SimpleTxtOut = NULL;
    UINTN                                   MaxRows;
    UINTN                                   MaxColumns;
    UINTN                                   MaxHandles; 
    UINTN                                   HandleListIdx; 
    UINTN                                   HorizontalResolution;
    UINTN                                   VerticalResolution;
    UINTN                                   DisplayStartX; 
    UINTN                                   DisplayStartY; 
    EFI_HANDLE                              *HandleList = NULL;
    EFI_STATUS                              Status;
    EFI_GUID                                EfiGraphicsOutputProtocolGuid = \
                                            EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;

    if (SimpleTxtOut == NULL) {
        Status = pBS->LocateHandleBuffer(ByProtocol,  
                            &gEfiSimpleTextOutProtocolGuid, 
                            NULL, 
                            &MaxHandles, 
                            &HandleList);
        if (!(EFI_ERROR(Status))) {
            // Find the Simpletext out Protocol produced by graphices driver
    
            for (HandleListIdx = 0; HandleListIdx < MaxHandles; HandleListIdx++) {
                Status = pBS->HandleProtocol(HandleList[HandleListIdx], 
                                            &gEfiSimpleTextOutProtocolGuid, 
                                            (VOID **)&SimpleTxtOut);
        
                if (!EFI_ERROR(Status)) {
                    Status = pBS->OpenProtocol( HandleList[HandleListIdx],
                                    &EfiGraphicsOutputProtocolGuid,
                                    NULL,
                                    NULL,
                                    HandleList[HandleListIdx],   
                                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL);        
                    if (EFI_ERROR(Status)) {
                        continue;
                    } else {
                        break;
                    }
                }
            }
    
            if (HandleListIdx >= MaxHandles) {
                //
                //Unable to Find the SimpleTextout Protocol with GraphicsOutputProtocol Installed.
                //
                SimpleTxtOut=NULL;
                return;
            }
    
            if (HandleList) {
                pBS->FreePool(HandleList);
            }
        }
    }

    Status = SimpleTxtOut->QueryMode(SimpleTxtOut, 
                                     SimpleTxtOut->Mode->Mode, 
                                     &MaxColumns, 
                                     &MaxRows );
    if (!(EFI_ERROR(Status))) {
        //
        // Locating Graphics Output Protocol
        //  
        if (gGop == NULL) {
            Status = pBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID**) &gGop);  
             if(EFI_ERROR(Status)) {
                return;
            }
    
        }
    
        HorizontalResolution = gGop->Mode->Info->HorizontalResolution;
        VerticalResolution = gGop->Mode->Info->VerticalResolution;
    
        //
        // Find where the display starts
        //  
        DisplayStartX = (HorizontalResolution - (MaxColumns*EFI_GLYPH_WIDTH)) / 2;
        DisplayStartY = (VerticalResolution - (MaxRows*EFI_GLYPH_HEIGHT)) / 2;
    
        // Updating the Softkbd icon Dimensions
        *SoftKbdIconYPos = (UINT32)DisplayStartY + 2;
        *SoftKbdIconXPos = (UINT32)(DisplayStartX + (MaxColumns*EFI_GLYPH_WIDTH)- (ACTDEACT_ICON_WIDTH+6));
    
        *EscIconYPos = (UINT32)DisplayStartY + 2;
        *EscIconXPos = (UINT32)(DisplayStartX + (MaxColumns*EFI_GLYPH_WIDTH) -
                                                (ACTDEACT_ICON_WIDTH + ESC_ICON_WIDTH + 10));
    
        *SoftKbdIconWidth = ACTDEACT_ICON_WIDTH;
        *SoftKbdIconHeight = ACTDEACT_ICON_HEIGHT;
    }
    return;
}
#endif

#if DYNAMIC_ALPHABET_KEY
//************************************************************
//   Below code is for Adding Font packages Into Hii Database
//************************************************************

/**@internal
    This function calls the functions that will install new font package in 
    HII database and also installs FONT_SIZE_CHECK_PROTOCOL

                
    @param VOID
    
    @retval VOID
   @endinternal
**/
VOID SoftKbdFontInitHook(VOID)
{
    UINT16      FontTableCount = 0;
    
    EFI_HANDLE  FontSizeProtocolHandle = NULL;
    EFI_GUID    FontSizeProtocolGuid = EFI_FONT_SIZE_PROTOCOL_GUID;
    EFI_STATUS  Status;

    Status = pBS->AllocatePool (EfiBootServicesData,
                                sizeof(FONT_SIZE_CHECK_PROTOCOL),
                                (VOID**)&FontSizeChk);
	ASSERT_EFI_ERROR(Status);
    pBS->SetMem(FontSizeChk, sizeof (FONT_SIZE_CHECK_PROTOCOL), 0); 

    FontSizeChk->NumOfFonts = 0;

    Status = pBS->InstallProtocolInterface(&FontSizeProtocolHandle,
                                           &FontSizeProtocolGuid,
                                           EFI_NATIVE_INTERFACE,
                                           FontSizeChk);
    if(EFI_ERROR(Status)) {
    	pBS->FreePool (FontSizeChk);
    	ASSERT_EFI_ERROR(Status);
    	return ;
    }


    // Set Font table and insert proportional fonts
    FontTableCount	= SoftKbdFontTableSz / sizeof( APP_FONT_TABLE );
    
    FontSizeChk->NumOfFonts = FontTableCount - 1;
    if (FontSizeChk->NumOfFonts != 0) {
    	Status = pBS->AllocatePool (EfiBootServicesData,
                                   (UINTN)FontSizeChk->NumOfFonts,
                                   (VOID**)&FontSizeChk->FontSizeCollection
								   );
    	ASSERT_EFI_ERROR(Status);
    	pBS->SetMem(FontSizeChk->FontSizeCollection, (UINTN)FontSizeChk->NumOfFonts, 0);
	}
    Status = TSECreateFontTable();
    if(EFI_SUCCESS == Status) {	    
       Status = TSEInsertProportionalFonts();
	   ASSERT_EFI_ERROR(Status);
    }
    return;
}

/**@internal
    Removes all packages from HII database of given type

    @param UINT8 PackType - Hii Package Type

    @retval EFI_SUCCESS  successfully removed all packages of
                         given type from HII database
    @return EFI_ERROR
   @endinternal
**/
EFI_STATUS TSERemovePackByType ( 
    UINT8 PackType )
{
    EFI_STATUS Status ;
    UINTN HandleBufferSize = 0x100;
    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = ( EFI_HII_DATABASE_PROTOCOL * )NULL;
    EFI_HII_HANDLE *HandleList = ( EFI_HII_HANDLE * )NULL;

    //Locates the HiiDatabase Protocol
    Status = gBS->LocateProtocol( &gEfiHiiDatabaseProtocolGuid, NULL, ( VOID ** )&HiiDatabase );
    if( EFI_ERROR( Status ) ){
        goto DONE;
    }

    HandleList = ( EFI_HII_HANDLE * )EfiLibAllocateZeroPool( HandleBufferSize );
    if( HandleList == NULL ){
        goto DONE;
    }

    Status = HiiDatabase->ListPackageLists( HiiDatabase, PackType, NULL, &HandleBufferSize, HandleList );
    if( Status == EFI_SUCCESS ){ //Update the existing package in the system
        UINTN i = 0;
        UINTN NumOfHandles = HandleBufferSize / sizeof( VOID* );
        for( i = 0; i < NumOfHandles; i++ ){
            Status = HiiDatabase->RemovePackageList( HiiDatabase, HandleList[i] );
        }
    }
    MemFreePointer((VOID**)&HandleList );

DONE:
    return Status;
}

/**@internal
    Assemble EFI_HII_PACKAGE_LIST according to the passed in packages.

    @param NumberOfPackages - Number of packages to add
    @param *GuidId - Package GUID

    @retval *PackageListHeader - Pointer of EFI_HII_PACKAGE_LIST_HEADER.
    
   @endinternal
**/
EFI_HII_PACKAGE_LIST_HEADER *
EFIAPI
TSEPrepareHiiPackageList (
    IN UINTN                    NumberOfPackages,
    IN EFI_GUID                 *GuidId,
  ...
  )
{
    VA_LIST                     Marker;
    EFI_HII_PACKAGE_LIST_HEADER *PackageListHeader = (EFI_HII_PACKAGE_LIST_HEADER *)NULL;
    UINT8                       *PackageListData = (UINT8 *)NULL;
    UINT32                      PackageListLength;
    UINT32                      PackageLength;
    EFI_HII_PACKAGE_HEADER      PackageHeader;
    UINT8                       *PackageArray = (UINT8 *)NULL;
    UINTN                       Index;
    
    PackageListLength = sizeof (EFI_HII_PACKAGE_LIST_HEADER);
  
    VA_START (Marker, GuidId);
    for (Index = 0; Index < NumberOfPackages; Index++) {
        pBS->CopyMem(&PackageLength, VA_ARG (Marker, VOID *), sizeof (UINT32));
        PackageListLength += (PackageLength - sizeof (UINT32));
    }
    VA_END (Marker);
    
    // Include the lenght of EFI_HII_PACKAGE_END
    PackageListLength += sizeof (EFI_HII_PACKAGE_HEADER);
    PackageListHeader = (EFI_HII_PACKAGE_LIST_HEADER *)EfiLibAllocateZeroPool(PackageListLength * sizeof(UINT8));
      //ASSERT_STATUS(PackageListHeader == NULL);
    pBS->CopyMem(&PackageListHeader->PackageListGuid, GuidId, sizeof (EFI_GUID));
    PackageListHeader->PackageLength = PackageListLength;
    
    PackageListData = ((UINT8 *) PackageListHeader) + sizeof (EFI_HII_PACKAGE_LIST_HEADER);
    VA_START (Marker, GuidId);
    for (Index = 0; Index < NumberOfPackages; Index++) {
        PackageArray = (UINT8 *) VA_ARG (Marker, VOID *);
        pBS->CopyMem(&PackageLength, PackageArray, sizeof (UINT32));
        PackageLength  -= sizeof (UINT32);
        PackageArray += sizeof (UINT32);
        pBS->CopyMem(PackageListData, PackageArray, PackageLength);
        PackageListData += PackageLength;
    }
    VA_END (Marker);
    
      // Append EFI_HII_PACKAGE_END
    PackageHeader.Type = EFI_HII_PACKAGE_END;
    PackageHeader.Length = sizeof (EFI_HII_PACKAGE_HEADER);
    pBS->CopyMem(PackageListData, &PackageHeader, PackageHeader.Length);
    
    return PackageListHeader;
}

/**@internal
    Create a new HII package with input data and inserts in the
    HII database

    @param *NewPack - Package data
    @param Guid - GUID for the new package to be installed

    @retval EFI_HII_HANDLE Handle - Handle for the newly installed packagelist.
    
   @endinternal
**/
EFI_HII_HANDLE TSEInsertNewPackage (
    UINT8* NewPack, 
	EFI_GUID Guid )
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_HII_HANDLE Handle = (EFI_HII_HANDLE )NULL;
    EFI_HII_PACKAGE_LIST_HEADER *PackageList = (EFI_HII_PACKAGE_LIST_HEADER *)NULL;
    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = (EFI_HII_DATABASE_PROTOCOL *)NULL;

    if(NewPack == NULL) {
        return 0;
    }
    //Locates the HiiDatabase Protocol
    Status = gBS->LocateProtocol (&gEfiHiiDatabaseProtocolGuid, NULL, (VOID **)&HiiDatabase);
    if (EFI_ERROR (Status)){
           return 0;
    }

    PackageList = TSEPrepareHiiPackageList(1, &Guid, NewPack);
    Status = HiiDatabase->NewPackageList(HiiDatabase, PackageList, NULL, (VOID **)&Handle);
    if(EFI_ERROR (Status)){
        return 0;
    }
   	MemFreePointer((VOID**)&PackageList);

   	return Handle;
}

/**@internal
    This function calls TSEInsertNewPackage function which adds the font 
    package into HII database
                
    @param VOID

    @return EFI_STATUS
   @endinternal
**/
EFI_STATUS TSEInsertProportionalFonts()
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 Index = 0;
    UINT8 * FontData = ( UINT8 * ) NULL;
    EFI_HANDLE Handle = ( EFI_HANDLE ) NULL;
    

    TSERemovePackByType(EFI_HII_PACKAGE_FONTS);

    while (SoftKbdFontTable[Index].FontSize != 0xFF ) {
        //insert into hii database
        Handle = TSEInsertNewPackage( SoftKbdFontTable[Index].FontData, SoftKbdFontTable[Index].PkgGUID );
        if(Handle != NULL){
            Status = EFI_SUCCESS;
        }
       	MemFreePointer((VOID**)&FontData);
        FontData = (UINT8 *)NULL;
        Handle = (EFI_HANDLE)NULL;
        Index++;
    }
    return Status;
}

/**@internal
    This function calls TSEGetFontData to get the font info and creates a 
    font table having the details of the fonts
                
    @param VOID

    @return EFI_STATUS
   @endinternal
**/
EFI_STATUS TSECreateFontTable(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 Index = 0;
    UINT8* ImageData = ( UINT8 * ) NULL;
    UINT8* FontPkgData = ( UINT8 * ) NULL;
    
    UINT16 FontNameLen;
    CHAR16* FontName = NULL;

    while (SoftKbdFontTable[Index].FontSize != 0xFF ) {
        
        FontNameLen = 0;
        ImageData = ( UINT8* ) NULL;
        Status = TSEGetFontData(SoftKbdFontTable[Index].InfGUID, &SoftKbdFontTable[Index].FontData);
        if( EFI_ERROR( Status )) {
            Status = EFI_SUCCESS;
            continue;
        }

        FontPkgData = SoftKbdFontTable[Index].FontData; //move the offsets to get the font details such as font type, size and name.
        //move to the pointer to the offset where font size is available.
        FontPkgData = ( UINT8* ) (FontPkgData + (sizeof( EFI_HII_PACKAGE_LIST_HEADER ) - sizeof(EFI_GUID))+ sizeof( EFI_HII_PACKAGE_HEADER ) + 
            sizeof( UINT32 ) + sizeof( UINT32 ) + sizeof(UINT16)); //HdrSize + GlyphBlockOffset + Cell. Width

        //Font Size
        pBS->CopyMem(&SoftKbdFontTable[Index].FontSize, FontPkgData, sizeof( UINT16 )); // Cell.Height which is the overall height of the font
                                                                                //is the actual size of the font
        FontSizeChk->FontSizeCollection[Index] = SoftKbdFontTable[Index].FontSize;

        //move to the pointer to the offset where font style is available.
        FontPkgData = ( UINT8* )(FontPkgData + sizeof( UINT16 ) + (3*sizeof( INT16 )) ); //Cell.Height + Cell.OffsetX + Cell.OffsetY + Cell. AdvanceX
        pBS->CopyMem(&SoftKbdFontTable[Index].FontStyle, FontPkgData, sizeof( EFI_HII_FONT_STYLE )); //Font Style
        FontPkgData = ( UINT8* )(FontPkgData + sizeof( EFI_HII_FONT_STYLE ));


        //font name begins from here. find the font name length till NULL pointer is encountered
        FontName = (CHAR16*)FontPkgData;
        while(*FontPkgData != '\0') {
            FontNameLen++;
            FontPkgData = ( UINT8* )(FontPkgData + sizeof( UINT16 ));
        }
        SoftKbdFontTable[Index].FontName = EfiLibAllocateZeroPool((FontNameLen + 1) * sizeof( CHAR16 ));
        pBS->CopyMem(SoftKbdFontTable[Index].FontName, FontName, (FontNameLen) * sizeof( CHAR16 )); //Font Name
        
        MemFreePointer( (VOID **)&ImageData );
        FontPkgData = ( UINT8 * ) NULL;
        Index++;
    }
    return Status;
}

/**
    This function will get the font data from the font pack. Inserts pack 
    list header structure to the data, if in case the pack does not have it

    @param PkgGUID
    @param **pFontData

    @return EFI_STATUS

**/
EFI_STATUS TSEGetFontData (
    EFI_GUID PkgGUID, 
	UINT8 **pFontData )
{  
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN DataLen = 0;
    UINT32 PkgLength = 0;
    UINT8 Type = 0;
    UINT8* ImageData = ( UINT8 * ) NULL;
    UINT8* FontPkgData = ( UINT8 * ) NULL;

    GetSoftKbdFontDataFromFV(&PkgGUID, (VOID **)&ImageData, &DataLen); //read the data from the font pack
    if( ( NULL == ImageData) || ( 0 == DataLen ) ){
        return EFI_UNSUPPORTED;
    }
    FontPkgData = ImageData;

    //Read assuming that the pack begins with Package Header and insert Package List Hdr to the data
    pBS->CopyMem(&PkgLength, FontPkgData, sizeof(EFI_HII_PACKAGE_HEADER) -  sizeof(UINT8)); 
    FontPkgData = ( UINT8* )(FontPkgData + (sizeof(EFI_HII_PACKAGE_HEADER) -  sizeof(UINT8)));

    pBS->CopyMem(&Type, FontPkgData, sizeof(UINT8));
    FontPkgData = ( UINT8* )(FontPkgData + sizeof(UINT8));

    if(EFI_HII_PACKAGE_FONTS == Type) { //this confirms that the pack begins with Package Header.
        //hence insert Package List Hdr to the begining of the font data 
        PkgLength = PkgLength + (sizeof(EFI_HII_PACKAGE_LIST_HEADER) - sizeof(EFI_GUID));
        *pFontData = (UINT8*)EfiLibAllocateZeroPool(PkgLength);
        if( !*pFontData ) {
            return EFI_OUT_OF_RESOURCES;
        }
        pBS->CopyMem(*pFontData, &PkgLength, sizeof(UINT32));
        pBS->CopyMem(*pFontData + sizeof(UINT32), ImageData, DataLen);
    }
    else {//some packs may already contain Package List Header, 
        //hence move the offset to find the type from Package Header and confirm it
        FontPkgData = FontPkgData + (sizeof(EFI_HII_PACKAGE_HEADER) - sizeof(UINT8));
        pBS->CopyMem(&Type, FontPkgData, sizeof(UINT8));
        if(EFI_HII_PACKAGE_FONTS == Type) {
            *pFontData = (UINT8*)EfiLibAllocateZeroPool(DataLen);
            if( !*pFontData ) {
                return EFI_OUT_OF_RESOURCES;
            }
            pBS->CopyMem(*pFontData, ImageData, DataLen);
        }
        else { //invalid pack
            return EFI_UNSUPPORTED;
        }
    }
        
    return Status;
}
/**@internal
    Return the Font package named FileNameGuid into Image
    and return it's size in ImageSize. All Firmware Volumes (FV)
    in the system are searched for the file name.

    @param FileNameGuid  Guid value of the font package to retrieve from the FV(s).
    @param Image         Pointer to return font data.
                         If NULL, a buffer will be allocated.
    @param ImageSize     Size of the font package in bytes. Zero if no image found.

    @retval EFI_SUCCESS          Image and ImageSize are valid.
    @retval EFI_BUFFER_TOO_SMALL Image not big enough. ImageSize has required size
    @retval EFI_NOT_FOUND        FileNameGuid not found
@endinternal
**/
EFI_STATUS
GetSoftKbdFontDataFromFV ( IN EFI_GUID *FileNameGuid, OUT VOID **Image, OUT UINTN *ImageSize )
{
    EFI_STATUS                    Status;
    UINTN                         NumberOfFvHandles;
    EFI_HANDLE                    *FvHandles = NULL;
    UINTN                         Index;
    UINT32                        AuthenticationStatus;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *Fv = NULL;


    Status = pBS->LocateHandleBuffer (
                  ByProtocol, 
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,  
                  &NumberOfFvHandles, 
                  &FvHandles );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    for (Index = 0; Index < NumberOfFvHandles; Index++)
    {
        Status = pBS->HandleProtocol (
                   FvHandles[Index],
                   &gEfiFirmwareVolume2ProtocolGuid,
                   (VOID **) &Fv
                   );
        
        if (EFI_ERROR(Status)) continue;

        Status = Fv->ReadSection (
                  Fv,
                  FileNameGuid,
                  EFI_SECTION_RAW,
                  0,
                  Image,
                  ImageSize,
                  &AuthenticationStatus
                  );

        if (!EFI_ERROR (Status))
        {
            pBS->FreePool(FvHandles);
            return EFI_SUCCESS;
        }
        else if (Status == EFI_BUFFER_TOO_SMALL) 
        {
            pBS->FreePool(FvHandles);
            return EFI_BUFFER_TOO_SMALL;
        }
    }

    pBS->FreePool(FvHandles);
    return EFI_NOT_FOUND;
}
#endif
