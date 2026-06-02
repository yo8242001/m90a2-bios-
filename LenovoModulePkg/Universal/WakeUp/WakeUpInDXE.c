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

#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\Variable.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\SmmSxDispatch2.h>
#include <Protocol\SmmPowerButtonDispatch2.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/SmmServicesTableLib.h>
#include <GenericVar.h>
#include <Library\LEMNvramLib.h>
#include <Library/LnvTimeLib.h>


EFI_GUID 	gEfiSetupGuid = SETUP_GUID;

AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;

//LEM_D20110627_UEFI2.1>>
#if EFI_SPECIFICATION_VERSION >= 0x2000A
typedef struct {
	UINT8           ALARM_Wake;
	UINT8           AlarmWeek;
//LEM_D20120523_YS_NewWakeup >>>
            UINT8           UserDefineAlarmSunday;
            UINT8           UserDefineAlarmMonday;
            UINT8           UserDefineAlarmTuesday;
            UINT8           UserDefineAlarmWednesday;
            UINT8           UserDefineAlarmThursday;
            UINT8           UserDefineAlarmFriday;
            UINT8           UserDefineAlarmSaturday;
	        EFI_HII_TIME	RTCWAKETIME1;            
//LEM_D20120523_YS_NewWakeup <<<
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
//LEM_D20110627_UEFI2.1<<


//York+ >>>
//
// Dallas DS12C887 Real Time Clock
//
#define RTC_ADDRESS_SECONDS           0   // R/W  Range 0..59
#define RTC_ADDRESS_SECONDS_ALARM     1   // R/W  Range 0..59
#define RTC_ADDRESS_MINUTES           2   // R/W  Range 0..59
#define RTC_ADDRESS_MINUTES_ALARM     3   // R/W  Range 0..59
#define RTC_ADDRESS_HOURS             4   // R/W  Range 1..12 or 0..23 Bit 7 is AM/PM
#define RTC_ADDRESS_HOURS_ALARM       5   // R/W  Range 1..12 or 0..23 Bit 7 is AM/PM
#define RTC_ADDRESS_DAY_OF_THE_MONTH  7   // R/W  Range 1..31
#define RTC_ADDRESS_MONTH             8   // R/W  Range 1..12
#define RTC_ADDRESS_YEAR              9   // R/W  Range 0..99
#define RTC_ADDRESS_REGISTER_B        11  // R/W
//York+ <<<


//Only for 2 digit BCD.
UINT8 DecToBCD(UINT8 Dec)
{
    UINT8 FirstDigit = Dec % 10;
    UINT8 SecondDigit = Dec / 10;

    return (SecondDigit << 4) + FirstDigit;
}

//Only for 2 digit BCD.
UINT8 BCDToDec(UINT8 BCD)
{
    UINT8 FirstDigit = BCD & 0xf;
    UINT8 SecondDigit = BCD >> 4;;

    return SecondDigit * 10  + FirstDigit;
}

/**
    Procedure:   ReadRtcIndex
    Description:  Read the RTC value at the given Index.
    
    @param[in]UINT8 Index
    
    @retval RTC Value read from the provided Index
    Notes:  Here is the control flow of this function:
            1. Read port 0x70 (RTC Index Register) to get bit 7.
            Bit 7 is the NMI bit-it should not be changed.
            2. Output 0x70 with the Index and NMI bit setting.
            3. Read 0x71 for Data. Getting Dec when appropriate.
            4. Return the Data.

**/
UINT8 ReadRtcIndex(IN UINT8 Index)
{
    UINT8 NMI = IoRead8(0x70) & 0x80;   //Read bit 7 (NMI setting).
    UINT8 Value;

    IoWrite8(0x70, Index | NMI);
    Value = IoRead8(0x71);               //Read register.

    if (Index <= 9 || Index == ACPI_CENTURY_CMOS) Value = BCDToDec(Value);

    return Value;
}
 
/**
    Procedure:   WriteRtcIndex
    Description:  Write the RTC value at the given Index.
    
    @param[in]UINT8 Index
    @param[in]UINT8 Value
    
    @retval RTC Value read from the provided Index
    Notes:  Here is the control flow of this function:
             1. Read port 0x70 (RTC Index Register) to get bit 7.
             Bit 7 is the NMI bit-it should not be changed.
             2. Output 0x70 with the Index. Switch to BCD when needed.
             3. Write the data to 0x71.

**/
VOID WriteRtcIndex(IN UINT8 Index, IN UINT8 Value)
{
    UINT8 NMI = IoRead8(0x70) & 0x80;   //Read bit 7 (NMI setting).

    IoWrite8(0x70, Index | NMI);

    if (Index <= 9 || Index == ACPI_CENTURY_CMOS) Value = DecToBCD(Value);

    IoWrite8(0x71, Value);              //Write Register.
}

BOOLEAN IsLeapYear (
  IN UINT16   Year 
)
/*++

Routine Description:

  This function verifies the leap year

Arguments:
      Year    year in YYYY format.


Returns:

--*/
{
  if ( Year % 4 == 0 ) {
    if ( Year % 100 == 0 ) {
      if ( Year % 400 == 0 ) {
        return TRUE;
      } else {
        return FALSE;
      }
    } else {
      return TRUE;
    }
  } else {
    return FALSE;  
  }
}
 
/**
    Procedure:   SetSingleDay
    Description: This function is set the Single alarm
    
    @param[in]UINT8 AlarmDay
    
    @retval 

**/
VOID    
SetSingleDay(
    IN UINT8	AlarmDay
)
{
    UINT8 Value;

    Value = ReadRtcIndex(0xd);
    Value &= 0x0;
    Value |= DecToBCD(AlarmDay);
    WriteRtcIndex(0xd, Value);
}
 
/**
    Procedure:   SetWeeklyalarm
    Description: This function is set the weekly alarm
    
    @param[in]EFI_TIME *pEfiTime,
    @param[in]UINT8 AlarmWeek
    
    @retval 

**/
UINT8
CalWeeklyAlarmDay(
    IN EFI_TIME *pEfiTime,
    IN UINT8	AlarmWeek
)
{
    UINT8   Day,Month,Weekday,Count,data;
    UINT16	Year4 = 0;
    UINT8   DaysInMonth,NumDays=0;
    
//- Day = pEfiTime->Day;
//- Month = pEfiTime->Month;
//- Year4 = pEfiTime->Year;
    Day     = ReadRtcIndex (RTC_ADDRESS_DAY_OF_THE_MONTH);
    Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
    Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR);     
    // Calculated today is the day of the week
// LEM_D20120109_EIP80062 >>>
/*
    Month -= 2;
    data    = AlarmWeek;
	if ( Month <= 0 )
	{
		Month += 12;
		Year4--;
	}
*/
    data    = AlarmWeek;
	if ( Month <= 2 )
	{
		Month += 10;
		Year4--;
	} else {
                Month -= 2;
        }
// LEM_D20120109_EIP80062 <<<

	Count = Year4 / 100;
	Year4 %= 100;
	Weekday = Day + Year4 + (5 * Count) + ((13 * Month - 1) / 5) + (Year4 / 4) + (Count / 4);
    Weekday %= 7;

    //Judge the alarm day
    if(data >= Weekday)data -= Weekday;  //This week
    else  data += (7 - Weekday);        //Next week
    
    DaysInMonth = data + Day;           //the alarm day

// LEM_D20150804_SK_CannotWakeCrossYear >>>
//edited by phoenix_RTC_weekly_event>>
//    Month = pEfiTime->Month;
    Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
//edited by phoenix_RTC_weekly_event<<
// LEM_D20150804_SK_CannotWakeCrossYear <<<
    
    //Adjust the day in the month
     switch(Month){
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
                if(DaysInMonth > 31){
                    DaysInMonth -= 31;
                }
                break;
        case 4:
        case 6:
        case 9:
        case 11:
                if(DaysInMonth > 30){
                    DaysInMonth -= 30;
                }
                break;
        case 2:        

// LEM_D20150804_SK_CannotWakeCrossYear >>>
// LEM_D20120109_EIP80062 >>>
                //Year4 = pEfiTime->Year;
// LEM_D20120109_EIP80062 <<<
                Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR); 
// LEM_D20150804_SK_CannotWakeCrossYear <<<
                if (IsLeapYear(Year4)) NumDays = 29; else NumDays = 28;
    	        if (DaysInMonth > NumDays) // see if past feb
	            {
		            DaysInMonth -= NumDays;
                }
                break;
    }

    return  DaysInMonth;
}
//LEM_D20120412_YS_WeekdaysAlarm >>>
 
