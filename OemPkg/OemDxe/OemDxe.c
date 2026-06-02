
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
// $Header: $
//
// $Revision: $
//
// $Date: $
//*************************************************************************
// Revision History
// ----------------
// $Log: $
// 
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:        OemDxe.c
//
// Description: This file contains code for Chipset Reference Board Template
//              initialization in the DXE stage
//
//<AMI_FHDR_END>
//*************************************************************************

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <token.h>
#include <AmiDxeLib.h> 
#include <AmiCspLib.h> 
#include <Setup.h> 
#include <Protocol/PciIo.h>
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
#include <Sb.h>
#include <Pci.h>
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++

//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
#define BRAM_INDX_PORT               IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT               IT8638_BRAM_BASE_ADDRESS + 1
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER >>++
#include <SetupVariable.h>
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER <<++
//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
#include <Library/GpioLib.h>
#include <Library/PcdLib.h>
#include <Pins/GpioPinsVer2H.h>
//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. <<++
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
#include <Library/HobLib.h>
typedef struct _WLAN_DETECTED_HOB{
  EFI_HOB_GUID_TYPE     Header;
  UINT8                 WifiDetectedResult;                                                   
} WLAN_DETECTED_HOB;
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++

//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error.>>++
#include <Library/UefiLib.h>
#if SMBIOS_SUPPORT
#include <Protocol/SmbiosDynamicData.h> 
#include <Protocol/AmiSmbios.h>
#endif
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error.<<++
#include <Library/CpuPlatformLib.h> //EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below.++

// Produced Protocols

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
typedef struct {
    UINT16 PchVid;
    UINT16 PchDid;
} WIFI_DEVICE_ID;

WIFI_DEVICE_ID  WifiDeviceId[] = {
    { 0x8086, 0x06F0 },  //CML CNVi
    { 0x8086, 0x43F0 },  //TGL CNVi
    { 0x8086, 0x43F1 },  //TGL CNVi
    { 0x8086, 0x43F2 },  //TGL CNVi
    { 0x8086, 0x43F3 },  //TGL CNVi
    { 0x8086, 0x06BE },  //CML Wifi
    { 0x8086, 0x43BE }   //TGL Wifi
};

typedef struct {
    UINT8  Bus;
    UINT8  Dev;
    UINT8  Fun;
    UINT8  Reg;
} PCH_PCIE_BRIDGE;

PCH_PCIE_BRIDGE PchPcieBridge[] = {
    { SB_PCIERP00_BUS, SB_CNVI_WIFI_DEV, SB_CNVI_WIFI_FUN, PCI_VID},
    { SB_PCIERP00_BUS, SB_PCIERP00_DEV, SB_PCIERP00_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP01_DEV, SB_PCIERP01_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP02_DEV, SB_PCIERP02_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP03_DEV, SB_PCIERP03_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP04_DEV, SB_PCIERP04_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP05_DEV, SB_PCIERP05_FUN, PCI_VID },
    { SB_PCIERP00_BUS, SB_PCIERP06_DEV, SB_PCIERP06_FUN, PCI_VID }
};
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++


//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB >>*
	EFI_GUID  				gSetupGuid = SETUP_GUID;
	SETUP_DATA 				gSetupData; 
    UINTN                   gSetupDataSize = sizeof(SETUP_DATA);
    UINT32                  gSetupDataVariableAttribute;
//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB <<*
// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

// Struct Definition(s)
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
//EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. >>
//
// Always enable RTKWol in OemDxe, then disable RTKWol in OemSmi if LEMWakeOnLanS5 = 2.
//
#if Project_Type != 0 //EIP603746*
VOID InitRtkWol()
{
// OemDxeInit has got gSetupData in its entry point, we can use it here directly
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8 Data = 0;
    
    Data = BRAM_Read_Data(0x1A);
    
//    if(gSetupData.LEMWakeOnLanS5 != 2)   //0 : Primary  1: Automatic  2:Disable
//    {
        Data |= 0x01;  // Enable WOL
        IoOr8((ACPI_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_31_0), 0x04);  //Set GPD2 GPE0 enable
//    }
//    else
//    {
//        Data &= 0xFE;  // Disable WOL
//        IoAnd8((ACPI_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_31_0), 0xFB);  //Set GPD2 GPE0 disable
//    }
    
    BRAM_Write_Data(0x1A, Data);
}
#endif
//EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. <<
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<

