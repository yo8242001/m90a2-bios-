//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: $
//
//******************************************************************************



#ifndef _CHECK_WAKE_UP_H__
#define _CHECK_WAKE_UP_H__
#ifdef __cplusplus
extern "C" {
#endif


#define RTCWAKEUP_STATUS_HOB_GUID \
	{  0x7b56a324, 0xc627, 0x4f23, 0xaa, 0xcc, 0xcc, 0xa4, 0x58, 0x1f, 0x24, 0x3e   }

#pragma pack(push,1)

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
//LEM_D20110627_UEFI2.1 >>

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
