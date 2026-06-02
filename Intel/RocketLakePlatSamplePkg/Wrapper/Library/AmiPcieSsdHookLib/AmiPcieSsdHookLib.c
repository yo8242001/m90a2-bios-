//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Efi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PeiHybridStorageLib.h>
#include <Library/SataSocLib.h>
#include <IndustryStandard/Pci.h>
#include <Protocol/PciIo.h>
#include <Register/PchRegs.h>
#include <AmiPchRegsSata.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/BlockIo.h>
#include <PchBdfAssignment.h>

/**
  AMI BDS flow check SATA device before PCIE device.
  BDS ConnectEverything() connect PCI controller by sequence. Intel RST connect Nvme first, 
  so AMI Nvme driver can't bind it and RST use software remapping to let Nvme devices under SATA controller and install BlockIo protocol, 
  but BDS already connect SATA done. So DiskIo and Patition protocol is not connected for SATA.
  Need to Connect SATA controller again to initial DiskIo and Partition protocol.
      
    @param VOID

    @retval VOID
**/
VOID
AmiConnectPcieNvme ()
{
    EFI_STATUS             Status;
    UINTN                  Index;
    UINTN                  HandleCount;
    EFI_HANDLE             *HandleBuffer;
    EFI_PCI_IO_PROTOCOL    *PciIo;
    UINTN                  Segment;
    UINTN                  Bus;
    UINTN                  Device;
    UINTN                  Function;
    PCI_TYPE00             PciData;
    EFI_BLOCK_IO_PROTOCOL  *EfiBlockIoProtocol;
    VOID                   *RstStatusProtocol;
    EFI_HANDLE             *SataHandle = NULL;
    UINT32                  Data32;
    UINT16                  VendorId;
    UINT16                  DeviceId;
        
    DEBUG ((DEBUG_INFO, "AmiConnectPcieNvme() - Start\n"));

    //
    // Find RstStatusProtocol to determine RST is run or not
    //
    Status = gBS->LocateProtocol (
                    &gRstStatusProtocolGuid,
                    NULL,
                    (VOID **) &RstStatusProtocol
                    );
    if (EFI_ERROR (Status)) {
      return;
    }
      
    Status = gBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiPciIoProtocolGuid,
                    NULL,
                    &HandleCount,
                    &HandleBuffer
                    );
    if (EFI_ERROR(Status)) {
      HandleCount = 0;
    }
    
    for (Index = 0; Index < HandleCount; Index++) {
      Status = gBS->HandleProtocol (
                      HandleBuffer[Index],
                      &gEfiPciIoProtocolGuid,
                      (VOID *) &PciIo
                      );
      ASSERT_EFI_ERROR(Status);
      PciIo->GetLocation (PciIo, &Segment, &Bus, &Device, &Function);
      
      if ((Bus == DEFAULT_PCI_BUS_NUMBER_PCH) &&
          (Device == PCI_DEVICE_NUMBER_PCH_SATA_1) &&
          (Function == PCI_FUNCTION_NUMBER_PCH_SATA_1)) {
        SataHandle = HandleBuffer[Index];
      }
      
      if (SataHandle == NULL) {
        continue;
      }

      if (Bus != 0) {
        Status = PciIo->Pci.Read (
                              PciIo,
                              EfiPciIoWidthUint8,
                              0,
                              sizeof (PciData),
                              &PciData
                              );        
        ASSERT_EFI_ERROR(Status);
        
        if (PciData.Hdr.ClassCode[2] == PCI_CLASS_MASS_STORAGE) {
            
          PciIo->Pci.Read (PciIo, EfiPciIoWidthUint32, PCI_VENDOR_ID_OFFSET, 1, &Data32);         
          VendorId = (UINT16) (Data32 & 0xFFFF);
          DeviceId = (UINT16) (Data32 >> 16);
          
          if ((PciData.Hdr.ClassCode[1] == PCI_CLASS_MASS_STORAGE_SOLID_STATE) ||
              (IsHybridStorageDevice (VendorId, DeviceId))) {
            
            DEBUG ((DEBUG_INFO, "Found Intel's Nvme devices in [B%x/D%x/F%x]\n", Bus, Device, Function));
            
            Status = gBS->HandleProtocol (
                            HandleBuffer[Index],
                            &gEfiBlockIoProtocolGuid,
                            (VOID *) &EfiBlockIoProtocol
                            );
            if (EFI_ERROR(Status)) {
              //
              // gEfiBlockIoProtocolGuid should be installed in Nvme controller.
              // If not, Intel RST driver may do software remap to map it under SATA controller
              // Connect SATA controller again to initial DiskIo and Partition protocol.
              //
              DEBUG ((DEBUG_INFO, "Connect SATA controller for Pcie Nvme remap.\n")); 
              gBS->ConnectController (SataHandle, NULL, NULL, TRUE);  
              break;
            }
          }
        }
      }
    }
    if (HandleBuffer) {
      FreePool (HandleBuffer);
    }

    DEBUG ((DEBUG_INFO, "AmiConnectPcieNvme() - End\n"));    
}
