//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file HWTopSwapFromECPei.c
 *  Send command to EC - Enabel/Disable HW TopSwap WDT.
 */

#include <AmiPeiLib.h>
#include <Pei.h>
#include <Token.h>
#include <Protocol\ECCmdProtocol.h>//Lenovo_Innovation BIOS Selfhealing Support+
#include <Ppi/ReadOnlyVariable2.h>
#include <AmiPeiLib.h>
#include <Setup.h>
#include <Library/PciSegmentLib.h>
#include <Library/PeiServicesLib.h>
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

//WISAIO_Seon[Lenovo_SelfHealing_V2.6 - Send EC command]+s
//Notice EC Selfhealing Enabled (Default) Set[0] = 0
void NoticeEcSelfhealingEnabled()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp & ~BIT0);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC Selfhealing Disabled Set[0] = 1
void NoticeEcSelfhealingDisabled()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp | BIT0);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}
//WISAIO_Seon[Lenovo_SelfHealing_V2.6 - Send EC command]+e

//Notice EC Disarm WDT Set[2] = 0
void NoticeEcDisarmWdt()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp & ~BIT2);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
    
    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();
    
	//EIP533642 [USI][Lenovo-AIO][M90a][29A] Release BIOS V29A  >>++
	//EC BRAM 1C
    IoWrite8(0xA60,0x1C);
    IoWrite8(0xA61,0x01);
	//EIP533642 [USI][Lenovo-AIO][M90a][29A] Release BIOS V29A  <<++
}

void NoticeEcDisarmWdt_check()
{
    UINT8 Temp = 0,check = 1;
    UINTN loop = 0;
    
    while(check != 0){
        loop++;
        WriteEcCommand66(0xE5);
        Temp = EcObFullRead2();

        check = Temp & ~BIT2;
        check = check >> 2;
        
        WriteEcCommand66(0xE4);
        //Need to send 4 data, from low byte to high byte
        WriteEcData62 (Temp & ~BIT2);
        WriteEcData62 (0x3C);
        WriteEcData62 (0x00);
        WriteEcData62 (0x00);
        if(loop > 10)break;
    }
    
}

//Notice EC arm WDT set[2] = 1
void NoticeEcArmWdt()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 (Temp | BIT2);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC PEI Core Start Set[6:5] = 01
void NoticeEcPeiCoreStart()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 ((Temp & ~BIT6) | BIT5);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC DXE Core Start Set[6:5] = 10
void NoticeEcDxeCoreStart()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 ((Temp & ~BIT5) | BIT6);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC Successful completion/NOP Set[4:3] = 00
void NoticeEcSuccessfulCompletionNop()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 ((Temp & ~BIT3) & ~BIT4);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC Entry Debug Set[4:3] = 10
void NoticeEcEntryDebugMode()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 ((Temp & ~BIT3) | BIT4);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

//Notice EC Entry/Exit into/from setup mode Set[4:3] = 11
void NoticeEcEntrySetupMode()
{
    UINT8 Temp = 0;

    WriteEcCommand66(0xE5);
    Temp = EcObFullRead2();

    WriteEcCommand66(0xE4);
    //Need to send 4 data, from low byte to high byte
    WriteEcData62 ((Temp | BIT4) | BIT3);
    WriteEcData62 (0x3C);
    WriteEcData62 (0x00);
    WriteEcData62 (0x00);
}

