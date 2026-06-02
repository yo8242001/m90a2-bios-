//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file I2cCommon.c
    AMI HID over I2C protocol.


**/

#include <Library/BaseMemoryLib.h>
#include <Library/DxeI2cPolicyLib.h>
#include <Protocol/AmiI2cDevicePolicy.h>
#include "AmiI2cHid.h"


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
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET) + sizeof(EFI_I2C_OPERATION)];
    UINT8                       WriteData[COMMAND_RQ_MAX_LENGTH];
    UINT32                      WriteLength;
    UINT8                       *ReadData = NULL;
    UINT8                       ReportIdSize;

    ReportIdSize = (RptId != 0) ? 1 : 0;
    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength)= I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof(I2cHidIo->HidDescriptor.CommandRegister);

    ReadData = AllocateZeroPool(DataLen + 2 + ReportIdSize);
    if (ReadData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    if (RptId < MAX_REPORT_ID_4BITS) {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_GET_REPORT, RptType, RptId);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.DataRegister;
        WriteLength += sizeof(I2cHidIo->HidDescriptor.DataRegister);
    } else {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_GET_REPORT, RptType, MAX_REPORT_ID_4BITS);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        WriteData[WriteLength] = RptId;
        WriteLength += sizeof (RptId);

        *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.DataRegister;
        WriteLength += sizeof(I2cHidIo->HidDescriptor.DataRegister);
    }

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_THEN_RD_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;
    RequestPacket->Operation[1].Flags = I2C_FLAG_READ;
    RequestPacket->Operation[1].LengthInBytes = DataLen + 2 + ReportIdSize;
    RequestPacket->Operation[1].Buffer = ReadData;
    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    CopyMem (OutData, ReadData + 2 + ReportIdSize, DataLen);

    FreePool (ReadData);
    ReadData = NULL;

    return Status;
}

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
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET)];
    UINT8                       *WriteData;
    UINT32                      WriteLength;
    UINT32                      CmdLen;
    UINT8                       ReportIdSize;

    //
    // data length width field : UINT16 fixed.
    //
    CmdLen = sizeof (I2cHidIo->HidDescriptor.CommandRegister) +
             REPORT_ID_LEN_RESERV(RptId) +
             sizeof (I2cHidIo->HidDescriptor.DataRegister) +
             sizeof (DataLen);


    ReportIdSize = (RptId != 0) ? 1 : 0;
    WriteData = AllocateZeroPool(CmdLen + ReportIdSize + DataLen);
    if (WriteData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof(I2cHidIo->HidDescriptor.CommandRegister);

    if (RptId < MAX_REPORT_ID_4BITS) {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_SET_REPORT, RptType, RptId);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.DataRegister;
        WriteLength += sizeof (I2cHidIo->HidDescriptor.DataRegister);

        *(UINT16*)(WriteData + 6) = 2 + ReportIdSize + DataLen;
        WriteLength += sizeof (DataLen);
    } else {
        *(UINT16*)(WriteData + 2) = COMMAND_SET_ARRAY (HID_SET_REPORT, RptType, 0x0F);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        WriteData[WriteLength] = RptId;
        WriteLength += sizeof(RptId);

        *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.DataRegister;
        WriteLength += sizeof (I2cHidIo->HidDescriptor.DataRegister);

        *(UINT16*)(WriteData + 7) = 2 + ReportIdSize + DataLen;
        WriteLength += sizeof (DataLen);
    }

    if (RptId != 0) {
        *(UINT8*)(WriteData + WriteLength) = RptId;
        WriteLength += 1;
    }

    //
    // Append the report data to write data buffer.
    //
    if (WriteData + WriteLength) {
        CopyMem(WriteData + WriteLength, InData, DataLen);
        WriteLength += DataLen;
    } else {
        return EFI_OUT_OF_RESOURCES;
    }

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (WriteData) {
        FreePool (WriteData);
        WriteData = NULL;
    }

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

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
)
{
    EFI_STATUS                  Status;
    EFI_STATUS                  I2cStatus;
    UINT8                       WriteData[COMMAND_RQ_MAX_LENGTH];
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET)];
    UINT32                      WriteLength;

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength)= I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_SET_POWER, HID_REPORT_TYPE_RESERVED_CMD, PowerState);
    WriteLength += COMMAND_SET_ARRAY_LENGTH;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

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
)
{
    EFI_STATUS                  Status;
    EFI_STATUS                  I2cStatus;
    UINT8                       WriteData[COMMAND_RQ_MAX_LENGTH];
    UINT32                      WriteLength;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET)];

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength)= I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_RESET, HID_REPORT_TYPE_RESERVED_CMD, 0x00);
    WriteLength += COMMAND_SET_ARRAY_LENGTH;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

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
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET)];
    UINT8                       *WriteData;
    UINT32                      WriteLength;
    UINT32                      CmdLen;

    CmdLen = sizeof (I2cHidIo->HidDescriptor.DataRegister) +
             sizeof (Duration) +
             sizeof (I2cHidIo->HidDescriptor.CommandRegister) +
             REPORT_ID_LEN_RESERV(ReportId);

    WriteData = AllocateZeroPool(CmdLen);
    if (WriteData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.DataRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.DataRegister);

    *(UINT16*)(WriteData + WriteLength) = Duration;
    WriteLength += sizeof (Duration);

    *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    if (ReportId < MAX_REPORT_ID_4BITS) {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_SET_IDLE, HID_REPORT_TYPE_RESERVED_CMD, ReportId);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;
    } else {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_SET_IDLE, HID_REPORT_TYPE_RESERVED_CMD, 0x0F);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        WriteData[WriteLength] = ReportId;
        WriteLength += sizeof (ReportId);
    }

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (WriteData) {
        FreePool (WriteData);
        WriteData = NULL;
    }

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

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
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET) + sizeof(EFI_I2C_OPERATION)];
    UINT8                       *WriteData;
    UINT32                      WriteLength;
    UINT32                      CmdLen;
    UINT8                       ReadData[RESPONSE_FIXED_LEN];

    ZeroMem (ReadData, sizeof (ReadData));

    CmdLen = sizeof (I2cHidIo->HidDescriptor.CommandRegister) +
                  REPORT_ID_LEN_RESERV(ReportId);

    WriteData = AllocateZeroPool (CmdLen);
    if (WriteData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    if (ReportId < MAX_REPORT_ID_4BITS) {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_GET_IDLE, HID_REPORT_TYPE_RESERVED_CMD, ReportId);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;
    } else {
        *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_GET_IDLE, HID_REPORT_TYPE_RESERVED_CMD, 0x0F);
        WriteLength += COMMAND_SET_ARRAY_LENGTH;

        WriteData[4] = ReportId;
        WriteLength += sizeof (ReportId);
    }

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_THEN_RD_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;
    RequestPacket->Operation[1].Flags = I2C_FLAG_READ;
    RequestPacket->Operation[1].LengthInBytes = sizeof(ReadData) / sizeof (UINT8);
    RequestPacket->Operation[1].Buffer = ReadData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);
    if (WriteData) {
        FreePool (WriteData);
        WriteData = NULL;
    }

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    //
    // First 2 bytes of data is length of report
    //
    *Duration = *(UINT16*) (ReadData + REPORT_DATA_LEN);

    return Status;
}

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
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET) + sizeof(EFI_I2C_OPERATION)];
    UINT8                       *WriteData;
    UINT32                      WriteLength;
    UINT32                      CmdLen;
    UINT8                       ReadData[RESPONSE_FIXED_LEN];

    ZeroMem (ReadData, sizeof(ReadData));

    CmdLen = sizeof (I2cHidIo->HidDescriptor.CommandRegister) + COMMAND_SET_ARRAY_LENGTH;

    WriteData = AllocateZeroPool (CmdLen);
    if (WriteData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength)= I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    *(UINT16*)(WriteData + WriteLength) = COMMAND_SET_ARRAY (HID_GET_PROTOCOL, HID_REPORT_TYPE_RESERVED_CMD, 0);
    WriteLength += COMMAND_SET_ARRAY_LENGTH;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_THEN_RD_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;
    RequestPacket->Operation[1].Flags = I2C_FLAG_READ;
    RequestPacket->Operation[1].LengthInBytes = sizeof(ReadData) / sizeof (UINT8);
    RequestPacket->Operation[1].Buffer = ReadData;
    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    FreePool (WriteData);
    WriteData = NULL;

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    *Protocol = *(UINT16*) (ReadData + REPORT_DATA_LEN);

    return Status;
}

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
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      *RequestPacket;
    UINT8                       Buffer[sizeof (EFI_I2C_REQUEST_PACKET)];
    UINT8                       *WriteData;
    UINT32                      WriteLength;
    UINT32                      CmdLen;

    CmdLen = sizeof (I2cHidIo->HidDescriptor.DataRegister) +
             sizeof (Protocol) +
             sizeof (I2cHidIo->HidDescriptor.CommandRegister) +
             sizeof (UINT16);

    WriteData = AllocateZeroPool(CmdLen);
    if (WriteData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    WriteLength = 0;
    *(UINT16*)(WriteData + WriteLength)= I2cHidIo->HidDescriptor.DataRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.DataRegister);

    *(UINT16*)(WriteData + WriteLength) = Protocol;
    WriteLength += sizeof (Protocol);

    *(UINT16*)(WriteData + WriteLength) = I2cHidIo->HidDescriptor.CommandRegister;
    WriteLength += sizeof (I2cHidIo->HidDescriptor.CommandRegister);

    *(UINT16*)(WriteData + 6) = COMMAND_SET_ARRAY (HID_SET_PROTOCOL, HID_REPORT_TYPE_RESERVED_CMD, 0);
    WriteLength += COMMAND_SET_ARRAY_LENGTH;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = WriteLength;
    RequestPacket->Operation[0].Buffer = WriteData;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    FreePool (WriteData);
    WriteData = NULL;

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}


