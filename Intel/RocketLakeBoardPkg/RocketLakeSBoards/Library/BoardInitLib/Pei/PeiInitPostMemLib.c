/** @file

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2021 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include <PiPei.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>

#include <Register/PttPtpRegs.h>
#include <Library/SiliconInitLib.h>
#include <Library/PreSiliconEnvDetectLib.h>
#include <Library/BoardConfigLib.h>
#include <Library/CpuPlatformLib.h>

#include "GpioTableRklSPostMem.h"
#include <Pins/GpioPinsVer2H.h>
#include <Library/PeiServicesLib.h>
#include <Library/GpioLib.h>
#include <Library/IoLib.h>
#include <PlatformBoardId.h>
#include <PlatformBoardConfig.h>
#include <UsbTypeC.h>
#include <DTbtInfoHob.h>
#include <Library/HobLib.h>
#if FixedPcdGetBool (PcdSetupEnable) == 1
  #include <Ppi/ReadOnlyVariable2.h>
  #include <SetupVariable.h>
  extern EFI_GUID gSetupVariableGuid;
#endif

/**
  RocketLake S boards configuration init function for PEI post memory phase.

  @retval EFI_SUCCESS             The function completed successfully.
**/
EFI_STATUS
EFIAPI
RklSGpioTableInit (
  VOID
  )
{
  EFI_STATUS         Status;
  GPIO_INIT_CONFIG   *GpioTable;
  UINT16             BoardId;
  UINT16             FabId;

  //
  // GPIO Table Init, Update PostMem GPIO table to PcdBoardGpioTable
  //
  Status    = EFI_SUCCESS;
  GpioTable = NULL;
  //
  // GPIO Table Init
  //
  BoardId = PcdGet16 (PcdBoardId);
  FabId = PcdGet16(PcdBoardRev);

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
      GpioTable = mGpioTableRklSUdimmDdr4;
      break;

    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      GpioTable = mGpioTableRklSSodimmDdr4;
      break;

    case BoardIdRklSUdimmAep:
      GpioTable = mGpioTableRklSAepDdr4;
      break;

    case BoardIdRklSOcUdimmRvp:
      if (FabId == FabIdRklSOcUdimmRvpRev3) {
        GpioTable = mGpioTableRklSUdimmOcFab3;
      } else {
        GpioTable = mGpioTableRklSUdimmOc;
      }
      break;

    default:
      break;
  }

  if (GpioTable != NULL) {
    ConfigureGpioTabletoPCD (GpioTable, POST_MEM);
  } else {
    DEBUG ((DEBUG_INFO, "PostMem GpioTable is NULL\n"));
  }

  return Status;
}

/**
  Touch panel GPIO init function for PEI post memory phase.
**/
VOID
RklSTouchPanelGpioInit (
  VOID
  )
{
  UINT16    BoardId;
  BoardId = PcdGet16(PcdBoardId);

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      DEBUG ((DEBUG_INFO, "TouchPanelGpioInit()\n"));
      PcdSet32S (PcdBoardGpioTableTouchPanel1, (UINTN) mRklSTouchPanelGpioTable);
      PcdSet16S (PcdBoardGpioTableTouchPanel1Size, sizeof (mRklSTouchPanelGpioTable) / sizeof (GPIO_INIT_CONFIG));
      break;

    case BoardIdRklSOcUdimmRvp:
    case BoardIdRklSUdimmAep:
    default:
      // No Touch panel
      break;
  }

  return;
}

/**
  HDA VerbTable init function for PEI post memory phase.
**/
VOID
RklSHdaVerbTableInit (
  VOID
  )
{
  HDAUDIO_VERB_TABLE *VerbTable;

  VerbTable  = NULL;

  DEBUG ((DEBUG_INFO, "HDA: Init default verb tables (Realtek ALC711)\n"));
  VerbTable = &HdaVerbTableAlc711;
  PcdSet32S (PcdHdaVerbTable, (UINT32) VerbTable);

  if (IsCmlCpu ()) {
    PcdSet32S (PcdDisplayAudioHdaVerbTable, (UINT32) &HdaVerbTableDisplayAudioCml);
  } else {
    PcdSet32S (PcdDisplayAudioHdaVerbTable, (UINT32) &HdaVerbTableDisplayAudio);
  }
  // TGL POR Codecs - Realtek ALC700, ALC701, ALC274 (external - connected via HDA header)
  PcdSet32S (PcdCommonHdaVerbTable1, (UINT32) &HdaVerbTableAlc711);
  PcdSet32S (PcdCommonHdaVerbTable2, (UINT32) &HdaVerbTableAlc701);
  PcdSet32S (PcdCommonHdaVerbTable3, (UINT32) &HdaVerbTableAlc274);

  return;
}

