//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638PlatformHookSerialPortLib.c
  The file initialize the serial port for PlatformHookLib.
**/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include <Token.h>
#include <Library/AmiSioPeiLib.h>
#include <It8638InitLib.h>

/**
  Performs platform specific initialization required for the CPU to access
  the hardware associated with a SerialPortLib instance.  This function does
  not initialize the serial port hardware itself.  Instead, it initializes
  hardware devices that are required for the CPU to access the serial port
  hardware.  This function may be called more than once.

  @retval  RETURN_SUCCESS    The platform specific initialization succeeded.
  @retval  Others            The platform specific initialization could not be completed.
**/
RETURN_STATUS
EFIAPI
PlatformHookSerialPortInitialize (VOID)
{
    UINT8                Index;
    UINT8                TableSize;
    IO_DECODE_DATA       *It8638SerialPortDebugDecodeTable;
    SIO_DEVICE_INIT_DATA *It8638SerialPortDebugInitTable;
    
    /**
     *  Get the IO Decode Table and call AmiSioLibSetLpcDeviceDecoding to decode it.
     */
    GetSioDecodeData(&It8638SerialPortDebugDecodeTable, &TableSize, SioSerialPortLib);
    for(Index = 0;Index < TableSize;Index++)
        AmiSioLibSetLpcDeviceDecoding(NULL, \
                                      It8638SerialPortDebugDecodeTable[Index].BaseAdd, \
                                      It8638SerialPortDebugDecodeTable[Index].UID, \
                                      It8638SerialPortDebugDecodeTable[Index].Type);
    
    /**
     *  Get the Initialization Table and call ProgramRtRegisterTable to program the registers.
     */
    GetSioInitData(&It8638SerialPortDebugInitTable, &TableSize, SioSerialPortLib);
    ProgramRtRegisterTable(0x00, It8638SerialPortDebugInitTable, TableSize);

    return  RETURN_SUCCESS;
}
