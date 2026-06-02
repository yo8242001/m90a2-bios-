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
// $Header: \Lenovo\WakeupEvent\PowerLossFun\PowerLoss.c $
//
//******************************************************************************
// Revision History
// ----------------
//******************************************************************************

#include <EFI.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Token.h>
#include <ppi\CspLibPpi.h>
#include <ppi\ReadOnlyVariable.h>
#include <Ppi\EndOfPeiPhase.h>
#include <Setup.h>
#include <Library\LEMCSPLib.h>
#include "LEMWakeUp.h"
#include <Library\LEMCSPLib.h>
#include <Library/LnvTimeLib.h>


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

//EIP577567 [USI][Lenovo-AIO][M90a-2] Set Alarm, system can't auto wake up. >>
//#define LENOVO_POST_TIME_IN_SECONDS     7   //maximum post time
#define LENOVO_POST_TIME_IN_SECONDS     13   //maximum post time  //EIP577567 [USI][Lenovo-AIO][M90a-2] Set Alarm, system can't auto wake up. (Increase the checking time to ensure the function been workable.)
//EIP577567 [USI][Lenovo-AIO][M90a-2] Set Alarm, system can't auto wake up. <<

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
RTCSingleWakeUpPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
// Notify list that are installed
static EFI_PEI_NOTIFY_DESCRIPTOR RTCSingleWakeUpPeiNotify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        RTCSingleWakeUpPeiFunction
    }
};

//Only for 2 digit BCD.
//-UINT8 DecToBCD(UINT8 Dec)
UINT8 OEMDecToBCD(UINT8 Dec)
{
    UINT8 FirstDigit = Dec % 10;
    UINT8 SecondDigit = Dec / 10;

    return (SecondDigit << 4) + FirstDigit;
}

//Only for 2 digit BCD.
//-UINT8 DecToBCD(UINT8 Dec)
UINT8 OEMBCDToDec(UINT8 BCD)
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

    if (Index <= 9 || Index == ACPI_CENTURY_CMOS) Value = OEMBCDToDec(Value); //BCDToDec(Value);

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

    if (Index <= 9 || Index == ACPI_CENTURY_CMOS) Value = OEMDecToBCD(Value); //DecToBCD(Value);

    IoWrite8(0x71, Value);              //Write Register.
}

//VOID SBLib_Shutdown();
//LEM_D20110221_PowerLoss01 >>>
//-extern  EFI_GUID gEfiSetupGuid;
EFI_GUID gPeiRtcSetupGuid = SETUP_GUID;
//LEM_D20110221_PowerLoss01 <<<
 
