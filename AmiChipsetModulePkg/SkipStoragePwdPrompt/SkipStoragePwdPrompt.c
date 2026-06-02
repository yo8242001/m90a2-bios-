//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SkipStoragePwdPrompt.c

**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Protocol/DevicePath.h>

VOID       *HddRegistration = NULL;
VOID       *OpalRegistration = NULL;
EFI_EVENT  SkipHddPwdPromptEvent;
EFI_EVENT  SkipOpalPwdPromptEvent;

/**
    Installs gAmiKeepDeviceLockedProtocolGuid on not OPAL device handle.
    
    @param Event   - signaled event
    @param Context - pointer to event context

    @retval   VOID
**/
VOID
EFIAPI
SkipHddPwdPromptCallbackFunction (
  EFI_EVENT  Event,
  VOID      *Context
  )
{    
  EFI_STATUS                      Status;
  UINTN                           BufferSize = sizeof(EFI_HANDLE);
  EFI_HANDLE                      Handle;

  if (!(PcdGetBool (PcdSkipHddPasswordPrompt))) {
    DEBUG((DEBUG_INFO, "SkipHddPwdPromptCallbackFunction:: Do not skip Password Prompt.\n"));            
    return;
  }    

  //  
  // Locate Handle of gAmiHddSecurityProtocolGuid.
  //  
  Status = gBS->LocateHandle (
                  ByRegisterNotify,
                  NULL,
                  HddRegistration,
                  &BufferSize,
                  &Handle 
                  );
  ASSERT_EFI_ERROR(Status);

  ASSERT_EFI_ERROR(Status);    
  DEBUG((DEBUG_INFO, "SkipHddPwdPromptCallbackFunction:: HDD Handle = %x.\n",Handle));
  //  
  // Install gAmiKeepDeviceLockedProtocolGuid on Opal controller handle.
  //   
  Status = gBS->InstallMultipleProtocolInterfaces( 
                  &Handle,
                  &gAmiKeepDeviceLockedProtocolGuid,
                  NULL,
                  NULL
                  );
  ASSERT_EFI_ERROR(Status);
}

/**
    Installs gAmiKeepDeviceLockedProtocolGuid on OPAL device handle.
    
    @param Event   - signaled event
    @param Context - pointer to event context

    @retval   VOID
**/
VOID
EFIAPI
SkipOpalPwdPromptCallbackFunction (
  EFI_EVENT  Event,
  VOID      *Context
  )
{
  EFI_STATUS              Status;
  UINTN                   BufferSize = sizeof(EFI_HANDLE);
  EFI_HANDLE              Handle;
   
  if (!(PcdGetBool (PcdSkipOpalPasswordPrompt))) {
    DEBUG((DEBUG_INFO, "SkipOpalPwdPromptCallbackFunction:: Do not skip Password Prompt.\n"));            
    return;
  }

  //  
  // Locate Handle of gAmiTcgStorageSecurityProtocolGuid.
  //   
  Status = gBS->LocateHandle (
                  ByRegisterNotify,
                  NULL,
                  OpalRegistration,
                  &BufferSize,
                  &Handle 
                  );
  ASSERT_EFI_ERROR(Status);    
  DEBUG((DEBUG_INFO, "SkipOpalPwdPromptCallbackFunction:: OPAL Handle = %x.\n",Handle));
  //  
  // Install gAmiKeepDeviceLockedProtocolGuid on Opal controller handle.
  //   
  Status = gBS->InstallMultipleProtocolInterfaces( 
                  &Handle,
                  &gAmiKeepDeviceLockedProtocolGuid,
                  NULL,
                  NULL
                  );
  ASSERT_EFI_ERROR(Status);
}

/**
    Close SkipPwdPromptEvent in ReadyToBoot
    
    @param Event   - signaled event
    @param Context - pointer to event context

    @retval   VOID
**/
VOID
EFIAPI
CloseSkipPwdPromptEventReadyToBoot (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
  if (SkipHddPwdPromptEvent != NULL) {
    DEBUG((DEBUG_INFO, "CloseSkipPwdPromptEventReadyToBoot:: Close SkipHddPwdPromptEvent.\n"));        
    gBS->CloseEvent (SkipHddPwdPromptEvent);
  }     
  if (SkipOpalPwdPromptEvent != NULL) {
    DEBUG((DEBUG_INFO, "CloseSkipPwdPromptEventReadyToBoot:: Close SkipOpalPwdPromptEvent.\n"));        
    gBS->CloseEvent (SkipOpalPwdPromptEvent);
  }
  if (Event != NULL) {
    gBS->CloseEvent (Event);
  }    
}

/**
    Creates callback events

    @param ImageHandle 
    @param SystemTable 

    @retval EFI_STATUS

**/

EFI_STATUS
EFIAPI
SkipStoragePwdPromptEntryPoint (
  IN  EFI_HANDLE          ImageHandle,
  IN  EFI_SYSTEM_TABLE    *SystemTable
  )
{
  EFI_STATUS  Status;
  EFI_EVENT   ReadyToBoot;

  DEBUG((DEBUG_INFO, "SkipHddPwdPromptEntryPoint::\n")); 
  //  
  // Use gEfiBlockIoProtocolGuid to notify SkipHddPwdPromptCallbackFunction.
  //   
  Status = gBS->CreateEvent(
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  SkipHddPwdPromptCallbackFunction,
                  NULL,
                  &SkipHddPwdPromptEvent
                  );
  ASSERT_EFI_ERROR(Status);

  Status = gBS->RegisterProtocolNotify (
                  &gAmiHddSecurityProtocolGuid,
                  SkipHddPwdPromptEvent,
                  &HddRegistration
                  );
  ASSERT_EFI_ERROR(Status);

  //  
  // Use SkipOpalPwdPromptEvent to notify SkipOpalPwdPromptCallbackFunction.
  // SkipOpalPwdPromptEvent is installed on all the Opal controllers' handles.
  //    
  Status = gBS->CreateEvent(
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  SkipOpalPwdPromptCallbackFunction,
                  NULL,
                  &SkipOpalPwdPromptEvent
                  );
  ASSERT_EFI_ERROR(Status);

  Status = gBS->RegisterProtocolNotify (
                  &gAmiTcgStorageSecurityProtocolGuid,
                  SkipOpalPwdPromptEvent,
                  &OpalRegistration
                  );
  ASSERT_EFI_ERROR(Status);

  //  
  // Create ReadyToBoot event to close all events.
  //  
  Status = gBS->CreateEventEx(
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  CloseSkipPwdPromptEventReadyToBoot,
                  NULL,
                  &gEfiEventReadyToBootGuid,
                  &ReadyToBoot
                  );  
  ASSERT_EFI_ERROR (Status);
    
  return Status;
}
