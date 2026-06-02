//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file HidSimplePointer.c
    HID SimplePointer device support implementation.
**/


#include "HidSimplePointer.h"

EFI_DRIVER_BINDING_PROTOCOL gAmiHidSimplePointerBinding = {
    AmiHidSimplePointerSupported,
    AmiHidSimplePointerStart,
    AmiHidSimplePointerStop,
    0x10,
    NULL,
    NULL
};

/**
    Event notification function for EFI_SIMPLE_POINTER_PROTOCOL.WaitForInput event.

    @param  Event        Event to be signaled when there's input from mouse.
    @param  Context      Points to USB_MOUSE_DEV instance.

**/
VOID
EFIAPI
SimplePointerWaitForInput (
    IN  EFI_EVENT               Event,
    IN  VOID                    *Context
    )
{
    HID_SIMPLE_POINTER_DEV          *HidSmpDev;

    HidSmpDev = (HID_SIMPLE_POINTER_DEV *)Context;

    if (HidSmpDev->StateChanged == TRUE) {
        gBS->SignalEvent(Event);
    }
}


/**
    Receive the data then get x,y and button value pass point to
    simple pointer protocol.

    @param[in] Context - Struct for HID_SIMPLE_POINTER_DEV
    @param[in] Data - Read data from HID device

    @retval NONE

**/
VOID
HidProcessSimplePointerData (
    IN     VOID                       *Context,
    IN     UINT8                      *Data
    )
{
    UINTN                       X;
    UINTN                       Y;
    UINTN                       Button;
    HID_SIMPLE_POINTER_DEV      *HidSmpDev = (HID_SIMPLE_POINTER_DEV *)Context;

    X = HidGetReportFieldData (
            Data,
            HidSmpDev->DataOffset[X_FIELD],
            HidSmpDev->SmpReportFields[X_FIELD]->ReportSize
            );

    Y = HidGetReportFieldData (
            Data,
            HidSmpDev->DataOffset[Y_FIELD],
            HidSmpDev->SmpReportFields[Y_FIELD]->ReportSize
            );

    Button = HidGetReportFieldData (
            Data,
            HidSmpDev->DataOffset[BTN_FIELD],
            (HidSmpDev->SmpReportFields[BTN_FIELD]->ReportSize *
            HidSmpDev->SmpReportFields[BTN_FIELD]->ReportCount)
            );

    HidSmpDev->SmpState[HidSmpDev->BufferIn].RelativeMovementX = (INT8) X;
    HidSmpDev->SmpState[HidSmpDev->BufferIn].RelativeMovementY = (INT8) Y;
    HidSmpDev->SmpState[HidSmpDev->BufferIn].LeftButton        = (Button & BIT0) ? TRUE : FALSE;
    HidSmpDev->SmpState[HidSmpDev->BufferIn].RightButton       = (Button & BIT1) ? TRUE : FALSE;
    HidSmpDev->StateChanged = TRUE;

    if ((HidSmpDev->LastSmpState.LeftButton != HidSmpDev->SmpState[HidSmpDev->BufferIn].LeftButton) ||
        (HidSmpDev->LastSmpState.RightButton != HidSmpDev->SmpState[HidSmpDev->BufferIn].RightButton)) {
        CopyMem (
                &HidSmpDev->LastSmpState,
                &HidSmpDev->SmpState[HidSmpDev->BufferIn],
                sizeof (EFI_SIMPLE_POINTER_STATE)
                );
        HidSmpDev->BufferIn++;
        if (HidSmpDev->BufferIn == STATE_BUFFER_SIZE) {
            HidSmpDev->BufferIn = 0;
        }
    }
}

/**
    Reset the input device and optionally run diagnostics

    @param  This                 Protocol instance pointer.
    @param  ExtendedVerification Driver may perform diagnostics on reset.

    @retval EFI_SUCCESS          The device was reset.
    @retval EFI_DEVICE_ERROR     The device is not functioning properly and could not be reset.

**/
EFI_STATUS
EFIAPI
HidSimplePointerReset (
    IN EFI_SIMPLE_POINTER_PROTOCOL    *This,
    IN BOOLEAN                        ExtendedVerification
    )
{
    HID_SIMPLE_POINTER_DEV      *HidSmpDev = HID_SIMPLE_POINTER_DEV_FROM_THIS(This, SimplePointer);

    ZeroMem (HidSmpDev->SmpState, sizeof (EFI_SIMPLE_POINTER_STATE) * STATE_BUFFER_SIZE);
    HidSmpDev->StateChanged = FALSE;
    HidSmpDev->BufferIn     = 0;
    HidSmpDev->BufferOut    = 0;

    return EFI_SUCCESS;
}

