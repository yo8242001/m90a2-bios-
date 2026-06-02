//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file I2cHcGear.c
    This file contains code for I2c Hc Operation Protocol initialization
    in the DXE stage

*/

// Module specific Includes
#include "I2cHcOperationDxe.h"
#include <Library/I2cAccessLib.h>
#include <Library/SerialIoI2cMasterCommonLib.h>
#include <Register/SerialIoI2cRegs.h>
/**

    Get where the current host controller

    @param[in]   This                  I2C Host Controller
    @param[out]  Info                  Get the host info

    @retval EFI_SUCCESS
    @retval EFI_INVALID_PARAMETER      Info was NULL

 **/
EFI_STATUS
EFIAPI
I2cHcGetInfo(
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL     *This,
    OUT       AMI_I2C_LOCATION_INFO             *Info
    )
{
    I2C_BUS_INSTANCE    *I2cPort;

    if (Info == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);
    CopyMem (Info, &I2cPort->Location, sizeof (AMI_I2C_LOCATION_INFO));

    return EFI_SUCCESS;
}

/**

    Access the I2C bus

    @param[in]      This                  I2C Host Controller
    @param[in]      SlaveAddress          Device slave address
    @param[in]      RequestPacket         read/write packages
    @param[in]      Event                 triggered Event after executed RequestPacket
    @param[out]     I2cStatus             Optional buffer to receive the I2C transaction
                                          completion status

    @retval EFI_SUCCESS
    @retval EFI_DEVICE_ERROR      I2C bus not exist
    @retval EFI_TIMEOUT           Device is no acknowledge

 **/
EFI_STATUS
EFIAPI
I2cHcStartRequest(
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL     *This,
    IN        UINTN                             SlaveAddress,
    IN        EFI_I2C_REQUEST_PACKET            *RequestPacket,
    IN        EFI_EVENT                         Event      OPTIONAL,
    OUT       EFI_STATUS                        *I2cStatus OPTIONAL
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    I2C_BUS_INSTANCE    *I2cPort;
    UINTN               MmioBase;
    UINT16              BufferLen[2];
    UINT8               *Buffer[2];

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = I2cPort->I2cBase;

    Buffer[0]    = RequestPacket->Operation[0].Buffer;
    BufferLen[0] = (UINT16)(RequestPacket->Operation[0].LengthInBytes);
    Buffer[1]    = (RequestPacket->OperationCount == 2) ? (RequestPacket->Operation[1].Buffer) : NULL;
    BufferLen[1] = (RequestPacket->OperationCount == 2) ? (UINT16)(RequestPacket->Operation[1].LengthInBytes) : 0;

    switch (RequestPacket->Operation[0].Flags) {
        //
        // I2C Master request for write. Bit0 = 0
        //
        case 0:
            Status = I2cWriteRead (MmioBase, (UINT8)SlaveAddress, BufferLen[0], Buffer[0], BufferLen[1], Buffer[1], WAIT_1_SECOND);
            break;
        //
        // I2C Master request for read. Bit0 = 1
        //
        case I2C_FLAG_READ:
            Status = I2cWriteRead (MmioBase, (UINT8)SlaveAddress, BufferLen[1], Buffer[1], BufferLen[0], Buffer[0], WAIT_1_SECOND);
            break;
    }

    return Status;
}

