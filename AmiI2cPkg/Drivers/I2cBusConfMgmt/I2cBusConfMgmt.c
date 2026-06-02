//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cBusConfigurationManagement.c

**/
#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiLib.h>

#include <Protocol/DriverBinding.h>
#include <Protocol/ComponentName2.h>
#include <Protocol/ComponentName.h>

#include <AmiI2c.h>


EFI_STATUS
EFIAPI
I2cBusConfMgmtGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    );

EFI_STATUS
EFIAPI
I2cBusConfMgmtGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL                     *This,
    IN  EFI_HANDLE                                      ControllerHandle,
    IN  EFI_HANDLE                                      ChildHandle        OPTIONAL,
    IN  CHAR8                                           *Language,
    OUT CHAR16                                          **ControllerName
    );

//
// Driver name table
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_UNICODE_STRING_TABLE gI2cBusConfMgmtDriverNameTable[] = {
    { "eng;en", (CHAR16 *) L"I2C Bus Configuration Managment" },
    { NULL , NULL }
};

//
// EFI Component Name Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME_PROTOCOL  gI2cBusConfMgmtComponentName = {
    (EFI_COMPONENT_NAME_GET_DRIVER_NAME) I2cBusConfMgmtGetDriverName,
    (EFI_COMPONENT_NAME_GET_CONTROLLER_NAME) I2cBusConfMgmtGetControllerName,
    "eng"
};

//
// EFI Component Name 2 Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME2_PROTOCOL gI2cBusConfMgmtComponentName2 = {
    I2cBusConfMgmtGetDriverName,
    I2cBusConfMgmtGetControllerName,
    "en"
};


/**
    Retrieves a Unicode string that is the user readable name of the driver.

    This function retrieves the user readable name of a driver in the form of a
    Unicode string. If the driver specified by This has a user readable name in
    the language specified by Language, then a pointer to the driver name is
    returned in DriverName, and EFI_SUCCESS is returned. If the driver specified
    by This does not support the language specified by Language,
    then EFI_UNSUPPORTED is returned.

    @param  This[in]              A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.

    @param  Language[in]          A pointer to a Null-terminated ASCII string
                                  array indicating the language. This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified
                                  in RFC 4646 or ISO 639-2 language code format.

    @param  DriverName[out]       A pointer to the Unicode string to return.
                                  This Unicode string is the name of the
                                  driver specified by This in the language
                                  specified by Language.

    @retval EFI_SUCCESS           The Unicode string for the Driver specified by
                                  This and the language specified by Language was
                                  returned in DriverName.

    @retval EFI_INVALID_PARAMETER Language is NULL.

    @retval EFI_INVALID_PARAMETER DriverName is NULL.

    @retval EFI_UNSUPPORTED       The driver specified by This does not support
                                  the language specified by Language.

**/
EFI_STATUS
EFIAPI
I2cBusConfMgmtGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    )
{
    return LookupUnicodeString2 (
            Language,
            This->SupportedLanguages,
            gI2cBusConfMgmtDriverNameTable,
            DriverName,
            (BOOLEAN)(This != &gI2cBusConfMgmtComponentName2)
            );
}

/**
    Retrieves a Unicode string that is the user readable name of the controller
    that is being managed by a driver.

    This function retrieves the user readable name of the controller specified by
    ControllerHandle and ChildHandle in the form of a Unicode string. If the
    driver specified by This has a user readable name in the language specified by
    Language, then a pointer to the controller name is returned in ControllerName,
    and EFI_SUCCESS is returned.  If the driver specified by This is not currently
    managing the controller specified by ControllerHandle and ChildHandle,
    then EFI_UNSUPPORTED is returned.  If the driver specified by This does not
    support the language specified by Language, then EFI_UNSUPPORTED is returned.

    @param  This[in]              A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.

    @param  ControllerHandle[in]  The handle of a controller that the driver
                                  specified by This is managing.  This handle
                                  specifies the controller whose name is to be
                                  returned.

    @param  ChildHandle[in]       The handle of the child controller to retrieve
                                  the name of.  This is an optional parameter that
                                  may be NULL.  It will be NULL for device
                                  drivers.  It will also be NULL for a bus drivers
                                  that wish to retrieve the name of the bus
                                  controller.  It will not be NULL for a bus
                                  driver that wishes to retrieve the name of a
                                  child controller.

    @param  Language[in]          A pointer to a Null-terminated ASCII string
                                  array indicating the language.  This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified in
                                  RFC 4646 or ISO 639-2 language code format.

    @param  ControllerName[out]   A pointer to the Unicode string to return.
                                  This Unicode string is the name of the
                                  controller specified by ControllerHandle and
                                  ChildHandle in the language specified by
                                  Language from the point of view of the driver
                                  specified by This.

    @retval EFI_SUCCESS           The Unicode string for the user readable name in
                                  the language specified by Language for the
                                  driver specified by This was returned in
                                  DriverName.

    @retval EFI_INVALID_PARAMETER ControllerHandle is NULL.

    @retval EFI_INVALID_PARAMETER ChildHandle is not NULL and it is not a valid
                                  EFI_HANDLE.

    @retval EFI_INVALID_PARAMETER Language is NULL.

    @retval EFI_INVALID_PARAMETER ControllerName is NULL.

    @retval EFI_UNSUPPORTED       The driver specified by This is not currently
                                  managing the controller specified by
                                  ControllerHandle and ChildHandle.

    @retval EFI_UNSUPPORTED       The driver specified by This does not support
                                  the language specified by Language.

**/
EFI_STATUS
EFIAPI
I2cBusConfMgmtGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL                     *This,
    IN  EFI_HANDLE                                      ControllerHandle,
    IN  EFI_HANDLE                                      ChildHandle        OPTIONAL,
    IN  CHAR8                                           *Language,
    OUT CHAR16                                          **ControllerName
    )
{
   return EFI_UNSUPPORTED;
}


