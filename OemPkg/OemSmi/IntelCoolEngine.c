//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 2001-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\SmmVariable.h>
#include <Protocol/PlatformNvsArea.h>	
#include <SetupVariable.h>
#include <CpuDataStruct.h>
#include <Library/PcdLib.h>

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
#define MMIO_TURBO_POWER_LIMIT  0x59A0 
#define POWER_LIMIT_1_TIME_MASK   0xfe0000
#define B_POWER_LIMIT_ENABLE        BIT15
#define PACKAGE_POWER_UNIT_MASK     0xF
#define PACKAGE_TDP_POWER_MASK      (0x7FFF)
#define MSR_PACKAGE_POWER_SKU_UNIT  0x00000606
#define MSR_CORE_THREAD_COUNT       0x35


#define THERMAL_MEM_GUID \
  {0xb0bf671d, 0xbc88, 0x4a18, 0x95, 0x48, 0xd2, 0xd1, 0xbb, 0x80, 0x7e, 0xca}

typedef struct {
    UINT8   TITM;
} ACPI_DRIVER_THERMAL_STRUCTURE;

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
ACPI_DRIVER_THERMAL_STRUCTURE   *ACPITHML = NULL;
PLATFORM_NVS_AREA				*gPlatformNvsAreaPtr = NULL;

#define VALUE_ICE_PERF_MODE_ACOUSTIC    0
#define VALUE_ICE_PERF_MODE_THERMAL     1
#define VALUE_ICE_PERF_MODE_FULL        2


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

VOID 
ConfigPL1TauMsr (IN UINT16    PowerLimit1Tau)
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
    TempMsr.Qword = AsmReadMsr64 (0x610);  

    //Update PL1 Tau MSR
    TempMsr.Dwords.Low &= ~POWER_LIMIT_1_TIME_MASK;
    TempMsr.Dwords.Low |= PowerLimit1TauMsr << 17;
    AsmWriteMsr64 (0x610, TempMsr.Qword);

    if(CpuSetup.PowerLimit1Time != PowerLimit1Tau)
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
ConfigPL2TauMsr (IN UINT16    PowerLimit2Tau)
{
    UINTN        MchBar;
    UINT32       PowerLimit2TauMsr = 0;
    UINT8        i;
    MSR_REGISTER TempMsr;  
    
    for (i=0;i<sizeof(OemSecondsToMsrValueMapTable)/sizeof(UINT16);i++){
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
    TempMsr.Qword = AsmReadMsr64 (0x610);  

    //Update PL1 Tau MSR
    TempMsr.Dwords.High &= ~POWER_LIMIT_1_TIME_MASK;
    TempMsr.Dwords.High |= PowerLimit2TauMsr << 17;
    AsmWriteMsr64 (0x610, TempMsr.Qword);
}

VOID
ConfigPL1PL2TauMmio (
    IN UINT16   PowerLimit1Tau,
    IN UINT16   PowerLimit2Tau,
    IN BOOLEAN  IsEnable
  )
{
    UINTN        MchBar;
    UINT32       Data32And;
    UINT32       Data32Or;
    UINT32       PowerLimit1TauMmio = 0; 
    UINT32       PowerLimit2TauMmio = 0;
    UINT8        i;
    MSR_REGISTER TempMMIO;         

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (0x610);  
    
    for (i=0;i<sizeof(OemSecondsToMsrValueMapTable)/(sizeof(UINT16)*2);i++){
        if (PowerLimit1Tau == OemSecondsToMsrValueMapTable[i][0]){
            PowerLimit1TauMmio = OemSecondsToMsrValueMapTable[i][1];
        
            break;
        }
    }
    
    //Update PL1 Tau MMIO
    if (IsEnable && PowerLimit1TauMmio){
        Data32And = (UINT32) ~(POWER_LIMIT_1_TIME_MASK);
        Data32Or  = (UINT32) ((PowerLimit1TauMmio << 17) | B_POWER_LIMIT_ENABLE);
    }
    else{
        Data32And = (UINT32) ~(B_POWER_LIMIT_ENABLE);
        Data32Or  = 0;
    }
    MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT, Data32And, Data32Or);
}

