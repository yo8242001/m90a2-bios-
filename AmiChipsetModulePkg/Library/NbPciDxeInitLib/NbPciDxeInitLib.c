//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbPciDxeInitLib.c
    This file provide whole NB devices Pci init routine for PciBus
    call out.

    This template just provide two example.
    If you want append or modify please follow below naming rule.

    1. Append CspNbPciInit prior to your particular device name.
    for example : CspNbPciInitPciRoot, CspNbPciInitXXX

**/

#include <AmiDxeLib.h>
#include <Token.h>
#include <PciBus.h>
#include <PciHostBridge.h>
#include <SetupVariable.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/PciIo.h>
#include <Protocol/AmiBoardInitPolicy.h>
#include <Library/AmiPciBusLib.h>
#include <Nb.h>
#include <PlatformBoardId.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/AmiCsmOpromPolicy.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PciLib.h>
#include <Library/AmiBoardInfoLib.h>
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
#include <Register/SaRegsHostBridge.h>
#endif
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

typedef struct {
  BOOLEAN    isGetRomDone;
  ///
  /// The size, in bytes, of the ROM image.
  ///
  UINT64     RomSize;
  ///
  /// A pointer to the in memory copy of the ROM image. The PCI Bus Driver is responsible 
  /// for allocating memory for the ROM image, and copying the contents of the ROM to memory. 
  /// The contents of this buffer are either from the PCI option ROM that can be accessed 
  /// through the ROM BAR of the PCI controller, or it is from a platform-specific location. 
  /// The Attributes() function can be used to determine from which of these two sources 
  /// the RomImage buffer was initialized.
  /// 
  VOID       *RomImage;
} NB_PEGROM_TEMPORARY;

typedef enum {
  IGD               = 0,
  PEG,
  PCI,
  AUTO,
  SG,
  DISPLAY_DEVICE_MAX
} SETUP_PRIMARY_DISPLAY_SELECTION;

BOOLEAN ExecuteUefiRom(PCI_DEV_INFO *Dev)
{
    EFI_STATUS Status;
    AMI_OPROM_POLICY_PROTOCOL *AmiOpromPolicyProtocol;
    AMI_CSM_OPROM_POLICY_PROTOCOL *AmiOpromPolicyByPciHandleProtocol;

    Status = pBS->LocateProtocol(&gAmiOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyProtocol); 
    if(EFI_ERROR(Status))   //if CSM OptOut is disabled we should always launch UEFI OpROM
        return TRUE;

    Status = pBS->LocateProtocol(&gAmiCsmOpromPolicyProtocolGuid, NULL, (VOID**)&AmiOpromPolicyByPciHandleProtocol);
    if (!EFI_ERROR(Status) && Dev->Handle != NULL) {
        Status = AmiOpromPolicyByPciHandleProtocol->CheckOpromPolicy(AmiOpromPolicyByPciHandleProtocol, Dev->Handle);
        return (EFI_ERROR(Status)) ? FALSE : TRUE;
    }

    Status = AmiOpromPolicyProtocol->CheckUefiOpromPolicy(AmiOpromPolicyProtocol, Dev->Class.BaseClassCode);
    return (EFI_ERROR(Status)) ? FALSE : TRUE;
}

/**
    An example for Lpc bridge.

    @param AMI_BOARD_INIT_PROTOCOL*
        UINTN*
        AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS

**/
EFI_STATUS 
EFIAPI
CspNbPciInitPciRoot (
    IN AMI_BOARD_INIT_PROTOCOL              *This,
    IN UINTN                                *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK   *ParameterBlock
)
{
    // Update Standard parameter block
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev = (PCI_DEV_INFO*)Args->Param1;
#if defined(MULTIPLE_VBIOS_AND_VBT_SUPPORT) && MULTIPLE_VBIOS_AND_VBT_SUPPORT == 1 && CSM_SUPPORT == 1
    UINTN                           FvProtocolCount;
    EFI_HANDLE                      *FvHandles;
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *Fv;
    UINTN                           Index;
    UINT32                          AuthenticationStatus;
    EFI_FV_FILETYPE                 FileType;
    EFI_FV_FILE_ATTRIBUTES          FileAttributes;
    VOID                            *ImageStart;
    UINTN                           ImageSize;
    EFI_GUID                        VbiosImageGuid;    
#endif // End of MULTIPLE_VBIOS_AND_VBT_SUPPORT

    //---------------------------------
    // Check if parameters passed are VALID and
    if(Args->Signature != AMI_PCI_PARAM_SIG) return EFI_INVALID_PARAMETER;
    if(InitStep>=isPciMaxStep) return EFI_INVALID_PARAMETER;

    // ==========================
    // !!!  Porting required !!!!
    // ==========================
    if (InitStep == isPciGetOptionRom) {
        // An example when PciBus call this device in "isPciGetOptionRom" case.
        // ....
        //  This is a sample for On Board device.
        //  Just a sample looking for video ROM/GOP
        if (dev->PciIo.RomImage == NULL) {
            DEBUG ((DEBUG_INFO, "CspNbPciInitPciRoot: OptionRom is NULL.\n"));
        } else {
            DEBUG ((DEBUG_INFO, "CspNbPciInitPciRoot: OptionRom is existing.\n"));
        }

        if( !ExecuteUefiRom(dev) ) {
#if defined(MULTIPLE_VBIOS_AND_VBT_SUPPORT) && MULTIPLE_VBIOS_AND_VBT_SUPPORT == 1 && CSM_SUPPORT == 1
            VbiosImageGuid = *(EFI_GUID *)PcdGetPtr(PcdIntelGraphicsVBiosFileGuid);
            Fv          = NULL;
            FvHandles   = NULL;
            Status = pBS->LocateHandleBuffer (
                              ByProtocol,
                              &gEfiFirmwareVolume2ProtocolGuid,
                              NULL,
                              &FvProtocolCount,
                              &FvHandles
                              );
            if (!EFI_ERROR (Status)) {
                for (Index = 0; Index < FvProtocolCount; Index++) {

                    Status = pBS->HandleProtocol (
                                      FvHandles[Index],
                                      &gEfiFirmwareVolume2ProtocolGuid,
                                      (VOID **) &Fv
                                      );

                    if (EFI_ERROR(Status)) continue;

                        ImageSize = 0;
                        ImageStart = NULL;

                        Status = Fv->ReadFile (
                                         Fv,
                                         &VbiosImageGuid,
                                         &ImageStart,
                                         &ImageSize,
                                         &FileType,
                                         &FileAttributes,
                                         &AuthenticationStatus
                                         );
                        if (!EFI_ERROR (Status)) {
                            dev->PciIo.RomImage = ImageStart;
                            dev->PciIo.RomSize  = ImageSize;
                            Status = EFI_SUCCESS;
                            break;
                        }
                }
            }
            if (FvHandles != NULL) {
                FreePool (FvHandles);
                FvHandles = NULL;
            }
#endif // End of MULTIPLE_VBIOS_AND_VBT_SUPPORT
        }// End of ExecuteUefiRom(dev)
    } // End of isPciGetOptionRom

    return Status;
}

