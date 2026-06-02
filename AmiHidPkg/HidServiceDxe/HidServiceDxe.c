//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file HidServiceDxe.c
     Implement AMI HidService driver for HID device.
**/

#include "HidServiceDxe.h"

EFI_DRIVER_BINDING_PROTOCOL gAmiHidServiceBinding = {
    AmiHidServiceSupported,
    AmiHidServiceStart,
    AmiHidServiceStop,
    0x10,
    NULL,
    NULL
};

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
AmiHidServiceSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS        Status;
    AMI_HID_IO        *HidIo;

    //
    // Test for the gAmiHidServiceProtocolGuid
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidServiceProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get Ami HidIo binding protocol,
    // If the HidIo already produce all Hid Services, return EFI_ALREADY_STARTED.
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidIoProtocolGuid,
                    (VOID **)&HidIo,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (!EFI_ERROR (Status)){
        gBS->CloseProtocol (
             Controller,
             &gAmiHidIoProtocolGuid,
             This->DriverBindingHandle,
             Controller
             );
        if (HidIo->HidIoStop == TRUE) return EFI_UNSUPPORTED;
    }

    return Status;
}

/**
    Install the AMI_HID_DEVICE_PROTOCOL to Controller handle, and create the child controller
    handle to binding hid device driver.

    @param[in] ImageHandle          The firmware allocated handle for the EFI image.
    @param[in] ControllerHandle     The handle of the controller to start. This handle
                                    must support a protocol interface that supplies
                                    an I/O abstraction to the driver.
    @param[in] AmiHidService
    @param[in] HidDevType           Indicitate HID device type.
    @param[in] ReportId             The report id of this Hid device.

    @retval EFI_SUCCESS             Success to install AMI_HID_DEVICE_PROTOCOL.
    @retval EFI_OUT_OF_RESOURCES    The request could not be completed due to a lack of resources.
    @retval Others                  Fail to install AMI_HID_DEVICE_PROTOCOL.

**/
EFI_STATUS
InstallHidDevice (
    IN       EFI_HANDLE                ImageHandle,
    IN       EFI_HANDLE                ControllerHandle,
    IN       AMI_HID_SERVICE_BINDING   *AmiHidService,
    IN       HID_DEV_TYPE_ENUM         HidDevType,
    IN       UINT8                     ReportId
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;
    EFI_DEVICE_PATH_PROTOCOL  *ParentDp;
    EFI_DEVICE_PATH_PROTOCOL  *AcpiHidDpNode = NULL;
    UINT32                    HidVidDid;

    HidVidDid = ((AmiHidService->HidIo->VendorId << 16) | AmiHidService->HidIo->DeviceId);
    AmiHidService->HidDeviceCount++;
    if (AmiHidService->HidDeviceCount == MAX_HID_DEVICE_IN_BINDING) {
        DEBUG ((DEBUG_INFO, "HID Device Binding Overflow\n"));
        return EFI_OUT_OF_RESOURCES;
    }

    Status = gBS->OpenProtocol (
            ControllerHandle,
            &gEfiDevicePathProtocolGuid,
            (VOID**) &ParentDp,
            ImageHandle,
            ControllerHandle,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );
    if (EFI_ERROR (Status)) {
        return EFI_UNSUPPORTED;
    }
    AcpiHidDpNode = CreateDeviceNode (
            ACPI_DEVICE_PATH,
            ACPI_DP,
            sizeof (ACPI_HID_DEVICE_PATH)
            );
    if (AcpiHidDpNode == NULL) {
        return EFI_UNSUPPORTED;
    }

    ((ACPI_HID_DEVICE_PATH*)AcpiHidDpNode)->HID = HidVidDid;
    ((ACPI_HID_DEVICE_PATH*)AcpiHidDpNode)->UID = ReportId;

    HidDevice = AllocateZeroPool (sizeof (AMI_HID_DEVICE_PROTOCOL));
    if (HidDevice == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    HidDevice->AmiHidService = AmiHidService;
    HidDevice->HidDevType    = HidDevType;
    HidDevice->ReportId      = ReportId;

    HidDevice->HidDp         = AppendDevicePathNode (ParentDp, AcpiHidDpNode);

    Status = gBS->InstallMultipleProtocolInterfaces (
                        &HidDevice->Handle,
                        &gAmiHidDeviceProtocolGuid,
                        HidDevice,
                        &gEfiDevicePathProtocolGuid,
                        HidDevice->HidDp,
                        NULL
                        );
    if (EFI_ERROR (Status)) {
        FreePool (HidDevice);
        HidDevice = NULL;
        return Status;
    }

    Status = gBS->OpenProtocol (
                  ControllerHandle,
                  &gAmiHidIoProtocolGuid,
                  (VOID **) &(AmiHidService->HidIo),
                  ImageHandle,
                  HidDevice->Handle,
                  EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER
                  );

    if (EFI_ERROR (Status)) {
        gBS->UninstallMultipleProtocolInterfaces (
                HidDevice->Handle,
                &gAmiHidDeviceProtocolGuid,
                HidDevice,
                &gEfiDevicePathProtocolGuid,
                HidDevice->HidDp,
                NULL
                );
        if (HidDevice->HidDp != NULL) {
            FreePool (HidDevice->HidDp);
            HidDevice->HidDp = NULL;
        }

        FreePool (HidDevice);
        HidDevice = NULL;
        return Status;
    }

    gBS->ConnectController(HidDevice->Handle, NULL, NULL, TRUE);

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
AmiHidServiceStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_IO                *HidIo;
    VOID                      *ReportAddr = NULL;
    UINTN                     ReportLen;
    LIST_ENTRY                *Link;
    LIST_ENTRY                *ReportList;
    HID_REPORT                *HidReport = NULL;
    AMI_HID_SERVICE_BINDING   *AmiHidService = NULL;

    //
    // Test for the gAmiHidServiceProtocolGuid
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidServiceProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get Ami HidIo binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidIoProtocolGuid,
                    (VOID **)&HidIo,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = HidIo->GetReportDescriptor(HidIo, &ReportAddr, &ReportLen);
    DEBUG((DEBUG_INFO|DEBUG_ERROR, "\n[AMI HID]GetReportDescriptor (%r)\n", Status));
    if (EFI_ERROR(Status)) {
        goto ERROR;
    }

    AmiHidService = AllocateZeroPool (sizeof (AMI_HID_SERVICE_BINDING));
    if (AmiHidService == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    AmiHidService->HidIo = HidIo;
    Status = AmiHidParseReportDescriptor (
            (UINT8 *)ReportAddr,
            ReportLen,
            &AmiHidService->HidReportList
            );
    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_INFO, "Ami Hid Parser Report Descriptor error\n"));
        goto ERROR;
    }

    HidIo->ReportNumbered[INPUT_REPORT]   = AmiHidService->HidReportList.ReportNumbered[INPUT_REPORT];
    HidIo->ReportNumbered[OUTPUT_REPORT]  = AmiHidService->HidReportList.ReportNumbered[OUTPUT_REPORT];
    HidIo->ReportNumbered[FEATURE_REPORT] = AmiHidService->HidReportList.ReportNumbered[FEATURE_REPORT];

    HidReportListDump (&AmiHidService->HidReportList, INPUT_REPORT);
    HidReportListDump (&AmiHidService->HidReportList, OUTPUT_REPORT);
    HidReportListDump (&AmiHidService->HidReportList, FEATURE_REPORT);

    Status = gBS->InstallMultipleProtocolInterfaces (
                        &Controller,
                        &gAmiHidServiceProtocolGuid,
                        AmiHidService,
                        NULL
                        );

    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    //
    // Identified kind of device and install HidDevice Protocol into corresponding device handle.
    //
    ReportList = &AmiHidService->HidReportList.ReportList[INPUT_REPORT];
    for (Link = GetFirstNode(ReportList); !IsNull(ReportList, Link); Link = GetNextNode (ReportList, Link)) {
        HidReport = HID_REPORT_FROM_LIST_NODE(Link);
        if (HidReport->HidDevType == HID_DEV_TYPE_UNSUPPORTED) {
            continue;
        }

        Status = InstallHidDevice(
                This->DriverBindingHandle,
                Controller,
                AmiHidService,
                HidReport->HidDevType,
                HidReport->ReportId
                );

        DEBUG ((DEBUG_INFO, "InstallHidDevice Status = %r, HidDevType = %a, ReportId = 0x%x\n",
                    Status,
                    HidReport->HidDevType == HID_DEV_TYPE_POINT ? "POINT" :
                    HidReport->HidDevType == HID_DEV_TYPE_MOUSE ? "MOUSE" :
                    HidReport->HidDevType == HID_DEV_TYPE_KEYBOARD ? "KEYBOARD" : "None",
                    HidReport->ReportId
               ));

        if (EFI_ERROR (Status)) {
            continue;
        }
    }

    HidIo->StartRetrieveDeviceRawData(HidIo);

    return Status;

