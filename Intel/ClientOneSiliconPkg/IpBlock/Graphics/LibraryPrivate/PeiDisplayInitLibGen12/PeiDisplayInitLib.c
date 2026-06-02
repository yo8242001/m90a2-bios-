/** @file
  PEIM to initialize Early Display.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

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

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/

#include <Library/PeiGraphicsInitLib.h>
#include <Library/PeiDisplayInitLib.h>
#include <Ppi/SiPolicy.h>
#include <Library/PostCodeLib.h>
#include <CpuRegs.h>
#include <Library/TimerLib.h>
#include <Library/CpuPlatformLib.h>
#include <Register/IgdRegs.h>
#include <Library/GpioNativePads.h>
#include <Library/GpioPrivateLib.h>
#include <Library/PchInfoLib.h>
#include <Library/GraphicsInfoFruLib.h>
#include <Library/GraphicsInfoLib.h>
#include <Library/PeiDisplayInitFruLib.h>

/**
  DisplayNativeGpioInit: Initialize the Display Native Gpio

  @param[in] GtPreMemConfig        - GRAPHICS_PEI_PREMEM_CONFIG to access the GtConfig related information

**/
VOID
DisplayNativeGpioInit (
  IN   GRAPHICS_PEI_PREMEM_CONFIG      *GtPreMemConfig
  )
{
  UINTN                   GttMmAdr;
  UINT64                  McD2BaseAddress;

  DEBUG ((DEBUG_INFO, "DisplayNativeGpioInit: Begin \n"));
  ///
  /// Check if IGfx is supported or enabled.
  ///
  McD2BaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, 0);
  if (PciSegmentRead16 (McD2BaseAddress + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    DEBUG ((DEBUG_INFO, "Exit DisplayNativeGpioInit() since iGFX is unsupported or disabled!\n"));
    return;
  }

  GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;
  if (GttMmAdr == 0) {
    GttMmAdr = GtPreMemConfig->GttMmAdr;
    if (GttMmAdr == 0) {
      DEBUG ((DEBUG_WARN, "Temporary GttMmAdr Bar is not initialized - Exit!\n"));
      return;
    }
  }

  //
  // Enable shared and specific pins for eDP/MIPI
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPortAConfig == DdiPortEdp) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_AVDD_EN(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTEN(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTCTL(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD('A'), 0);
  } else if (GtPreMemConfig->DdiConfiguration.DdiPortAConfig == DdiPortMipiDsi) {
    // configure Gfx MMIO GPIO_CTL_1 (0xC5014 = 0x00000707) to drive the port A DDC clock and data pin outputs to 0.
    MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_PORT_A_GPIO_CTL, 0x00000707);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_AVDD_EN(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTEN(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTCTL(0), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_MIPI_PANEL_RESET(0), 0);
  }

  if (GtPreMemConfig->DdiConfiguration.DdiPortBConfig == DdiPortEdp) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_AVDD_EN(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTEN(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTCTL(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD('B'), 0);
  } else if (GtPreMemConfig->DdiConfiguration.DdiPortBConfig == DdiPortMipiDsi) {
    // Configure display IO pins for second PPS signals. IO pins are muxed between the second PPS/backlight and DDIC GPIO/GMBUS/HPD.
    // Set Gfx MMIO 0xC2000 bit 2 = 1 to switch the mux to allow the second PPS and backlight to be used.
    MmioAndThenOr32 ((GttMmAdr + R_SA_GTTMMADR_SCHICKEN_1), (UINT32)(~B_SA_GTTMMADR_SECOND_PPS_IO_SELECT), B_SA_GTTMMADR_SECOND_PPS_IO_SELECT);
    // configure Gfx MMIO GPIO_CTL_2 (0xC5018 = 0x00000707) to drive the port B DDC clock and data pin outputs to 0.
    MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_PORT_B_GPIO_CTL, 0x00000707);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_AVDD_EN(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTEN(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_PANEL_BKLTCTL(1), 0);
    GpioSetNativePadByFunction (GPIO_FUNCTION_MIPI_PANEL_RESET(1), 0);
  }

  ///
  /// Enable DDSP_HPD pins for DP HotPlug
  ///
  if (GtPreMemConfig->DdiConfiguration.DdiPortAHpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD('A'), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPortBHpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD('B'), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPortCHpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD('C'), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPort1Hpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD(1), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPort2Hpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD(2), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPort3Hpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD(3), 0);
  }
  if (GtPreMemConfig->DdiConfiguration.DdiPort4Hpd) {
    GpioSetNativePadByFunction (GPIO_FUNCTION_DDSP_HPD(4), 0);
  }

  ///
  /// Enable DDP CTRLCLK and CTRLDATA pins OR TBT RX and TX pins
  ///
  //
  // DDI Port A
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPortADdc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdpA);
  }
  //
  // DDI Port B
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPortBDdc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdpB);
  }
  //
  // DDI Port C
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPortCDdc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdpC);
  }
  //
  // DDI Port 1
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPort1Ddc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdp1);
  }
  //
  // DDI Port 2
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPort2Ddc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdp2);
  }
  //
  // DDI Port 3
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPort3Ddc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdp3);
  }
  //
  // DDI Port 4
  //
  if (GtPreMemConfig->DdiConfiguration.DdiPort4Ddc == DdiDdcEnable) {
    GpioEnableDpInterface (GpioDdp4);
  }

  DEBUG ((DEBUG_INFO, "DisplayNativeGpioInit: End \n"));
}
/**
  DisplayInitPreMem: Initialize the Display in PreMem phase

  @param[in] GtPreMemConfig        - GRAPHICS_PEI_PREMEM_CONFIG to access the GtConfig related information

**/
VOID
DisplayInitPreMem (
  IN   GRAPHICS_PEI_PREMEM_CONFIG      *GtPreMemConfig
  )
{
  ///
  /// Initialize Display Native GPIO's
  ///
  DisplayNativeGpioInit (GtPreMemConfig);
  ///
  /// Program Display Work around
  ///
  ProgramDisplayWorkaround (GtPreMemConfig);

}
/**
  Poll Run busy clear

  @param[in] Base    - Base address of MMIO
  @param[in] Timeout - Timeout value in microsecond

  @retval TRUE       - Run Busy bit is clear
  @retval FALSE      - Run Busy bit is still set
**/
BOOLEAN
PollRunBusyClear (
  IN    UINT64           Base,
  IN    UINT32           Timeout
  )
{
  UINT32  Value;
  BOOLEAN Status = FALSE;

  //
  // Make timeout an exact multiple of 10 to avoid infinite loop
  //
  if ((Timeout) % 10 != 0) {
    Timeout = (Timeout) + 10 - ((Timeout) % 10);
  }

  while (Timeout != 0) {
    Value = MmioRead32 ((UINTN) Base + 0x138124);
    if (Value & BIT31) {
      //
      // Wait for 10us and try again.
      //
      DEBUG ((DEBUG_INFO, "Interface register run busy bit is still set. Trying again \n"));
      MicroSecondDelay (MAILBOX_WAITTIME);
      Timeout = Timeout - MAILBOX_WAITTIME;
    } else {
      Status = TRUE;
      break;
    }
  }
  ASSERT ((Timeout != 0));

  return Status;
}

