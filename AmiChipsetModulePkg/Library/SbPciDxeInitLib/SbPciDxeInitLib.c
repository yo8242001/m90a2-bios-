//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPciDxeInitLib.c
    This file provide whole SB devices Pci init routine for PciBus
    call out.

    This template just provide two example.
    If you want append or modify please follow below naming rule.

    1. Append CspSbPciInit prior to your particular device name.
    for example : CspSbPciInitPcieSwapping, CspSbPciInitXXX

**/

#include <AmiDxeLib.h>
#include <Token.h>
#include <Register/PchPcieRpRegs.h>
#include <PciBus.h>
#include <PciHostBridge.h>
#include <Setup.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Protocol/PciIo.h>
#include <Protocol/AmiBoardInitPolicy.h>
#include <Library/AmiPciBusLib.h>
#include <Library/PchPcieRpLib.h>
#include <Library/PchInfoLib.h>
#include <Library/DebugLib.h>
#include <Library/AmiPciBusSetupOverrideLib.h>
#include <PchPcieRpInfo.h>
#include <PchBdfAssignment.h>

BOOLEAN gDev1bChecked = FALSE;
BOOLEAN gDev1cChecked = FALSE;
BOOLEAN gDev1dChecked = FALSE;

#define PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_1       28
#define PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_2       29
#define PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_3       27

