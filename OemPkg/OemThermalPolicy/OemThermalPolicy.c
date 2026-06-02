//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: $
//
// $Revision: $
//
// $Date: $
//
//*****************************************************************************
//<AMI_FHDR_START>
//
// Name:        OemThermalPolicy.c
//
// Description: This file contains code for OEM Template
//              initialization in the PEI stage
//
//<AMI_FHDR_END>
//*****************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Library/BaseLib.h>
#include "CpuDataStruct.h"
#include <token.h>  
#include <Setup.h>
#include <Library/OemSioLib.h>
#include <Library\AmiChipsetIoLib.h>
#include <Library/UefiLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "CpuRegs.h"
#include <Protocol/PlatformNvsArea.h>   
#include <Protocol/AmiCpuInfo.h>
#include <OemPkg\Include\Library\OemBoardIdLib.h>
#include "AmiSetupVariable.h"
#include <Pci.h>
#include <Protocol\PciIo.h>

    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 >>+
#include <Register/RklMsr.h>
    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 <<+

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 >>+
#define PACKAGE_POWER_UNIT_MASK     0xF
#define PACKAGE_TDP_POWER_MASK      (0x7FFF)
#define B_POWER_LIMIT_ENABLE        BIT15
#define MMIO_TURBO_POWER_LIMIT      0x59A0
#define MSR_PACKAGE_POWER_SKU_UNIT  0x00000606
    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 <<+

//EIP581809 >>> 
#define POWER_LIMIT_1_TIME_MASK     (0xFE0000)
//EIP581809 <<<

// GUID Definition(s)
EFI_GUID gSetupGuid                         = SETUP_GUID;
EFI_GUID gCpuSetupVariableGuid              = CPU_SETUP_GUID;

// Oem Porting for BRAM Bank 0 Address
#if defined IT8638_SUPPORT && IT8638_SUPPORT == 1
#define BRAM_INDX_PORT              IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT              IT8638_BRAM_BASE_ADDRESS + 1
#else
#define BRAM_INDX_PORT              0
#define BRAM_DATA_PORT              0
#endif

#if defined IT8638_SUPPORT && IT8638_SUPPORT == 1
#define HWM_INDX_PORT              IT8638_HWM_INDEX_PORT
#define HWM_DATA_PORT              IT8638_HWM_INDEX_PORT + 1
#else
#define HWM_INDX_PORT              0
#define HWM_DATA_PORT              0
#endif

//EIP581809 >>>
UINT16 OemSecondsToMsrValueMapTable[][2] = {
  ///
  ///  Seconds,    MSR Value
  ///
  {        1,         0x0A     },
  {        2,         0x0B     },
  {        3,         0x4B     },
  {        4,         0x0C     },
  {        5,         0x2C     },
  {        6,         0x4C     },
  {        7,         0x6C     },
  {        8,         0x0D     },
  {       10,         0x2D     },
  {       12,         0x4D     },
  {       14,         0x6D     },
  {       16,         0x0E     },
  {       20,         0x2E     },
  {       24,         0x4E     },
  {       28,         0x6E     },
  {       32,         0x0F     },
  {       40,         0x2F     },
  {       48,         0x4F     },
  {       56,         0x6F     },
  {       64,         0x10     },
  {       80,         0x30     },
  {       96,         0x50     },
  {      112,         0x70     },
  {      128,         0x11     },
  {      160,         0x31     },
  {      192,         0x51     },
  {      224,         0x71     },
  {      256,         0x12     },
  {      320,         0x32     },
  {      384,         0x52     },
  {      448,         0x72     }
};
//EIP581809 <<<

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:   CheckCpuFanStatus
//
// Description: This function will return the cpu fan status.

