//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
    @file DxeWifiManagerDriver.c
    Implementation of Wi-Fi manager driver entry point and driver binding protocol.
**/

#include "DxeWifiManagerDriver.h"

STATIC EFI_DRIVER_BINDING_PROTOCOL gWifiManagerDriverBinding = {
    WifiManagerDriverBindingSupported,
    WifiManagerDriverBindingStart,
    WifiManagerDriverBindingStop,
    WIFI_MANAGER_DRIVER_DXE_VERSION,
    NULL,
    NULL
};

STATIC EFI_COMPONENT_NAME2_PROTOCOL gWifiManagerDriverComponentName2 = {
    WifiManagerGetDriverName,
    WifiManagerGetControllerName,
    "en"
};

STATIC EFI_UNICODE_STRING_TABLE gWifiManagerDriverNameTable[] = {
    { "en", (CHAR16 *) L"AMI Wi-Fi Manager Driver" },
    { NULL, NULL }
};

/**
    Retrieves a string that is the user readable name of
    the EFI Driver.

    @param[in]  This        A pointer to the
                            EFI_COMPONENT_NAME2_PROTOCOL instance.
    @param[in]  Language    A pointer to a Null-terminated ASCII string
                            array indicating the language. This is the
                            language of the driver name that the caller
                            is requesting, and it must match one of the
                            languages specified in SupportedLanguages.
                            The number of languages supported by a
                            driver is up to the driver writer. Language
                            is specified in RFC 4646 language code
                            format.
    @param[out]  DriverName A pointer to the string to return.
                            This string is the name of the
                            driver specified by This in the language
                            specified by Language.

    @retval EFI_SUCCESS           The string for the
                                  Driver specified by This and the
                                  language specified by Language
                                  was returned in DriverName.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER DriverName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This
                                  does not support the language
                                  specified by Language.

**/
EFI_STATUS
EFIAPI
WifiManagerGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    )
{
    if (This == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    return LookupUnicodeString2 (
             Language,
             This->SupportedLanguages,
             gWifiManagerDriverNameTable,
             DriverName,
             (BOOLEAN)(This == &gWifiManagerDriverComponentName2)
             );
}

/**
    Retrieves a string that is the user readable name of
    the controller that is being managed by an EFI Driver.

    @param[in]  This              A pointer to the
                                  EFI_COMPONENT_NAME2_PROTOCOL instance.
    @param[in]  ControllerHandle  The handle of a controller that the
                                  driver specified by This is managing.
                                  This handle specifies the controller
                                  whose name is to be returned.
    @param[in]  ChildHandle       The handle of the child controller to
                                  retrieve the name of.  This is an
                                  optional parameter that may be NULL.
                                  It will be NULL for device drivers.
                                  It will also be NULL for bus
                                  drivers that wish to retrieve the
                                  name of the bus controller.  It will
                                  not be NULL for a bus driver that
                                  wishes to retrieve the name of a
                                  child controller.
    @param[in]  Language          A pointer to a Null-terminated ASCII
                                  string array indicating the language.
                                  This is the language of the driver
                                  name that the caller is requesting,
                                  and it must match one of the
                                  languages specified in
                                  SupportedLanguages. The number of
                                  languages supported by a driver is up
                                  to the driver writer. Language is
                                  specified in RFC 4646 language code
                                  format.
    @param[out]  ControllerName   A pointer to the string to return.
                                  This string is the name of the controller
                                  specified by ControllerHandle and ChildHandle
                                  in the language specified by Language
                                  from the point of view of the driver
                                  specified by This.

    @retval EFI_SUCCESS           The string for the user
                                  readable name in the language
                                  specified by Language for the
                                  driver specified by This was
                                  returned in DriverName.
    @retval EFI_INVALID_PARAMETER ControllerHandle is NULL.
    @retval EFI_INVALID_PARAMETER ChildHandle is not NULL and it
                                  is not a valid EFI_HANDLE.
    @retval EFI_INVALID_PARAMETER Language is NULL.
    @retval EFI_INVALID_PARAMETER ControllerName is NULL.
    @retval EFI_UNSUPPORTED       The driver specified by This is
                                  not currently managing the
                                  controller specified by
                                  ControllerHandle and
                                  ChildHandle.
    @retval EFI_UNSUPPORTED       The driver specified by This
                                  does not support the language
                                  specified by Language.

**/
EFI_STATUS
EFIAPI
WifiManagerGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  EFI_HANDLE                    ControllerHandle,
    IN  EFI_HANDLE                    ChildHandle        OPTIONAL,
    IN  CHAR8                         *Language,
    OUT CHAR16                        **ControllerName
    )
{
    return EFI_UNSUPPORTED;
}

