//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiI2cHid.h


**/

#ifndef __AMI_I2C_HID_IO_H__
#define __AMI_I2C_HID_IO_H__

#include <Protocol/I2cIo.h>
#include <Protocol/AmiHidIo.h>
#include "../I2cDxe/I2cDxe.h"


typedef struct _AMI_I2C_HID_IO AMI_I2C_HID_IO;

/**
    Receive data from I2C device.

    @param[in] I2cIo     - I2cIo protocol
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cReadDeviceData (
    IN       EFI_I2C_IO_PROTOCOL    *I2cIo,
    IN OUT   UINT8                  *Buffer,
    IN       UINTN                  Size
);

/**
    Send data to I2C device.

    @param[in] I2cIo       - I2cIo protocol
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size        - The size, in bytes, of buffer.


    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cWriteDeviceData (
    IN       EFI_I2C_IO_PROTOCOL    *I2cIo,
    IN OUT   UINT8                  *Buffer,
    IN       UINTN                  Size
);

/**

    Hid keyboard hook point in driver binding start.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cConfigureKeyboardDevice (
  IN       AMI_HID_IO    *This
);

/**

    Hid keyboard hook point in driver binding stop.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cShutdownKeyboardDevice (
  IN       AMI_HID_IO    *This
);

/**

    Hid Absolute hook point in driver binding start.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cConfigureAbsDevice (
  IN       AMI_HID_IO    *This
);

/**

    Hid Absolute hook point in driver binding stop.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cShutdownAbsDevice (
  IN       AMI_HID_IO    *This
);

/**

    Hid SimplePointer hook point in driver binding start.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cConfigureSimplePointerDevice (
  IN       AMI_HID_IO    *This
);

/**

    Hid SimplePointer hook point in driver binding stop.

    @param     This           AMI_HID_IO pointer

    @retval    EFI_SUCCESS    Hook configure success.

**/
EFI_STATUS
EFIAPI
I2cShutdownSimplePointerDevice (
  IN       AMI_HID_IO    *This
);