// Input:       IN      UINT8     FanType,
//              IN OUT  BOOLEAN   *Operating
//
// Output:      EFI_STATUS
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN
CheckCpuFanStatus(void)
{
    
#if defined IT8638_SUPPORT && IT8638_SUPPORT == 1   
    UINT8                   CpuFanData = 0;
    UINT8                   CpuFanData2 = 0;
    BOOLEAN                 CpuFanFail = FALSE;
    UINTN                   i;    

    for(i=0; i<3; i++){
      IoWrite8(HWM_INDX_PORT,   0x0D);  // CpuFan Tachometer Reading
      CpuFanData = IoRead8(HWM_INDX_PORT);

      IoWrite8(HWM_INDX_PORT,   0x18);  // CpuFan Tachometer Extended Reading
      CpuFanData2 = IoRead8(HWM_INDX_PORT);

      if((CpuFanData == 0xFF && CpuFanData2 == 0xFF) || (CpuFanData == 0 && CpuFanData2 == 0)){
          CpuFanFail = TRUE;
          continue;
      }else{
          CpuFanFail = FALSE;
          break;
      }
    }

    if(CpuFanFail){
        return FALSE;
    }else{
        return TRUE;
    }
#endif
    return TRUE;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         FanTableFillEvent
//
// Description:
//
// Input:             VOID ,
//                    UINTN
//
// Output:            VOID
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID EFIAPI FanTableFillEvent (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
    EFI_STATUS                        Status = EFI_SUCCESS;

    SETUP_DATA                        SetupData;
    UINTN                             SetupDataSize = sizeof(SETUP_DATA);
    UINT32                            SetupAttr;
    BOOLEAN                           CPUFanStatus;

    PLATFORM_NVS_AREA                 *pPlatformNvsAreaPtr;
    PLATFORM_NVS_AREA_PROTOCOL        *pPlatformNvsAreaProtocol;

    Status = pBS->LocateProtocol ( &gPlatformNvsAreaProtocolGuid, NULL, (VOID **) &pPlatformNvsAreaProtocol);
    if (EFI_ERROR (Status))
        return ;

    pPlatformNvsAreaPtr = pPlatformNvsAreaProtocol->Area;
    
    //Config Setup data related function
    Status = pRS->GetVariable( L"Setup",
                              &gSetupGuid,
                              &SetupAttr,
                              &SetupDataSize,
                              &SetupData
                              );
    if( EFI_ERROR(Status) )
        return;// Status;
    
//EIP578713 >>>
    pPlatformNvsAreaPtr->GraphicCardUma = (!SetupData.GpuDetect)? 1 : 0; 
//EIP578713 <<<
    

//
//2. Update FanFail for DPTF OemDesignVariable
//
    CPUFanStatus = CheckCpuFanStatus();     //check CPU fan
    if(CPUFanStatus)
    {
        /*
        pPlatformNvsAreaPtr->FanFail = 0;
        */
        if(SetupData.IcePerfMode == 0)
        {
            pPlatformNvsAreaPtr->OemDesignVariable0 = 1;
        }
        else if(SetupData.IcePerfMode == 1)
        {
            pPlatformNvsAreaPtr->OemDesignVariable0 = 2;
        }
        else 
        {
            pPlatformNvsAreaPtr->OemDesignVariable0 = 5;
        }  
        pPlatformNvsAreaPtr->OemDesignVariable1 = 0;   //Default  
        
        /*
        //Enter EC configure mode
        ITE_SIO_ENFG();
        //Set ICE Performance Mode
        
        // Exit EC configure mode
        ITE_SIO_EXFG();
        */
        
    }else{
        pPlatformNvsAreaPtr->OemDesignVariable0 = 0;
        pPlatformNvsAreaPtr->OemDesignVariable1 = 1;
    }

    if (Event != NULL)
    {
        pBS->CloseEvent (Event);
    }

}

//EIP581809 >>> 
//EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 >>+
//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:       ConfigPL1Msr
//
// Description:     This function will Config PL1 for MSR
//
// Param[in]        PowerLimit1
//
// Return:          VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ConfigPL1Msr (
IN UINT16  PowerLimit1,
IN BOOLEAN IsUpdateMsr, 
IN UINT16  IsUpdateMmio
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    CPU_SETUP    CpuSetup;
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       Data32And;
    UINT32       Data32Or;
    UINT32       Attributes = 0;
    UINT32       OverridePL1;
    MSR_REGISTER TempMsr, TempMMIO;  
    

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
    if (EFI_ERROR (Status)) 
    {
        return ;
    }

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT); 
    
    // Package Power SKU Unit
    TempMsr.Qword = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);  
    PowerUnit = (UINT8)(TempMsr.Dwords.Low & PACKAGE_POWER_UNIT_MASK);
    PowerUnit = (UINT8) (2 << (PowerUnit-1));
    if (PowerUnit == 0 ) 
    {
        return;
    }

    OverridePL1 = PowerLimit1 * 1000;
    PowerLimit1 = PowerLimit1 * PowerUnit;
       
    ///
    /// Program MMIO Power Limit1
    ///
    Data32And = ~(PACKAGE_TDP_POWER_MASK);
    Data32Or  = (UINT32) (PowerLimit1 | (TempMMIO.Dwords.Low & ~PACKAGE_TDP_POWER_MASK) | B_POWER_LIMIT_ENABLE);

    if (IsUpdateMsr){
        TempMMIO.Dwords.Low &= Data32And;
        TempMMIO.Dwords.Low |= Data32Or;
        AsmWriteMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT, TempMMIO.Qword);
    }

    if (IsUpdateMmio)
        MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT, Data32And, Data32Or);

    if(IsUpdateMsr && CpuSetup.PowerLimit1 != OverridePL1)
    {
        CpuSetup.LongDurationPwrLimitOverride = 1 ; //Enable
        CpuSetup.PowerLimit1 = OverridePL1;
    
        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }

}
//EIP581809 <<<

    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 >>+
