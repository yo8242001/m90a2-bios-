//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SoftKbdRestore.c
    It supports protocol which restores the SoftKbd Screen  
    or remove it.

**/

//----------------------------------------------------------------------------

#include    <Efi.h>
#include    <AmiDxeLib.h>
#include    <Protocol/MouseProtocol.h>
#include    <Protocol/SoftKbdProtocol.h>
#include    <Protocol/SoftKbdRestoreProtocols.h>
//----------------------------------------------------------------------------

#define GLYPH_HEIGHT 19

#ifndef EFI_MOUSE_DRIVER_PROTOCOL_GUID
#ifdef AMI_MOUSE_PROTOCOL_GUID
#define EFI_MOUSE_DRIVER_PROTOCOL_GUID AMI_MOUSE_PROTOCOL_GUID
#endif
#endif


EFI_GUID            gSoftKbdRestoreGuid = EFI_SOFT_KBD_RESTORE_PROTOCOL_GUID;
EFI_GUID            gMouseGuid          = EFI_MOUSE_DRIVER_PROTOCOL_GUID;
EFI_GUID            gSoftKbdGuid        = EFI_SOFT_KBD_PROTOCOL_GUID;
EFI_EVENT           gSoftKbdEvent       = NULL;
SOFT_KBD_PROTOCOL   *gSoftKbdProtocol;
DXE_MOUSE_PROTOCOL  *gMouseProtocol;
INT32               gCurPositionX;
INT32               gCurPositionY;
INT32               gCurPositionZ;
INT32               gPrevPositionX;
INT32               gPrevPositionY;
INT32               gPrevPositionZ;
static EFI_EVENT    gLocateSoftKbdEvent;
VOID                *gLocateSoftKbdReg;
static EFI_EVENT    gLocateMouseDriverEvent;
VOID                *gLocateMouseDriverReg;

EFI_STATUS 
EFIAPI
SoftKbdRestoreActivate ( 
    IN SOFT_KBD_RESTORE_PROTOCOL    *This 
);

EFI_STATUS 
EFIAPI
SoftKbdRestoreDeactivate ( 
    IN SOFT_KBD_RESTORE_PROTOCOL    *This 
);

VOID 
EFIAPI
SoftKbdNotify (
    EFI_EVENT Event,
    VOID      *Context 
);

VOID 
EFIAPI
LocateSoftKbdProtocol (
    IN  EFI_EVENT    Event,
    IN  VOID         *Context
);

VOID 
EFIAPI
LocateMouseProtocol (
    IN  EFI_EVENT    Event,
    IN  VOID         *Context
);

/**@internal
    This function installs the SoftKbdRestoreProtocol
        
    @param ImageHandle - The handle on which the interface is installed
    @param SystemTable Pointer ro system table      
         
    @retval EFI_SUCCESS   Installed SoftKbdRestoreProtocol

    @note  Here is the control flow of this function:
        1. Initialize Ami Lib.
        2. Install SoftKbd Restore Protocol
        3. Return EFI_SUCCESS.
  @endinternal
**/ 