/**
  Return Rkls UCMX Rw done element value of Setup variable
**/
UINT8 RklSGetPdIntRwDone (
  VOID
  )
{
#if FixedPcdGetBool (PcdSetupEnable) == 1
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  EFI_STATUS                        Status;
  SETUP_DATA                        Setup;
  UINTN                             DataSize;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &VariableServices
             );
  if (Status == EFI_SUCCESS) {
    DataSize = sizeof (SETUP_DATA);
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"Setup",
                                 &gSetupVariableGuid,
                                 NULL,
                                 &DataSize,
                                 &Setup
                                 );
    if (Status == EFI_SUCCESS) {
      DEBUG ((DEBUG_INFO, "RklSGetPdIntRwDone = %d\n", Setup.RklsPdIntRw));
      return Setup.RklsPdIntRw;
    }
  }
#endif
  return 0;
}

/**
  Return Rkls DTbtController element value of Setup variable
  @param[in]  Index          Index of controller
  @retval     1 if controller is enabled, 0 otherwise
**/
UINT8 RklSGetDTbtController (
  IN UINT8    Index
  )
{
#if FixedPcdGetBool (PcdSetupEnable) == 1
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  EFI_STATUS                        Status;
  SETUP_DATA                        Setup;
  UINTN                             DataSize;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &VariableServices
             );
  if (Status == EFI_SUCCESS) {
    DataSize = sizeof (SETUP_DATA);
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"Setup",
                                 &gSetupVariableGuid,
                                 NULL,
                                 &DataSize,
                                 &Setup
                                 );
    if (Status == EFI_SUCCESS) {
      return Setup.DTbtController[Index];
    } else {
      DEBUG ((DEBUG_ERROR, "RklSGetDTbtController GetVariable failed\n"));
    }
  } else {
    DEBUG ((DEBUG_ERROR, "RklSGetDTbtController PeiServicesLocatePpi failed\n"));
  }
#endif
  return 0;
}

