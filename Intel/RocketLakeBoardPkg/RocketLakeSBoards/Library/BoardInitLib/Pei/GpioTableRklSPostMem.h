/** @file
  GPIO definition table for RocketLake S UDimm 4 Layers and 6 Layer

@copyright
  INTEL CONFIDENTIAL
  Copyright 2012 - 2021 Intel Corporation. All rights reserved
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by such
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.
  This file contains an 'Intel Peripheral Driver' and is
  licensed for Intel CPUs and chipsets under the terms of your
  license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the
  license agreement.
**/
#ifndef _ROCKETLAKE_S_GPIO_TABLE_H_
#define _ROCKETLAKE_S_GPIO_TABLE_H_

#include <Pins/GpioPinsVer2H.h>
#include <Library/GpioLib.h>
#include <Library/GpioConfig.h>

static GPIO_INIT_CONFIG mGpioTableRklSSodimmDdr4[] =
{
//     GPIO Pin,               Pmode,         GPI_IS,          GpioDir,      GPIOTxState   GPIRoutConfig, RxEvCfg, PadRstCfg,         Term,

//2x4 ATX CPU power 12V conector
  {GPIO_VER2_H_GPP_G7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // 2X4_POWER_DETECT

//Audio
  {GPIO_VER2_H_GPP_F5,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioPlatformReset, GpioTermNone, GpioPadConfigUnlock }}, // CODEC_INT_N
  {GPIO_VER2_H_GPP_H10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // CODEC_1P8PWR_EN
  {GPIO_VER2_H_GPP_J8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset,  GpioTermNone }}, // PCH_SPKR_AMP_PD_N

//Aux power
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset, GpioTermNone }}, // PEG_PCIE_SLOT_AUXPWR_EN

//BIOS Configuration/Recovery
  {GPIO_VER2_H_GPP_B18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GSPI0_MOSI
  {GPIO_VER2_H_GPP_F10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // PCH_CONFIG_JUMPER

//CNVI VR
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioResumeReset, GpioTermNone }}, // GPP_A_14_CLKOUT_48

//CPU Socket
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // H_SKTOCC_N

