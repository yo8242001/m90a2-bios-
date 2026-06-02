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
// Name:        OemPei.c
//
// Description: This file contains code for Oem Reference Board
//              Template initialization in the PEI stage
//
//<AMI_FHDR_END>
//*************************************************************************

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <PiPei.h>
#include <Library/PciLib.h>

#include <Token.h>
#include <AmiPeiLib.h> 
#include <AmiCspLib.h> 
#include <Setup.h> 
#include <ppi\NBPPI.h>
#include <ppi\SBPPI.h>
#include <Pei.h>
#include <Token.h>
#include <AmiLib.h>
#include <Protocol\AmiSio.h>
#include <AmiCspLib.h>
#include <Ppi/AmiReadyToLoadDxeCore.h>

#include <Ppi\EndOfPeiPhase.h>
#include <Ppi\ReadOnlyVariable2.h>
#include <AmiSbGpio.h>
#include <Library/PchInfoLib.h>
#include <Library/GpioNativeLib.h>

#include <Library\AmiSioPeiLib.h> //EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. +
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
#include <Library/PeiServicesLib.h>
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control <+
#include <Sb.h>			
#include <Library\GpioLib.h>	

#include <Library/HobLib.h> //EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM ++

extern   EFI_GUID gPeiResetPpiGuid;
UINT8    BoardID;

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
typedef struct _AMI_SB_PCI_DEVICES_TABLE_STRUCT {
    UINT64                      PciAddr;
    UINT8                       PciSidReg;
} AMI_SB_PCI_DEVICES_TABLE_STRUCT;

AMI_SB_PCI_DEVICES_TABLE_STRUCT PchRootPortTable[] = {
                                                     /*Need OEM porting by HW design*/
                                                     SB_PCIERP06_MMIO_BUS_DEV_FUN,   R_SB_PCIE_SVID, };

typedef struct _WLAN_DETECTED_HOB{
  EFI_HOB_GUID_TYPE     Header;
  UINT8                 WifiDetectedResult;                                                   
} WLAN_DETECTED_HOB;
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++

//EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. >>++
#ifdef IT8638_SUPPORT
#define BRAM_INDX_PORT               IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT               IT8638_BRAM_BASE_ADDRESS + 1

#define EC_INDX_PORT                 IT8638_CONFIG_INDEX
#define EC_DATA_PORT                 IT8638_CONFIG_INDEX + 1
#endif

EFI_STATUS OemPeiSBIODecodeNotify(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
);

#ifdef IT8638_SUPPORT
EFI_STATUS OemEarlySBGPIOCheck(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
);
#endif

#ifdef IT8638_SUPPORT
static EFI_PEI_NOTIFY_DESCRIPTOR  mOEMSiInitNotifyList[] = {
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gPeiResetPpiGuid,
        OemEarlySBGPIOCheck
    }
};
#endif

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
EFI_STATUS OemBootModeFlagPeiFunction(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
);

static EFI_PEI_NOTIFY_DESCRIPTOR mOEMBootModePeiNotifyList[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        OemBootModeFlagPeiFunction
    }
};
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   EC_Write_Data
//
// Description: This function is for writing EC Data
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#ifdef IT8638_SUPPORT
VOID EWData(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo,
    UINT8 offset, 
    UINT8 data)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, EC_INDX_PORT, offset);
    CpuIo->IoWrite8(PeiServices, CpuIo, EC_DATA_PORT, data);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   EC_Read_Data
//
// Description: This function is for reading EC Data
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID ERData(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo,
    UINT8 offset, 
    OUT UINT8 *Value)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, EC_INDX_PORT, offset);
    *Value = CpuIo->IoRead8(PeiServices, CpuIo, EC_DATA_PORT);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   BRAM_Write_Data
//
// Description: This function is for writing BRAM(LDN:10) Data
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID BWData(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo,
    UINT8 offset, 
    UINT8 data)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, BRAM_INDX_PORT, offset);
    CpuIo->IoWrite8(PeiServices, CpuIo, BRAM_DATA_PORT, data);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   BRAM_Read_Data
//
// Description: This function is for reading BRAM(LDN:10) Data
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID BRData(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo,
    UINT8 offset, 
    OUT UINT8 *Value)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, BRAM_INDX_PORT, offset);
    *Value = CpuIo->IoRead8(PeiServices, CpuIo, BRAM_DATA_PORT);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   ITE_SIO_ENFG