/**
  Misc. init function for PEI post memory phase.
**/
VOID
RklSBoardMiscInit (
  VOID
  )
{
  UINT16    BoardId;
  UINT32    UcmxPdIntPins;

  BoardId = PcdGet16 (PcdBoardId);
  PcdSet8S (PcdUsbTypeCEcLess, 2); // POR setting. PD vender 0 = disable , 1 = TI , 2 = Cypress

  UcmxPdIntPins = 0;
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet8S (PcdSataPortsEnable0, 0x1);
      PcdSetBoolS (PcdSataLedEnable, FALSE);
      PcdSetBoolS (PcdVrAlertEnable, FALSE);
      PcdSetBoolS (PcdPchThermalHotEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioCPmsyncEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioDPmsyncEnable, FALSE);

      //
      // For PCIe Slot2 - x4 Connector
      //
      PcdSet32S (PcdPcieSlot1WakeGpioPin, GPIO_VER2_H_GPP_H9);
      PcdSet32S (PcdPchPCIeSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_H11);
      PcdSet32S (PcdPchPCIeSlot1RstGpioNo, GPIO_VER2_H_GPP_F16);
      PcdSetBoolS (PcdPchPCIeSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPchPCIeSlot1RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      PcdSet8S (PcdPcieSlot1RootPort, 21);

      //
      // For PCIe Slot3 - x4 Connector
      //
      PcdSet32S (PcdPcieSlot2WakeGpioPin, GPIO_VER2_H_GPP_G4);
      PcdSet32S (PcdPchPCIeSlot2PwrEnableGpioNo, GPIO_VER2_H_GPP_F11);
      PcdSet32S (PcdPchPCIeSlot2RstGpioNo, GPIO_VER2_H_GPP_F17);
      PcdSetBoolS (PcdPchPCIeSlot2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPchPCIeSlot2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      PcdSet8S (PcdPcieSlot2RootPort, 9);

      //
      // PCH M.2 SSD and Sata port
      //
      PcdSet32S (PcdPchSsdPwrEnableGpioNo, GPIO_VER2_H_GPP_E3);                 // PCH M.2 SSD power enable gpio pin
      PcdSet32S (PcdPchSsdRstGpioNo, GPIO_VER2_H_GPP_H7);                       // PCH M.2 SSD reset gpio pin
      PcdSetBoolS (PcdPchSsdPwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);       // PCH M.2 SSD power enable gpio pin polarity
      PcdSetBoolS (PcdPchSsdRstGpioPolarity, PIN_GPIO_ACTIVE_LOW);              // PCH M.2 SSD reset gpio pin polarity
      PcdSet32S (PcdPchSataPortPwrEnableGpioNo, GPIO_VER2_H_GPP_H17);           // Sata port power pin
      PcdSetBoolS (PcdPchSataPortPwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);  // Sata port power pin polarity

      //
      // Touch Panel
      //
      PcdSet32S (PcdTouchpanelIrqGpio, GPIO_VER2_H_GPP_D8);                     // Touch 0 Interrupt Pin
      PcdSet32S (PcdTouchpanelPwrEnableGpio, GPIO_VER2_H_GPP_I7);               // Touch 0 power enable pin
      PcdSet32S (PcdTouchpanelRstGpio, GPIO_VER2_H_GPP_D7);                     // Touch 0 reset pin
      PcdSetBoolS (PcdTouchpanelIrqGpioPolarity, PIN_GPIO_ACTIVE_LOW);          // Touch 0 Interrupt Pin polarity
      PcdSetBoolS (PcdTouchpanelPwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);   // Touch 0 power enable pin polarity
      PcdSetBoolS (PcdTouchpanelRstGpioPolarity, PIN_GPIO_ACTIVE_LOW);          // Touch 0 reset pin polarity

      //
      // Foxville I225 LAN
      //
      PcdSet32S (PcdFoxLanEnableGpio, GPIO_VER2_H_GPP_K10);                     // Foxville I225 LAN Enable Pin
      PcdSet32S (PcdFoxLanWakeGpio,   GPIO_VER2_H_GPP_B1);                      // Foxville I225 LAN Wake Pin

      //
      // WLAN
      //
      PcdSet32S (PcdWlanWakeGpio, GPIO_VER2_H_GPP_H6);                          // WiFi wake pin
      if ((BoardId == BoardIdRklSSodimmErb) || (BoardId == BoardIdRklSSodimmRvp)) {
        PcdSet8S (PcdWlanRootPortNumber, 6);
      } else {
        PcdSet8S (PcdWlanRootPortNumber, 4);
      }
      //
      // UCMC
      //
      if (RklSGetPdIntRwDone () != 0) {
        UcmxPdIntPins = GPIO_VER2_H_GPP_G0;
      } else {
        UcmxPdIntPins = GPIO_VER2_H_GPP_H15;
      }
      DEBUG ((DEBUG_INFO, "UcmxPdIntPins = 0x%08x\n", UcmxPdIntPins));

      if ((BoardId == BoardIdRklSSodimmErb) || (BoardId == BoardIdRklSSodimmRvp)) {
        PcdSet32S (PcdBoardUcmcGpio1, UcmxPdIntPins);
        PcdSet32S (PcdBoardUcmcGpio2, UcmxPdIntPins);
      }
      else {
        PcdSet32S (PcdBoardUcmcGpio1, UcmxPdIntPins);
      }
      PcdSet32S (PcdCnviEnGpio, GPIO_VER2_H_GPP_A14);
      PcdSetBoolS (PcdCnviEnGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      break;

    case BoardIdRklSUdimmAep:
      PcdSet8S (PcdSataPortsEnable0, 0x1);
      PcdSetBoolS (PcdSataLedEnable, FALSE);
      PcdSetBoolS (PcdVrAlertEnable, FALSE);
      PcdSetBoolS (PcdPchThermalHotEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioCPmsyncEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioDPmsyncEnable, FALSE);

      // No Peg Slot 2
      // No PEG Slot 3
      //
      // For PCIe Slot1 - x4 Connector (Tbt back panel - RP05)
      //
      PcdSet32S (PcdPcieSlot1WakeGpioPin, GPIO_VER2_H_GPP_H13);
      PcdSet32S (PcdPchPCIeSlot1PwrEnableGpioNo, GPIO_VER2_H_GPP_K5);             // TBT_CIO_PWR_EN_PAB
      PcdSet32S (PcdPchPCIeSlot1RstGpioNo, GPIO_VER2_H_GPP_K3);                   // Reset
      PcdSetBoolS (PcdPchPCIeSlot1PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPchPCIeSlot1RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      PcdSet8S (PcdPcieSlot1RootPort, 5);

      //
      // For PCIe Slot2 - x4 Connector (Tbt Front panel - RP21)
      //
      PcdSet32S (PcdPcieSlot2WakeGpioPin, GPIO_VER2_H_GPP_G3);
      PcdSet32S (PcdPchPCIeSlot2PwrEnableGpioNo, GPIO_VER2_H_GPP_F17);             // TBT_CIO_PWR_EN_PCD
      PcdSet32S (PcdPchPCIeSlot2RstGpioNo, GPIO_VER2_H_GPP_F2);
      PcdSetBoolS (PcdPchPCIeSlot2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);
      PcdSetBoolS (PcdPchPCIeSlot2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);
      PcdSet8S (PcdPcieSlot2RootPort, 21);

      //
      // PCH M.2 SSD Port1
      //
      PcdSet32S (PcdPchSsdPwrEnableGpioNo, GPIO_VER2_H_GPP_E3);                 // PCH M.2 SSD power enable gpio pin
      PcdSet32S (PcdPchSsdRstGpioNo, GPIO_VER2_H_GPP_H7);                       // PCH M.2 SSD reset gpio pin
      PcdSetBoolS (PcdPchSsdPwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);       // PCH M.2 SSD power enable gpio pin polarity
      PcdSetBoolS (PcdPchSsdRstGpioPolarity, PIN_GPIO_ACTIVE_LOW);              // PCH M.2 SSD reset gpio pin polarity

      //
      // PCH M.2 SSD Port2
      //
      PcdSet32S (PcdPchSsd2PwrEnableGpioNo, GPIO_VER2_H_GPP_E6);                 // PCH M.2 SSD2 power enable gpio pin
      PcdSet32S (PcdPchSsd2RstGpioNo, GPIO_VER2_H_GPP_H4);                       // PCH M.2 SSD2 reset gpio pin
      PcdSetBoolS (PcdPchSsd2PwrEnableGpioPolarity, PIN_GPIO_ACTIVE_HIGH);       // PCH M.2 SSD2 power enable gpio pin polarity
      PcdSetBoolS (PcdPchSsd2RstGpioPolarity, PIN_GPIO_ACTIVE_LOW);              // PCH M.2 SSD2 reset gpio pin polarity

      // No Sata gpio
      // No Touch Panel

      //
      // WLAN
      //
      PcdSet32S (PcdWlanWakeGpio, GPIO_VER2_H_GPP_H6);                          // WiFi wake pin
      if ((BoardId == BoardIdRklSSodimmErb) || (BoardId == BoardIdRklSSodimmRvp)) {
        PcdSet8S (PcdWlanRootPortNumber, 6);
      }
      else {
        PcdSet8S (PcdWlanRootPortNumber, 4);
      }
      PcdSet32S (PcdCnviEnGpio, GPIO_VER2_H_GPP_A14);
      PcdSetBoolS (PcdCnviEnGpioPolarity, PIN_GPIO_ACTIVE_LOW);

      //
      // Cpu Fan Pwm PortSelect for Intel(R) Dynamic Tuning Devices
      //
      PcdSet8S (PcdCpuFanPwmPortSelect, 0);
      break;

    case BoardIdRklSOcUdimmRvp:
      PcdSet8S (PcdSataPortsEnable0, 0x1);
      PcdSetBoolS (PcdSataLedEnable, TRUE);
      PcdSetBoolS (PcdVrAlertEnable, FALSE);
      PcdSetBoolS (PcdPchThermalHotEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioCPmsyncEnable, FALSE);
      PcdSetBoolS (PcdMemoryThermalSensorGpioDPmsyncEnable, FALSE);
      break;

    default:
      break;
  }

  PcdSet32S (PcdBoardGpioTableCnvd, (UINTN) mRklSCnvdGpioTable);
  PcdSet16S (PcdBoardGpioTableCnvdSize, sizeof(mRklSCnvdGpioTable) / sizeof(GPIO_INIT_CONFIG));

  return;
}

/**
  Return DTbtRtd3 element value of Setup variable
**/
UINT8 RklSGetDTbtRtd3Setup (
  VOID
  )
{
#if FixedPcdGetBool (PcdSetupEnable) == 1
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  EFI_STATUS                        Status;
  SETUP_DATA                        Setup;
  UINTN                             DataSize;

  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **) &VariableServices
             );
  if (Status == EFI_SUCCESS) {
    DataSize = sizeof (SETUP_DATA);
    Status = VariableServices->GetVariable (
                                 VariableServices,
                                 L"Setup",
                                 &gSetupVariableGuid,
                                 NULL,
                                 &DataSize,
                                 &Setup
                                 );
    if (Status == EFI_SUCCESS) {
      DEBUG ((DEBUG_INFO, "RklSGetDTbtRtd3Setup = %d\n", Setup.DTbtRtd3));
      return Setup.DTbtRtd3;
    }
  }
#endif
  return 0;
}

/**
  Tbt init function for PEI post memory phase.
**/
VOID
RklSBoardTbtInit ( // @todo: RKL-S needs to add correct support for USB
  VOID
  )
{
  UINT16    BoardId;
  BoardId = PcdGet16 (PcdBoardId);

  PcdSet8S (PcdCpuUsb30OverCurrentPinPort0, USB_OC_SKIP);
  PcdSet8S (PcdCpuUsb30OverCurrentPinPort1, USB_OC_SKIP);
  PcdSet8S (PcdCpuUsb30OverCurrentPinPort2, USB_OC_SKIP);
  PcdSet8S (PcdCpuUsb30OverCurrentPinPort3, USB_OC_SKIP);
  PcdSet8S (PcdCpuUsb30OverCurrentPinPort4, USB_OC_SKIP);
  PcdSet8S (PcdCpuUsb30OverCurrentPinPort5, USB_OC_SKIP);

  //
  // Clear ALL port setting by default.
  //
  PcdSet8S (PcdCpuUsb30PortEnable, 0);

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort0, 0);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort1, 0);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort2, 3);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort3, 3);
      PcdSet8S (PcdCpuUsb30PortEnable, 0x0F);
      PcdSet8S (PcdDTbtControllerNumber, 1);
      PcdSet8S (PcdITbtRootPortNumber, 4);
      break;

    case BoardIdRklSUdimmAep:
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort0, 0);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort1, 0);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort2, 3);
      PcdSet8S (PcdCpuUsb30OverCurrentPinPort3, 3);
      PcdSet8S (PcdCpuUsb30PortEnable, 0x0F);
      PcdSet8S (PcdDTbtControllerNumber, 2);
      PcdSet8S (PcdITbtRootPortNumber, 4);
      break;

    default:
      break;
  }
}

