//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSyncSetupData.c

**/
#include <Token.h>
#include <MeState.h>
#include <MeSetup.h>
#include <Library/IoLib.h>
#include <Library/MmPciLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/HobLib.h>
#include <Library/SpiAccessLib.h>
#include <SetupVariable.h>
#include <Register/SpiRegs.h>
#include <Register/FlashRegs.h>
#include <Register/PchRegs.h>
#include <TcssDataHob.h>
#include <DTbtDefinition.h>
#include <PchBdfAssignment.h>

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
EFI_GUID      SetupGuid = SETUP_GUID;

SETUP_DATA    gSetupData;

// Sync with PchSetup.c
VOID 
SyncDisplaySpiInformation(VOID)
{
    UINT32          FlashComponents;
    UINT32          PchSpiBar0;
    UINT32          Data32;
    
    PchSpiBar0 = MmioRead32 (MmPciBase (
                                DEFAULT_PCI_BUS_NUMBER_PCH,
                                PCI_DEVICE_NUMBER_PCH_SPI,
                                PCI_FUNCTION_NUMBER_PCH_SPI)
                                + R_SPI_CFG_BAR0) & ~(B_SPI_CFG_BAR0_MASK);
    
    // Read Descriptor offset 0x14 - To get number of components
    Data32 = 0x0;
    Data32 = Data32 | V_SPI_MEM_FDOC_FDSS_FSDM | 0x4;  // Signature section 0x0000 + offset 0x4 which points to Descriptor offset 0x14
    MmioWrite32 (PchSpiBar0 + R_SPI_MEM_FDOC, Data32);
        
    FlashComponents = SpiGetFlashComponentsNumber ();
    DEBUG ((DEBUG_INFO, "FlashComponents = 0x%.8x\n\n", FlashComponents));
               
    switch (FlashComponents) {
        case 0:
          gSetupData.TwoComponents = 0;
          break;
        case 1:
          gSetupData.TwoComponents = 1;
          break;
        default:
          break;
    }
}

void CheckTbtRpEn(void)
{
    UINT8   DTbtContollersNumber = PcdGet8(PcdDTbtControllerNumber);
    UINT8   ITbtRootPortsNumber = PcdGet8(PcdITbtRootPortNumber);
    UINT8   Index;
    TCSS_DATA_HOB     *SaTcssHob=NULL;
    
    //
    // Get status of each iTBT PCIe RP is enabled or not.
    //
    SaTcssHob = (TCSS_DATA_HOB *)GetFirstGuidHob(&gTcssHobGuid);
    if (SaTcssHob != NULL) {
        for (Index = 0; Index < MAX_ITBT_PCIE_PORT; Index++) {
            //
            // Check each iTBT PCIe RP is enabled or not.
            //
            gSetupData.ITbtPcieRootPortSupported[Index] = SaTcssHob->TcssData.ItbtPcieRpEn[Index];

            // Disable ITbtRootPort if out of ITbtRootPortsNumber.
            if (Index >= ITbtRootPortsNumber) {
                gSetupData.ITbtRootPort[Index] = 0;
            }
        }
    }

    // Disable DTbtController if out of DTbtContollersNumber.
    for (Index = 0; Index < MAX_DTBT_CONTROLLER_NUMBER; Index++) {
        if (Index >= DTbtContollersNumber) {
            gSetupData.DTbtController[Index] = 0;
        }
    }
}

/**
    

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID 
EFIAPI
AmiSyncSetupDataEvent (
    IN EFI_EVENT        Event,
    IN VOID             *Context )
{ 
    EFI_STATUS          Status;
    UINTN               SetupVariableSize;
    UINT32              Attributes = 0;
    UINT32              SpiBar;
    UINT32              Hsfs;
    ME_INFO_SETUP_DATA  MeInfoSetupData;
    UINTN               MeInfoVariableSize;
    UINT32              MeInfoVarAttr = 0;
    
    DEBUG((DEBUG_INFO, "AmiSyncSetupDataEvent Enter\n"));
    
    SetupVariableSize = sizeof (SETUP_DATA);
    Status = gRT->GetVariable (
                 L"Setup",
                 &SetupGuid,
                 &Attributes,
                 &SetupVariableSize,
                 &gSetupData
             );
    ASSERT_EFI_ERROR(Status);
    
    SyncDisplaySpiInformation();
    CheckTbtRpEn();
    
    Status = gRT->SetVariable (
                 L"Setup",
                 &SetupGuid,
                 Attributes,
                 SetupVariableSize,
                 &gSetupData
             );
    ASSERT_EFI_ERROR(Status);
    
    SpiBar = PciSegmentRead32(PCI_SEGMENT_LIB_ADDRESS(
                                 DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                                 DEFAULT_PCI_BUS_NUMBER_PCH,
                                 PCI_DEVICE_NUMBER_PCH_SPI,
                                 PCI_FUNCTION_NUMBER_PCH_SPI,
                                 R_SPI_CFG_BAR0)) & ~B_SPI_CFG_BAR0_MASK;
    
    Hsfs = MmioRead32(SpiBar + R_SPI_MEM_HSFSC);
    
    if ((Hsfs & B_SPI_MEM_HSFSC_FDOPSS) == 0) {
        MeInfoVariableSize = sizeof(ME_INFO_SETUP_DATA);
        Status = gRT->GetVariable(
                     L"MeInfoSetup",
                     &gMeInfoSetupGuid,
                     &MeInfoVarAttr,
                     &MeInfoVariableSize,
                     &MeInfoSetupData
                 );
        ASSERT_EFI_ERROR(Status);
        
        MeInfoSetupData.MeFirmwareInfo = ME_MODE_SECOVER;
        
        Status = gRT->SetVariable(
                     L"MeInfoSetup",
                     &gMeInfoSetupGuid,
                     MeInfoVarAttr,
                     MeInfoVariableSize,
                     &MeInfoSetupData
                 );
        ASSERT_EFI_ERROR(Status);
    }
    
    DEBUG((DEBUG_INFO, "AmiSyncSetupDataEvent Exist\n"));
}

EFI_STATUS
EFIAPI
AmiSyncSetupDataEntry (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
	EFI_STATUS		Status;
	EFI_EVENT       EndOfDxeEvent;

    DEBUG((DEBUG_INFO, "[AmiSyncSetupData.c] AmiSyncSetupData Entry\n"));   

    Status = gBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    AmiSyncSetupDataEvent,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &EndOfDxeEvent
                    );
    ASSERT_EFI_ERROR(Status);    

    return Status;
}