/**
    Retrieves the current state of a pointer device.

    @param  This                  A pointer to the EFI_ABSOLUTE_POINTER_PROTOCOL instance.
    @param  MouseState            A pointer to the state information on the pointer device.

    @retval EFI_SUCCESS           The state of the pointer device was returned in State.
    @retval EFI_NOT_READY         The state of the pointer device has not changed since the last call to
                                  GetState().
    @retval EFI_DEVICE_ERROR      A device error occurred while attempting to retrieve the pointer device's
                                  current state.
    @retval EFI_INVALID_PARAMETER State is NULL.

**/
EFI_STATUS
EFIAPI
HidSimplePointerGetState (
    IN   EFI_SIMPLE_POINTER_PROTOCOL  *This,
    OUT  EFI_SIMPLE_POINTER_STATE     *MouseState
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    HID_SIMPLE_POINTER_DEV      *HidSmpDev = HID_SIMPLE_POINTER_DEV_FROM_THIS(This, SimplePointer);

    if (HidSmpDev->StateChanged == FALSE) {
        return EFI_NOT_READY;
    }

    CopyMem (
            MouseState,
            &HidSmpDev->SmpState[HidSmpDev->BufferOut],
            sizeof(EFI_SIMPLE_POINTER_STATE)
            );

    if (HidSmpDev->BufferOut != HidSmpDev->BufferIn) {
        HidSmpDev->BufferOut++;
        if (HidSmpDev->BufferOut == STATE_BUFFER_SIZE) {
            HidSmpDev->BufferOut = 0;
        }
    }

    if (HidSmpDev->BufferOut == HidSmpDev->BufferIn) {
        HidSmpDev->StateChanged = FALSE;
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
AmiHidSimplePointerSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;

    //
    // Get AmiHidService binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidDeviceProtocolGuid,
                    (VOID **)&HidDevice,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) return Status;

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    //
    // check HidDevType is mouse or not,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    if (HidDevice->HidDevType != HID_DEV_TYPE_MOUSE) return EFI_UNSUPPORTED;
    //
    // check the gEfiSimplePointerProtocolGuid is onto AmiHidService->Controller,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiSimplePointerProtocolGuid,
                    NULL,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                    );

    if (!EFI_ERROR (Status)) return EFI_ALREADY_STARTED;

    return EFI_SUCCESS;
}