/**
   Security GPIO init function for PEI post memory phase.
**/
VOID
RklSBoardSecurityInit (
  VOID
  )
{
  GPIO_PAD  GpioPad;
  UINT32    GpioIrqNumber;
  UINT32    VerFtif;
  UINT16    BoardId;
  BoardId = PcdGet16 (PcdBoardId);

  if (FeaturePcdGet (PcdTpm2Enable) == TRUE) {
    //
    // If dTPM is connected to the SPI I/F, configure interrupt
    //
    VerFtif = MmioRead32 (R_PTT_TXT_STS_FTIF);

    if ((VerFtif & FTIF_FT_LOC_MASK) == V_FTIF_SPI_DTPM_PRESENT) {
      switch (BoardId) {
      case BoardIdRklSUdimm4Erb:
      case BoardIdRklSUdimm4Rvp:
      case BoardIdRklSUdimm6Erb:
      case BoardIdRklSUdimm6Rvp:
      case BoardIdRklSPciex8x4x4Rvp:
      case BoardIdRklSSodimmErb:
      case BoardIdRklSSodimmRvp:
      case BoardIdRklSUdimmAep:
      default:
        GpioPad = (GPIO_PAD) GPIO_VER2_H_GPP_G6;
        break;
      }

      GpioGetPadIoApicIrqNumber (GpioPad, &GpioIrqNumber);

      DEBUG ((DEBUG_INFO, "TPM Interrupt Number: %d\n", GpioIrqNumber));
      PcdSet32S (PcdTpm2CurrentIrqNum, GpioIrqNumber);
    } else {
      PcdSet32S (PcdTpm2CurrentIrqNum, 0);
    }
  }
}