/**
    Procedure:   AdjustAlarmDay
    Description: This function is Adjust Alarm Day
    
    @param[in]EFI_TIME *pEfiTime,
    @param[in]UINT8 AlarmDay
    
    @retval 

**/
UINT8
AdjustAlarmDay(
    IN EFI_TIME *pEfiTime,
    IN UINT8	AlarmDay
)
{
    UINT8   Month;
    UINT16	Year4 = 0;
    UINT8   NumDays=0;
    
    //Month = pEfiTime->Month;
    //Year4 = pEfiTime->Year;    
//edited by phoenix_RTC_weekly_event>>
    //-Month = pEfiTime->Month;
    Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
//edited by phoenix_RTC_weekly_event<<
    //Adjust the day in the month
     switch(Month){
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
                if(AlarmDay > 31){
                    AlarmDay -= 31;
                }
                break;
        case 4:
        case 6:
        case 9:
        case 11:
                if(AlarmDay > 30){
                    AlarmDay -= 30;
                }
                break;
        case 2:        
// LEM_D20150804_SK_CannotWakeCrossYear >>>
// LEM_D20120109_EIP80062 >>>
                //Year4 = pEfiTime->Year;
// LEM_D20120109_EIP80062 <<<
                Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR); 
// LEM_D20150804_SK_CannotWakeCrossYear <<<
                if (IsLeapYear(Year4)) NumDays = 29; else NumDays = 28;
    	        if (AlarmDay > NumDays) // see if past feb
	            {
		            AlarmDay -= NumDays;
                }
                break;
    }

    return  AlarmDay;
}
//LEM_D20120412_YS_WeekdaysAlarm <<<
//LEM_D20120412_YS_WeekdaysAlarm >>>
 