//
// Description: This function is for enter configuration mode
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID SIO_ENFG(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x87);
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x01);
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x55);
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x55);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   ITE_SIO_EXFG
//
// Description: This function is for exit configuration mode
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID SIO_EXFG(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI  *CpuIo)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x02);
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_DATA,0x02);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   ITE_SIO_SLDN
//
// Description: This function is for select the SIO LDN
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID SIO_SLDN(
    IN EFI_PEI_SERVICES    **PeiServices,
    IN  EFI_PEI_CPU_IO_PPI  *CpuIo,
    IN  UINT8 LDN)
{
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_INDEX,0x07);
    CpuIo->IoWrite8(PeiServices, CpuIo, IT8638_CONFIG_DATA,LDN);
}
#endif
//EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. <<++

EFI_STATUS OemPeiSBIODecodeNotify(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
);

static EFI_PEI_NOTIFY_DESCRIPTOR mOEMIODecodeNotifyList[] = 
{
    {
        (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
        &gAmiPeiSbInitPolicyGuid,
        OemPeiSBIODecodeNotify
    }
};
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+

EFI_STATUS OemEndOfPeiFunction( 
   IN EFI_PEI_SERVICES **PeiServices,
   IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
   IN VOID *NullPpi
);

static EFI_PEI_NOTIFY_DESCRIPTOR mOEMEndOfPeiNotifyList[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid, 
        OemEndOfPeiFunction
    }
};
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control <+
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemPeiSBIODecodeNotify
//
// Description: This function is for decode Com Port resource
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS OemPeiSBIODecodeNotify(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_PEI_CPU_IO_PPI          *CpuIo;
    CpuIo = (*PeiServices)->CpuIo;
    DEBUG((DEBUG_INFO, "[OemPei] OemPeiSBIODecodeNotify\n")); 
    return Status;
}

//EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. >>++
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemEarlySBGPIOCheck
//
// Description: This function is early checking GPIO status
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#ifdef IT8638_SUPPORT
EFI_STATUS OemEarlySBGPIOCheck(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *NullPpi
)
{
    EFI_STATUS              Status = EFI_SUCCESS; 

    //UINT32                  Data32;
    UINT8                   ColorPara = 0;    
    UINT8                   Buffer8 = 0;
    EFI_PEI_CPU_IO_PPI      *CpuIo;
    
    CpuIo = (*PeiServices)->CpuIo;
    
    PEI_TRACE((-1,PeiServices, "OemEarlySBGPIOCheck\n"));
    
    SIO_ENFG(PeiServices, CpuIo); 
    SIO_SLDN(PeiServices, CpuIo, IT8638_LDN_BRAM); 

    ERData(PeiServices, CpuIo, 0xF3, &Buffer8);
    
    EWData(PeiServices, CpuIo, 0xF3, 0x21);
    ERData(PeiServices, CpuIo, 0xF3, &Buffer8);
    
    EWData(PeiServices, CpuIo, 0xF4, 0x21);
    ERData(PeiServices, CpuIo, 0xF4, &Buffer8);
        
    BRData(PeiServices, CpuIo, 0x19, &ColorPara);

    ColorPara |= (BIT2 | BIT3);
          
    BWData(PeiServices, CpuIo, 0x19, ColorPara);
    SIO_SLDN(PeiServices, CpuIo, IT8638_LDN_GPIO);
    
    ERData(PeiServices, CpuIo, 0x25, &Buffer8);
    Buffer8 |= BIT5;
    EWData(PeiServices, CpuIo, 0x25, Buffer8);
    
    ERData(PeiServices, CpuIo, 0x2C, &Buffer8);
    Buffer8 &= ~BIT2;
    EWData(PeiServices, CpuIo, 0x2C, Buffer8);
    
    EWData(PeiServices, CpuIo, 0xF0, 0x02);
    EWData(PeiServices, CpuIo, 0xF1, 0x40);
    EWData(PeiServices, CpuIo, 0xF4, 0x0D);
    SIO_EXFG(PeiServices, CpuIo);
    return EFI_SUCCESS;
}
#endif
//EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. <<++
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
EFI_STATUS RestoreThermalPolicyInPei(IN CONST EFI_PEI_SERVICES **PeiServices)
{
    EFI_STATUS                      Status              =   EFI_SUCCESS;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable   =   NULL;
    UINTN                           VariableSize        =   sizeof(SETUP_DATA);
    SETUP_DATA                      SetupData; 
    EFI_GUID                        gSetupGuid          =   SETUP_GUID;
    EFI_PEI_CPU_IO_PPI              *CpuIo;
    UINT8                           SmartFan            =   0;
    
    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    if(EFI_ERROR(Status)) return Status;

    Status = ReadOnlyVariable->GetVariable(ReadOnlyVariable, L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData);
    if(EFI_ERROR(Status)) return Status;
    
    CpuIo = (*PeiServices)->CpuIo;
    //Enter EC configure mode
    SIO_ENFG(PeiServices, CpuIo); //EIP583413*
 
/*
        Best Performance for BRAM bank0 offset 0x0E value -> 1.
        Best Experience  for BRAM bank0 offset 0x0E value -> 2.
        Full Speed       for BRAM bank0 offset 0x0E value -> 5.
*/
    if(SetupData.IcePerfMode == 0)
    {
        BWData(PeiServices, CpuIo, 0x0E, 0x01);
    }
    else if(SetupData.IcePerfMode == 1)
    {
        BWData(PeiServices, CpuIo, 0x0E, 0x02);
    }
    else 
    {
        BWData(PeiServices, CpuIo, 0x0E, 0x05);
    }
  
/*
        Smart Fan for BRAM bank0 offset 0x0F BIT0 value -> 1 to Enable.
        Smart Fan for BRAM bank0 offset 0x0F BIT0 value -> 0 to Disable.
*/    
    
    BRData(PeiServices, CpuIo, 0x0F, &SmartFan);
    SmartFan |= BIT0;
    BWData(PeiServices, CpuIo, 0x0F, SmartFan);
    
    // Exit EC configure mode
    SIO_EXFG(PeiServices, CpuIo); //EIP583413*
    
    return Status;
}
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control <+

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemBootModeFlagPeiFunction
//
// Description: This function is early set the wifi register
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS 
OemBootModeFlagPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                      *Ppi
){
    EFI_STATUS             Status = EFI_SUCCESS;     
    EFI_PEI_CPU_IO_PPI     *CpuIo;
    CpuIo = (*PeiServices)->CpuIo;
    
    SIO_ENFG(PeiServices, CpuIo); 
    SIO_SLDN(PeiServices, CpuIo, IT8638_LDN_ENV);

    EWData(PeiServices, CpuIo, 0xF0, 0x80);
    EWData(PeiServices, CpuIo, 0xF1, 0x00);
    EWData(PeiServices, CpuIo, 0xF2, 0x00);
    EWData(PeiServices, CpuIo, 0xF3, 0x00);
    EWData(PeiServices, CpuIo, 0xF4, 0x60);
    EWData(PeiServices, CpuIo, 0xF5, 0x00);
    EWData(PeiServices, CpuIo, 0xFA, 0x00);
    EWData(PeiServices, CpuIo, 0xFB, 0x00);
    
    SIO_EXFG(PeiServices, CpuIo);
    
    return Status;
}
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemEndOfPeiFunction
//
// Description: End of Pei Function
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS OemEndOfPeiFunction( IN EFI_PEI_SERVICES **PeiServices,
        IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
        IN VOID *Ppi)
{

    EFI_STATUS Status = EFI_SUCCESS;
    RestoreThermalPolicyInPei(PeiServices);
    return Status;
}

//EIP489896 [USI][Lenovo-AIO][M90a] EC can't onboard flash >>++
void LPC_6266_686C_En(){
    
    EFI_STATUS  Status = EFI_SUCCESS;
    //62/66
    UINT32 MC_LPC_EN = -1;
    MC_LPC_EN = PciRead16(PCI_LIB_ADDRESS(0,0x1f,0,0x82));
    MC_LPC_EN |= BIT11;
    PciWrite16(PCI_LIB_ADDRESS(0,0x1f,0,0x82),MC_LPC_EN);
    //68/6C
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>   
    //Status = SbLibSetLpcGenericDecoding(NULL, IT8638_PMC_BASE_ADDRESS, IT8638_PMC_LENGTH, TRUE);
    Status = SbLibSetLpcGenericDecoding(NULL, IT8638_PMC_BASE_ADDRESS+8, 0x6, TRUE);
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<    
    
    return;
}
//EIP489896 [USI][Lenovo-AIO][M90a] EC can't onboard flash <<++