/**
    Install the related protocols for SimplePointer device.
    1). EFI_SIMPLE_POINTER_PROTOCOL

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  Controller     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  DevicePath  A pointer to the remaining portion of a device path.  This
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

    @param[in]  HidKeyboardDev       A pointer to the HID_ABS_DEV instance.
    @param[in]  HidDevice            A pointer to the AMI_HID_DEVICE_PROTOCOL instance.

    @retval EFI_SUCCESS              Success to install absolute protocol.
    @retval Others                   Fail to install absolute protocol.

**/
EFI_STATUS
InstallSimplePointerProtocol(
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *DevicePath,
    IN  HID_SIMPLE_POINTER_DEV           *HidSmpDev,
    IN  AMI_HID_DEVICE_PROTOCOL          *HidDevice
    )
{
    EFI_STATUS                Status;
    HID_REPORT_LIST           *HidReportList;

    HidReportList                            = &HidDevice->AmiHidService->HidReportList;
    HidSmpDev->ReportId                      = HidDevice->ReportId;
    HidSmpDev->HidReport[INPUT_REPORT]   = HidGetReportById (
            HidReportList,
            HidSmpDev->ReportId,
            INPUT_REPORT
            );
    HidSmpDev->HidReport[OUTPUT_REPORT]  = HidGetReportById (
            HidReportList,
            HidSmpDev->ReportId,
            OUTPUT_REPORT
            );
    HidSmpDev->HidReport[FEATURE_REPORT] = HidGetReportById (
            HidReportList,
            HidSmpDev->ReportId,
            FEATURE_REPORT
            );

    //
    // Get X Field.
    //
    HidSmpDev->SmpReportFields[X_FIELD] = HidGetReportFieldByUsage (
                            HidSmpDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_X)
                            );
    if (HidSmpDev->SmpReportFields[X_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidSmpDev->DataOffset[X_FIELD] = HidGetUsageOffset (
            HidSmpDev->SmpReportFields[X_FIELD],
            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_X)
            );

    //
    // Get Y Field.
    //
    HidSmpDev->SmpReportFields[Y_FIELD] = HidGetReportFieldByUsage (
                            HidSmpDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_Y)
                            );
    if (HidSmpDev->SmpReportFields[Y_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidSmpDev->DataOffset[Y_FIELD] = HidGetUsageOffset (
            HidSmpDev->SmpReportFields[Y_FIELD],
            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_Y)
            );

    //
    // Get Button Field.
    //
    HidSmpDev->SmpReportFields[BTN_FIELD] = HidGetReportFieldByUsage (
                            HidSmpDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_BUTTON, HID_BUTTON_BUTTON1)
                            );
    if (HidSmpDev->SmpReportFields[BTN_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidSmpDev->DataOffset[BTN_FIELD] = HidGetUsageOffset (
            HidSmpDev->SmpReportFields[BTN_FIELD],
            SET_USAGE(HID_UP_BUTTON, HID_BUTTON_BUTTON1)
            );

    HidSmpDev->Signature              = HID_SIMPLE_POINTER_DEV_SIGNATURE;
    HidSmpDev->HidDevice              = HidDevice;

    HidSmpDev->Mode.ResolutionX       = 2;
    HidSmpDev->Mode.ResolutionY       = 2;
    HidSmpDev->Mode.ResolutionZ       = 2;
    HidSmpDev->Mode.RightButton       = TRUE;
    HidSmpDev->Mode.LeftButton        = TRUE;

    HidSmpDev->SimplePointer.Reset    = HidSimplePointerReset;
    HidSmpDev->SimplePointer.GetState = HidSimplePointerGetState;
    HidSmpDev->SimplePointer.Mode     = &HidSmpDev->Mode;

    Status = gBS->InstallMultipleProtocolInterfaces(
                &Controller,
                &gEfiSimplePointerProtocolGuid, &HidSmpDev->SimplePointer,
                NULL
                );

    ASSERT_EFI_ERROR (Status);
    DEBUG((DEBUG_INFO|DEBUG_ERROR, "InstallHidSimplePointer: done (%r).\n", Status));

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
AmiHidSimplePointerStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;
    HID_SIMPLE_POINTER_DEV    *HidSmpDev;
    AMI_HID_IO                *AmiHidIo;
    UINT8                     ReportId;

    //
    // Get Ami gAmiHidDeviceProtocol binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidDeviceProtocolGuid,
                    (VOID **)&HidDevice,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    AmiHidIo = HidDevice->AmiHidService->HidIo;
    ReportId = HidDevice->ReportId;

    // Instances of SimplePointer device private data
    HidSmpDev = AllocateZeroPool(sizeof(HID_SIMPLE_POINTER_DEV));
    if (HidSmpDev == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    Status = InstallSimplePointerProtocol(This, Controller, RemainingDevicePath, HidSmpDev, HidDevice);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = gBS->CreateEvent (
            EVT_NOTIFY_WAIT,
            TPL_NOTIFY,
            SimplePointerWaitForInput,
            HidSmpDev,
            &HidSmpDev->SimplePointer.WaitForInput
            );
    if (EFI_ERROR(Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->RegisterHidIoCallback (
            AmiHidIo,
            ReportId,
            (VOID*)HidSmpDev,
            HidProcessSimplePointerData
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->ConfigureDevice(AmiHidIo, HID_DEV_TYPE_MOUSE);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    return Status;

ERROR:

    AmiHidIo->UnRegisterHidIoCallback (
            AmiHidIo,
            ReportId
            );

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    if (HidSmpDev) {
        gBS->UninstallProtocolInterface (
                Controller,
                &gEfiSimplePointerProtocolGuid,
                &HidSmpDev->SimplePointer
                );

        FreePool(HidSmpDev);
        HidSmpDev = NULL;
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
AmiHidSimplePointerStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                      Status;
    EFI_SIMPLE_POINTER_PROTOCOL     *SimplePoint;
    HID_SIMPLE_POINTER_DEV          *HidSimplePointerDev;
    AMI_HID_DEVICE_PROTOCOL         *HidDevice;
    AMI_HID_IO                      *AmiHidIo;
    UINT8                           ReportId;

    Status = gBS->OpenProtocol (
            Controller,
            &gEfiSimplePointerProtocolGuid,
            (VOID **)&SimplePoint,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = gBS->OpenProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            (VOID **)&HidDevice,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    HidSimplePointerDev = HID_SIMPLE_POINTER_DEV_FROM_THIS(SimplePoint, SimplePointer);
    AmiHidIo = HidDevice->AmiHidService->HidIo;
    ReportId = HidDevice->ReportId;

    AmiHidIo->UnRegisterHidIoCallback (
            AmiHidIo,
            ReportId
            );

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    gBS->UninstallProtocolInterface (
             Controller,
             &gEfiSimplePointerProtocolGuid,
             SimplePoint
             );


    FreePool(HidSimplePointerDev);
    return Status;
}

/**
    The Entry Point for initial Hid Simple Pointer device driver.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeAmiSimplePointer(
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
             &gAmiHidSimplePointerBinding,
             ImageHandle,//NULL,
             &gAmiHidSimplePointerComponentName,
             &gAmiHidSimplePointerComponentName2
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
