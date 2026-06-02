//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638HwmSetup.c
  This is related to individual HWM devices.
**/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Setup.h>
#include <SioSetup.h>
#include <It8638HwmElinkFile.h>

extern SIO_EXTERNAL_FUN HWM_EXTERNAL_FUN_LIST EndOfHwmExternalFunList;
SIO_EXTERNAL_FUN* It8638ExternalFunList[] = { HWM_EXTERNAL_FUN_LIST NULL };

/**
    Get the register value form HWM space register.

    @param  BankNo    Bank Number.
    @param  Register  Register value.
    @param  *Value    Data in the register.

**/
void
GetValueWithIO (
    IN UINT8 BankNo,
    IN UINT8 Register,
    OUT UINTN *Value
)
{

    // Enter Bank NO!
    IoWrite8(IT8638_HWM_INDEX_PORT, 0x4E); //Select Bank Register
    IoWrite8(IT8638_HWM_INDEX_PORT, ((IoRead8(IT8638_HWM_INDEX_PORT) & 0xF0) | BankNo));
    
    //Read the data from register
    IoWrite8(IT8638_HWM_INDEX_PORT, Register);
    *Value = IoRead8(IT8638_HWM_DATA_PORT);
    return;
}

/**
  Get the register value form HWM voltage space register.

  @param  Vol_Value         Voltage parameter.
  @param  Vol_Unit          Voltage lsb unit.
  @param  R_B               Divisor bigger resitor.
  @param  R_S               Divisor smaller resitor.

  @return The voltage value.
**/
UINTN VolDivisorCalculate (
    IN UINTN Vol_Value,
    IN UINTN Vol_Unit,
    IN UINTN R_B,
    IN UINTN R_S
)
{
    UINTN       OutBuffer=0;
    if((R_B != 0) && (R_S != 0)) { //it use resistor divisor
        OutBuffer = Vol_Value * Vol_Unit * (R_B + R_S)/R_S;
    } else { //it don't use resistor divisor
        OutBuffer = Vol_Value * Vol_Unit;
    }

    return OutBuffer;
}

