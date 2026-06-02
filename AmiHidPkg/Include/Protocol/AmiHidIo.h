//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiHidIo.h


**/

#ifndef __AMI_HID_IO_H__
#define __AMI_HID_IO_H__

#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/SimplePointer.h>
#include <Protocol/AbsolutePointer.h>
#include <Library/BaseHidParseReportLib.h>

//
// HidIo Interface define.
//
#define    HIDIO_I2C_INTERFACE      0x01
#define    HIDIO_USB_INTERFACE      0x02
#define    HIDIO_BT_INTERFACE       0x03

typedef enum {
    HID_INPUT_REPORT_REQUEST,
    HID_OUTPUT_REPORT_REQUEST,
    HID_FEATURE_REPORT_REQUEST,
} HID_REPORT_REQUEST;

typedef struct _AMI_HID_IO AMI_HID_IO;


/**
    Get report descriptor

    @param[in]   This                  Ami Hid Io
    @param[in, out] ReportDescriptor   Point to the ReportDescriptor start address.
    @param[out] ReportLength           The length of Report descriptor

    @retval EFI_SUCCESS
    @retval EFI_UNSUPPORTED

**/
typedef
EFI_STATUS
(EFIAPI *GET_REPORT_DESCRIPTOR) (
    IN       AMI_HID_IO                      *This,
    IN OUT   VOID                            **ReportDescriptor,
    OUT      UINTN                           *ReportLength
    );


/**

    Hook point during Hid device driver start binding.

    @param     This           AMI_HID_IO pointer
    @param     HidDevType     Hid device type

    @retval    EFI_SUCCESS    Hook configure success.

**/
typedef
EFI_STATUS
(EFIAPI *HID_CONFIGURE_DEVICE) (
    IN       AMI_HID_IO    *This,
    IN       UINT64        HidDevType
    );

/**

    Hook point during Hid device driver stop binding.

    @param     This           AMI_HID_IO pointer
    @param     HidDevType     Hid device type

    @retval    EFI_SUCCESS    Hook configure success.

**/
typedef
EFI_STATUS
(EFIAPI *HID_SHUTDOWN_DEVICE) (
    IN       AMI_HID_IO    *This,
    IN       UINT64        HidDevType
    );

/**

    HID get report request transfer

    @param     This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param     RptType        The type of report to retrieve.
    @param     RptId          The identifier of the report to retrieve.
    @param     OutData        A pointer to the report descriptor buffer to set.
    @param     DataLen        The size, in bytes, of Report.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_GET_REPORT_REQUEST) (
    IN    AMI_HID_IO            *This,
    IN    HID_REPORT_REQUEST    RptType,
    IN    UINT8                 RptId,
    OUT   UINT8                 *OutData,
    IN    UINT16                DataLen
    );

/**

    HID set report request transfer

    @param     This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param     RptType        The type of report to retrieve.
    @param     RptId          The identifier of the report to retrieve.
    @param     InData         A pointer to the report descriptor buffer to set.
    @param     DataLen        The size, in bytes, of Report.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_SET_REPORT_REQUEST) (
    IN    AMI_HID_IO            *This,
    IN    HID_REPORT_REQUEST    RptType,
    IN    UINT8                 RptId,
    IN    UINT8                 *InData,
    IN    UINT16                DataLen
    );

/**

    HID get idle time request transfer

    @param     This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param     ReportId       The identifier of the report to retrieve.
    @param     IdleTime       A pointer to the idle rate retrieved from the specified USB target

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_GET_IDLE_REQUEST) (
    IN       AMI_HID_IO        *This,
    IN       UINT8             ReportId,
    IN  OUT  UINT16            *IdleTime
    );

/**

    Set HID device to idle state.

    @param     This            A pointer to the HID I/O Protocol instance for the specific HID target.
    @param     ReportId        The identifier of the report to retrieve.
    @param     Duration        The idle rate to set for the specified USB target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_SET_IDLE_REQUEST) (
    IN    AMI_HID_IO        *This,
    IN    UINT8             ReportId,
    IN    UINT16            Duration
    );

/**

    HID get protocol request transfer

    @param  This               A pointer to the HID I/O Protocol instance for the specific HID target.
    @param  Protocol           A pointer to the protocol for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_GET_PROTOCOL_REQUEST) (
    IN      AMI_HID_IO        *This,
    OUT     UINT16            *Protocol
    );

/**

    HID set protocol request transfer

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param  Protocol       The protocol value to set for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_SET_PROTOCOL_REQUEST) (
    IN      AMI_HID_IO        *This,
    OUT     UINT16            Protocol
    );

/**

    HID write the output report to device.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_SENDING_OUTPUT_REPORT) (
    IN      AMI_HID_IO        *This,
    IN      UINT8             *Buffer,
    IN      UINTN             Size
    );

/**

    HID read the input report from device.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
typedef
EFI_STATUS
(EFIAPI *HID_RETRIEVAL_INPUT_REPORT) (
    IN      AMI_HID_IO        *This,
    IN      UINT8             *Buffer,
    IN      UINTN             Size
    );

/**

    Start reterieve the HID device raw data.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.

**/
typedef
EFI_STATUS
(EFIAPI *HID_START_RETRIEVE_EVENT) (
    IN      AMI_HID_IO        *This
    );

