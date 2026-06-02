/** @file
 Common Data Share for Platform Configuration Data Tool Init.

@copyright
 INTEL CONFIDENTIAL
  Copyright 2019 Intel Corporation.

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
  by the user, subject to the additional terms of the license agreement.rporation.

@par Specification Reference:
**/

#ifndef _PLATFORM_CONFIG_TOOL_COMMON_DATA_SHARE_H_
#define _PLATFORM_CONFIG_TOOL_COMMON_DATA_SHARE_H_

#include "PlatformConfigToolInit.h"
#include "PlatformConfigToolStructures.h"

//
// Commom File Names
//
CHAR8 *PctConfigFileNames[] = {
  "GpioPreMem",
  "GpioPostMem",
  "AcpiConfig"
};

//
// Guid File Names
//
EFI_GUID  *PctConfigFileGuids[] = {
            &gPctPreMemFileNameGuid,
            &gPctPostMemFileNameGuid,
            &gPctAcpiFileNameGuid
};

UINTN  PctConfigFileCount = sizeof (PctConfigFileGuids) / sizeof (EFI_GUID *);
//
// Data Type Guids
//
PCT_CONFIG_DATA_TYPE_GUID  PctConfigDataTypeGuids[] = {
                             {PctPreMemGpio, &gPctPreMemGpioDataTypeGuid},
                             {PctPostMemGpio, &gPctPostMemGpioDataTypeGuid},
                             {PctAcpi, &gPctAcpiDataTypeGuid}
};

UINTN PctConfigDataTypeGuidsCount = sizeof (PctConfigDataTypeGuids) / sizeof (PCT_CONFIG_DATA_TYPE_GUID);