//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
VOID 
OemWlanDetectPei()
{
    UINT32      i = 0, Dev = 0, Fun = 0;
    UINT16      SCC = 0;

    UINT32 TableSize = sizeof(PchRootPortTable) / sizeof(AMI_SB_PCI_DEVICES_TABLE_STRUCT);
    UINT8  OrgSecBus, OrgSubBus;
    
    EFI_GUID                      WlanDetectedHobGuid                  =  {0x4cc3e92f, 0x46fb, 0x4431, {0xba, 0x8d, 0xd2, 0x81, 0x10, 0xe2, 0xa0, 0x6e}};
    EFI_STATUS                    Status=EFI_SUCCESS;
    UINT32                        RootPortVidDid = 0x43BE8086 ;
    WLAN_DETECTED_HOB            *WlanDetectedHob ;
    WlanDetectedHob = GetFirstGuidHob (&WlanDetectedHobGuid);
      if (WlanDetectedHob == NULL) {
        ///
        /// Create HOB for Wireless Lan Detection Status
        ///
        Status = PeiServicesCreateHob (
                   EFI_HOB_TYPE_GUID_EXTENSION,
                   sizeof (WLAN_DETECTED_HOB),
                   (VOID **) &WlanDetectedHob
                   );
        ASSERT_EFI_ERROR (Status);
        DEBUG ((DEBUG_INFO, "Wireless Lan Detection Status HOB installed\n"));
        //
        // Initialize default HOB data
        //
        WlanDetectedHob->Header.Name = WlanDetectedHobGuid;
        WlanDetectedHob->WifiDetectedResult = 2;
      }
    
    for (i = 0; i < TableSize; i++) {
        if (MmioRead32((UINTN)PchRootPortTable[i].PciAddr) == 0xffffffff) continue;
        if (MmioRead32((UINTN)PchRootPortTable[i].PciAddr) != RootPortVidDid) continue;

        OrgSecBus = MmioRead8((UINTN)PchRootPortTable[i].PciAddr + 0x19);
        OrgSubBus = MmioRead8((UINTN)PchRootPortTable[i].PciAddr + 0x1a);

        MmioWrite8((UINTN)PchRootPortTable[i].PciAddr + 0x19, 0x8); //assinge temp bus 8
        MmioWrite8((UINTN)PchRootPortTable[i].PciAddr + 0x1a, 0x8);
        SCC = MmioRead16(SB_PCIE_CFG_ADDRESS(0x8, Dev, Fun, 0x0A));
        MmioWrite8((UINTN)PchRootPortTable[i].PciAddr + 0x19, OrgSecBus); // restore bus
        MmioWrite8((UINTN)PchRootPortTable[i].PciAddr + 0x1a, OrgSubBus);

        if (SCC == 0x0280 || // Class code of WLAN module.
          SCC == 0xFF00) { // Class code of Foxconn RTL8822BE 2*2ac+BT PCIE M.2 WLAN module.
            WlanDetectedHob->WifiDetectedResult = 1;
            break;
        }
    }    
}
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++

//---------------------------------------------------------------------------
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemPeiInit
//
// Description: This function is the entry point for OEM PEIM.
//              It initializes the chipset in PEI phase.
//
// Input:       FfsHeader   - Pointer to the FFS file header.
//              PeiServices - Pointer to the PEI services table.
//
// Output:      EFI_SUCCESS
//
// Notes:       This routine is called very early, prior to SBPEI and NBPEI.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
EFIAPI
OemPeiInit (
  IN EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES    **PeiServices
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
// OEM Porting here... Start>>
    
    //BoardID = OemGetBoardId();
    //EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. >>++
    Status = (*PeiServices)->NotifyPpi(PeiServices, mOEMIODecodeNotifyList);
    ASSERT_PEI_ERROR (PeiServices, Status);

// OEM Porting here.. End <<

    OemWlanDetectPei();  //EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM ++
    
#ifdef IT8638_SUPPORT
//EIP489896 [USI][Lenovo-AIO][M90a] EC can't onboard flash >>++
    LPC_6266_686C_En();
//EIP489896 [USI][Lenovo-AIO][M90a] EC can't onboard flash <<++
    Status = (*PeiServices)->NotifyPpi(PeiServices, mOEMSiInitNotifyList);
    ASSERT_PEI_ERROR (PeiServices, Status);
#endif    
	//EIP489893 [USI][Lenovo-AIO][M90a] COM Port can't work. <<++

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    Status = (*PeiServices)->NotifyPpi(PeiServices, mOEMBootModePeiNotifyList);
    ASSERT_PEI_ERROR (PeiServices, Status);
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
    Status = (*PeiServices)->NotifyPpi(PeiServices, mOEMEndOfPeiNotifyList);
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
    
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