//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:       ConfigPL2Msr
//
// Description:     This function will Config PL2 for MSR
//
// Param[in]        PowerLimit2
//
// Return:          VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ConfigPL2Msr (
IN UINT16  PowerLimit2,
IN BOOLEAN IsUpdateMsr, 
IN UINT16  IsUpdateMmio  
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    CPU_SETUP    CpuSetup;
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       Data32And;
    UINT32       Data32Or;
    UINT32       Attributes = 0;
    UINT32       OverridePL2;
    MSR_REGISTER TempMsr, TempMMIO;  
    

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
    if (EFI_ERROR (Status)) 
    {
        return ;
    }

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT); 
    
    // Package Power SKU Unit
    TempMsr.Qword = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);  
    PowerUnit = (UINT8)(TempMsr.Dwords.Low & PACKAGE_POWER_UNIT_MASK);
    PowerUnit = (UINT8) (2 << (PowerUnit-1));
    if (PowerUnit == 0 ) 
    {
        return;
    }

    OverridePL2 = PowerLimit2 * 1000;
    PowerLimit2 = PowerLimit2 * PowerUnit;
       
    ///
    /// Program MMIO Power Limit2
    ///
    Data32And = ~(PACKAGE_TDP_POWER_MASK);
    Data32Or  = (UINT32) (PowerLimit2 | (TempMMIO.Dwords.High & ~PACKAGE_TDP_POWER_MASK) | B_POWER_LIMIT_ENABLE);

    if (IsUpdateMsr){
        TempMMIO.Dwords.High &= Data32And;
        TempMMIO.Dwords.High |= Data32Or;
        AsmWriteMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT, TempMMIO.Qword);
    }

    if (IsUpdateMmio)
        MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT + 4, Data32And, Data32Or);

    if(IsUpdateMsr && CpuSetup.PowerLimit2 != OverridePL2)
    {
        CpuSetup.LongDurationPwrLimitOverride = 1 ; //Enable
        CpuSetup.PowerLimit2Power = OverridePL2;
    
        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }


}
    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 <<+

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:       ConfigPL3Msr
//
// Description:     This function will Config PL3 to MSR
//
// Param[in]        PowerLimit3
//
// Return:          VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
ConfigPL3Msr (
IN UINT16  PowerLimit3 
)
{
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       OverridePL3;
    UINT32       Attributes = 0;
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;
    MSR_REGISTER TempMsr, TempMMIO;         

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
    if (EFI_ERROR (Status)) 
    {
        return ;
    }

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (0x615);  
    
    // Package Power SKU Unit
    TempMsr.Qword = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);  
    PowerUnit = (UINT8)(TempMsr.Dwords.Low & PACKAGE_POWER_UNIT_MASK);
    PowerUnit = (UINT8) (2 << (PowerUnit-1));
    if (PowerUnit == 0 ) 
    {
        return;
    }

    OverridePL3 = PowerLimit3 * 1000;
    PowerLimit3 = PowerLimit3 * PowerUnit;

    //Update PL3 MSR
    TempMMIO.Dwords.Low  = (UINT32) (PowerLimit3 | (TempMMIO.Dwords.Low & ~PACKAGE_TDP_POWER_MASK));  
    AsmWriteMsr64 (0x615, TempMMIO.Qword);

    //Update Setup PL3 setting
    if(CpuSetup.PowerLimit3 != OverridePL3)
    {
        CpuSetup.PowerLimit3Override = 1 ; //Enable
        CpuSetup.PowerLimit3 = OverridePL3;

        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
    
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:       ConfigPL4Msr
//
// Description:     This function will Config PL4 to MSR
//
// Param[in]        PowerLimit4
//
// Return:          VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
ConfigPL4Msr (
IN UINT16  PowerLimit4  
)
{
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       OverridePL4;
    UINT32       Attributes = 0;
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;
    MSR_REGISTER TempMsr, TempMMIO;         

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
    if (EFI_ERROR (Status)) 
    {
        return ;
    }

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (0x601);  
    
    // Package Power SKU Unit
    TempMsr.Qword = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);  
    PowerUnit = (UINT8)(TempMsr.Dwords.Low & PACKAGE_POWER_UNIT_MASK);
    PowerUnit = (UINT8) (2 << (PowerUnit-1));
    if (PowerUnit == 0 ) 
    {
        return;
    }

    OverridePL4 = PowerLimit4 * 1000;
    PowerLimit4 = PowerLimit4 * PowerUnit;

    //Update PL4 MSR
    TempMMIO.Dwords.Low  = (UINT32) (PowerLimit4 | (TempMMIO.Dwords.Low & ~PACKAGE_TDP_POWER_MASK));  
    AsmWriteMsr64 (0x601, TempMMIO.Qword);

    //Update Setup PL4 setting
    if(CpuSetup.PowerLimit4 != OverridePL4)
    {
        CpuSetup.PowerLimit4Override = 1 ; //Enable
        CpuSetup.PowerLimit4 = OverridePL4;

        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
    
}

VOID 
ConfigPL1TauMsr (
IN UINT16  PowerLimit1Tau,
IN BOOLEAN IsUpdateMsr, 
IN UINT16  IsUpdateMmio
)
{
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT32       PowerLimit1TauMsr = 0;
    UINT32       Attributes = 0;
    UINT8        i;
    BOOLEAN      UpdateCpuSetup = FALSE;    
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;
    MSR_REGISTER TempMsr;  
    UINT32       Data32And;
    UINT32       Data32Or;

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
							
    if (EFI_ERROR (Status)) 
    {
        return ;
    }
    
    for (i=0;i<sizeof(OemSecondsToMsrValueMapTable)/(sizeof(UINT16)*2);i++){
        
        if (PowerLimit1Tau == OemSecondsToMsrValueMapTable[i][0]){
            PowerLimit1TauMsr = OemSecondsToMsrValueMapTable[i][1];
            break;
        }
    }

    if (!PowerLimit1TauMsr)
        return ;

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMsr.Qword = AsmReadMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT); 

    //Update PL1 Tau MSR
    if (IsUpdateMsr){
        TempMsr.Dwords.Low &= ~POWER_LIMIT_1_TIME_MASK;
        TempMsr.Dwords.Low |= PowerLimit1TauMsr << 17;
        AsmWriteMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT, TempMsr.Qword);
    }
    

    //Update PL1 Tau MMIO
    if (IsUpdateMmio){
        if (PowerLimit1TauMsr){
            Data32And = (UINT32) ~(POWER_LIMIT_1_TIME_MASK);
            Data32Or  = (UINT32) ((PowerLimit1TauMsr << 17) | B_POWER_LIMIT_ENABLE);
        }
        else{
            Data32And = (UINT32) ~(B_POWER_LIMIT_ENABLE);
            Data32Or  = 0;
        }  
        
        MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT, Data32And, Data32Or);
        
    }

    if(IsUpdateMsr && CpuSetup.PowerLimit1Time != PowerLimit1Tau)
    {
        CpuSetup.LongDurationPwrLimitOverride = 1 ; //Enable
        CpuSetup.PowerLimit1Time = (UINT8)PowerLimit1Tau;
        UpdateCpuSetup = TRUE;
    }

    if(UpdateCpuSetup)
    {
        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
}