/**
    Enable access to an I2C bus configuration.

    This routine must be called at or below TPL_NOTIFY.  For synchronous
    requests this routine must be called at or below TPL_CALLBACK.

    Reconfigure the switches and multiplexers in the I2C bus to enable
    access to a specific I2C bus configuration.  Also select the maximum
    clock frequency for this I2C bus configuration.

    This routine uses the I2C Master protocol to perform I2C transactions
    on the local bus.  This eliminates any recursion in the I2C stack for
    configuration transactions on the same I2C bus.  This works because the
    local I2C bus is idle while the I2C bus configuration is being enabled.

    If I2C transactions must be performed on other I2C busses, then the
    EFI_I2C_HOST_PROTOCOL, the EFI_I2C_IO_PROTCOL, or a third party I2C
    driver interface for a specific device must be used.  This requirement
    is because the I2C host protocol controls the flow of requests to the
    I2C controller.  Use the EFI_I2C_HOST_PROTOCOL when the I2C device is
    not enumerated by the EFI_I2C_ENUMERATE_PROTOCOL.  Use a protocol
    produced by a third party driver when it is available or the
    EFI_I2C_IO_PROTOCOL when the third party driver is not available but
    the device is enumerated with the EFI_I2C_ENUMERATE_PROTOCOL.

    When Event is NULL, EnableI2cBusConfiguration operates synchronously
    and returns the I2C completion status as its return value.

    @param[in]  This            Pointer to an EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL
                                structure.
    @param[in]  I2cBusConfiguration Index of an I2C bus configuration.  All
                                    values in the range of zero to N-1 are
                                    valid where N is the total number of I2C
                                    bus configurations for an I2C bus.
    @param[in]  Event           Event to signal when the transaction is complete
    @param[out] I2cStatus       Buffer to receive the transaction status.

    @return  When Event is NULL, EnableI2cBusConfiguration operates synchrouously
    and returns the I2C completion status as its return value.  In this case it is
    recommended to use NULL for I2cStatus.  The values returned from
    EnableI2cBusConfiguration are:

    @retval EFI_SUCCESS           The asynchronous bus configuration request
                                  was successfully started when Event is not
                                  NULL.
    @retval EFI_SUCCESS           The bus configuration request completed
                                  successfully when Event is NULL.
    @retval EFI_DEVICE_ERROR      The bus configuration failed.
    @retval EFI_NO_MAPPING        Invalid I2cBusConfiguration value

**/
EFI_STATUS
EFIAPI
AmiEnableI2cBusConfiguration (
    IN CONST EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL *This,
    IN UINTN                                               I2cBusConfiguration,
    IN EFI_EVENT                                           Event      OPTIONAL,
    IN EFI_STATUS                                          *I2cStatus OPTIONAL
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       I2cBusConfigArray[] = {
        I2C_HC_100KHZ,
        I2C_HC_400KHZ,
        I2C_HC_1MHZ
    };
    UINTN                       I2cBusSpeed;
    AMI_I2C_SERVICE_BINDING     *I2cService;

    if (I2cBusConfiguration >= sizeof (I2cBusConfigArray) / sizeof (UINTN)) {
        return EFI_NO_MAPPING;
    }

    I2cService = AMI_I2C_SERVICE_BINDING_FROM_BUS_CONF_MGMT_PROTOCOL(This);
    I2cBusSpeed = I2cBusConfigArray[I2cBusConfiguration];
    Status = I2cService->I2cHcOperationProtocol->SetConfiguration (
            I2cService->I2cHcOperationProtocol,
            I2cBusSpeed
            );
    if (EFI_ERROR(Status)) {
        return EFI_DEVICE_ERROR;
    }

    if (I2cStatus != NULL) {
        *I2cStatus = Status;
    }

    if (Event != NULL) {
        gBS->SignalEvent(Event);
    }

    return EFI_SUCCESS;
}

