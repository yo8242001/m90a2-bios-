//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPciDeviceInitRoutineLib.c
    This file provide whole NB devices Pci init routine for PciBus
    call out.

    This template just provide two example.
    If you want append or modify please follow below naming rule.

    1. Append CspNbPciInit prior to your particular device name.
    for example : CspNbPciInitPciRoot, CspNbPciInitXXX

**/

#include <Token.h>
#include <AmiDxeLib.h>
#include <PciBus.h>
#include <PciHostBridge.h>
#include <Setup.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/PciIo.h>
//#include <Protocol/AmiBoardInitPolicy.h>
#include <Library/AmiPciBusLib.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>
#include <Sb.h>
#include <AmiCspVariables.h>

typedef VOID (*DEVICE_PARSER)(
  IN  PCI_DEV_INFO    *Device,
  IN  BOOLEAN     *PciOutOfResHit
    
);

extern EFI_RUNTIME_SERVICES *pRS;
extern EFI_BOOT_SERVICES    *pBS;
extern BOOLEAN  gAtleastOneVideoFound;

// Function define in NbPciDeviceInitRoutineLib.c
BOOLEAN 
DoesDeviceUseMmio (
  IN  PCI_DEV_INFO          *Device,
  IN  PCI_BAR_TYPE          Type
);

VOID 
DisableDevResourceType (
  IN  PCI_DEV_INFO              *Device,
  IN  PCI_BAR_TYPE              Type
);

VOID 
EnableDisableResources (
  IN  PCI_DEV_INFO              *Device,
  IN  BOOLEAN                   *PciOutOfResHit
);

VOID 
ParseAllDevices(
  IN  PCI_BRG_INFO              *Bridge,
  IN  BOOLEAN                   *PciOutOfResHit,
  IN  DEVICE_PARSER             Parser
);

PCI_DEV_INFO *
GetRootBridge (
  IN  PCI_DEV_INFO      *Device
);

EFI_STATUS
EnableDisableDevices (
  IN  PCI_DEV_INFO              *Device,
  IN  BOOLEAN                   *PciOutOfResHit
);

EFI_STATUS 
DefaultPciOutOfResourceHandling (
  IN  PCI_DEV_INFO              *Device,
  IN  UINTN                     Count,
  IN  UINTN                     LowResType,
  IN  BOOLEAN                   **PciOutOfResHit
);


/**
    An OEM Device at PCIE Slots callback Function Sample
        
    @param  AMI_BOARD_INIT_PROTOCOL*
            UINTN*
            AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS
**/
EFI_STATUS 
EFIAPI
CspSbPciInitPcieSlots (
    IN AMI_BOARD_INIT_PROTOCOL               *This,
    IN UINTN                                 *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK    *ParameterBlock
)
{
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args    = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev     = (PCI_DEV_INFO*)Args->Param1;
    EFI_STATUS                      Status   = EFI_UNSUPPORTED;
    UINTN                           *Count;
    UINTN                           LowResType;
    BOOLEAN                         *PciOutOfResHit;

    //---------------------------------
    // Check if parameters passed are VALID.
    if( Args->Signature != AMI_PCI_PARAM_SIG ) return EFI_INVALID_PARAMETER;
    if( InitStep >= isPciMaxStep ) return EFI_INVALID_PARAMETER;
    

    // ==========================
    // !!!  Porting required !!!!
    // ==========================
    if (InitStep == isPciSkipDevice) {
        DEBUG((DEBUG_INFO, " isPciSkipDevice Condition.\n"));
    } // isPciSkipDevice

    if (InitStep == isPciSetAttributes) {
        DEBUG((DEBUG_INFO, " isPciSetAttributes Condition.\n"));
    } // isPciSetAttributes
    
    if (InitStep == isPciGetSetupConfig) {
        DEBUG((DEBUG_INFO, " isPciGetSetupConfig Condition.\n"));
    } // isPciGetSetupConfig
    
    if (InitStep == isPciQueryDevice) {
        DEBUG((DEBUG_INFO, " isPciQueryDevice Condition.\n"));
    } // isPciQueryDevice

    if (InitStep == isPciGetOptionRom) {
        DEBUG((DEBUG_INFO, " isPciGetOptionRom Condition.\n"));
    } // isPciGetOptionRom

    if (InitStep == isPciProgramDevice) {
        DEBUG((DEBUG_INFO, " isPciProgramDevice Condition.\n"));
    } // isPciProgramDevice
    
    if (InitStep == isPciOutOfResourcesCheck) {
        DEBUG((DEBUG_INFO, " isPciOutOfResourcesCheck Condition.\n"));
        DEBUG ((DEBUG_INFO,"%a:isPciOutOfResourcesCheck\n", __FUNCTION__));

        Count = (UINTN*)Args->Param2;
        LowResType = (UINTN)*((MRES_TYPE *)Args->Param3);
        PciOutOfResHit = (BOOLEAN*)Args->Param4;
        Status = DefaultPciOutOfResourceHandling (dev,*Count,LowResType,&PciOutOfResHit);

#if defined (AUTO_ENABLE_ABOVE_4G_PCI_DECODE_IN_OUT_OF_RESOURCES) && AUTO_ENABLE_ABOVE_4G_PCI_DECODE_IN_OUT_OF_RESOURCES == 1
        if (LowResType > rtIo32) {
            EFI_GUID      AmiNbSetupGuid = AMI_NB_SETUP_GUID;
            AMI_NB_SETUP  AmiNbSetup;
            UINTN         VariableSize;
            UINT32        VarAttributes = 0;

            //
            // Check if the module is enabled in Setup; if not - return EFI_UNSUPPORTED
            //
            if(!pRS || !pBS) return EFI_UNSUPPORTED;
            //
            // Get Setup Data.
            //
            VariableSize = sizeof(AMI_NB_SETUP);
            Status = pRS->GetVariable(
                              AMI_NB_SETUP_NAME,
                              &AmiNbSetupGuid,
                              &VarAttributes,
                              &VariableSize,
                              &AmiNbSetup
                              );
            ASSERT_EFI_ERROR(Status);

            if (AmiNbSetup.EnableAbove4GBMmio == 0) {
                DEBUG((DEBUG_INFO,"Enable above 4G decode\n"));
                AmiNbSetup.EnableAbove4GBMmio = 1;
                Status = pRS->SetVariable(
                            AMI_NB_SETUP_NAME,
                            &AmiNbSetupGuid,
                            VarAttributes,
                            VariableSize,
                            &AmiNbSetup);
                DEBUG((DEBUG_INFO,"System reset for new config\n"));
                if (!EFI_ERROR(Status)) {
                    pRS->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
                }
            }
        }
#endif
    } // isPciOutOfResourcesCheck

    return Status;
}