/**
  Board Specific Init for PEI post memory phase.
**/
VOID
PeiRklSBoardSpecificInitPostMemNull (
  VOID
  )
{
}

/**
  Board's PCD function hook init function for PEI post memory phase.
**/
VOID
RklSBoardFunctionInit (
  VOID
)
{
  PcdSet32S (PcdFuncPeiBoardSpecificInitPostMem, (UINTN) PeiRklSBoardSpecificInitPostMemNull);
}

/**
  PMC-PD solution enable init lib
**/
VOID
RklSBoardPmcPdInit (
  VOID
  )
{
  PcdSetBoolS (PcdBoardPmcPdEnable, 1);
}

/**
  Configure GPIO, TouchPanel, HDA, PMC, TBT etc.

  @retval  EFI_SUCCESS   Operation success.
**/
EFI_STATUS
EFIAPI
RklSBoardInitBeforeSiliconInit (
  VOID
  )
{
// AMI_OVERRIDE_START >>> Run AmiBoardInit when EC disable.
#ifdef AMI_CRB_EC_SUPPORT_FLAG
  RklSGpioTableInit ();
#endif
// AMI_OVERRIDE_END <<< Run AmiBoardInit when EC disable.

  RklSTouchPanelGpioInit ();
  RklSHdaVerbTableInit ();
  RklSBoardMiscInit ();
  RklSBoardTbtInit ();
  RklSBoardFunctionInit();
  RklSBoardSecurityInit ();
  RklSBoardPmcPdInit ();
  GpioInit (PcdGetPtr (PcdBoardGpioTable));
  ///
  /// Do Late PCH init
  ///
  LateSiliconInit ();

  return EFI_SUCCESS;
}

