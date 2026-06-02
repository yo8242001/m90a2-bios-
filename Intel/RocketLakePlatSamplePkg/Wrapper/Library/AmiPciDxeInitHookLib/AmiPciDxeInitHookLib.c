//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiPciDxeInitHookLib.c
    Provide hook function for PciDxeInit driver

*/

#include <PciBus.h>
#include <Protocol/AmiBoardInitPolicy.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <SetupVariable.h>

BOOLEAN    IsGetRomDone = FALSE;
UINT64     TempRomSize = 0;
VOID       *TempRomImage = NULL;


EFI_STATUS
EFIAPI
SkipDg1OpRomActive (
    IN VOID              *This,
    IN UINTN             *Function,
    IN OUT VOID          *ParameterBlock
)
{
    // Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev = (PCI_DEV_INFO*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = &dev->PciIo;
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    UINTN                           Segment;
    UINTN                           Bus;
    UINTN                           Device;
    UINTN                           PciFunc;    
    UINTN                           SaSetupSize;
    SA_SETUP                        SaSetup;

    // Check if parameters passed are VALID
    if (Args->Signature != AMI_PCI_PARAM_SIG) return EFI_INVALID_PARAMETER;
    if (InitStep >= isPciMaxStep) return EFI_INVALID_PARAMETER;
    if (dev == NULL) return Status;

    PciIo->GetLocation (
             PciIo,
             &Segment,
             &Bus,
             &Device,
             &PciFunc
             );    
    if ((Bus == 0) || (dev->Class.BaseClassCode != PCI_CL_DISPLAY)) {
        return EFI_UNSUPPORTED;
    }

    if (InitStep == isPciGetOptionRom) {
        SaSetupSize = sizeof (SA_SETUP);
        Status = gRT->GetVariable(
                        L"SaSetup",
                        &gSaSetupVariableGuid,
                        NULL,
                        &SaSetupSize,
                        &SaSetup
                        );
        if (EFI_ERROR(Status)) return EFI_UNSUPPORTED;

        if ((PciIo->RomImage != NULL) && 
            (PciIo->RomSize != 0) &&
            (SaSetup.PrimaryDisplay == 0 || SaSetup.PrimaryDisplay == 4)) {
            
            if (IsGetRomDone) {
                DEBUG((DEBUG_INFO, " Assume no multiple isPciGetOptionRom step.\n"));
                ASSERT (FALSE);
                return EFI_UNSUPPORTED;
            }
            //
            // When Primary Display is HG/IGD, skip DG1 option rom, both EFI & Legacy option ROM.
            //            
            DEBUG((DEBUG_INFO, " Skip DG1 Option ROM at Dev[B%X|D%X|F%X]\n", Bus, Device, PciFunc));
            //
            // Let Pci RomImage and its size pass to a temporary space.
            //
            TempRomImage = PciIo->RomImage;
            TempRomSize = PciIo->RomSize;
            IsGetRomDone = TRUE;
            DEBUG((DEBUG_INFO, " Original DG1 RomImage = %x, RomSize = %x\n", (UINTN)TempRomImage, TempRomSize));

            //
            // Clear RomImage and its size, then PciBus driver will not execute its OptionRom.
            //
            PciIo->RomImage = NULL;
            PciIo->RomSize = 0;
            Status = EFI_SUCCESS;
        }
        else {
            IsGetRomDone = FALSE;
            Status = EFI_UNSUPPORTED;
        }

    } // isPciGetOptionRom

    if (InitStep == isPciProgramDevice) {
        if (IsGetRomDone) {
            //
            // Restore Pci RomImage and Size from temporary space.
            //
            PciIo->RomImage = TempRomImage;
            PciIo->RomSize = TempRomSize;
            DEBUG((DEBUG_INFO, " Restore DG1 RomImage = %x, RomSize = %x\n", (UINTN)PciIo->RomImage, PciIo->RomSize));
            
            //
            // Clear Temporary data.
            //
            IsGetRomDone = FALSE;
            TempRomImage = NULL;
            TempRomSize = 0;
            
            Status = EFI_SUCCESS;
        }
    } // isPciProgramDevice

    return Status;
}
