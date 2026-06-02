//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Definitions for LENOVO wake.
**/

#ifndef __CHECK_WAKE_UP_H__
#define __CHECK_WAKE_UP_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define RTCWAKEUP_STATUS_HOB_GUID \
	{  0x7b56a324, 0xc627, 0x4f23, 0xaa, 0xcc, 0xcc, 0xa4, 0x58, 0x1f, 0x24, 0x3e   }

#pragma pack(1)

typedef enum {
    Lan,
    PciModem,
    Ring,
    PciDevice
} WAKEUP_DEVICE_TYPE;


typedef struct {
	EFI_HOB_GUID_TYPE   Header;
	BOOLEAN             RTCWakeUpStatus;
} RTCWAKEUP_STATUS_HOB;


//LEM_D20110627_UEFI2.1 >>
#if EFI_SPECIFICATION_VERSION >= 0x2000A
typedef struct {
	UINT8           ALARM_Wake;
	UINT8           AlarmWeek;
//LEM_D20120824_YS_UpdateWakeupStruct >>>
    UINT8           UserDefineAlarmSunday;
    UINT8           UserDefineAlarmMonday;
    UINT8           UserDefineAlarmTuesday;
    UINT8           UserDefineAlarmWednesday;
    UINT8           UserDefineAlarmThursday;
    UINT8           UserDefineAlarmFriday;
    UINT8           UserDefineAlarmSaturday;
	EFI_HII_TIME	RTCWAKETIME1;            
//LEM_D20120824_YS_UpdateWakeupStruct <<<
	UINT8           RTCStartupSequence;
	EFI_HII_TIME	RTCWAKETIME;
	EFI_HII_DATE	RTCWAKEDATE;
} RTC_WAKE_DATA;
#else
typedef struct {
	UINT8       ALARM_Wake;
	UINT8       AlarmWeek;
	UINT8       RTCStartupSequence;
	UINT16      AlarmYear;
	UINT8       AlarmMonth;
	UINT8       AlarmDay;
	UINT8       AlarmHour;
	UINT8       AlarmMinute;
	UINT8       AlarmSecond;
} RTC_WAKE_DATA;
#endif

#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------



/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __CHECK_WAKE_UP__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