VOID 
ConfigPL1Msr (IN UINT16 PowerLimit1)
{
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       OverridePL1;
    UINT32       Attributes = 0;
    BOOLEAN      UpdateCpuSetup = FALSE;    
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;
    MSR_REGISTER TempMsr, TempMMIO;  
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable = NULL;
    
    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    
    if (EFI_ERROR (Status))
    {
        return;
    }

    Status = SmmVariable->SmmGetVariable(L"CpuSetup", 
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
    TempMMIO.Qword = AsmReadMsr64 (0x610);  
    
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

    //Update PL1 MSR
    TempMMIO.Dwords.Low = 0x00DD8000 | PowerLimit1;
    AsmWriteMsr64 (0x610, TempMMIO.Qword);

    //Update PL1 Setup setting
    if(CpuSetup.PowerLimit1 != OverridePL1)
    {
    	CpuSetup.LongDurationPwrLimitOverride = 1 ; //Enable
        CpuSetup.PowerLimit1 = OverridePL1;
        UpdateCpuSetup = TRUE;
    }

    if(UpdateCpuSetup)
    {
        Status = SmmVariable->SmmSetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
}

VOID ConfigPL2Msr (IN UINT16 PowerLimit2)
{
    UINTN        MchBar;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT8        PowerUnit;
    UINT32       OverridePL2;
    UINT32       Attributes = 0;
    BOOLEAN      UpdateCpuSetup = FALSE;
    CPU_SETUP    CpuSetup;
    EFI_STATUS   Status;
    MSR_REGISTER TempMsr, TempMMIO; 
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable = NULL; 
    
    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    
    if (EFI_ERROR (Status))
    {
        return;
    }

    Status = SmmVariable->SmmGetVariable(L"CpuSetup", 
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
    TempMMIO.Qword = AsmReadMsr64 (0x610);  
    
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

    //Update PL2 MSR
    TempMMIO.Dwords.High = 0x00DD8000 | PowerLimit2;
    AsmWriteMsr64 (0x610, TempMMIO.Qword);

    //Update PL2 Setup setting
    if(CpuSetup.PowerLimit2Power != OverridePL2)
    {
        CpuSetup.PowerLimit2 = 1 ; //Enable
        CpuSetup.PowerLimit2Power = OverridePL2;
        UpdateCpuSetup = TRUE;          
    }

    if(UpdateCpuSetup)
    {
        Status = SmmVariable->SmmSetVariable (L"CpuSetup", &gOemCpuSetupGuid, Attributes, VariableSize, &CpuSetup);
    }
}

VOID
ConfigPL1PL2Mmio (
    IN UINT16   PowerLimit1,
    IN UINT16   PowerLimit2
  )
{
    UINTN        MchBar;
    UINT8        PowerUnit;
    UINT32       Data32And;
    UINT32       Data32Or;
    MSR_REGISTER TempMsr, TempMMIO;         

    // Get the MCH space base address.
    MchBar = (UINTN) PcdGet64 (PcdMchBaseAddress);
    
    // Package Power Limit
    TempMMIO.Qword = AsmReadMsr64 (0x610);  
    
    // Package Power SKU Unit
    TempMsr.Qword = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);  
    PowerUnit = (UINT8)(TempMsr.Dwords.Low & PACKAGE_POWER_UNIT_MASK);
    PowerUnit = (UINT8) (2 << (PowerUnit-1));
    
    if (PowerUnit == 0 ) 
    {
        return;
    }

    PowerLimit1 = PowerLimit1 * PowerUnit;
    PowerLimit2 = PowerLimit2 * PowerUnit;
    
    //Update PL1 MMIO
    Data32And = (UINT32) ~(PACKAGE_TDP_POWER_MASK);
    Data32Or  = (UINT32) (PowerLimit1 | (TempMMIO.Dwords.Low & ~PACKAGE_TDP_POWER_MASK) | B_POWER_LIMIT_ENABLE);

    MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT, Data32And, Data32Or);
    
    //Update PL2 MMIO
    Data32And = (UINT32) ~(PACKAGE_TDP_POWER_MASK);
    Data32Or  = (UINT32) (PowerLimit2 | B_POWER_LIMIT_ENABLE);  

    MmioAndThenOr32 (MchBar + MMIO_TURBO_POWER_LIMIT + 4, Data32And, Data32Or);
}

//----------------------------------------------------------------------------
// Procedure:   GetThermalSetting
//
// Description: This function is get thermal setting
//
// Input: VOID
//
// Output: VOID
//
//----------------------------------------------------------------------------
VOID
GetThermalSetting (
    )
{
    EFI_STATUS                  Status;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable = NULL;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize = sizeof (SETUP_DATA);
    UINT8                       Data8        = 0;

    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    if (EFI_ERROR (Status))
    {
        return;
    }
    
    Status = SmmVariable->SmmGetVariable (L"Setup", &gOemSetupGuid, NULL, &VariableSize, &SetupData);
    if (EFI_ERROR (Status))
    {
        return;
    }
    
    ACPITHML->TITM = SetupData.IcePerfMode;
    return;
}

//----------------------------------------------------------------------------
// Procedure:   SetThermalSetting
//
// Description: This function is set thermal setting
//
// Input: VOID
//
// Output: VOID
//
//----------------------------------------------------------------------------
VOID
SetThermalSetting ( 
    )
{
    EFI_STATUS                  Status;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable    = NULL;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize    = sizeof (SETUP_DATA);
    UINT8                       Data8           = 0;
    UINT8                       PlatformParamL  = 0;    //0x7E

    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    if (EFI_ERROR (Status))
    {
        return;
    }
    
    Status = SmmVariable->SmmGetVariable (L"Setup", &gOemSetupGuid, NULL, &VariableSize, &SetupData);
    if (EFI_ERROR (Status))
    {
        return;
    }

    SetupData.IcePerfMode = ACPITHML->TITM ;

    switch(SetupData.IcePerfMode)
    {
        case VALUE_ICE_PERF_MODE_FULL:  	//Full Speed
            SetupData.OemDesignVariable0 = 5;
            break;
			
        case VALUE_ICE_PERF_MODE_THERMAL:   //Best Experience
            SetupData.OemDesignVariable0 = 2;
            break;
			
        case VALUE_ICE_PERF_MODE_ACOUSTIC:  //Best Performance
        default: 
    		SetupData.OemDesignVariable0 = 1;
            break;
    }	
    Status = SmmVariable->SmmSetVariable (L"Setup", &gOemSetupGuid, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, VariableSize, &SetupData);
    
    if (ACPITHML->TITM == 1)
    {
        Data8 = 2;
    }
    else if (ACPITHML->TITM == 2)
    {
        Data8 = 1;
    }

    return;
}

//----------------------------------------------------------------------------
// Procedure:   GetThermalSwSmiHandler
//
// Description: This function is called from SMM to get thermal
//
// Input: IN  EFI_HANDLE  DispatchHandle,
//	      IN  VOID        *Context         OPTIONAL
//	      IN  OUT VOID    *CommBuffer     OPTIONAL
//	      IN  OUT UINTN   *CommBufferSize OPTIONAL
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------
EFI_STATUS
GetThermalSwSmiHandler (
    IN  EFI_HANDLE  DispatchHandle,
    IN  VOID        *Context        OPTIONAL,
    IN OUT VOID     *CommBuffer     OPTIONAL,
    IN OUT UINTN    *CommBufferSize OPTIONAL
    )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       Cpu    = (UINTN)-1;

    Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if (Cpu == (UINTN)-1)
    {
        return Status;
    }

    GetThermalSetting();
    return Status;
}