/**
    Tests to see if this driver supports a given controller. If a child device is provided,
    it further tests to see if this driver supports creating a handle for the specified child device.

    This function checks to see if the driver specified by This supports the device specified by
    ControllerHandle. Drivers will typically use the device path attached to
    ControllerHandle and/or the services from the bus I/O abstraction attached to
    ControllerHandle to determine if the driver supports ControllerHandle. This function
    may be called many times during platform initialization. In order to reduce boot times, the tests
    performed by this function must be very small, and take as little time as possible to execute. This
    function must not change the state of any hardware devices, and this function must be aware that the
    device specified by ControllerHandle may already be managed by the same driver or a
    different driver. This function must match its calls to AllocatePages() with FreePages(),
    AllocatePool() with FreePool(), and OpenProtocol() with CloseProtocol().
    Since ControllerHandle may have been previously started by the same driver, if a protocol is
    already in the opened state, then it must not be closed with CloseProtocol(). This is required
    to guarantee the state of ControllerHandle is not modified by this function.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to test. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For bus drivers, if this parameter is not NULL, then
                                     the bus driver must determine if the bus controller specified
                                     by ControllerHandle and the child controller specified
                                     by RemainingDevicePath are both supported by this
                                     bus driver.

    @retval EFI_SUCCESS              The device specified by ControllerHandle and
                                     RemainingDevicePath is supported by the driver specified by This.
    @retval EFI_ALREADY_STARTED      The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by the driver
                                     specified by This.
    @retval EFI_ACCESS_DENIED        The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by a different
                                     driver or an application that requires exclusive access.
                                     Currently not implemented.
    @retval EFI_UNSUPPORTED          The device specified by ControllerHandle and
                                     RemainingDevicePath is not supported by the driver specified by This.
**/
EFI_STATUS
EFIAPI
I2cBusConfMgmtSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    EFI_I2C_MASTER_PROTOCOL   *I2cMasterProtocol;

    //
    // Test for the gEfiI2cBusConfigurationManagementProtocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cBusConfigurationManagementProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get I2c Master Service binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cMasterServiceBindingProtocolGuid,
                    (VOID **)&I2cMasterProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    gBS->CloseProtocol (
             Controller,
             &gAmiI2cMasterServiceBindingProtocolGuid,
             This->DriverBindingHandle,
             Controller
             );

    return Status;
}

/**
    Starts a device controller or a bus controller.

    The Start() function is designed to be invoked from the EFI boot service ConnectController().
    As a result, much of the error checking on the parameters to Start() has been moved into this
    common boot service. It is legal to call Start() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE.
    2. If RemainingDevicePath is not NULL, then it must be a pointer to a naturally aligned
       EFI_DEVICE_PATH_PROTOCOL.
    3. Prior to calling Start(), the Supported() function for the driver specified by This must
       have been called with the same calling parameters, and Supported() must have returned EFI_SUCCESS.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For a bus driver, if this parameter is NULL, then handles
                                     for all the children of Controller are created by this driver.
                                     If this parameter is not NULL and the first Device Path Node is
                                     not the End of Device Path Node, then only the handle for the
                                     child device specified by the first Device Path Node of
                                     RemainingDevicePath is created by this driver.
                                     If the first Device Path Node of RemainingDevicePath is
                                     the End of Device Path Node, no child handle is created by this
                                     driver.

    @retval EFI_SUCCESS              The device was started.
    @retval EFI_DEVICE_ERROR         The device could not be started due to a device error.Currently not implemented.
    @retval EFI_OUT_OF_RESOURCES     The request could not be completed due to a lack of resources.
    @retval Others                   The driver failded to start the device.

**/
EFI_STATUS
EFIAPI
I2cBusConfMgmtStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_I2C_SERVICE_BINDING   *AmiI2cServiceBinding;
    EFI_I2C_MASTER_PROTOCOL   *I2cMasterProtocol;

    //
    // Test for the gEfiI2cBusConfigurationManagementProtocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cBusConfigurationManagementProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get I2c Master Service binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cMasterServiceBindingProtocolGuid,
                    (VOID **)&I2cMasterProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) return Status;

    AmiI2cServiceBinding = AMI_I2C_SERVICE_BINDING_FROM_THIS(I2cMasterProtocol);
    AmiI2cServiceBinding->I2cBusConfMgmtProtocol.EnableI2cBusConfiguration = AmiEnableI2cBusConfiguration;

    //
    // Install the AmiI2cServiceBindingPotocol onto Controler Handle
    //
    Status = gBS->InstallMultipleProtocolInterfaces (
                  &Controller,
                  &gEfiI2cBusConfigurationManagementProtocolGuid,
                  &AmiI2cServiceBinding->I2cBusConfMgmtProtocol,
                  &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
                  &AmiI2cServiceBinding->I2cBusConfMgmtProtocol,
                  NULL
                  );

    if (EFI_ERROR (Status)) {
        gBS->CloseProtocol (
                Controller,
                &gAmiI2cMasterServiceBindingProtocolGuid,
                This->DriverBindingHandle,
                Controller
                );
    }

    return Status;
}


