//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file I2cMaster.c
    This protocol manipulates the I2C host controller to perform transactions as a master on the I2C bus
    using the current state of any switches or multiplexers in the I2C bus.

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
I2cMasterGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    );

EFI_STATUS
EFIAPI
I2cMasterGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL                     *This,
    IN  EFI_HANDLE                                      ControllerHandle,
    IN  EFI_HANDLE                                      ChildHandle        OPTIONAL,
    IN  CHAR8                                           *Language,
    OUT CHAR16                                          **ControllerName
    );

//
// Driver name table
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_UNICODE_STRING_TABLE gI2cMasterDriverNameTable[] = {
    { "eng;en", (CHAR16 *) L"I2C Master Driver" },
    { NULL , NULL }
};

//
// EFI Component Name Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME_PROTOCOL  gI2cMasterComponentName = {
    (EFI_COMPONENT_NAME_GET_DRIVER_NAME) I2cMasterGetDriverName,
    (EFI_COMPONENT_NAME_GET_CONTROLLER_NAME) I2cMasterGetControllerName,
    "eng"
};

//
// EFI Component Name 2 Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME2_PROTOCOL gI2cMasterComponentName2 = {
    I2cMasterGetDriverName,
    I2cMasterGetControllerName,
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
I2cMasterGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    )
{
    return LookupUnicodeString2 (
            Language,
            This->SupportedLanguages,
            gI2cMasterDriverNameTable,
            DriverName,
            (BOOLEAN)(This != &gI2cMasterComponentName2)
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
I2cMasterGetControllerName (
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
    Set the frequency for the I2C clock line.

    This routine must be called at or below TPL_NOTIFY.

    The software and controller do a best case effort of using the specified
    frequency for the I2C bus.  If the frequency does not match exactly then
    the I2C master protocol selects the next lower frequency to avoid
    exceeding the operating conditions for any of the I2C devices on the bus.
    For example if 400 KHz was specified and the controller's divide network
    only supports 402 KHz or 398 KHz then the I2C master protocol selects 398
    KHz.  If there are not lower frequencies available, then return
    EFI_UNSUPPORTED.

    @param[in] This           Pointer to an EFI_I2C_MASTER_PROTOCOL structure
    @param[in] BusClockHertz  Pointer to the requested I2C bus clock frequency
                              in Hertz.  Upon return this value contains the
                              actual frequency in use by the I2C controller.

    @retval EFI_SUCCESS           The bus frequency was set successfully.
    @retval EFI_ALREADY_STARTED   The controller is busy with another transaction.
    @retval EFI_INVALID_PARAMETER BusClockHertz is NULL
    @retval EFI_UNSUPPORTED       The controller does not support this frequency.

**/
EFI_STATUS
EFIAPI
AmiI2cSetBusFrequency (
    IN CONST EFI_I2C_MASTER_PROTOCOL   *This,
    IN OUT UINTN                       *BusClockHertz
    )
{
    AMI_I2C_SERVICE_BINDING    *I2cService;

    I2cService = AMI_I2C_SERVICE_BINDING_FROM_THIS(This);

    return I2cService->I2cHcOperationProtocol->SetConfiguration(
            I2cService->I2cHcOperationProtocol,
            *BusClockHertz
            );
}

/**

    Reset the I2C controller and configure it for use

    This routine must be called at or below TPL_NOTIFY.

    The I2C controller is reset.  The caller must call SetBusFrequench() after
    calling Reset().

    @param[in]     This       Pointer to an EFI_I2C_MASTER_PROTOCOL structure.

    @retval EFI_SUCCESS         The reset completed successfully.
    @retval EFI_ALREADY_STARTED The controller is busy with another transaction.
    @retval EFI_DEVICE_ERROR    The reset operation failed.

**/
EFI_STATUS
EFIAPI
AmiI2cReset (
    IN CONST EFI_I2C_MASTER_PROTOCOL *This
    )
{
    AMI_I2C_SERVICE_BINDING    *I2cService;

    I2cService = AMI_I2C_SERVICE_BINDING_FROM_THIS(This);

    return I2cService->I2cHcOperationProtocol->Reset(
            I2cService->I2cHcOperationProtocol,
            0
            );
}

/**

    Start an I2C transaction on the host controller.

    This routine must be called at or below TPL_NOTIFY.  For synchronous
    requests this routine must be called at or below TPL_CALLBACK.

    This function initiates an I2C transaction on the controller.  To
    enable proper error handling by the I2C protocol stack, the I2C
    master protocol does not support queuing but instead only manages
    one I2C transaction at a time.  This API requires that the I2C bus
    is in the correct configuration for the I2C transaction.

    The transaction is performed by sending a start-bit and selecting the
    I2C device with the specified I2C slave address and then performing
    the specified I2C operations.  When multiple operations are requested
    they are separated with a repeated start bit and the slave address.
    The transaction is terminated with a stop bit.

    When Event is NULL, StartRequest operates synchronously and returns
    the I2C completion status as its return value.

    When Event is not NULL, StartRequest synchronously returns EFI_SUCCESS
    indicating that the I2C transaction was started asynchronously.  The
    transaction status value is returned in the buffer pointed to by
    I2cStatus upon the completion of the I2C transaction when I2cStatus
    is not NULL.  After the transaction status is returned the Event is
    signaled.

    Note: The typical consumer of this API is the I2C host protocol.
    Extreme care must be taken by other consumers of this API to prevent
    confusing the third party I2C drivers due to a state change at the
    I2C device which the third party I2C drivers did not initiate.  I2C
    platform specific code may use this API within these guidelines.

    @param[in] This           Pointer to an EFI_I2C_MASTER_PROTOCOL structure.
    @param[in] SlaveAddress   Address of the device on the I2C bus.  Set the
                              I2C_ADDRESSING_10_BIT when using 10-bit addresses,
                              clear this bit for 7-bit addressing.  Bits 0-6
                              are used for 7-bit I2C slave addresses and bits
                              0-9 are used for 10-bit I2C slave addresses.
    @param[in] RequestPacket  Pointer to an EFI_I2C_REQUEST_PACKET
                              structure describing the I2C transaction.
    @param[in] Event          Event to signal for asynchronous transactions,
                              NULL for asynchronous transactions
    @param[out] I2cStatus     Optional buffer to receive the I2C transaction
                              completion status

    @retval EFI_SUCCESS           The asynchronous transaction was successfully
                                  started when Event is not NULL.
    @retval EFI_SUCCESS           The transaction completed successfully when
                                  Event is NULL.
    @retval EFI_ALREADY_STARTED   The controller is busy with another transaction.
    @retval EFI_BAD_BUFFER_SIZE   The RequestPacket->LengthInBytes value is too
                                  large.
    @retval EFI_DEVICE_ERROR      There was an I2C error (NACK) during the
                                  transaction.
    @retval EFI_INVALID_PARAMETER RequestPacket is NULL
    @retval EFI_NOT_FOUND         Reserved bit set in the SlaveAddress parameter
    @retval EFI_NO_RESPONSE       The I2C device is not responding to the slave
                                  address.  EFI_DEVICE_ERROR will be returned if
                                  the controller cannot distinguish when the NACK
                                  occurred.
    @retval EFI_OUT_OF_RESOURCES  Insufficient memory for I2C transaction
    @retval EFI_UNSUPPORTED       The controller does not support the requested
                                  transaction.

**/
EFI_STATUS
EFIAPI
AmiI2cStartRequest (
    IN CONST EFI_I2C_MASTER_PROTOCOL *This,
    IN UINTN                         SlaveAddress,
    IN EFI_I2C_REQUEST_PACKET        *RequestPacket,
    IN EFI_EVENT                     Event      OPTIONAL,
    OUT EFI_STATUS                   *I2cStatus OPTIONAL
    )
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    AMI_I2C_SERVICE_BINDING                 *I2cService;
    CONST EFI_I2C_CONTROLLER_CAPABILITIES   *I2cControllerCap;
    UINTN                                   StartBit;
    UINTN                                   TotalSize;
    UINTN                                   Operation;
    UINTN                                   OperationSize;

    I2cService = AMI_I2C_SERVICE_BINDING_FROM_THIS(This);
    I2cControllerCap = I2cService->I2cMasterProtocol.I2cControllerCapabilities;

    if (RequestPacket == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (RequestPacket->OperationCount == 0) {
        // 0-size operations ("pings") not supported
        return EFI_UNSUPPORTED;
    }

    TotalSize = 0;
    for (Operation = 0; Operation < RequestPacket->OperationCount; Operation++) {
        if ((RequestPacket->Operation[Operation].Flags & (~I2C_FLAG_READ)) != 0) {
            return EFI_INVALID_PARAMETER;
        }

        OperationSize = RequestPacket->Operation[Operation].LengthInBytes;
        if (OperationSize == 0) {
            return EFI_UNSUPPORTED;
        }

        TotalSize += OperationSize;
        if (RequestPacket->Operation[Operation].Flags & I2C_FLAG_READ) {
            // Check operation read maximum size
            if (OperationSize > I2cControllerCap->MaximumReceiveBytes) {
                return EFI_BAD_BUFFER_SIZE;
            }
        } else {
            // Check operation write maximum size
            if (OperationSize > I2cControllerCap->MaximumTransmitBytes) {
                return EFI_BAD_BUFFER_SIZE;
            }
        }
    }

    if (TotalSize > I2cControllerCap->MaximumTotalBytes) {
        return EFI_BAD_BUFFER_SIZE;
    }

    //
    // 10-bit address, bits 0-9 are used for 10-bit I2C slave addresses,
    // bits 10-30 are reserved bits and must be zero
    //
    // 7-bit address, Bits 0-6 are used for 7-bit I2C slave addresses,
    // bits 7-30 are reserved bits and must be zero
    //
    StartBit = (SlaveAddress & I2C_ADDRESSING_10_BIT) ? 10 : 7;
    if (BitFieldRead32 ((UINT32)SlaveAddress, StartBit, 30) != 0) {
        //
        // Reserved bit set in the SlaveAddress parameter
        //
        return EFI_NOT_FOUND;
    }

    Status = I2cService->I2cHcOperationProtocol->StartRequest(
            I2cService->I2cHcOperationProtocol,
            SlaveAddress,
            RequestPacket,
            Event,
            I2cStatus
            );

    if (EFI_ERROR (*I2cStatus)) {
        return *I2cStatus;
    }

    if (Event != NULL) {
       gBS->SignalEvent(Event);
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
I2cMasterSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                      Status;
    AMI_I2C_HOST_DEVICE_PATH        *I2cHostDp;
    AMI_I2C_HC_OPERATION_PROTOCOL   *I2cHcOperationProtocol;

    //
    // Test for the EfiI2cMasterProtocol
    //
    Status = gBS->OpenProtocol (
            Controller,
            &gEfiI2cMasterProtocolGuid,
            NULL,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_TEST_PROTOCOL
            );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get device path from Controller handle.
    //
    Status = gBS->OpenProtocol (
            Controller,
            &gEfiDevicePathProtocolGuid,
            (VOID **)&I2cHostDp,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = (I2cHostDp->DevicePath.Header.Type == HARDWARE_DEVICE_PATH &&
            I2cHostDp->DevicePath.Header.SubType == HW_VENDOR_DP &&
            I2cHostDp->Connect == TRUE) ? EFI_SUCCESS : EFI_UNSUPPORTED;

    if (EFI_ERROR (Status)) {
        return Status;
    }

    if (!CompareGuid (&I2cHostDp->DevicePath.Guid, &gAmiI2cHostDevicePathGuid)) {
        return EFI_UNSUPPORTED;
    }

    //
    // Get hc helper protocol
    //
    Status = gBS->OpenProtocol (
            Controller,
            &gAmiI2cHcOperationProtocolGuid,
            (VOID **)&I2cHcOperationProtocol,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_BY_DRIVER
            );

    if (!EFI_ERROR(Status)) {
        gBS->CloseProtocol (
                Controller,
                &gAmiI2cHcOperationProtocolGuid,
                This->DriverBindingHandle,
                Controller
                );
    }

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
I2cMasterStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                      Status;
    AMI_I2C_HOST_DEVICE_PATH        *I2cHostDp;
    AMI_I2C_SERVICE_BINDING         *AmiI2cServiceBinding = NULL;
    AMI_I2C_HC_OPERATION_PROTOCOL   *I2cHcOperationProtocol;
    STATIC CONST EFI_I2C_CONTROLLER_CAPABILITIES I2cControllerCap = {
        sizeof (EFI_I2C_CONTROLLER_CAPABILITIES),
        (UINT32) - 1,
        (UINT32) - 1,
        (UINT32) - 1,
    };

    //
    // Test for the gEfiI2cMasterProtocolGuid
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gEfiI2cMasterProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Check Controller from device path.
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiDevicePathProtocolGuid,
                    (VOID **)&I2cHostDp,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_GET_PROTOCOL
                    );

    if (!EFI_ERROR(Status)) {
        Status = (I2cHostDp->DevicePath.Header.Type == HARDWARE_DEVICE_PATH &&
                  I2cHostDp->DevicePath.Header.SubType == HW_VENDOR_DP) ?
                  EFI_SUCCESS : EFI_UNSUPPORTED;

        if (!EFI_ERROR(Status)){
            if (CompareMem(&I2cHostDp->DevicePath.Guid,&gAmiI2cHostDevicePathGuid,sizeof(EFI_GUID))) return EFI_UNSUPPORTED;
        } else {
            return Status;
        }
    }

    //
    // Get hc helper protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiI2cHcOperationProtocolGuid,
                    (VOID **)&I2cHcOperationProtocol,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    //
    // Create the I2c service binding.
    //
    AmiI2cServiceBinding = AllocateZeroPool (sizeof (AMI_I2C_SERVICE_BINDING));
    if (AmiI2cServiceBinding == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    AmiI2cServiceBinding->Signature                                   = AMI_I2C_SRV_SIGNATURE;
    AmiI2cServiceBinding->I2cHostDevicePath                           = I2cHostDp;
    AmiI2cServiceBinding->I2cMasterProtocol.SetBusFrequency           = AmiI2cSetBusFrequency;
    AmiI2cServiceBinding->I2cMasterProtocol.Reset                     = AmiI2cReset;
    AmiI2cServiceBinding->I2cMasterProtocol.StartRequest              = AmiI2cStartRequest;
    AmiI2cServiceBinding->I2cMasterProtocol.I2cControllerCapabilities = &I2cControllerCap;
    AmiI2cServiceBinding->I2cHcOperationProtocol                      = I2cHcOperationProtocol;

    //
    // Install the I2c service Binding
    //
    Status = gBS->InstallMultipleProtocolInterfaces (
                  &Controller,
                  &gEfiI2cMasterProtocolGuid,
                  &AmiI2cServiceBinding->I2cMasterProtocol,
                  &gAmiI2cMasterServiceBindingProtocolGuid,
                  &AmiI2cServiceBinding->I2cMasterProtocol,
                  NULL
                  );

ERROR:

    if (EFI_ERROR (Status)) {
        gBS->CloseProtocol (
                Controller,
                &gAmiI2cHcOperationProtocolGuid,
                This->DriverBindingHandle,
                Controller
                );

        if (AmiI2cServiceBinding) {
            FreePool (AmiI2cServiceBinding);
            AmiI2cServiceBinding = NULL;
        }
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
I2cMasterStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                      Status;
    AMI_I2C_SERVICE_BINDING         *AmiI2cServiceBinding;
    EFI_I2C_MASTER_PROTOCOL         *I2cMasterProtocol;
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
            &gAmiI2cHcOperationProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    gBS->UninstallMultipleProtocolInterfaces (
             Controller,
             &gEfiI2cMasterProtocolGuid,
             &AmiI2cServiceBinding->I2cMasterProtocol,
             &gAmiI2cMasterServiceBindingProtocolGuid,
             &AmiI2cServiceBinding->I2cMasterProtocol,
             NULL
             );

    if (AmiI2cServiceBinding) {
        FreePool(AmiI2cServiceBinding->I2cHostDevicePath);
        FreePool(AmiI2cServiceBinding);
    }

    return Status;
}

EFI_DRIVER_BINDING_PROTOCOL gI2cMasterBinding = {
    I2cMasterSupported,
    I2cMasterStart,
    I2cMasterStop,
    0x10,
    NULL,
    NULL
};


/**
  The user Entry Point for initial I2cMaster module. The user code starts with this function.

  @param[in] ImageHandle    The firmware allocated handle for the EFI image.
  @param[in] SystemTable    A pointer to the EFI System Table.

  @retval EFI_SUCCESS       The entry point is executed successfully.
  @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeI2cMasterDriver(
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
             &gI2cMasterBinding,
             NULL,
             &gI2cMasterComponentName,
             &gI2cMasterComponentName2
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