VOID
RklSBoardSpecificGpioInitPostMem (
  VOID
  )
{
  UINT16    BoardId;
  UINT8     DTbtRtd3;

  BoardId = PcdGet16 (PcdBoardId);

  //
  // Update OEM table ID
  //
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet64S (PcdXhciAcpiTableSignature, SIGNATURE_64 ('x', 'h', '_', 'r', 'k', 's', 'u', '4'));
      break;
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      PcdSet64S (PcdXhciAcpiTableSignature, SIGNATURE_64 ('x', 'h', '_', 'r', 'k', 's', 's', '4'));
      break;
    case BoardIdRklSUdimmAep:
      PcdSet64S (PcdXhciAcpiTableSignature, SIGNATURE_64 ('x', 'h', '_', 'r', 'k', 's', 'a', '4'));   // @todo
      break;
    case BoardIdRklSOcUdimmRvp:
      PcdSet64S (PcdXhciAcpiTableSignature, SIGNATURE_64 ('x', 'h', '_', 'r', 'k', 's', 'o', 'c'));
      break;

    default:
      break;
  }

  //
  //Modify Preferred_PM_Profile field based on Board SKU's. Default is set to Desktop
  //
  PcdSet8S (PcdPreferredPmProfile, EFI_ACPI_2_0_PM_PROFILE_DESKTOP);
  if (PcdGet8 (PcdPlatformFlavor) == FlavorUpServer) {
    PcdSet8S (PcdPreferredPmProfile, EFI_ACPI_2_0_PM_PROFILE_ENTERPRISE_SERVER);
  }

  DTbtRtd3 = RklSGetDTbtRtd3Setup ();
  //
  // Assign FingerPrint, Gnss, Bluetooth & TouchPanel relative GPIO.
  //
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
    case BoardIdRklSPciex8x4x4Rvp:
      PcdSet32S (PcdTouchpanelIrqGpio,    GPIO_VER2_H_GPP_D8);  // Touch Interrupt Pin
      PcdSet32S (PcdHdaI2sCodecIrqGpio,   GPIO_VER2_H_GPP_F5);  // Audio I2S Codec IRQ Pin
      PcdSet8S  (PcdHdaI2sCodecI2cBusNumber, 0);                // Audio I2S Codec conntected to I2C0
      PcdSet8S  (PcdBleUsbPortNumber,        2);                // Bluetooth USB Port
      //
      // Configure GPIOs for BT modules - UART or USB
      //
      PcdSet32S (PcdBtRfKillGpio,         GPIO_VER2_H_GPP_B3);  // Bluetooth RF-KILL# pin
      if (PcdGet8 (PcdDiscreteBtModule) == 2) {                 // Only for BT Over UART Selection
        PcdSet32S (PcdBtIrqGpio, GPIO_VER2_H_GPP_B2);           // Bluetooth IRQ Pin
      }

      //
      //Update PcdBoardRtd3TableSignature per Setup
      //
      if (DTbtRtd3) {
        PcdSet64S(PcdBoardRtd3TableSignature, SIGNATURE_64 ('R', 'k', 'l', 'S', '_', 'T', 'b', 't'));
      } else {
        PcdSet64S(PcdBoardRtd3TableSignature, SIGNATURE_64 ('R', 'k', 'l', 'S', '_', 'R', 'v', 'p'));
      }
      break;

    case BoardIdRklSUdimmAep:
      PcdSet8S (PcdBleUsbPortNumber, 2);                        // Bluetooth USB Port
      //
      // Configure GPIOs for BT modules - UART or USB
      //
      PcdSet32S (PcdBtRfKillGpio, GPIO_VER2_H_GPP_B3);          // Bluetooth RF-KILL# pin
      if (PcdGet8 (PcdDiscreteBtModule) == 2) {                 // Only for BT Over UART Selection
        PcdSet32S (PcdBtIrqGpio, GPIO_VER2_H_GPP_B2);           // Bluetooth IRQ Pin
      }

      //
      //Update PcdBoardRtd3TableSignature per Setup
      //
      if (DTbtRtd3) {
        PcdSet64S (PcdBoardRtd3TableSignature, SIGNATURE_64 ('R', 'k', 'l', 'S', 'A', 'T', 'b', 't'));
      } else {
        PcdSet64S (PcdBoardRtd3TableSignature, SIGNATURE_64 ('R', 'k', 'l', 'S', '_', 'A', 'e', 'p'));
      }
      break;

    default:
      break;
  }

}