/**
    Stops a device controller or a bus controller.

    The Stop() function is designed to be invoked from the EFI boot service DisconnectController().
    As a result, much of the error checking on the parameters to Stop() has been moved
    into this common boot service. It is legal to call Stop() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE that was used on a previous call to this
       same driver's Start() function.
    2. The first NumberOfChildren handles of ChildHandleBuffer must all be a valid
       EFI_HANDLE. In addition, all of these handles must have been created in this driver's
       Start() function, and the Start() function must have called OpenProtocol() on
       ControllerHandle with an Attribute of EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER.

    @param[in]  This              A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle  A handle to the device being stopped. The handle must
                                  support a bus specific I/O protocol for the driver
                                  to use to stop the device.
    @param[in]  NumberOfChildren  The number of child device handles in ChildHandleBuffer.
    @param[in]  ChildHandleBuffer An array of child handles to be freed. May be NULL
                                  if NumberOfChildren is 0.

    @retval EFI_SUCCESS           The device was stopped.
    @retval EFI_DEVICE_ERROR      The device could not be stopped due to a device error.

**/
EFI_STATUS
EFIAPI
I2cBusConfMgmtStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS    Status;
    EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL   *I2cBusConfMgmtProtocol;
    AMI_I2C_SERVICE_BINDING   *AmiI2cServiceBinding;
    EFI_I2C_MASTER_PROTOCOL   *I2cMasterProtocol;

    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
                  (VOID **) &I2cBusConfMgmtProtocol,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_GET_PROTOCOL
                  );

    if (EFI_ERROR (Status)) {
        return EFI_DEVICE_ERROR;
    }

    //
    // Get I2c Master Service binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cMasterServiceBindingProtocolGuid,
                    (VOID **)&I2cMasterProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_GET_PROTOCOL
                    );

    if (EFI_ERROR(Status)) return Status;

    AmiI2cServiceBinding = AMI_I2C_SERVICE_BINDING_FROM_THIS(I2cMasterProtocol);

    gBS->CloseProtocol (
            Controller,
            &gAmiI2cMasterServiceBindingProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    gBS->UninstallMultipleProtocolInterfaces (
             Controller,
             &gEfiI2cBusConfigurationManagementProtocolGuid,
             &AmiI2cServiceBinding->I2cBusConfMgmtProtocol,
             &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
             &AmiI2cServiceBinding->I2cBusConfMgmtProtocol,
             NULL
             );

    return Status;
}

EFI_DRIVER_BINDING_PROTOCOL gI2cBusConfMgmtBinding = {
    I2cBusConfMgmtSupported,
    I2cBusConfMgmtStart,
    I2cBusConfMgmtStop,
    0x10,
    NULL,
    NULL
};

/**
    The user Entry Point for initial I2cBusConfMgmt module. The user code starts with this function.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeI2cBusConfMgmt(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS              Status;

    //
    // Install driver model protocol(s).
    //
    Status = EfiLibInstallDriverBindingComponentName2 (
             ImageHandle,
             SystemTable,
             &gI2cBusConfMgmtBinding,
             NULL,
             &gI2cBusConfMgmtComponentName,
             &gI2cBusConfMgmtComponentName2
             );
    ASSERT_EFI_ERROR (Status);

    return Status;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