/**
  Program the max Cd Clock supported by the platform

  @param[in] GtConfig            - Instance of GRAPHICS_PEI_CONFIG
  @param[in] GttMmAdr            - Base Address of IGFX MMIO BAR

  @retval EFI_SUCCESS            - CD Clock value programmed.
  @retval EFI_INVALID_PARAMETER  - The input parameter is invalid

**/
EFI_STATUS
ProgramCdClkReg (
  IN       GRAPHICS_PEI_CONFIG          *GtConfig,
  IN       UINT32                       GttMmAdr
  )
{
  UINT32         Data32Or;
  UINT32         ReferenceFreq;
  BOOLEAN        GraphicsGen9Enable;

  ReferenceFreq      = 0;
  GraphicsGen9Enable = IsGraphicsGen9();

  ///
  /// For Gen12, CDCLK_CTL - GttMmAdr + 0x46000
  /// CdClock 0:  192 Mhz -  [10:0] = 001 0111 1110 = 0x17E
  /// CdClock 1:  307.2Mhz - [10:0] = 010 0110 0100 = 0x264
  /// CdClock 2:  312Mhz   - [10:0] = 010 0110 1110 = 0x26E
  /// CdClock 3:  324Mhz   - [10:0] = 010 1000 0110 = 0x286
  /// CdClock 4:  326.4Mhz - [10:0] = 010 1000 1011 = 0x28B
  /// CdClock 5:  552Mhz   - [10:0] = 100 0100 1110 = 0x44E
  /// CdClock 6:  556.8Mhz - [10:0] = 100 0101 1000 = 0x458
  /// CdClock 7:  648Mhz   - [10:0] = 101 0000 1110 = 0x50E
  /// CdClock 8:  652.8Mhz - [10:0] = 101 0001 1000 = 0x518
  /// CdClock:0xFF Program Max based on reference clock:- For 19.2MHz, 38.4MHz = 652.8 MHz. For 24MHz = 648MHz.

  if (!GraphicsGen9Enable) {
    switch (GtConfig->CdClock) {
      case 0 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_192;
        break;
      case 1 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_307_2;
        break;
      case 2 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_312;
        break;
      case 3 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_324;
        break;
      case 4 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_326_4;
        break;
      case 5 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_552;
        break;
      case 6 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_556_8;
        break;
      case 7 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_648;
        break;
      case 8 :
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_652_8;
        break;
      case 0xFF:
        ReferenceFreq = GetDssmReferenceFrequency (GttMmAdr);
        if ((ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) || (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_38_4MHZ)) {
          Data32Or = V_SA_CDCLK_CTL_CD2X_ALL_CDCLK | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_652_8;
        } else {
          Data32Or = V_SA_CDCLK_CTL_CD2X_ALL_CDCLK | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_648;
        }
        break;
      default:
        return EFI_INVALID_PARAMETER;
    }
  } else {
    ///
    /// For Gen9, CDCLK_CTL - GttMmAdr + 0x46000
    /// CdClock 0: 337.5Mhz - [10:0] = 0x2A1
    /// CdClock 1: 450Mhz   - [10:0] = 0x382
    /// CdClock 2: 540Mhz   - [10:0] = 0x436
    /// CdClock 3: 675Mhz   - [10:0] = 0x544

    switch (GtConfig->CdClock) {
      case 0:
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_337_5;
        break;
      case 1:
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_450;
        break;
      case 2:
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_540;
        break;
      case 3:
      case 0xFF:
        Data32Or = V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_675;
        break;
      default:
        return EFI_INVALID_PARAMETER;
    }
  }
  //
  // Program CDCLK register with user selected value so that GOP can read and initialize CD Clock.
  //
  MmioAndThenOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, 0xFFFFF800, Data32Or);

  DEBUG ((DEBUG_INFO, "ProgramCdClkReg: CdClock 0X%X CDCLK_CTL 0X%X\n", (GtConfig->CdClock), MmioRead32 ((UINTN) (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET))));

  return EFI_SUCCESS;
}

