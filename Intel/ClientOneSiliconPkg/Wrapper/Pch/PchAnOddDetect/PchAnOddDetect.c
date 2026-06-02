//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PChAnOddDetect.c
    Code to enable WRV on disk drives

**/

#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/PchInfoLib.h>
#include <Library/PchPciBdfLib.h>
#include <Protocol/AtaPassThru.h>
#include <Protocol/PciIo.h>
#include <Register/PchRegs.h>
#include <AhciBus.h>
#include <AmiPchRegsSata.h>

/**
    Send the Identify Command for the given ATA Pass Protocol 
    and outputs the Identify Data

    @param EFI_ATA_PASS_THRU_PROTOCOL   - The ATA Pass Thru Protocol on the handle.
    @param CurrentPort                  - The port number of the current device.
    @param CurrentDevice                - The current device number.
    @param IdentifyData                 - The Identify Data of the device.

    @retval EFI_STATUS
**/

EFI_STATUS SendIdentifyCommand(
    IN  EFI_ATA_PASS_THRU_PROTOCOL *AtaPassThru,
    IN  UINT16                     CurrentPort,
    IN  UINT16                     CurrentDevice,
    OUT IDENTIFY_DATA              *IdentifyData)
{
  EFI_STATUS                       Status          = EFI_SUCCESS;
  EFI_ATA_PASS_THRU_COMMAND_PACKET CommandPacket;
  EFI_ATA_STATUS_BLOCK             AtaStatusBlock;
	EFI_ATA_COMMAND_BLOCK            AtaCommandBlock;

  gBS->SetMem(&AtaStatusBlock, sizeof(EFI_ATA_STATUS_BLOCK), 0);
  gBS->SetMem(&AtaCommandBlock, sizeof(EFI_ATA_COMMAND_BLOCK), 0);
  gBS->SetMem(&CommandPacket, sizeof(EFI_ATA_PASS_THRU_COMMAND_PACKET), 0);
  
  // Setup the Command Block for the Command Packet for 
  AtaCommandBlock.AtaCommand = IDENTIFY_PACKET_COMMAND; // Identify Packet for ODDs

  // Setup the Command Packet for Identify Command
  CommandPacket.Asb               = &AtaStatusBlock;
  CommandPacket.Acb               = &AtaCommandBlock;
  CommandPacket.Timeout           = 30000000; // 30000000*100ns = 3 seconds
  CommandPacket.InDataBuffer      = (VOID *) IdentifyData;
  CommandPacket.OutDataBuffer     = NULL;
  CommandPacket.InTransferLength  = sizeof(IDENTIFY_DATA);
  CommandPacket.OutTransferLength = 0;
  CommandPacket.Protocol          = EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_IN; 
  CommandPacket.Length            = EFI_ATA_PASS_THRU_LENGTH_BYTES | EFI_ATA_PASS_THRU_LENGTH_SECTOR_COUNT;

  // Send the Identify Command
  Status = AtaPassThru->PassThru(AtaPassThru, CurrentPort, CurrentDevice, &CommandPacket, NULL);
  
  return Status;
}

