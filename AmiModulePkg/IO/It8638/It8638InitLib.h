//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638InitLib.h
    This contains the function definitions of It8638InitDataLib.
**/
#ifndef  _IT8638INITLIB_H_
#define  _IT8638INITLIB_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
    Enumeration for Stage in GetSIOInitData
**/
enum
{
    SioSerialPortLib,
    SioPeiInit,
    SioDxeGpioInitBeforeActivate,
    SioDxeGpioInitAfterActivate,    
    SioDxeHwmInitBeforeActivate,
    SioDxeHwmInitAfterActivate,
    SioDxeComInitBeforeActivate,
    SioDxeSmfiInitBeforeActivate,
    SioDxeBramInitBeforeActivate,
    SioDxePmc2InitBeforeActivate,
    SioDxeSmbusInitBeforeActivate
};

/**
    Function Definitions
**/
VOID GetSioDecodeData(IO_DECODE_DATA **IoDecodeTable, UINT8 *Size, UINT8 Stage);
VOID GetSioInitData(SIO_DEVICE_INIT_DATA **SIOInitTable, UINT8 *Size, UINT8 Stage);

#ifdef __cplusplus
}
#endif
#endif
