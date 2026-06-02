//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************

/** @file OemBoardSmi.c
    Provide functions to register and handle Sleep SMI
    functionality.  

**/

#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <SbSetupData.h>
//#include <Library/PmcLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmmPowerButtonDispatch2.h>
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
#include <Sb.h>
#include <Register/PmcRegs.h>
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
#include <Library/PmcLib.h>
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++


//#define PCH_CFL_LP_GPIO_GPP_D1_MEMADDR         0xFD6D020C   

#define AMI_SMM_SX_DISPATCH_PROTOCOL           EFI_SMM_SX_DISPATCH2_PROTOCOL
#define AMI_SMM_SX_DISPATCH_CONTEXT            EFI_SMM_SX_REGISTER_CONTEXT
#define SMM_CHILD_DISPATCH_SUCCESS             EFI_SUCCESS

#define AMI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL EFI_SMM_POWER_BUTTON_DISPATCH2_PROTOCOL
#define AMI_SMM_POWER_BUTTON_DISPATCH_CONTEXT  EFI_SMM_POWER_BUTTON_REGISTER_CONTEXT

//[AMICE] Update "After Power Loss" action Start

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
SETUP_DATA                      SetupData;

//EIP581809 >>>
EFI_STATUS 
GetThermalMemAddr (
    VOID
    );

EFI_STATUS
SetDptfFailSwSmiHandler (
    IN  EFI_HANDLE  DispatchHandle,
    IN  VOID        *Context        OPTIONAL,
    IN OUT VOID     *CommBuffer     OPTIONAL,
    IN OUT UINTN    *CommBufferSize OPTIONAL
    );
//EIP581809 <<<

////<AMI_PHDR_START>
////----------------------------------------------------------------------------
//// Procedure:   AfterG3
//// Description: Oem After G3 routine.
////----------------------------------------------------------------------------
//
//VOID AfterG3(VOID)
//{
//    UINT32                PchPwrmBase;
//
//    PchPwrmBase = PmcGetPwrmBase ();
//    if(SetupData.AC_Support == 2){
//        MmioAnd32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, ~B_PMC_PWRM_GEN_PMCON_A_PWR_FLR);
//        MmioOr8 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, B_PMC_PWRM_GEN_PMCON_A_AFTERG3_EN);
//    }
//}
//[AMICE] Update "After Power Loss" action End

/**
 * Enable PciWake , pay attention to that the function will be used in SMM .
 */
//VOID EnablePciWake (BOOLEAN IsS5)
//{   
//    if(SetupData.LEMWakeOnLanS5 == 2){
//        //-SET_IO32_PM(0x0, BIT14);
//        SET_IO32_PM(0x0, BIT30);
//    }
//    else{
//        //-SET_IO32_PM(0x0, BIT14);
//        RESET_IO32_PM(0x0, BIT30);
//    }
//}

//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
#if Project_Type != 0	//EIP603746* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. 
VOID RtkLan_Wake_Enable(VOID)
{
    UINT8 Data = 0;

//EIP574776 [USI][Lenovo-AIO][M90a-2] M838z2 07A wake on lan test fail. >>  
    Data = BRAM_Read_Data(0x19);
    Data |= 0x02;  // Enable WOL
    BRAM_Write_Data(0x19, Data);
//EIP574776 [USI][Lenovo-AIO][M90a-2] M838z2 07A wake on lan test fail. <<
    
    //Set GPD2 GPE0 enable
    IoOr8((ACPI_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_31_0), 0x04);
}

VOID RtkLan_Wake_Disable(VOID)
{
    UINT8 Data = 0;

//EIP574776 [USI][Lenovo-AIO][M90a-2] M838z2 07A wake on lan test fail. >>        
    Data = BRAM_Read_Data(0x19);
    Data &= 0xFD;  // Disable WOL
    BRAM_Write_Data(0x19, Data);
//EIP574776 [USI][Lenovo-AIO][M90a-2] M838z2 07A wake on lan test fail. <<

    //Set GPD2 GPE0 disable
    IoAnd8((ACPI_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_31_0), 0xFB);
}
#endif

VOID Wol_S5()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarSize = 0;
    SETUP_DATA              SetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    UINTN                   SetupDataSize;
    UINT32                  VariableAttribute;
//EIP603746- #if Project_Type != 1   //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan”set Disabled, can't wake up in S4.
    UINT32                  PchPwrmBase = PCH_PWRM_BASE_ADDRESS;
    UINT32                  PmConA;