EFI_STATUS
EFIAPI
SoftKbdRestoreEntryPoint (
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable )
{
    EFI_STATUS                      Status;
    SOFT_KBD_RESTORE_PROTOCOL       *SoftKbdRestoreProtocol = NULL;

    InitAmiLib(ImageHandle,SystemTable);

    Status = pBS->AllocatePool (EfiBootServicesData, \
                                sizeof(SOFT_KBD_RESTORE_PROTOCOL), \
                                (VOID**)&SoftKbdRestoreProtocol);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    // Get SoftKeyboard Protocol interface .
    Status = pBS->LocateProtocol(
                    &gSoftKbdGuid,
                    NULL,
                    (VOID**) &gSoftKbdProtocol);

    if ( EFI_ERROR(Status) ) {
        Status = RegisterProtocolCallback( &gSoftKbdGuid, 
                                            LocateSoftKbdProtocol, 
                                            (UINTN)NULL, 
                                            &gLocateSoftKbdEvent, 
                                            &gLocateSoftKbdReg );
        ASSERT_EFI_ERROR(Status);                                        
    }
    // Get Mouse Driver Protocool interface .
    Status = pBS->LocateProtocol(
                    &gMouseGuid,
                    NULL,
                    (VOID**) &gMouseProtocol);

    if ( EFI_ERROR(Status) ) {
        Status = RegisterProtocolCallback( &gMouseGuid, 
                                            LocateMouseProtocol, 
                                            (UINTN)NULL, 
                                            &gLocateMouseDriverEvent, 
                                            &gLocateMouseDriverReg );
        ASSERT_EFI_ERROR(Status);
    }
    
    pBS->SetMem(SoftKbdRestoreProtocol, sizeof (SOFT_KBD_RESTORE_PROTOCOL), 0);

    SoftKbdRestoreProtocol->SoftKbdRestoreActivate=SoftKbdRestoreActivate;
    SoftKbdRestoreProtocol->SoftKbdRestoreDeactivate=SoftKbdRestoreDeactivate;
    SoftKbdRestoreProtocol->ActivateStatus = FALSE;

    Status = pBS->InstallProtocolInterface(&ImageHandle,
                                           &gSoftKbdRestoreGuid,
                                           EFI_NATIVE_INTERFACE,
                                           SoftKbdRestoreProtocol);
    if (EFI_ERROR(Status)) {
    	pBS->FreePool(SoftKbdRestoreProtocol);
    }
    return Status;   
}

/**
    It will create a timer which will check the screen corruption.

        
    @param This - SOFT_KBD_RESTORE_PROTOCOL instance

    @retval EFI_SUCCESS Created a timer event to check screen corruption

**/ 
EFI_STATUS 
EFIAPI
SoftKbdRestoreActivate ( 
    IN SOFT_KBD_RESTORE_PROTOCOL    *This 
)
{

    EFI_STATUS              Status;

    if(gSoftKbdProtocol->SoftKbdActive) {

        if(gSoftKbdEvent== NULL) {
            Status = pBS->CreateEvent ( EFI_EVENT_TIMER | EFI_EVENT_NOTIFY_SIGNAL,
                                        TPL_NOTIFY, 
                                        SoftKbdNotify, 
                                        gSoftKbdProtocol, 
                                        &gSoftKbdEvent);
            if (EFI_ERROR(Status)) {
                 return Status;
            }
             Status = pBS->SetTimer ( gSoftKbdEvent, TimerPeriodic, 300000 );
            if (EFI_ERROR(Status)) {
                return Status;
            }
        
            if(gMouseProtocol !=NULL) {
                gMouseProtocol->GetCoordinates( gMouseProtocol, \
                                                &gPrevPositionX, \
                                                &gPrevPositionY, \
                                                &gPrevPositionZ);
            }
        }
       
        This->ActivateStatus = TRUE;
    }
    return EFI_SUCCESS;
}

/**
    It will stop the timer.
	  
    @param This SOFT_KBD_RESTORE_PROTOCOL instance   

    @retval EFI_SUCCESS Stopped the Timer event

**/ 
EFI_STATUS 
EFIAPI
SoftKbdRestoreDeactivate ( 
    IN SOFT_KBD_RESTORE_PROTOCOL    *This 
)
{

    EFI_STATUS              Status;

    if(gSoftKbdEvent != NULL) {
        Status = pBS->SetTimer(gSoftKbdEvent, TimerCancel, 0);
        ASSERT_EFI_ERROR(Status);
        Status = pBS->CloseEvent(gSoftKbdEvent);
		ASSERT_EFI_ERROR(Status);
        gSoftKbdEvent=NULL;
        gPrevPositionX = gPrevPositionY = gPrevPositionZ = 0;
        gCurPositionX = gCurPositionY = gCurPositionZ = 0;
    }
    
    This->ActivateStatus = FALSE;

    return EFI_SUCCESS;
}

/**@internal
    It is the timer event that will redraw the softkeyboard 
    periodically
       
    @param Event 
    @param Context 

    @retval VOID
   @endinternal
**/

