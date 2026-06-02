//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 2001-2007, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//
// $Header: 
//
//******************************************************************************
// Revision History
// ----------------
// 
//
//******************************************************************************
// Module specific Includes
#include "Efi.h"
#include <DXE.h>
#include "token.h"
#include "hob.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <Protocol\ACPISupport.h>
#include <ACPI.h>
#include <Pci.h>
#include <OEMAcpiDriver.h>
#include <Library\PciLib.h>
#include <Protocol\PciIo.h>
#include <Sb.h>
#include <SetupVariable.h>

#define BRAM_INDX_BNK0_PORT              IT8738_BRAM_BANK0_BASE_ADDRESS
#define BRAM_DATA_BNK0_PORT              IT8738_BRAM_BANK0_BASE_ADDRESS + 1

#define BUFFER_SIGNATURE                 'PMDB'
//Extern the external function
//
EFI_STATUS LibGetDsdt(EFI_PHYSICAL_ADDRESS *DsdtAddr, EFI_ACPI_TABLE_VERSION Version);
EFI_STATUS UpdateAslNameObject(ACPI_HDR *PDsdt, UINT8 *ObjName, UINT64 Value);

UINT8          BrdId = 0xff;
static UINT8   ICEPerfMode = 0;
static UINT8   AfterPowerLoss = 0;
static UINT8   ICEThermalAlert = 0;
static UINT8   SideButtonControl = 0;
static UINT8   DpAutoDetect = 0;
UINT8          ChassisId = 0x1;			//EIP597020 [Lenovo][USI][M90a-2] Thermal trigger fan full on mode modification *

// <AMI_PHDR_START>
//-------------------------------------------------------------------------
//
// Procedure: GetCpuTdp
//
// Description: Get the TDP of the CPU from MSR 0x614
//
// Input:     None
//
// Output:    None
//
// Modified:  None
//
// Referrals: None
//
// Note:
//------------------------------------------------------------------------- 
// <AMI_PHDR_END> 
#define MSR_PACKAGE_POWER_SKU_UNIT                                    0x606
#define MSR_PACKAGE_POWER_SKU                                         0x614

UINT8 GetCpuTdp(VOID)
{
    UINT8  CpuTdp = 0;
    UINT8  PowerUnit;
    PowerUnit=(UINT8)(ReadMsr(MSR_PACKAGE_POWER_SKU_UNIT) & 0xf);    
    CpuTdp = (UINT8)((ReadMsr (MSR_PACKAGE_POWER_SKU) & 0x7fff) >> PowerUnit );
    
    return CpuTdp;
}