/**
  This function will get value of reference clock from DSSM strap register.

  @param[in] GttMmAdr            - Base Address of IGFX MMIO BAR

  @retval ReferenceFreq          - Returns value of reference frequency found in DSSM strap register.
                                   Unit of freuquency is in KHz.
**/
UINT32
GetDssmReferenceFrequency (
  IN  UINT32                GttMmAdr
)
{
  UINT32 DssmVal;
  UINT32 ReferenceFreq;
  UINT8  ReferenceFreqBits;

  DssmVal           = 0;
  ReferenceFreq     = 0;
  ReferenceFreqBits = 0;

  //
  // Read Reference frequency from DSSM register.
  // BIT31:29 of DSSM register indicates reference frequency
  // For BIT31:29 = 0, reference frequency = 24 MHz.
  // For BIT31:29 = 1, reference frequency = 19.2 MHz.
  // For BIT31:29 = 2, reference frequency = 38.4 MHz.
  //
  DssmVal           = MmioRead32 (GttMmAdr + R_SA_GTTMMADR_DSSM_OFFSET);
  ReferenceFreqBits = (UINT8)((DssmVal & B_SA_GTTMMADR_DSSM_REFERENCE_FREQ_MASK) >> B_SA_GTTMMADR_DSSM_REFERENCE_FREQ_OFFSET);

  switch (ReferenceFreqBits) {
    case 0x0:
      ReferenceFreq = V_SA_CDCLK_PLL_REF_FREQUENCY_24MHZ;
      break;
    case 0x1:
      ReferenceFreq = V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ;
      break;
    case 0x2:
      ReferenceFreq = V_SA_CDCLK_PLL_REF_FREQUENCY_38_4MHZ;
      break;
    default:
     DEBUG ((EFI_D_ERROR,"Invalid PLL Reference clock value during CdClockInit()\n"));
      ASSERT (FALSE);
  }
  return ReferenceFreq;
}

