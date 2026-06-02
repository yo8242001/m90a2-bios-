//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiTbtDxeSmmLib.c
  Provide function to resource adjustment and update PCI_DEV_INFO after PCI Bus assigning resource.

  The resource assigned by PCI bus should be adjusted to meet Thunderbolt spec. requirement.
  After adjusted, PCI_DEV_INFO should be updated for other drivers/modules reference.

**/

#define PCI_DEVICE_MAX_BAR PCI_MAX_BAR
#define PCI_BRIDGE_MAX_BAR 2

#include <Token.h>
#include <IndustryStandard/Pci.h>
#include <PciBus.h>
#include <Library/DebugLib.h>
#include <AmiCspLib.h>
#include <Guid/HobList.h>
#include <Library/IoLib.h>
#include <Library/HobLib.h>
#include <Library/UefiLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/AmiTbtDxeSmmLib.h>
#include <Library/PchPcieRpLib.h>
#include <Protocol/ITbtNvsArea.h>
#include <Protocol/DTbtNvsArea.h>
#include <Library/MmPciLib.h>
#include <Library/TimerLib.h>
#include <PlatformNvRamHookLib.h>
#include <Library/ItbtPcieRpLib.h>
#include <DTbtInfoHob.h>
#include <ITbtInfoHob.h>
#include <Library/DxeTbtDisBmeLib.h>