//EIP603746- #endif
    UINT8 Data = 0;
    
    SetupDataSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", 
            &gSetupGuid, 
            &VariableAttribute,      
            &SetupDataSize,
            &SetupData);      
    if (EFI_ERROR(Status)) return;

//EIP603746 >>* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. >>    
#if Project_Type != 0	
    if (2==SetupData.OemBoardID || 4==SetupData.OemBoardID) { // M838z
		if(SetupData.LEMWakeOnLanS5 != 2)   //0 : Primary  1: Automatic  2:Disable    
			RtkLan_Wake_Enable();       
		else
			RtkLan_Wake_Disable();
    }
	else {
#endif		
		PmConA = MmioRead32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);

		if(SetupData.LEMWakeOnLanS5 != 2)   //0 : Primary  1: Automatic  2:Disable
			PmConA |= (UINT32) B_PMC_PWRM_GEN_PMCON_A_AG3_PP_EN;
		else
			PmConA &= (UINT32) ~(B_PMC_PWRM_GEN_PMCON_A_AG3_PP_EN | B_PMC_PWRM_GEN_PMCON_A_SX_PP_EN);
		
		MmioWrite32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, PmConA);
#if Project_Type != 0	
	}
#endif		
//EIP603746 <<* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. <<
    
    return;
}

VOID Clear_En_PME()
{

    // Clear PME_B0_STS and PME_STS, then Set PME_B0_EN and PME_EN
    WRITE_IO32_PM(R_ACPI_IO_GPE0_STS_127_96, 0xFFFFFFFF);       // 0x6C
    WRITE_IO32_PM(R_ACPI_IO_GPE0_EN_127_96, READ_IO32_PM(R_ACPI_IO_GPE0_EN_127_96) | BIT16 | BIT13 | BIT11);   // 0x7C          

    return;
}
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   AfterPowerlossLastStatePatch
// Description: Patch for After Power Loss "Last State" option patch
//----------------------------------------------------------------------------
VOID AfterPowerlossLastStatePatch()
{
    EFI_STATUS  Status;    
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    EFI_GUID    gSetupGuid = SETUP_GUID;

    Status = pRS->GetVariable (L"Setup",&gSetupGuid,NULL,&VariableSize,&SetupData );

    switch(SetupData.AC_Support)
    {
    case 0:
        PmcSetPlatformStateAfterPowerFailure (0); // AfterG3 = S0
        break;
    case 1:
    case 2:
        PmcSetPlatformStateAfterPowerFailure (1); // AfterG3 = S5
        break;
    }   
}
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++

//EIP577017 [Lenovo][USI][M90a-2] Send command to EC when system entering hibernation for PWR LED behavior >>++
VOID Notify_S4_LED()
{
    IoWrite8(0x66, 0x9A);
}
//EIP577017 [Lenovo][USI][M90a-2] Send command to EC when system entering hibernation for PWR LED behavior <<++

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   S1SleepSmiOccurred
// Description: Oem Sleep SMI handler for S1
//----------------------------------------------------------------------------