VOID 
EFIAPI
SoftKbdNotify (
    EFI_EVENT Event,
    VOID      *Context 
)
{
    BOOLEAN                 Changed = FALSE;
    UINT32                  SoftKbdStartX;
    UINT32                  SoftKbdStartY;
    UINT32                  SoftKbdWidth;
    UINT32                  SoftKbdHeight;

    //
    // If softkeyboard is not activated then return
    //
    if(!gSoftKbdProtocol->SoftKbdActive) 
        return;


    //
    // Return if Mouse is moving.
    //
    gMouseProtocol->GetCoordinates( gMouseProtocol, \
                                    &gCurPositionX, \
                                    &gCurPositionY, \
                                    &gCurPositionZ);

    if((gCurPositionX != gPrevPositionX) || \
        (gCurPositionY != gPrevPositionY) || \
        (gCurPositionZ != gPrevPositionZ)) {
        gMouseProtocol->GetCoordinates( gMouseProtocol, \
                                        &gPrevPositionX, \
                                        &gPrevPositionY,
                                        &gPrevPositionZ);

        return;
    }

    gSoftKbdProtocol->GetPosition( gSoftKbdProtocol, \
                                   FALSE , \
                                   &SoftKbdStartY, \
                                   &SoftKbdStartX);
    gSoftKbdProtocol->GetDimension( gSoftKbdProtocol, \
                                    &SoftKbdWidth, \
                                    &SoftKbdHeight);

    //
    // If Mouse is inside the softKeyboard layout then stop the mouse
    //
    if((( (INT32)gCurPositionX > (INT32)(SoftKbdStartX- GLYPH_HEIGHT))&&\
        ((INT32)gCurPositionY > (INT32)(SoftKbdStartY-(2*GLYPH_HEIGHT))))&& \
        (((INT32)gCurPositionX < (INT32)(SoftKbdStartX+SoftKbdWidth))&&\
        ((INT32)gCurPositionY < (INT32)(SoftKbdStartY + SoftKbdHeight))) ) {

        gMouseProtocol->StopUpdatingMouseCursor(gMouseProtocol);
    }

    //
    // Check if softKeyboard layout is corrupted
    //
    Changed = gSoftKbdProtocol->ScreenChange(gSoftKbdProtocol);
    if (Changed) {

        //
        // Redraw the softKeyboard
        //
        gSoftKbdProtocol->SoftKbdDeactivate(gSoftKbdProtocol);
        gSoftKbdProtocol->SoftKbdActivate(gSoftKbdProtocol);
    }

    //
    // If Mouse is inside the softKeyboard layout then refresh the mouse
    //
    if((( (INT32)gCurPositionX > (INT32)(SoftKbdStartX- GLYPH_HEIGHT))&&\
        ((INT32)gCurPositionY > (INT32)(SoftKbdStartY-(2*GLYPH_HEIGHT))))&& \
        (((INT32)gCurPositionX < (INT32)(SoftKbdStartX+SoftKbdWidth))&&\
        ((INT32)gCurPositionY < (INT32)(SoftKbdStartY + SoftKbdHeight))) ) {
        gMouseProtocol->RefreshMouseCursor(gMouseProtocol);
    }
}

/**@internal
    Notification Function which Locates the Softkbd Protocol   
    if in case the SoftKbdRestore module is dispatched before the
    Softkbd Driver.
        
    @param Event 
    @param Context 
         
    @retval VOID
   @endinternal
**/
VOID
EFIAPI
LocateSoftKbdProtocol (
    IN EFI_EVENT   Event, 
    IN VOID       *Context )
{
    EFI_STATUS  Status;
    
    if (NULL == gSoftKbdProtocol ) {
        Status = pBS->LocateProtocol(
                        &gSoftKbdGuid,
                        NULL,
                        (VOID**) &gSoftKbdProtocol);
        if (EFI_ERROR(Status)) gSoftKbdProtocol = NULL;
    }

}

/**@internal
    Notification Function which Locates the Mouse driver Protocol   
    if in case the SoftKbdRestore module is dispatched before the
    Mouse Driver.
         
    @param Event 
    @param Context 
         
    @retval VOID
   @endinternal
**/
VOID
EFIAPI
LocateMouseProtocol (
    IN EFI_EVENT   Event, 
    IN VOID       *Context )
{
    EFI_STATUS  Status;
    
    if (NULL == gMouseProtocol ) {
        Status = pBS->LocateProtocol(
                        &gMouseGuid,
                        NULL,
                        (VOID**) &gMouseProtocol);
        if (EFI_ERROR(Status)) gMouseProtocol = NULL;
    }

}
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
