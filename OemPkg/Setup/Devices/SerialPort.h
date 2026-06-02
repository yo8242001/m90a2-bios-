
//EIP575627 [USI][Lenovo-AIO][M90a-2] Serial Port Setup has wrong >>*
#ifdef SETUP_DATA_DEFINITION
UINT8   SeriaPortDetection[1] ; //EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function++
UINT8   SerialPort[1] ; // Step2. Have Ported function , wait for verifying
#endif

#ifndef __OEM_SETUP_DEVICES_SERIAL_PORT_H__
#define __OEM_SETUP_DEVICES_SERIAL_PORT_H__

#define VALUE_SERIAL_DISABLED   6
#define VALUE_SERIAL_3F8        1
#define VALUE_SERIAL_2F8        2
#define VALUE_SERIAL_3E8        3
#define VALUE_SERIAL_2E8        4
//EIP575627 [USI][Lenovo-AIO][M90a-2] Serial Port Setup has wrong <<*

#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        SerialDisabled   = VALUE_SERIAL_DISABLED,
        Serial3F8        = VALUE_SERIAL_3F8,
        Serial2F8        = VALUE_SERIAL_2F8,
        Serial3E8        = VALUE_SERIAL_3E8,
        Serial2E8        = VALUE_SERIAL_2E8
} SERIAL_PORT_VALUE ;
#endif

#endif