VOID 
ConfigPL2TauMsr (
IN UINT16  PowerLimit2Tau
)
{
    UINTN        MchBar;
    UINT32       PowerLimit2TauMsr = 0;
    UINT8        i;
    MSR_REGISTER TempMsr;  

    for (i=0;i<sizeof(OemSecondsToMsrValueMapTable)/(sizeof(UINT16)*2);i++){
        if (PowerLimit2Tau == OemSecondsToMsrValueMapTable[i][0]){
            PowerLimit2TauMsr = OemSecondsToMsrValueMapTable[i][1];
            break;
        }
    }

    if (!PowerLimit2TauMsr)
        return ;

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMsr.Qword = AsmReadMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT);  

    //Update PL1 Tau MSR
    TempMsr.Dwords.High &= ~POWER_LIMIT_1_TIME_MASK;
    TempMsr.Dwords.High |= PowerLimit2TauMsr << 17;
    AsmWriteMsr64 (RKL_MSR_PACKAGE_POWER_LIMIT, TempMsr.Qword);
}

//EIP601731  [USI][Lenovo-AIO][M90a-2] TCC offset = 5 is not set >>++
VOID 
ConfigTccUpdate (
)
{
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT32       Attributes = 0;
    BOOLEAN      UpdateCpuSetup = FALSE;    
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;

    Status = pRS->GetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
                            
    if (EFI_ERROR (Status)) 
    {
        return ;
    }
    
    if(CpuSetup.TccOffsetLock != 0 || CpuSetup.TCCActivationOffset != 5)
    {
        CpuSetup.TccOffsetLock = 0 ; //Disabled
        CpuSetup.TCCActivationOffset = 5;
        UpdateCpuSetup = TRUE;
    }
    
    if(UpdateCpuSetup)
    {
        pRS->SetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
}
//EIP601731  [USI][Lenovo-AIO][M90a-2] TCC offset = 5 is not set <<++

//EIP602436 >>>
VOID EFIAPI PLSettingEvent (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              SetupData;
    UINTN                   SetupDataSize = sizeof(SETUP_DATA);
    UINT32                  SetupAttr;
    UINT8                   ProperAdapterWatt = 0;
    UINTN                   ProperAdapterWattSize = 1;
    UINT8                   CpuType = 0;
    UINTN                   CpuTypeSize = 1;
    UINT8                   IsEPrivacy = 0;
    UINTN                   IsEPrivacySize = 1;
    BOOLEAN                 IsUpdateMsrPLSetting = FALSE;
    UINT8                   MsrPLSetting[6][6][3] = {
                            //M90a dGPU
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron      //Pentium
                            {{110, 110, 140},   {110, 110, 140}, {110, 110, 130}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}},
                            
                            //M90a UMA
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron      //Pentium
                            {{110, 110, 140},   {110, 110, 150}, {90, 90, 110}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}},

                            //M838 dGPU
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron      //Pentium
                            {{110, 110, 140},   {110, 110, 140}, {110, 110, 130}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}},
                            
                            //M930z dGPU
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron      //Pentium
                            {{110, 110, 140},   {110, 110, 140}, {110, 110, 130}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}},

                            //M838 UMA
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron     //Pentium
                            {{110, 110, 140},   {120, 120, 145}, {90, 90, 100}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}},
                            
                            //E Privacy UMA
                            //I9(PL1, PL2, PL4) //I7             //I5           //I3           //Celeron      //Pentium
                            {{110, 110, 140},   {100, 100, 130}, {100, 100, 115}, {90, 90, 125}, {58, 58, 67}, {58, 58, 67}}
                            };

    Status = pRS->GetVariable( L"Setup",
                              &gSetupGuid,
                              &SetupAttr,
                              &SetupDataSize,
                              &SetupData
                              );
							  
    if( EFI_ERROR(Status) )
        return;
    
    Status = pRS->GetVariable(
                            L"ProperAdapterWatt",
                            &gSetupGuid,
                            NULL,
                            &ProperAdapterWattSize,
                            &ProperAdapterWatt
                            );

    Status = pRS->GetVariable(
                            L"CpuType",
                            &gSetupGuid,
                            NULL,
                            &CpuTypeSize,
                            &CpuType
                            );
            
    Status = pRS->GetVariable(
                            L"IsEPrivacy",
                            &gSetupGuid,
                            NULL,
                            &IsEPrivacySize,
                            &IsEPrivacy
                            ); 
            
    if (!EFI_ERROR (Status)) 
    {
        if (IsEPrivacy && ProperAdapterWatt == 170){
//EIP607820 [USI][Lenovo-AIO][M90a-2] MSR PL1 is not set as 65W when DPTF is disabled >>*             
          if (SetupData.EnableDptf == 1) {  
            ConfigPL1Msr(MsrPLSetting[5][CpuType-1][0], TRUE, FALSE);
          } else { 
            ConfigPL1Msr(65, TRUE, FALSE);   
          }
//EIP607820 [USI][Lenovo-AIO][M90a-2] MSR PL1 is not set as 65W when DPTF is disabled <<*           
            ConfigPL2Msr(MsrPLSetting[5][CpuType-1][1], TRUE, FALSE);
            ConfigPL4Msr(MsrPLSetting[5][CpuType-1][2]);
        }
        else{ 
            switch(SetupData.OemBoardID)
            {
                 case 0: //M90a2   GPU
                 case 2: //M838z2  GPU
                 case 3: //M930z2  GPU
                    IsUpdateMsrPLSetting = (ProperAdapterWatt == 170);                        
                    break;
                            
                 case 1:  //M90a2  UMA 
                    if ((ProperAdapterWatt == 170 && (CpuType == 1 || CpuType == 2)) || 
                       (ProperAdapterWatt == 150 && (CpuType >= 3 && CpuType <= 6))){ 
                       IsUpdateMsrPLSetting = TRUE;
                    }
                    break;
                            
                 case 4: //M838z2  UMA
                    if ((ProperAdapterWatt == 170 && (CpuType == 1 || CpuType == 2)) || 
                       (ProperAdapterWatt == 135 && (CpuType >= 3 && CpuType <= 6))){
                        IsUpdateMsrPLSetting = TRUE;
                    }
                    break;
                            
                 default:
                    break;    
            }                    
                    
            if (IsUpdateMsrPLSetting){
//EIP607820 [USI][Lenovo-AIO][M90a-2] MSR PL1 is not set as 65W when DPTF is disabled >>*                 
                if (SetupData.EnableDptf == 1) {
                  ConfigPL1Msr(MsrPLSetting[SetupData.OemBoardID][CpuType-1][0], TRUE, FALSE);
                } else {
                  ConfigPL1Msr(65, TRUE, FALSE);   
                }
//EIP607820 [USI][Lenovo-AIO][M90a-2] MSR PL1 is not set as 65W when DPTF is disabled <<*                 
                ConfigPL2Msr(MsrPLSetting[SetupData.OemBoardID][CpuType-1][1], TRUE, FALSE);
                ConfigPL4Msr(MsrPLSetting[SetupData.OemBoardID][CpuType-1][2]);
            }    
        }
    } 
}