/**
    Procedure:   SetWeekdaysAlarm
    Description:  This function is set the weekdays alarm
    
    @param[in]EFI_TIME *pEfiTime,
    
    @retval 

**/
UINT8
Judgedayoftheweek(
    IN EFI_TIME *pEfiTime
)
{
    UINT8   Day,Month,Weekday,Count;
    UINT16	Year4 = 0;
    UINT8   NumDays=0;
    
    //-Day = pEfiTime->Day;
    //-Month = pEfiTime->Month;
    //-Year4 = pEfiTime->Year;
    Day     = ReadRtcIndex (RTC_ADDRESS_DAY_OF_THE_MONTH);
    Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
    Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR);
    
	if ( Month <= 2 )
	{
		Month += 10;
		Year4--;
	} else {
                Month -= 2;
        }

	Count = Year4 / 100;
	Year4 %= 100;
	Weekday = Day + Year4 + (5 * Count) + ((13 * Month - 1) / 5) + (Year4 / 4) + (Count / 4);
    Weekday %= 7;
	
    return  Weekday;
}
//LEM_D20120412_YS_WeekdaysAlarm <<<

VOID RTCResumeInit()
{
    UINT8                       Value;
    UINT8                       Day,Month,Hour,Minute,Second;
    UINT8                       AlarmDay;
//LEM_D20120523_YS_NewWakeup >>>
    UINT8                       DaysInWeek;
    UINT8                       NumDays=0;
//LEM_D20120523_YS_NewWakeup <<<
    UINT16                      Year4;
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
//LEM_D20110627_UEFI2.1>>

    RTC_WAKE_DATA               RtcWakeData;
    UINTN                       VariableSize = sizeof(RTC_WAKE_DATA);
    EFI_TIME	                CurrentTime,AlarmTime;
//LEM_D20120523_YS_NewWakeup >>>
    long                        TimeInSeconds = 0, WakeupTimeInSeconds = 0;
    

    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] RTCResumeInit start \n"));
    
    Status = pRS->GetVariable (
                L"RtcWakeData",
                &gSetupGuid,
                NULL, 
                &VariableSize,
                &RtcWakeData
                );
    if (EFI_ERROR(Status)) return;