//EIP565315 [USI][Lenovo-AIO][M90a2] Add Smart power on function >>++
//---------------------------------------------------------------------------
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   SmartPowerOnFunction
//
// Description: This function is the used to adjust EC BRAM data with Setup variable
//
// Input:       
//
// Output:      EFI_SUCCESS
//
// Notes:       This routine is called very early, prior to SBDXE and NBDXE.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID SmartPowerOnFunction() {
// OemDxeInit has got gSetupData in its entry point, we can use it here directly
    UINT8 BtnSts = 0;

    DEBUG((-1, "[OemDxe.c] SmartPowerOnFunction().\n"));

    ITE_SIO_ENFG();
    DEBUG((-1, "[OemDxe.c] SIO_ENFG().\n"));
    BtnSts = BRAM_Read_Data(0x18);
    DEBUG((-1, "[OemDxe.c] BRAM REAS().\n"));

    if (gSetupData.SmartPowerOn == 1) {
        BtnSts |= BIT0;
    } else {
        BtnSts &= (~BIT0);
    }

    BRAM_Write_Data(0x18, BtnSts);
    DEBUG((-1, "[OemDxe.c] BRAM_Write().\n"));
    ITE_SIO_EXFG();
    DEBUG((-1, "[OemDxe.c] SIO_EXFG.\n"));
}
//EIP565315 [USI][Lenovo-AIO][M90a2] Add Smart power on function <<++

//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
//----------------------------------------------------------------------------
// Procedure:   InitDeviceAutoDetectVariables
//
// Description: The function detects devices presence and save to SETUP_DATA.
//
// @param    None
//
// @retval   None
//----------------------------------------------------------------------------
VOID InitDeviceAutoDetectVariables(VOID)
{
// OemDxeInit has got gSetupData in its entry point, we can use it here directly
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32     CardReaderDetect = 0;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
    UINT32     SeriaPortDetect = 0;
    UINT32     TouchScreenDetect = 0;
    UINT32     CameraDetect = 0;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
//EIP573159[USI][Lenovo-AIO][M90a-2] Change AMD Graphic Card detect rule.>>++
    UINT32     GpuDetect = 0;
//EIP573159[USI][Lenovo-AIO][M90a-2] Change AMD Graphic Card detect rule.<<++
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER >>++
    UINT32   attr;
    UINTN    VariableSize = sizeof(CPU_SETUP);
    CPU_SETUP CpuSetup;
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER <<++
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>++
    UINT32   PchAttr;
    UINTN    PchVariableSize = sizeof(PCH_SETUP);
    PCH_SETUP PchSetup;
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<++
    
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
    UINT8   CpuType;
    UINTN   ResetRequired = 0;
    UINTN   ColdResetRequired = 0;		//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. ++
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. <<+
    
    //Carder detection.
    GpioGetInputValue(GPIO_VER2_H_GPP_E4, &CardReaderDetect);
    gSetupData.CardReaderDetect = CardReaderDetect ? 0 : 1;
    
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
    //Com Port[0] detection.
    GpioGetInputValue(GPIO_VER2_H_GPP_R19, &SeriaPortDetect);
    gSetupData.SeriaPortDetection[0] = SeriaPortDetect ? 0 : 1;
    
    //Wifi card detection.
    GpioGetInputValue(GPIO_VER2_H_GPP_E6, &TouchScreenDetect);
    gSetupData.TouchScreenDetect = TouchScreenDetect ? 0 : 1;
    
    //Camera detection.
    GpioGetInputValue(GPIO_VER2_H_GPP_E5, &CameraDetect);
    gSetupData.CameraDetect = CameraDetect ? 0 : 1;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
    
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
    CpuType  = (UINT8) IsCmlCpu ();
    if (gSetupData.CometlakeCpuPresent != CpuType){
        gSetupData.CometlakeCpuPresent = CpuType;      
        ResetRequired = 1;
    };
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. <<+
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>++
    Status = pRS->GetVariable(L"PchSetup",&gPchSetupVariableGuid, &PchAttr, &PchVariableSize, &PchSetup);

    if (gSetupData.NetworkWirelessLan == 1) {
//EIP612152    [Lenovo][USI][M90a-2] After Load F9 Key, "Wireless LAN PXE boot" still enabled with rebooting >>*         
       // if((PchSetup.PcieRootPortEn[6] != 1) || (gSetupData.WirelessLanPxeBoot != 1) || (PchSetup.CnviMode != 1)){
        if((PchSetup.PcieRootPortEn[6] != 1) || (PchSetup.CnviMode != 1)){
            PchSetup.PcieRootPortEn[6] = 1;
           // gSetupData.WirelessLanPxeBoot = 1;
            PchSetup.CnviMode = 1;         
            ColdResetRequired = 1;
//EIP612152    [Lenovo][USI][M90a-2] After Load F9 Key, "Wireless LAN PXE boot" still enabled with rebooting <<*             
        }
    } else {
        if((PchSetup.PcieRootPortEn[6] != 0) || (gSetupData.WirelessLanPxeBoot != 0) || (PchSetup.CnviMode != 0)){
            PchSetup.PcieRootPortEn[6] = 0;
            gSetupData.WirelessLanPxeBoot = 0;
            PchSetup.CnviMode = 0;         
            ColdResetRequired = 1;
        }
    }
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<++

//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
    if(gSetupData.TxtRestFlag == 1){
        gSetupData.TxtRestFlag = 0;
        ColdResetRequired = 1 ;
    }
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++

    
//EIP573159[USI][Lenovo-AIO][M90a-2] Change AMD Graphic Card detect rule.>>++
    //dGPU detection.
    GpioGetInputValue(GPIO_VER2_H_GPP_E0, &GpuDetect);
    if( gSetupData.GpuDetect != GpuDetect ){
    gSetupData.GpuDetect = GpuDetect ? 0 : 1;
    }else{ //gpu present status not sync, sync & reset 
        gSetupData.GpuDetect = GpuDetect ? 0 : 1;
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
//-        Status = pRS->SetVariable(L"Setup", &gSetupGuid, gSetupDataVariableAttribute, gSetupDataSize, &gSetupData);
//-        pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
        ResetRequired = 1;
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. <<+        
    }
//EIP573159[USI][Lenovo-AIO][M90a-2] Change AMD Graphic Card detect rule.<<++
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER >>++
    Status = pRS->GetVariable(L"CpuSetup",& gCpuSetupVariableGuid, &attr, &VariableSize, &CpuSetup);
    if( (CpuSetup.Txt == TRUE) && (gSetupData.TpmSupport != 1) ){
            gSetupData.TpmSupport = 1;
            Status = pRS->SetVariable(L"Setup", &gSetupGuid, gSetupDataVariableAttribute, gSetupDataSize, &gSetupData);
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
//-            pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
            ResetRequired = 1;
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. <<+
    }
//EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER <<++
    Status = pRS->SetVariable(L"Setup", &gSetupGuid, gSetupDataVariableAttribute, gSetupDataSize, &gSetupData);
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>++
    Status = pRS->SetVariable(L"PchSetup",&gPchSetupVariableGuid, PchAttr, PchVariableSize, &PchSetup);
    
    if(ColdResetRequired) pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);       
	//EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<++
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
    if(ResetRequired) pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);       
