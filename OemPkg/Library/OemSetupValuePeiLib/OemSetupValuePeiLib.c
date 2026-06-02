//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file AmiOemSetupValueHookPeiLibNull.c
    AmiOemSetupValueHookPeiLib library to update Setup Value during Pei.

**/

#include <Setup.h>
#include <Library/MultiPlatSupportLib.h>
#include <Library/DebugLib.h>
#include <Library/PchInfoLib.h>
#include <Library/PchSerialIoLib.h>
//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally >>++
#include <SetupVariable.h>
//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally <<++

//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
#include <AmiCspLib.h>
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below.>>++
#include <SetupVariable.h> 
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below.<<++
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
#include <Library/CmosAccessLib.h> 
#include <Library/ManufactureLib.h>
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++

#include <Library/CpuPlatformLib.h> //#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. ++
//EIP603746 >>*
#include <Library/GpioLib.h>
#include <Pins/GpioPinsVer2H.h>

static GPIO_INIT_CONFIG SET_GPD2_NATIVE[] =
{
//                          Pmode,                  GPI_IS,             GpioDir,        GPIOTxState,    RxEvCfg/GPIRoutConfig,     PadRstCfg,         Term,
    {GPIO_VER2_H_GPD2,   { GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //LANWAKE_R_N  
};
static GPIO_INIT_CONFIG SET_GPD2_GPI[] =
{
    {GPIO_VER2_H_GPD2,   { GpioPadModeGpio,    GpioHostOwnAcpi,  GpioDirInInv, GpioOutDefault, GpioIntLevel| GpioIntSci,            GpioPlatformReset, GpioTermNone  }}, //LANWAKE_R_N  for Realtek LAN
};
//EIP603746 <<*

/**
    Oem hook library to update Setup value during PreMem

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally >>++
extern EFI_GUID  gPchSetupVariableGuid;
//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally <<++
extern EFI_GUID  gSaSetupVariableGuid; //EIP571485 [USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS >>+

EFI_STATUS
EFIAPI
AmiOemUpdateSetupValuePreMem(
    VOID
)
{
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
    EFI_STATUS  Status;
    UINTN       VariableSize= sizeof(SETUP_DATA);
    UINT32      HobAttributes;
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. >> ++
    SA_SETUP    SaSetupDataPtrHob;
    UINTN       SaSetupVariableSize    = sizeof(SA_SETUP);
    UINT32      SaHobAttributes;
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. << ++
	
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        UINT32      PchHobAttributes;
        PCH_SETUP   PchDataPtrHob;
        UINTN       PchVariableSize= sizeof(PCH_SETUP);
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    Status = GetVariableFromHob(L"Setup", &EfiSetupGuid, &HobAttributes, &VariableSize, &SetupDataPtrHob);

    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        Status = GetVariableFromHob(L"PchSetup", &gPchSetupVariableGuid, &PchHobAttributes, &PchVariableSize, &PchDataPtrHob);
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
   
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. >> ++
    Status = GetVariableFromHob(L"SaSetup", &gSaSetupVariableGuid, &SaHobAttributes, &SaSetupVariableSize, &SaSetupDataPtrHob);
    if (EFI_ERROR(Status)) {
        return Status;
    }
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. << ++
    SetupDataPtrHob.OemBoardID = OemGetBoardId();    //EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu +
    //
    // Update Setup values
    //   
//    SetupDataPtrHob.PchScsSdCardEnabled = 0;
//    SetupDataPtrHob.PchScsEmmcEnabled = 0;
//    if(SetupDataPtrHob.AC_Support == 1) {
//        SetupDataPtrHob.StateAfterG3     = 1;
//    }
//    else {
//        SetupDataPtrHob.StateAfterG3     = 0;
//    }

    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    if (2 == SetupDataPtrHob.AC_Support)
    {
        PchDataPtrHob.StateAfterG3     = 0; // STR_S0_AFTER_G3_STRING, default to Power on
    }else {
        PchDataPtrHob.StateAfterG3     = SetupDataPtrHob.AC_Support;
    }
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. >> ++
    if (IsCmlCpu ()){
        SaSetupDataPtrHob.DdrFreqLimit   = 2667;
    }
    
    Status = SetVariableToHob(L"SaSetup", &gSaSetupVariableGuid, &SaHobAttributes, SaSetupVariableSize, &SaSetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
         return Status;
    }
//#EIP700519 [USI][Lenovo-AIO][M90a-2] CML CPU(6+2) + speed 2933 Memory, memory speed issue. << ++
    
    Status = SetVariableToHob(L"Setup", &EfiSetupGuid, &HobAttributes, VariableSize, &SetupDataPtrHob);

    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        Status = SetVariableToHob(L"PchSetup", &gPchSetupVariableGuid, &PchHobAttributes, PchVariableSize, &PchDataPtrHob);
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    return EFI_SUCCESS;
}

/**
    Ami Oem hook library to update Setup value during Pei

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateSetupValuePei(
    VOID
)
{
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>*	
//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally >>++
    PCH_SETUP   PchDataPtrHob; 
//EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS >>*	
    SA_SETUP    SaDataPtrHob;
    CPU_SETUP   CpuDataPtrHob;	
    EFI_STATUS  Status;
    UINTN       VariableSize= sizeof(SETUP_DATA),PchVariableSize= sizeof(PCH_SETUP),SaVariableSize= sizeof(SA_SETUP), CpuVariableSize = sizeof(CPU_SETUP);
    UINT32      HobAttributes,PchHobAttributes, SaHobAttributes, CpuHobAttributes;
//EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS <<*	
//    UINT32      RpIndex;
    UINT16      SpecialGPIO_Size;   //EIP603746+
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
    UINT8                   TxtStatus;
    UINT8                   NewTxtStatus;
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++
    
    Status = GetVariableFromHob(L"Setup", &EfiSetupGuid, &HobAttributes, &VariableSize, &SetupDataPtrHob);
    Status = GetVariableFromHob(L"PchSetup", &gPchSetupVariableGuid, &PchHobAttributes, &PchVariableSize, &PchDataPtrHob);
    Status = GetVariableFromHob(L"SaSetup", &gSaSetupVariableGuid, &SaHobAttributes, &SaVariableSize, &SaDataPtrHob); //EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS >>+
    Status = GetVariableFromHob(L"CpuSetup",& gCpuSetupVariableGuid, &CpuHobAttributes, &CpuVariableSize, &CpuDataPtrHob);

//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally <<++
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>*	
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
	
	//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
    if(SetupDataPtrHob.OemBoardID != OemGetBoardId() ){
        SetupDataPtrHob.OemBoardID = OemGetBoardId(); 
    }
	//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++
	
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. >>++
    if(PchDataPtrHob.DeepSxMode != SetupDataPtrHob.EnhancedPwrSaveMode){
        PchDataPtrHob.DeepSxMode = SetupDataPtrHob.EnhancedPwrSaveMode;
    }
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. <<++
    //EIP571841 [USI][Lenovo-AIO][M90a-2] Modify M90a-2_M838z-2 clock assignment>>++
	//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby >>--
//-	    if(SetupDataPtrHob.GpuDetect == 0 ){ //dGpu not exist, disable clock assignment
//-            PchDataPtrHob.PchPcieClockUsageOverride[0] = 2;
//-        }else{
//-            PchDataPtrHob.PchPcieClockUsageOverride[0] = 0;
//-		}
	//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby <<--
        PchDataPtrHob.PchPcieClockUsageOverride[1] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[2] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[3] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[5] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[8] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[9] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[10] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[11] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[12] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[13] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[14] = 2;
        PchDataPtrHob.PchPcieClockUsageOverride[15] = 2;
    //EIP571841[USI][Lenovo-AIO][M90a-2] Modify M90a-2_M838z-2 clock assignment<<++
    //
    // Override Setup policy here...
    //
	//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally >>++
//EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS >>+    
    SaDataPtrHob.DdrFreqLimit = 3200;
    SaDataPtrHob.SaGvHighGear2 = 1;
//EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS <<+
    SaDataPtrHob.SaGv = 0; //EIP588312 [USI][Lenovo-AIO][M90a2] SA-GV disable >>+
    //EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby >>*

    //EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below.>>++
    if(SetupDataPtrHob.CometlakeCpuPresent == 1)
    {
        if(CpuDataPtrHob.PkgCStateLimit > 5) // CML_S only support to C1C3C6C7
        {
            CpuDataPtrHob.PkgCStateLimit = 5;
            Status = SetVariableToHob(L"CpuSetup", &gCpuSetupVariableGuid, &CpuHobAttributes, CpuVariableSize, &CpuDataPtrHob);
        }
        SetupDataPtrHob.LowPowerS0Idle = 0; //CML_S + UMA disable "Modern standby"
    }
    //EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below.<<++
    
    //EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID >>*
    if((SetupDataPtrHob.OemBoardID == 1 || SetupDataPtrHob.OemBoardID == 4) && SetupDataPtrHob.LowPowerS0Idle == 1)
	{ //Disable un-used PEG PCie0 PCie3 Ports for Modern Standby
        SaDataPtrHob.PcieRootPortEn[0] = 0;
        SaDataPtrHob.PcieRootPortEn[3] = 0;
	}
	else // Alway disable Modern Standby for dGPU boards
	{
	    SetupDataPtrHob.LowPowerS0Idle =0;
	}
    //EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID <<	
	
//EIP564252 [USI][Lenovo-AIO][M90a2] [Modern standby]PEP checker error. >>
    if (SetupDataPtrHob.LowPowerS0Idle == 1) {
        PchDataPtrHob.PchPcieClockUsageOverride[0] = 0;
        SetupDataPtrHob.PepSataContraints = 3;
    } else {
		SetupDataPtrHob.PepSataContraints = 0;
	}
//EIP564252 [USI][Lenovo-AIO][M90a2] [Modern standby]PEP checker error. <<

    //EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>--
	//EIP601910 [USI][Lenovo-AIO][M90a-2] Add "ftpm auto provisiong issue for TXT" >>++
    //if(CheckMfgDone()){
    //    if ((SetupDataPtrHob.TxtSyncItem == 1) && (CpuDataPtrHob.Txt == 0) && (SetupDataPtrHob.TpmHWPresent == 3) ){
    //        CpuDataPtrHob.Txt = 1;
    //        SetupDataPtrHob.TxtSyncItem = 0;
    //        Status = SetVariableToHob(L"CpuSetup", &gCpuSetupVariableGuid, &CpuHobAttributes, CpuVariableSize, &CpuDataPtrHob);
    //    }
    //}else{
    //    SetupDataPtrHob.TxtSyncItem = 1;
    //}
    //EIP601910 [USI][Lenovo-AIO][M90a-2] Add "ftpm auto provisiong issue for TXT" <<++
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++

//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
    NewTxtStatus = TxtStatus = CmosRead8 (0x7A);            
    if (CpuDataPtrHob.Txt == 0) {
        DEBUG ((DEBUG_INFO, "UpdateCriticalSetupVariableData: Setting TXT to disabled.\n"));
        NewTxtStatus &= ~BIT4;
    } else {
        DEBUG ((DEBUG_INFO, "UpdateCriticalSetupVariableData: Setting TXT to enabled.\n"));
        NewTxtStatus |= BIT4;
    }
        
    //
    // Sync CMOS with new Txt Status
    //
    if (NewTxtStatus != TxtStatus) {
        CmosWrite8 (0x7A, NewTxtStatus);
        SetupDataPtrHob.TxtRestFlag = 1;
    }    
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++

    //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>++
    //
    // Update Setup values
    //
    if(!SetupDataPtrHob.UsbSupport)
    {        
        PchDataPtrHob.PchUsbPortDisable = 1 ;
        
        PchDataPtrHob.PchUsbHsPort[0] = 0;
        PchDataPtrHob.PchUsbHsPort[1] = 0;
        PchDataPtrHob.PchUsbHsPort[2] = 0;
        PchDataPtrHob.PchUsbHsPort[3] = 0;
        PchDataPtrHob.PchUsbHsPort[4] = 0;
        PchDataPtrHob.PchUsbHsPort[5] = 0;
        PchDataPtrHob.PchUsbHsPort[6] = 0;
        PchDataPtrHob.PchUsbSsPort[0] = 0;
        PchDataPtrHob.PchUsbSsPort[1] = 0;
        PchDataPtrHob.PchUsbSsPort[2] = 0;
        PchDataPtrHob.PchUsbSsPort[3] = 0;
        PchDataPtrHob.PchUsbSsPort[4] = 0;
        PchDataPtrHob.PchUsbSsPort[5] = 0;
        PchDataPtrHob.PchUsbSsPort[6] = 0;
    }
    else{
        PchDataPtrHob.PchUsbPortDisable = 1 ;

        if (SetupDataPtrHob.UsbSidePort == 0){
            PchDataPtrHob.PchUsbHsPort[0] = 0;
            PchDataPtrHob.PchUsbHsPort[1] = 0;
            PchDataPtrHob.PchUsbHsPort[2] = 0;
            PchDataPtrHob.PchUsbSsPort[0] = 0;
            PchDataPtrHob.PchUsbSsPort[1] = 0;
            PchDataPtrHob.PchUsbSsPort[2] = 0;
        }
        else{
		//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list >>*
            PchDataPtrHob.PchUsbHsPort[2] = SetupDataPtrHob.UsbPort[0];
            PchDataPtrHob.PchUsbHsPort[1] = SetupDataPtrHob.UsbPort[1];
            PchDataPtrHob.PchUsbHsPort[0] = SetupDataPtrHob.UsbPort[2];
            PchDataPtrHob.PchUsbSsPort[2] = SetupDataPtrHob.UsbPort[0];
            PchDataPtrHob.PchUsbSsPort[1] = SetupDataPtrHob.UsbPort[1];
            PchDataPtrHob.PchUsbSsPort[0] = SetupDataPtrHob.UsbPort[2];
		//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list <<*
        }
                    
        if (SetupDataPtrHob.UsbRearPort == 0){
            PchDataPtrHob.PchUsbHsPort[3] = 0;
            PchDataPtrHob.PchUsbHsPort[4] = 0;
            PchDataPtrHob.PchUsbHsPort[5] = 0;
            PchDataPtrHob.PchUsbHsPort[6] = 0;
            
            PchDataPtrHob.PchUsbSsPort[3] = 0;
            PchDataPtrHob.PchUsbSsPort[4] = 0;
            PchDataPtrHob.PchUsbSsPort[5] = 0;
            PchDataPtrHob.PchUsbSsPort[6] = 0;
        }               
        else{
            PchDataPtrHob.PchUsbHsPort[3] = SetupDataPtrHob.UsbPort[3];
            PchDataPtrHob.PchUsbHsPort[4] = SetupDataPtrHob.UsbPort[4];
            PchDataPtrHob.PchUsbHsPort[5] = SetupDataPtrHob.UsbPort[5];
            PchDataPtrHob.PchUsbHsPort[6] = SetupDataPtrHob.UsbPort[6];
            
            PchDataPtrHob.PchUsbSsPort[3] = SetupDataPtrHob.UsbPort[3];
            PchDataPtrHob.PchUsbSsPort[4] = SetupDataPtrHob.UsbPort[4];
            PchDataPtrHob.PchUsbSsPort[5] = SetupDataPtrHob.UsbPort[5];
            PchDataPtrHob.PchUsbSsPort[6] = SetupDataPtrHob.UsbPort[6];
        }
    }     
    PchDataPtrHob.PchUsbHsPort[7] = SetupDataPtrHob.IntegratedCamera;
    PchDataPtrHob.PchUsbHsPort[8] = SetupDataPtrHob.TouchScreen;
    PchDataPtrHob.PchUsbHsPort[9] = SetupDataPtrHob.CardReader;
    PchDataPtrHob.PchUsbHsPort[13] = SetupDataPtrHob.BlueTooth;
    //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<*
    
    Status = SetVariableToHob(L"Setup", &EfiSetupGuid, &HobAttributes, VariableSize, &SetupDataPtrHob);
    Status = SetVariableToHob(L"PchSetup", &gPchSetupVariableGuid, &PchHobAttributes, PchVariableSize, &PchDataPtrHob);
    Status = SetVariableToHob(L"SaSetup", &gSaSetupVariableGuid, &SaHobAttributes, SaVariableSize, &SaDataPtrHob); //EIP571485 	[USI][Lenovo-AIO][M90a-2] Release BIOS 05A-CodeBase 08 RMT Test BIOS >>+
	//EIP489827 [USI][Lenovo-AIO][M90a] M.2 Slot 2 work abnormally <<++
//EIP619954 [USI][Lenovo-AIO][M90a-2]M90a Gen 2 I219LM can't wake up from RTD3 >>*
//EIP603746 >>*
    
    if (2==SetupDataPtrHob.OemBoardID || 4==SetupDataPtrHob.OemBoardID) { // M838z
        //SpecialGPIO_Size = (UINT16)sizeof(SET_GPD2_NATIVE)/ sizeof(GPIO_INIT_CONFIG);
        //GpioConfigurePads(SpecialGPIO_Size, (GPIO_INIT_CONFIG *)SET_GPD2_NATIVE);
        SpecialGPIO_Size = (UINT16)sizeof(SET_GPD2_GPI)/ sizeof(GPIO_INIT_CONFIG);
        GpioConfigurePads(SpecialGPIO_Size, (GPIO_INIT_CONFIG *)SET_GPD2_GPI);
    } else {
        SpecialGPIO_Size = (UINT16)sizeof(SET_GPD2_NATIVE)/ sizeof(GPIO_INIT_CONFIG);
        GpioConfigurePads(SpecialGPIO_Size, (GPIO_INIT_CONFIG *)SET_GPD2_NATIVE);
        //SpecialGPIO_Size = (UINT16)sizeof(SET_GPD2_GPI)/ sizeof(GPIO_INIT_CONFIG);
        //GpioConfigurePads(SpecialGPIO_Size, (GPIO_INIT_CONFIG *)SET_GPD2_GPI);
    }    
//EIP603746 <<*
//EIP619954 [USI][Lenovo-AIO][M90a-2]M90a Gen 2 I219LM can't wake up from RTD3 <<*    
    return EFI_SUCCESS;;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