//----------------------------------------------------------------------------
// Procedure:   SetThermalSwSmiHandler
//
// Description: This function is called from SMM to set thermal
//
// Input:
//	    IN  EFI_HANDLE  DispatchHandle,
//	    IN  VOID        *Context        OPTIONAL
//	    IN OUT VOID     *CommBuffer     OPTIONAL
//	    IN OUT UINTN    *CommBufferSize OPTIONAL
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------
EFI_STATUS
SetThermalSwSmiHandler (
    IN  EFI_HANDLE  DispatchHandle,
    IN  VOID        *Context        OPTIONAL,
    IN OUT VOID     *CommBuffer     OPTIONAL,
    IN OUT UINTN    *CommBufferSize OPTIONAL
    )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       Cpu    = (UINTN)-1;

    Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if (Cpu == (UINTN)-1)
    {
        return Status;
    }

    SetThermalSetting();
    return Status;
}

//----------------------------------------------------------------------------
// Procedure:   SetFanFailSwSmiHandler
//
// Description: This function is called from SMM to update fan fail
//
// Input:
//	    IN  EFI_HANDLE  DispatchHandle,
//	    IN  VOID        *Context        OPTIONAL
//	    IN OUT VOID     *CommBuffer     OPTIONAL
//	    IN OUT UINTN    *CommBufferSize OPTIONAL
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------
EFI_STATUS
SetFanFailSwSmiHandler (
    IN  EFI_HANDLE  DispatchHandle,
    IN  VOID        *Context        OPTIONAL,
    IN OUT VOID     *CommBuffer     OPTIONAL,
    IN OUT UINTN    *CommBufferSize OPTIONAL
    )
{
    UINTN       VariableSize = sizeof (SETUP_DATA);
    UINTN       Cpu = (UINTN)-1;
	UINT8       CpuNumCores;				 
	SETUP_DATA  SetupData;
    EFI_STATUS  Status = EFI_SUCCESS;
	EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable    = NULL;


    Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if (Cpu == (UINTN)-1)
    {
        return Status;
    }

    CpuNumCores = (UINT8)(AsmReadMsr64 (MSR_CORE_THREAD_COUNT) >> 16);

    if (CpuNumCores == 2){
        ConfigPL1Msr(5);
        ConfigPL2Msr(10);
        ConfigPL1PL2Mmio(5, 10);
        ConfigPL1TauMsr(20);
        ConfigPL1PL2TauMmio(2, 2, TRUE);
    }
    else if (CpuNumCores == 4){
        ConfigPL1Msr(5);
        ConfigPL2Msr(10);
        ConfigPL1PL2Mmio(5, 10);
        ConfigPL1TauMsr(20);
        ConfigPL1PL2TauMmio(2, 2, TRUE);
    }

    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    if (EFI_ERROR (Status))
    {
        return Status;
    }
    
    Status = SmmVariable->SmmGetVariable (L"Setup", &gOemSetupGuid, NULL, &VariableSize, &SetupData);
    if (EFI_ERROR (Status))
    {
        return Status;
    }
    
    if (gPlatformNvsAreaPtr == NULL)
        return Status;

	if(gPlatformNvsAreaPtr->FanFail)
	{
        SetupData.OemDesignVariable1 = 1;    	
        SetupData.OemDesignVariable0 = 0;
		gPlatformNvsAreaPtr->OemDesignVariable1 = 1; 
		gPlatformNvsAreaPtr->OemDesignVariable0 = 0; 
	}
	else
	{
    	SetupData.OemDesignVariable1 = 0; 		
		gPlatformNvsAreaPtr->OemDesignVariable1 = 0;
		
        switch(SetupData.IcePerfMode)
        {
            case VALUE_ICE_PERF_MODE_FULL:  	//Full Speed
                SetupData.OemDesignVariable0 = 5;
				gPlatformNvsAreaPtr->OemDesignVariable0 = 5;
                break;
				
            case VALUE_ICE_PERF_MODE_THERMAL:   //Best Experience
        		SetupData.OemDesignVariable0 = 2;
				gPlatformNvsAreaPtr->OemDesignVariable0 = 2;
                break;
				
            case VALUE_ICE_PERF_MODE_ACOUSTIC:  //Best Performance
            default: 
           	 SetupData.OemDesignVariable0 = 1;
				gPlatformNvsAreaPtr->OemDesignVariable0 = 1;
                break;
        }	
	}

    Status = SmmVariable->SmmSetVariable (L"Setup", &gOemSetupGuid, EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS, VariableSize, &SetupData);

    return Status;
}

