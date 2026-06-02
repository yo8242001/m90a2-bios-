//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  DXE instance of the DebugPrintErrorLevelLib library class.

  Debug Print Error Level library instance that retrieves the current error 
  level from user configuration. This generic library instance sets/configures
  the setting of the debug print error level mask for the module
**/

#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Protocol/AmiDebugPrintErrorLevelService.h>

AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PROTOCOL *gAmiDebugPrintServiceProtocol = NULL;

static EFI_SYSTEM_TABLE  *gThisSystemTable =  NULL;

EFI_EVENT   gProtocolNotificationEvent = NULL;

/**
  The function locates AmiDebugPrintErrorLevelService Protocol instance in global variable
 */
VOID
GetAmiDebugPrintErrorLevelServiceProtocolInstance (VOID)
{
    EFI_STATUS  Status;

    if (gAmiDebugPrintServiceProtocol == NULL) {
        Status = gThisSystemTable->BootServices->LocateProtocol(
                    &gAmiDebugPrintErrorLevelServiceProtocolGuid, 
                    NULL, 
                    (VOID**)&gAmiDebugPrintServiceProtocol);
    }
}

/**
  Returns the debug print error level mask for the current module.

  @return  Debug print error level mask for the current module.
**/
UINT32
EFIAPI
GetDebugPrintErrorLevel (
  VOID
  )
{
  // Retrieve the current debug print error level mask for the module from PcdDebugPrintErrorLevel.
  return PcdGet32 (PcdDebugPrintErrorLevel);

}

/**
  Sets/Configure the debug print error level mask for the current module.

  @param   ErrorLevel     Debug Print Error Level mask to be Set/Configured for the current module

  @retval  TRUE           The debug print error level mask was sucessfully set.
  @retval  FALSE          The debug print error level mask could not be set.
**/
BOOLEAN
EFIAPI
SetDebugPrintErrorLevel (
  UINT32  ErrorLevel
  )
{

    // Set/Configure the current debug print error level mask for the module in PcdDebugPrintErrorLevel
    PcdSet32 (PcdDebugPrintErrorLevel, ErrorLevel);

    // Get Ami debug Print Error Level protocol instance
    GetAmiDebugPrintErrorLevelServiceProtocolInstance ();

    // Set/Configure the current debug print error level mask for the module in User configuration
    if (gAmiDebugPrintServiceProtocol == NULL) {
        EFI_STATUS      Status;
        // Set User Error Level for this module
        Status = gAmiDebugPrintServiceProtocol->SetPrintErrorLevel (gAmiDebugPrintServiceProtocol, &gEfiCallerIdGuid, ErrorLevel);
        if (!EFI_ERROR(Status)) {
            return TRUE;
        }
    } 

    return FALSE;
}

/**
  The function retrieves the current debug print error level mask for the module 
  from User configuration and sets the mask in PcdDebugPrintErrorLevel
 */

VOID
EFIAPI
SetModuleDebugPrintErrorLevel (
  VOID
  )
{
    EFI_STATUS                              Status;
    UINT32                                  PrintErrorLevel;


    // Get the current debug print error level mask for the module from PcdDebugPrintErrorLevel
    PrintErrorLevel = PcdGet32 (PcdDebugPrintErrorLevel);

    // Get the current debug print error level mask for the module from User configuration
    Status = gAmiDebugPrintServiceProtocol->GetPrintErrorLevel (gAmiDebugPrintServiceProtocol, &gEfiCallerIdGuid, &PrintErrorLevel);
    if (!EFI_ERROR(Status)) {
        // Set/Configure the user debug print error level mask for the module in PcdDebugPrintErrorLevel
        PrintErrorLevel = PcdSet32 (PcdDebugPrintErrorLevel, PrintErrorLevel);
    }

    return;
}

/**
  Notification callback for AmiDebugPrintErrorLevelService Protocol

  @param   Event        The Event this notify function registered to.
  @param   Context      Context passed in while registering notification

**/
VOID
EFIAPI
AmiDebugPrintErrorLevelServiceProtocolNotification (
  IN EFI_EVENT        Event,
  IN VOID             *Context )
{

    // Get Ami debug Print Error Level protocol instance
    GetAmiDebugPrintErrorLevelServiceProtocolInstance ();
    if (gAmiDebugPrintServiceProtocol == NULL) {
        return;
    }

    // Close Event
    if (Event) {
        gThisSystemTable->BootServices->CloseEvent (Event);
    }

    // Change Debug Print Error Level for Module
    SetModuleDebugPrintErrorLevel ();

    return;
}

/**
    The constructor function locates AmiDebugPrintErrorLevelService protocol.
    If the protocol is available, set debug print error level PCD based on user configuration.
    Else, register notification for the protocol

    @param ImageHandle      The firmware allocated handle for the EFI image.
    @param SystemTable      A pointer to the EFI System Table.

    @return EFI_STATUS
    @retval EFI_SUCCESS     The constructor always returns EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
AmiDebugPrintErrorLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable )
{

    EFI_STATUS Status;

    // Update global variable
    gThisSystemTable = SystemTable;

    // Locate the AmiDebugPrintErrorLevel Service protocol.
    GetAmiDebugPrintErrorLevelServiceProtocolInstance ();
    // If the Protocol is not available, register protocol notification
    if (gAmiDebugPrintServiceProtocol == NULL) {

        VOID        *ProtocolNotifyId = NULL;

        // Create the event
        Status = SystemTable->BootServices->CreateEvent (
                        EVT_NOTIFY_SIGNAL,
                        TPL_CALLBACK,
                        AmiDebugPrintErrorLevelServiceProtocolNotification,
                        NULL,
                        &gProtocolNotificationEvent
                        );
        ASSERT_EFI_ERROR (Status);

        // Register for protocol notifications on this event
        Status = SystemTable->BootServices->RegisterProtocolNotify (
                        &gAmiDebugPrintErrorLevelServiceProtocolGuid,
                        gProtocolNotificationEvent,
                        &ProtocolNotifyId
                        );
        ASSERT_EFI_ERROR (Status);
    } else {
        // Change Debug Print Error Level for Module if the protocol is available
        SetModuleDebugPrintErrorLevel ();
    }

    return EFI_SUCCESS;
}

/**
  The destructor function closes the event created by constructor if any.

  @param  ImageHandle   The firmware allocated handle for the EFI image.
  @param  SystemTable   A pointer to the EFI System Table.
  
  @retval EFI_SUCCESS   The destructor completed successfully.
  @retval Other value   The destructor did not complete successfully.

**/
EFI_STATUS
EFIAPI
AmiDebugPrintErrorLibDestructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable )
{
    EFI_STATUS      Status = EFI_SUCCESS;

    // Close Event if created in constructor
    if (gProtocolNotificationEvent) {
        Status = SystemTable->BootServices->CloseEvent (gProtocolNotificationEvent);
    }

    return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