/**
  Initialize the full CD clock as per Bspec sequence.

  @param[in] GtConfig            - Instance of GRAPHICS_PEI_CONFIG
  @param[in] GtPreMemConfig      - Instance of GRAPHICS_PEI_PREMEM_CONFIG

  @retval EFI_SUCCESS            - CD Clock Init successful.
  @retval EFI_INVALID_PARAMETER  - The input parameter is invalid
  @retval EFI_UNSUPPORTED        - iGfx is not present.
**/
EFI_STATUS
CdClkInit (
  IN  GRAPHICS_PEI_CONFIG             *GtConfig,
  IN  GRAPHICS_PEI_PREMEM_CONFIG      *GtPreMemConfig
  )
{
  UINT32         Data32Or;
  UINT16         WaitTime;
  UINT64         McD2BaseAddress;
  UINT32         GttMmAdr;
  UINT32         VoltageLevel;
  UINT32         ReferenceFreq;
  UINT8          CdClkPllRatio;
  UINT8          DpModeLinkRate;
  UINT32         CdClkRegValue;
  BOOLEAN        GraphicsGen9Enable;

  VoltageLevel       = 0;
  CdClkRegValue      = 0;
  DpModeLinkRate     = 0;
  GraphicsGen9Enable = IsGraphicsGen9();

  WaitTime = DISPLAY_CDCLK_TIMEOUT;
  CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_652_8MHZ_REF_38_4MHZ; // Initializing to max value

  McD2BaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, 0);
  if (PciSegmentRead16 (McD2BaseAddress + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    DEBUG ((DEBUG_INFO, "iGFX not enabled - Exit!\n"));
    return EFI_UNSUPPORTED;
  }

  if (GtConfig->SkipCdClockInit) {
    return EFI_SUCCESS;
  }

  GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;
  if (GttMmAdr == 0) {
    GttMmAdr = GtPreMemConfig->GttMmAdr;
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GTTMMADR, (UINT32) (GttMmAdr & 0xFFFFFFFF));
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GTTMMADR + 4, 0);
  }

  if (!IgfxCmdRegEnabled()) {
    ///
    /// Enable Bus Master and Memory access on 0:2:0
    ///
    PciSegmentOr16 (McD2BaseAddress + PCI_COMMAND_OFFSET, (BIT2 | BIT1));
  }

  if (!(MmioRead32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET) & B_SA_CDCLK_PLL_ENABLE_BIT)) {
    //
    // Read Reference frequency from DSSM register.
    //
    ReferenceFreq = GetDssmReferenceFrequency (GttMmAdr);

    ///
    /// For Gen12, CDCLK_CTL - GttMmAdr + 0x46000
    /// CdClock 0: [23:22] = 10b; [21:19] = 111b; 192      Mhz - [10:0] = 001 0111 1110 = 0x17E
    /// CdClock 1: [23:22] = 10b; [21:19] = 111b; 307.2    Mhz - [10:0] = 010 0110 0100 = 0x264
    /// CdClock 2: [23:22] = 10b; [21:19] = 111b; 312      Mhz - [10:0] = 010 0110 1110 = 0x26E
    /// CdClock 3: [23:22] = 11b; [21:19] = 111b; 324      Mhz - [10:0] = 010 1000 0110 = 0x286
    /// CdClock 4: [23:22] = 11b; [21:19] = 111b; 326.4    Mhz - [10:0] = 010 1000 1011 = 0x28B
    /// CdClock 5: [23:22] = 10b; [21:19] = 111b; 552      Mhz - [10:0] = 100 0100 1110 = 0x44E
    /// CdClock 6: [23:22] = 10b; [21:19] = 111b; 556.8    Mhz - [10:0] = 100 0101 1000 = 0x458
    /// CdClock 7: [23:22] = 10b; [21:19] = 111b; 648      Mhz - [10:0] = 101 0000 1110 = 0x50E
    /// CdClock 8: [23:22] = 10b; [21:19] = 111b; 652.8    Mhz - [10:0] = 101 0001 1000 = 0x518
    /// CdClock:0xFF Program Max based on reference clock:- For 19.2MHz, 38.4MHz = 652.8 MHz. For 24MHz = 648MHz.

    if (!GraphicsGen9Enable) {
      switch (GtConfig->CdClock) {

        case 0 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_192;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_0;
          //
          // 192 Mhz cdclk is supported for reference clock 19.2 , 38.4 Mhz and 24 Mhz
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_192MHZ_REF_19_2MHZ;
          } else if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_38_4MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_192MHZ_REF_38_4MHZ;
          } else {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_192MHZ_REF_24MHZ;
          }
          break;
        case 1 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_307_2;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_0;
          //
          // 307.2 Mhz cdclk is only supported for reference clock 19.2 and 38.4 Mhz.
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_307_2MHZ_REF_19_2MHZ;
          } else {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_307_2MHZ_REF_38_4MHZ;
          }
          break;

        case 2 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_312;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_0;
          //
          // 312 Mhz cdclk is only supported for reference clock 24 Mhz
          //
          CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_312MHZ_REF_24MHZ;
          break;
        case 3 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_4 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_324;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_1;
          //
          // 324 Mhz cdclk is only supported for reference clock 24 Mhz.
          //
          CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_324MHZ_REF_24MHZ;
          break;
        case 4 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_4 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_326_4;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_1;
          //
          // 326.4 Mhz cdclk is only supported for reference clock 19.2 and 38.4 Mhz.
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_326_4MHZ_REF_19_2MHZ;
          } else {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_326_4MHZ_REF_38_4MHZ;
          }
          break;
        case 5 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_552;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_2;
          //
          // 552 Mhz cdclk is only supported for reference clock 24 Mhz
          //
          CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_552MHZ_REF_24MHZ;
          break;

        case 6 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_556_8;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_2;
          //
          // 556.8 Mhz cdclk is only supported for reference clock 19.2 and 38.4 Mhz.
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_556_8MHZ_REF_19_2MHZ;
          } else {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_556_8MHZ_REF_38_4MHZ;
          }
          break;

        case 7 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_648;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_3;
          //
          // 648 Mhz cdclk is only supported for reference clock 24 Mhz
          //
          CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_648MHZ_REF_24MHZ;
          break;

        case 8 :
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_652_8;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_3;
          //
          // 652.8 Mhz cdclk is only supported for reference clock 19.2 and 38.4 Mhz.
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_652_8MHZ_REF_19_2MHZ;
          } else {
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_652_8MHZ_REF_38_4MHZ;
          }
          break;

        case 0xFF :
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_3;
          Data32Or = V_SA_CDCLK_CTL_CD2X_DIVIDE_BY_2 | V_SA_CDCLK_CTL_CD2X_PIPE_SELECT_NONE;
          //
          // 648 Mhz cdclk is supported for reference clock 24 Mhz , 652.8 Mhz cdclk is supported for reference clock 19.2 and 38.4 Mhz.
          //
          if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_24MHZ) {
            Data32Or |= V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_648;
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_648MHZ_REF_24MHZ;
          } else if (ReferenceFreq == V_SA_CDCLK_PLL_REF_FREQUENCY_19_2MHZ) {
            Data32Or |= V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_652_8;
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_652_8MHZ_REF_19_2MHZ;
          } else {
            Data32Or |= V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_652_8;
            CdClkPllRatio = V_SA_CDCLK_PLL_RATIO_652_8MHZ_REF_38_4MHZ;
          }
          break;

        default:
          return EFI_INVALID_PARAMETER;
      }
    } else {
      ///
      /// For Gen9, CDCLK_CTL - GttMmAdr + 0x46000
      /// CdClock 0: [27:26] = 10b; 337.5  Mhz - [10:0] = 0x2A1
      /// CdClock 1: [27:26] = 00b; 450    Mhz - [10:0] = 0x382
      /// CdClock 2: [27:26] = 01b; 540    Mhz - [10:0] = 0x436
      /// CdClock 3: [27:26] = 11b; 675    Mhz - [10:0] = 0x544

      switch (GtConfig->CdClock) {
        case 0 :
          Data32Or = V_SA_CDCLK_CTL_CD_FREQ_SELECT_2 | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_337_5;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_0;
          break;
        case 1 :
          Data32Or = V_SA_CDCLK_CTL_CD_FREQ_SELECT_0 | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_450;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_1;
          break;
        case 2 :
          Data32Or = V_SA_CDCLK_CTL_CD_FREQ_SELECT_1 | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_540;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_2;
          break;
        case 3 :
        case 0xFF :
          Data32Or = V_SA_CDCLK_CTL_CD_FREQ_SELECT_3 | V_SA_CDCLK_CTL_CD_FREQ_DECIMAL_675;
          VoltageLevel = V_SA_GTTMMADR_MAILBOX_DATA_LOW_VOLTAGE_LEVEL_3;
          break;
        default:
          return EFI_INVALID_PARAMETER;
      }
    }
    //
    // Enable Display Power Well
    //
    EnablePowerWell (GttMmAdr);
    //
    // Inform Power control of upcoming frequency change
    //
    PollRunBusyClear (GttMmAdr, MAILBOX_TIMEOUT); // Poll run-busy before start

    while (WaitTime != 0) { //3ms loop
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_DATA_LOW_OFFSET, 0x00000003);  // mailbox_low       = 0x00000003
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_DATA_HIGH_OFFSET, 0x00000000); // mailbox_high      = 0x00000000
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_INTERFACE_OFFSET, 0x80000007); // mailbox Interface = 0x80000007
      PollRunBusyClear (GttMmAdr, MAILBOX_TIMEOUT);   // Poll Run Busy cleared
      //
      // Check for MailBox Data read status successful
      //
      if ((MmioRead32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_DATA_LOW_OFFSET) & BIT0) == 1) {
        DEBUG ((DEBUG_INFO, "Mailbox Data low read Successfull \n"));
        break;
      }
      MicroSecondDelay (MAILBOX_WAITTIME);
      WaitTime = WaitTime - MAILBOX_WAITTIME;
    }
    //
    // 3ms Timeout
    //
    if (WaitTime == 0) {
      DEBUG ((DEBUG_INFO, "CDCLK initialization failed , not changing CDCLK \n"));
    } else {
      DEBUG ((DEBUG_INFO, "Enabling CDCLK  \n"));
      //
      // Enable CDCLK PLL and change the CDCLK_CTL register
      //
      if (!GraphicsGen9Enable) {
        MmioAndThenOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET, B_SA_GTTMMADR_CDCLK_PLL_RATIO_MASK, CdClkPllRatio);
        MmioOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET, B_SA_CDCLK_PLL_ENABLE_BIT);
        PollGtReady (GttMmAdr, R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET, B_SA_CDCLK_PLL_LOCK_BIT, B_SA_CDCLK_PLL_LOCK_BIT);
      } else {
        ///
        /// If DPLL_CTRL1 (0x6C058) BIT[3:1] == 100b or 101b (2.16 GHz or 4.32 GHz), toggle the frequency select to get the PLL to recover.
        ///
        CdClkRegValue = MmioRead32(GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET);
        DpModeLinkRate = (((MmioRead32(GttMmAdr + R_SA_GTTMMADR_DPLL_CTRL_OFFSET)) >> 1) & 0x07);
        if (DpModeLinkRate == 0x04 || DpModeLinkRate == 0x05) {
          MmioOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, BIT19);
          MmioOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET_GEN9, B_SA_CDCLK_PLL_ENABLE_BIT);
          PollGtReady (GttMmAdr, R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET_GEN9, B_SA_CDCLK_PLL_LOCK_BIT, B_SA_CDCLK_PLL_LOCK_BIT);

          MmioAnd32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, (UINT32)(~(BIT27 | BIT26)));
          MmioOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, (UINT32)((CdClkRegValue & (BIT27 | BIT26))));
          MmioAnd32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, (UINT32)(~BIT19));
        } else {
        MmioOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET_GEN9, B_SA_CDCLK_PLL_ENABLE_BIT);
        PollGtReady (GttMmAdr, R_SA_GTTMMADR_CDCLK_PLL_ENABLE_OFFSET_GEN9, B_SA_CDCLK_PLL_LOCK_BIT, B_SA_CDCLK_PLL_LOCK_BIT);
        }
      }
      MmioAndThenOr32 (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET, B_SA_GT_CD_CLK_FREQ_MASK, Data32Or);
      DEBUG ((DEBUG_INFO, "CdClkInit: CdClock 0X%X CDCLK_CTL 0X%X\n", (GtConfig->CdClock), MmioRead32 ((UINTN) (GttMmAdr + R_SA_GTTMMADR_CDCLK_CTL_OFFSET))));
      //
      //Inform Power controller of the selected freq
      //
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_DATA_LOW_OFFSET, VoltageLevel);
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_DATA_HIGH_OFFSET, 0x00000000);
      MmioWrite32 (GttMmAdr + R_SA_GTTMMADR_MAILBOX_INTERFACE_OFFSET, 0x80000007);
    }
  }
  return EFI_SUCCESS;
}
/**
  Enables Power Well 1 for platform

  @param[in] GttMmAdr            - Base Address of IGFX MMIO BAR

  @retval EFI_SUCCESS            - Power well 1 Enabled
  @retval EFI_UNSUPPORTED        - Power well 1 programming Failed
  @retval EFI_TIMEOUT            - Timed out
**/
EFI_STATUS
EnablePowerWell1 (
  IN  UINT32     GttMmAdr
  )
{
  EFI_STATUS     Status;
  BOOLEAN        GraphicsGen9Enable;

  GraphicsGen9Enable = IsGraphicsGen9();
  //
  // Poll for PG0 Fuse distribution status
  //
  Status = PollGtReady (GttMmAdr, R_SA_GTTMMADR_FUSE_STATUS_OFFSET, B_SA_GTTMMADR_FUSE_STATUS_PG0_DIST_STATUS, B_SA_GTTMMADR_FUSE_STATUS_PG0_DIST_STATUS);
  if (Status != EFI_SUCCESS) {
    return EFI_UNSUPPORTED;
  }
  //
  // Enable PG1 and then Poll for PG1 state
  //
  if (!GraphicsGen9Enable) {
    MmioOr32 (GttMmAdr + R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_ENABLE);
    Status = PollGtReady (GttMmAdr, R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_STATE, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_STATE);
  } else {
    MmioOr32 (GttMmAdr + R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_ENABLE_GEN9);
    Status = PollGtReady (GttMmAdr, R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_STATE_GEN9, B_SA_GTTMMADR_PWR_WELL_CTL_PG_1_STATE_GEN9);
  }

  return Status;
}

