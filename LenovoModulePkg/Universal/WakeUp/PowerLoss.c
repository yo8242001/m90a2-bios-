//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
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
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: \Lenovo\WakeupEvent\PowerLossFun\PowerLoss.c $
//
//******************************************************************************
// Revision History
// ----------------
//******************************************************************************
#include <AmiPeiLib.h>
#include <Hob.h>
#include <Token.h>
#include <AmiLib.h>
#include <ppi\PCICfg.h>
#include <ppi\CpuIo.h>
#include <ppi\CspLibPpi.h>
#include <ppi\ReadOnlyVariable.h>
#include <Library\LEMCSPLib.h>
#include <Setup.h>
//GDBG+>>
#include <AmiCspLib.h>
#include "Ppi\LEMPostFlagPpi.h"
//GDBG+<<

//static EFI_GUID gEfiPeiReadOnlyVariablePpiGuid = EFI_PEI_READ_ONLY_VARIABLE_PPI_GUID;
EFI_GUID gEfiSetupGuid = SETUP_GUID;
CHAR16 gSetupVariable[] = L"Setup";

//-#define LPC_BUS_NUM 0x00
//-#define LPC_DEV_NUM 0x1f
//-#define LPC_FUN_NUM 0x00
//-#define ICH_REG_GEN_PMCON_3 0xA4
 
/**
    Procedure:   ShutDownSystem
    Description:  
    
    @param[in]EFI_PEI_SERVICES       **PeiServices,
    @param[in]EFI_PEI_CPU_IO_PPI     *CpuIo
    
    @retval 

**/
VOID
ShutDownSystem(
  IN EFI_PEI_SERVICES       **PeiServices,
  IN EFI_PEI_CPU_IO_PPI     *CpuIo
	)
{
    //
    //Set flag recored in CMOS
    CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x72, CMOS_POWER_LOSS_FLAG ); //J_20091112_047 ++ 
    CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x73, CMOS_POWER_LOSS_FLAG ); //J_20091112_047 ++ 

    LemSBLibShutDown();
	return ;
}
 
//GDBG+>>
/**
Procedure:   LEMACPowerLossFlagPeiFunction

Description: PPI Notify

Input:       IN EFI_PEI_SERVICES  **PeiServices,
             IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
             IN VOID                      *Ppi

Output:      EFI_STATUS

**/
#if defined LEMFAST_BOOT_SUPPORT && LEMFAST_BOOT_SUPPORT == 1
EFI_STATUS 
LEMACPowerLossFlagPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices
){
    EFI_STATUS          Status = EFI_SUCCESS;
    LEM_POST_FLAG_PPI   *LemPostFlagPpi = NULL;
    UINT8               LEMAfterG3 = 0;

    PEI_TRACE((-1, PeiServices, "[LEMACPowerLossFlagPeiFunction] entry\n"));
    LEM_DEBUG (( DEBUG_INFO , "[LEM] LEMACPowerLossFlagPeiFunction entry \n"));
    
    Status = (*PeiServices)->LocatePpi(
              PeiServices,
              &gEfiLemPostFlagPpiGuid,
              0,
              NULL,
              &LemPostFlagPpi
             );
    if(EFI_ERROR(Status)) return Status;

//NEED OEM+ODM Porting!!!
/* 
// AMD MyrtleQogir sample
    if (AmdFchMmioRead8(AMD_FCH_PMIO_MMIO, FCH_PMIOA_REG5B) & 0x0F){
        LEMAfterG3 = 0;
    }
    else{
        LEMAfterG3 = 1;
    }

// Intel WHL sample  
    if ((MmioRead32 (PCH_PWRM_BASE_ADDRESS + R_PMC_PWRM_GEN_PMCON_A) & B_PMC_PWRM_GEN_PMCON_A_SUS_PWR_FLR)) {
        LEMAfterG3 = 1 ;
        //
        // BIOS clears this bit by writing a '1' to it.
        // Take care of other fields, so we don't clear them accidentally.
        //
        MmioAndThenOr8 (
          PCH_PWRM_BASE_ADDRESS + R_PMC_PWRM_GEN_PMCON_A + 2,
          (UINT8) ~(B_PMC_PWRM_GEN_PMCON_A_MS4V >> 16),
          B_PMC_PWRM_GEN_PMCON_A_SUS_PWR_FLR >> 16
          );
    } else {
        LEMAfterG3 = 0 ;
    }
*/

    POST_FLAG_WRITE_MARCO(LemPostFlagPpi, LEMAfterG3, sizeof(UINT8),&LEMAfterG3);

    return  Status;
}
#endif
//GDBG+<<