/**
    Protect SPI Interface

    @param  AMI_BOARD_INIT_PROTOCOL*
            UINTN*
            AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
CspProtectSpiInterface (
    IN AMI_BOARD_INIT_PROTOCOL               *This,
    IN UINTN                                 *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK    *ParameterBlock
)
{
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args    = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev     = (PCI_DEV_INFO*)Args->Param1;
    EFI_STATUS                      Status   = EFI_UNSUPPORTED;

    //---------------------------------
    // Check if parameters passed are VALID.
    if( Args->Signature != AMI_PCI_PARAM_SIG ) return EFI_INVALID_PARAMETER;
    if( InitStep >= isPciMaxStep ) return EFI_INVALID_PARAMETER;

    if (InitStep == isPciSkipDevice) {
      //
      // Must skip SPI Interface to avoid its resources adjusted by PCI Bus Driver.
      // Otherwise system can't read/write SPI rom normally after PCI Bus Driver enumeration completed.
      //
      if ((dev->Address.Addr.Bus == 0)
       && (dev->Address.Addr.Device == 0x1F)
       && (dev->Address.Addr.Function == 0x05)) // SPI Interface
      {
          Status = EFI_SUCCESS;
      }
    } // isPciSkipDevice

    return Status;

}

/**
    Remap Port 0 to which is replaced to

    @param  AMI_BOARD_INIT_PROTOCOL*
            UINTN*
            AMI_BOARD_INIT_PARAMETER_BLOCK*

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
CspSbPciInitPcieSwapping (
    IN AMI_BOARD_INIT_PROTOCOL              *This,
    IN UINTN                                *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK   *ParameterBlock
)
{
    // Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
    UINTN                           RpIndex;

    //---------------------------------
    // Check if parameters passed are VALID and
    if(Args->Signature != AMI_PCI_PARAM_SIG) return EFI_INVALID_PARAMETER;
    if(InitStep>=isPciMaxStep) return EFI_INVALID_PARAMETER;

    // ==============================================================
    //
    // ==============================================================
    if (InitStep == isPciQueryDevice) {
      AMI_BOARD_INFO2_PROTOCOL    *AmiBoardInfo2Protocol = NULL;
      AMI_SDL_PCI_DATA            *SdlPciData = NULL;
      UINT32                       i, Port0Index, SwappedIndex;
      AMI_SDL_PCI_DEV_INFO        *SdlPciDevInfo;

      //
      // Get PCIDEVICE SDL Data of AmiBoardInfo2Protocol
      //
      Status = pBS->LocateProtocol(&gAmiBoardInfo2ProtocolGuid, NULL,(VOID**)&AmiBoardInfo2Protocol);
      if(EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "ERROR: Failed to locate AMI_BOARD_INFO2_PROTOCOL. Status=%r\n",Status));
        return Status;
      } else {
        SdlPciData = AmiBoardInfo2Protocol->PciBrdData;
      }

      //
      // Find out the index number of B0:D28:F0-7 (P0-P7)
      //
      if (!gDev1cChecked) {
        GetPchPcieRpNumber (PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_1, PCI_FUNCTION_NUMBER_PCH_PCIE_ROOT_PORT_1, &RpIndex);
        DEBUG((DEBUG_INFO, "B0:D1C:F0 Physical Port Number = 0x%x (0-based)\n", RpIndex));

        // If controller is disabled, the RpIndex would be 0xFE.
        if (RpIndex < 8) { // Only P0-P7
          Port0Index = 0xFF;
          SwappedIndex = 0xFF;

          for (i = 0; i < SdlPciData->PciDevCount; i++) {
            SdlPciDevInfo = &SdlPciData->PciDevices[i];
            if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_1)&&(SdlPciDevInfo->Function == 0)) {
              Port0Index = i;
              DEBUG((DEBUG_INFO, "\nB0:D1C:F0 SDL Port0Index = 0x%x\n", Port0Index));
            }

            if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_1)&&(SdlPciDevInfo->Function == RpIndex)) {
              SwappedIndex = i;
              DEBUG((DEBUG_INFO, "B0:D1C:F%x SwappedIndex = 0x%x \n", RpIndex, SwappedIndex));
            }
          }

          if ((Port0Index != 0xFF) && (SwappedIndex != 0xFF)) {
            //
            // Replace the ParentIndex to Port1 if the devices is behind Portx
            //
            if (Port0Index != SwappedIndex) {
              for (i = 0; i < SdlPciData->PciDevCount; i++) {
                SdlPciDevInfo = &SdlPciData->PciDevices[i];
                if (SdlPciDevInfo->ParentIndex == SwappedIndex) {
                  SdlPciDevInfo->ParentIndex = Port0Index;
                  DEBUG((DEBUG_INFO, "Port0Index and SwappedIndex swapped!\n"));
                }
              }
            }
          }
        }
        gDev1cChecked = TRUE;
      }

      //
      // Find out the index number of B0:D29:F0-7 (P8-P15)
      //
      if (!gDev1dChecked) {
        GetPchPcieRpNumber (PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_2, PCI_FUNCTION_NUMBER_PCH_PCIE_ROOT_PORT_9, &RpIndex);
        DEBUG((DEBUG_INFO, "B0:D1D:F0 Physical Port Number = 0x%x (0-based)\n", RpIndex));
        RpIndex -= 8; //Port 8 ~ 15

        // If controller is disabled, the RpIndex would be 0xFE.
        if (RpIndex < 8) {
          Port0Index = 0xFF;
          SwappedIndex = 0xFF;

          for (i = 0; i < SdlPciData->PciDevCount; i++){
            SdlPciDevInfo = &SdlPciData->PciDevices[i];
            if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_2)&&(SdlPciDevInfo->Function == 0)) {
              Port0Index = i;
              DEBUG((DEBUG_INFO, "\nB0:D1D:F0 SDL Port0Index = 0x%x\n", Port0Index));
            }

            if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_2)&&(SdlPciDevInfo->Function == RpIndex)) {
              SwappedIndex = i;
              DEBUG((DEBUG_INFO, "B0:D1D:F%x SwappedIndex = 0x%x \n", RpIndex, SwappedIndex));
            }
          }

          if ((Port0Index != 0xFF) && (SwappedIndex != 0xFF)) {
            //
            // Replace the ParentIndex to Port1 if the devices is behind Portx
            //
            if (Port0Index != SwappedIndex) {
              for (i = 0; i < SdlPciData->PciDevCount; i++){
                SdlPciDevInfo = &SdlPciData->PciDevices[i];
                if (SdlPciDevInfo->ParentIndex == SwappedIndex) {
                  SdlPciDevInfo->ParentIndex = Port0Index;
                  DEBUG((DEBUG_INFO, "Port0Index and SwappedIndex swapped!\n"));
                }
              }
            }
          }
        }
        gDev1dChecked = TRUE;
      }

      if (PchSeries() == PCH_H) {
        //
        // Find out the index number of B0:D27:F0-7 (P16-P23)
        //
        if (!gDev1bChecked) {
          GetPchPcieRpNumber (PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_3, PCI_FUNCTION_NUMBER_PCH_PCIE_ROOT_PORT_17, &RpIndex);
          DEBUG((DEBUG_INFO, "B0:D1B:F0 Physical Port Number = 0x%x (0-based)\n", RpIndex));
          RpIndex -= 16; //Port 16 ~ 19

          // If controller is disabled, the RpIndex would be 0xFE.
          if (RpIndex < 8) {
            Port0Index = 0xFF;
            SwappedIndex = 0xFF;

            for (i = 0; i < SdlPciData->PciDevCount; i++) {
              SdlPciDevInfo = &SdlPciData->PciDevices[i];
              if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_3)&&(SdlPciDevInfo->Function == 0)) {
                Port0Index = i;
                DEBUG((DEBUG_INFO, "\nB0:D1B:F0 SDL Port0Index = 0x%x\n", Port0Index));
              }

              if ((SdlPciDevInfo->Device == PCI_DEVICE_NUMBER_PCH_PCIE_DEVICE_3)&&(SdlPciDevInfo->Function == RpIndex)) {
                SwappedIndex = i;
                DEBUG((DEBUG_INFO, "B0:D1B:F%x SwappedIndex = 0x%x \n", RpIndex, SwappedIndex));
              }
            }

            if ((Port0Index != 0xFF) && (SwappedIndex != 0xFF)) {
              //
              // Replace the ParentIndex to Port1 if the devices is behind Portx
              //
              if (Port0Index != SwappedIndex) {
                for (i = 0; i < SdlPciData->PciDevCount; i++){
                  SdlPciDevInfo = &SdlPciData->PciDevices[i];
                  if (SdlPciDevInfo->ParentIndex == SwappedIndex) {
                    SdlPciDevInfo->ParentIndex = Port0Index;
                    DEBUG((DEBUG_INFO, "Port0Index and SwappedIndex swapped!\n"));
                  }
                }
              }
            }
          }
          gDev1bChecked = TRUE;
        }
      } // (PchSeries == PchH)
    } // (InitStep == isPciQueryDevice)

    return Status;
}

/**
    This function is called in Func0 to override PCI setup settings.

    @param This - Pointer to protocol AMI_BOARD_INIT_PROTOCOL.
    @param Function - Pointer to Function variable.
    @param ParameterBlock - Pointer to the standard parameter block.

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
PciSetupNoTouchInit(
    IN AMI_BOARD_INIT_PROTOCOL            *This,
    IN UINTN                              *Function,
    IN OUT AMI_BOARD_INIT_PARAMETER_BLOCK *ParameterBlock
)

{
    // Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = ParameterBlock;
    PCI_INIT_STEP                   InitStep = (PCI_INIT_STEP)Args->InitStep;
    PCI_DEV_INFO                    *dev = (PCI_DEV_INFO*)Args->Param1;
    EFI_STATUS                      Status = EFI_UNSUPPORTED;

    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_PCI_PARAM_SIG) return EFI_INVALID_PARAMETER;
    if(InitStep>=isPciMaxStep) return EFI_INVALID_PARAMETER;
    if (dev == NULL) return Status;

    if (InitStep == isPciGetSetupConfig) {
      Status = PciSetupDataOverrideHook (dev);
    }

    return Status;
}
