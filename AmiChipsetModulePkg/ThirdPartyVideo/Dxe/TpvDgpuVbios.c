//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <TpvDxe.h>
#include <Library/PciSegmentLib.h>
#include <Library/MemoryAllocationLib.h>

VOID
EFIAPI
TpvDgpuVbios (
  IN EFI_EVENT Event, 
  IN VOID *Context 
  )
{
  EFI_HANDLE                *HandleBuffer;
  UINTN                     HandleCount;
  UINTN                     Index;
  EFI_STATUS                Status;  
  VBIOS_PCIR_STRUCTURE      *PcirBlockPtr = NULL;
  EFI_PCI_IO_PROTOCOL       *PciIo;
  VBIOS_OPTION_ROM_HEADER   *VBiosRomImage = NULL;
  UINT64                    RootBaseAddress;
  UINT64                    EpBusBaseAddress;
  TPV_NVS_AREA_PROTOCOL     *TpvNvsAreaProtocol;  
  UINT8                     EndpointBus;
  UINT8                     RootPortDev;
  UINT8                     RootPortFun;  
  BOOLEAN                   DgpuOpRomCopied;
  VOID                      *VbiosAddress = NULL;
  UINT32                    VbiosSize;
  
  ///
  ///  Locate the Platform Global NVS Protocol.
  ///
  Status = pBS->LocateProtocol (
                  &gAmiTpvNvsAreaProtocolGuid,
                  NULL,
                  (VOID **) &TpvNvsAreaProtocol
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "TpvDgpuVbios:: Locate TpvNvsAreaProtocol failed.  \n"));  
    return;
  }

  HandleBuffer = NULL;
  DgpuOpRomCopied = FALSE;

  DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: LoadAndExecuteDgpuVbios\n"));

  ///
  /// Endpoint Device Bus#
  ///
  if (IsPchLp ()) {
    /// For SwitchableGraphics support the dGPU is present on PCH RootPort
    RootPortDev = SG_ULT_PORT_DEV;
    RootPortFun = SG_ULT_PORT_FUNC;
  } else {
    /// For SwitchableGraphics support the dGPU is present on PEG RootPort by default
    RootPortDev = SG_H_PORT_DEV;
    RootPortFun = SG_H_PORT_FUNC;
  }
  RootBaseAddress  = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, RootPortDev, RootPortFun, 0);
  EndpointBus      = PciSegmentRead8 (RootBaseAddress + PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET);
  EpBusBaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, EndpointBus, SA_TEMP_DGPU_DEV, SA_TEMP_DGPU_FUN, 0);

  DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: 0x00/0x%x/0x%x \n", RootPortDev, RootPortFun));
  DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: EndpointBus = %x\n", EndpointBus));

  ///
  ///  Endpoint Device Not found
  ///
  if (EndpointBus == 0xFF) {
    DEBUG ((DEBUG_WARN, "Rootport's Endpoint Device Not found\n"));
    return;
  }

  ///
  /// Check LOADVBIOS Token for loading VBIOS
  ///
  if (LOADVBIOS) {

    DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: Start to load dGPU VBIOS if available\n"));

    ///
    /// Set as if an umcompressed video BIOS image was not obtainable.
    ///
    VBiosRomImage = NULL;

    ///
    /// Get all PCI IO protocols
    ///
    Status = pBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiPciIoProtocolGuid,
                    NULL,
                    &HandleCount,
                    &HandleBuffer
                    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "TpvDgpuVbios:: Locate gEfiPciIoProtocolGuid failed.  \n"));  
      return;
    } 

    ///
    /// Find the video BIOS by checking each PCI IO handle for DGPU video
    /// BIOS OPROM.
    ///
    for (Index = 0; Index < HandleCount; Index++) {
      Status = pBS->HandleProtocol (
                      HandleBuffer[Index],
                      &gEfiPciIoProtocolGuid,
                      (VOID **) &PciIo
                      );
      if (EFI_ERROR (Status) || (PciIo->RomImage == NULL)) {
        ///
        /// If this PCI device doesn't have a ROM image, skip to the next device.
        ///
        continue;
      }

      VBiosRomImage = PciIo->RomImage;

      ///
      /// Get pointer to PCIR structure
      ///
      PcirBlockPtr = (VBIOS_PCIR_STRUCTURE *) ((UINTN) VBiosRomImage + VBiosRomImage->PcirOffset);

      if ((PcirBlockPtr->VendorId != 0x10DE) && (PcirBlockPtr->VendorId != 0x1002)){
	      DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: PcirBlockPtr->VendorId = %x\n",PcirBlockPtr->VendorId));
	      continue;
      }

      ///
      /// Check if we have an video BIOS OPROM for DGPU.
      ///
      if ((VBiosRomImage->Signature == OPTION_ROM_SIGNATURE) &&
          (PciSegmentRead16 (EpBusBaseAddress + PCI_VENDOR_ID_OFFSET) == PcirBlockPtr->VendorId) &&
          (PcirBlockPtr->ClassCode[2] == 0x03)
          ) {

        DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: Loading dGPU VBIOS...\n"));

        ///
        /// Allocate space for copying Oprom
        ///
        VbiosSize    = (PcirBlockPtr->ImageLength) * 512;
        Status = pBS->AllocatePool( EfiReservedMemoryType, VbiosSize, (VOID**)&VbiosAddress);
        if (VbiosAddress == NULL) {
          break;
        }

        ///
        /// Copy Oprom to allocated space  for the following scenario:
        /// # Load vbios and Execute vbios policy setting in which dGPU execution is not called
        /// # Load vbios but don't Execute vbios policy setting
        ///
        if ((VbiosAddress!=NULL) && (!DgpuOpRomCopied)) {
          DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: Copy Oprom to allocated space: Load policy satisfied\n"));
          CopyMem (VbiosAddress, PciIo->RomImage, VbiosSize);
          DgpuOpRomCopied = TRUE;
        }
        break;
      }
    }

  }
  DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: DgpuOpRomCopied = %x\n",DgpuOpRomCopied));
  if (DgpuOpRomCopied) {
    TpvNvsAreaProtocol->Area->VbiosAddress =  (UINT32)(UINTN)VbiosAddress;
    TpvNvsAreaProtocol->Area->VbiosSize = VbiosSize;
    DEBUG ((DEBUG_INFO, "TpvDgpuVbios:: TpvNvsAreaProtocol->Area->VbiosAddr %x\n TpvNvsAreaProtocol->Area->VbiosSize %x\n",  TpvNvsAreaProtocol->Area->VbiosAddress,TpvNvsAreaProtocol->Area->VbiosSize ));
  } 

  if (HandleBuffer!=NULL) {
    FreePool (HandleBuffer);
  }

  return;
}