/**

    Stop reterieve the HID device raw data.

    @param  This           A pointer to the HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.

**/
typedef
EFI_STATUS
(EFIAPI *HID_STOP_RETRIEVE_EVENT) (
    IN      AMI_HID_IO        *This
    );


/**

    Handle when retrieve data from slave device
    and invoked this callback funciton.

    @param     Context      Pointer to the Hid device instance context
    @param     Data         Read data for HID device driver processed.

    @retval    EFI_SUCCESS  Request transfer complete.

**/
typedef
VOID
(EFIAPI *HID_HANDLER_DATA_FUCNTION) (
    IN     VOID                       *Context,
    IN     UINT8                      *Data
    );

/**

    Register a handler function to be called when a given report id
    is retrieve.

    @param[in]   This           Ami Hid Io
    @param[in]   ReportId       Hid report id.
    @param[in]   Context        A pointer to points hid device instance
    @param[in]   Handler        Callback function to process data.


    @retval EFI_SUCCESS           The callback function register success.
    @retval EFI_OUT_OF_RESOURCES  The request could not be completed due to
                                  a lack of resources.
    @retval EFI_INVALID_PARAMETER The callback function has been registered.

**/
typedef
EFI_STATUS
(EFIAPI *HID_REGISTER_CALLBACK) (
    IN   AMI_HID_IO                   *This,
    IN   UINT8                        ReportId,
    IN   VOID                         *Context,
    IN   HID_HANDLER_DATA_FUCNTION    Handler
    );

/**

    UnRegister a handler function when a given report id
    is retrieve.

    @param[in]   This           Ami Hid Io
    @param[in]   ReportId       Hid report id.

    @retval EFI_SUCCESS         The callback function unregister success.
    @retval EFI_NOT_FOUND       The callback function can not found.

**/
typedef
EFI_STATUS
(EFIAPI *HID_UNREGISTER_CALLBACK) (
    IN   AMI_HID_IO                   *This,
    IN   UINT8                        ReportId
    );

typedef struct {
    UINTN                               Signature;
    UINT8                               ReportId;
    VOID                                *Context;
    HID_HANDLER_DATA_FUCNTION           HandleFunction;
    LIST_ENTRY                          NotifyEntry;
} HID_HANDLER_NOTIFY;

typedef struct {
    LIST_ENTRY              NotifyList;
    HID_HANDLER_NOTIFY      *DispatchNotify[HID_MAX_REPORT_IDS];
} HID_HANDLER_NOTIFY_ENUM;

struct _AMI_HID_IO {
    UINTN                               Signature;
    UINTN                               InterfaceType;

    UINT16                              VendorId;
    UINT16                              DeviceId;

    GET_REPORT_DESCRIPTOR               GetReportDescriptor;
    HID_CONFIGURE_DEVICE                ConfigureDevice;
    HID_SHUTDOWN_DEVICE                 ShutdownDevice;
    HID_REGISTER_CALLBACK               RegisterHidIoCallback;
    HID_UNREGISTER_CALLBACK             UnRegisterHidIoCallback;
    HID_HANDLER_NOTIFY_ENUM             HidHandlerNotifyEnum;

    HID_GET_REPORT_REQUEST              GetReportRequest;
    HID_SET_REPORT_REQUEST              SetReportRequest;
    HID_GET_IDLE_REQUEST                GetIdleRequest;
    HID_SET_IDLE_REQUEST                SetIdleRequest;
    HID_GET_PROTOCOL_REQUEST            GetProtocolRequest;
    HID_SET_PROTOCOL_REQUEST            SetProtocolRequest;

    HID_SENDING_OUTPUT_REPORT           SendingOutputReport;
    HID_RETRIEVAL_INPUT_REPORT          RetrievalInputReport;

    HID_START_RETRIEVE_EVENT            StartRetrieveDeviceRawData;
    HID_STOP_RETRIEVE_EVENT             StopRetrieveDeviceRawData;

    UINT8                               HidIoStop;
    BOOLEAN                             ReportNumbered[HID_REPORT_TYPES_MAX];
};

#define AMI_HID_IO_SIGNATURE SIGNATURE_32 ('a', 'h', 'i', 'o')

#define AMI_HID_IO_FROM_THIS(a,b) \
    CR(a, AMI_HID_IO, b, AMI_HID_IO_SIGNATURE)

#define AMI_HID_IO_HANDLER_NOTIFY_SIGNATURE    SIGNATURE_32 ('H', 'I', 'N', 'T')

#define HID_HANDLER_NOTIFY_FROM_NOTIFY_ENTRY(a) \
    CR(a, HID_HANDLER_NOTIFY, NotifyEntry, AMI_HID_IO_HANDLER_NOTIFY_SIGNATURE)

extern EFI_GUID gAmiHidIoProtocolGuid;

#endif  //  __AMI_HID_IO_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