/**
    Test to see if this driver supports ControllerHandle. This service
    is called by the EFI boot service ConnectController(). In
    order to make drivers as small as possible, there are a few calling
    restrictions for this service. ConnectController() must
    follow these calling restrictions. If any other agent wishes to call
    Supported() it must also follow these calling restrictions.

    @param[in]  This                 Protocol instance pointer.
    @param[in]  ControllerHandle     Handle of device to test.
    @param[in]  DevicePath           Optional parameter use to pick a specific
                                     child device to start.

    @retval EFI_SUCCESS              This driver supports this device.
    @retval EFI_ALREADY_STARTED      This driver is already running on this device.
    @retval Others                   This driver does not support this device.

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath OPTIONAL
    )
{
    EFI_STATUS  Status;
    AMI_WIFI_MANAGER_PROTOCOL                 *AmiWifiManagerProtocol;
    EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL   *EfiWifi2Protocol;
    EFI_SUPPLICANT_PROTOCOL                   *EfiSupplicantProtocol;
    EFI_ADAPTER_INFORMATION_PROTOCOL          *EfiAdapterInforProtocol;

#if (WIFI_NETWORK_STACK_CHECK == 1)
    Status = AmiNetworkStackCheck ();
    if (EFI_ERROR (Status)){
        return EFI_UNSUPPORTED;
    }
#endif

    //
    // The Wi-Fi manager driver supports only one Wi-Fi device,
    // so if this driver is already started, EFI_ALREADY_STARTED will be returned.
    //
    Status = gBS->LocateProtocol (
                    &gAmiWifiWifiManagerProtocolGuid,
                    NULL,
                    (VOID**)&AmiWifiManagerProtocol
                    );
    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiWiFi2ProtocolGuid,
                    (VOID**)&EfiWifi2Protocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    gBS->CloseProtocol(
            ControllerHandle,
            &gEfiWiFi2ProtocolGuid,
            This->DriverBindingHandle,
            ControllerHandle
            );

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiSupplicantProtocolGuid,
                    (VOID**)&EfiSupplicantProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    gBS->CloseProtocol(
            ControllerHandle,
            &gEfiSupplicantProtocolGuid,
            This->DriverBindingHandle,
            ControllerHandle
            );

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiAdapterInformationProtocolGuid,
                    (VOID**)&EfiAdapterInforProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    gBS->CloseProtocol(
            ControllerHandle,
            &gEfiAdapterInformationProtocolGuid,
            This->DriverBindingHandle,
            ControllerHandle
            );

    return Status;
}

/**
    Start this driver on ControllerHandle. This service is called by the
    EFI boot service ConnectController(). In order to make
    drivers as small as possible, there are a few calling restrictions for
    this service. ConnectController() must follow these
    calling restrictions. If any other agent wishes to call Start() it
    must also follow these calling restrictions.

    @param[in]  This                 Protocol instance pointer.
    @param[in]  ControllerHandle     Handle of device to bind driver to.
    @param[in]  RemainingDevicePath  Optional parameter use to pick a specific child
                                     device to start.

    @retval EFI_SUCCESS          This driver is added to ControllerHandle
    @retval other                This driver does not support this device

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   ControllerHandle,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath OPTIONAL
    )
{
    EFI_STATUS                                Status;
    WIFI_MANAGER_DRIVER_PRIV_DATA             *PrivData = NULL;
    AMI_WIFI_MANAGER_PROTOCOL                 *AmiWifiManagerProtocol  = NULL;
    EFI_WIRELESS_MAC_CONNECTION_II_PROTOCOL   *EfiWifi2Protocol        = NULL;
    EFI_SUPPLICANT_PROTOCOL                   *EfiSupplicantProtocol   = NULL;
    EFI_ADAPTER_INFORMATION_PROTOCOL          *EfiAdapterInforProtocol = NULL;
    EFI_EAP_CONFIGURATION_PROTOCOL            *EfiEapConfigProtocol    = NULL;

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiWiFi2ProtocolGuid,
                    (VOID **)&EfiWifi2Protocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiSupplicantProtocolGuid,
                    (VOID **)&EfiSupplicantProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        goto ERROR_EXIT;
    }

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiAdapterInformationProtocolGuid,
                    (VOID **)&EfiAdapterInforProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        goto ERROR_EXIT;
    }

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gEfiEapConfigurationProtocolGuid,
                    (VOID **)&EfiEapConfigProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR (Status)) {
        EfiEapConfigProtocol = NULL;
    }

    PrivData = (WIFI_MANAGER_DRIVER_PRIV_DATA *) AllocateZeroPool (sizeof (WIFI_MANAGER_DRIVER_PRIV_DATA));
    if (PrivData == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR_EXIT;
    }

    PrivData->Signature         = WIFI_MANAGER_DRIVER_SIGNATURE;
    PrivData->ControllerHandle  = ControllerHandle;
    PrivData->UserControl       = FALSE;
    PrivData->Connect.Property  = NULL;
    PrivData->Connect.State     = AmiWifiManagerConnectStateNoDevice;

    AmiWifiManagerProtocol = (AMI_WIFI_MANAGER_PROTOCOL *)&(PrivData->AmiWifiManagerProtocol);

    AmiWifiManagerProtocol->GetConfigData           = WifiManagerGetConfigData;
    AmiWifiManagerProtocol->SetConfigData           = WifiManagerSetConfigData;
    AmiWifiManagerProtocol->EfiWifi2Protocol        = EfiWifi2Protocol;
    AmiWifiManagerProtocol->EfiSupplicantProtocol   = EfiSupplicantProtocol;
    AmiWifiManagerProtocol->EfiAdapterInfoProtocol  = EfiAdapterInforProtocol;
    AmiWifiManagerProtocol->EfiEapConfigProtocol    = EfiEapConfigProtocol;

    Status = gBS->InstallMultipleProtocolInterfaces (
                    &ControllerHandle,
                    &gAmiWifiWifiManagerProtocolGuid,
                    &(PrivData->AmiWifiManagerProtocol),
                    NULL
                    );
    if (EFI_ERROR (Status)) {
        goto ERROR_EXIT;
    }

#if WIFI_AUTO_CNCT_MISC_LIB_SUPPORT
    WifiAutoCnctPreAction ();
#endif

    // Connect network to the high priority AP or the last connected AP.
    WifiAutoConnect (AmiWifiManagerProtocol);

    // Create a reconnection timer event if the Wifi device is operational.
    if (PrivData->Connect.State != AmiWifiManagerConnectStateNoDevice) {
        Status = gBS->CreateEvent (
                        EVT_NOTIFY_SIGNAL | EVT_TIMER,
                        TPL_CALLBACK,
                        WifiAutoConnectOnTimerTick,
                        NULL,
                        &PrivData->Event
                        );
        if (!EFI_ERROR (Status)) {
            Status = gBS->SetTimer (PrivData->Event, TimerPeriodic, EFI_TIMER_PERIOD_SECONDS(1));
            if (EFI_ERROR (Status)) {
                gBS->CloseEvent (PrivData->Event);
            }
        }
    }

#if WIFI_AUTO_CNCT_MISC_LIB_SUPPORT
    WifiAutoCnctPostAction (PrivData->Connect.State);
#endif

    return Status;

ERROR_EXIT:
    if (EfiWifi2Protocol != NULL) {
        gBS->CloseProtocol (
               ControllerHandle,
               &gEfiWiFi2ProtocolGuid,
               This->DriverBindingHandle,
               ControllerHandle
               );
    }

    if (EfiSupplicantProtocol != NULL) {
        gBS->CloseProtocol (
               ControllerHandle,
               &gEfiSupplicantProtocolGuid,
               This->DriverBindingHandle,
               ControllerHandle
               );
    }

    if (EfiAdapterInforProtocol != NULL) {
        gBS->CloseProtocol (
               ControllerHandle,
               &gEfiAdapterInformationProtocolGuid,
               This->DriverBindingHandle,
               ControllerHandle
               );
    }

    if (EfiEapConfigProtocol != NULL) {
        gBS->CloseProtocol (
               ControllerHandle,
               &gEfiEapConfigurationProtocolGuid,
               This->DriverBindingHandle,
               ControllerHandle
               );
    }

    if (PrivData != NULL) {
        FreePool (PrivData);
    }

    return Status;
}

/**
    Stop this driver on ControllerHandle. This service is called by the
    EFI boot service DisconnectController(). In order to
    make drivers as small as possible, there are a few calling
    restrictions for this service. DisconnectController()
    must follow these calling restrictions. If any other agent wishes
    to call Stop() it must also follow these calling restrictions.

    @param[in]  This              Protocol instance pointer.
    @param[in]  ControllerHandle  Handle of device to stop driver on
    @param[in]  NumberOfChildren  Number of Handles in ChildHandleBuffer. If number of
                                  children is zero stop the entire bus driver.
    @param[in]  ChildHandleBuffer List of Child Handles to Stop.

    @retval EFI_SUCCESS       This driver is removed ControllerHandle
    @retval other             This driver was not removed from this device

**/
EFI_STATUS
EFIAPI
WifiManagerDriverBindingStop (
  IN EFI_DRIVER_BINDING_PROTOCOL  *This,
  IN EFI_HANDLE                   ControllerHandle,
  IN UINTN                        NumberOfChildren,
  IN EFI_HANDLE                   *ChildHandleBuffer OPTIONAL
  )
{
    EFI_STATUS Status;
    AMI_WIFI_MANAGER_PROTOCOL        *AmiWifiManagerProtocol = NULL;
    WIFI_MANAGER_DRIVER_PRIV_DATA    *PrivData;

    Status = gBS->OpenProtocol (
                    ControllerHandle,
                    &gAmiWifiWifiManagerProtocolGuid,
                    (VOID **) &AmiWifiManagerProtocol,
                    This->DriverBindingHandle,
                    ControllerHandle,
                    EFI_OPEN_PROTOCOL_GET_PROTOCOL
                    );
    if (EFI_ERROR (Status)) {
        ASSERT_EFI_ERROR (Status);
        return Status;
    }

    PrivData = PRIV_DATA_FROM_AMI_WIFI_MANAGER_PROTO (AmiWifiManagerProtocol);

    if (PrivData->Event != NULL) {
        gBS->CloseEvent (PrivData->Event);
    }

    Status = gBS->CloseProtocol (
                ControllerHandle,
                &gEfiWiFi2ProtocolGuid,
                This->DriverBindingHandle,
                ControllerHandle
                );
    if (EFI_ERROR (Status)) {
        ASSERT_EFI_ERROR (Status);
    }

    Status = gBS->CloseProtocol (
                ControllerHandle,
                &gEfiSupplicantProtocolGuid,
                This->DriverBindingHandle,
                ControllerHandle
                );
    if (EFI_ERROR (Status)) {
        ASSERT_EFI_ERROR (Status);
        return Status;
    }

    Status = gBS->CloseProtocol (
                ControllerHandle,
                &gEfiAdapterInformationProtocolGuid,
                This->DriverBindingHandle,
                ControllerHandle
                );
    if (EFI_ERROR (Status)) {
        ASSERT_EFI_ERROR (Status);
    }

    if (AmiWifiManagerProtocol->EfiEapConfigProtocol != NULL) {
        Status = gBS->CloseProtocol (
                    ControllerHandle,
                    &gEfiEapConfigurationProtocolGuid,
                    This->DriverBindingHandle,
                    ControllerHandle
                   );
        if (EFI_ERROR (Status)) {
            ASSERT_EFI_ERROR (Status);
        }
    }

    Status = gBS->UninstallMultipleProtocolInterfaces (
                    ControllerHandle,
                    &AmiWifiManagerProtocol,
                    &(PrivData->AmiWifiManagerProtocol),
                    NULL
                    );
    ASSERT_EFI_ERROR (Status);

    if (PrivData->Connect.Property != NULL) {
        FreePool (PrivData->Connect.Property);
    }

    FreePool (PrivData);
    PrivData = NULL;

    return Status;
}

/**
    The Wi-Fi manager driver entry point.

    @param[in] ImageHandle       The driver image handle.
    @param[in] SystemTable       The system table.

    @retval EFI_SUCEESS      The driver binding and component name protocols are
                             successfully installed.
    @retval Other            Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
WifiManagerDriverEntry(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS   Status;

    gWifiManagerDriverBinding.DriverBindingHandle = ImageHandle;
    gWifiManagerDriverBinding.ImageHandle = ImageHandle;

    Status = gBS->InstallMultipleProtocolInterfaces (
        &gWifiManagerDriverBinding.DriverBindingHandle,
        &gEfiDriverBindingProtocolGuid, 
        &gWifiManagerDriverBinding,
        &gEfiComponentName2ProtocolGuid,
        &gWifiManagerDriverComponentName2,
        NULL
        );

    return Status;
}
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