/**
  Invoke SW SMI befor boot for reaource adjust.

  @param  VOID                  No parameter

  @return                       No return value
**/
VOID
DTbtDxeInvokeSmiHandler (
  VOID
  )
{
  EFI_STATUS                  Status;
  DTBT_INFO_HOB               *DTbtInfoHob;
  EFI_PCI_IO_PROTOCOL         *PciIo;
  PCI_DEV_INFO                *Device, *Parent;
  EFI_HANDLE                  *HandleBuffer;
  UINTN                       HandleCount;
  UINTN                       Index, ParentAddr;
//AMI_OVERRIDE_START >>> EIP388594 : Adjust TBT Token due to RC restructuring TBT code base
#if defined(Discrete_TBT_SUPPORT) && (Discrete_TBT_SUPPORT == 1)
  UINTN                       HostDev;
  UINTN                       HostFun;
  EFI_BOOT_MODE               BootMode;
  UINTN                       HrBus;
  UINT8                       DTbtControllerIndex;
#endif
//AMI_OVERRIDE_END <<< EIP388594 : Adjust TBT Token due to RC restructuring TBT code base
  UINT16                      RegVal;
  UINT8                       i;
  UINT8                       k;
  UINT8                       PciOffset;
  UINT64                      PciMmBase;
  INT8                        PciClass;
  UINT64                      PciMmBaseUpper;
  BOOLEAN                     SkipUpdatePciGlobalData = TRUE;
  DTBT_NVS_AREA_PROTOCOL      *DTbtNvs = NULL;
  UINT8                       MaxBar;

  //
  // Call SMI to enum TBT during UEFI
  // Step1: Check TBT HOB & ACPI parameters
  //
  DEBUG ((DEBUG_INFO, "TbtDxe: TbtDxeInvokeSmiHandler\n"));

  DTbtInfoHob = (DTBT_INFO_HOB *) GetFirstGuidHob (&gDTbtInfoHobGuid);
  if (DTbtInfoHob == NULL) {
    DEBUG ((DEBUG_INFO, "D-TBT HOB not found\n"));
    return;
  }

  Status = pBS->LocateProtocol (&gDTbtNvsAreaProtocolGuid, NULL, (VOID **)&DTbtNvs);

  if (DTbtNvs == NULL) {
    return;
  }

  //
  //  Discrete Thunderbolt
  //
//AMI_OVERRIDE_START >>> EIP388594 : Adjust TBT Token due to RC restructuring TBT code base
#if defined(Discrete_TBT_SUPPORT) && (Discrete_TBT_SUPPORT == 1)
//AMI_OVERRIDE_END <<< EIP388594 : Adjust TBT Token due to RC restructuring TBT code base
  if (DTbtInfoHob != NULL && DTbtNvs != NULL) {
    //DTbtNvs->Area->ThunderboltSmiFunction = TBT_SWSMI_ENUMERATE_FUNCTION;
    for (DTbtControllerIndex = 0; DTbtControllerIndex < MAX_DTBT_CONTROLLER_NUMBER; DTbtControllerIndex++) {
      if (DTbtInfoHob->DTbtControllerConfig[DTbtControllerIndex].DTbtControllerEn == 0) {
        //
        // Host disabled
        //

        continue;
      }

      //
      // Step2: Get Thunderbolt Host Location
      //
      Status = GetDTbtRpDevFun (
                 DTbtInfoHob->DTbtControllerConfig[DTbtControllerIndex].Type,
                 DTbtInfoHob->DTbtControllerConfig[DTbtControllerIndex].PcieRpNumber - 1,
                 &HostDev,
                 &HostFun
                 );
      if (EFI_ERROR (Status)) {
        continue;
      }

      DEBUG ((DEBUG_INFO, "Discrete Thunderbolt Host[%d] TBTDev: 0x%x  TBTFun: 0x%x is enabled\n",
              DTbtControllerIndex, HostDev, HostFun));

      BootMode = GetBootMode ();

      //
      // Step3: Sx mode at BDS because
      // 1. we skip AMI PCI Bus from TBT
      // 2. due to (1), USB driver private is not update after TBT SMI.
      //
      // This solution is used to bypass SMM buffer security issue from USB module
      //
      if (DTbtInfoHob->DTbtGenericConfig.TbtUsbOn == 0) {
        if (BootMode == BOOT_ON_S4_RESUME) {
          DEBUG ((DEBUG_INFO, "TBT S4 resume\n"));
          //
          // Get Thunderbolt Upstream Port
          //
          HrBus = PciSegmentRead8 (PCI_SEGMENT_LIB_ADDRESS (0, 0, HostDev, HostFun, PCI_SBUS));
          if (HrBus != 0) {
            if (!EFI_ERROR (Status) /*&& IsHostRouterPresentBeforeSleep (DTbtControllerIndex)*/) {
              //
              // No need to assign temp bus due to AMI PCI driver has already programmed Secondary Bus
              //

              TbtSetSxMode(FixedPcdGet16 (PcdDTbtToPcieRegister), FixedPcdGet16 (PcdPcieToDTbtRegister), (UINT8)HrBus, 0, 0);
            }
          } else {
            DEBUG ((DEBUG_INFO, "TbtDxe: AMI PCI driver didn't program Secondary Bus\n"));
          }
        }
      }

      //
      // Step4: trigger SwSMI for Discrete Thunderbolt
      //
      DTbtNvs->Area->CurrentDiscreteTbtRootPortType = DTbtInfoHob->DTbtControllerConfig[DTbtControllerIndex].Type;
      DTbtNvs->Area->CurrentDiscreteTbtRootPort     = DTbtInfoHob->DTbtControllerConfig[DTbtControllerIndex].PcieRpNumber;

      DEBUG ((DEBUG_INFO, "TbtDxe: Discrete Thunderbolt Feature is enable, trigger TbtSMI by D-TBT SW SMI number\n"));
      IoWrite8 (SW_SMI_IO_ADDRESS, TBT_SWSMI_VALUE); //trigger SwSMI for Discrete Thunderbolt

      SkipUpdatePciGlobalData = FALSE;
    }
  }
//AMI_OVERRIDE_START >>> EIP388594 : Adjust TBT Token due to RC restructuring TBT code base
#endif
//AMI_OVERRIDE_END <<< EIP388594 : Adjust TBT Token due to RC restructuring TBT code base

  if (SkipUpdatePciGlobalData) {
    //
    //  PCI global data is skipped to update when neither Discrete Thunderbolt nor Integrated Thunderbolt doesn't trigger SwSMI.
    //

    return;
  }

  //
  // Step5: Thunderbolt SMI has already change PCI Config, sync PCI global data for AMI PciBus
  //
  Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiPciIoProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
  if (!EFI_ERROR(Status)) {
    DEBUG ((DEBUG_INFO, "TbtDxe: Get all PCI IO Protocols %r Number of handle: %x\n", Status, HandleCount));
    for (Index = 0; Index < HandleCount; Index++) {
      Status = pBS->HandleProtocol (
                      HandleBuffer[Index],
                      &gEfiPciIoProtocolGuid,
                      (VOID **) &PciIo
                      );
      if (!EFI_ERROR(Status)) {
        Device = (PCI_DEV_INFO*) PciIo;
        DEBUG ((DEBUG_INFO, "==PCI Device NO. %03d=========================================\n", Index));
        DEBUG ((DEBUG_INFO, "Location <Bus:%02x|Dev:%02x|Fun:%02x>\n",
                Device->Address.Addr.Bus,
                Device->Address.Addr.Device,
                Device->Address.Addr.Function
                ));

        if ((Device->Type != tPciRootBrg) && (Device->ParentBrg != NULL) && (Device->Address.Addr.Bus != 0)) {
          Parent = Device->ParentBrg;
          ParentAddr = PCI_SEGMENT_LIB_ADDRESS (0, Parent->Address.Addr.Bus, Parent->Address.Addr.Device, Parent->Address.Addr.Function, PCI_SBUS);
          RegVal = PciSegmentRead8 (ParentAddr);
          DEBUG ((DEBUG_INFO, "After AMI PciBus Connect, <Bus:%02x|Dev:%02x|Fun:%02x> is hatched behind <Bus:%02x|Dev:%02x|Fun:%02x>\n",
                  Device->Address.Addr.Bus,
                  Device->Address.Addr.Device,
                  Device->Address.Addr.Function,
                  Parent->Address.Addr.Bus,
                  Parent->Address.Addr.Device,
                  Parent->Address.Addr.Function
                  ));
          if (Device->Address.Addr.Bus != (UINT8) RegVal) {
            DEBUG ((DEBUG_INFO, "But...after TBT SMI, <Bus:%02x|Dev:00|Fun:00> is hatched behind <Bus:%02x|Dev:%02x|Fun:%02x>\n",
                    RegVal, Parent->Address.Addr.Bus,
                    Parent->Address.Addr.Device,
                    Parent->Address.Addr.Function
                    ));
            Device->Address.Addr.Bus = (UINT8) RegVal;
          }

          // Update MMIO base address in the PCI_BAR under PCI_DEV_INFO on devices.
          DEBUG ((DEBUG_INFO, "TbtDxe: Start to update MMIO base addresses\n"));

          //Get Base Class Code
          Status = PciIo->Pci.Read (
                                PciIo,
                                EfiPciIoWidthUint8,
                                PCI_BCC,
                                1,
                                &PciClass
                                );
          MaxBar = (PciClass == PCI_CLASS_BRIDGE) ? PCI_BRIDGE_MAX_BAR : PCI_DEVICE_MAX_BAR;
          //
          // Class Code == 6: Bridge Device >> Update BAR0 ~ BAR1 to PCI Bus global
          // Class Code != 6: Normal Device >> Update BAR0 ~ BAR5 & Expansion ROM (offset 30h) to PCI Bus global
          //
          for (i = 0; i <= MaxBar; i++) {
            PciMmBaseUpper = 0;
            PciMmBase = 0;
            if (i == MaxBar) {
              PciOffset = (PciClass == PCI_CLASS_BRIDGE) ? PCI_BRIDGE_ROMBAR : PCI_EXPANSION_ROM_BASE;
            } else {
              PciOffset = PCI_BASE_ADDRESSREG_OFFSET + (i * sizeof (UINT32));
            }

            //Get base address
            Status = PciIo->Pci.Read (
                                  PciIo,
                                  EfiPciIoWidthUint32,
                                  PciOffset,
                                  1,
                                  &PciMmBase
                                  );

            DEBUG ((DEBUG_INFO, "\n TbtDxe: MMIO Bar[0x%2X] address  %2X\n",i, PciMmBase));
            if ((PciMmBase & BIT0) == 0 &&
                (PciMmBase & BIT2) == BIT2 &&
                i != MaxBar) {
              Status = PciIo->Pci.Read (
                                    PciIo,
                                    EfiPciIoWidthUint32,
                                    (PciOffset + sizeof (UINT32)),
                                    1,
                                    &PciMmBaseUpper
                                    );
              PciMmBase = ((PciMmBaseUpper << 32) | PciMmBase);
              DEBUG ((DEBUG_INFO, "\n TbtDxe: MMIO Bar[%2X] and MMIO Bar[%2X] is combined to  0x%2X\n", i, (i+1), PciMmBase));
            }

            if (PciClass != PCI_CLASS_BRIDGE && i != MaxBar) {
              if ((PciMmBase & BIT0) == BIT0) {
                //
                // IO BAR: BIT0 & BIT1 are flag & Reserved respectively
                //
                PciMmBase = PciMmBase & 0x00000000FFFFFFFC;
              } else {
                //
                // Memory BAR: BIT0 ~ 3 are flags
                //
                PciMmBase = PciMmBase & 0xFFFFFFFFFFFFFFF0;
              }
            }

            //
            // Expansion ROM BAR: BIT0~10 are Reserved
            //
            if (i == MaxBar) {
              PciMmBase = PciMmBase & 0x00000000FFFFF800;
            }

            if (PciMmBaseUpper != 0) {
              //
              //  PCI BAR index need jump to next index due to 64-bit address using two 32-bit PCI BAR
              //
              i++;
            }

            for (k = 0; k <= PCI_MAX_BAR; k++) {
              if ((Device->Bar[k].Offset == PciOffset) && (Device->Bar[k].Base != PciMmBase)) {
                DEBUG ((DEBUG_INFO, "\n TbtDxe: PCI_DEV_INFO.Bar[%2X] value 0x%2LX; need to update\n", k, Device->Bar[k].Base));
                Device->Bar[k].Base = PciMmBase;
                DEBUG ((DEBUG_INFO, "\n TbtDxe: PCI_DEV_INFO.Bar[%2X] value is updated to 0x%2LX \n", k, Device->Bar[k].Base));
                break;
              }
            }
            DEBUG ((DEBUG_INFO, "\n TbtDxe: Device Bar[%2X] value  %2LX\n",i, Device->Bar[i].Base));
          }//for(i = 0; i <= 0x6 ; i++)
        }
      } //  end of if
    } // end of for loop
  } // end of if

}

VOID
TbtHookAfterPciBus (
  VOID
  )
{ 
#if defined(Discrete_TBT_SUPPORT) && Discrete_TBT_SUPPORT    
    DTbtDxeInvokeSmiHandler();
#endif    
}
