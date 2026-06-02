//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file HidAbsolutePointer.c
    HID AbsolutePointer device support implementation.

**/


#include "HidAbsolutePointer.h"

EFI_DRIVER_BINDING_PROTOCOL gAmiHidAbsBinding = {
    AmiHidAbsSupported,
    AmiHidAbsStart,
    AmiHidAbsStop,
    0x10,
    NULL,
    NULL
};

/**
    Event notification function for EFI_ABSOLUTE_POINTER_PROTOCOL.WaitForInput event.

    @param  Event        Event to be signaled when there's input from mouse.
    @param  Context      Points to USB_MOUSE_ABSOLUTE_POINTER_DEV instance.

    @retval NONE

**/
VOID
EFIAPI
AbsPointerWaitForInput (
  IN  EFI_EVENT               Event,
  IN  VOID                    *Context
  )
{
    HID_ABS_DEV               *HidAbsDev;

    HidAbsDev = (HID_ABS_DEV *) Context;

    if (HidAbsDev->StateChanged == TRUE) {
        gBS->SignalEvent(Event);
    }
}


/**
    Receive the data then get x,y value pass point to
    Absoulte pointer protocol.

    @param[in] Context - Struct for HID_SIMPLE_POINTER_DEV
    @param[in] Data - Read data from HID device

    @retval NONE

**/
VOID
HidProcessAbsPointerData (
    IN     VOID                       *Context,
    IN     UINT8                      *Data
    )
{
    UINTN               X;
    UINTN               Y;
    UINTN               Tip;
    HID_ABS_DEV         *HidAbsDev = (HID_ABS_DEV *) Context;

    X = HidGetReportFieldData (
            Data,
            HidAbsDev->DataOffset[X_FIELD],
            HidAbsDev->AbsReportFeilds[X_FIELD]->ReportSize
            );

    Y = HidGetReportFieldData (
            Data,
            HidAbsDev->DataOffset[Y_FIELD],
            HidAbsDev->AbsReportFeilds[Y_FIELD]->ReportSize
            );

    Tip = HidGetReportFieldData (
            Data,
            HidAbsDev->DataOffset[TIP_FIELD],
            HidAbsDev->AbsReportFeilds[TIP_FIELD]->ReportSize
            );

    HidAbsDev->AbsState[HidAbsDev->BufferIn].CurrentX = X;
    HidAbsDev->AbsState[HidAbsDev->BufferIn].CurrentY = Y;
    HidAbsDev->AbsState[HidAbsDev->BufferIn].ActiveButtons = Tip ? EFI_ABSP_TouchActive : 0;
    HidAbsDev->StateChanged = TRUE;

    //
    // Advance the buffer if released or touched.
    //
    if (HidAbsDev->LastAbsState.ActiveButtons != HidAbsDev->AbsState[HidAbsDev->BufferIn].ActiveButtons) {
        CopyMem (
                &HidAbsDev->LastAbsState,
                &HidAbsDev->AbsState[HidAbsDev->BufferIn],
                sizeof(EFI_ABSOLUTE_POINTER_STATE)
                );

        HidAbsDev->BufferIn++;
        if (HidAbsDev->BufferIn == STATE_BUFFER_SIZE) {
            HidAbsDev->BufferIn = 0;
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
HidAbsReset (
  IN EFI_ABSOLUTE_POINTER_PROTOCOL  *This,
  IN BOOLEAN                        ExtendedVerification
  )
{
    HID_ABS_DEV         *HidAbsDev = HID_ABS_DEV_FROM_THIS(This, AbsolutePointer);

    ZeroMem (HidAbsDev->AbsState, sizeof(EFI_ABSOLUTE_POINTER_PROTOCOL) * STATE_BUFFER_SIZE);
    HidAbsDev->StateChanged = FALSE;
    HidAbsDev->BufferIn     = 0;
    HidAbsDev->BufferOut    = 0;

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
HidAbsPointerGetState (
    IN   EFI_ABSOLUTE_POINTER_PROTOCOL  *This,
    OUT  EFI_ABSOLUTE_POINTER_STATE     *State
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    HID_ABS_DEV         *HidAbsDev = HID_ABS_DEV_FROM_THIS(This, AbsolutePointer);

    if (State == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (HidAbsDev->StateChanged == FALSE) {
        return EFI_NOT_READY;
    }

    CopyMem (
            State,
            &HidAbsDev->AbsState[HidAbsDev->BufferOut],
            sizeof (EFI_ABSOLUTE_POINTER_STATE)
            );

    if (HidAbsDev->BufferOut != HidAbsDev->BufferIn) {
        HidAbsDev->BufferOut++;
        if (HidAbsDev->BufferOut == STATE_BUFFER_SIZE) {
            HidAbsDev->BufferOut = 0;
        }
    }

    if (HidAbsDev->BufferOut == HidAbsDev->BufferIn) {
        HidAbsDev->StateChanged = FALSE;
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
AmiHidAbsSupported (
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
    // check HidDevType is AbsPoint or not,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    if (HidDevice->HidDevType != HID_DEV_TYPE_POINT) return EFI_UNSUPPORTED;

    //
    // check the gEfiAbsolutePointerProtocolGuid is onto AmiHidService->Controller,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiAbsolutePointerProtocolGuid,
                    NULL,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                    );

    if (!EFI_ERROR (Status)) return EFI_ALREADY_STARTED;

    return EFI_SUCCESS;
}

/**
    Get the feature report of Absolute device.

    @param[in]  AmiHidIo             A pointer to the AMI_HID_IO instance.
    @param[in]  HidDevice            A pointer to the AMI_HID_DEVICE_PROTOCOL instance.

    @retval EFI_SUCCESS              Get feature report success
            EFI_OUT_OF_RESOURCES     The request could not be completed due to a lack of resources.
**/
EFI_STATUS
HidAbsDevGetFeatureReport (
    IN       AMI_HID_IO                       *AmiHidIo,
    IN       AMI_HID_DEVICE_PROTOCOL          *HidDevice
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    HID_REPORT                      *HidReport;
    LIST_ENTRY                      *Link;
    LIST_ENTRY                      *ReportList;
    UINT8                           *ReadData;
    UINT16                          DataSize;

    ReportList = &HidDevice->AmiHidService->HidReportList.ReportList[FEATURE_REPORT];
    for (Link = GetFirstNode(ReportList); !IsNull(ReportList, Link); Link = GetNextNode (ReportList, Link)) {
        HidReport = HID_REPORT_FROM_LIST_NODE (Link);
        if (HidReport->HidDevType != HID_DEV_TYPE_POINT) {
            continue;
        }

        if (HidReport->ReportTotalSize < 8) {
            DataSize = 1;
        } else {
            if (HidReport->ReportTotalSize % 8) {
                DataSize = (HidReport->ReportTotalSize) / 8 + 1;
            } else {
                DataSize = HidReport->ReportTotalSize / 8;
            }
        }

        //
        //  Reserved 3 bytes for report header
        //  offset 0x00 ~ 0x01 - Report Length
        //  offset 0x02        - Report id
        //  Offset 0x03 ~ 0xN  - Report Data
        //
        DataSize = DataSize + sizeof (UINT16) + sizeof (UINT8);
        ReadData  = AllocateZeroPool(DataSize);
        if (ReadData == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }

        Status = AmiHidIo->GetReportRequest (
                AmiHidIo,
                HID_FEATURE_REPORT_REQUEST,
                HidReport->ReportId,
                ReadData,
                DataSize
                );

        if (EFI_ERROR (Status)) {
            break;
        }

        if (ReadData) {
            FreePool(ReadData);
            ReadData = NULL;
        }
    }

    if (ReadData) {
        FreePool(ReadData);
        ReadData = NULL;
    }

    return Status;
}

/**
    Set the absolute device as the specified mode.

    @param[in]  AmiHidIo             A pointer to the AMI_HID_IO instance.
    @param[in]  HidDevice            A pointer to the AMI_HID_DEVICE_PROTOCOL instance.
    @param[in]  Mode                 The current input mode configuration for a device

    @retval EFI_SUCCESS              Get feature report success
            EFI_OUT_OF_RESOURCES     The request could not be completed due to a lack of resources.
**/

EFI_STATUS
HidAbsDevSetMode (
    IN       AMI_HID_IO                 *AmiHidIo,
    IN       AMI_HID_DEVICE_PROTOCOL    *HidDevice,
    IN       UINT8                      Mode
    )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           *ReadData = NULL;
    UINT16                          DataSize;
    UINT8                           DeviceMode;
    HID_REPORT                      *HidReport = NULL;
    HID_REPORT_FIELD                *DevModeField = NULL;
    LIST_ENTRY                      *Link;
    LIST_ENTRY                      *ReportList;

    //
    // According to HUTRR34.pdf To find Digitizer Configuration(0x000D000E) and try to get the Device Mode Usage(0x000D0052)
    // Device mode (0x52) - The current input mode configuration for a device.
    //    0 as a mouse.
    //    1 as single input device (single touch or pen device)
    //    2 as multi-input device
    // Set the device mode as single input device as default
    //
    ReportList = &HidDevice->AmiHidService->HidReportList.ReportList[FEATURE_REPORT];
    for (Link = GetFirstNode(ReportList); !IsNull(ReportList, Link); Link = GetNextNode (ReportList, Link)) {
        HidReport = HID_REPORT_FROM_LIST_NODE (Link);
        if (HidReport->TopLvlColUsage == SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_CONFIGURATION)) {
            DevModeField = HidGetReportFieldByUsage (
                    HidReport,
                    SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_DEVICE_MODE)
                    );
            if (DevModeField) {
                if (HidReport->ReportTotalSize < 8) {
                    DataSize = 1;
                } else {
                    if (HidReport->ReportTotalSize % 8) {
                        DataSize = (HidReport->ReportTotalSize) / 8 + 1;
                    } else {
                        DataSize = HidReport->ReportTotalSize / 8;
                    }
                }

                ReadData = AllocateZeroPool(DataSize);
                if (ReadData == NULL) {
                    return EFI_OUT_OF_RESOURCES;
                }

                Status = AmiHidIo->GetReportRequest (
                        AmiHidIo,
                        HID_FEATURE_REPORT_REQUEST,
                        HidReport->ReportId,
                        ReadData,
                        DataSize
                        );
                if (EFI_ERROR (Status)) {
                    goto SET_MODE_ERROR;
                }

                DeviceMode = (UINT8)HidGetReportFieldData (
                        ReadData,
                        DevModeField->ReportOffset,
                        DevModeField->ReportSize * DevModeField->ReportCount
                        );

                if (DeviceMode != Mode) {
                    HidSetReportFieldData (
                            ReadData,
                            DevModeField->ReportOffset,
                            DevModeField->ReportSize * DevModeField->ReportCount,
                            Mode
                            );

                    Status = AmiHidIo->SetReportRequest (
                            AmiHidIo,
                            HID_FEATURE_REPORT_REQUEST,
                            HidReport->ReportId,
                            ReadData,
                            DataSize
                            );
                    if (EFI_ERROR (Status)) {
                        goto SET_MODE_ERROR;
                    }
                }

                if (ReadData) {
                    FreePool (ReadData);
                    ReadData = NULL;
                }
            }
        }
    }

SET_MODE_ERROR:

    if (ReadData) {
        FreePool(ReadData);
        ReadData = NULL;
    }

    return Status;
}

/**
    Install the related protocols for Absolute device.
    1). EFI_ABSOLUTE_POINTER_PROTOCOL

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  Controller     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  DevicePath     A pointer to the remaining portion of a device path.  This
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
    @param[in]  HidAbsDev      A pointer to the HID_ABS_DEV instance.
    @param[in]  HidDevice      A pointer to the AMI_HID_DEVICE_PROTOCOL instance.

    @retval EFI_SUCCESS        Success to install Absolute protocol.
    @retval Others             Fail to install Absolute protocol.

**/
EFI_STATUS
InstallAbsProtocol(
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *DevicePath,
    IN  HID_ABS_DEV                      *HidAbsDev,
    IN  AMI_HID_DEVICE_PROTOCOL          *HidDevice
)
{
    EFI_STATUS                Status;
    HID_REPORT_LIST           *HidReportList;

    HidReportList                            = &HidDevice->AmiHidService->HidReportList;
    HidAbsDev->ReportId                      = HidDevice->ReportId;
    HidAbsDev->HidReport[INPUT_REPORT]   = HidGetReportById (
            HidReportList,
            HidAbsDev->ReportId,
            INPUT_REPORT
            );
    HidAbsDev->HidReport[OUTPUT_REPORT]  = HidGetReportById (
            HidReportList,
            HidAbsDev->ReportId,
            OUTPUT_REPORT
            );
    HidAbsDev->HidReport[FEATURE_REPORT] = HidGetReportById (
            HidReportList,
            HidAbsDev->ReportId,
            FEATURE_REPORT
            );

    //
    // Get X Field.
    //
    HidAbsDev->AbsReportFeilds[X_FIELD] = HidGetReportFieldByUsage (
                            HidAbsDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_X)
                            );
    if (HidAbsDev->AbsReportFeilds[X_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidAbsDev->DataOffset[X_FIELD] = HidGetUsageOffset (
            HidAbsDev->AbsReportFeilds[X_FIELD],
            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_X)
            );

    //
    // Get Y Feild
    //
    HidAbsDev->AbsReportFeilds[Y_FIELD] = HidGetReportFieldByUsage (
                            HidAbsDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_Y)
                            );
    if (HidAbsDev->AbsReportFeilds[Y_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidAbsDev->DataOffset[Y_FIELD] = HidGetUsageOffset (
            HidAbsDev->AbsReportFeilds[Y_FIELD],
            SET_USAGE(HID_UP_GENDESK, HID_GENDESK_Y)
            );

    //
    // Get Tip Field
    //
    HidAbsDev->AbsReportFeilds[TIP_FIELD] = HidGetReportFieldByUsage (
                            HidAbsDev->HidReport[INPUT_REPORT],
                            SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_TIP_SWITCH)
                            );
    if (HidAbsDev->AbsReportFeilds[TIP_FIELD] == NULL) return EFI_INVALID_PARAMETER;
    HidAbsDev->DataOffset[TIP_FIELD] = HidGetUsageOffset (
            HidAbsDev->AbsReportFeilds[TIP_FIELD],
            SET_USAGE(HID_UP_DIGITIZER, HID_DIGITIZER_TIP_SWITCH)
            );

    //
    // Initialize the Hid Absolute device.
    //
    HidAbsDev->Signature                = HID_ABS_DEV_SIGNATURE;
    HidAbsDev->HidDevice                = HidDevice;

    HidAbsDev->Mode.Attributes          = EFI_ABSP_SupportsPressureAsZ;
    HidAbsDev->Mode.AbsoluteMinX        = HidAbsDev->AbsReportFeilds[X_FIELD]->LogicMin;
    HidAbsDev->Mode.AbsoluteMaxX        = HidAbsDev->AbsReportFeilds[X_FIELD]->LogicMax;
    HidAbsDev->Mode.AbsoluteMinY        = HidAbsDev->AbsReportFeilds[Y_FIELD]->LogicMin;
    HidAbsDev->Mode.AbsoluteMaxY        = HidAbsDev->AbsReportFeilds[Y_FIELD]->LogicMax;
    HidAbsDev->Mode.AbsoluteMinZ        = 0;
    HidAbsDev->Mode.AbsoluteMaxZ        = 0;

    HidAbsDev->AbsolutePointer.Reset    = HidAbsReset;
    HidAbsDev->AbsolutePointer.GetState = HidAbsPointerGetState;
    HidAbsDev->AbsolutePointer.Mode     = &HidAbsDev->Mode;

    Status = gBS->InstallMultipleProtocolInterfaces(
                &Controller,
                &gEfiAbsolutePointerProtocolGuid, &HidAbsDev->AbsolutePointer,
                NULL
                );

    ASSERT_EFI_ERROR (Status);
    DEBUG((DEBUG_INFO|DEBUG_ERROR, "InstallHidAbs: done (%r).\n", Status));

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
AmiHidAbsStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;
    HID_ABS_DEV               *HidAbsDev;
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

    // Instances of Abs device private data
    HidAbsDev = AllocateZeroPool (sizeof (HID_ABS_DEV));
    if (HidAbsDev == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    Status = InstallAbsProtocol(This, Controller, RemainingDevicePath, HidAbsDev, HidDevice);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = gBS->CreateEvent (
            EVT_NOTIFY_WAIT,
            TPL_NOTIFY,
            AbsPointerWaitForInput,
            HidAbsDev,
            &HidAbsDev->AbsolutePointer.WaitForInput
            );
    if (EFI_ERROR(Status)) {
        goto ERROR;
    }

    //
    // Without check the return status.
    // The device mode depend the device FW supprot.
    //
    HidAbsDevSetMode(AmiHidIo, HidDevice, HID_DG_DEV_MODE_SINGLE_INPUT);

    Status = HidAbsDevGetFeatureReport(AmiHidIo, HidDevice);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->RegisterHidIoCallback (
            AmiHidIo,
            ReportId,
            (VOID*)HidAbsDev,
            HidProcessAbsPointerData
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->ConfigureDevice(AmiHidIo, HID_DEV_TYPE_POINT);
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

    if (HidAbsDev) {
        gBS->UninstallProtocolInterface (
             Controller,
             &gEfiAbsolutePointerProtocolGuid,
             &HidAbsDev->AbsolutePointer
             );

        FreePool(HidAbsDev);
        HidAbsDev = NULL;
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
AmiHidAbsStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                      Status;
    EFI_ABSOLUTE_POINTER_PROTOCOL   *AbsPointer;
    HID_ABS_DEV                     *HidAbsDev;
    AMI_HID_DEVICE_PROTOCOL         *HidDevice;
    AMI_HID_IO                      *AmiHidIo;
    UINT8                           ReportId;

    Status = gBS->OpenProtocol(
            Controller,
            &gEfiAbsolutePointerProtocolGuid,
            (VOID **)&AbsPointer,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = gBS->OpenProtocol(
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


    HidAbsDev = HID_ABS_DEV_FROM_THIS(AbsPointer, AbsolutePointer);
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
             &gEfiAbsolutePointerProtocolGuid,
             AbsPointer
             );

    FreePool(HidAbsDev);

    return Status;
}

/**
    The Entry Point for initial Hid Absolute Pointer device driver.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeAmiAbsolutePointer(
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
             &gAmiHidAbsBinding,
             ImageHandle,//NULL,
             &gAmiHidAbsComponentName,
             &gAmiHidAbsComponentName2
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