//LEM_D20120523_YS_NewWakeup <<<
//LEM_D20120523_YS_NewWakeup >>>
    if(RtcWakeData.ALARM_Wake == 4){
                //Clear Alarm status
        Value = IoRead8(PM_BASE_ADDRESS + 0x01);
        Value &= 0x04;
        IoWrite8(PM_BASE_ADDRESS + 0x01, Value);

        //Set RTC Event Disable
        Value = IoRead8(PM_BASE_ADDRESS + 0x03);
        Value &= ~0x04;
        IoWrite8(PM_BASE_ADDRESS+0x03, Value);

        //get the date and time ,if date and time Less than alarm date and time ,do not set it
//-        Status = pRS->GetTime(&CurrentTime,NULL);
//-        if(EFI_ERROR(Status)) { 
//-            return;
//-        }
        Second  = ReadRtcIndex (RTC_ADDRESS_SECONDS);
        Minute  = ReadRtcIndex (RTC_ADDRESS_MINUTES);
        Hour    = ReadRtcIndex (RTC_ADDRESS_HOURS);
        Day     = ReadRtcIndex (RTC_ADDRESS_DAY_OF_THE_MONTH);
        Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
        Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR); 
//-        Second  = CurrentTime.Second;
//-        Minute  = CurrentTime.Minute;
//-        Hour    = CurrentTime.Hour;
//-        Day     = CurrentTime.Day;
//-        Month   = CurrentTime.Month;
//-        Year4   = CurrentTime.Year;  
//LEM_D20110627_UEFI2.1>>			
#if EFI_SPECIFICATION_VERSION >= 0x2000A      
        AlarmTime.Second = RtcWakeData.RTCWAKETIME1.Second;
        AlarmTime.Minute = RtcWakeData.RTCWAKETIME1.Minute;
        AlarmTime.Hour = RtcWakeData.RTCWAKETIME1.Hour;
#else
        AlarmTime.Second = RtcWakeData1.AlarmSecond;
        AlarmTime.Minute = RtcWakeData1.AlarmMinute;
        AlarmTime.Hour = RtcWakeData1.AlarmHour;