/**
    Get HID descriptor from I2C device.

    @param[in] I2cIo       - I2cIo protocol
    @param[in, out] Buffer - A pointer to the Hid descriptor buffer to set.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cGetHidDescriptor (
    IN      EFI_I2C_IO_PROTOCOL    *I2cIo,
    IN OUT  VOID                   *Buffer
);

/**
    Get report descriptor from I2C device.

    @param[in] I2cHidIo       - A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
GetReportDescriptor (
    IN       AMI_I2C_HID_IO  *I2cHidIo
);

/**
    Set hid over i2c device power command.

    @param[in] I2cHidIo       - A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
    @param[in] PowerState     - Power state

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cSetPowerRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    IN    UINT8             PowerState
);

/**
    Set hid over i2c device reset command.

    @param[in] I2cHidIo     - A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cSetResetRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo
);

/**

    Set HID device to idle state.

    @param[in]     I2cHidIo        A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
    @param[in]     ReportId        The identifier of the report to retrieve.
    @param[in]     Duration        The idle rate to set for the specified USB target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cSetIdleRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    IN    UINT8             ReportId,
    IN    UINT16            Duration
);

/**

    HID get idle time request transfer

    @param[in]     I2cHidIo       A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
    @param[in]     ReportId       The identifier of the report to retrieve.
    @param[in, out] Duration      A pointer to the idle rate retrieved from the specified USB target

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cGetIdleRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    IN    UINT8             ReportId,
    IN    UINT16            *Duration
    );

/**

    HID set report request transfer

    @param[in]    I2cHidIo       A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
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
I2cSetReportRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    IN    UINT8             RptType,
    IN    UINT8             RptId,
    IN    UINT8             *InData,
    IN    UINT16            DataLen
);

/**

    HID get report request transfer

    @param[in]     I2cHidIo       A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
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
I2cGetReportRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    IN    UINT8             RptType,
    IN    UINT8             RptId,
    OUT   UINT8             *OutData,
    IN    UINT16            DataLen
);

/**

    HID get protocol request transfer

    @param[in]  I2cHidIo           A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
    @param[in]  Protocol           A pointer to the protocol for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cGetProtocolRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    OUT   UINT16            *Protocol
    );

/**

    HID set protocol request transfer

    @param[in]   I2cHidIo   A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.
    @param[out]  Protocol   The protocol value to set for the specified HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cSetProtocolRequest (
    IN    AMI_I2C_HID_IO    *I2cHidIo,
    OUT   UINT16            Protocol
    );

#define I2C_HID_DESC_BCD_VERSION 0x0100

#pragma pack(1)
typedef struct {
    UINT16  HidDescLength;
    UINT16  BcdVersion;
    UINT16  ReportDescLength;
    UINT16  ReportDescRegister;
    UINT16  InputRegister;
    UINT16  MaxInputLength;
    UINT16  OutputRegister;
    UINT16  MaxOutputLength;
    UINT16  CommandRegister;
    UINT16  DataRegister;
    UINT16  VendorId;
    UINT16  ProductId;
    UINT16  VersionId;
    UINT32  Reserved;
} I2C_HID_DESCRIPTOR;
#pragma pack()

typedef struct {
    UINT16     Len;
    UINT8      Id;
    UINT8      Raw[1];
} HID_MULTI_REPORT;

typedef struct {
    UINT16  Len;
    UINT8   Raw[1];
} HID_SINGLE_REPORT;

struct _AMI_I2C_HID_IO {
    UINTN                            Signature;
    AMI_HID_IO                       HidIo;
    EFI_I2C_IO_PROTOCOL              *I2cIo;
    I2C_HID_DESCRIPTOR               HidDescriptor;
    VOID                             *ReportDescriptor;
    UINT8                            *I2cReadData;

    EFI_EVENT                        TimerEvent;
};

#define I2C_HID_DEV_SIGNATURE  SIGNATURE_32('I','2','C','H')

#define I2C_HID_DEV_FROM_THIS(a,b) \
    CR(a, AMI_I2C_HID_IO, b, I2C_HID_DEV_SIGNATURE)

#define DELAY_5MS               5000
#define DELAY_10MS              10000
#define DELAY_100MS             100000

#define TIMER_500MS             500000
#define TIMER_100MS             100000
#define TIMER_200MS             200000
#define TIMER_2000MS            2000000
#define TIMER_8000MS            8000000

//
// Command Register for MSB - Op Code
//
#define HID_RESET                   0x01
#define HID_GET_REPORT              0x02
#define HID_SET_REPORT              0x03
#define HID_GET_IDLE                0x04
#define HID_SET_IDLE                0x05
#define HID_GET_PROTOCOL            0x06
#define HID_SET_PROTOCOL            0x07
#define HID_SET_POWER               0x08
#define I2C_HID_DESCROPTOR_LENGTH   0x001E
#define I2C_READ_DATA_LENGTH        256

#define HID_POWER_ON                0x00
#define HID_POWER_SLP               0x01

//
// Command Register for LSB - Report Type
//
#define HID_REPORT_TYPE_RESERVED_CMD     0x00
#define HID_REPORT_TYPE_INPUT_CMD        0x01
#define HID_REPORT_TYPE_OUTPUT_CMD       0x02
#define HID_REPORT_TYPE_FEATURE_CMD      0x03

#define COMMAND_SET_ARRAY(OpCode, RptType, RptId) \
    (OpCode << 8 | ((RptType << 4) | RptId))

#define COMMAND_SET_ARRAY_LENGTH         2
#define COMMAND_RQ_MAX_LENGTH            8
#define MAX_REPORT_ID_4BITS              0xF
#define REPORT_ID_LEN_RESERV(RPT_ID)     ((RPT_ID < MAX_REPORT_ID_4BITS) ? 2 : 3)
#define RESPONSE_FIXED_LEN               4
#define REPORT_DATA_LEN                  2

#define I2C_FLAG_WRITE                   0
#define I2C_WR_OP_COUNT                  1
#define I2C_RD_OP_COUNT                  1
#define I2C_WR_THEN_RD_OP_COUNT          2

extern EFI_GUID gAmiHidIoProtocolGuid;
extern EFI_GUID gAmiI2cKeyboardGuid;
extern EFI_GUID gAmiI2cSimplePointerGuid;
extern EFI_GUID gAmiI2cAbsolutePointerGuid;
#endif  //  __AMI_I2C_HID_IO_H__

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