//EIP599568 [USI][Lenovo-AIO][M90a-2] CML_S CPU, C State Support will be limited to C7 or below. >>+
    return;
}
//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. <<++

//EIP577708>>++
//----------------------------------------------------------------------------
// Procedure:   UpdateUsb3Gen2HsioValue
//
// Description: The function set USB3.1 Gen2 RX CTLE as HW request.
//
// @param    None
//
// @retval   None
//----------------------------------------------------------------------------
VOID UpdateUsb3Gen2HsioValue(VOID)
{
    UINT32                  OrgReg;
    UINT32                  ModReg;
    UINT32                  MASK = ~(BIT16|BIT17|BIT18|BIT19|BIT20); //mask for USB3.2 Gen 2x1/2x2[20:16] 
    UINT8                   RegisterAddr=0x64; //Register Addr for RX_DWORD25
    UINT32                  TargetPortIdBase = 0xAB02; 
    UINT8                   TargetPortIdStep = 0x04;
    UINT32                  HSIO_TX_DWORD9;
    UINT32                  TargetPortId; 
    
        //USB3 Gen2 HSIO Port1
        TargetPortId = ((TargetPortIdBase|(TargetPortIdStep*0)) << 8 ); //[5:2] 
        HSIO_TX_DWORD9 = PCH_PCR_BASE_ADDRESS|TargetPortId|RegisterAddr;
        OrgReg = MmioRead32(HSIO_TX_DWORD9);
        ModReg =  OrgReg & MASK ; 
        ModReg |= (4 << 16); //HW request, set USB3.1 Gen2 RX CTLE to 0x6
        MmioWrite32(HSIO_TX_DWORD9,ModReg);
        //USB3 Gen2 HSIO Port2
        TargetPortId = ((TargetPortIdBase|(TargetPortIdStep*1)) << 8 ); //[5:2] 
        HSIO_TX_DWORD9 = PCH_PCR_BASE_ADDRESS|TargetPortId|RegisterAddr;
        OrgReg = MmioRead32(HSIO_TX_DWORD9);
        ModReg =  OrgReg & MASK ; 
        ModReg |= (4 << 16); //HW request, set USB3.1 Gen2 RX CTLE to 0x6
        MmioWrite32(HSIO_TX_DWORD9,ModReg);
    
    
      
}
//EIP577708<<++