#endif
//LEM_D20110627_UEFI2.1<<
        DaysInWeek  = Judgedayoftheweek(&CurrentTime);
        switch(DaysInWeek){
            case 0:
                   if((RtcWakeData.UserDefineAlarmSunday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmMonday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                   } 
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                   } 
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                   } 
                   else if (RtcWakeData.UserDefineAlarmThursday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                   } 
                   else if (RtcWakeData.UserDefineAlarmFriday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                   } 
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                   } 
                   else if((RtcWakeData.UserDefineAlarmSunday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;
            case 1:
                   if((RtcWakeData.UserDefineAlarmMonday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmThursday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmFriday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSunday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmMonday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;
                    
            case 2:
                   if((RtcWakeData.UserDefineAlarmTuesday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) 
                    {
                     	AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                    	break;
                    }                   
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmThursday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmFriday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSunday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmMonday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmTuesday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;

            case 3:
                   if((RtcWakeData.UserDefineAlarmWednesday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmThursday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmFriday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSunday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmMonday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmWednesday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }                    
                   else return;
            case 4:
                   if((RtcWakeData.UserDefineAlarmThursday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmFriday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSunday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmMonday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmThursday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;
                  
            case 5:
                   if((RtcWakeData.UserDefineAlarmFriday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmSaturday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmSunday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmMonday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmThursday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmFriday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;  
                   
            case 6:
                   if((RtcWakeData.UserDefineAlarmSaturday == 1) && ((Hour < AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute < AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second < AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6);
                            break;
                    }                    
                   else if (RtcWakeData.UserDefineAlarmSunday == 1) {
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,0);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmMonday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,1);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmTuesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,2);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmWednesday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,3);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmThursday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,4);
                        break;
                    }
                   else if (RtcWakeData.UserDefineAlarmFriday == 1){
                        AlarmDay = CalWeeklyAlarmDay(&CurrentTime,5);
                        break;
                    }
                   else if((RtcWakeData.UserDefineAlarmSaturday == 1) && ((Hour >= AlarmTime.Hour) || (Hour == AlarmTime.Hour && Minute >= AlarmTime.Minute) || \
                            (Hour == AlarmTime.Hour && Minute == AlarmTime.Minute && Second >= AlarmTime.Second))) {
                            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,6) + 7;
                            AlarmDay = AdjustAlarmDay(&CurrentTime,AlarmDay);
                            break;                    
				   }
                   else return;
                   
        }
        MemCpy(&AlarmTime,&CurrentTime,sizeof(EFI_TIME));
        //Set alarm day.
        SetSingleDay(AlarmDay);
        AlarmTime.Day = AlarmDay;    
#if EFI_SPECIFICATION_VERSION >= 0x2000A      
        AlarmTime.Second = RtcWakeData.RTCWAKETIME1.Second;
        AlarmTime.Minute = RtcWakeData.RTCWAKETIME1.Minute;
        AlarmTime.Hour = RtcWakeData.RTCWAKETIME1.Hour;
#else
        AlarmTime.Second = RtcWakeData1.AlarmSecond;
        AlarmTime.Minute = RtcWakeData1.AlarmMinute;
        AlarmTime.Hour = RtcWakeData1.AlarmHour;
#endif
//-        Status = pRS->SetWakeupTime(TRUE,&AlarmTime);
//-        if(EFI_ERROR(Status)) { 
//-            return;
//-        }
//York+ >>>
        WriteRtcIndex(RTC_ADDRESS_HOURS_ALARM, AlarmTime.Hour);
        WriteRtcIndex(RTC_ADDRESS_MINUTES_ALARM, AlarmTime.Minute);
        WriteRtcIndex(RTC_ADDRESS_SECONDS_ALARM, AlarmTime.Second);

        // Set Enable/Disable
        WriteRtcIndex(RTC_ADDRESS_REGISTER_B, 0x22);
//York+ <<<
        //Clear PMIO RTC event
        Value=IoRead8(PM_BASE_ADDRESS + 0x01);
        Value &= 0x04;
        IoWrite8(PM_BASE_ADDRESS+0x01, Value);

        //Set RTC Event Enable
        Value = IoRead8(PM_BASE_ADDRESS + 0x03);
        Value |= 0x04;
        IoWrite8(PM_BASE_ADDRESS+0x03, Value);
    }
        
//LEM_D20120523_YS_NewWakeup <<<
    if(RtcWakeData.ALARM_Wake < 3){  	
//LEM_D20110627_UEFI2.1<<	
        //Clear Alarm status
        Value = IoRead8(PM_BASE_ADDRESS + 0x01);
        Value &= 0x04;
        IoWrite8(PM_BASE_ADDRESS + 0x01, Value);

        //Set RTC Event Disable
        Value = IoRead8(PM_BASE_ADDRESS + 0x03);
        Value &= ~0x04;
        IoWrite8(PM_BASE_ADDRESS+0x03, Value);

        //get the date and time ,if date and time Less than alarm date and time ,do not set it
        //-Status = gRT->GetTime(&CurrentTime,NULL);
        //-if(EFI_ERROR(Status)) { 
        //-    return;
        //-}
//York+ >>>
        Second  = ReadRtcIndex (RTC_ADDRESS_SECONDS);
        Minute  = ReadRtcIndex (RTC_ADDRESS_MINUTES);
        Hour    = ReadRtcIndex (RTC_ADDRESS_HOURS);
        Day     = ReadRtcIndex (RTC_ADDRESS_DAY_OF_THE_MONTH);
        Month   = ReadRtcIndex (RTC_ADDRESS_MONTH);
        Year4   = (ReadRtcIndex (ACPI_CENTURY_CMOS) * 100) + ReadRtcIndex (RTC_ADDRESS_YEAR);  
//York+ <<<
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] RTC %d Year %d Month %d Day %d Hour %d Minute %d Second \n",RtcWakeData.RTCWAKEDATE.Year, RtcWakeData.RTCWAKEDATE.Month, RtcWakeData.RTCWAKEDATE.Day,
                                                                                               RtcWakeData.RTCWAKETIME.Hour, RtcWakeData.RTCWAKETIME.Minute, RtcWakeData.RTCWAKETIME.Second));
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] Current %d Year %d Month %d Day %d Hour %d Minute %d Second \n",Year4, Month, Day, Hour, Minute, Second ));
        
        //Single alarm    
