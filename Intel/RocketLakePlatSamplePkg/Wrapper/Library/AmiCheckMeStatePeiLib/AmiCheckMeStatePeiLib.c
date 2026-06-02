//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCheckMeStatePeiLib.c
    This library is to check ME state to determine whether it shall add 500ms delay or not.
*/

#include <AmiPchRegsSpi.h>
#include <AmiSetupVariable.h>
#include <Register/HeciRegs.h>
#include <Library/IoLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Register/MeRegs.h>
#include <Register/PchRegs.h>
#include <AmiPchBdfAssignment.h>

EFI_STATUS 
EFIAPI 
AmiCheckMeStatePeiConstructor(
    IN EFI_PEI_FILE_HANDLE		FileHandle,
    IN CONST EFI_PEI_SERVICES 	**PeiServices
)
{
    EFI_STATUS                          Status;
    HECI_FWS_REGISTER                   MeFirmwareStatus;
    UINT32                              SpiBar;
    UINT32                              Hsfs;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *VariableServices;
    ME_SETUP                            MeSetup;
    UINTN                               MeSetupSize;
    
    DEBUG((DEBUG_INFO, "AmiCheckMeStatePeiConstructor()\n"));
    
    Status = PeiServicesLocatePpi(
               &gEfiPeiReadOnlyVariable2PpiGuid,
               0,
               NULL,
               (VOID **)&VariableServices
               );
    ASSERT_EFI_ERROR(Status);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    MeSetupSize = sizeof(ME_SETUP);
    
    ZeroMem((VOID *)&MeSetup, MeSetupSize);
    
    VariableServices->GetVariable(
                                 VariableServices,
                                 L"MeSetup",
                                 &gMeSetupVariableGuid,
                                 NULL,
                                 &MeSetupSize,
                                 &MeSetup
                                 );
     
    SpiBar = PciSegmentRead32(PCI_SEGMENT_LIB_ADDRESS(
                                 DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                                 DEFAULT_PCI_BUS_NUMBER_PCH,
                                 PCI_DEVICE_NUMBER_PCH_SPI,
                                 PCI_FUNCTION_NUMBER_PCH_SPI,
                                 R_SPI_CFG_BAR0)) & ~B_SPI_CFG_BAR0_MASK;

    MeFirmwareStatus.ul = PciSegmentRead32(PCI_SEGMENT_LIB_ADDRESS(ME_SEGMENT, ME_BUS, ME_DEVICE_NUMBER, HECI_FUNCTION_NUMBER, R_ME_HFS));
    
    Hsfs = MmioRead32(SpiBar + R_SPI_MEM_HSFSC);
    
    if ((MeFirmwareStatus.r.CurrentState != ME_STATE_NORMAL) || 
            ((Hsfs & B_SPI_MEM_HSFSC_FDOPSS) == 0)||
            (MeSetup.MeFwDowngrade == 1)) {
        MicroSecondDelay(500 * 1000);
    }

    return EFI_SUCCESS;
}