/**
    Procedure:   PeiAcPowerLossInit
    Description:  Run after Memory detect, It just used IO to get last state in fact;
    
    @param[in]EFI_PEI_SERVICES       **PeiServices,
    @param[in]EFI_FFS_FILE_HEADER       *FfsHeader,
    
    @retval EFI_STATUS

**/
EFI_STATUS
PeiAcPowerLossInit(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
  )
{
    EFI_STATUS          Status;
    SETUP_DATA          SetupData;
    UINTN               VariableSize;
//    UINT8               Data8;
    EFI_PEI_CPU_IO_PPI  *CpuIo;
    EFI_PEI_PCI_CFG2_PPI *PciCfg;
    UINT8               Data = 0;
    EFI_PEI_READ_ONLY_VARIABLE_PPI	*ReadOnlyVariable;

//GDBG+>>
    
    LEM_DEBUG (( DEBUG_VERBOSE , "PeiAcPowerLossInit Entry\n"));
    
#if defined LEMFAST_BOOT_SUPPORT && LEMFAST_BOOT_SUPPORT == 1
    LEMACPowerLossFlagPeiFunction(PeiServices);
#endif
//GDBG+<<
    
    CpuIo = (*PeiServices)->CpuIo;
    PciCfg = (*PeiServices)->PciCfg;

    Status = (*PeiServices)->LocatePpi(
            PeiServices,
            &gEfiPeiReadOnlyVariablePpiGuid,
            0,
            NULL,
            &ReadOnlyVariable		
            );
    ASSERT_PEI_ERROR(PeiServices, Status);

    VariableSize = sizeof(SETUP_DATA);

    Status = ReadOnlyVariable->PeiGetVariable(
            PeiServices,
            gSetupVariable,
            &gEfiSetupGuid,
            NULL,
            &VariableSize,
            &SetupData
            );
    if ( EFI_ERROR(Status))	return Status;

//--------------------------------------
//because SB.SD already has it.
/*
//temp
    //
    // Indicate First AC connection boot
    //
    PciCfg->Read(PeiServices, PciCfg, EfiPeiPciCfgWidthUint8,
                    (LPC_BUS_NUM << 24 | LPC_DEV_NUM << 16 | LPC_FUN_NUM << 8 | ICH_REG_GEN_PMCON_3),
                    &Data8);

    if (!(Data8 & 0x02) ) {
        CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x72, CMOS_POWER_LOSS_FLAG ); //J_20091112_047 ++ 
        CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x73, 0x00 ); //J_20091112_047 ++ 
        Data8 = (Data8 & 0xfe); //AFTERG3_EN bit0
        PciCfg->Write (PeiServices,PciCfg, EfiPeiPciCfgWidthUint8, // Width
                        (LPC_BUS_NUM << 24 | LPC_DEV_NUM << 16 | LPC_FUN_NUM << 8 | ICH_REG_GEN_PMCON_3),  // Register
                        &Data8);
        return ;
    } else {
        Data8 = (Data8 & 0xfe) | 0x02;  //status of AC power.
        PciCfg->Write (PeiServices,PciCfg, EfiPeiPciCfgWidthUint8, // Width
                        (LPC_BUS_NUM << 24 | LPC_DEV_NUM << 16 | LPC_FUN_NUM << 8 | ICH_REG_GEN_PMCON_3),  // Register
                        &Data8);
    }

    if (SetupData.AC_Support == 0){ //power off	
		ShutDownSystem(PeiServices,CpuIo);
    } 
    else if (SetupData.AC_Support == 1)
    { //power on
    } 
    else if (SetupData.AC_Support == 2)
    { //last state
	    CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x72, CMOS_POWER_LOSS_FLAG); //J_20091112_047 ++ 
        if(CMOS_POWER_LOSS_FLAG == (CpuIo->IoRead8 ( PeiServices, CpuIo, 0x73))){ //J_20091112_047 ++ 
            ShutDownSystem(PeiServices, CpuIo);
        }
    }//end if 
*/
//------------------------------------------------------------------

    //Clear flag recored in CMOS
    CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x72, CMOS_POWER_LOSS_FLAG ); //J_20091112_047 ++ 
    CpuIo->IoWrite8 ( PeiServices, CpuIo, 0x73, 0x00 );  //J_20091112_047 ++ 

    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