//LEM_D20110627_UEFI2.1>>
        if(RtcWakeData.ALARM_Wake == 0){
            LEM_DEBUG (( DEBUG_VERBOSE , "  Single Event \n"));
#if EFI_SPECIFICATION_VERSION >= 0x2000A      
            Value = RtcWakeData.RTCWAKEDATE.Day;
            
            //if (RtcWakeData.RTCWAKEDATE.Year < Year4) {
            //    return;
            //} else if (RtcWakeData.RTCWAKEDATE.Year == Year4){ //J_20090904_005
            //    if (RtcWakeData.RTCWAKEDATE.Month < Month) {
            //        return;
            //    } else if (RtcWakeData.RTCWAKEDATE.Month == Month) { //J_20090904_005
			//		if (RtcWakeData.RTCWAKEDATE.Day < Day) {
            //            return;
            //        }
			//	}
			//}
            
            if(Lnv_os_mktime(Year4, Month, Day, Hour, Minute, Second, &TimeInSeconds))
                TimeInSeconds = 0;
            if(Lnv_os_mktime(RtcWakeData.RTCWAKEDATE.Year, RtcWakeData.RTCWAKEDATE.Month, RtcWakeData.RTCWAKEDATE.Day, RtcWakeData.RTCWAKETIME.Hour, RtcWakeData.RTCWAKETIME.Minute, RtcWakeData.RTCWAKETIME.Second, &WakeupTimeInSeconds))
                WakeupTimeInSeconds = 0;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  TimeInSeconds %x, WakeupTimeInSeconds %x \n" ,TimeInSeconds, WakeupTimeInSeconds ));
            
            //Time Invalid
            if( (TimeInSeconds == 0) || (WakeupTimeInSeconds == 0) )
                return;
            
            if(WakeupTimeInSeconds < TimeInSeconds) return;
            
#else
            Value = RtcWakeData.AlarmDay;
            if (RtcWakeData.AlarmYear < Year4) {
                return;
            } else if (RtcWakeData.AlarmYear == Year4){ //J_20090904_005
                if (RtcWakeData.AlarmMonth < Month) {
                    return;
                } else if (RtcWakeData.AlarmMonth == Month) { //J_20090904_005
					if (RtcWakeData.AlarmDay < Day) {
                        return;
                    }
				}
			}
#endif
            AlarmDay = Value;
        }
//LEM_D20110627_UEFI2.1<<		
        //dayly alarm
//LEM_D20110627_UEFI2.1>>		
//-        if(SetupData.ALARM_Wake == 1){
        if(RtcWakeData.ALARM_Wake == 1){
//LEM_D20110627_UEFI2.1<<		
           AlarmDay = 0; 
        }

        //weekly alarm
//LEM_D20110627_UEFI2.1>>			
//-        if(SetupData.ALARM_Wake == 2){
//-            Value = SetupData.AlarmWeek;
        if(RtcWakeData.ALARM_Wake == 2){
            Value = RtcWakeData.AlarmWeek;
//LEM_D20110627_UEFI2.1<<			
            AlarmDay = CalWeeklyAlarmDay(&CurrentTime,Value);
        }

        MemCpy(&AlarmTime,&CurrentTime,sizeof(EFI_TIME));
        //Set alarm day.
        SetSingleDay(AlarmDay);
        AlarmTime.Day = AlarmDay;    
        
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] Set RTC Event Enable \n"));
        
        //Set alarm time.