//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
EFI_STATUS CheckWLANandSetAttributes()
{
    
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    gSetupGuid = SETUP_GUID;
    SETUP_DATA  gSetup;
    UINTN       VariableSize=sizeof(SETUP_DATA);
    UINT32      attr = 0;

    UINT8       Index, j=0;
    UINT8       PchBus;
    UINT8       PchDev;
    UINT8       PchFun;
    UINT16      DeviceID;
    //EIP600704 >>>
    UINT16      SubBus;  
    UINT16      SubBusVendorID; 
    UINT8       IsWirelessIntel = 1; 
    //EIP600704 <<<
    
    UINTN       PchPcieBridgeCount = sizeof(PchPcieBridge) / sizeof(PCH_PCIE_BRIDGE);
    UINTN       WifiType = sizeof(WifiDeviceId) / sizeof(WIFI_DEVICE_ID);
    
    Status = pRS->GetVariable(L"Setup",&gSetupGuid, &attr, &VariableSize, &gSetup);

    gSetup.WifiDetected = 0;
    
    for (Index = 0; Index < PchPcieBridgeCount; Index++) {
        PchBus = PchPcieBridge[Index].Bus;
        PchDev = PchPcieBridge[Index].Dev;
        PchFun = PchPcieBridge[Index].Fun;
        DeviceID = (READ_PCI16(PchBus, PchDev, PchFun, 2));

        if (DeviceID != 0xFFFF) {
            for (j=0; j < WifiType; j++) {
                if(DeviceID == WifiDeviceId[j].PchDid){
                    gSetup.WifiDetected = 1;

                    //EIP600704 >>>
                    SubBus = (READ_PCI16(PchBus, PchDev, PchFun, PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET));
                    SubBusVendorID = (READ_PCI16(SubBus, 0, 0, 0));
					
                    if (SubBusVendorID == 0x8086)
                        Status = pRS->SetVariable(
							        L"WirelessIntel",
                                    &gSetupGuid, 
                                    EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                                    EFI_VARIABLE_RUNTIME_ACCESS, 
                                    1, 
                                    &IsWirelessIntel
                                );
                    //EIP600704 <<<
                }
            }
        }
    }
        
    Status = pRS->SetVariable(L"Setup",&gSetupGuid, attr, VariableSize, &gSetup);
    
    return Status;
}
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. >>++
/**
        ***** Lenovo Module PORTING REQUIRED *****

    This function Creates L"ECRev1", L"ECRev2", "ECBuildID" and L"ECBuildDate"
	for Lenovo module to fill SMBIOS Type 0 Type 11, TYPE 140 EC related data.

    @param None

    @return None
**/
VOID CreateLemEcVariables()
{
    EFI_STATUS  Status;
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
    UINT32      Attribute = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    UINTN       VariableSize = sizeof(UINT8);
    UINT8       EcMinorVersion = 0, EcMajorVersion = 0;
    UINT8       *ECBuildID = NULL;
    char        ECSting[10];
    UINTN       ECBuildIDSize = 0,ECBuildDateSize = 0;
    EFI_TIME    ECBuildDate;
    UINT8       BoardId;
	
    EcMinorVersion = BRAM_Read_Data(0x10);  //00 ~ 99
    EcMajorVersion = BRAM_Read_Data(0x11);  //'A' ~ 'Z'
	
    Status = pRS->SetVariable (L"ECRev1",&gLenovoGlobalVariableGuid,Attribute,VariableSize,&EcMajorVersion); //'A' ~ 'Z'
    Status = pRS->SetVariable (L"ECRev2",&gLenovoGlobalVariableGuid,Attribute,VariableSize,&EcMinorVersion); //00 ~ 99
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++

    BoardId = OemGetBoardId();
    if (BoardId == 2 || BoardId == 4){ //M838
        Sprintf(ECSting, 
                "M3MCT%02d%c", 
                EcMinorVersion, EcMajorVersion);
    }else{ //M90a-2
        Sprintf(ECSting, 
                "M3LCT%02d%c", 
                EcMinorVersion, EcMajorVersion);
    }
	ECBuildID = ECSting;
    
    ECBuildDate.Year = 2000+ BRAM_Bank1_Read_Data(0x3A);
    ECBuildDate.Month = BRAM_Bank1_Read_Data(0x3B);;
    ECBuildDate.Day = BRAM_Bank1_Read_Data(0x3C);

    ECBuildIDSize = Strlen(ECBuildID);
    Status = pRS->SetVariable(L"ECBuildID", 
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                              EFI_VARIABLE_RUNTIME_ACCESS,
                              ECBuildIDSize,
                              ECBuildID); 
    if (EFI_ERROR(Status)){
          return;
    }
    
    ECBuildDateSize = sizeof(EFI_TIME);
    Status = pRS->SetVariable(L"ECBuildDate", 
                                 &gLenovoGlobalVariableGuid,
                                 EFI_VARIABLE_NON_VOLATILE | 
                                 EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                                 EFI_VARIABLE_RUNTIME_ACCESS,
                                 ECBuildDateSize,
                                 &ECBuildDate); 
    if (EFI_ERROR(Status)){
        return;
    }
}