/**
* This is this component entry point
*
**/
EFI_STATUS EFIAPI OemThermalPolicyEntry (
  IN EFI_HANDLE           ImageHandle,
  IN EFI_SYSTEM_TABLE     *SystemTable )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_EVENT               ReadyToBoot;
    EFI_EVENT               PLSettingReadyToBoot;

    SETUP_DATA              SetupData;
    UINTN                   SetupDataSize = sizeof(SETUP_DATA);
    UINT32                  SetupAttr;

    CPU_SETUP               CpuSetup;
    UINTN                   CpuSetupSize = sizeof(CPU_SETUP);
    UINT32                  CpuAttr;

    BOOLEAN                 CPUFanStatus;
    AMI_CPU_INFO            *CpuInfo = NULL;
    AMI_CPU_INFO_PROTOCOL   *AmiCpuInfoProtocol = NULL;	

    InitAmiLib (ImageHandle , SystemTable);

    CPUFanStatus = CheckCpuFanStatus();     //check CPU fan

    //EIP581809 >>> 
    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 >>+
    //ConfigPL2Msr(81);
    //EIP575738 	[Lenovo][USI][M90a-2] Set MSR PL1/PL2/PL4 MMIO PL2 <<+
    //EIP581809 <<<
    
    Status = pRS->GetVariable(
                    L"Setup",
                    &gSetupGuid,
                    &SetupAttr,
                    &SetupDataSize,
                    &SetupData
                    );
    if( EFI_ERROR(Status) )
    {
        return Status;
    }
    
    Status = pRS->GetVariable( 
                    L"CpuSetup", 
                    &gCpuSetupVariableGuid, 
                    &CpuAttr,
                    &CpuSetupSize,
                    &CpuSetup
                    );
    if( EFI_ERROR(Status) )
    {
        return Status;
    }	
    
	ConfigTccUpdate();	//EIP601731  [USI][Lenovo-AIO][M90a-2] TCC offset = 5 is not set +