//LEM_D20110627_UEFI2.1>>			
#if EFI_SPECIFICATION_VERSION >= 0x2000A      
        AlarmTime.Second = RtcWakeData.RTCWAKETIME.Second;
        AlarmTime.Minute = RtcWakeData.RTCWAKETIME.Minute;
        AlarmTime.Hour = RtcWakeData.RTCWAKETIME.Hour;
#else
        AlarmTime.Second = RtcWakeData.AlarmSecond;
        AlarmTime.Minute = RtcWakeData.AlarmMinute;
        AlarmTime.Hour = RtcWakeData.AlarmHour;
#endif
//LEM_D20110627_UEFI2.1<<
//-        Status = pRS->SetWakeupTime(TRUE,&AlarmTime);
//-        if(EFI_ERROR(Status)) { 
//-            return;
//-        }
//----->>>	EIP364641   It cannot wake on alarm under DOS/Shell/Setup.
// Clear Alarm Flag
	    ReadRtcIndex(0xC);
//-----<<<	EIP364641   It cannot wake on alarm under DOS/Shell/Setup.
//York+ >>>
        WriteRtcIndex(RTC_ADDRESS_HOURS_ALARM, AlarmTime.Hour);
        WriteRtcIndex(RTC_ADDRESS_MINUTES_ALARM, AlarmTime.Minute);
        WriteRtcIndex(RTC_ADDRESS_SECONDS_ALARM, AlarmTime.Second);

        // Set Enable/Disable
        WriteRtcIndex(RTC_ADDRESS_REGISTER_B, 0x22);
//York+ <<<
        //Clear PMIO RTC event
        Value=IoRead8(PM_BASE_ADDRESS + 0x01);
        Value &= 0x04;
        IoWrite8(PM_BASE_ADDRESS+0x01, Value);

        //Set RTC Event Enable
        Value = IoRead8(PM_BASE_ADDRESS + 0x03);
        Value |= 0x04;
        IoWrite8(PM_BASE_ADDRESS+0x03, Value);
    }

    //-return;
}

VOID OEM_S1_Handler()
{
//OEM Can Add code Here.
}

VOID OEM_S3_Handler()
{
//OEM Can Add code Here.
}

VOID OEM_S4_Handler()
{
//OEM Can Add code Here.
//LEM_D20120612_JW_S4AddRTCFunction >>>
	RTCResumeInit();
//LEM_D20120612_JW_S4AddRTCFunction <<<
}

VOID OEM_S5_Handler()
{
    //RTC wake up function.
    RTCResumeInit();

//LEM_D20110221_PowerLoss01 >>>
//#ifdef PowerLossFun_SUPPORT
//#if (LenovoPKG_SUPPORT && PowerLossFun_SUPPORT)
//<<< LEM_D20110221_PowerLoss01
    //Set power loss flag.
    IoWrite8(0x72,CMOS_POWER_LOSS_FLAG); //J_20091112_047 ++ 
    IoWrite8(0x73,CMOS_POWER_LOSS_FLAG); //J_20091112_047 ++ 
//LEM_D20110221_PowerLoss01 >>>
//#endif
//#endif
//<<< LEM_D20110221_PowerLoss01
}

EFI_STATUS
SmmSxHandler    (
    IN EFI_HANDLE                   DispatchHandle,
//-    IN EFI_SMM_SX_DISPATCH_CONTEXT  *Context
    IN EFI_SMM_SX_REGISTER_CONTEXT  *Context
)
{
	EFI_STATUS              Status = EFI_SUCCESS;
	
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl) NvramControl->ShowBootTimeVariables(TRUE);
    
	switch(Context->Type){
    	case SxS1:
    		OEM_S1_Handler();
    		break;
    	case SxS3:
    		OEM_S3_Handler();
    		break;
	    case SxS4:
		    OEM_S4_Handler();
    		break;
    	case SxS5:
    		OEM_S5_Handler();
    		break;
        default :
            break;
	}
	
	if(NvramControl) NvramControl->ShowBootTimeVariables(FALSE);
    return	Status;
}