EFI_STATUS S1SleepSmiOccurred (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL )
{
    DEBUG((DEBUG_INFO, "[OemSmi.c] S1 SleepSmiOccurred Entry().\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**

    return SMM_CHILD_DISPATCH_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   S3SleepSmiOccurred
// Description: Oem Sleep SMI handler for S3
//----------------------------------------------------------------------------

EFI_STATUS S3SleepSmiOccurred (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL )
{
//    UINT32                Data32 = 0;


//EIP569186 [USI][Lenovo-AIO][M90a-2] Disabled Hyper Smart Fan Control before entering S3 >>+   
    UINT8                 SmartFan = 0; 
    DEBUG((DEBUG_INFO, "[OemSmi.c] S3 SleepSmiOccurred Entry().\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**
    
	IoWrite8(0x80,0x73);
	
    ITE_SIO_ENFG();
    SmartFan = BRAM_Read_Data(0x0F);
    SmartFan &= (~BIT0);
    BRAM_Write_Data(0x0F, SmartFan);
    ITE_SIO_EXFG();
//EIP569186 [USI][Lenovo-AIO][M90a-2] Disabled Hyper Smart Fan Control before entering S3 <<+       

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    AfterPowerlossLastStatePatch();
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
//EIP603746 >>*//EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. >>
#if Project_Type != 0
//	Wol_S5();
{ //For M838z Realtek LAN WOL
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              SetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    UINTN                   SetupDataSize;
    UINT32                  VariableAttribute;
	
    SetupDataSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", 
            &gSetupGuid, 
            &VariableAttribute,      
            &SetupDataSize,
            &SetupData);      
    ASSERT(EFI_ERROR(Status));
    if (2==SetupData.OemBoardID || 4==SetupData.OemBoardID) { // M838z
		RtkLan_Wake_Enable();
	}
}
#endif
//EIP603746 <<* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. <<
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<
    
//    AfterG3(); //[AMICE] Update "After Power Loss" action +
//    Data32 = MmioRead32(PCH_CFL_LP_GPIO_GPP_D1_MEMADDR);
//    Data32 |= BIT1;
//    MmioWrite32(PCH_CFL_LP_GPIO_GPP_D1_MEMADDR,Data32);
//    
//    EnablePciWake(TRUE); //EIP427388 [Lenovo-DT][AVC][M630e] Can't WOL from S3/S4/S5/G3. +
    return SMM_CHILD_DISPATCH_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   S4SleepSmiOccurred
// Description: Oem Sleep SMI handler for S4
//----------------------------------------------------------------------------

EFI_STATUS S4SleepSmiOccurred (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL )
{
    DEBUG((DEBUG_INFO, "[OemSmi.c] S4 SleepSmiOccurred Entry().\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**

    IoWrite8(0x80,0x74);

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    AfterPowerlossLastStatePatch();
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
	Clear_En_PME();
	
//EIP603746 >>* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. >>
#if Project_Type != 0
{ //For M838z Realtek LAN WOL
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              SetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    UINTN                   SetupDataSize;
    UINT32                  VariableAttribute;
	
    SetupDataSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", 
            &gSetupGuid, 
            &VariableAttribute,      
            &SetupDataSize,
            &SetupData);      
    ASSERT(EFI_ERROR(Status));
    if (2==SetupData.OemBoardID || 4==SetupData.OemBoardID) { // M838z
		RtkLan_Wake_Enable();
	}
}
#endif
//EIP603746 <<* //EIP591922 [USI][Lenovo-AIO][M90a-2]Wake Up on Lan!¡Lset Disabled, can't wake up in S4. <<
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<

//EIP577017 [Lenovo][USI][M90a-2] Send command to EC when system entering hibernation for PWR LED behavior >>++
	Notify_S4_LED();
//EIP577017 [Lenovo][USI][M90a-2] Send command to EC when system entering hibernation for PWR LED behavior <<++
//    AfterG3(); //[AMICE] Update "After Power Loss" action +   
//    EnablePciWake(TRUE);
    return SMM_CHILD_DISPATCH_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   S5SleepSmiOccurred
// Description: Oem Sleep SMI handler for S5
//----------------------------------------------------------------------------

EFI_STATUS S5SleepSmiOccurred (
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL )
{

    EFI_STATUS  Status = EFI_SUCCESS;

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    AfterPowerlossLastStatePatch();
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    DEBUG((DEBUG_INFO, "[OemBoardSmi.c] S5 SleepSmiOccurred Entry().\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
    Wol_S5();
    Clear_En_PME();
//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<
	
//    AfterG3(); //[AMICE] Update "After Power Loss" action +   
//    EnablePciWake(TRUE); //EIP427388 [Lenovo-DT][AVC][M630e] Can't WOL from S3/S4/S5/G3. +
    return SMM_CHILD_DISPATCH_SUCCESS;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   PowerButtonActivated
// Description: Oem Powerbutton SMI handler
//----------------------------------------------------------------------------
EFI_STATUS
PowerButtonActivated(
    IN EFI_HANDLE                               DispatchHandle,
    IN AMI_SMM_POWER_BUTTON_DISPATCH_CONTEXT    *DispatchContext
    )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DEBUG((DEBUG_INFO, "[OemBoardSmi.c] PowerButtonActivated.\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    AfterPowerlossLastStatePatch();
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
//    AfterG3();
//    EnablePciWake(TRUE); //EIP427388 [Lenovo-DT][AVC][M630e] Can't WOL from S3/S4/S5/G3. +
    return  Status;
}

//----------------------------------------------------------------------------
// Procedure:   InSmmFunction
//
// Description: This function is called from SMM during SMM registration.
//
// Input:
//  IN EFI_HANDLE       ImageHandle
//  IN EFI_SYSTEM_TABLE *SystemTable
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------

EFI_STATUS InSmmFunction (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      hS1Smi;
    EFI_HANDLE                      hS3Smi;
    EFI_HANDLE                      hS4Smi;
    EFI_HANDLE                      hS5Smi;
    AMI_SMM_SX_DISPATCH_PROTOCOL    *SxDispatch;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *pSwDispatch = NULL;

    AMI_SMM_SX_DISPATCH_CONTEXT     S1DispatchContext = {SxS1, SxEntry};
    AMI_SMM_SX_DISPATCH_CONTEXT     S3DispatchContext = {SxS3, SxEntry};
    AMI_SMM_SX_DISPATCH_CONTEXT     S4DispatchContext = {SxS4, SxEntry};
    AMI_SMM_SX_DISPATCH_CONTEXT     S5DispatchContext = {SxS5, SxEntry};
    
    EFI_HANDLE                      hPowerButton;
    AMI_SMM_POWER_BUTTON_DISPATCH_PROTOCOL  *pPowerButton;
    AMI_SMM_POWER_BUTTON_DISPATCH_CONTEXT    PowerButtonContext = {EfiPowerButtonEntry};
// EIP581809 >>
    EFI_SMM_SW_REGISTER_CONTEXT     SwContext;
    EFI_HANDLE                      Handle;
// EIP581809 <<

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;
        
    Status = pSmst->SmmLocateProtocol( &gEfiSmmSxDispatch2ProtocolGuid , \
                                       NULL, \
                                       &SxDispatch );

    if (EFI_ERROR(Status)) return Status;
    Status = pSmst->SmmLocateProtocol(&gEfiSmmSwDispatch2ProtocolGuid, NULL, &pSwDispatch);

    if (EFI_ERROR(Status)) return EFI_SUCCESS;

    // Register Sleep SMI Handlers
    Status = SxDispatch->Register( SxDispatch, \
                                   S1SleepSmiOccurred, \
                                   &S1DispatchContext, \
                                   &hS1Smi );
    
    if (EFI_ERROR(Status)) return Status;

    Status = SxDispatch->Register( SxDispatch, \
                                   S3SleepSmiOccurred, \
                                   &S3DispatchContext, \
                                   &hS3Smi );

    if (EFI_ERROR(Status)) return Status;

    Status = SxDispatch->Register( SxDispatch, \
                                   S4SleepSmiOccurred, \
                                   &S4DispatchContext, \
                                   &hS4Smi );

    if (EFI_ERROR(Status)) return Status;

    Status = SxDispatch->Register( SxDispatch, \
                                   S5SleepSmiOccurred, \
                                   &S5DispatchContext, \
                                   &hS5Smi );

    if (EFI_ERROR(Status)) return Status;
    
    //register Powerbutton smi!!!
    Status = pSmst->SmmLocateProtocol(
        &gEfiSmmPowerButtonDispatch2ProtocolGuid,
        NULL,
        &pPowerButton
    );

    DEBUG((DEBUG_INFO, "[OemSmi.c] gEfiSmmPowerButtonDispatch2ProtocolGuid:%r.\n", Status)); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**
    if (!EFI_ERROR(Status)) {
        Status = pPowerButton->Register(
                        pPowerButton,
                        (EFI_SMM_HANDLER_ENTRY_POINT2)PowerButtonActivated,
                        &PowerButtonContext,
                        &hPowerButton);
        DEBUG((DEBUG_INFO, "[OemSmi.c] Register PowerButtonActivated:%r.\n", Status)); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**
    }
    
    //EIP581809 >>>
    SwContext.SwSmiInputValue = SetDptfFailSwSmi;
    Status = pSwDispatch->Register (pSwDispatch, (EFI_SMM_HANDLER_ENTRY_POINT2)SetDptfFailSwSmiHandler, &SwContext, &Handle);
    if (EFI_ERROR(Status))
    {
        return Status;
    }
    //EIP581809 <<<
    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemSmiEntry
//
// Description: This function is the entry point for SMM. This function
//              initializes the OEM Power Loss function in Sleep and power button smi occure.
//
// Notes:       This function could initialize OEM for anything.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS OemSmiEntry(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{

////[AMICE] Update "After Power Loss" action Start
//    UINTN                   DataSize = 0;
//    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
//    EFI_STATUS              Status = EFI_SUCCESS;
    InitAmiLib( ImageHandle, SystemTable ); //Fix CPU exception
//    DataSize = sizeof(SETUP_DATA);
//    Status = pRS->GetVariable(L"Setup", &gEfiSetupGuid, NULL, &DataSize, &SetupData);
////[AMICE] Update "After Power Loss" action End    
    
    DEBUG((DEBUG_INFO, "[OemSmi.c] OemSmiEntry Entry\n")); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE**
    

    GetThermalMemAddr (); // EIP581809
    
    return InitSmmHandler( ImageHandle, SystemTable, InSmmFunction, NULL );
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