/**
        ***** PORTING REQUIRED *****
        (if SMBIOS module is part of the project)

    This function provides system chassis information. SMBIOS
    Core uses these information to dynamically update SMBIOS
    Chassis Type 2.

    @param None

    @return EFI_STATUS \n
            Creates variable named "SmbiosBaseBoardVar" with Chassis information

    @remark Refer to BASE_BOARD_DATA in SmbiosDynamicData.h for structure\n
            information.

**/
#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
VOID
OemCreateBaseBoardDataForSMBios (
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

//-    SmbiosBaseBoardVar = NULL;      // Remove this line when porting this function
//----------------------------------------------------------------------------

    BASE_BOARD_DATA     BaseBoardInfo;
    UINTN               VarSize = 0;
    UINT32              Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    UINT8 				BoardId;

	char* OEMBoardName = NULL;
//EIP598473 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 Baseboard Product Name have error. >>*	
    /*
     * BoardID = 0 : M90a-2 GPU TPM computrace LI 31B817AA
     * BoardID = 1 : M90a-2 UMA TPM computrace LI 31BA17AA
     * BoardID = 2 : M848z  GPU  LC 32C117AA       
     * BoardID = 3 : M90a-2 GPU  LC 31B917AA
     * BoardID = 4 : M848z  UMA LC 32C217AA
     */	
	char* M90a2GPU_PlanarSSID = "31B8";
	char* M90a2UMA_PlanarSSID = "31BA";
	char* M838z2GPU_PlanarSSID = "32C1";
	char* M930z2GPU_PlanarSSID = "31B9";
	char* M838z2UMA_PlanarSSID = "31C2";
	

    char* BoardManufacturerName = "LENOVO";

    // Once Amide tool has modified Product string, don't update it.
    Status = pRS->GetVariable( L"DmiVar0200020500", //Smbios type 2, offset 0x05, Product
            &gAmiSmbiosNvramGuid, 
            &Attributes,      
            &VarSize,
            NULL);      
    if (Status != EFI_NOT_FOUND) return; // if exist(User updated), doesn't change Type 2 Product.

    BoardId = OemGetBoardId();
    
    switch (BoardId)
    {
    
        case 0:
            OEMBoardName = M90a2GPU_PlanarSSID;
            break;
        case 1:
            OEMBoardName = M90a2UMA_PlanarSSID;
            break;
        case 2:
            OEMBoardName = M838z2GPU_PlanarSSID;
            break;
        case 3:
            OEMBoardName = M930z2GPU_PlanarSSID;
            break;
        case 4:
            OEMBoardName = M838z2UMA_PlanarSSID;
            break; 
        default: // Others all belongs to M90a-2 GPU 
            OEMBoardName = M90a2GPU_PlanarSSID; //Avoid NULL string           
            break;            
    }
//EIP598473 [USI][Lenovo-AIO][M90a-2] M930z2 / M838z2 Baseboard Product Name have error. <<*    

/* The project no need to set BoardManufacturerName by Board ID.
    Status = pBS->AllocatePool(
                        EfiBootServicesData,
                        strlen(BoardManufacturerName),
                        &BaseBoardInfo.BoardManufacturer);

    strcpy(BaseBoardInfo.BoardManufacturer, BoardManufacturerName);
*/	

    Status = pBS->AllocatePool(
                        EfiBootServicesData,
                        strlen(OEMBoardName),
                        &BaseBoardInfo.BoardName);

    strcpy(BaseBoardInfo.BoardName, OEMBoardName);

    VarSize = sizeof(BASE_BOARD_DATA);

    Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
	
    Status = pRS->SetVariable(
            SMBIOS_BASEBOARD_DATA,
                        &gAmiSmbiosDynamicDataGuid,
                        Attributes,
                        VarSize,
                        &BaseBoardInfo);
    return;
}
#endif //if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
	

