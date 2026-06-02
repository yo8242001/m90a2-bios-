//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cEnumerate.c
    Support the enumeration of the I2C devices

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
#include <Protocol/AmiI2cDevicePolicy.h>
#include <AmiI2c.h>


EFI_STATUS
EFIAPI
I2cEnumerateGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    );

EFI_STATUS
EFIAPI
I2cEnumerateGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL                     *This,
    IN  EFI_HANDLE                                      ControllerHandle,
    IN  EFI_HANDLE                                      ChildHandle        OPTIONAL,
    IN  CHAR8                                           *Language,
    OUT CHAR16                                          **ControllerName
);

//
// Driver name table
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_UNICODE_STRING_TABLE gI2cEnumerateDriverNameTable[] = {
    { "eng;en", (CHAR16 *) L"I2C Enumerate Driver" },
    { NULL , NULL }
};

//
// EFI Component Name Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME_PROTOCOL  gI2cEnumerateComponentName = {
    (EFI_COMPONENT_NAME_GET_DRIVER_NAME) I2cEnumerateGetDriverName,
    (EFI_COMPONENT_NAME_GET_CONTROLLER_NAME) I2cEnumerateGetControllerName,
    "eng"
};

//
// EFI Component Name 2 Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME2_PROTOCOL gI2cEnumerateComponentName2 = {
    I2cEnumerateGetDriverName,
    I2cEnumerateGetControllerName,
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
I2cEnumerateGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    )
{
    return LookupUnicodeString2 (
            Language,
            This->SupportedLanguages,
            gI2cEnumerateDriverNameTable,
            DriverName,
            (BOOLEAN)(This != &gI2cEnumerateComponentName2)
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
I2cEnumerateGetControllerName (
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
    Enumerate the I2C devices

    This function enables the caller to traverse the set of I2C devices
    on an I2C bus.

    @param[in]  This              The platform data for the next device on
                                  the I2C bus was returned successfully.
    @param[in, out] Device        Pointer to a buffer containing an
                                  EFI_I2C_DEVICE structure.  Enumeration is
                                  started by setting the initial EFI_I2C_DEVICE
                                  structure pointer to NULL.  The buffer
                                  receives an EFI_I2C_DEVICE structure pointer
                                  to the next I2C device.

    @retval EFI_SUCCESS           The platform data for the next device on
                                  the I2C bus was returned successfully.
    @retval EFI_INVALID_PARAMETER Device is NULL
    @retval EFI_NO_MAPPING        *Device does not point to a valid
                                  EFI_I2C_DEVICE structure returned in a
                                  previous call Enumerate().

**/
EFI_STATUS
EFIAPI
AmiI2cEnumerateDevice(
    IN CONST EFI_I2C_ENUMERATE_PROTOCOL *This,
    IN OUT CONST EFI_I2C_DEVICE         **Device
    )
{
    EFI_STATUS                  Status = EFI_NO_MAPPING;
    UINTN                       I2cHostControllerIndex; // Host controler index, base 0
    AMI_I2C_DEVICE              *AmiI2cDev;
    UINT32                      I2cDeviceIndex;         // Index of the I2c Device on same bus. base 1.
    CONST EFI_I2C_DEVICE        *NextDevice = NULL;
    LIST_ENTRY                  *Node, *I2cDevList;
    AMI_I2C_SERVICE_BINDING     *AmiI2cServiceBinding;
    AMI_I2C_ENUMERATE_CONTEXT   *AmiI2cEnumContext;

    //
    //  Validate the return device
    //
    if (NULL == Device) {
        return EFI_INVALID_PARAMETER;
    }

    AmiI2cEnumContext    = AMI_I2C_ENUMERATE_CONTEXT_FROM_THIS(This);
    AmiI2cServiceBinding = AMI_I2C_SERVICE_BINDING_FROM_ENUMERATE_CONTEXT(AmiI2cEnumContext);

    if (*Device == NULL) {
        //
        // get first device.
        //
        I2cDeviceIndex         = 1;
        I2cHostControllerIndex = AmiI2cServiceBinding->I2cHostDevicePath->I2cControllerIndex;
    } else {
        //
        // get next device.
        //
        NextDevice             = *Device;
        AmiI2cDev              = AMI_I2C_DEV_FROM_THIS (NextDevice, I2cDevice);
        I2cHostControllerIndex = AmiI2cDev->I2cControllerIndex;
        I2cDeviceIndex         = AmiI2cDev->I2cDevice.DeviceIndex + 1;
    }

    I2cDevList = &AmiI2cEnumContext->I2cDevicePolicy->I2cDeviceList;
    NextDevice = NULL;
    Status = EFI_NO_MAPPING;
    for (Node = GetFirstNode(I2cDevList); !IsNull(I2cDevList, Node); Node = GetNextNode (I2cDevList, Node)) {
        AmiI2cDev = AMI_I2C_DEV_FROM_THIS (Node, ListNode);
        if ((AmiI2cDev->I2cControllerIndex == I2cHostControllerIndex) &&
                (AmiI2cDev->I2cDevice.DeviceIndex == I2cDeviceIndex)) {
            //
            // 1. To compare Device Controller index with Host Controller Index
            // 2. To check device index.
            //
            NextDevice = &AmiI2cDev->I2cDevice;
            Status = EFI_SUCCESS;
            break;
        }
    }

    if (NextDevice) {
        *Device = NextDevice;
    }

    return Status;
}

/**
    Get the requested I2C bus frequency for a specified bus configuration.

    This function returns the requested I2C bus clock frequency for the
    I2cBusConfiguration.  This routine is provided for diagnostic purposes
    and is meant to be called after calling Enumerate to get the
    I2cBusConfiguration value.

    @param[in] This                 Pointer to an EFI_I2C_ENUMERATE_PROTOCOL
                                    structure.
    @param[in] I2cBusConfiguration  I2C bus configuration to access the I2C
                                    device
    @param[out] *BusClockHertz      Pointer to a buffer to receive the I2C
                                    bus clock frequency in Hertz

    @retval EFI_SUCCESS           The I2C bus frequency was returned
                                  successfully.
    @retval EFI_INVALID_PARAMETER BusClockHertz was NULL
    @retval EFI_NO_MAPPING        Invalid I2cBusConfiguration value

**/
EFI_STATUS
EFIAPI
AmiI2cGetBusFrequency (
    IN CONST EFI_I2C_ENUMERATE_PROTOCOL *This,
    IN UINTN                            I2cBusConfiguration,
    OUT UINTN                           *BusClockHertz
    )
{
    EFI_STATUS                  Status;
    AMI_I2C_SERVICE_BINDING     *I2cService;
    AMI_I2C_ENUMERATE_CONTEXT   *AmiI2cEnumContext;
    UINTN                       BusConf;

    if (BusClockHertz == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    AmiI2cEnumContext = AMI_I2C_ENUMERATE_CONTEXT_FROM_THIS(This);
    I2cService        = AMI_I2C_SERVICE_BINDING_FROM_ENUMERATE_CONTEXT(AmiI2cEnumContext);
    Status = I2cService->I2cHcOperationProtocol->GetConfiguration(
            I2cService->I2cHcOperationProtocol,
            BusClockHertz
            );

    switch (*BusClockHertz) {
        case I2C_HC_100KHZ:
            BusConf = 0;
            break;

        case I2C_HC_400KHZ:
            BusConf = 1;
            break;

        case I2C_HC_1MHZ:
            BusConf = 2;
            break;

        default:
            BusConf = (UINTN) - 1;
            break;
    }

    if (BusConf != I2cBusConfiguration) {
        return EFI_NO_MAPPING;
    }

    return Status;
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
I2cEnumerateSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                                      Status;
    EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL   *I2cBusConfMgmtProtocol;
    AMI_I2C_DEVICE_POLICY_PROTOCOL                  *I2cDevicePolicy;

    //
    // Test for the gEfiI2cEnumerateProtocolGuid
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cEnumerateProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get I2c device policy
    //
    Status = gBS->LocateProtocol (
            &gAmiI2cDevicePolicyProtocolGuid,
            NULL,
            (VOID**)&I2cDevicePolicy
            );
    if (EFI_ERROR (Status)) {
        return EFI_UNSUPPORTED;
    }

    //
    // to check the I2c device list is not empty.
    //
    if (IsListEmpty (&I2cDevicePolicy->I2cDeviceList)) {
        return EFI_UNSUPPORTED;
    }

    //
    // Get I2c BusConfMgmt Service binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
                    (VOID **)&I2cBusConfMgmtProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    gBS->CloseProtocol (
             Controller,
             &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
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
I2cEnumerateStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                                      Status;
    AMI_I2C_SERVICE_BINDING                         *AmiI2cServiceBinding;
    EFI_I2C_MASTER_PROTOCOL                         *I2cMasterProtocol;
    EFI_I2C_BUS_CONFIGURATION_MANAGEMENT_PROTOCOL   *I2cBusConfMgmtProtocol;

    //
    // Test for the gEfiI2cBusConfigurationManagementProtocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cEnumerateProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get I2c BusConfMgmt Service binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
                    (VOID **)&I2cBusConfMgmtProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    //
    // Check Controller from device path.
    //
    Status = gBS->OpenProtocol (
            Controller,
            &gAmiI2cMasterServiceBindingProtocolGuid,
            (VOID **)&I2cMasterProtocol,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );
    if (EFI_ERROR(Status)) {
        goto ERROR;
    }

    AmiI2cServiceBinding = AMI_I2C_SERVICE_BINDING_FROM_THIS(I2cMasterProtocol);
    AmiI2cServiceBinding->I2cEnumerateContext.I2cEnumerateProtocol.Enumerate       = AmiI2cEnumerateDevice;
    AmiI2cServiceBinding->I2cEnumerateContext.I2cEnumerateProtocol.GetBusFrequency = AmiI2cGetBusFrequency;
    Status = gBS->LocateProtocol (
            &gAmiI2cDevicePolicyProtocolGuid,
            NULL,
            (VOID**)&AmiI2cServiceBinding->I2cEnumerateContext.I2cDevicePolicy
            );
    ASSERT_EFI_ERROR(Status);

    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    //
    // Install the AmiI2cServiceBindingPotocol onto Controler Handle
    //
    Status = gBS->InstallMultipleProtocolInterfaces (
                  &Controller,
                  &gEfiI2cEnumerateProtocolGuid,
                  &AmiI2cServiceBinding->I2cEnumerateContext.I2cEnumerateProtocol,
                  NULL
                  );

ERROR:
    if (EFI_ERROR (Status)) {
        gBS->CloseProtocol (
                Controller,
                &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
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
I2cEnumerateStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                   Status;
    EFI_I2C_ENUMERATE_PROTOCOL  *I2cEnumerateProtocol;

    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cEnumerateProtocolGuid,
                  (VOID **) &I2cEnumerateProtocol,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_GET_PROTOCOL
                  );

    if (EFI_ERROR (Status)) {
        return EFI_DEVICE_ERROR;
    }

    gBS->CloseProtocol (
            Controller,
            &gAmiI2cBusConfnMgmtServiceBindingProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    gBS->UninstallProtocolInterface (
             Controller,
             &gEfiI2cEnumerateProtocolGuid,
             I2cEnumerateProtocol
             );


    return Status;
}

EFI_DRIVER_BINDING_PROTOCOL gI2cEnumerateBinding = {
    I2cEnumerateSupported,
    I2cEnumerateStart,
    I2cEnumerateStop,
    0x10,
    NULL,
    NULL
};


/**
    The user Entry Point for initial I2cEnumerate module. The user code starts with this function.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeI2cEnumerateDriver(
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
             &gI2cEnumerateBinding,
             NULL,
             &gI2cEnumerateComponentName,
             &gI2cEnumerateComponentName2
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