/**
  Program the Display Power Wells supported by platform

  @param[in] GttMmAdr            - Base Address of IGFX MMIO BAR

  @retval EFI_SUCCESS            - Power well programming finished successfully
  @retval EFI_UNSUPPORTED        - Power well programming failed
  @retval EFI_TIMEOUT            - Timed out
**/
EFI_STATUS
EnablePowerWell (
  IN  UINT32     GttMmAdr
)
{
  EFI_STATUS        Status;
  BOOLEAN           GraphicsGen9Enable;

  GraphicsGen9Enable = IsGraphicsGen9();

  DEBUG ((DEBUG_INFO, "EnablePowerWell Started !\n"));
  //
  // Enable the power well 1
  //
  Status = EnablePowerWell1 (GttMmAdr);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "EnablePowerWell1 () has failed!\n"));
    return Status;
  }
  //
  // Enable power well 2
  //
  Status = EnablePowerWell2 (GttMmAdr);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_WARN, "EnablePowerWell2 () has failed!\n"));
    return Status;
  }

  if (!GraphicsGen9Enable) {
    //
    // Enable power well 3
    //
    Status = EnablePowerWell3 (GttMmAdr);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_WARN, "EnablePowerWell3 () has failed!\n"));
      return Status;
    }
  }

  DEBUG ((DEBUG_INFO, "EnablePowerWell Successfull \n"));
  return EFI_SUCCESS;
}