//EIP600257 >>>
//EIP581809 >>> 
    if(SetupData.EnableDptf){
        //Default setting 
        ConfigPL1Msr(160, TRUE, FALSE);
        ConfigPL1Msr(81, FALSE, TRUE);
        ConfigPL1TauMsr(28, TRUE, TRUE);
        ConfigPL2Msr(160, TRUE, FALSE);
        ConfigPL2Msr(81, FALSE, TRUE);
        ConfigPL4Msr(200);
    }
    else{
        ConfigPL1Msr(65, TRUE, FALSE);
    }
//EIP581809 <<<
//EIP600257 <<<
    
    if(CPUFanStatus)
    { 
        if(SetupData.IcePerfMode == 0)
        {
            SetupData.OemDesignVariable0 = 1;
        }
        else if(SetupData.IcePerfMode == 1)
        {
            SetupData.OemDesignVariable0 = 2;
        }
        else 
        {
            SetupData.OemDesignVariable0 = 5;
        }
        SetupData.OemDesignVariable1 = 0;   //Default  
    }
    else
    {
        SetupData.OemDesignVariable0 = 0;
        SetupData.OemDesignVariable1 = 1;       //Fan fail    
    }    

    //Enter EC configure mode
    /*
    ITE_SIO_ENFG();
    //Set ICE Performance Mode
    
    // Exit EC configure mode
    ITE_SIO_EXFG();
    */
    
    Status = pRS->SetVariable (
                    L"Setup",
                    &gSetupGuid,
                    SetupAttr,
                    SetupDataSize,
                    &SetupData
                    );

    //Create the Ready to Boot Event for project used.
    Status = EfiCreateEventReadyToBootEx (
               TPL_CALLBACK,
               FanTableFillEvent,
               NULL,
               &ReadyToBoot
               );

    Status = EfiCreateEventReadyToBootEx (
               TPL_CALLBACK,
               PLSettingEvent,
               NULL,
               &PLSettingReadyToBoot
               );

    return Status;
}
//EIP602436 <<<