ERROR:
    gBS->CloseProtocol (
            Controller,
            &gAmiHidIoProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    HidReportFreeResource (&AmiHidService->HidReportList);

    if (AmiHidService) {
        FreePool (AmiHidService);
        AmiHidService = NULL;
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
AmiHidServiceStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                Status;
    AMI_HID_IO                *HidIo;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;
    AMI_HID_SERVICE_BINDING   *AmiHidService;
    UINTN                     Index;

    if (NumberOfChildren != 0) {
        // Close children handle
        for (Index = 0; Index < NumberOfChildren; Index++){
            Status = gBS->OpenProtocol (
                    ChildHandleBuffer[Index],
                    &gAmiHidDeviceProtocolGuid,
                    (VOID **) &HidDevice,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_GET_PROTOCOL
                    );

            if (EFI_ERROR (Status)) {
                continue;
            }

            gBS->CloseProtocol (
                         ChildHandleBuffer[Index],
                         &gAmiHidDeviceProtocolGuid,
                         This->DriverBindingHandle,
                         Controller
                         );

            gBS->UninstallMultipleProtocolInterfaces (
                 ChildHandleBuffer[Index],
                 &gAmiHidDeviceProtocolGuid,
                 HidDevice,
                 &gEfiDevicePathProtocolGuid,
                 HidDevice->HidDp,
                 NULL
                 );
            if (HidDevice->HidDp != NULL) {
                FreePool (HidDevice->HidDp);
                HidDevice->HidDp = NULL;
            }
            FreePool(HidDevice);
        }
        return EFI_SUCCESS;
    }

    //
    // Get Ami HidIo binding protocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidIoProtocolGuid,
                  (VOID **) &HidIo,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_GET_PROTOCOL
                  );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    HidIo->StopRetrieveDeviceRawData(HidIo);

    gBS->CloseProtocol (
            Controller,
            &gAmiHidIoProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );
			
    //
    // Get Ami Hidservice protocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidServiceProtocolGuid,
                  (VOID **) &AmiHidService,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_GET_PROTOCOL
                  );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    gBS->UninstallProtocolInterface (
            Controller,
            &gAmiHidServiceProtocolGuid,
            AmiHidService
            );

    HidReportFreeResource (&AmiHidService->HidReportList);

    FreePool(AmiHidService);

    return EFI_SUCCESS;
}


/**
    The user Entry Point for initial AmiHidService module. The user code starts with this function.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeAmiHidService(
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
               &gAmiHidServiceBinding,
               NULL,
               &gAmiHidServiceComponentName,
               &gAmiHidServiceComponentName2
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