EFI_STATUS
SetDptfFailSwSmiHandler (
    IN  EFI_HANDLE  DispatchHandle,
    IN  VOID        *Context        OPTIONAL,
    IN OUT VOID     *CommBuffer     OPTIONAL,
    IN OUT UINTN    *CommBufferSize OPTIONAL
    )
{
    static UINT32          PreviousPowerLimit1 = 0; 
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       Cpu = (UINTN)-1;
    EFI_SMM_VARIABLE_PROTOCOL   *SmmVariable = NULL;
    UINTN        VariableSize = sizeof (CPU_SETUP);
    UINT32       Attributes = 0;  
    CPU_SETUP    CpuSetup;
    

    Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if (Cpu == (UINTN)-1)
    {
        return Status;
    }

    Status = pSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
    
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    Status = SmmVariable->SmmGetVariable(L"CpuSetup", 
                            &gOemCpuSetupGuid, 
                            &Attributes, 
                            &VariableSize, 
                            &CpuSetup);
							
    if (EFI_ERROR (Status)) 
    {
        return Status;
    }
    
    if (gPlatformNvsAreaPtr == NULL)
        return Status;
    
    if(gPlatformNvsAreaPtr->DptfDriverStatus)
    {
        if (PreviousPowerLimit1)
            ConfigPL1Msr(PreviousPowerLimit1/1000);
    }
    else{
        PreviousPowerLimit1 = CpuSetup.PowerLimit1;
        ConfigPL1Msr(65);
    }
    
    return Status;
}