/**

    Get the I2C Bus Configuration of Frequency

    @param[in]   This                  I2C Host Controller
    @param[out]  Freq                  Current I2C bus Freq

    @retval EFI_SUCCESS                The I2C bus frequency was returned
                                       successfully.
    @retval EFI_INVALID_PARAMETER      Freq was NULL

**/
EFI_STATUS
EFIAPI
I2cHcGetConfiguration (
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL   *This,
    OUT       UINTN                           *Freq
    )
{
    I2C_BUS_INSTANCE    *I2cPort;
    UINTN               MmioBase;
    UINT8               Reg8;

    if (Freq == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = I2cPort->I2cBase;

    Reg8 = MmioRead8 (MmioBase + R_I2C_MEM_CON);


    switch (Reg8 & (BIT1|BIT2)) {
        case V_I2C_MEM_SPEED_STANDARD:
            *Freq = I2C_HC_100KHZ;
            break;
        case V_I2C_MEM_SPEED_FAST:
            *Freq = I2C_HC_400KHZ;
            break;
        case V_I2C_MEM_SPEED_HIGH:
            *Freq = I2C_HC_3_4MHZ;
            break;
    }

    DEBUG ((EFI_D_INFO, "0x%016Lx: I2C bus frequency get, %d HZ\r\n", (UINT64)(UINTN)I2cPort, *Freq));

    return EFI_SUCCESS;
}

/**

    Set the I2C Bus Configuration of Frequency, default value is 100KHz

    @param[in]   This                  I2C Host Controller
    @param[in]   Freq                  I2C bus Frequency

    @retval EFI_SUCCESS
    @retval EFI_NO_MAPPING             wrong frequency

**/
EFI_STATUS
EFIAPI
I2cHcSetConfiguration (
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL   *This,
    IN        UINTN                           BusClockHertz
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    I2C_BUS_INSTANCE    *I2cPort;
    UINTN               MmioBase;

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = I2cPort->I2cBase;

    Status = FrequencySet (MmioBase, &BusClockHertz);

    return EFI_SUCCESS;
}

/**

    Reset I2C Host

    @param[in]  This                  I2C Host Controller
    @param[in]  Slave                 I2C Slave Addr

    @retval EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
I2cHcReset (
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL   *This,
    IN  UINTN                                 Slave
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    I2C_BUS_INSTANCE    *I2cPort;
    UINTN               MmioBase;

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = I2cPort->I2cBase;

    Status = I2cReset (MmioBase);

    return EFI_SUCCESS;
}

/**

    Switch I2C host controller to Slave/Master mode

    @param[in]  This                  I2C Host Controller
    @param[out] Mode                  Switch the I2C to Slave/Master mode

    @retval EFI_SUCCESS
    @retval EFI_UNSUPPORTED           Doesn't support this function

**/
EFI_STATUS
EFIAPI
I2cHcSwitchMode(
    IN  CONST AMI_I2C_HC_OPERATION_PROTOCOL   *This,
    IN  OUT I2C_ACTIVE_MODE                   Mode
    )
{
    I2C_BUS_INSTANCE    *I2cPort;
    UINTN               MmioBase;

    DEBUG ((EFI_D_INFO, "I2cHcSwitchMode ..\n" ));

    I2cPort = I2C_PRIVATE_DATA_FROM_THIS (This);

    MmioBase = I2cPort->I2cBase;

    switch (Mode) {
        case MasterMode:
            MmioAnd32 ( MmioBase + R_I2C_MEM_CON, (UINT32)(B_I2C_MEM_MASTER_MODE | B_I2C_MEM_RESTART_EN | B_I2C_MEM_SLAVE_DISABLE));
            break;

        case SlaveMode:
            MmioAnd32 ( MmioBase + R_I2C_MEM_CON, (UINT32)~(B_I2C_MEM_MASTER_MODE | B_I2C_MEM_SLAVE_DISABLE));
            break;
    }

    return EFI_SUCCESS;
}

/**

    Initialize the I2C Hc Operation Protocol

    @param [in] I2cHelper       Address of an AMI_I2C_HC_OPERATION_PROTOCOL structure

    @retval EFI_SUCCESS         Driver API properly initialized

**/
EFI_STATUS
I2cHcOperationProtocolInit (
    IN AMI_I2C_HC_OPERATION_PROTOCOL     *I2cHcOperation
    )
{
    DEBUG ((EFI_D_INFO, "I2cHcOperationProtocolInit ..\n" ));

    //
    //  Initialize the I2C Hc Operation Protocol
    //
    I2cHcOperation->Version             = AMI_I2C_HC_VERSION_2;
    I2cHcOperation->GetInfo             = I2cHcGetInfo;
    I2cHcOperation->GetConfiguration    = I2cHcGetConfiguration;
    I2cHcOperation->SetConfiguration    = I2cHcSetConfiguration;
    I2cHcOperation->StartRequest        = I2cHcStartRequest;
    I2cHcOperation->Reset               = I2cHcReset;
    I2cHcOperation->Switch              = I2cHcSwitchMode;

    return EFI_SUCCESS;
}