/**
    An OEM Device at PEG2 callback Function Sample
        
    @param  AMI_BOARD_INIT_PROTOCOL*
            UINTN*
            AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS
**/

EFI_STATUS CspNbPciInitPeg012 (
    IN AMI_BOARD_INIT_PROTOCOL               *This,
    IN UINTN                                 *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK    *ParameterBlock
)
{
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args    = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev     = (PCI_DEV_INFO*)Args->Param1;
    EFI_STATUS                      Status   = EFI_UNSUPPORTED;
    EFI_PCI_IO_PROTOCOL             *PciIo   = &dev->PciIo;
    UINTN                           VariableSize;
    SA_SETUP                        *SaSetup = NULL;
    STATIC NB_PEGROM_TEMPORARY      PegRom_Temporary;

    //---------------------------------
    // Check if parameters passed are VALID.
    if( Args->Signature != AMI_PCI_PARAM_SIG ) return EFI_INVALID_PARAMETER;
    if( InitStep >= isPciMaxStep ) return EFI_INVALID_PARAMETER;

    //
    // Check if the module is enabled in Setup; if not - return EFI_UNSUPPORTED
    //

    VariableSize = sizeof (SA_SETUP);
    Status = gBS->AllocatePool (
                      EfiBootServicesData,
                      VariableSize,
                      (VOID **)&SaSetup
                      );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "Allocate memory status : 0x%x\n", Status));
      return Status;
    }

    Status = gRT->GetVariable (
                      L"SaSetup",
                      &gSaSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      SaSetup
                      );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "Get setup varialbe status : 0x%x\n", Status));
      return Status;
    }

    // ==========================
    // !!!  Porting required !!!!
    // ==========================
    if (InitStep == isPciGetOptionRom) {

        if( ExecuteUefiRom(dev) ) { // EFI
          if((dev->Class.BaseClassCode == PCI_CL_DISPLAY) && (dev->Class.SubClassCode == PCI_CL_DISPLAY_SCL_VGA)) {
            if (SaSetup->PrimaryDisplay == SG
#if defined(IGFX_DGPU_DISPLAY_DUPLICATE) && (IGFX_DGPU_DISPLAY_DUPLICATE == 0)
              || SaSetup->PrimaryDisplay == IGD
#endif
            ) { 
                //
                // Let Pci RomImage and its size pass to a temporary space.
                //
                PegRom_Temporary.RomImage = PciIo->RomImage;
                PegRom_Temporary.RomSize = PciIo->RomSize;
                PegRom_Temporary.isGetRomDone = TRUE;

                //
                // Clear RomImage and its size, then PciBus driver will not execute its OptionRom.
                //
                PciIo->RomImage = NULL;
                PciIo->RomSize = 0;
                Status = EFI_SUCCESS;
            }
          }
        } // if( ExecuteUefiRom(dev) )

    } // isPciGetOptionRom

    if (InitStep == isPciProgramDevice) {
        if( ExecuteUefiRom(dev) ) { // EFI
          if((dev->Class.BaseClassCode == PCI_CL_DISPLAY) && (dev->Class.SubClassCode == PCI_CL_DISPLAY_SCL_VGA)) {
            if ((SaSetup->PrimaryDisplay == SG) && (PegRom_Temporary.isGetRomDone)) { 
              //
              // Restore Pci RomImage and Size from temporary space.
              //
              PciIo->RomImage = PegRom_Temporary.RomImage;
              PciIo->RomSize = PegRom_Temporary.RomSize;

              //
              // Clear Temporary data.
              //
              PegRom_Temporary.isGetRomDone = FALSE;
              PegRom_Temporary.RomImage = NULL;
              PegRom_Temporary.RomSize = 0;

              Status = EFI_SUCCESS;
            }
          }
        } // if( ExecuteUefiRom(dev) )
    } // isPciProgramDevice
    
    gBS->FreePool (SaSetup);

    return Status;
}