/**
    Procedure:   RTCSingleWakeUpPeiFunction
    Description: PPI Notify
    
    @param[in]EFI_PEI_SERVICES          **PeiServices,
    @param[in]EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    @param[in]VOID                      *Ppi
    
    @retval EFI_STATUS
 
**/
EFI_STATUS 
RTCSingleWakeUpPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
){
	EFI_STATUS 	                    Status = EFI_SUCCESS;
    UINT8		                    Value,Day,Month,Year,Hour,Minute,Second;
    UINT16                          Year4;
//-LEM_D20110627_UEFI2.1 >>    SETUP_DATA                      pSetupData;
    UINTN                           VariableSize;
    EFI_PEI_READ_ONLY_VARIABLE_PPI	*ReadOnlyVariable;
//    EFI_GUID                        gEfiPeiReadOnlyVariablePpiGuid = EFI_PEI_READ_ONLY_VARIABLE_PPI_GUID;
    RTCWAKEUP_STATUS_HOB            *pHob;
    BOOLEAN                         RTCWakeUpStatus = FALSE;
    EFI_GUID                        guidHob = RTCWAKEUP_STATUS_HOB_GUID;
    VOID                            *FirstHob;
    UINT8     RegA;                      
    UINTN     timeout = 0;

//LEM_D20110627_UEFI2.1 >>
    RTC_WAKE_DATA                   RtcWakeData;
//LEM_D20110627_UEFI2.1 >>
//LEM_D20151209_FL_EIP247957 Start
    EFI_BOOT_MODE                   BootMode;
    long                            TimeInSeconds = 0, WakeupTimeInSeconds = 0;
    
    
    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    //Skip WakeUp function when BOOT_ON_FLASH_UPDATE/ BOOT_IN_RECOVERY_MODE
    if( !EFI_ERROR(Status) ) {
        if(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE||BootMode == BOOT_ON_S3_RESUME) return EFI_UNSUPPORTED;
    }
//LEM_D20151209_FL_EIP247957 End
    
    Status = (*PeiServices)->LocatePpi(
            PeiServices,
            &gEfiPeiReadOnlyVariablePpiGuid,
            0,
            NULL,
            &ReadOnlyVariable		
            );
    ASSERT_PEI_ERROR(PeiServices, Status);

//LEM_D20110627_UEFI2.1 >>
/*
    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVariable->GetVariable(
                PeiServices,
                L"Setup",
                &gPeiRtcSetupGuid,
                NULL,
                &VariableSize,
                &pSetupData
                );
*/
    VariableSize = sizeof(RTC_WAKE_DATA);
    Status = ReadOnlyVariable->PeiGetVariable(
                PeiServices,
                L"RtcWakeData",
                &gPeiRtcSetupGuid,
                NULL,
                &VariableSize,
                &RtcWakeData
                );
//LEM_D20110627_UEFI2.1 >>
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] get RtcWakeData variable %r \n",Status));
        return Status;
    }

  // Get Hob List
    //Get NVRAM HOB
	(*PeiServices)->GetHobList(PeiServices, &FirstHob);
	if (!FirstHob) ASSERT_PEI_ERROR(PeiServices,EFI_NOT_FOUND);

	//Find NVRAM HOB
	pHob = (RTCWAKEUP_STATUS_HOB*) FirstHob;
	while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_UEFI_CAPSULE, &pHob))) {
	    return Status;
    }
	
	pHob = (RTCWAKEUP_STATUS_HOB*) FirstHob;
	while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION,&pHob))) {
		if (guidcmp(&pHob->Header.Name, &guidHob)==0) {
            RTCWakeUpStatus = pHob->RTCWakeUpStatus;
            break;
        }
	}
    //If RTC Wake Up
    if (RTCWakeUpStatus == TRUE){
//LEM_D20110627_UEFI2.1 >>
//-       if(pSetupData.ALARM_Wake == 0){
        if(RtcWakeData.ALARM_Wake == 0){
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] is RTC Wake up & Single Event \n"));
//LEM_D20110627_UEFI2.1 >>
            //check UIP.
            do {
	            RegA = ReadRtcIndex(0xa);
                timeout++;
                if(timeout >= 0x0fffff){
                    break;
                }
            } while ( RegA & BIT7);
            
            Second  = ReadRtcIndex (RTC_ADDRESS_SECONDS);
            Minute  = ReadRtcIndex (RTC_ADDRESS_MINUTES);
            Hour    = ReadRtcIndex (RTC_ADDRESS_HOURS);
            
            //Check day.
            Day  =ReadRtcIndex(0x7);
            Month=ReadRtcIndex(0x8);
            Year =ReadRtcIndex(0x9);

            Value=ReadRtcIndex(ACPI_CENTURY_CMOS);  //get century
            Year4 = Value *100 +Year;
            
//LEM_D20110627_UEFI2.1 >>
/*
            if(pSetupData.AlarmYear == Year4 && \
                pSetupData.AlarmMonth == Month ){
                return ;          //yes go on
            }
*/
#if EFI_SPECIFICATION_VERSION >= 0x2000A            
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] RTC %d Year %d Month %d Day %d Hour %d Minute %d Second \n",RtcWakeData.RTCWAKEDATE.Year, RtcWakeData.RTCWAKEDATE.Month, RtcWakeData.RTCWAKEDATE.Day,
                    RtcWakeData.RTCWAKETIME.Hour, RtcWakeData.RTCWAKETIME.Minute, RtcWakeData.RTCWAKETIME.Second));
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] Current %d Year %d Month %d Day %d Hour %d Minute %d Second \n",Year4, Month, Day, Hour, Minute, Second ));
            
            if(Lnv_os_mktime(Year4, Month, Day, Hour, Minute, Second, &TimeInSeconds))
                TimeInSeconds = 0;
            if(Lnv_os_mktime(RtcWakeData.RTCWAKEDATE.Year, RtcWakeData.RTCWAKEDATE.Month, RtcWakeData.RTCWAKEDATE.Day, RtcWakeData.RTCWAKETIME.Hour, RtcWakeData.RTCWAKETIME.Minute, RtcWakeData.RTCWAKETIME.Second, &WakeupTimeInSeconds))
                WakeupTimeInSeconds = 0;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  TimeInSeconds %x, WakeupTimeInSeconds %x \n" ,TimeInSeconds, WakeupTimeInSeconds ));
            
            //Time Invalid
            if( (TimeInSeconds == 0) || (WakeupTimeInSeconds == 0) )
                return Status;
            
            if( ( TimeInSeconds >= WakeupTimeInSeconds ) && ( TimeInSeconds <= (WakeupTimeInSeconds + LENOVO_POST_TIME_IN_SECONDS) )) return Status;
            
            //if(RtcWakeData.RTCWAKEDATE.Year == Year4 && \
            //    RtcWakeData.RTCWAKEDATE.Month == Month ){
            //    return Status;          //yes go on
            //}
            
#else
            if(RtcWakeData.AlarmYear == Year4 && \
                RtcWakeData.AlarmMonth == Month ){
                return Status;          //yes go on
            }
#endif
//LEM_D20110627_UEFI2.1 >>

            ReadRtcIndex(0xc);

            LNVFixedDelay(1000 * 1000);  //delay 1s

            //Clear PMIO RTC event
            Value=IoRead8(PM_BASE_ADDRESS + 0x01);
            Value &= 0x04;
            IoWrite8(PM_BASE_ADDRESS+0x01, Value);

            //Set Alarm Enable
            Value = ReadRtcIndex(0xb);
            Value |= 0x20;
            WriteRtcIndex(0xb,Value);

            //Set RTC Event Enable
            Value = IoRead8(PM_BASE_ADDRESS + 0x03);
            Value |= 0x04;
            IoWrite8(PM_BASE_ADDRESS+0x03, Value);

            //S5  make system shut down
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo RTCWakeUp] system shut down \n"));
            LemSBLibShutDown();
        }
    }
	return Status;
}
 
/**
    Procedure:   RTCSingleWakeUpInit
    Description: PPI Notify
    
    @param[in]EFI_FFS_FILE_HEADER       *FfsHeader,
    @param[in]EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
RTCSingleWakeUpInit(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, RTCSingleWakeUpPeiNotify);
    
    return Status;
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