/**
    Get report descriptor from I2C device.

    @param[in]   I2cHidIo   A pointer to the AMI I2C HID I/O Protocol instance for the specific HID target.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
GetReportDescriptor (
    IN       AMI_I2C_HID_IO  *I2cHidIo
)
{
    EFI_STATUS                Status;
    EFI_STATUS                I2cStatus;
    EFI_I2C_REQUEST_PACKET    *RequestPacket;
    UINT8                     Buffer[sizeof (EFI_I2C_REQUEST_PACKET) + sizeof(EFI_I2C_OPERATION)];
    UINT16                    ReportDescRegister;

    ReportDescRegister = I2cHidIo->HidDescriptor.ReportDescRegister;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_THEN_RD_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = sizeof (ReportDescRegister);
    RequestPacket->Operation[0].Buffer = (UINT8*)&ReportDescRegister;
    RequestPacket->Operation[1].Flags = I2C_FLAG_READ;
    RequestPacket->Operation[1].LengthInBytes = I2cHidIo->HidDescriptor.ReportDescLength;
    RequestPacket->Operation[1].Buffer = (UINT8*)I2cHidIo->ReportDescriptor;

    Status = I2cHidIo->I2cIo->QueueRequest (I2cHidIo->I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

/**
    Get HID descriptor from I2C device.

    @param[in] I2cIo              - I2cIo protocol
    @param[in, out] HidDescBuffer - A pointer to the Hid descriptor buffer to set.

    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cGetHidDescriptor (
    IN      EFI_I2C_IO_PROTOCOL    *I2cIo,
    IN OUT  VOID                   *HidDescBuffer
)
{
    EFI_STATUS                Status;
    EFI_STATUS                I2cStatus;
    EFI_I2C_REQUEST_PACKET    *RequestPacket;
    I2C_DEVICE_CONTEXT        *I2cDeviceContext;
    AMI_I2C_DEVICE            *AmiI2cDev;
    EFI_I2C_DEVICE            *EfiI2cDevices;
    UINT16                    HidAddress;
    I2C_HID_DESCRIPTOR        HidDescriptor;
    UINT8                     Buffer[sizeof (EFI_I2C_REQUEST_PACKET) + sizeof (EFI_I2C_OPERATION)];

    I2cDeviceContext = I2C_DEVICE_CONTEXT_FROM_PROTOCOL (I2cIo);
    EfiI2cDevices    = (EFI_I2C_DEVICE*)I2cDeviceContext->I2cDevice;
    AmiI2cDev        = AMI_I2C_DEV_FROM_THIS(EfiI2cDevices, I2cDevice);
    HidAddress       = AmiI2cDev->HidAddress;

    RequestPacket = (EFI_I2C_REQUEST_PACKET *)Buffer;
    RequestPacket->OperationCount = I2C_WR_THEN_RD_OP_COUNT;
    RequestPacket->Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket->Operation[0].LengthInBytes = sizeof (HidAddress);
    RequestPacket->Operation[0].Buffer = (UINT8*)&HidAddress;
    RequestPacket->Operation[1].Flags = I2C_FLAG_READ;
    RequestPacket->Operation[1].LengthInBytes = sizeof(I2C_HID_DESCRIPTOR);
    RequestPacket->Operation[1].Buffer = (UINT8*)&HidDescriptor;

    Status = I2cIo->QueueRequest (I2cIo, 0, NULL, RequestPacket, &I2cStatus);

    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    if ((!EFI_ERROR(Status)) && (!EFI_ERROR(I2cStatus))){
        if (!((HidDescriptor.HidDescLength == sizeof(I2C_HID_DESCRIPTOR)) && HidDescriptor.BcdVersion == I2C_HID_DESC_BCD_VERSION)) {
            return EFI_UNSUPPORTED;
        }
        CopyMem( HidDescBuffer, (VOID*)&HidDescriptor, sizeof(I2C_HID_DESCRIPTOR));
    }

    return Status;
}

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
)
{
    EFI_STATUS                  Status;
    EFI_STATUS                  I2cStatus;
    EFI_I2C_REQUEST_PACKET      RequestPacket;

    RequestPacket.OperationCount = I2C_RD_OP_COUNT;
    RequestPacket.Operation[0].Flags = I2C_FLAG_READ;
    RequestPacket.Operation[0].LengthInBytes = (UINT32)Size;
    RequestPacket.Operation[0].Buffer = Buffer;

    Status = I2cIo->QueueRequest (I2cIo, 0, NULL, &RequestPacket, &I2cStatus);
    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

/**
    Send data to I2C device.

    @param[in] I2cIo     - I2cIo protocol
    @param[in, out] Buffer - A pointer to the buffer to set.
    @param[in] Size - The size, in bytes, of buffer.


    @retval  EFI_SUCCESS       The request executed successfully.
    @retval  EFI_TIMEOUT       A timeout occurred executing the request.
    @retval  EFI_DEVICE_ERROR  The request failed due to a device error.

**/
EFI_STATUS
EFIAPI
I2cWriteDeviceData (
    IN       EFI_I2C_IO_PROTOCOL    *I2cIo,
    IN       UINT8                  *Buffer,
    IN       UINTN                  Size
)
{
    EFI_STATUS  Status;
    EFI_STATUS  I2cStatus;
    EFI_I2C_REQUEST_PACKET    RequestPacket;

    RequestPacket.OperationCount = I2C_WR_OP_COUNT;
    RequestPacket.Operation[0].Flags = I2C_FLAG_WRITE;
    RequestPacket.Operation[0].LengthInBytes = (UINT32)Size;
    RequestPacket.Operation[0].Buffer = Buffer;

    Status = I2cIo->QueueRequest (I2cIo, 0, NULL, &RequestPacket, &I2cStatus);
    if (EFI_ERROR (I2cStatus)) {
        return I2cStatus;
    }

    return Status;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