/**
  Entry Point for PchAnOddInit driver.

  @param[in] ImageHandle  Image handle of this driver.
  @param[in] SystemTable  A Pointer to the EFI System Table.

  @retval EFI_SUCEESS
  @return Others          Some error occurs.
**/
EFI_STATUS 
EFIAPI
PchAnOddInitEntry (    
	IN EFI_HANDLE          ImageHandle,
	IN EFI_SYSTEM_TABLE    *SystemTable
) 
{
  EFI_STATUS                    Status;
  UINT32                        Data32Or;
  UINT32                        DisableDynamicPowerGateBitMap = 0;
  UINT64                        PciSataRegBase;
  UINTN 						HandleCount;
  EFI_HANDLE					*HandleBuffer;
  UINT8 						index;
  AMI_AHCI_BUS_PROTOCOL 		*AhciBusInterface;
  EFI_PCI_IO_PROTOCOL           *PciIo;
  SATA_DEVICE_INTERFACE 		*SataDevInterface;
  DLINK 						*dlink;
  IDENTIFY_DATA                 *IdentifyDataPtr; 
  UINTN                         PciSeg;
  UINTN                         PciBus;
  UINTN                         PciDev;
  UINTN                         PciFun;
  
  PciSataRegBase = PCI_SEGMENT_LIB_ADDRESS (DEFAULT_PCI_SEGMENT_NUMBER_PCH, DEFAULT_PCI_BUS_NUMBER_PCH, SataDevNumber(0), SataFuncNumber(0), 0);

  Status = gBS->LocateHandleBuffer (
                  ByProtocol,
                  &gAmiAhciBusProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
  DEBUG((DEBUG_INFO, "LocateHandleBuffer gAmiAhciBusProtocolGuid Status = %x\n", Status));
  if(EFI_ERROR(Status) || HandleCount == 0 ) {
    return Status;
  }
  
  for (index = 0; index < HandleCount; index++) {
  	Status = gBS->HandleProtocol (HandleBuffer[index], &gEfiPciIoProtocolGuid, (VOID **) &PciIo);
	if (EFI_ERROR(Status)) {
      continue;
    }
	Status = PciIo->GetLocation (PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
	DEBUG((DEBUG_INFO, "Check PCI bus number(= %x) to judge whether it is onboard device.\n", PciBus));
	// Here is only to check onboard SATA controller.
	if (EFI_ERROR(Status) || PciBus != 0) {
	  continue;
	}
    Status = gBS->HandleProtocol (HandleBuffer[index], &gAmiAhciBusProtocolGuid, (VOID**)&AhciBusInterface);
    if (EFI_ERROR(Status)) {
      continue;
    }
    
    dlink = AhciBusInterface->SataDeviceList.pHead; 
    if (dlink){ 
      do {
        SataDevInterface = BASE_CR(dlink, SATA_DEVICE_INTERFACE, SataDeviceLink);
  	    if (SataDevInterface->DeviceType == ATAPI) {
    	  DEBUG((DEBUG_INFO, "Port Number: %d\n", SataDevInterface->PortNumber));
    	  IdentifyDataPtr = (IDENTIFY_DATA *)(&SataDevInterface->IdentifyData);
    	  // Check for AN support
    	  if (IdentifyDataPtr->Reserved_76_79[2] & BIT5) {	// Word 78, Bit 5 = Supports Asynchronous Notification
      	    DEBUG((DEBUG_INFO, "    ->Asynchronous Notification supported on this device\n"));
            DisableDynamicPowerGateBitMap |= 1u << SataDevInterface->PortNumber; // Not 100% sure this mapping is correct
            // Check for AN enabled
            if (IdentifyDataPtr->Reserved_76_79[3] & BIT5) {	// Word 79, Bit 5 = Asynchronous Notification Enabled
            	DEBUG((DEBUG_INFO, "      ->Asynchronous Notification enabled on this device\n"));
            } else {
              DEBUG((DEBUG_INFO, "      ->Asynchronous Notification disabled on this device\n"));
            }
          } else {
            DEBUG((DEBUG_INFO, "    ->Asynchronous Notification NOT supported on this device\n"));
          }
        }
        dlink = dlink-> pNext;
      } while (dlink);    
    }
  }
  
  DEBUG((DEBUG_INFO, "\nDisableDynamicPowerGateBitMap: %08x\n", DisableDynamicPowerGateBitMap));
  
  if (DisableDynamicPowerGateBitMap != 0x0) {
    ///
    /// Step 1
    /// Set SATA SIR Index 90h[7:0] = 1'S
    ///
    Data32Or = 0xFF;
    //
    //  [MPHY Dynamic Power gating] SIR offset 90h[7:0] . bit0=port0...bit7=port7
    //
    Data32Or &= (UINT32)~DisableDynamicPowerGateBitMap;
    PciSegmentWrite8 (PciSataRegBase + R_SATA_CFG_SIR_A0, R_SATA_CFG_SIR_90);
    
    DEBUG((DEBUG_INFO, "R_PCH_SATA_SIR_90: %x\n", PciSegmentRead32(PciSataRegBase + R_SATA_CFG_SIR_A4)));
    
    // Changed to AND to add disables to previously created disables.
    PciSegmentAnd32 (PciSataRegBase + R_SATA_CFG_SIR_A4, Data32Or);
    
    DEBUG((DEBUG_INFO, "R_PCH_SATA_SIR_90: %x\n", PciSegmentRead32(PciSataRegBase + R_SATA_CFG_SIR_A4)));
    
    //
    //  [Slumber Squelch off] SIR offset 80h[16:23] . bit16=port0... bit23=port7
    //
    PciSegmentWrite8 (PciSataRegBase + R_SATA_CFG_SIR_A0, R_SATA_CFG_SIR_80);
    DEBUG((DEBUG_INFO, "R_PCH_SATA_SIR_80: %x\n", PciSegmentRead32(PciSataRegBase + R_SATA_CFG_SIR_A4)));
    
    PciSegmentOr32 (PciSataRegBase + R_SATA_CFG_SIR_A4, (DisableDynamicPowerGateBitMap << 16));
    
    DEBUG((DEBUG_INFO, "R_PCH_SATA_SIR_80: %x\n", PciSegmentRead32(PciSataRegBase + R_SATA_CFG_SIR_A4)));
  }

  if (HandleBuffer) {
  	gBS->FreePool (HandleBuffer);
  }
  
  DEBUG((DEBUG_INFO, "\n"));
  return EFI_SUCCESS;
}