//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. <<++

//---------------------------------------------------------------------------
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemDxeInit
//
// Description: This function is the entry point for OemProject DXE driver.
//              This function initializes the OemProject in DXE phase.
//
// Input:       ImageHandle - Image handle
//              SystemTable - Pointer to the system table
//
// Output:      EFI_SUCCESS
//
// Notes:       This routine is called very early, prior to SBDXE and NBDXE.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
OemDxeInit (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS	Status = EFI_SUCCESS;
//    UINTN       SetupSize = sizeof(SETUP_DATA);
//    UINT32      VariableAttribute; 
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
#if defined(IT8638_SUPPORT) && (IT8638_SUPPORT != 0)
    UINT32      Attribute = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    UINTN       VariableSize = sizeof(UINT8);
    UINT8       EcMinorVersion = 0, EcMajorVersion = 0;
#endif 
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
    InitAmiLib(ImageHandle, SystemTable);

//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB >>++
    Status = pRS->GetVariable( L"Setup", 
            &gSetupGuid, 
            &gSetupDataVariableAttribute,      
            &gSetupDataSize,
            &gSetupData);      
//    if (EFI_ERROR(Status)) return; //Should never happen
//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB <<++

    UpdateUsb3Gen2HsioValue(); //EIP577708++
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
#if defined(IT8638_SUPPORT) && (IT8638_SUPPORT != 0)
	IoWrite8(BRAM_INDX_PORT, 0x11);
    EcMajorVersion = IoRead8(BRAM_DATA_PORT);
    Status = pRS->SetVariable (L"ECRev1",&gLenovoGlobalVariableGuid,Attribute,VariableSize,&EcMajorVersion);

    IoWrite8(BRAM_INDX_PORT, 0x10);
    EcMinorVersion = IoRead8(BRAM_DATA_PORT);
    Status = pRS->SetVariable (L"ECRev2",&gLenovoGlobalVariableGuid,Attribute,VariableSize,&EcMinorVersion);
#endif 
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++
    
    SmartPowerOnFunction();	//EIP565315 [USI][Lenovo-AIO][M90a2] Add Smart power on function +
    
    PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, 0x0);  //EIP579007 & EIP579011  [USI][Lenovo-AIO][M90a-2] Set SVP or SMP, input Ctrl+P and can't show BIOS password message box. & Set SVP & POP, input Ctrl+P and input POP into Mebx menu. 
    
//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting >>++
    InitDeviceAutoDetectVariables(); //EIP504649++
//EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting <<++

    CheckWLANandSetAttributes(); //EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM ++
    
//EIP603746 >>*
#if Project_Type != 0 //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4.
    if (2==gSetupData.OemBoardID || 4==gSetupData.OemBoardID) { // M838z
		InitRtkWol();
	}
#endif
//EIP603746 <<*

//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<
//    Status = pRS->GetVariable(L"Setup", &gSetupGuid, &VariableAttribute, &SetupSize, &SetupData);
//    if(!EFI_ERROR(Status)) {
//    }
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error.>>++
    CreateLemEcVariables();
#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
    OemCreateBaseBoardDataForSMBios();
#endif
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error.<<++
//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB >>++
    //if(gSetupData.CameraDetect == 1)
    //{
        if(gSetupData.CameraFwUpdateSupport == 1)
        {
            GpioSetOutputValue (GPIO_VER2_H_GPP_E7, 0); //Output Low to enable Camera FW update support
        }	 	  
    //}        
//EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB <<++
    return Status;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
