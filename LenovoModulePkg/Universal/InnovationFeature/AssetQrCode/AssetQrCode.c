//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AssetQrCode.c
    Displays the Asset Information from SBMIOS along with QR code
**/

#include <AssetQrCode.h>
#include <Protocol\LoadSmartAssetAppProtocol.h>

EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *gSimpleTxtInEx = NULL;
EFI_HANDLE                          gRegisterKeyHandle = NULL;
BOOLEAN                             gIsF5Pressed = FALSE;

/**
    ReadyToBoot event to Display Asset Information Page if hot key  
    is pressed during POST
    
    @param  Event
    @param  Context

    @retval VOID
**/
VOID
EFIAPI
ReadyToBootCallback (
    IN EFI_EVENT  Event,
    IN VOID       *Context
)
{    
    if(Event != NULL) {
        gBS->CloseEvent(Event);
    }
    
    // If HotKey is not pressed, unregister key notify
    if(!gIsF5Pressed){
        gSimpleTxtInEx->UnregisterKeyNotify(gSimpleTxtInEx, gRegisterKeyHandle);
        return;
    }	
    
    CollectAndDisplayAssetInfo( QUIT_AND_RESET );
    
    return;
}

/**
    Key Notify function of hot key 

    @param  KeyData

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
HotkeyCallback(
    IN EFI_KEY_DATA *KeyData
)
{
    gIsF5Pressed = TRUE;
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Hot Key was pressed\n"));
    //Hot key detected. Unregister key notify.
    return gSimpleTxtInEx->UnregisterKeyNotify(gSimpleTxtInEx, gRegisterKeyHandle);
}

/**
    Callback function to SimpleTextInEx protocol. 
    If gST->ConsoleInHandle is available, register Hotkey notify function
    
    @param  Event
    @param  Context

    @retval None
**/
VOID
EFIAPI
SimpleTextInExCallback (
    IN EFI_EVENT  Event,
    IN VOID       *Context
)
{
    EFI_STATUS        Status;
    EFI_KEY_DATA      KeyData;
    
    ZeroMem(&KeyData, sizeof(KeyData));
    KeyData.Key.ScanCode = ASSET_INFO_HOTKEY;
    
    // Consplitter updates gST->ConsoleInHandle first and then
    // install SimpleTextInputEx protocol. So, in Consplitter
    // SimpleTextInputEx protocol callback, gST->ConsoleInHandle will be valid
    if(gST->ConsoleInHandle == NULL) {
        return;
    }
    
    Status = gBS->HandleProtocol( gST->ConsoleInHandle, 
                                  &gEfiSimpleTextInputExProtocolGuid, 
                                  &gSimpleTxtInEx );
    if(EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Handle SimpleTextInputEx Protocol - %r\n", Status));
        return;
    }
    
    Status = gSimpleTxtInEx->RegisterKeyNotify( gSimpleTxtInEx,
                                                &KeyData,
                                                HotkeyCallback,
                                                &gRegisterKeyHandle );
    if(EFI_ERROR(Status)){
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] RegisterKeyNotify - %r\n", Status));
    }
    
    gBS->CloseEvent(Event);
    return;
}

/**
    LoadSmartAssetApp function of LoadSmartAssetAppProtocolGuid protocol. 
    Can display Smart Asset info. 
    @param  None
    @retval None
**/
VOID
LoadSmartAssetApp(){
          
    CollectAndDisplayAssetInfo( QUIT_AND_RESET );

    return ;
}

/**
    Install Smart Asset App Protocol,it's used in F12 APP menu.
    @param  None
    @retval None
**/

EFI_STATUS
InstallLoadSmartAssetAppProtocol()
{
    EFI_STATUS                    Status = EFI_SUCCESS;
    EFI_HANDLE                    Handle = NULL;
    EFI_GUID                      LoadSmartAssetAppProtocolGuid = LOAD_SMARTASSET_APP_PROTOCOL_GUID;
    LOAD_SMARTASSET_APP_PROTOCOL  *LoadSmartAssetAppProtocol= NULL;
    
    DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] LoadSmartAssetAppProtocol Entry\n"));
	 
    Status = gBS->AllocatePool(
                    EfiBootServicesData,
                    sizeof(LOAD_SMARTASSET_APP_PROTOCOL),
                    &LoadSmartAssetAppProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    LoadSmartAssetAppProtocol->LoadSmartAssetApp = LoadSmartAssetApp;
    
    Status = gBS->InstallProtocolInterface (
                    &Handle,
                    &LoadSmartAssetAppProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    LoadSmartAssetAppProtocol
                    );
	DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag]  Install LoadSmartAssetAppProtocol %r \n",Status));
    
    return Status;
}


/**
    This AssetQrCodeEntry() function is EntryPoint of this driver. 
    To read the Asset data from Smbios and display them in the 
    Screen along with QR Code when Hotkey was pressed during POST

    @param  ImageHandle
    @param  SystemTable

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
AssetQrCodeEntry (
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS      Status;
    EFI_EVENT       ReadyToBootEvent;
      
    //Install Load SmartAsset App Protocol,it's used in F12 APP menu
    InstallLoadSmartAssetAppProtocol();
    
    // Register callback to SimpleTextInEx protocol to find gST->ConsoleInHandle
    Status =  EfiNamedEventListen( &gEfiSimpleTextInputExProtocolGuid,
                                   TPL_CALLBACK,
                                   SimpleTextInExCallback,
                                   NULL,
                                   NULL );
    if(EFI_ERROR(Status)){
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Register SimpleTextIn callback - %r\n", Status));
        return Status;
    }
    // Create Ready To Boot Event to display
    // Asset Information Page based on hotkey press
    Status =  EfiCreateEventReadyToBootEx( TPL_CALLBACK, 
                               ReadyToBootCallback, 
                               NULL, 
                               &ReadyToBootEvent );
    if(EFI_ERROR(Status)){
        DEBUG((DEBUG_INFO, "[LVIF-SmartAssetTag] Create Ready To Boot Event - %r\n", Status));
    }
    return Status;
}
