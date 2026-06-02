//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiI2cHid.c
    AMI I2C over HID physical layer.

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
#include <Library/BaseHidParseReportLib.h>
#include <Library/DxeI2cPolicyLib.h>
#include "AmiI2cHid.h"


EFI_STATUS
EFIAPI
I2cHidGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL    *This,
    IN  CHAR8                           *Language,
    OUT CHAR16                          **DriverName
    );

EFI_STATUS
EFIAPI
I2cHidGetControllerName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL    *This,
    IN  EFI_HANDLE                      ControllerHandle,
    IN  EFI_HANDLE                      ChildHandle        OPTIONAL,
    IN  CHAR8                           *Language,
    OUT CHAR16                          **ControllerName
    );

//
// Driver name table
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_UNICODE_STRING_TABLE gI2cHidDriverNameTable[] = {
    { "eng;en", (CHAR16 *) L"HidIo Device driver" },
    { NULL , NULL }
};

//
// EFI Component Name Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME_PROTOCOL  gI2cHidComponentName = {
    (EFI_COMPONENT_NAME_GET_DRIVER_NAME) I2cHidGetDriverName,
    (EFI_COMPONENT_NAME_GET_CONTROLLER_NAME) I2cHidGetControllerName,
    "eng"
};

//
// EFI Component Name 2 Protocol
//
GLOBAL_REMOVE_IF_UNREFERENCED EFI_COMPONENT_NAME2_PROTOCOL gI2cHidComponentName2 = {
    I2cHidGetDriverName,
    I2cHidGetControllerName,
    "en"
};