//----------------------------------------------------------------------------
// Procedure:   MmPciBase
//
// Description: This procedure will get PCIE address
//
// Input:   IN UINT32   Bus,
//	        IN UINT32   Device,
//	        IN UINT32   Function
//
// Output:  PcieAddress
//
//----------------------------------------------------------------------------
UINTN
MmPciBase (
    IN UINT32   Bus,
    IN UINT32   Device,
    IN UINT32   Function
    )
{
    UINTN PcieAddress;
    
    PcieAddress = 0xE0000000;
    if ((Bus <= 0xFF) && (Device <= 0x1F) && (Function <= 0x7))
    {
        //
        // Use local variable PcieAddress here. This library is for PEI\DXE\SMM
        // When PEI, the module variable can't be updated. Need a local variable to get the pcie base address + offset.
        //
        PcieAddress = PcieAddress + (UINTN) ((Bus << 20) + (Device << 15) + (Function << 12));
        return PcieAddress;
    }
    
    return 0;
}

//----------------------------------------------------------------------------
// Procedure:   GetThermalMemAddr
//
// Description: This function is called from SMM to set thermal
//
// Input:  VOID
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------
EFI_STATUS 
GetThermalMemAddr (VOID )
{
    EFI_STATUS  Status;
    UINTN       VariableSize    = sizeof (UINTN);
    UINTN       *ThermalAddr    = NULL;
    EFI_GUID    ThermalMemGuid  = THERMAL_MEM_GUID;
	PLATFORM_NVS_AREA_PROTOCOL  *pPlatformNvsAreaProtocol;		

    Status = pBS->LocateProtocol (
                            &gPlatformNvsAreaProtocolGuid,
                            NULL, 
                            (VOID **) &pPlatformNvsAreaProtocol);
							
    if (EFI_ERROR (Status))
    {
        return Status;
    }
	gPlatformNvsAreaPtr = pPlatformNvsAreaProtocol->Area;

    Status = pRS->GetVariable (L"ThermalMemAddr", &ThermalMemGuid, NULL, &VariableSize, &ThermalAddr);
    DEBUG((-1, "GetThermalMemAddr Status=%r\n", Status));
	
    if (EFI_ERROR (Status))
    {
        return Status;
    }

    ACPITHML = (ACPI_DRIVER_THERMAL_STRUCTURE*)ThermalAddr;
	
    return Status;
}
