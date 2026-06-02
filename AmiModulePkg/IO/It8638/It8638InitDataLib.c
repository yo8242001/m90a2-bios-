//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638InitDataLib.c
    This contains the get table functions of the Super IO.
**/
#include <Token.h>
#include <Library\AmiSioDxeLib.h>
#include <It8638InitLib.h>
#include <It8638InitDataTableFile.h>

/**
    Get IO Decode Data table.

    @param  **IoDecodeTable  Pointer to the decode table.
    @param  *Size            Pointer to the table size.

    @retval None
**/
VOID GetSioDecodeData(IO_DECODE_DATA **IoDecodeTable, UINT8 *Size, UINT8 Stage)
{
    switch(Stage)
    {
        case SioSerialPortLib:
            *IoDecodeTable = SerialPortDecodeTable;
            *Size = sizeof(SerialPortDecodeTable) / sizeof(IO_DECODE_DATA);
            break;

        case SioPeiInit:
            *IoDecodeTable = PeiDecodeTable;
            *Size = sizeof(PeiDecodeTable) / sizeof(IO_DECODE_DATA);
            break;
    }
}

/**
    Get SIO Initialization Data table.

    @param  **SioInitTable  Pointer to the initialization table.
    @param  *Size           Pointer to the table size.

    @retval None
**/
VOID GetSioInitData(SIO_DEVICE_INIT_DATA **SioInitTable, UINT8 *Size, UINT8 Stage)
{
    switch(Stage)
    {
        case SioSerialPortLib:
            *SioInitTable = SerialPortInitTable;
            *Size = sizeof(SerialPortInitTable)/sizeof(SIO_DEVICE_INIT_DATA);
            break;
            
        case SioPeiInit:
            *SioInitTable = PeiInitTable;
            *Size = sizeof(PeiInitTable) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeGpioInitBeforeActivate:
            *SioInitTable = DxeGpioInitTableBeforeActive;
            *Size = sizeof(DxeGpioInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeGpioInitAfterActivate:
            *SioInitTable = DxeGpioInitTableAfterActive;
            *Size = sizeof(DxeGpioInitTableAfterActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;            
            
        case SioDxeHwmInitBeforeActivate:
            *SioInitTable = DxeEnvInitTableBeforeActive;
            *Size = sizeof(DxeEnvInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeHwmInitAfterActivate:
            *SioInitTable = DxeHwmInitTableAfterActive;
            *Size = sizeof(DxeHwmInitTableAfterActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeComInitBeforeActivate:
            *SioInitTable = DxeComInitTableBeforeActive;
            *Size = sizeof(DxeComInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;
            
        case SioDxeSmfiInitBeforeActivate:
            *SioInitTable = DxeSmfiInitTableBeforeActive;
            *Size = sizeof(DxeSmfiInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeBramInitBeforeActivate:
            *SioInitTable = DxeBramInitTableBeforeActive;
            *Size = sizeof(DxeBramInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxePmc2InitBeforeActivate:
            *SioInitTable = DxePmc2InitTableBeforeActive;
            *Size = sizeof(DxePmc2InitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;

        case SioDxeSmbusInitBeforeActivate:
            *SioInitTable = DxeSmbusInitTableBeforeActive;
            *Size = sizeof(DxeSmbusInitTableBeforeActive) / sizeof(SIO_DEVICE_INIT_DATA);
            break;
            
    }
}
