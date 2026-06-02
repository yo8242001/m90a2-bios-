//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  This file contains TopSwap Recovery hook

**/
#include <AmiPeiLib.h>
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#include <Token.h>
#include <Library/TimerLib.h>
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined HWTopSwapFromEC_SUPPORT && HWTopSwapFromEC_SUPPORT == 1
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

BOOLEAN ReadEcHardwareTopSwap()
{
    UINT8 Temp = 0, Mask = (BIT5 + BIT6);

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    Temp = Temp & Mask;
    if (Temp == Mask){ 
        return TRUE;    
    }else{ 
        return FALSE;
    }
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
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

BOOLEAN IsTopSwapOn(VOID);
/**
  This function returns handle of first boot device

  @retval TRUE       System is in recovery mode
  @retval FALSE      System is not in recovery mode

**/
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//LVIF_Files_Override_Selfhealing_Start
#if defined HWTopSwapFromEC_SUPPORT && HWTopSwapFromEC_SUPPORT == 1
BOOLEAN IsTopSwapRecovery(
    IN EFI_PEI_SERVICES **PeiServices
)
{

    if(IsTopSwapOn()) {
        //!!!!!! CHECK06 !!!!!!
        //Need Porting...
        //if check [6:5] == 11, return TRUE
        if (ReadEcHardwareTopSwap()){
            return TRUE;
        }else{
            ClearEcHardwareTopSwap();
            IoWrite8(0xCF9,0x0E);
        }            
        //else notice ec Set[6:5] = 00 and global reset.
    }
    
    return FALSE;

}
#else
//LVIF_Files_Override_Selfhealing_End
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

BOOLEAN IsTopSwapRecovery(
    IN EFI_PEI_SERVICES **PeiServices
)
{
    return (IsTopSwapOn());
}

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//LVIF_Files_Override_Selfhealing_Start
#endif
//LVIF_Files_Override_Selfhealing_End
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