EFI_STATUS 
EFIAPI 
PeiSetECWDT (
        IN EFI_PEI_SERVICES **PeiServices, 
        IN UINT8 CheckPoint
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      DelayCount = 0,i=0;
    
    //Follow Lenovo Selfhealing Spec 1.2.4
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable = NULL;
    UINTN                           VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA                      SetupData; 
    EFI_GUID                        gSetupGuid = SETUP_GUID;   
    //Follow Lenovo Selfhealing Spec 1.2.4

    ECFW_PEI_TRACE((-1,"TopSwap_SetECWDT Checkpoint = 0x%X\n",CheckPoint));
    //-----------------------------
    //HW_TopSwap Phase - PEI Entry
    //-----------------------------
    
    if(CheckPoint == 0x15){ 
        //Notice EC PEI Core Start
        ECFW_PEI_TRACE((-1,"Notice EC PEI Core Start\n")); //First Entry for BIOS_EC communication
        
        // Spec v1.2.4 Optimize BIOS flow chart
		//!!!!!! CHECK00 !!!!!!     
        //Need Porting...
        //Notice EC Disarm WDT Set[2] = 0
        NoticeEcDisarmWdt();	
        NoticeEcDisarmWdt_check();
        
	    //Get selfhealing item value in PEI phase, follow Lenovo Selfhealing Spec 1.2.4
        Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
      
        if(EFI_ERROR(Status)) return Status;

        Status = ReadOnlyVariable->GetVariable (
                                      ReadOnlyVariable,
                                      L"Setup",
                                      &gSetupGuid,
                                      NULL,
                                      &VariableSize,
                                      &SetupData
                                      );

        
        if(SetupData.LNVSelfHealing){ //If Lenovo Self-Healing support
            //Need Porting...
            //Notice EC Selfhealing Enabled Set[0] = 0 (Selfhealing Enabled)
			NoticeEcSelfhealingEnabled();
           
        }else{ //If Self-Healing not support
            //Need Porting...
            //Notice EC Selfhealing Disabled Set[0] = 1 (Selfhealing Disabled)
			NoticeEcSelfhealingDisabled();

        }
        
        

       // Spec v1.2.4 Optimize BIOS flow chart Start --->
	   /*
#if DEBUG_MODE == 1 //Check Debug Mode
        ECFW_PEI_TRACE((-1,"Stop WDT with DEBUG Mode()\n")); //Debug mode = 1, stop EC WDT
        
        //!!!!!! CHECK01 !!!!!! 
        //No need Porting...  
        //1.Notice EC Entry Debug Set[4:3] = 10
        //2.Notice EC Disarm WDT Set[2] = 0
        
#else
        ECFW_PEI_TRACE((-1,"Reset WDT Status()\n")); //Debug mode = 0, normal boot for first initialize
        
        //!!!!!! CHECK01 !!!!!! 
        //No need Porting...
        //1.Notice EC arm WDT set[2] = 1    
        //2.Set EC WDT Timer 30s [15:8] = 0x3C. (WDT Timer can adjust by project designed)  
        
#endif
      // Spec v1.2.4 Optimize BIOS flow chart Start <---
      */
    }
    
    //-----------------------------
    //HW_TopSwap Phase - PEI Special Case
    //-----------------------------
   
   // Spec v1.2.4 Optimize BIOS flow chart Start --->
   /*
    else if(CheckPoint == 0xF2){    //BBR special case        
        ECFW_PEI_TRACE((-1,"Stop WDT with Recovery Mode()\n"));
        
        //!!!!!! CHECK02 !!!!!!
        //No need Porting...
        //Notice EC Disarm WDT Set[2] = 0   
    }
    else if(CheckPoint == 0x55){    //Memory not function special case
        ECFW_PEI_TRACE((-1,"Stop WDT with Memory Error!\n"));
        
        //!!!!!! CHECK03 !!!!!!     
        //No need Porting...
        //Notice EC Disarm WDT Set[2] = 0  
    }

    //-----------------------------
    //HW_TopSwap Phase - DXE Entry
    //-----------------------------
    
    else if(CheckPoint == 0x4F){    //PEI_DXE_IPL_STARTED
        //Notice EC DXE Core Start
        ECFW_PEI_TRACE((-1,"Notice EC DXE Core Start!\n"));
        
        //!!!!!! CHECK04 !!!!!!
        //No need Porting...
        //Set[6:5] = 10                 
    }
	*/
    // Spec v1.2.4 Optimize BIOS flow chart Start <---
    
    return Status;
}

