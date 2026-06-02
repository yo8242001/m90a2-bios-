//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file OemPlatformPorting.c

**/
#include <OdometerMetrics.h>

//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
#include <Token.h>
#include <Library/TimerLib.h>
#include <Library/ManufactureLib.h>
#include <Library/IoLib.h>

//
// EC status register definitions
//
#define EC_OBF                          BIT0                    // Output buffer full
#define EC_IBF                          BIT1                    // Input buffer full

//
// EC command definitions
//
#define EC_READ_CMD                     0x80                    // EC read command
#define EC_WRITE_CMD                    0x81                    // EC write command

UINT8 EcObFullRead2()
{
    UINT8 count = 0;//,i;

    while(count < 400) //total 40ms
    {
        if (IoRead8(0x66) & EC_OBF) {
            return IoRead8(0x62);
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
    return IoRead8(0x62);
}

void EcIbFree2(void)
{
    UINT8 count = 0;//,i;
         
    while(count < 400) //total 40ms
    {
        if (!(IoRead8(0x66)& EC_IBF)){
            break;
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
}
void WriteEcData62(UINT8 bData)
{
    EcIbFree2();
    IoWrite8(0x62, bData); //0x62
}

void WriteEcCommand66 (IN UINT8 bCmd)
{
    EcIbFree2();
    IoWrite8(0x66, bCmd); //0x66
    EcIbFree2();
}

UINT8 EcSpaceRead8 (
    IN UINT8 Index
)
{
    /// 1. Enable EC write enable bit.
    WriteEcCommand66(EC_READ_CMD);
    /// 2. Set the Index.
    WriteEcData62(Index);
    /// 3. Get the Data.
    return EcObFullRead2();
}
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++

/**
  @internal
  
    OEM Porting function to read CPU Up time from EC

    @param S0Time
   
    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
OemPlatformGetS0Time(
    UINT32     *S0Time
)
{
    //CHECK01 Need Porting >>>
    //ThinkPad:Bios get the S0 time from EC,ODM should check the details with EC owner.
    //CHECK01 Need Porting <<<
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    UINT8   S0_0E,S0_0F,S0_0G,S0_0H;
    
    //return EFI_SUCCESS;
    //0xA Handle 00
    S0_0E=EcSpaceRead8(0x38);//LOW
    S0_0F=EcSpaceRead8(0x39);
    S0_0G=EcSpaceRead8(0x3A);
    S0_0H=EcSpaceRead8(0X3B);//HIGH
    
    *S0Time = (S0_0E +(S0_0F << 8)+(S0_0G << 16)+(S0_0H << 24)); 
   
    return (&S0Time == 0) ? EFI_NOT_FOUND : EFI_SUCCESS;
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
}

/**
  @internal
  
    OEM Porting function to read Vibration Shock events from EC

    @param VibrationShock
   
    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
OemPlatformGetVibrationShock(
    UINT32     *VibrationShock
)
{
    //CHECK02 Need Porting >>>
    //ThinkPad:Bios get the Vibration Shock events from EC,ODM should check the details with EC owner.
    //CHECK02 Need Porting <<<
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    return EFI_NOT_FOUND;
    //return EFI_SUCCESS;
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
}

/**
  @internal
  
    OEM Porting function to read Thermal Throttling events from EC

    @param ThermalThrottling
   
    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
OemPlatformGetThermalThrottlingEvents(
    UINT32     *ThermalThrottling
)
{
    //CHECK03 Need Porting >>>
    //ThinkPad:Bios get the Thermal Throttling events from EC,ODM should check the details with EC owner.
    //CHECK03 Need Porting <<<
    //return EFI_NOT_FOUND;
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    UINT8   T_0E,T_0F,T_0G,T_0H;
    //return EFI_SUCCESS;
    //0xA Handle 30
    T_0E=EcSpaceRead8(0x3C);//LOW
    T_0F=EcSpaceRead8(0x3D);
    T_0G=EcSpaceRead8(0x3E);
    T_0H=EcSpaceRead8(0x3F);//HIGH

    *ThermalThrottling = (T_0E +(T_0F << 8)+(T_0G << 16)+(T_0H << 24)); 

    return (&ThermalThrottling == 0) ? EFI_NOT_FOUND : EFI_SUCCESS;
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
}

/**
  @internal
  
    OEM Porting function to read Battery count from EC

    @param None
   
    @return UINT8 - Battery Count
       
  @endinternal
**/
UINT8
OemPlatformGetBatteryCount()
{
    //CHECK04 Need Porting >>>
    //ThinkPad:Bios get the Battery count from EC,ODM should check the details with EC owner.
    //CHECK04 Need Porting <<<
    return 0;
}

/**
  @internal
  
    OEM Porting function to read Battery Cycles from EC

    @param BatteryIndex
   
    @return UINT32 - Number of Battery Cycles
    
  @endinternal
**/
UINT32
OemPlatformGetBatteryCycles(
    UINT8      BatteryIndex
)
{
    //CHECK05 Need Porting >>>
    //ThinkPad:Bios get the Battery Cycles from EC,ODM should check the details with EC owner.
    //CHECK05 Need Porting <<<
    
    return 0;
}

/**
  @internal
  
    OEM Porting function to validate boot mode to install Odometer protocol

    @param BootMode
   
    @retval TRUE  - Install Odometer Protocol
    @retval FALSE - Skip installing Odometer Protocol
    
  @endinternal
**/
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>--
//BOOLEAN
//OemPlatformBootModeCheck(
//    EFI_BOOT_MODE   BootMode
//)
//{
    //CHECK06: Need Porting >>>
    //Thinkpad: Only supported boot mode such as maintenance utility boot and manufacturing mode
    //CHECK06: Need Porting <<<
    //check mfgdone
//    if(CheckMfgDone())
//    {
//        return FALSE;	
//    }
//    else
//    {
//        return TRUE;
//    }
//}
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<--
/**
  @internal
  
    OEM Porting function to Reset/Lock Odometer Metrics

    @param LockMetrics  - if TRUE, locks Odometer Metrics
                        - if FALSE, resets Odometer Metrics
   
    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
OemPlatformResetLockMetrics(
    BOOLEAN  LockMetrics
)
{
    //CHECK07: Need Porting >>>
    //Thinkpad: Send odometer metrics reset/lock command to EC by SMBUS.
    //SMB_PRTCL: Write Block
    //SMB_CMD: 0x20
    //SMB_DATA[0]: 0x4F
    //SMB_DATA[1]: 0x64
    //SMB_DATA[2]: 0x43
    //SMB_DATA[3]: 0x6C
    //SMB_DATA[4..7]: 0x00 = Reset Odometer information, other than 0x00 = Lock Odometer reset feature
    //CHECK07: Need Porting <<<
    //return EFI_UNSUPPORTED;
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    //return EFI_SUCCESS;
    if(LockMetrics){
        if(CheckMfgDone()){
            WriteEcCommand66(0xAE); //Lock command
        }
    }
    else{
        WriteEcCommand66(0xAD);   //Reset command
    }
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
    return EFI_SUCCESS;
}