/**
  InitializeDisplayAudio: Initialize display engine for iDisplay Audio programming.

  This function is called by PCH Init Pre-mem code to program CD clock freq.
  CD clock program steps involve enable PG1 & PG2 and P-code notification.

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_ABORTED             S3 boot - display already initialized
  @retval EFI_UNSUPPORTED         iGfx disabled, iDisplay Audio not present
  @retval EFI_NOT_FOUND           SaPolicy or temporary GTT base address not found
**/
EFI_STATUS
InitializeDisplayAudio (
  VOID
  )
{
  UINT64                      McD2BaseAddress;
  SI_PREMEM_POLICY_PPI        *SiPreMemPolicyPpi;
  GRAPHICS_PEI_PREMEM_CONFIG  *GtPreMemConfig;
  UINTN                        GttMmAdr;
  EFI_STATUS                   Status;
  UINT32                       Msac;
  LARGE_INTEGER                GmAdrValue;
  UINT8                        MsacGen9;
  BOOLEAN                      GraphicsGen9Enable;

  Msac               = 0;
  MsacGen9           = 0;
  GraphicsGen9Enable = IsGraphicsGen9();

  DEBUG ((DEBUG_INFO, "InitializeDisplayAudio() Start\n"));

  McD2BaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, 0);
  if (!GraphicsGen9Enable) {
    Msac = PciSegmentRead32(McD2BaseAddress + R_SA_IGD_MSAC_OFFSET);
  } else {
    MsacGen9 = PciSegmentRead8(McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9);
  }

  if (PciSegmentRead16 (McD2BaseAddress + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    DEBUG ((DEBUG_INFO, "iGFX not enabled - iDisplayAudio not supported - Exit!\n"));
    return EFI_UNSUPPORTED;
  }

  ///
  /// Check if GttMmAdr has been already assigned, initialize if not
  ///
  GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;
  if (GttMmAdr == 0) {
    ///
    /// Get SA Policy settings through the SaInitConfigBlock PPI
    ///
    Status = PeiServicesLocatePpi (
               &gSiPreMemPolicyPpiGuid,
               0,
               NULL,
               (VOID **) &SiPreMemPolicyPpi
               );
    if (EFI_ERROR (Status) || (SiPreMemPolicyPpi == NULL)) {
      DEBUG ((DEBUG_WARN, "SaPolicy PPI not found - Exit!\n"));
      return EFI_NOT_FOUND;
    }

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gGraphicsPeiPreMemConfigGuid, (VOID *) &GtPreMemConfig);
    ASSERT_EFI_ERROR (Status);

    GttMmAdr = GtPreMemConfig->GttMmAdr;
    if (GttMmAdr == 0) {
      DEBUG ((DEBUG_WARN, "Temporary GttMmAdr Bar is not initialized - Exit!\n"));
      return EFI_NOT_FOUND;
    }

    ///
    /// Program and read back GTT Memory Mapped BAR
    ///
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GTTMMADR, (UINT32) (GttMmAdr & 0xFF000000));
    GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;

    if (!GraphicsGen9Enable) {
      PciSegmentAndThenOr32 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET, (UINT32)~(BIT20 + BIT19 + BIT18 + BIT17 + BIT16), SA_GT_APERTURE_SIZE_256MB << 16);
    } else {
      PciSegmentAndThenOr8 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9, (UINT8) ~(BIT4 + BIT3 + BIT2 + BIT1 + BIT0), SA_GT_APERTURE_SIZE_256MB);
    }

    GmAdrValue.Data = GtPreMemConfig->GmAdr64;
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GMADR, GmAdrValue.Data32.Low);
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GMADR + 4, GmAdrValue.Data32.High);
  }

  if (!IgfxCmdRegEnabled()) {
    ///
    /// Enable Bus Master and Memory access on 0:2:0 if not enabled
    ///
    PciSegmentOr16 (McD2BaseAddress + PCI_COMMAND_OFFSET, (BIT2 | BIT1));
  }
  //
  // Enable PCH Reset Handshake
  //
  MmioOr32 ((GttMmAdr + R_SA_GTTMMADR_NDE_RSTWRN_OPT_OFFSET), BIT4);
  //
  // Enable Display Power Well
  //
  EnablePowerWell (GttMmAdr);
  if (!GraphicsGen9Enable) {
    //
    // Enable Audio Buffer
    //
    MmioOr32 (GttMmAdr + R_SA_GTTMMADR_AUDIO_PIN_BUF_CTL_OFFSET, B_SA_GTTMMADR_AUDIO_PIN_BUF_CTL_ENABLE);
  } else {
    //
    // Enable Misc IO Power
    //
    MmioOr32 (GttMmAdr + R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, BIT1);
    PollGtReady (GttMmAdr, R_SA_GTTMMADR_PWR_WELL_CTL_OFFSET, BIT0, BIT0);
  }
  ///
  /// Program Aperture Size MSAC register based on policy
  ///
  if (!GraphicsGen9Enable) {
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET, Msac);
  } else {
    PciSegmentWrite8 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9, MsacGen9);
  }

  DEBUG ((DEBUG_INFO, "InitializeDisplayAudio() End\n"));
  return EFI_SUCCESS;
}

