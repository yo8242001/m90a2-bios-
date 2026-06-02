/** @file
OEM Board GPIO override table, please port OEM board GPIO setting here...
**/
#ifndef _OEM_GPIO_TABLE_CFL_H_ERB_H
#define _OEM_GPIO_TABLE_CFL_H_ERB_H

#include <Pins/GpioPinsVer2H.h>
#include <Library/GpioLib.h>
#include <Library/GpioConfig.h>

//EIP485944 [USI][Lenovo-AIO][M90a] PCH GPIO Table for M90a power on BIOS. >>++
static GPIO_INIT_CONFIG mOemGpioTableRklSUdimmDdr4[] =
{
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_A
// ====================================================================================================================================================================================================

  {GPIO_VER2_H_GPP_A0,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_IO0
  {GPIO_VER2_H_GPP_A1,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_IO1
  {GPIO_VER2_H_GPP_A2,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_IO2
  {GPIO_VER2_H_GPP_A3,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_IO3
  {GPIO_VER2_H_GPP_A4,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_CS0#
  {GPIO_VER2_H_GPP_A5,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_CLK
  {GPIO_VER2_H_GPP_A6,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_RESET#
  {GPIO_VER2_H_GPP_A10,  {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_ALERT0_N
  {GPIO_VER2_H_GPP_A11,  {GpioPadModeGpio,     GpioHostOwnDefault, GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //ESPI_ALERT1_N
  {GPIO_VER2_H_GPP_A14,  {GpioPadModeGpio,     GpioHostOwnGpio,    GpioDirOut,     GpioOutLow,     GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //CNVI_EN_N
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_B
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_B0,   {GpioPadModeGpio,     GpioHostOwnGpio,    GpioDirOut,     GpioOutLow    , GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SMBUS_ISP
  {GPIO_VER2_H_GPP_B3,   {GpioPadModeGpio,     GpioHostOwnGpio,    GpioDirOut,     GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //M.2_DISABLE2_N
  {GPIO_VER2_H_GPP_B4,   {GpioPadModeGpio,     GpioHostOwnGpio,    GpioDirOut,     GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //M.2_DISABLE1_N
  {GPIO_VER2_H_GPP_B9,   {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //M.2_SSD1_CLKREQ_N
  {GPIO_VER2_H_GPP_B12,  {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SLP_S0_N
  {GPIO_VER2_H_GPP_B13,  {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //PLTRST_N
  {GPIO_VER2_H_GPP_B14,  {GpioPadModeNative1,  GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntLevel | GpioIntNmi, GpioPlatformReset, GpioTermWpd20K  }}, //SPKR_PCH
  {GPIO_VER2_H_GPP_B15,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirOut,     GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //WIN_LOCK_STS_N
  {GPIO_VER2_H_GPP_B16,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //WIN_LOCK_N
  {GPIO_VER2_H_GPP_B17,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //DARKNESS_N
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_C
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_C0,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SMB_CLK_STBY
  {GPIO_VER2_H_GPP_C1,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SMB_DATA_STBY
  {GPIO_VER2_H_GPP_C11,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CLEAR_CMOS_N
  {GPIO_VER2_H_GPP_C16,  {GpioPadModeNative1,   GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SDA_E3
  {GPIO_VER2_H_GPP_C17,  {GpioPadModeNative1,   GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SCL_E3
  {GPIO_VER2_H_GPP_C18,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //WOR_N
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_D
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_D5,   {GpioPadModeNative2,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CNV_RF_RESET#
  {GPIO_VER2_H_GPP_D6,   {GpioPadModeNative2,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //MODEM_-CLKREQ
  {GPIO_VER2_H_GPP_D9,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SML0CLK
  {GPIO_VER2_H_GPP_D10,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SML0DATA
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_E
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_E0,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //GPU_CARD_DET_N 
  {GPIO_VER2_H_GPP_E1,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //RFID_DET_N
  {GPIO_VER2_H_GPP_E2,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirOut,     GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //PCH_GPU_RST_N 
  {GPIO_VER2_H_GPP_E3,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DP_DDI2_DET_N
  {GPIO_VER2_H_GPP_E4,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CARD_READER_DET
  {GPIO_VER2_H_GPP_E5,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CAMERA_DET
  {GPIO_VER2_H_GPP_E6,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //MULTI_TOUCH_DET
  {GPIO_VER2_H_GPP_E7,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirOut,     GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //EIP584026
  {GPIO_VER2_H_GPP_E8,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //PCH_SATA_LED_N
  {GPIO_VER2_H_GPP_E9,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioHostDeepReset, GpioTermNone  }}, //USB31_OCP#12 
  {GPIO_VER2_H_GPP_E10,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioHostDeepReset, GpioTermNone  }}, //USB31_OCP#3 
  {GPIO_VER2_H_GPP_E11,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioHostDeepReset, GpioTermNone  }}, //USB31_OCP#45
  {GPIO_VER2_H_GPP_E12,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioHostDeepReset, GpioTermNone  }}, //USB31_OCP#6
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_F
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_F8,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirOut,     GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //PCH_GPU_PWR_EN
  {GPIO_VER2_H_GPP_F13,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirInInv,   GpioOutHigh,    GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock  }}, //PCH_GPU_PWR_GD
  {GPIO_VER2_H_GPP_F14,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //EIP584026
  {GPIO_VER2_H_GPP_F15,  {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //H_SKTOCC_N
  {GPIO_VER2_H_GPP_F21,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //eDP_BKLTCTL
  {GPIO_VER2_H_GPP_F22,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //VCCIO_VID1
  {GPIO_VER2_H_GPP_F23,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //VCCIO_VID2
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_G
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_G12,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DDI2_CTRLCLK
  {GPIO_VER2_H_GPP_G13,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DDI2_CTRLDATA
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_H
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_H0,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CLKREQ_LAN_N
  {GPIO_VER2_H_GPP_H1,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CLKREQ_M.2_WLAN_N
  {GPIO_VER2_H_GPP_H19,  {GpioPadModeNative1,   GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SDA_E3(FOR TOF)
  {GPIO_VER2_H_GPP_H20,  {GpioPadModeNative1,   GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SCL_E3(FOR TOF) 
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_I
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_I1,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DP_DDI2_HPD
  {GPIO_VER2_H_GPP_I2,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DDI3_HPD
  {GPIO_VER2_H_GPP_I5,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DDI1_CTRLCLK
  {GPIO_VER2_H_GPP_I6,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DDI1_CTRLDATA
  {GPIO_VER2_H_GPP_I11,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioHostDeepReset, GpioTermNone  }}, //USB31_OCP#7
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_J
// ====================================================================================================================================================================================================
//EIP559647 [Lenovo][M90a-2] Check GPIO table with Power-on BIOS >>*
//  {GPIO_VER2_H_GPP_J1,   {GpioPadModeNative2,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CPU_VC-CIO_P-WR_GATE#
  {GPIO_VER2_H_GPP_J1,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CPU_VC-CIO_P-WR_GATE#
//EIP559647 [Lenovo][M90a-2] Check GPIO table with Power-on BIOS >>*
  {GPIO_VER2_H_GPP_J2,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CNV_BRI_DT(STRAP)
  {GPIO_VER2_H_GPP_J3,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CNV_BRI_RSP(STRAP)
  {GPIO_VER2_H_GPP_J4,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CNV_BRI_DT(STRAP)
  {GPIO_VER2_H_GPP_J5,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //CNV_BRI_RSP(STRAP)
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_K
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID0
  {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID1
  {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID2
  {GPIO_VER2_H_GPP_K3,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID3
  {GPIO_VER2_H_GPP_K4,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID4
  {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID5
  {GPIO_VER2_H_GPP_K7,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //EDP_HPD
  {GPIO_VER2_H_GPP_K8,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //GPP_K8_CORE_VID0)
  {GPIO_VER2_H_GPP_K9,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //GPP_K9_CORE_VID1
  {GPIO_VER2_H_GPP_K10,  {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //DP_SINK_HPD
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_R
// ====================================================================================================================================================================================================
  {GPIO_VER2_H_GPP_R0,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //AUDIO_BITCLK
  {GPIO_VER2_H_GPP_R1,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //AUDIO_SYNC
  {GPIO_VER2_H_GPP_R2,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //AUDIO_SDOUT
  {GPIO_VER2_H_GPP_R3,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //AUDIO_SDIN
  {GPIO_VER2_H_GPP_R4,   {GpioPadModeNative1,   GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //AUDIO_RST_N
  {GPIO_VER2_H_GPP_R15,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirOut,    GpioOutDefault,     GpioIntDefault,            GpioPlatformReset, GpioTermNone  ,GpioPadUnlock }}, //TOF_INT_N
  {GPIO_VER2_H_GPP_R17,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone }}, //SPI_TPM_PIRQ
  {GPIO_VER2_H_GPP_R18,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone   }}, //SIO_SCI_N
  {GPIO_VER2_H_GPP_R19,   {GpioPadModeGpio,      GpioHostOwnGpio,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //COM_PORT_DET_N
// ====================================================================================================================================================================================================
// #define GPIO_VER2_H_GROUP_GPP_GPD
// ====================================================================================================================================================================================================
//EIP603746 >>*//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. >>
//-#if Project_Type == 0
//-  {GPIO_VER2_H_GPD2,   { GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //LANWAKE_R_N  
//-#else
//-  {GPIO_VER2_H_GPD2,   { GpioPadModeGpio,    GpioHostOwnAcpi,  GpioDirInInv, GpioOutDefault, GpioIntLevel| GpioIntSci,            GpioPlatformReset, GpioTermNone  }}, //LANWAKE_R_N  for Realtek LAN
//-#endif
//EIP603746 <<*//EIP563089 [USI][Lenovo-AIO][M90a-2] System cannot wake on LAN. <<
  {GPIO_VER2_H_GPD3,   {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //PWRBTN_N
  {GPIO_VER2_H_GPD4,   {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SLP_S3_N
  {GPIO_VER2_H_GPD5,   {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //SLP_S4_N
  {GPIO_VER2_H_GPD8,   {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //PCH_SUSCLK
  {GPIO_VER2_H_GPD9,   {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone   }}, //SLP_WLAN_N
  {GPIO_VER2_H_GPD11,  {GpioPadModeNative1,    GpioHostOwnDefault,  GpioDirDefault, GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone   }}, //LAN_DISABLE_N)                      
  {0x0}
};
#endif  