//DGPU
  {GPIO_VER2_H_GPP_F7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_SEL_N
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_EN_N
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_OK

//DNX LED
  {GPIO_VER2_H_GPP_F9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DNX_IN_PROG_AUX_NBIAS

//EC
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // EC_SMI_N
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,   GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PM_SLP_S0_CS_N

//Home button
  {GPIO_VER2_H_GPP_H13,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // HOME_BTN_N

  //M.2 Key-E Slot for Wifi
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // BT_RF_KILL_N
  {GPIO_VER2_H_GPP_F12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_WLAN_RST_N
  {GPIO_VER2_H_GPP_H6,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WLAN_PEWAKE_N
  {GPIO_VER2_H_GPP_I9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioHostDeepReset, GpioTermNone }}, // WIFI_RF_KILL_N

//M.2 Key-M Slot (PCH SSD)
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M2_SSD_PWREN
  {GPIO_VER2_H_GPP_H7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD_RST_N
  {GPIO_VER2_H_GPP_H23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_PLN_DELAY_SEL

//Others
  {GPIO_VER2_H_GPP_R12,  {GpioPadModeGpio, GpioHostOwnGpio,  GpioDirIn,  GpioOutDefault,  GpioIntLevel,               GpioPlatformReset, GpioTermNone }},

//PCIE Slot#2
  {GPIO_VER2_H_GPP_F16,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_PCIESLOT2_RST_N
  {GPIO_VER2_H_GPP_H9,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // SLOT2_WAKE_N
  {GPIO_VER2_H_GPP_H11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCIE_SLOT2_PWREN

//PCIE Slot#3
  {GPIO_VER2_H_GPP_F11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_PCIESLOT3_PWREN
  {GPIO_VER2_H_GPP_F17,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_PCIESLOT3_RST_N
  {GPIO_VER2_H_GPP_G4,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // SLOT3_WAKE_N

//PLN circuit
  {GPIO_VER2_H_GPP_G3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLN_DELAY_EN

//PU/PD resistors (default PD)
  {GPIO_VER2_H_GPP_D11,  {GpioPadModeGpio, GpioHostOwnGpio,  GpioDirIn,   GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GFX_CRB_DETECT
  {GPIO_VER2_H_GPP_J9,   {GpioPadModeGpio, GpioHostOwnGpio,  GpioDirIn,   GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // SV_DETECT

//RTD3 GPIO header for PEG Slot
  {GPIO_VER2_H_GPP_E0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTB_L
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTA_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTA_L
  {GPIO_VER2_H_GPP_E4,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTA_L
  {GPIO_VER2_H_GPP_E5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTB_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_F0,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTB_L
  {GPIO_VER2_H_GPP_F3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTC_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_F4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTC_L
  {GPIO_VER2_H_GPP_H5,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTC_L

//SATA#2
  {GPIO_VER2_H_GPP_H17,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA2_PWR_EN

//SATA#3
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA3_PWR_EN

//SATA#1B
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA1B_PWR_EN

//TBT AIC
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PLUG_EVENT_AIC_N
  {GPIO_VER2_H_GPP_K4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_FRC_PWR_AIC
  {GPIO_VER2_H_GPP_G0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // I2C_ALERT_TBTAIC_P2

//TTK3
  {GPIO_VER2_H_GPP_G6,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SPI_TPM_PIRQ_N

//Test Setup Menu
  {GPIO_VER2_H_GPP_I8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GPP_I_8_DDPC_CTRLDATA

//Type-C PD Controller
  {GPIO_VER2_H_GPP_H8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DEVICE_DET_G3_N
  {GPIO_VER2_H_GPP_I3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioHostDeepReset, GpioTermNone }}, // S0IX_ENTRY_ACK
  {GPIO_VER2_H_GPP_G1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioHostDeepReset, GpioTermNone }}, // S0IX_ENTRY_REQ

//1st PD AIC
  {GPIO_VER2_H_GPP_I10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioHostDeepReset, GpioTermNone }}, // DG_PD_AIC_PRESENCE_N
  {GPIO_VER2_H_GPP_H15,  {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // I2C_ALERT_P1_PD2PCH_N

//2nd PD AIC
  {GPIO_VER2_H_GPP_H0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DG_PDAIC2_PRESENCE_N
  {GPIO_VER2_H_GPP_B2,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // I2C_EC_INT_PDAIC2


//U.2 connector
  {GPIO_VER2_H_GPP_F2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLTRST_TBT_RST_R_N

//Volume Controller
  {GPIO_VER2_H_GPP_H14,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // VOL_UP_PCH
  {GPIO_VER2_H_GPP_K11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // VOL_DOWN_PCH

//VCCIO VR
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID1
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID2

//Wired LAN - Foxville
  {GPIO_VER2_H_GPD1,     {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // Wired LAN - Foxville
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLTRST_FOX_N
  {GPIO_VER2_H_GPP_B1,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioHostDeepReset, GpioTermNone }}, // FOX_WAKE_N. Set to SCI based on the setup option.
  {GPIO_VER2_H_GPP_K10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // LAN_FOX_ON. Set Output high based on the setup option.

  {0x0}
};

static GPIO_INIT_CONFIG mGpioTableRklSUdimmDdr4[] =
{
//     GPIO Pin,               Pmode,         GPI_IS,          GpioDir,      GPIOTxState   GPIRoutConfig, RxEvCfg, PadRstCfg,         Term,

//2x4 ATX CPU power 12V conector
  {GPIO_VER2_H_GPP_G7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault,     GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // 2X4_POWER_DETECT

//Audio
  {GPIO_VER2_H_GPP_F5,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioPlatformReset, GpioTermNone, GpioPadConfigUnlock }}, // CODEC_INT_N
  {GPIO_VER2_H_GPP_H10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // CODEC_1P8PWR_EN
  {GPIO_VER2_H_GPP_J8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset,  GpioTermNone }}, // PCH_SPKR_AMP_PD_N

//Aux power
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset, GpioTermNone }}, // PEG_PCIE_SLOT_AUXPWR_EN

//BIOS Configuration/Recovery
  {GPIO_VER2_H_GPP_B18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GSPI0_MOSI
  {GPIO_VER2_H_GPP_F10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // PCH_CONFIG_JUMPER

//CNVI VR
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioResumeReset, GpioTermNone }}, // GPP_A_14_CLKOUT_48

//CPU Socket
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // H_SKTOCC_N

//DGPU
  {GPIO_VER2_H_GPP_F7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_SEL_N
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_EN_N
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_OK

//DNX LED
  {GPIO_VER2_H_GPP_F9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DNX_IN_PROG_AUX_NBIAS

//EC
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio, GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,                GpioPlatformReset, GpioTermNone }}, // EC_SMI_N
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio, GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,   GpioIntDefault,             GpioPlatformReset, GpioTermNone }}, // PM_SLP_S0_CS_N

//Home button
  {GPIO_VER2_H_GPP_H13,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // HOME_BTN_N

//M.2 Key-E Slot for Wifi
  {GPIO_VER2_H_GPP_B2,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // UART_BT_WAKE_N
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // BT_RF_KILL_N
  {GPIO_VER2_H_GPP_F12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_WLAN_RST_N
  {GPIO_VER2_H_GPP_H6,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WLAN_PEWAKE_N
  {GPIO_VER2_H_GPP_I9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioHostDeepReset,  GpioTermNone }}, // WIFI_RF_KILL_N

//M.2 Key-M Slot (PCH SSD)
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M2_SSD_PWREN
  {GPIO_VER2_H_GPP_H7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD_RST_N
  {GPIO_VER2_H_GPP_H23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_PLN_DELAY_SEL

//M.2 Key-M Slot (CPU SSD)
  {GPIO_VER2_H_GPP_H16,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // CPU_SSD_PWREN
  {GPIO_VER2_H_GPP_F18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD2_RST_N

//Others
  {GPIO_VER2_H_GPP_R12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,  GpioOutDefault,  GpioIntLevel,               GpioPlatformReset, GpioTermNone }},

//PCIE Slot#2
  {GPIO_VER2_H_GPP_F16,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_PCIESLOT2_RST_N
  {GPIO_VER2_H_GPP_H9,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // SLOT2_WAKE_N
  {GPIO_VER2_H_GPP_H11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCIE_SLOT2_PWREN

//PCIE Slot#3
  {GPIO_VER2_H_GPP_F11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_PCIESLOT3_PWREN
  {GPIO_VER2_H_GPP_F17,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_PCIESLOT3_RST_N
  {GPIO_VER2_H_GPP_G4,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,                GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // SLOT3_WAKE_N

//PLN circuit
  {GPIO_VER2_H_GPP_G3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLN_DELAY_EN

//PU/PD resistors (default PD)
  {GPIO_VER2_H_GPP_D11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault,  GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // GFX_CRB_DETECT
  {GPIO_VER2_H_GPP_J9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault,  GpioIntLevel,             GpioPlatformReset,  GpioTermNone }}, // SV_DETECT

//PD AIC
  {GPIO_VER2_H_GPP_I10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioHostDeepReset,  GpioTermNone }}, // DG_PD_AIC_PRESENCE_N

//RTD3 GPIO header for PEG Slot
  {GPIO_VER2_H_GPP_E0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTB_L
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTA_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTA_L
  {GPIO_VER2_H_GPP_E4,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTA_L
  {GPIO_VER2_H_GPP_E5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTB_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_F0,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTB_L
  {GPIO_VER2_H_GPP_F3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTC_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_F4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTC_L
  {GPIO_VER2_H_GPP_H5,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTC_L

//SATA#2
  {GPIO_VER2_H_GPP_H17,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA2_PWR_EN

//SATA#3
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirOut,    GpioOutHigh,   GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA3_PWR_EN

//SATA#1B
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,   GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SATA1B_PWR_EN

//TBT AIC
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PLUG_EVENT_AIC_N
  {GPIO_VER2_H_GPP_K4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_FRC_PWR_AIC
  {GPIO_VER2_H_GPP_G0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // I2C_ALERT_TBTAIC_P2

//TTK3
  {GPIO_VER2_H_GPP_G6,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SPI_TPM_PIRQ_N

//Test Setup Menu
  {GPIO_VER2_H_GPP_I8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,              GpioPlatformReset,  GpioTermNone }}, // GPP_I_8_DDPC_CTRLDATA

//USB PD Controller
  {GPIO_VER2_H_GPP_H8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DEVICE_DET_G3_N
  {GPIO_VER2_H_GPP_I3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,              GpioHostDeepReset, GpioTermNone }}, // S0IX_ENTRY_ACK
  {GPIO_VER2_H_GPP_G1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioHostDeepReset, GpioTermNone }}, // S0IX_ENTRY_REQ

//U.2 connector
  {GPIO_VER2_H_GPP_F2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLTRST_TBT_RST_R_N

//Volume Controller
  {GPIO_VER2_H_GPP_H14,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // VOL_UP_PCH
  {GPIO_VER2_H_GPP_K11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // VOL_DOWN_PCH

//VCCIO VR
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID1
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID2

//Wired LAN - Foxville
  {GPIO_VER2_H_GPD1,     {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // Wired LAN - Foxville
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLTRST_FOX_N
  {GPIO_VER2_H_GPP_B1,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge,               GpioHostDeepReset, GpioTermNone }}, // FOX_WAKE_N. Set to SCI based on the setup option.
  {GPIO_VER2_H_GPP_K10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // LAN_FOX_EN. Set Output high based on the setup option.

  {0x0}
};

GLOBAL_REMOVE_IF_UNREFERENCED GPIO_INIT_CONFIG mRklSTouchPanelGpioTable[] =
{
  // Touch Panel , Same pins shared between THC and I2C based Panel,
 {GPIO_VER2_H_GPP_I7,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,          GpioPlatformReset,  GpioTermNone }}, // TCHPNL_PWREN
};

static GPIO_INIT_CONFIG mGpioTableRklSAepDdr4[] =
{
  //     GPIO Pin,               Pmode,         GPI_IS,          GpioDir,      GPIOTxState   GPIRoutConfig, RxEvCfg, PadRstCfg,         Term,

//2x4 ATX CPU power 12V conector
  {GPIO_VER2_H_GPP_G7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // 2X4_POWER_DETECT

//Audio
  {GPIO_VER2_H_GPP_H10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // CODEC_1P8PWR_EN
  {GPIO_VER2_H_GPP_J8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PCH_SPKR_AMP_PD_N

//Aux power
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // PEG_PCIE_SLOT_AUXPWR_EN

//BIOS Configuration/Recovery
  {GPIO_VER2_H_GPP_B18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GSPI0_MOSI
  {GPIO_VER2_H_GPP_F10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // PCH_CONFIG_JUMPER

//CNVI VR
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutLow,      GpioIntDefault,            GpioResumeReset, GpioTermNone }}, // GPP_A_14_CLKOUT_48

//CPU Socket
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // H_SKTOCC_N

//DGPU
  {GPIO_VER2_H_GPP_F7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_SEL_N
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_EN_N
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // DGPU_PWR_OK

//EC
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // EC_SMI_N
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PM_SLP_S0_CS_N

//M.2 Key-E Slot for Wifi
  {GPIO_VER2_H_GPP_B2,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // UART_BT_WAKE_N
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // BT_RF_KILL_N
  {GPIO_VER2_H_GPP_F12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_WLAN_RST_N
  {GPIO_VER2_H_GPP_H6,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WLAN_PEWAKE_N
  {GPIO_VER2_H_GPP_I9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioHostDeepReset, GpioTermNone }}, // WIFI_RF_KILL_N
  {GPIO_VER2_H_GPP_D6,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M.2 Key-E Slot for Wifi
  {GPIO_VER2_H_GPP_D7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M.2 Key-E Slot for Wifi
  {GPIO_VER2_H_GPP_D8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M.2 Key-E Slot for Wifi

//M.2 Key-M Slot (PCH SSD)
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M2_SSD_PWREN
  {GPIO_VER2_H_GPP_H7,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD_RST_N
  {GPIO_VER2_H_GPP_H3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M.2_SSD_1_POWEROFF_N

//M.2 Key-M Slot (PCH SSD2)
  {GPIO_VER2_H_GPP_E6,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M2_SSD2_PWREN
  {GPIO_VER2_H_GPP_H4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD2_RST_N
  {GPIO_VER2_H_GPP_H9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // M.2_SSD_2_POWEROFF_N

//M.2 Key-M Slot (CPU SSD)
  {GPIO_VER2_H_GPP_H16,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // CPU_SSD_PWREN
  {GPIO_VER2_H_GPP_F18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // GPIO_SSD2_RST_N
  {GPIO_VER2_H_GPP_H5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SSD_CPU_POWEROFF_N

//Others
  {GPIO_VER2_H_GPP_R12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }},

//PU/PD resistors (default PD)
  {GPIO_VER2_H_GPP_D11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GFX_CRB_DETECT
  {GPIO_VER2_H_GPP_J9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // SV_DETECT

//RTD3 GPIO header for PEG Slot
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SLTA_MAIN_PWR_EN
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PERST_SLTA_L
  {GPIO_VER2_H_GPP_E4,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // WAKE_SLTA_L

//TBT Back Panel
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PLUG_EVENT_PAB_N
  {GPIO_VER2_H_GPP_K3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // USB_FRC_PWR_PAB
  {GPIO_VER2_H_GPP_K4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_PAB_RST_N
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PWR_EN_PAB
  {GPIO_VER2_H_GPP_K6,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_FRC_PWR_PAB
  {GPIO_VER2_H_GPP_H13,  {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // TBT_PAB_WAKE_GPIO

//TBT Front panel
  {GPIO_VER2_H_GPP_F2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_PCD_RST_N
  {GPIO_VER2_H_GPP_F3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PLUG_EVENT_PCD_N
  {GPIO_VER2_H_GPP_F16,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //USB_FRC_PWR_PCD
  {GPIO_VER2_H_GPP_F17,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_CIO_PWR_EN_PCD
  {GPIO_VER2_H_GPP_F20,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // TBT_FRC_PWR_PCD
  {GPIO_VER2_H_GPP_G1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // DG_S0IX_ENTRY_REQ_PD_N
  {GPIO_VER2_H_GPP_G3,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // TBT_PCD_WAKE_GPIO

//PD CONTROLLER1 (BACK PANEL)
  {GPIO_VER2_H_GPP_H18,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, //  I2C_ALERT_PAB_PD_N
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, // DG_S0IX_ENTRY_ACK_BP

//PD CONTROLLER2 (FRONT PANEL)
  {GPIO_VER2_H_GPP_F9,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirInInv,  GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, //  I2C_ALERT_PCD_PD_N
  {GPIO_VER2_H_GPP_F19,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntEdge,               GpioPlatformReset, GpioTermNone }}, //  I2C_ALERT_PCD_PD_N

//TTK3
  {GPIO_VER2_H_GPP_G6,   {GpioPadModeGpio, GpioHostOwnGpio, GpioDirOut,     GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // SPI_TPM_PIRQ_N

//Test Setup Menu
  {GPIO_VER2_H_GPP_I8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirIn,     GpioOutDefault,  GpioIntLevel,              GpioPlatformReset, GpioTermNone }}, // GPP_I_8_DDPC_CTRLDATA

//VCCIO VR
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutLow,      GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID1
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutLow,      GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // VCCIO_VID2

//Wired LAN - Foxville
  {GPIO_VER2_H_GPD1,     {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // Wired LAN - Foxville
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // PLTRST_FOX_N
  {GPIO_VER2_H_GPP_B1,   {GpioPadModeGpio,  GpioHostOwnAcpi, GpioDirInInv,  GpioOutDefault,  GpioIntEdge | GpioIntSci,  GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // FOX_WAKE_N
  {GPIO_VER2_H_GPP_K10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirOut,    GpioOutHigh,     GpioIntDefault,            GpioResumeReset,   GpioTermNone }}, // FOXVILLI

//HI_Z Gpio's not used
  {GPIO_VER2_H_GPP_B23,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPP_C2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPP_C5,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY

  {GPIO_VER2_H_GPP_D0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_D1,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_D2,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_D3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC

  {GPIO_VER2_H_GPP_D12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_E10,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPP_F11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F21,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H8,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H11,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC

  {GPIO_VER2_H_GPP_H12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPP_H15,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPP_I3,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I4,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I12,  {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G0,   {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPD7,     {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // STRAP ONLY
  {GPIO_VER2_H_GPD12,    {GpioPadModeGpio,  GpioHostOwnGpio, GpioDirNone,   GpioOutDefault,  GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, // NC

  {0x0}
};

static GPIO_INIT_CONFIG mGpioTableRklSUdimmOc[] =
{
//     GPIO Pin,               Pmode,         GPI_IS,          GpioDir,      GPIOTxState     GPIRoutConfig, RxEvCfg,   PadRstCfg,         Term,

//M.2 SSD
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_G0
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_G1

//USB OC
  {GPIO_VER2_H_GPP_B20,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioResetDefault,  GpioTermNone }}, //N_GPP_B20
  {GPIO_VER2_H_GPP_D4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_D4 (connected to switch lock)

//DCI
  {GPIO_VER2_H_GPP_D2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // DCI_CLK_R
  {GPIO_VER2_H_GPP_D3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // DCI_DATA_R

//Turbo GPIO Swtich
  {GPIO_VER2_H_GPP_D6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // 4G_LED

//PCIe U.2/ MINI SAS
  {GPIO_VER2_H_GPP_D14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D14

//ThermTrip
  {GPIO_VER2_H_GPP_D19,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D19

//Security Override Strap  Driver
  {GPIO_VER2_H_GPP_D23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D23

//SIO_GP76_SMI_N
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirIn,    GpioOutDefault, GpioIntSmi,               GpioResetDefault,  GpioTermNone }}, // N_GPP_E_3

//EC
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutHigh,    GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E7 (TO EC GPIO)

//Testpoint
  {GPIO_VER2_H_GPP_E5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_E_5
  {GPIO_VER2_H_GPP_H8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H8

//Board ID
  {GPIO_VER2_H_GPP_H10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_0
  {GPIO_VER2_H_GPP_H11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_1
  {GPIO_VER2_H_GPP_H12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_2
  {GPIO_VER2_H_GPP_H13,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_3
  {GPIO_VER2_H_GPP_H14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_4
  {GPIO_VER2_H_GPP_H15,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_5
  {GPIO_VER2_H_GPP_H16,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_6
  {GPIO_VER2_H_GPP_H17,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_7

//Lane Bifuration for x8
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_K2

//Flash Desctriptor Overirde Strap
  {GPIO_VER2_H_GPP_R2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //HDA_SDO

//CPU Socket
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // A_-SKTOCC

//SPI TPM
  {GPIO_VER2_H_GPP_G6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_G6

//NC, Delta - Need not change for BIOS
  {GPIO_VER2_H_GPP_F7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_J8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F18,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_R12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault,  GpioIntLevel,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F16,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F17,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G4,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // NC
  {GPIO_VER2_H_GPP_G3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_D11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_J9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_K11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_B1,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // NC

//Pull-down, Need not change for BIOS
  {GPIO_VER2_H_GPP_B22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_B22
  {GPIO_VER2_H_GPP_H4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H4
  {GPIO_VER2_H_GPP_H6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H6
  {GPIO_VER2_H_GPP_B18,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // N_GPP_B18

//Pull-Up, Need not change for BIOS
  {GPIO_VER2_H_GPD1,     {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GP_D1
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_-DDR_V_SEL
  {GPIO_VER2_H_GPP_B2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_-VRALERT
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_B3
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_B4
  {GPIO_VER2_H_GPP_C3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_C4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_D20,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D20
  {GPIO_VER2_H_GPP_E0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_0
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_1
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_2
  {GPIO_VER2_H_GPP_F0,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // N_GPP_F0
  {GPIO_VER2_H_GPP_F2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F2
  {GPIO_VER2_H_GPP_F3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F3
  {GPIO_VER2_H_GPP_F4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F4
  {GPIO_VER2_H_GPP_F5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F5
  {GPIO_VER2_H_GPP_F10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F10
  {GPIO_VER2_H_GPP_F11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F11
  {GPIO_VER2_H_GPP_F12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F12
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F13
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F22
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F23
  {GPIO_VER2_H_GPP_H2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H2
  {GPIO_VER2_H_GPP_H3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H3
  {GPIO_VER2_H_GPP_H5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H5
  {GPIO_VER2_H_GPP_H7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_H9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H9
  {GPIO_VER2_H_GPP_H22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H22
  {GPIO_VER2_H_GPP_I3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // N_GPP_I3

//end flag
  {0x0}
};

static GPIO_INIT_CONFIG mGpioTableRklSUdimmOcFab3[] =
{
//     GPIO Pin,               Pmode,         GPI_IS,          GpioDir,      GPIOTxState     GPIRoutConfig, RxEvCfg,   PadRstCfg,         Term,

//M.2 SSD
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_G0
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_G1

//USB OC
  {GPIO_VER2_H_GPP_B20,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioResetDefault,  GpioTermNone }}, //N_GPP_B20
  {GPIO_VER2_H_GPP_D4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_D4 (connected to switch lock)

//DCI
  {GPIO_VER2_H_GPP_D2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // DCI_CLK_R
  {GPIO_VER2_H_GPP_D3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // DCI_DATA_R

//Turbo GPIO Swtich
  {GPIO_VER2_H_GPP_D6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // 4G_LED

//PCIe U.2/ MINI SAS
  {GPIO_VER2_H_GPP_D14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D14

//ThermTrip
  {GPIO_VER2_H_GPP_D19,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D19

//Security Override Strap  Driver
  {GPIO_VER2_H_GPP_D23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D23

//SIO_GP76_SMI_N
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirIn,    GpioOutDefault, GpioIntSmi,               GpioResetDefault,  GpioTermNone }}, // N_GPP_E_3

//EC
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutHigh,    GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E7 (TO EC GPIO)

//Testpoint
  {GPIO_VER2_H_GPP_E5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_E_5
  {GPIO_VER2_H_GPP_H8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H8

//Fab3 change
  {GPIO_VER2_H_GPP_H10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H12
  {GPIO_VER2_H_GPP_H13,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H15,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H15
  {GPIO_VER2_H_GPP_H16,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H17,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioResetDefault,  GpioTermNone }}, // NC

//Fab3 Board ID
  {GPIO_VER2_H_GPP_R11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_0
  {GPIO_VER2_H_GPP_R13,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_1
  {GPIO_VER2_H_GPP_R14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_2
  {GPIO_VER2_H_GPP_R15,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_3
  {GPIO_VER2_H_GPP_R16,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_4
  {GPIO_VER2_H_GPP_R17,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_5
  {GPIO_VER2_H_GPP_R18,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_6
  {GPIO_VER2_H_GPP_R19,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // BOARD_ID_7

//Lane Bifuration for x8
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GPP_K2

//Flash Desctriptor Overirde Strap
  {GPIO_VER2_H_GPP_R2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //HDA_SDO

//CPU Socket
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // A_-SKTOCC

//SPI TPM
  {GPIO_VER2_H_GPP_G6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_G6

//NC, Delta - Need not change for BIOS
  {GPIO_VER2_H_GPP_F7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_J8,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_H23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F18,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_R12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault,  GpioIntLevel,            GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F16,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_F17,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G4,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // NC
  {GPIO_VER2_H_GPP_G3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_D11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_J9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_I10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_G1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_K11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntEdge,              GpioPlatformReset, GpioTermNone }}, // NC
  {GPIO_VER2_H_GPP_B1,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // NC

//Pull-down, Need not change for BIOS
  {GPIO_VER2_H_GPP_B22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_B22
  {GPIO_VER2_H_GPP_H4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H4
  {GPIO_VER2_H_GPP_H6,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H6
  {GPIO_VER2_H_GPP_B18,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirIn,    GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // N_GPP_B18

//Pull-Up, Need not change for BIOS
  {GPIO_VER2_H_GPD1,     {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, //N_GP_D1
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_-DDR_V_SEL
  {GPIO_VER2_H_GPP_B2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_-VRALERT
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }},  // N_GPP_B3
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }},  // N_GPP_B4
  {GPIO_VER2_H_GPP_C3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_C4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_D20,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_D20
  {GPIO_VER2_H_GPP_E0,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_0
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_1
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_E_2
  {GPIO_VER2_H_GPP_F0,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirInInv, GpioOutDefault, GpioIntEdge | GpioIntSci, GpioHostDeepReset, GpioTermNone, GpioPadConfigUnlock }}, // N_GPP_F0
  {GPIO_VER2_H_GPP_F2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F2
  {GPIO_VER2_H_GPP_F3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F3
  {GPIO_VER2_H_GPP_F4,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutHigh,    GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F4
  {GPIO_VER2_H_GPP_F5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F5
  {GPIO_VER2_H_GPP_F10,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F10
  {GPIO_VER2_H_GPP_F11,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F11
  {GPIO_VER2_H_GPP_F12,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }},  // N_GPP_F12
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_F13
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F22
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirOut,   GpioOutLow,     GpioIntDefault,           GpioPlatformReset, GpioTermNone }}, // N_GPP_F23
  {GPIO_VER2_H_GPP_H2,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H2
  {GPIO_VER2_H_GPP_H3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H3
  {GPIO_VER2_H_GPP_H5,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H5
  {GPIO_VER2_H_GPP_H7,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H7
  {GPIO_VER2_H_GPP_H9,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H9
  {GPIO_VER2_H_GPP_H22,  {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirNone,  GpioOutDefault, GpioIntDefault,           GpioResetDefault,  GpioTermNone }}, // N_GPP_H22
  {GPIO_VER2_H_GPP_I3,   {GpioPadModeGpio,    GpioHostOwnGpio, GpioDirInInv, GpioOutDefault, GpioIntLevel,             GpioPlatformReset, GpioTermNone }}, // N_GPP_I3

//end flag
  {0x0}
};

static GPIO_INIT_CONFIG mRklSCnvdGpioTable[] =
{
  {GPIO_VER2_H_GPP_J7,   {GpioPadModeGpio,    GpioHostOwnAcpi, GpioDirIn,    GpioOutDefault, GpioIntDefault,           GpioResumeReset,   GpioTermNone }}, // NC
};

#endif // _ROCKETLAKE_S_GPIO_TABLE_H_