/**
    Register a handler function to be called when a given report id
    is retrieve.

    @param[in]   This           Ami Hid Io
    @param[in]   ReportId       Hid report id.
    @param[in]   Context        A pointer to points hid device instance
    @param[in]   Handler        Callback function to process data.

    @retval EFI_STATUS            The callback function register success.
    @retval EFI_OUT_OF_RESOURCES  The request could not be completed due to
                                  a lack of resources.
    @retval EFI_INVALID_PARAMETER The callback function has been registered.

**/
EFI_STATUS
EFIAPI
I2cHidRegisterCallBack (
    IN   AMI_HID_IO                   *This,
    IN   UINT8                        ReportId,
    IN   VOID                         *Context,
    IN   HID_HANDLER_DATA_FUCNTION    Handler
    )
{
    HID_HANDLER_NOTIFY          *NewNotify = NULL;
    HID_HANDLER_NOTIFY          *CurNotify = NULL;
    HID_HANDLER_NOTIFY_ENUM     *HidHandlerNotifyEnum;
    LIST_ENTRY                  *Link = NULL;
    LIST_ENTRY                  *NotifyList = NULL;

    if (Context == NULL || Handler == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    HidHandlerNotifyEnum = &This->HidHandlerNotifyEnum;
    NotifyList = &This->HidHandlerNotifyEnum.NotifyList;
    for (Link = GetFirstNode(NotifyList); !IsNull(NotifyList, Link); Link = GetNextNode(NotifyList, Link)) {
        CurNotify = HID_HANDLER_NOTIFY_FROM_NOTIFY_ENTRY (Link);
        if (CurNotify->ReportId == ReportId) {
            if (CurNotify->HandleFunction == Handler) {
                return EFI_INVALID_PARAMETER;
            }
        }
    }

    NewNotify = AllocateZeroPool (sizeof(HID_HANDLER_NOTIFY));
    if (NewNotify == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    NewNotify->Signature      = AMI_HID_IO_HANDLER_NOTIFY_SIGNATURE;
    NewNotify->ReportId       = ReportId;
    NewNotify->Context        = Context;
    NewNotify->HandleFunction = Handler;
    HidHandlerNotifyEnum->DispatchNotify[ReportId] = NewNotify;

    InsertTailList(&HidHandlerNotifyEnum->NotifyList, &NewNotify->NotifyEntry);

    return EFI_SUCCESS;
}

/**
    UnRegister a handler function to be called when a given report id
    is retrieve.

    @param[in]   This           Ami Hid Io
    @param[in]   ReportId       Hid report id.

    @retval EFI_STATUS          The callback function unregister success.
    @retval EFI_NOT_FOUND       The callback function can not found.

**/
EFI_STATUS
EFIAPI
I2cHidUnRegisterCallBack (
    IN   AMI_HID_IO                   *This,
    IN   UINT8                        ReportId
    )
{
    HID_HANDLER_NOTIFY_ENUM     *HidHandlerNotifyEnum;
    HID_HANDLER_NOTIFY          *Notify;

    HidHandlerNotifyEnum = &This->HidHandlerNotifyEnum;
    Notify = HidHandlerNotifyEnum->DispatchNotify[ReportId];

    if (Notify == NULL) {
        return EFI_NOT_FOUND;
    }

    RemoveEntryList (&Notify->NotifyEntry);
    FreePool (Notify);

    return EFI_SUCCESS;
}


/**

    Get report descriptor

    @param[in]   This                 Ami Hid Io
    @param[in, out] ReportDescriptor  Point to the ReportDescriptor start address.
    @param[out] ReportLength          The length of Report descriptor

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.


**/
EFI_STATUS
EFIAPI
I2cGetReportDescriptor (
    IN       AMI_HID_IO    *This,
    IN OUT   VOID          **ReportDescriptor,
    OUT      UINTN         *ReportLength
    )
{
    EFI_STATUS      Status;
    VOID            *ReportDescBuffer;
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);

    ReportDescBuffer = AllocateZeroPool (I2cHidIo->HidDescriptor.ReportDescLength);
    if (ReportDescBuffer == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    I2cHidIo->ReportDescriptor = ReportDescBuffer;
    Status = GetReportDescriptor(I2cHidIo);

    if (EFI_ERROR(Status)){
        FreePool(ReportDescBuffer);
        I2cHidIo->ReportDescriptor = NULL;
        return Status;
    }
    *ReportDescriptor = I2cHidIo->ReportDescriptor;
    *ReportLength     = I2cHidIo->HidDescriptor.ReportDescLength;
    return EFI_SUCCESS;
}

/**

    Hook point during Hid device driver start binding.

    @param[in]     This           AMI_HID_IO pointer
    @param[in]     HidDevType     Hid device type

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cConfigureDevice (
    IN       AMI_HID_IO    *This,
    IN       UINT64        HidDevType
    )
{
    EFI_STATUS      Status;

    switch (HidDevType) {
        case HID_DEV_TYPE_KEYBOARD:
            Status = I2cConfigureKeyboardDevice(This);
            break;

        case HID_DEV_TYPE_MOUSE:
            Status = I2cConfigureSimplePointerDevice(This);
            break;

        case HID_DEV_TYPE_POINT:
            Status = I2cConfigureAbsDevice(This);
            break;

        default:
            Status = EFI_SUCCESS;
            break;
    }

    return Status;
}

/**

    Hook point during Hid device driver stop binding.

    @param[in]     This           AMI_HID_IO pointer
    @param[in]     HidDevType     Hid device type

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cShutDownDevice (
    IN       AMI_HID_IO    *This,
    IN       UINT64        HidDevType
    )
{
    EFI_STATUS      Status;

    switch (HidDevType) {
        case HID_DEV_TYPE_KEYBOARD:
            Status = I2cShutdownKeyboardDevice(This);
            break;

        case HID_DEV_TYPE_MOUSE:
            Status = I2cShutdownSimplePointerDevice(This);
            break;

        case HID_DEV_TYPE_POINT:
            Status = I2cShutdownAbsDevice(This);
            break;

        default:
            Status = EFI_SUCCESS;
            break;
    }

    return Status;
}

/**

    HID get report request transfer

    @param[in]     This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in]     RptType        The type of report to retrieve.
    @param[in]     RptId          The identifier of the report to retrieve.
    @param[out]    OutData        A pointer to the report descriptor buffer to set.
    @param[in]     DataLen        The size, in bytes, of Report.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidGetReportRequest (
    IN    AMI_HID_IO            *This,
    IN    HID_REPORT_REQUEST    RptType,
    IN    UINT8                 RptId,
    OUT   UINT8                 *OutData,
    IN    UINT16                DataLen
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    UINT8           HidReportCmd = 0;

    switch (RptType) {
        case HID_INPUT_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_INPUT_CMD;
            break;

        case HID_OUTPUT_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_OUTPUT_CMD;
            break;

        case HID_FEATURE_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_FEATURE_CMD;
            break;
    }

    return I2cGetReportRequest(
            I2cHidIo,
            HidReportCmd,
            RptId,
            OutData,
            DataLen
            );
}

/**

    HID set report request transfer

    @param[in]    This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in]    RptType        The type of report to retrieve.
    @param[in]    RptId          The identifier of the report to retrieve.
    @param[in]    InData         A pointer to the report descriptor buffer to set.
    @param[in]    DataLen        The size, in bytes, of Report.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidSetReportRequest (
    IN    AMI_HID_IO            *This,
    IN    HID_REPORT_REQUEST    RptType,
    IN    UINT8                 RptId,
    IN    UINT8                 *InData,
    IN    UINT16                DataLen
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    UINT8           HidReportCmd = 0;

    switch (RptType) {
        case HID_INPUT_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_INPUT_CMD;
            break;

        case HID_OUTPUT_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_OUTPUT_CMD;
            break;

        case HID_FEATURE_REPORT_REQUEST:
            HidReportCmd = HID_REPORT_TYPE_FEATURE_CMD;
            break;
    }

    return I2cSetReportRequest(
            I2cHidIo,
            HidReportCmd,
            RptId,
            InData,
            DataLen
            );
}

/**

    HID get idle time request transfer

    @param[in]     This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in]     ReportId       The identifier of the report to retrieve.
    @param[in, out] IdleTime      A pointer to the idle rate retrieved from the specified USB target

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidGetIdleRequest (
    IN       AMI_HID_IO        *This,
    IN       UINT8             ReportId,
    IN  OUT  UINT16            *IdleTime
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    return I2cGetIdleRequest (
            I2cHidIo,
            ReportId,
            IdleTime
            );
}

/**

    Set HID device to idle state.

    @param[in]     This            A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in]     ReportId        The identifier of the report to retrieve.
    @param[in]     Duration        The idle rate to set for the specified USB target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidSetIdleRequest (
    IN    AMI_HID_IO        *This,
    IN    UINT8             ReportId,
    IN    UINT16            Duration
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    return I2cSetIdleRequest (
            I2cHidIo,
            ReportId,
            Duration
            );
}

/**

    HID get protocol request transfer

    @param[in]  This               A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in]  Protocol           A pointer to the protocol for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidGetProtocolRequest (
    IN      AMI_HID_IO        *This,
    OUT     UINT16            *Protocol
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    return I2cGetProtocolRequest (
            I2cHidIo,
            Protocol
            );
}

/**

   HID set protocol request transfer

    @param[in]   This       A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[out]  Protocol   The protocol value to set for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidSetProtocolRequest (
    IN      AMI_HID_IO        *This,
    OUT     UINT16            Protocol
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    return I2cSetProtocolRequest (
            I2cHidIo,
            Protocol
            );
}

/**

    HID read the raw data from device.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cHidRetrievalInputReport (
    IN      AMI_HID_IO        *This,
    IN      UINT8             *Buffer,
    IN      UINTN             Size
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    return I2cReadDeviceData (
            I2cHidIo->I2cIo,
            Buffer,
            Size
            );
}

/**

    HID write the raw data to device.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.
    @retval  EFI_INVALID_PARAMETER The buffer size over than hid descriptor max output length.

**/
EFI_STATUS
EFIAPI
I2cHidSendingOutputReport (
    IN      AMI_HID_IO        *This,
    IN      UINT8             *Buffer,
    IN      UINTN             Size
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    EFI_STATUS      Status;
    UINT8           *Cmd = NULL;
    UINT32          CmdOffset;
    UINTN           CmdLen;

    //
    // Report format
    // 00 ~ 01 - OutputRegister.
    // 02 ~ 03 - MaxOutputLength.
    // 04 ~ N  - Data of buffer.
    //
    if (Size > (I2cHidIo->HidDescriptor.MaxOutputLength - sizeof (UINT16))) {
        return EFI_INVALID_PARAMETER;
    }

    CmdLen = sizeof (I2cHidIo->HidDescriptor.OutputRegister) +
        I2cHidIo->HidDescriptor.MaxOutputLength;

    Cmd = AllocateZeroPool (CmdLen);
    if (Cmd == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    CmdOffset = 0;
    *(UINT16*) (Cmd + CmdOffset) = I2cHidIo->HidDescriptor.OutputRegister;
    CmdOffset += sizeof (I2cHidIo->HidDescriptor.OutputRegister);

    *(UINT16*) (Cmd + CmdOffset) = I2cHidIo->HidDescriptor.MaxOutputLength;
    CmdOffset += sizeof (I2cHidIo->HidDescriptor.MaxOutputLength);

    CopyMem (Cmd + CmdOffset, Buffer, Size);

    Status = I2cWriteDeviceData (
            I2cHidIo->I2cIo,
            Cmd,
            CmdLen
            );

    FreePool (Cmd);
    Cmd = NULL;

    return Status;
}


/**

    Start reterieve the HID device raw data.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.

**/
EFI_STATUS
EFIAPI
I2cHidStartRetrieveDeviceRawData (
    IN      AMI_HID_IO        *This
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    gBS->SetTimer (I2cHidIo->TimerEvent, TimerPeriodic, DELAY_10MS);
    return EFI_SUCCESS;
}

/**

    Stop reterieve the HID device raw data.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.

**/
EFI_STATUS
EFIAPI
I2cHidStopRetrieveDeviceRawData (
    IN      AMI_HID_IO        *This
    )
{
    AMI_I2C_HID_IO  *I2cHidIo = I2C_HID_DEV_FROM_THIS(This, HidIo);
    gBS->SetTimer (I2cHidIo->TimerEvent, TimerCancel, 0);
    return EFI_SUCCESS;
}


/**

    Retrieves a Unicode string that is the user readable name of the driver.

    This function retrieves the user readable name of a driver in the form of a
    Unicode string. If the driver specified by This has a user readable name in
    the language specified by Language, then a pointer to the driver name is
    returned in DriverName, and EFI_SUCCESS is returned. If the driver specified
    by This does not support the language specified by Language,
    then EFI_UNSUPPORTED is returned.

    @param[in]  This              A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.

    @param[in]  Language          A pointer to a Null-terminated ASCII string
                                  array indicating the language. This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified
                                  in RFC 4646 or ISO 639-2 language code format.

    @param[out]  DriverName       A pointer to the Unicode string to return.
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
I2cHidGetDriverName (
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                        *Language,
    OUT CHAR16                       **DriverName
    )
{
    return LookupUnicodeString2 (
            Language,
            This->SupportedLanguages,
            gI2cHidDriverNameTable,
            DriverName,
            (BOOLEAN)(This != &gI2cHidComponentName2)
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

    @param[in]  This              A pointer to the EFI_COMPONENT_NAME2_PROTOCOL or
                                  EFI_COMPONENT_NAME_PROTOCOL instance.

    @param[in]  ControllerHandle  The handle of a controller that the driver
                                  specified by This is managing.  This handle
                                  specifies the controller whose name is to be
                                  returned.

    @param[in]  ChildHandle       The handle of the child controller to retrieve
                                  the name of.  This is an optional parameter that
                                  may be NULL.  It will be NULL for device
                                  drivers.  It will also be NULL for a bus drivers
                                  that wish to retrieve the name of the bus
                                  controller.  It will not be NULL for a bus
                                  driver that wishes to retrieve the name of a
                                  child controller.

    @param[in]  Language          A pointer to a Null-terminated ASCII string
                                  array indicating the language.  This is the
                                  language of the driver name that the caller is
                                  requesting, and it must match one of the
                                  languages specified in SupportedLanguages. The
                                  number of languages supported by a driver is up
                                  to the driver writer. Language is specified in
                                  RFC 4646 or ISO 639-2 language code format.

    @param[out]  ControllerName   A pointer to the Unicode string to return.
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

**/
EFI_STATUS
EFIAPI
I2cHidGetControllerName (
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
    @param[in]  Controller           The handle of the controller to test. This handle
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
I2cHidSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS          Status;
    EFI_I2C_IO_PROTOCOL *I2cIo;

    //
    // Test for the gEfiI2cBusConfigurationManagementProtocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidIoProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Get I2cIo protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiI2cIoProtocolGuid,
                    (VOID **)&I2cIo,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    gBS->CloseProtocol (
             Controller,
             &gEfiI2cIoProtocolGuid,
             This->DriverBindingHandle,
             Controller
             );

    return Status;
}

/**
    A timer event to polling the device for get data to processed.

    @param  Event        Event to be signaled when there's input from device.
    @param  Context      Points to AMI_I2C_HID_IO instance.

    @retval NONE

**/
VOID
EFIAPI
I2cHidGetDataCallback (
    IN EFI_EVENT   Event,
    IN VOID        *Context
    )
{
    AMI_I2C_HID_IO          *I2cHidIo = (AMI_I2C_HID_IO*)Context;
    AMI_HID_IO              *AmiHidIo = &I2cHidIo->HidIo;
    UINT8                   *ReadData = I2cHidIo->I2cReadData;
    UINT8                   *DevRawData;
    UINT8                   ReportId;
    I2C_DEVICE_CONTEXT      *I2cDeviceContext;
    EFI_I2C_DEVICE          *I2cDev;
    AMI_I2C_DEVICE          *AmiI2cDev;
    EFI_STATUS              Status;
    UINT16                  ReportLen = 0;
    HID_HANDLER_NOTIFY      *CurrentNotify = NULL;

    I2cDeviceContext = I2C_DEVICE_CONTEXT_FROM_PROTOCOL (I2cHidIo->I2cIo);
    I2cDev           = (EFI_I2C_DEVICE*)I2cDeviceContext->I2cDevice;
    AmiI2cDev        = AMI_I2C_DEV_FROM_THIS(I2cDev, I2cDevice);

    if (AmiI2cDev->GetI2cInterruptStatus == NULL) {
        return;
    }

    //
    // Check interrupt status.
    //
    if (AmiI2cDev->GetI2cInterruptStatus(I2cDev) == FALSE) {
        return;
    }

    //
    // Flush the read data avoid any remaining junk
    //
    SetMem (ReadData, I2cHidIo->HidDescriptor.MaxInputLength, 0);
    Status = I2cReadDeviceData(
                 I2cHidIo->I2cIo,
                 ReadData,
                 I2cHidIo->HidDescriptor.MaxInputLength
                 );
    if (EFI_ERROR (Status)) {
        return;
    }

    if (AmiHidIo->ReportNumbered[INPUT_REPORT] == TRUE) {
        ReportLen  = ((HID_MULTI_REPORT *) ReadData)->Len;
        ReportId   = ((HID_MULTI_REPORT *) ReadData)->Id;
        DevRawData = ((HID_MULTI_REPORT *) ReadData)->Raw;
    } else {
        ReportLen  = ((HID_SINGLE_REPORT *) ReadData)->Len;
        ReportId   = 0;
        DevRawData = ((HID_SINGLE_REPORT *) ReadData)->Raw;
    }

    if (ReportLen == 0) {
        return;
    }

    CurrentNotify = I2cHidIo->HidIo.HidHandlerNotifyEnum.DispatchNotify[ReportId];
    if (CurrentNotify && CurrentNotify->HandleFunction) {
        CurrentNotify->HandleFunction(CurrentNotify->Context, DevRawData);
    }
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
    @param[in]  Controller           The handle of the controller to start. This handle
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
I2cHidStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                  Status;
    EFI_I2C_IO_PROTOCOL         *I2cIo;
    AMI_I2C_HID_IO              *I2cHidIo = NULL;
    I2C_DEVICE_CONTEXT          *I2cDeviceContext;
    EFI_I2C_DEVICE              *EfiI2cDevice;
    AMI_I2C_DEVICE              *AmiI2cDev;
    UINTN                       Index;
    UINT8                       *Data8;
    UINT16                      HidAddress;
    UINT16                      Sentinel;
    I2C_HID_DESCRIPTOR          I2cHidDesc;


    //
    // Test for the AmiHidIoProtocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidIoProtocolGuid,
                  NULL,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                  );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    //
    // Open I2cIo protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiI2cIoProtocolGuid,
                    (VOID **)&I2cIo,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = I2cGetHidDescriptor(I2cIo, (VOID*)&I2cHidDesc);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO | DEBUG_ERROR, "[I2C HID] Get HID Descriptor Status = %r\n",Status));
        goto ERROR;
    }

    //
    // Create the HidIo.
    //
    I2cHidIo = AllocateZeroPool (sizeof (AMI_I2C_HID_IO));
    if (I2cHidIo == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    I2cHidIo->Signature                     = I2C_HID_DEV_SIGNATURE;
    I2cHidIo->I2cIo                         = I2cIo;

    I2cHidIo->HidIo.Signature               = AMI_HID_IO_SIGNATURE;
    I2cHidIo->HidIo.InterfaceType           = HIDIO_I2C_INTERFACE;
    I2cHidIo->HidIo.VendorId                = I2cHidDesc.VendorId;
    I2cHidIo->HidIo.DeviceId                = I2cHidDesc.ProductId;
    I2cHidIo->HidIo.GetReportDescriptor     = I2cGetReportDescriptor;
    I2cHidIo->HidIo.ConfigureDevice         = I2cConfigureDevice;
    I2cHidIo->HidIo.ShutdownDevice          = I2cShutDownDevice;
    I2cHidIo->HidIo.RegisterHidIoCallback   = I2cHidRegisterCallBack;
    I2cHidIo->HidIo.UnRegisterHidIoCallback = I2cHidUnRegisterCallBack;
    CopyMem (&I2cHidIo->HidDescriptor, &I2cHidDesc, sizeof(I2C_HID_DESCRIPTOR));
    InitializeListHead (&I2cHidIo->HidIo.HidHandlerNotifyEnum.NotifyList);

    I2cHidIo->HidIo.GetReportRequest           = I2cHidGetReportRequest;
    I2cHidIo->HidIo.SetReportRequest           = I2cHidSetReportRequest;
    I2cHidIo->HidIo.GetIdleRequest             = I2cHidGetIdleRequest;
    I2cHidIo->HidIo.SetIdleRequest             = I2cHidSetIdleRequest;
    I2cHidIo->HidIo.GetProtocolRequest         = I2cHidGetProtocolRequest;
    I2cHidIo->HidIo.SetProtocolRequest         = I2cHidSetProtocolRequest;
    I2cHidIo->HidIo.SendingOutputReport        = I2cHidSendingOutputReport;
    I2cHidIo->HidIo.RetrievalInputReport       = I2cHidRetrievalInputReport;
    I2cHidIo->HidIo.StartRetrieveDeviceRawData = I2cHidStartRetrieveDeviceRawData;
    I2cHidIo->HidIo.StopRetrieveDeviceRawData  = I2cHidStopRetrieveDeviceRawData;

    I2cDeviceContext = I2C_DEVICE_CONTEXT_FROM_PROTOCOL (I2cIo);
    EfiI2cDevice     = (EFI_I2C_DEVICE*)I2cDeviceContext->I2cDevice;
    AmiI2cDev        = AMI_I2C_DEV_FROM_THIS(EfiI2cDevice, I2cDevice);
    HidAddress       = AmiI2cDev->HidAddress;

    DEBUG((DEBUG_INFO,"[I2C HID] Hid Address:%x \n",HidAddress));
    DEBUG((DEBUG_INFO,"=============== [I2C HID] HID Descriptor ==========\n"));
    Data8 = (UINT8*)&I2cHidIo->HidDescriptor;

    for (Index = 0;Index < I2C_HID_DESCROPTOR_LENGTH ; Index++) {
        DEBUG((DEBUG_INFO,"%02X ",Data8[Index]));
    }
    DEBUG((DEBUG_INFO,"\n=================  END     ===================\n"));

    //
    // Allocae the I2cReadData resource for polling request.
    //
    I2cHidIo->I2cReadData = AllocateZeroPool(I2cHidIo->HidDescriptor.MaxInputLength);
    if (I2cHidIo->I2cReadData == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    //set power, set reset start
    Status = I2cSetPowerRequest (I2cHidIo, HID_POWER_ON);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[I2C HID] Set Power %r\n",Status));
        goto ERROR;
    }

    Status = I2cSetResetRequest (I2cHidIo);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[I2C HID] Set Reset %r\n",Status));
        goto ERROR;
    }

    Status = I2cReadDeviceData(
            I2cIo,
            (UINT8 *)&Sentinel,
            sizeof (Sentinel)
            );
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "[I2C HID] Read sentinel %r\n",Status));
        goto ERROR;
    }

    Status = gBS->CreateEvent (
            EVT_TIMER | EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            I2cHidGetDataCallback,
            I2cHidIo,
            &I2cHidIo->TimerEvent
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    //
    // Install the HidIo Protocol onto Controler Handle
    //
    Status = gBS->InstallMultipleProtocolInterfaces (
                  &Controller,
                  &gAmiHidIoProtocolGuid,
                  &I2cHidIo->HidIo,
                  NULL
                  );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    return Status;

ERROR:

    gBS->CloseProtocol (
            Controller,
            &gEfiI2cIoProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    if (I2cHidIo) {

        if (I2cHidIo->I2cReadData) {
            FreePool(I2cHidIo->I2cReadData);
            I2cHidIo->I2cReadData = NULL;
        }

        if (I2cHidIo->TimerEvent) {
            gBS->CloseEvent (I2cHidIo->TimerEvent);
        }

        FreePool (I2cHidIo);
        I2cHidIo = NULL;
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
    @param[in]  Controller        A handle to the device being stopped. The handle must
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
I2cHidStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS              Status;
    LIST_ENTRY              *Link = NULL;
    LIST_ENTRY              *NotifyList = NULL;
    HID_HANDLER_NOTIFY      *CurNotify = NULL;
    AMI_HID_IO              *AmiHidIo;
    AMI_I2C_HID_IO          *I2cHidIo;
    //
    // Get Ami HidIo binding protocol
    //
    Status = gBS->OpenProtocol (
                  Controller,
                  &gAmiHidIoProtocolGuid,
                  (VOID **) &AmiHidIo,
                  This->DriverBindingHandle,
                  Controller,
                  EFI_OPEN_PROTOCOL_GET_PROTOCOL
                  );

    if (EFI_ERROR (Status)) {
        return EFI_DEVICE_ERROR;
    }

    I2cHidIo = I2C_HID_DEV_FROM_THIS(AmiHidIo, HidIo);

    NotifyList = &AmiHidIo->HidHandlerNotifyEnum.NotifyList;
    while (!IsListEmpty(NotifyList)) {
        Link = GetFirstNode(NotifyList);
        CurNotify = HID_HANDLER_NOTIFY_FROM_NOTIFY_ENTRY (Link);
        RemoveEntryList(&CurNotify->NotifyEntry);
        FreePool(CurNotify);
        CurNotify = NULL;
    }

    gBS->CloseProtocol (
            Controller,
            &gEfiI2cIoProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    gBS->UninstallProtocolInterface (
             Controller,
             &gAmiHidIoProtocolGuid,
             AmiHidIo
             );

    if (I2cHidIo) {
        I2cHidIo->HidIo.HidIoStop = TRUE;

        if (I2cHidIo->ReportDescriptor) {
            FreePool(I2cHidIo->ReportDescriptor);
            I2cHidIo->ReportDescriptor = NULL;
        }

        if (I2cHidIo->I2cReadData) {
            FreePool (I2cHidIo->I2cReadData);
            I2cHidIo->I2cReadData = NULL;
        }

        if (I2cHidIo->TimerEvent) {
            gBS->CloseEvent(I2cHidIo->TimerEvent);
        }
    }

    if (I2cHidIo) {
        FreePool(I2cHidIo);
        I2cHidIo = NULL;
    }

    return Status;
}

EFI_DRIVER_BINDING_PROTOCOL gI2cHidBinding = {
    I2cHidSupported,
    I2cHidStart,
    I2cHidStop,
    0x10,
    NULL,
    NULL
};


/**
    The user Entry Point for initial I2cHid module. The user code starts with this function.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeI2cHid (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS                          Status;
    AMI_I2C_DEVICE_POLICY_PROTOCOL      *I2cDevicePolicy = NULL;
    EFI_I2C_DEVICE                      *EfiI2cDevice    = NULL;
    AMI_I2C_DEVICE                      *AmiI2cDev       = NULL;

    Status = gBS->LocateProtocol(&gAmiI2cDevicePolicyProtocolGuid, NULL, (VOID **)&I2cDevicePolicy);
    ASSERT_EFI_ERROR (Status);

    if (I2cDevicePolicy!=NULL) {
        if (FeaturePcdGet (AmiPcdI2cDev1Support)){
            Status = I2cDevicePolicy->AddI2cDevice(
                    I2cDevicePolicy,
                    &gAmiI2cDev1Guid,
                    PcdGet32(AmiPcdI2cDev1ControllerIndex),
                    PcdGet32(AmiPcdI2cDev1BusConfiguration),
                    PcdGet32(AmiPcdI2cDev1SlaveAddress),
                    PcdGet16(AmiPcdI2cDev1HidAddress),
                    GetI2cIntrruptStatus,
                    I2cDeviceReset
                    );
            ASSERT_EFI_ERROR (Status);

            //Reset I2c Device.
            Status = I2cDevicePolicy->GetI2cDevice (
                    I2cDevicePolicy,
                    &gAmiI2cDev1Guid,
                    &EfiI2cDevice
                    );
            if (!EFI_ERROR (Status)) {
                AmiI2cDev = AMI_I2C_DEV_FROM_THIS(EfiI2cDevice, I2cDevice);
                AmiI2cDev->I2cDeviceReset(EfiI2cDevice);
            }
        }
        if (FeaturePcdGet (AmiPcdI2cDev2Support)){
            Status = I2cDevicePolicy->AddI2cDevice(
                    I2cDevicePolicy,
                    &gAmiI2cDev2Guid,
                    PcdGet32(AmiPcdI2cDev2ControllerIndex),
                    PcdGet32(AmiPcdI2cDev2BusConfiguration),
                    PcdGet32(AmiPcdI2cDev2SlaveAddress),
                    PcdGet16(AmiPcdI2cDev2HidAddress),
                    GetI2cIntrruptStatus,
                    I2cDeviceReset
                    );
            ASSERT_EFI_ERROR (Status);

            //Reset I2c Device.
            Status = I2cDevicePolicy->GetI2cDevice (
                    I2cDevicePolicy,
                    &gAmiI2cDev2Guid,
                    &EfiI2cDevice
                    );
            if (!EFI_ERROR (Status)) {
                AmiI2cDev = AMI_I2C_DEV_FROM_THIS(EfiI2cDevice, I2cDevice);
                AmiI2cDev->I2cDeviceReset(EfiI2cDevice);
            }
        }
        if (FeaturePcdGet (AmiPcdI2cDev3Support)){
            Status = I2cDevicePolicy->AddI2cDevice(
                    I2cDevicePolicy,
                    &gAmiI2cDev3Guid,
                    PcdGet32(AmiPcdI2cDev3ControllerIndex),
                    PcdGet32(AmiPcdI2cDev3BusConfiguration),
                    PcdGet32(AmiPcdI2cDev3SlaveAddress),
                    PcdGet16(AmiPcdI2cDev3HidAddress),
                    GetI2cIntrruptStatus,
                    I2cDeviceReset
                    );
            ASSERT_EFI_ERROR (Status);

            //Reset I2c Device.
            Status = I2cDevicePolicy->GetI2cDevice (
                    I2cDevicePolicy,
                    &gAmiI2cDev3Guid,
                    &EfiI2cDevice
                    );
            if (!EFI_ERROR (Status)) {
                AmiI2cDev = AMI_I2C_DEV_FROM_THIS(EfiI2cDevice, I2cDevice);
                AmiI2cDev->I2cDeviceReset(EfiI2cDevice);
            }
        }
    }

    //
    // Install driver model protocol(s).
    //
    Status = EfiLibInstallDriverBindingComponentName2 (
             ImageHandle,
             SystemTable,
             &gI2cHidBinding,
             NULL,
             &gI2cHidComponentName,
             &gI2cHidComponentName2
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