EFI_STATUS
PowerButtonActivated(
    IN EFI_HANDLE                               DispatchHandle,
//-    IN EFI_SMM_POWER_BUTTON_DISPATCH_CONTEXT    *DispatchContext
    IN EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT    *DispatchContext
    )
{
	EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   WarmResetFlag = 0;
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    if(NvramControl) NvramControl->ShowBootTimeVariables(TRUE);
       
    WarmResetFlag = 0; //clear flag 
    pRS->SetVariable(
        		    LEMWarmResetFlagVarName,
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    sizeof(UINT8),
                    &WarmResetFlag
                  );
    
    //RTC wake up function.
    RTCResumeInit();
    
//#if (LenovoPKG_SUPPORT && WakeUp_SUPPORT && PowerLossFun_SUPPORT)
    //Set power loss flag.
    IoWrite8(0x72,CMOS_POWER_LOSS_FLAG); //J_20091112_047 ++ 
    IoWrite8(0x73,CMOS_POWER_LOSS_FLAG); //J_20091112_047 ++
//#endif
    
    if(NvramControl) NvramControl->ShowBootTimeVariables(FALSE);
    return	Status;
}
 
/**
    Procedure:   InSmmFunction
    Description: This function is called from SMM during SMM registration.
    
    @param[in]EFI_HANDLE ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval 

**/
EFI_STATUS 
InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{

    EFI_STATUS      Status =EFI_SUCCESS;
    EFI_HANDLE      Handle;
    UINTN           Index;
//-    EFI_SMM_SX_DISPATCH_PROTOCOL    *pSxDispatch;
    EFI_SMM_SX_DISPATCH2_PROTOCOL    *pSxDispatch;
//-    EFI_SMM_SX_DISPATCH_CONTEXT     DispatchContext;
    EFI_SMM_SX_REGISTER_CONTEXT     DispatchContext;

//    EFI_SMM_POWER_BUTTON_DISPATCH2_PROTOCOL  *pPowerButton;
    EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT   PowerButtonContext = {EfiPowerButtonEntry};

    Status = InitAmiSmmLib( ImageHandle, SystemTable );

//-    Status = pBS->LocateProtocol(&gEfiSmmSxSmiDispatchProtocolGuid, NULL, &pSxDispatch);
    Status = pSmst->SmmLocateProtocol(&gEfiSmmSxDispatch2ProtocolGuid, NULL, &pSxDispatch);

    if (!EFI_ERROR(Status)) {
        for(Index=SxS1; Index<=SxS5; Index++) {
            if(Index == SxS2||Index == SxS3) continue;
            DispatchContext.Type = Index;
            DispatchContext.Phase = SxEntry;
            Status = pSxDispatch->Register(pSxDispatch, (EFI_SMM_HANDLER_ENTRY_POINT2)SmmSxHandler, &DispatchContext, &Handle);
        }
    }

    //register Powerbutton smi!!!
//    Status = pSmst->SmmLocateProtocol(
//        &gEfiSmmPowerButtonDispatch2ProtocolGuid,
//        NULL,
//        &pPowerButton
//    );

//    if (!EFI_ERROR(Status)) {
//        Status = pPowerButton->Register(
//                        pPowerButton,
//                        (EFI_SMM_HANDLER_ENTRY_POINT2)PowerButtonActivated,
//                        &PowerButtonContext,
//                        &Handle);
//    }

	return Status;
}


EFI_STATUS
WakeUpInDXE_EntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
)
{

    InitAmiLib(ImageHandle, SystemTable);
//LEM_D20120523_YS_NewWakeup >>>
    //RTC wake up function.
    //-RTCResumeInit();
//LEM_D20120523_YS_NewWakeup <<<
	return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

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