VOID
RklSInitCommonPlatformPcdPostMem (
  VOID
  )
{
  UINT16         BoardId;

  BoardId     = PcdGet16 (PcdBoardId);

  PcdSet32S   (PcdEcSmiGpio, GPIO_VER2_H_GPP_B4);
  PcdSet32S   (PcdEcLowPowerExitGpio, GPIO_VER2_H_GPP_R11);
  PcdSetBoolS (PcdPssReadSN, TRUE);
  PcdSet8S    (PcdPssI2cSlaveAddress, 0x6E);
  PcdSet8S    (PcdPssI2cBusNumber, 0x00);

  PcdSetBoolS (PcdSpdAddressOverride, FALSE);

  //
  //   Board             Type C port     CPU Port    PCH Port    Split support
  // @todo: RKL-S Usb C needs to be configured
  //   RKL S AEP              1            0            10           Yes
  //                          2            1            8            Yes
  //                          3            2            6            Yes
  //                          4            3            4            Yes
  PcdSetBoolS (PcdUsbTypeCSupport, TRUE);

  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      if ((RklSGetDTbtController (0)) == 1) {
        // Number of ports supported
        PcdSet8S (PcdTypeCPortsSupported, 2);
        // TBT Controller Port1
        PcdSet8S (PcdUsbTypeCPort1, 1);
        PcdSet8S (PcdUsbTypeCPort1Pch, 1);
        PcdSet8S (PcdUsbCPort1Properties, (21 << 3 | USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
        // TBT Controller Port2
        PcdSet8S (PcdUsbTypeCPort2, 2);
        PcdSet8S (PcdUsbTypeCPort2Pch, 2);
        PcdSet8S (PcdUsbCPort2Properties, (21 << 3| USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
      } else {
        // Number of ports supported
        PcdSet8S (PcdTypeCPortsSupported, 0);
      }
      break;

    case BoardIdRklSUdimmAep:
      // Number of ports supported
      PcdSet8S (PcdTypeCPortsSupported, 4);
      if ((RklSGetDTbtController (0)) == 1) {
        // TBT Port A  mapping and properties [TBT 1 Onboard]
        PcdSet8S (PcdUsbTypeCPort1, 1);
        PcdSet8S (PcdUsbTypeCPort1Pch, 10);
        PcdSet8S (PcdUsbCPort1Properties, (5 << 3 | USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
        // TBT Port B  mapping and properties [TBT 1 Onboard]
        PcdSet8S (PcdUsbTypeCPort2, 2);
        PcdSet8S (PcdUsbTypeCPort2Pch, 8);
        PcdSet8S (PcdUsbCPort2Properties, (5 << 3 | USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
      } else {
        // PCH USB Port A  mapping and properties
        PcdSet8S (PcdUsbTypeCPort1, 1);
        PcdSet8S (PcdUsbTypeCPort1Pch, 10);
        PcdSet8S (PcdUsbCPort1Properties, (0 << 3 | USB_TYPEC_PCH << 1 | SPLIT_NOT_SUPPORTED));
        // PCH USB Port B  mapping and properties
        PcdSet8S (PcdUsbTypeCPort2, 2);
        PcdSet8S (PcdUsbTypeCPort2Pch, 8);
        PcdSet8S (PcdUsbCPort2Properties, (0 << 3 | USB_TYPEC_PCH << 1 | SPLIT_NOT_SUPPORTED));
      }
      if ((RklSGetDTbtController (1)) == 1) {
        // TBT Port C  mapping and properties [TBT 2 Onboard]
        PcdSet8S (PcdUsbTypeCPort3, 3);
        PcdSet8S (PcdUsbTypeCPort3Pch, 6);
        PcdSet8S (PcdUsbCPort3Properties, (21 << 3 | USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
        // TBT Port D  mapping and properties [TBT 2 Onboard]
        PcdSet8S (PcdUsbTypeCPort4, 4);
        PcdSet8S (PcdUsbTypeCPort4Pch, 4);
        PcdSet8S (PcdUsbCPort4Properties, (21 << 3 | USB_TYPEC_TBT << 1 | SPLIT_SUPPORTED));
      } else {
        // PCH USB Port C  mapping and properties
        PcdSet8S (PcdUsbTypeCPort3, 3);
        PcdSet8S (PcdUsbTypeCPort3Pch, 6);
        PcdSet8S (PcdUsbCPort3Properties, (0 << 3 | USB_TYPEC_PCH << 1 | SPLIT_NOT_SUPPORTED));
        // PCH USB Port D  mapping and properties
        PcdSet8S (PcdUsbTypeCPort4, 4);
        PcdSet8S (PcdUsbTypeCPort4Pch, 4);
        PcdSet8S (PcdUsbCPort4Properties, (0 << 3 | USB_TYPEC_PCH << 1 | SPLIT_NOT_SUPPORTED));
      }
      break;
   }

  // PD PS_ON GPIO
  PcdSet32S (PcdUsbCPsonOverrideN, GPIO_VER2_H_GPP_H8);
  PcdSet32S (PcdUsbCPsonS0ixEntryReq, GPIO_VER2_H_GPP_G1);
  PcdSet32S (PcdUsbCPsonS0ixEntryAck, GPIO_VER2_H_GPP_I3);

  //
  // PS2 KB Specific Init.
  //
  PcdSetBoolS (PcdDetectPs2KbOnCmdAck, TRUE);

  //
  // Battery Present
  // Real & Virtual battery needs to be supported in all except Desktop
  //
  PcdSet8S (PcdBatteryPresent, BOARD_NO_BATTERY_SUPPORT);

  //
  // Sky Camera Sensor
  //
  PcdSetBoolS (PcdMipiCamSensor, FALSE);

  //
  // H8S2113 SIO
  //
  PcdSetBoolS (PcdH8S2113SIO, TRUE);

  //
  // NCT6776F COM, SIO & HWMON
  //
  PcdSetBoolS (PcdNCT6776FCOM, FALSE);
  PcdSetBoolS (PcdNCT6776FSIO, FALSE);
  PcdSetBoolS (PcdNCT6776FHWMON, FALSE);

  //
  // ZPODD
  //
  PcdSet8S (PcdZPoddConfig, 0);

  //
  // SMC Runtime Sci Pin
  // EC will use eSpi interface to generate virtual SCI signal
  //
  PcdSet32S (PcdSmcRuntimeSciPin, 0x00);

  //
  // Convertible Dock Support
  // Not supported only for S & H SKU's
  //
  PcdSetBoolS (PcdConvertableDockSupport, FALSE);

  //
  // Ec Hotkey F3, F4, F5, F6, F7 and F8 Support
  //
  PcdSet8S (PcdEcHotKeyF3Support, TRUE);
  PcdSet8S (PcdEcHotKeyF4Support, TRUE);
  PcdSet8S (PcdEcHotKeyF5Support, TRUE);
  PcdSet8S (PcdEcHotKeyF6Support, TRUE);
  PcdSet8S (PcdEcHotKeyF7Support, TRUE);
  PcdSet8S (PcdEcHotKeyF8Support, TRUE);

  //
  // Virtual Button Volume Up & Down Support
  // Virtual Button Home Button Support
  // Virtual Button Rotation Lock Support
  // Desktop Sku does not support Home Button and Rotation Lock Button
  //
  PcdSetBoolS (PcdVirtualButtonVolumeUpSupport, TRUE);
  PcdSetBoolS (PcdVirtualButtonVolumeDownSupport, TRUE);
  PcdSetBoolS (PcdVirtualButtonHomeButtonSupport, FALSE);
  PcdSetBoolS (PcdVirtualButtonRotationLockSupport, FALSE);

  //
  // Slate Mode Switch Support
  //
  PcdSetBoolS (PcdSlateModeSwitchSupport, FALSE);

  //
  // Virtual Gpio Button Support
  //
  PcdSetBoolS (PcdVirtualGpioButtonSupport, TRUE);

  //
  // Ac Dc Auto Switch Support
  //
  PcdSetBoolS (PcdAcDcAutoSwitchSupport, FALSE);

  //
  // Pm Power Button Gpio Pin
  //
  PcdSet32S (PcdPmPowerButtonGpioPin, 0x00);

  //
  // Acpi Enable All Button Support
  //
  PcdSetBoolS (PcdAcpiEnableAllButtonSupport, TRUE);

  //
  // Acpi Hid Driver Button Support
  //
  PcdSetBoolS (PcdAcpiHidDriverButtonSupport, TRUE);
}

/**
  Board init for PEI after Silicon initialized

  @retval  EFI_SUCCESS   Operation success.
**/EFI_STATUS
EFIAPI
RklSBoardInitAfterSiliconInit (
  VOID
  )
{
  DEBUG ((DEBUG_INFO, "RklSBoardInitAfterSiliconInit \n"));
  RklSBoardSpecificGpioInitPostMem ();
  RklSInitCommonPlatformPcdPostMem ();
  return EFI_SUCCESS;
}
