//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Library/TimerLib.h>

#define EC_OBF                          BIT0                    // Output buffer full
#define EC_IBF                          BIT1                    // Input buffer full

#ifndef EC_Selfhealing_Support_Version
#define EC_Selfhealing_Support_Version  0x10
#endif

UINT8 EcVersionRead()
{
    IoWrite8(0xA60,0x10);
    return IoRead8(0xA61);
}


UINT8 EcObFullRead2()
{
    UINT8 count = 0;//,i;

    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return 0x00;
    
    while(count < 400) //total 40ms
    {
        if (IoRead8(0x66) & EC_OBF) {
            return IoRead8(0x62);
        }
        count++;
        //for(i=0;i<3000;i++){};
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
        //for(i=0;i<3000;i++){};
        MicroSecondDelay(100);  //Delay 0.1ms
    }
}
void WriteEcData62(UINT8 bData)
{
    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return;
    EcIbFree2();
    IoWrite8(0x62, bData); //0x62
}

void WriteEcCommand66 (IN UINT8 bCmd)
{
    UINT8   cEcVer, minEcVer;
    minEcVer = EC_Selfhealing_Support_Version;
    cEcVer = EcVersionRead();
    if(cEcVer < minEcVer)return;
    EcIbFree2();
    IoWrite8(0x66, bCmd); //0x66
    EcIbFree2();
}

//Clear EC Selfhealing Flag Set[6:5] = 00
void ClearEcHardwareTopSwap()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    Temp = Temp & ~BIT5;
    Temp = Temp & ~BIT6;
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}
/**
  Clear EC Current BIOS state and clear hardware TopSwap state.

  @param void
  
  @retval void
**/
VOID ClearGppB14TriggerFlag()
{
    //!!!!!! CHECK05 !!!!!!
    //need Porting...
    //Notice EC Set[6:5] = 00
    ClearEcHardwareTopSwap();
    return;
}