/**
  Get the first system temperature value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateTemperature1(
    IN OUT HWM_DATA * Data
)
{
    UINTN      TData;

    Data->Token = STRING_TOKEN(STR_HWM1_SYSTEM_TEMP1_VALUE);
    Data->Type = TEMPERATURE;
    Data->OddPos = 0x00;
    
    GetValueWithIO(0x00, 0x29, &TData); // Bank0 Register 0x29.
    if(TData ==  0x80)
        Data->Value = 0x00;
    else
        Data->Value = (INT8)TData;

    return;
}

/**
  Get the second system temperature value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateTemperature2 (
    IN OUT HWM_DATA * Data
)
{
    UINTN       TData;

    Data->Token = STRING_TOKEN(STR_HWM1_SYSTEM_TEMP2_VALUE);
    Data->Type = TEMPERATURE;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x2A, &TData); // Bank0 Register 0x2A.
    if(TData ==  0x80)
        Data->Value = 0x00;
    else
        Data->Value = (INT8)TData;

    return;
}

/**
  Get the third system temperature value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateTemperature3 (
    IN OUT HWM_DATA * Data
)
{
    UINTN       TData;

    Data->Token = STRING_TOKEN(STR_HWM1_SYSTEM_TEMP3_VALUE);
    Data->Type = TEMPERATURE;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x2B, &TData); // Bank0 Register 0x2B.
    if(TData == 0x80)
        Data->Value = 0x00;
    else
        Data->Value = (INT8)TData;

    return;
}

/**
  Get the fourth system temperature value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateTemperature4 (
    IN OUT HWM_DATA * Data
)
{
    UINTN       TData;

    Data->Token = STRING_TOKEN(STR_HWM1_SYSTEM_TEMP4_VALUE);
    Data->Type = TEMPERATURE;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x2C, &TData); // Bank0 Register 0x2C.
    if(TData == 0x80)
        Data->Value = 0x00;
    else
        Data->Value = (INT8)TData;

    return;
}

/**
  Get the first FAN speed value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateFan1Speed (
    IN OUT HWM_DATA * Data
)
{
    UINTN       Speed;
    UINTN       Divisor = 2;
    UINTN       Count;

    Data->Token = STRING_TOKEN(STR_HWM1_FAN1_SPEED_VALUE);
    Data->Type = FAN_SPEED;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x18, &Speed); //  Register 0xA0
    Count = (UINT8)Speed << 8;
    GetValueWithIO(0x00, 0x0D, &Speed); //  Register 0xA1
    Count |= (UINT8) Speed;
    if( (Count == 0xFFFF) || (Count == 0x0FFF) || (Count  == 0 )) {
        Speed = 0;
    } else {
        Speed = (UINTN)1350000 / (Count * Divisor);
    }
    Data->Value = (UINT16)Speed;

    return;
}

/**
  Get the second FAN speed value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateFan2Speed (
    IN OUT HWM_DATA * Data
)
{
    UINTN       Speed;
    UINTN       Divisor = 2;
    UINTN       Count;

    Data->Token = STRING_TOKEN(STR_HWM1_FAN2_SPEED_VALUE);
    Data->Type = FAN_SPEED;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x19, &Speed); //  Register 0xA0
    Count = (UINT8)Speed << 8;
    GetValueWithIO(0x00, 0x0E, &Speed); //  Register 0xA1
    Count |= (UINT8) Speed;
    if( (Count == 0xFFFF) || (Count == 0x0FFF) || (Count  == 0 )) {
        Speed = 0;
    } else {
        Speed = (UINTN)1350000 / (Count * Divisor);
    }
    Data->Value = (UINT16)Speed;

    return;
}

/**
  Get the third FAN speed value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateFan3Speed (
    IN OUT HWM_DATA * Data
)
{
    UINTN       Speed;
    UINTN       Divisor = 2;
    UINTN       Count;

    Data->Token = STRING_TOKEN(STR_HWM1_FAN3_SPEED_VALUE);
    Data->Type = FAN_SPEED;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x1A, &Speed); //  Register 0xA0
    Count = (UINT8)Speed << 8;
    GetValueWithIO(0x00, 0x0F, &Speed); //  Register 0xA1
    Count |= (UINT8) Speed;
    if( (Count == 0xFFFF) || (Count == 0x0FFF) || (Count  == 0 )) {
        Speed = 0;
    } else {
        Speed = (UINTN)1350000 / (Count * Divisor);
    }
    Data->Value = (UINT16)Speed;

    return;
}

/**
  Get the fourth FAN speed value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateFan4Speed (
    IN OUT HWM_DATA * Data
)
{
    UINTN       Speed;
    UINTN       Divisor = 2;
    UINTN       Count;

    Data->Token = STRING_TOKEN(STR_HWM1_FAN4_SPEED_VALUE);
    Data->Type = FAN_SPEED;
    Data->OddPos = 0x00;

    GetValueWithIO(0x00, 0x81, &Speed); //  Register 0xA0
    Count = (UINT8)Speed << 8;
    GetValueWithIO(0x00, 0x80, &Speed); //  Register 0xA1
    Count |= (UINT8) Speed;
    if( (Count == 0xFFFF) || (Count == 0x0FFF) || (Count  == 0 )) {
        Speed = 0;
    } else {
        Speed = (UINTN)1350000 / (Count * Divisor);
    }
    Data->Value = (UINT16)Speed;

    return;
}

/**
  Get the VIN0 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin0Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_IT8638_HMM_VIN0_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x20, &VData) ; // Register 0x20
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);

    //pass to setup data which is UINT64 data
    Data->Value = (UINT16)VData;
    return;
}

/**
  Get the VIN1 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin1Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_HWM1_VIN1_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x21, &VData) ; // Register 0x21
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);

    Data->Value = (UINT16)VData;

    return;

}

/**
  Get the VIN2 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin2Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_HWM1_VIN2_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x22, &VData) ; // Register 0x22
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);
    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VIN3 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin3Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_HWM1_VIN3_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x23, &VData) ; // Register 0x23
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);
    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VIN4 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin4Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_HWM1_VIN4_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x24, &VData) ; // Register 0x24
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);
    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VIN5 voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVin5Voltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;
    UINTN       LsbUnit = 109;
    UINTN       RBig = 150;
    UINTN       RSmall = 10;

    Data->Token = STRING_TOKEN(STR_HWM1_VIN5_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    //OEM_TODO:Get value with HWM IO interface
    GetValueWithIO(0x00, 0x25, &VData) ; // Register 0x24
    //OEM_TODO:change RBig & RSmall Value according to your board
    //RBig=10;
    //RSmall=10;
    //calculate voltage value
    VData = VolDivisorCalculate (VData, LsbUnit, RBig, RSmall);
    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VSB3V voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVsb3vVoltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;

    Data->Token = STRING_TOKEN(STR_HWM1_VSB3V_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x27, &VData) ; // Register 0x27
    VData = VData * 109 * 2;
    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VCC3V voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVcc3vVoltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;

    Data->Token = STRING_TOKEN(STR_HWM1_VCC3V_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;

    GetValueWithIO(0x00, 0x26, &VData) ;  // Register 0x26
    VData = VData * 109 * 2;

    Data->Value = (UINT16)VData;

    return;
}

/**
  Get the VBAT voltage value in HWM space register and update to HII.

  @param  Data         data for HWM HII.
**/
void
GetAndUpdateVbatVoltage (
    IN OUT HWM_DATA * Data
)
{
    UINTN       VData;

    Data->Token = STRING_TOKEN(STR_HWM1_VBAT_VALUE);
    Data->Type = VOLTAGE;
    Data->OddPos = 0x04;
    
    GetValueWithIO(0x00, 0x28, &VData) ; // Register 0x28
    VData = VData * 109 * 2;
    Data->Value = (UINT16)VData;

    return;
}

/**
  Form Callback Function. Will be called every 100m Polling for data Updates.

  @param  HiiHandle              A handle that was previously registered in the HII Database.
  @param  Class                  Indicates the setup class.
  @param  SubClass               Indicates the setup subclass
  @param  Key                    Id of setup control.
**/
VOID It8638HwmCallBack(
    IN EFI_HII_HANDLE               HiiHandle,
    IN UINT16                       Class,
    IN UINT16                       SubClass,
    IN UINT16                       Key
)
{
    UINTN               Index;
    HWM_DATA            Data;
    CALLBACK_PARAMETERS *Callback = NULL;

    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return;

    for(Index = 0; It8638ExternalFunList[Index]; Index++) {
        It8638ExternalFunList[Index](&Data);
        HHMCommon(Data.Value, Data.Type, Data.Token, Data.OddPos, HiiHandle);
    }

    return;
}