/**
  ConfigureIDispAudioFrequency: Configures iDisplay Audio BCLK frequency and T-Mode

  @param[in] RequestedBclkFrequency     IDisplay Link clock frequency to be set
  @param[in] RequestedTmode             IDisplay Link T-Mode to be set

  @retval EFI_NOT_FOUND                 SA Policy PPI or GT config block not found, cannot initialize GttMmAdr
  @retval EFI_UNSUPPORTED               iDisp link unsupported frequency
  @retval EFI_SUCCESS                   The function completed successfully
**/
EFI_STATUS
ConfigureIDispAudioFrequency (
  IN       HDAUDIO_LINK_FREQUENCY   RequestedBclkFrequency,
  IN       HDAUDIO_IDISP_TMODE      RequestedTmode
  )
{
  UINT64                     McD2BaseAddress;
  SI_POLICY_PPI             *SiPreMemPolicyPpi;
  GRAPHICS_PEI_PREMEM_CONFIG *GtPreMemConfig;
  UINTN                      GttMmAdr;
  UINT32                     Data32And;
  UINT32                     Data32Or;
  EFI_STATUS                 Status;
  UINT32                     Msac;
  LARGE_INTEGER              GmAdrValue;
  UINT8                      MsacGen9;
  BOOLEAN                    GraphicsGen9Enable;

  Msac               = 0;
  MsacGen9           = 0;
  GraphicsGen9Enable = IsGraphicsGen9();

  DEBUG ((DEBUG_INFO, "ConfigureIDispAudioFrequency() Start\n"));
  McD2BaseAddress = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, 0);
  if (!GraphicsGen9Enable) {
    Msac = PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET);
  } else {
    MsacGen9 = PciSegmentRead8 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9);
  }

  if (PciSegmentRead16 (McD2BaseAddress + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    DEBUG ((DEBUG_INFO, "iGFX not enabled - frequency switching for iDisplay link not supported - Exit!\n"));
    return EFI_UNSUPPORTED;
  }

  ///
  /// Check if GttMmAdr has been already assigned, initialize if not
  ///
  GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;
  if (GttMmAdr == 0) {
    ///
    /// Get SA Policy settings through the SaInitConfigBlock PPI
    ///
    Status = PeiServicesLocatePpi (
               &gSiPreMemPolicyPpiGuid,
               0,
               NULL,
               (VOID **) &SiPreMemPolicyPpi
               );
    if (EFI_ERROR (Status) || (SiPreMemPolicyPpi == NULL)) {
      DEBUG ((DEBUG_WARN, "SaPolicy PPI not found - Exit!\n"));
      return EFI_NOT_FOUND;
    }

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gGraphicsPeiPreMemConfigGuid, (VOID *) &GtPreMemConfig);
    ASSERT_EFI_ERROR (Status);

    GttMmAdr = GtPreMemConfig->GttMmAdr;
    if (GttMmAdr == 0) {
      DEBUG ((DEBUG_WARN, "Temporary GttMmAdr Bar is not initialized - Exit!\n"));
      return EFI_NOT_FOUND;
    }

    ///
    /// Program and read back GTT Memory Mapped BAR
    ///
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GTTMMADR, (UINT32) (GttMmAdr & 0xFF000000));
    GttMmAdr = (PciSegmentRead32 (McD2BaseAddress + R_SA_IGD_GTTMMADR)) & 0xFFFFFFF0;

    GmAdrValue.Data = GtPreMemConfig->GmAdr64;
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GMADR, GmAdrValue.Data32.Low);
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_GMADR + 4, GmAdrValue.Data32.High);
    if (!GraphicsGen9Enable) {
      PciSegmentAndThenOr32 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET, (UINT32)~(BIT20 + BIT19 + BIT18 + BIT17 + BIT16), SA_GT_APERTURE_SIZE_256MB << 16);
    } else {
      PciSegmentAndThenOr8 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9, (UINT8) ~(BIT4 + BIT3 + BIT2 + BIT1 + BIT0), SA_GT_APERTURE_SIZE_256MB);
    }
  }

  switch (RequestedBclkFrequency) {
    case HdaLinkFreq96MHz:
      //
      // SA IGD: GttMmAdr + 0x65900[4:3] = 10b (96MHz)
      //
      Data32And = (UINT32) ~(B_SA_IGD_AUD_FREQ_CNTRL_48MHZ);
      Data32Or  = (UINT32) B_SA_IGD_AUD_FREQ_CNTRL_96MHZ;
      break;
    case HdaLinkFreq48MHz:
      //
      // SA IGD: GttMmAdr + 0x65900[4:3] = 01b (48MHz)
      //
      Data32And = (UINT32) ~(B_SA_IGD_AUD_FREQ_CNTRL_96MHZ);
      Data32Or  = (UINT32) B_SA_IGD_AUD_FREQ_CNTRL_48MHZ;
      break;
    default:
      DEBUG ((DEBUG_WARN, "iGFX: Unsupported iDisplay Audio link frequency - Exit!\n"));
      return EFI_UNSUPPORTED;
  }

  if (!GraphicsGen9Enable) {
    Data32And &= (UINT32) ~(B_SA_IGD_AUD_FREQ_CNTRL_TMODE);
    switch (RequestedTmode) {
      case HdaIDispMode2T:
        //
        // SA IGD: GttMmAdr + 0x65900[15:14] = 01b (2T)
        //
        Data32Or |= (UINT32) (V_SA_IGD_AUD_FREQ_CNTRL_TMODE_2T << N_SA_IGD_AUD_FREQ_CNTRL_TMODE);
        break;
      case HdaIDispMode4T:
        //
        // SA IGD: GttMmAdr + 0x65900[15:14] = 00b (4T)
        //
        Data32Or |= (UINT32) (V_SA_IGD_AUD_FREQ_CNTRL_TMODE_4T << N_SA_IGD_AUD_FREQ_CNTRL_TMODE);
        break;
      case HdaIDispMode8T:
        //
        // SA IGD: GttMmAdr + 0x65900[15:14] = 10b (8T)
        //
        Data32Or |= (UINT32) (V_SA_IGD_AUD_FREQ_CNTRL_TMODE_8T << N_SA_IGD_AUD_FREQ_CNTRL_TMODE);
        break;
      case HdaIDispMode16T:
        //
        // SA IGD: GttMmAdr + 0x65900[15:14] = 11b (16T)
        //
        Data32Or |= (UINT32) (V_SA_IGD_AUD_FREQ_CNTRL_TMODE_16T << N_SA_IGD_AUD_FREQ_CNTRL_TMODE);
        break;
      default:
        DEBUG ((DEBUG_WARN, "iGFX: Unsupported iDisplay Audio T-mode - Exit!\n"));
        return EFI_UNSUPPORTED;
    }
  } else {
    if (RequestedTmode == HdaIDispMode1T) {
      //
      // SA IGD: 1T Mode [15] = 1b
      //
      Data32Or |= (UINT32) B_SA_IGD_AUD_FREQ_CNTRL_TMODE;
    }
  }

  if (!IgfxCmdRegEnabled()) {
    ///
    /// Enable Bus Master and Memory access on 0:2:0
    ///
    PciSegmentOr16 (McD2BaseAddress + PCI_COMMAND_OFFSET, (BIT2 | BIT1));
  }

  ///
  /// Program iDisplay Audio link frequency and T-mode
  ///
  MmioAndThenOr32 ((UINTN) (GttMmAdr + R_SA_IGD_AUD_FREQ_CNTRL_OFFSET), Data32And, Data32Or);

  ///
  /// Program iDisplay Audio detect Frame sync early
  ///
  if (!GraphicsGen9Enable) {
    MmioAndThenOr32 ((UINTN) (GttMmAdr + R_SA_IGD_AUD_FREQ_CNTRL_OFFSET),
      (UINT32) ~B_SA_IGD_AUD_FREQ_CNTRL_BCLKS,
      V_SA_IGD_AUD_FREQ_CNTRL_1BCLKS << N_SA_IGD_AUD_FREQ_CNTRL_BCLKS);

    DEBUG ((DEBUG_INFO, "iGFX: iDisplay Audio link frequency setting: 0x%X\n", MmioRead32 ((UINTN) (GttMmAdr + R_SA_IGD_AUD_FREQ_CNTRL_OFFSET))));
  } else {
    MmioAndThenOr32 ((UINTN) (GttMmAdr + R_SA_IGD_AUD_FREQ_CNTRL_OFFSET), Data32And, Data32Or);
  }

  ///
  /// Program Aperture Size MSAC register based on policy
  ///
  if (!GraphicsGen9Enable) {
    PciSegmentWrite32 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET, Msac);
  } else {
    PciSegmentWrite8 (McD2BaseAddress + R_SA_IGD_MSAC_OFFSET_GEN9, MsacGen9);
  }

  DEBUG ((DEBUG_INFO, "ConfigureIDispAudioFrequency() End\n"));
  return EFI_SUCCESS;
}