static GPIO_PIN_STRING GpioPad [] = {
  {GPIO_VER2_LP_GPP_A0, "A0"},
  {GPIO_VER2_LP_GPP_A1, "A1"},
  {GPIO_VER2_LP_GPP_A2, "A2"},
  {GPIO_VER2_LP_GPP_A3, "A3"},
  {GPIO_VER2_LP_GPP_A4, "A4"},
  {GPIO_VER2_LP_GPP_A5, "A5"},
  {GPIO_VER2_LP_GPP_A6, "A6"},
  {GPIO_VER2_LP_GPP_A7, "A7"},
  {GPIO_VER2_LP_GPP_A8, "A8"},
  {GPIO_VER2_LP_GPP_A9, "A9"},
  {GPIO_VER2_LP_GPP_A10, "A10"},
  {GPIO_VER2_LP_GPP_A11, "A11"},
  {GPIO_VER2_LP_GPP_A12, "A12"},
  {GPIO_VER2_LP_GPP_A13, "A13"},
  {GPIO_VER2_LP_GPP_A14, "A14"},
  {GPIO_VER2_LP_GPP_A15, "A15"},
  {GPIO_VER2_LP_GPP_A16, "A16"},
  {GPIO_VER2_LP_GPP_A17, "A17"},
  {GPIO_VER2_LP_GPP_A18, "A18"},
  {GPIO_VER2_LP_GPP_A19, "A19"},
  {GPIO_VER2_LP_GPP_A20, "A20"},
  {GPIO_VER2_LP_GPP_A21, "A21"},
  {GPIO_VER2_LP_GPP_A22, "A22"},
  {GPIO_VER2_LP_GPP_A23, "A23"},
  {GPIO_VER2_LP_ESPI_CLK_LOOPBK, "ESPI_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPP_B0, "B0"},
  {GPIO_VER2_LP_GPP_B1, "B1"},
  {GPIO_VER2_LP_GPP_B2, "B2"},
  {GPIO_VER2_LP_GPP_B3, "B3"},
  {GPIO_VER2_LP_GPP_B4, "B4"},
  {GPIO_VER2_LP_GPP_B5, "B5"},
  {GPIO_VER2_LP_GPP_B6, "B6"},
  {GPIO_VER2_LP_GPP_B7, "B7"},
  {GPIO_VER2_LP_GPP_B8, "B8"},
  {GPIO_VER2_LP_GPP_B9, "B9"},
  {GPIO_VER2_LP_GPP_B10, "B10"},
  {GPIO_VER2_LP_GPP_B11, "B11"},
  {GPIO_VER2_LP_GPP_B12, "B12"},
  {GPIO_VER2_LP_GPP_B13, "B13"},
  {GPIO_VER2_LP_GPP_B14, "B14"},
  {GPIO_VER2_LP_GPP_B15, "B15"},
  {GPIO_VER2_LP_GPP_B16, "B16"},
  {GPIO_VER2_LP_GPP_B17, "B17"},
  {GPIO_VER2_LP_GPP_B18, "B18"},
  {GPIO_VER2_LP_GPP_B19, "B19"},
  {GPIO_VER2_LP_GPP_B20, "B20"},
  {GPIO_VER2_LP_GPP_B21, "B21"},
  {GPIO_VER2_LP_GPP_B22, "B22"},
  {GPIO_VER2_LP_GPP_B23, "B23"},
  {GPIO_VER2_LP_GSPI0_CLK_LOOPBK, "GSPI0_CLK_LOOPBK"},
  {GPIO_VER2_LP_GSPI1_CLK_LOOPBK, "GSPI1_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPP_C0, "C0"},
  {GPIO_VER2_LP_GPP_C1, "C1"},
  {GPIO_VER2_LP_GPP_C2, "C2"},
  {GPIO_VER2_LP_GPP_C3, "C3"},
  {GPIO_VER2_LP_GPP_C4, "C4"},
  {GPIO_VER2_LP_GPP_C5, "C5"},
  {GPIO_VER2_LP_GPP_C6, "C6"},
  {GPIO_VER2_LP_GPP_C7, "C7"},
  {GPIO_VER2_LP_GPP_C8, "C8"},
  {GPIO_VER2_LP_GPP_C9, "C9"},
  {GPIO_VER2_LP_GPP_C10, "C10"},
  {GPIO_VER2_LP_GPP_C11, "C11"},
  {GPIO_VER2_LP_GPP_C12, "C12"},
  {GPIO_VER2_LP_GPP_C13, "C13"},
  {GPIO_VER2_LP_GPP_C14, "C14"},
  {GPIO_VER2_LP_GPP_C15, "C15"},
  {GPIO_VER2_LP_GPP_C16, "C16"},
  {GPIO_VER2_LP_GPP_C17, "C17"},
  {GPIO_VER2_LP_GPP_C18, "C18"},
  {GPIO_VER2_LP_GPP_C19, "C19"},
  {GPIO_VER2_LP_GPP_C20, "C20"},
  {GPIO_VER2_LP_GPP_C21, "C21"},
  {GPIO_VER2_LP_GPP_C22, "C22"},
  {GPIO_VER2_LP_GPP_C23, "C23"},
  {GPIO_VER2_LP_GPP_D0, "D0"},
  {GPIO_VER2_LP_GPP_D1, "D1"},
  {GPIO_VER2_LP_GPP_D2, "D2"},
  {GPIO_VER2_LP_GPP_D3, "D3"},
  {GPIO_VER2_LP_GPP_D4, "D4"},
  {GPIO_VER2_LP_GPP_D5, "D5"},
  {GPIO_VER2_LP_GPP_D6, "D6"},
  {GPIO_VER2_LP_GPP_D7, "D7"},
  {GPIO_VER2_LP_GPP_D8, "D8"},
  {GPIO_VER2_LP_GPP_D9, "D9"},
  {GPIO_VER2_LP_GPP_D10, "D10"},
  {GPIO_VER2_LP_GPP_D11, "D11"},
  {GPIO_VER2_LP_GPP_D12, "D12"},
  {GPIO_VER2_LP_GPP_D13, "D13"},
  {GPIO_VER2_LP_GPP_D14, "D14"},
  {GPIO_VER2_LP_GPP_D15, "D15"},
  {GPIO_VER2_LP_GPP_D16, "D16"},
  {GPIO_VER2_LP_GPP_D17, "D17"},
  {GPIO_VER2_LP_GPP_D18, "D18"},
  {GPIO_VER2_LP_GPP_D19, "D19"},
  {GPIO_VER2_LP_GSPI2_CLK_LOOPBK, "GSPI2_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPP_E0, "E0"},
  {GPIO_VER2_LP_GPP_E1, "E1"},
  {GPIO_VER2_LP_GPP_E2, "E2"},
  {GPIO_VER2_LP_GPP_E3, "E3"},
  {GPIO_VER2_LP_GPP_E4, "E4"},
  {GPIO_VER2_LP_GPP_E5, "E5"},
  {GPIO_VER2_LP_GPP_E6, "E6"},
  {GPIO_VER2_LP_GPP_E7, "E7"},
  {GPIO_VER2_LP_GPP_E8, "E8"},
  {GPIO_VER2_LP_GPP_E9, "E9"},
  {GPIO_VER2_LP_GPP_E10, "E10"},
  {GPIO_VER2_LP_GPP_E11, "E11"},
  {GPIO_VER2_LP_GPP_E12, "E12"},
  {GPIO_VER2_LP_GPP_E13, "E13"},
  {GPIO_VER2_LP_GPP_E14, "E14"},
  {GPIO_VER2_LP_GPP_E15, "E15"},
  {GPIO_VER2_LP_GPP_E16, "E16"},
  {GPIO_VER2_LP_GPP_E17, "E17"},
  {GPIO_VER2_LP_GPP_E18, "E18"},
  {GPIO_VER2_LP_GPP_E19, "E19"},
  {GPIO_VER2_LP_GPP_E20, "E20"},
  {GPIO_VER2_LP_GPP_E21, "E21"},
  {GPIO_VER2_LP_GPP_E22, "E22"},
  {GPIO_VER2_LP_GPP_E23, "E23"},
  {GPIO_VER2_LP_GPPE_CLK_LOOPBK,"GPPE_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPP_F0, "F0"},
  {GPIO_VER2_LP_GPP_F1, "F1"},
  {GPIO_VER2_LP_GPP_F2, "F2"},
  {GPIO_VER2_LP_GPP_F3, "F3"},
  {GPIO_VER2_LP_GPP_F4, "F4"},
  {GPIO_VER2_LP_GPP_F5, "F5"},
  {GPIO_VER2_LP_GPP_F6, "F6"},
  {GPIO_VER2_LP_GPP_F7, "F7"},
  {GPIO_VER2_LP_GPP_F8, "F8"},
  {GPIO_VER2_LP_GPP_F9, "F9"},
  {GPIO_VER2_LP_GPP_F10, "F10"},
  {GPIO_VER2_LP_GPP_F11, "F11"},
  {GPIO_VER2_LP_GPP_F12, "F12"},
  {GPIO_VER2_LP_GPP_F13, "F13"},
  {GPIO_VER2_LP_GPP_F14, "F14"},
  {GPIO_VER2_LP_GPP_F15, "F15"},
  {GPIO_VER2_LP_GPP_F16, "F16"},
  {GPIO_VER2_LP_GPP_F17, "F17"},
  {GPIO_VER2_LP_GPP_F18, "F18"},
  {GPIO_VER2_LP_GPP_F19, "F19"},
  {GPIO_VER2_LP_GPP_F19, "F20"},
  {GPIO_VER2_LP_GPP_F19, "F21"},
  {GPIO_VER2_LP_GPP_F19, "F22"},
  {GPIO_VER2_LP_GPP_F19, "F23"},
  {GPIO_VER2_LP_GPPF_CLK_LOOPBK, "GPPF_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPP_H0, "H0"},
  {GPIO_VER2_LP_GPP_H1, "H1"},
  {GPIO_VER2_LP_GPP_H2, "H2"},
  {GPIO_VER2_LP_GPP_H3, "H3"},
  {GPIO_VER2_LP_GPP_H4, "H4"},
  {GPIO_VER2_LP_GPP_H5, "H5"},
  {GPIO_VER2_LP_GPP_H6, "H6"},
  {GPIO_VER2_LP_GPP_H7, "H7"},
  {GPIO_VER2_LP_GPP_H8, "H8"},
  {GPIO_VER2_LP_GPP_H9, "H9"},
  {GPIO_VER2_LP_GPP_H10, "H10"},
  {GPIO_VER2_LP_GPP_H11, "H11"},
  {GPIO_VER2_LP_GPP_H12, "H12"},
  {GPIO_VER2_LP_GPP_H13, "H13"},
  {GPIO_VER2_LP_GPP_H14, "H14"},
  {GPIO_VER2_LP_GPP_H15, "H15"},
  {GPIO_VER2_LP_GPP_H16, "H16"},
  {GPIO_VER2_LP_GPP_H17, "H17"},
  {GPIO_VER2_LP_GPP_H18, "H18"},
  {GPIO_VER2_LP_GPP_H19, "H19"},
  {GPIO_VER2_LP_GPP_H20, "H20"},
  {GPIO_VER2_LP_GPP_H21, "H21"},
  {GPIO_VER2_LP_GPP_H22, "H22"},
  {GPIO_VER2_LP_GPP_H23, "H23"},
  {GPIO_VER2_LP_GPP_R0, "R0"},
  {GPIO_VER2_LP_GPP_R1, "R1"},
  {GPIO_VER2_LP_GPP_R2, "R2"},
  {GPIO_VER2_LP_GPP_R3, "R3"},
  {GPIO_VER2_LP_GPP_R4, "R4"},
  {GPIO_VER2_LP_GPP_R5, "R5"},
  {GPIO_VER2_LP_GPP_R6, "R6"},
  {GPIO_VER2_LP_GPP_R7, "R7"},
  {GPIO_VER2_LP_GPP_S0, "S0"},
  {GPIO_VER2_LP_GPP_S1, "S1"},
  {GPIO_VER2_LP_GPP_S2, "S2"},
  {GPIO_VER2_LP_GPP_S3, "S3"},
  {GPIO_VER2_LP_GPP_S4, "S4"},
  {GPIO_VER2_LP_GPP_S5, "S5"},
  {GPIO_VER2_LP_GPP_S6, "S6"},
  {GPIO_VER2_LP_GPP_S7, "S7"},
  {GPIO_VER2_LP_GPP_T0, "T0"},
  {GPIO_VER2_LP_GPP_T1, "T1"},
  {GPIO_VER2_LP_GPP_T2, "T2"},
  {GPIO_VER2_LP_GPP_T3, "T3"},
  {GPIO_VER2_LP_GPP_T4, "T4"},
  {GPIO_VER2_LP_GPP_T5, "T5"},
  {GPIO_VER2_LP_GPP_T6, "T6"},
  {GPIO_VER2_LP_GPP_T7, "T7"},
  {GPIO_VER2_LP_GPP_T8, "T8"},
  {GPIO_VER2_LP_GPP_T9, "T9"},
  {GPIO_VER2_LP_GPP_T10, "T10"},
  {GPIO_VER2_LP_GPP_T11, "T11"},
  {GPIO_VER2_LP_GPP_T12, "T12"},
  {GPIO_VER2_LP_GPP_T13, "T13"},
  {GPIO_VER2_LP_GPP_T14, "T14"},
  {GPIO_VER2_LP_GPP_T15, "T15"},
  {GPIO_VER2_LP_GPP_U1, "U1"},
  {GPIO_VER2_LP_GPP_U2, "U2"},
  {GPIO_VER2_LP_GPP_U3, "U3"},
  {GPIO_VER2_LP_GPP_U4, "U4"},
  {GPIO_VER2_LP_GPP_U5, "U5"},
  {GPIO_VER2_LP_GPP_U6, "U6"},
  {GPIO_VER2_LP_GPP_U7, "U7"},
  {GPIO_VER2_LP_GPP_U8, "U8"},
  {GPIO_VER2_LP_GPP_U9, "U9"},
  {GPIO_VER2_LP_GPP_U10, "U10"},
  {GPIO_VER2_LP_GPP_U11, "U11"},
  {GPIO_VER2_LP_GPP_U12, "U12"},
  {GPIO_VER2_LP_GPP_U13, "U13"},
  {GPIO_VER2_LP_GPP_U14, "U14"},
  {GPIO_VER2_LP_GPP_U11, "U15"},
  {GPIO_VER2_LP_GPP_U12, "U16"},
  {GPIO_VER2_LP_GPP_U13, "U17"},
  {GPIO_VER2_LP_GPP_U14, "U18"},
  {GPIO_VER2_LP_GPP_U15, "U19"},
  {GPIO_VER2_LP_GSPI3_CLK_LOOPBK, "GSPI3_CLK_LOOPBK"},
  {GPIO_VER2_LP_GSPI4_CLK_LOOPBK, "GSPI4_CLK_LOOPBK"},
  {GPIO_VER2_LP_GSPI5_CLK_LOOPBK, "GSPI5_CLK_LOOPBK"},
  {GPIO_VER2_LP_GSPI6_CLK_LOOPBK, "GSPI6_CLK_LOOPBK"},
  {GPIO_VER2_LP_GPD0, "GPD0"},
  {GPIO_VER2_LP_GPD1, "GPD1"},
  {GPIO_VER2_LP_GPD2, "GPD2"},
  {GPIO_VER2_LP_GPD3, "GPD3"},
  {GPIO_VER2_LP_GPD4, "GPD4"},
  {GPIO_VER2_LP_GPD5, "GPD5"},
  {GPIO_VER2_LP_GPD6, "GPD6"},
  {GPIO_VER2_LP_GPD7, "GPD7"},
  {GPIO_VER2_LP_GPD8, "GPD8"},
  {GPIO_VER2_LP_GPD9, "GPD9"},
  {GPIO_VER2_LP_GPD10, "GPD10"},
  {GPIO_VER2_LP_GPD11, "GPD11"},
  {GPIO_VER2_LP_INPUT3VSEL, "INPUT3VSEL"},
  {GPIO_VER2_LP_SLP_LANB, "SLP_LANB"},
  {GPIO_VER2_LP_SLP_SUSB, "SLP_SUSB"},
  {GPIO_VER2_LP_WAKEB, "WAKEB"},
  {GPIO_VER2_LP_DRAM_RESETB, "DRAM_RESETB"},
  {GPIO_VER2_LP_VGPIO0, "VGPIO0"},
  {GPIO_VER2_LP_VGPIO4, "VGPIO4"},
  {GPIO_VER2_LP_VGPIO5, "VGPIO5"},
  {GPIO_VER2_LP_VGPIO6, "VGPIO6"},
  {GPIO_VER2_LP_VGPIO7, "VGPIO7"},
  {GPIO_VER2_LP_VGPIO8, "VGPIO8"},
  {GPIO_VER2_LP_VGPIO9, "VGPIO9"},
  {GPIO_VER2_LP_VGPIO10, "VGPIO10"},
  {GPIO_VER2_LP_VGPIO11, "VGPIO11"},
  {GPIO_VER2_LP_VGPIO12, "VGPIO12"},
  {GPIO_VER2_LP_VGPIO13, "VGPIO13"},
  {GPIO_VER2_LP_VGPIO18, "VGPIO18"},
  {GPIO_VER2_LP_VGPIO19, "VGPIO19"},
  {GPIO_VER2_LP_VGPIO20, "VGPIO20"},
  {GPIO_VER2_LP_VGPIO21, "VGPIO21"},
  {GPIO_VER2_LP_VGPIO22, "VGPIO22"},
  {GPIO_VER2_LP_VGPIO23, "VGPIO23"},
  {GPIO_VER2_LP_VGPIO24, "VGPIO24"},
  {GPIO_VER2_LP_VGPIO25, "VGPIO25"},
  {GPIO_VER2_LP_VGPIO30, "VGPIO30"},
  {GPIO_VER2_LP_VGPIO31, "VGPIO31"},
  {GPIO_VER2_LP_VGPIO32, "VGPIO32"},
  {GPIO_VER2_LP_VGPIO33, "VGPIO33"},
  {GPIO_VER2_LP_VGPIO34, "VGPIO34"},
  {GPIO_VER2_LP_VGPIO35, "VGPIO35"},
  {GPIO_VER2_LP_VGPIO36, "VGPIO36"},
  {GPIO_VER2_LP_VGPIO37, "VGPIO37"},
  {GPIO_VER2_LP_SPI0_IO_2, "SPI0_IO_2"},
  {GPIO_VER2_LP_SPI0_IO_3, "SPI0_IO_3"},
  {GPIO_VER2_LP_SPI0_MOSI_IO_0, "SPI0_MOSI_IO_0"},
  {GPIO_VER2_LP_SPI0_MISO_IO_1, "SPI0_MISO_IO_1"},
  {GPIO_VER2_LP_SPI0_TPM_CSB, "SPI0_TPM_CSB"},
  {GPIO_VER2_LP_SPI0_FLASH_0_CSB, "SPI0_FLASH_0_CSB"},
  {GPIO_VER2_LP_SPI0_FLASH_1_CSB, "SPI0_FLASH_1_CSB"},
  {GPIO_VER2_LP_SPI0_CLK, "SPI0_CLK"},
  {GPIO_VER2_LP_SPI0_CLK_LOOPBK, "SPI0_CLK_LOOPBK"},
  {GPIO_VER2_LP_HDACPU_SDI, "HDACPU_SDI"},
  {GPIO_VER2_LP_HDACPU_SDO, "HDACPU_SDO"},
  {GPIO_VER2_LP_HDACPU_SCLK, "HDACPU_SCLK"},
  {GPIO_VER2_LP_PM_SYNC, "PM_SYNC"},
  {GPIO_VER2_LP_PECI, "PECI"},
  {GPIO_VER2_LP_CPUPWRGD, "CPUPWRGD"},
  {GPIO_VER2_LP_THRMTRIPB, "THRMTRIPB"},
  {GPIO_VER2_LP_PLTRST_CPUB, "PLTRST_CPUB"},
  {GPIO_VER2_LP_PM_DOWN, "PM_DOWN"},
  {GPIO_VER2_LP_TRIGGER_IN, "TRIGGER_IN"},
  {GPIO_VER2_LP_TRIGGER_OUT, "TRIGGER_OUT"},
  {GPIO_VER2_LP_UFS_RESETB, "UFS_RESETB"},
  {GPIO_VER2_LP_CLKOUT_CPURTC, "CLKOUT_CPURTC"},
  {GPIO_VER2_LP_VCCST_OVERRIDE, "VCCST_OVERRIDE"},
  {GPIO_VER2_LP_C10_WAKE, "C10_WAKE"},
  {GPIO_VER2_LP_JTAG_TDO, "JTAG_TDO"},
  {GPIO_VER2_LP_JTAGX, "JTAGX"},
  {GPIO_VER2_LP_PRDYB, "PRDYB"},
  {GPIO_VER2_LP_PREQB, "PREQB"},
  {GPIO_VER2_LP_CPU_TRSTB, "CPU_TRSTB"},
  {GPIO_VER2_LP_JTAG_TDI, "JTAG_TDI"},
  {GPIO_VER2_LP_JTAG_TMS, "JTAG_TMS"},
  {GPIO_VER2_LP_JTAG_TCK, "JTAG_TCK"},
  {GPIO_VER2_LP_DBG_PMODE, "DBG_PMODE"},
  {GPIO_VER2_LP_L_BKLTEN, "L_BKLTEN"},
  {GPIO_VER2_LP_L_BKLTCTL, "L_BKLTCTL"},
  {GPIO_VER2_LP_L_VDDEN, "L_VDDEN"},
  {GPIO_VER2_LP_SYS_PWROK, "SYS_PWROK"},
  {GPIO_VER2_LP_SYS_RESETB, "SYS_RESETB"},
  {GPIO_VER2_LP_MLK_RSTB, "MLK_RSTB"},
  {GPIO_VER2_LP_MLK, "MLK"}
};

static GPIO_PIN_STRING GpioPadMode [] = {
  {GpioHardwareDefault, "GpioDefault"},
  {GpioPadModeGpio, "Gpio"},
  {GpioPadModeNative1, "Native1"},
  {GpioPadModeNative2, "Native2"},
  {GpioPadModeNative3, "Native3"},
  {GpioPadModeNative4, "Native4"},
  {GpioPadModeNative5, "Native5"},
  {GpioPadModeNative6, "Native6"},
  {GpioPadModeNative6, "Native7"}
};

static GPIO_PIN_STRING GpioPadOwner [] = {
  {GpioHostOwnDefault, "HostOwnDefault"},
  {GpioHostOwnAcpi, "HostOwnAcpi"},
  {GpioHostOwnGpio, "HostOwnGpio"}
};

static GPIO_PIN_STRING GpioDirection [] = {
  {GpioDirDefault, "DirDefault"},
  {GpioDirInOut, "DirInOut"},
  {GpioDirInInvOut, "DirInInvOut"},
  {GpioDirIn, "DirIn"},
  {GpioDirInInv, "DirInInv"},
  {GpioDirOut, "DirOut"},
  {GpioDirNone, "DirNone"}
};

static GPIO_PIN_STRING GpioOutputState [] = {
  {GpioOutDefault, "OutDefault"},
  {GpioOutLow, "OutLow"},
  {GpioOutHigh, "OutHigh"}
};

static GPIO_PIN_STRING GpioInterruptConfiguration [] = {
  {GpioIntDefault, "IntDefault"},
  {GpioIntDis, "IntDis"},
  {GpioIntNmi, "IntNmi"},
  {GpioIntSmi, "IntSmi"},
  {GpioIntSci, "IntSci"},
  {GpioIntApic, "IntApic"},
  {GpioIntLevel, "IntLevel"},
  {GpioIntEdge, "IntEdge"},
  {GpioIntLvlEdgDis, "IntLvlEdgDis"},
  {GpioIntBothEdge, "IntBothEdge"}
};

static GPIO_PIN_STRING GpioResetConfiguration [] = {
  {GpioResetDefault, "ResetDefault"},
  {GpioResumeReset, "ResumeReset"},
  {GpioHostDeepReset, "HostDeepReset"},
  {GpioPlatformReset, "PlatformtReset"},
  {GpioDswReset, "DswReset"}
};

static GPIO_PIN_STRING GpioElectricalConfiguration [] = {
  {GpioTermDefault, "TermDefault"},
  {GpioTermNone, "TermNone"},
  {GpioTermWpd5K, "TermWpd5K"},
  {GpioTermWpd20K, "TermWpd20K"},
  {GpioTermWpu1K, "TermWpu1K"},
  {GpioTermWpu2K, "TermWpu2K"},
  {GpioTermWpu5K, "TermWpu5K"},
  {GpioTermWpu20K, "TermWpu20K"},
  {GpioTermWpu1K2K, "TermWpu1K2K"},
  {GpioTermNative, "TermNative"}
};

static GPIO_PIN_STRING GpioLockConfiguration [] = {
  {GpioLockDefault, "LockDefault"},
  {GpioPadConfigUnlock, "PadConfigUnlock"},
  {GpioPadConfigLock, "PadConfigLock"},
  {GpioOutputStateUnlock, "OutputStateUnlock"},
  {GpioPadUnlock, "PadUnlock"},
  {GpioPadLock, "PadLock"}
};

GPIO_PIN_STRING GpioOtherConfiguration [] = {
  {GpioRxRaw1Default, "RxRaw1Default"},
  {GpioRxRaw1Dis, "RxRaw1Dis"},
  {GpioRxRaw1En, "RxRaw1En"}
};

GPIO_PIN_STRING *GpioConfiguration [] = {
  GpioPad,
  GpioPadMode,
  GpioPadOwner,
  GpioDirection,
  GpioOutputState,
  GpioInterruptConfiguration,
  GpioResetConfiguration,
  GpioElectricalConfiguration,
  GpioLockConfiguration,
  GpioOtherConfiguration
};

UINTN DebugOutputGpioCount [] = {
  sizeof (GpioPad) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioPadMode) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioPadOwner) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioDirection) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioOutputState) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioInterruptConfiguration) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioResetConfiguration) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioElectricalConfiguration) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioLockConfiguration) / sizeof (GPIO_PIN_STRING),
  sizeof (GpioOtherConfiguration) / sizeof (GPIO_PIN_STRING)
};

#endif // _PLATFORM_CONFIG_DATA_SHARE_H_