UINT32 ReadPci32 (
    IN UINT8        Bus, 
    IN UINT8        Dev,
    IN UINT8        Fun, 
    IN UINT16       Reg )
{
    if (Reg >= 0x100) {
        return MMIO_READ32(SB_PCIE_CFG_ADDRESS(Bus, Dev, Fun, Reg));
    } else {
        IoWrite32(0xcf8, \
                BIT31 | (Bus << 16) | (Dev << 11) | (Fun << 8) | (Reg & 0xfc));
        return IoRead32(0xcfc);
    }
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   InitParaBeforBoot
//
// Description: Set BIOS POST ending flag and detect vga card.
//              
// Input:
// Outpurt:
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS InitParaBeforBoot (
    IN EFI_EVENT        Event,
    IN VOID             *Context )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   PowerSts = 0;        
    UINTN                   DataSize = 0;
    UINT16                  Vid = 0,Data16=0;
    UINT8                   SecBusNum = 0,ClassCode = 0,PcieLanPresent=0;
    EFI_HANDLE              *Handle = NULL;
    UINTN                   Number=0, i=0;
    UINTN                   PciSeg, PciBus, PciDev, PciFunc;
    EFI_PCI_IO_PROTOCOL     *PciIo;
    UINT8                   ExternalVga = 0;
    UINT8                   PtfParamH = 0;    
    
    Status = pBS->LocateHandleBuffer(
            ByProtocol,&gEfiPciIoProtocolGuid, NULL, &Number, &Handle
    );
    if(EFI_ERROR(Status)) return Status;

    for(i=0; i<Number; i++)
    {
        Status=pBS->HandleProtocol(Handle[i],&gEfiPciIoProtocolGuid,&PciIo);
        if (EFI_ERROR(Status)) continue;
        Status = PciIo->GetLocation (PciIo, &PciSeg, &PciBus, &PciDev, &PciFunc);
        if(EFI_ERROR(Status))  continue;
        SecBusNum = READ_PCI8((UINT8)PciBus, (UINT8)PciDev, (UINT8)PciFunc, PCI_SBUS);
        if(SecBusNum == 0) continue;

        Data16 = READ_PCI16(SecBusNum, 0x00, 0x00, PCI_VID);
        if(Data16 == 0xFFFF) continue;

        ClassCode = READ_PCI8(SecBusNum, 0x00, 0x00, PCI_BCC); 
        if(ClassCode == PCI_CL_DISPLAY)
        {
            ExternalVga++;
        }
    }
    
    ITE_SIO_ENFG();
    PtfParamH = BRAM_Read_Data(0x08);
    PowerSts = BRAM_Read_Data(0x27);  
    if(ExternalVga)
    {
        ExternalVga--;
        PtfParamH |= (ExternalVga<<5);
    }
    PowerSts |= BIT5 ;               //BIOS POST end
    PowerSts |= BIT6 ;               //SCI ready
    PowerSts |= BIT7 ;               //System info updated
    BRAM_Write_Data(0x08, PtfParamH);
    BRAM_Write_Data(0x27, PowerSts);
    ITE_SIO_EXFG();
    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   PlatformParameter
//
// Description: Init SIO platform parameter registers.
//              
// Input:
// Outpurt:
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
void PlatformParameter(void)
{
    UINT8       		ChassisType = 0;
    UINT8			    PwrLimit = 0;
    UINT8       		PowerSts = 0;
    UINT8               ThermalOpt = 0;
    UINT8               ICEAlert = 0;
    UINT8       		TdpFlag = 0;
    UINT8       		IGDVGA = 0;
    UINT8       		SysId = 0xFF;
    UINT8       		BootMode;
    UINT8       		PtfParamH = 0;    
    UINT8       		PtfParamL = 0;  
    UINT8                   	BtnSts = 0;  
    
    //1.Platform parameter high 
    SysId = 0x04;
    //bit[3]=0  
    //bit[4] GPU
    BtnSts = BRAM_Read_Data(0x19); 
    
    if (ReadPci32(0, 2, 0, 0) != 0xffffffff) 
        IGDVGA = 0x1;
	    
    //bit[5-6] VGA card,implemented before boot to OS
    PtfParamH = SysId|(IGDVGA<<4);
    PwrLimit = GetCpuTdp();
    if (PwrLimit == 95) 
        TdpFlag=0;  
    else if (PwrLimit == 65 || PwrLimit == 45)
        TdpFlag=0x2; 
    else if (PwrLimit == 35)
        TdpFlag=0x3; 
		
    //Thermal option bit[4-5]
    if(ICEPerfMode == 1) {
        ThermalOpt=0x2;
    }
    else if(ICEPerfMode == 2) {
        ThermalOpt=0x1;
    }
    
    //ICE Alert funciton bit[6]
    if(ICEThermalAlert == 1){
	ICEAlert=0x1;
    }
    
    PtfParamL = TdpFlag|(ChassisId<<2)|(ThermalOpt<<4)|(ICEAlert<<6);
    
    //3.Power state
    //bit[0] S5-S0 flag,bit[3] S3-S0 flag,bit[4] S4-S0 flag
    BootMode = GetBootMode();
    if(BootMode == BOOT_ON_S3_RESUME)
        PowerSts|=BIT3;
    if(BootMode == BOOT_ON_S4_RESUME)
        PowerSts|=BIT4;   
    if((BootMode == BOOT_ON_S5_RESUME)||(BootMode == BOOT_WITH_FULL_CONFIGURATION))
        PowerSts|=BIT0;
    //bit[1-2] AC option 
    //note:default is 01,not 00
    
    if(AfterPowerLoss ==0) // Always ON
    {
        PowerSts |= BIT1;
        PowerSts |= BIT2;
    } 
    if(AfterPowerLoss ==0x1) // Always OFF
    {
        PowerSts |= BIT1;
        PowerSts &= (~BIT2);
    }
    if(AfterPowerLoss ==0x2) // Last state
    {
        PowerSts &= (~BIT1);
        PowerSts |= BIT2;
    }
    //bit[5] BIOS POST running flag
    //bit[6] SCI ready flag
    //bit[7] Info ready flag  
    
/*
    if(SideButtonControl == 0x0) 
        BtnSts |= BIT0;
    else
        BtnSts &= (~BIT0);
 

    if(DpAutoDetect == 0x1)
        BtnSts |= BIT1;
    else
        BtnSts &= (~BIT1);	
*/
    
    ITE_SIO_ENFG();
    BRAM_Write_Data(0x08, PtfParamH);
    BRAM_Write_Data(0x09, PtfParamL);
    BRAM_Write_Data(0x19, BtnSts); 
    BRAM_Write_Data(0x27, PowerSts);
    ITE_SIO_EXFG();

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   BIOS_ACPIDRIVER_ENTRY
//
// Description: Allocate the ACPI NVS Type 4 memory as DATA buffer.
//              
// Input:
// Outpurt:
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OemAcpiDriverEntry
(
   IN EFI_HANDLE           ImageHandle,
   IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_EVENT   			BeforeBootEvent;
    EFI_STATUS  			Status = EFI_SUCCESS;
    UINT32				    Data = 0;
    EFI_GUID    			SetupGuid = SETUP_GUID;
    UINTN       			SetupDataSize = sizeof(SETUP_DATA);
    UINTN                   PchSetupSize = sizeof(PCH_SETUP);
    SETUP_DATA  			SetupData;
    PCH_SETUP               PchSetup;
    ACPI_HDR                *PDsdt;
    EFI_PHYSICAL_ADDRESS    DsdtAddr; 
    VOID                    *TempBuff = NULL;
    UINTN                   *TempBuff1 = NULL;
    UINTN                   TempBufferSize=0;
    UINTN                   TempBufferSize1=0;
    
    InitAmiLib(ImageHandle, SystemTable);
    TRACE ((-1,"[OemAcpiDriver.c]OemAcpiDriverEntry.\n"));

    TempBufferSize = sizeof(BIOS_ACPI_DRIVER_STRUCTURE);
    
    Status = pBS->AllocatePool(EfiACPIMemoryNVS, TempBufferSize, &TempBuff);
    if(EFI_ERROR(Status)) return   Status; 
    
    Status = pBS->AllocatePool(EfiACPIMemoryNVS, TempBufferSize1, &TempBuff1);
    if(EFI_ERROR(Status)) return   Status; 
    
    MemSet(TempBuff,sizeof(BIOS_ACPI_DRIVER_STRUCTURE),0x00);
    MemSet(TempBuff1,sizeof(ACPI_DRIVER_THERMAL_STRUCTURE),0x00);
    ((BIOS_ACPI_DRIVER_STRUCTURE*)TempBuff)->SKSG = BUFFER_SIGNATURE;
    ((BIOS_ACPI_DRIVER_STRUCTURE*)TempBuff)->SKVR = 0x0001;
    ((BIOS_ACPI_DRIVER_STRUCTURE*)TempBuff)->SKLG = (UINT16)TempBufferSize;

    Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_NONE);
    if(EFI_ERROR(Status)) return  Status;
    
    PDsdt = (ACPI_HDR*)DsdtAddr;
    Data=(UINT32)TempBuff;
    Status = UpdateAslNameObject(PDsdt, "SKWB", Data); 
    PDsdt = (ACPI_HDR*)DsdtAddr;
    Status = UpdateAslNameObject(PDsdt, "THEM", (UINT64)TempBuff1); 
    PDsdt->Checksum=0;
    PDsdt->Checksum=ChsumTbl((UINT8*)PDsdt,PDsdt->Length);
    
    pRS->SetVariable( L"ThermalMemAddr", &gThermalMemGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS + EFI_VARIABLE_RUNTIME_ACCESS, sizeof(UINTN), &TempBuff1 );
    
    Status = pRS->GetVariable( L"Setup", &SetupGuid, NULL, &SetupDataSize, &SetupData);
    Status = pRS->GetVariable( L"PchSetup", &gPchSetupVariableGuid, NULL, &PchSetupSize, &PchSetup);

    if (!EFI_ERROR(Status)) {
	    AfterPowerLoss = PchSetup.StateAfterG3;
//	    ICEPerfMode = SetupData.IcePerformanceChoice;
	    ICEThermalAlert = SetupData.IceThermalAlert;
	    //-SideButtonControl = SetupData.SideButton;
	    //-DpAutoDetect = SetupData.DisplayPort;
	    PlatformParameter();
    }

    Status = CreateReadyToBootEvent( TPL_NOTIFY, InitParaBeforBoot, \
                                     NULL, &BeforeBootEvent );

    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 2001-2007, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
