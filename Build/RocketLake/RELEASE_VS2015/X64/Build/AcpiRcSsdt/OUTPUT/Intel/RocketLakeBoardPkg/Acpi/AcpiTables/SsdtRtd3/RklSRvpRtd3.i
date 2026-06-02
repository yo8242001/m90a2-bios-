#undef MIN
#undef MAX
/** @file
  ACPI RTD3 SSDT table for RKL S UDimm 4 Layers and 6 Layers

@copyright
  INTEL CONFIDENTIAL
  Copyright 2019 - 2020 Intel Corporation.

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

DefinitionBlock (
    "Rtd3.aml",
    "SSDT",
    2,
    "Rtd3",
    "RklS_Rvp",
    0x1000
    )
{
External(RTD3, IntObj)
External(S0ID)
External(OSYS)
External(HGMD)
External(\ECON, IntObj)
External(\SLTS)
External(GBED)
External(SDS9)
/** @file
  ACPI RTD3 SSDT table

@copyright
  INTEL CONFIDENTIAL
  Copyright 2011 - 2020 Intel Corporation.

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

External(\_SB.OSCO)
External(\_SB.PC00,DeviceObj)
External(\_SB.PC00.SAT0, DeviceObj)
External(\_SB.PC00.SAT0.PRT0, DeviceObj)
External(\_SB.PC00.SAT0.PRT1, DeviceObj)
External(\_SB.PC00.SAT0.PRT2, DeviceObj)
External(\_SB.PC00.SAT0.PRT3, DeviceObj)
External(\_SB.PC00.SAT0.PRT4, DeviceObj)
External(\_SB.PC00.SAT0.PRT5, DeviceObj)
External(\_SB.PC00.SAT0.NVM1, DeviceObj)
External(\_SB.PC00.SAT0.NVM2, DeviceObj)
External(\_SB.PC00.SAT0.NVM3, DeviceObj)

External(\_SB.PC00.RP01, DeviceObj)
External(\_SB.PC00.RP02, DeviceObj)
External(\_SB.PC00.RP03, DeviceObj)
External(\_SB.PC00.RP04, DeviceObj)
External(\_SB.PC00.RP05, DeviceObj)
External(\_SB.PC00.RP06, DeviceObj)
External(\_SB.PC00.RP07, DeviceObj)
External(\_SB.PC00.RP08, DeviceObj)
External(\_SB.PC00.RP09, DeviceObj)
External(\_SB.PC00.RP10, DeviceObj)
External(\_SB.PC00.RP11, DeviceObj)
External(\_SB.PC00.RP12, DeviceObj)
External(\_SB.PC00.RP13, DeviceObj)
External(\_SB.PC00.RP14, DeviceObj)
External(\_SB.PC00.RP15, DeviceObj)
External(\_SB.PC00.RP16, DeviceObj)
External(\_SB.PC00.RP17, DeviceObj)
External(\_SB.PC00.RP18, DeviceObj)
External(\_SB.PC00.RP19, DeviceObj)
External(\_SB.PC00.RP20, DeviceObj)
External(\_SB.PC00.RP21, DeviceObj)
External(\_SB.PC00.RP22, DeviceObj)
External(\_SB.PC00.RP23, DeviceObj)
External(\_SB.PC00.RP24, DeviceObj)
External(\_SB.PC00.PEG0, DeviceObj)
External(\_SB.PC00.PEG1, DeviceObj)
External(\_SB.PC00.PEG2, DeviceObj)
External(\_SB.PC00.PEG3, DeviceObj)

External(\_SB.PC00.RP01.VDID)
External(\_SB.PC00.RP02.VDID)
External(\_SB.PC00.RP03.VDID)
External(\_SB.PC00.RP04.VDID)
External(\_SB.PC00.RP05.VDID)
External(\_SB.PC00.RP06.VDID)
External(\_SB.PC00.RP07.VDID)
External(\_SB.PC00.RP08.VDID)
External(\_SB.PC00.RP09.VDID)
External(\_SB.PC00.RP10.VDID)
External(\_SB.PC00.RP11.VDID)
External(\_SB.PC00.RP12.VDID)
External(\_SB.PC00.RP13.VDID)
External(\_SB.PC00.RP14.VDID)
External(\_SB.PC00.RP15.VDID)
External(\_SB.PC00.RP16.VDID)
External(\_SB.PC00.RP17.VDID)
External(\_SB.PC00.RP18.VDID)
External(\_SB.PC00.RP19.VDID)
External(\_SB.PC00.RP20.VDID)
External(\_SB.PC00.RP21.VDID)
External(\_SB.PC00.RP22.VDID)
External(\_SB.PC00.RP23.VDID)
External(\_SB.PC00.RP24.VDID)
External(\_SB.PC00.PEG0.VDID)
External(\_SB.PC00.PEG1.VDID)
External(\_SB.PC00.PEG2.VDID)
External(\_SB.PC00.PEG3.VDID)

External(\_SB.PC00.RP01.SLOT)
External(\_SB.PC00.RP02.SLOT)
External(\_SB.PC00.RP03.SLOT)
External(\_SB.PC00.RP04.SLOT)
External(\_SB.PC00.RP05.SLOT)
External(\_SB.PC00.RP06.SLOT)
External(\_SB.PC00.RP07.SLOT)
External(\_SB.PC00.RP08.SLOT)
External(\_SB.PC00.RP09.SLOT)
External(\_SB.PC00.RP10.SLOT)
External(\_SB.PC00.RP11.SLOT)
External(\_SB.PC00.RP12.SLOT)
External(\_SB.PC00.RP13.SLOT)
External(\_SB.PC00.RP14.SLOT)
External(\_SB.PC00.RP15.SLOT)
External(\_SB.PC00.RP16.SLOT)
External(\_SB.PC00.RP17.SLOT)
External(\_SB.PC00.RP18.SLOT)
External(\_SB.PC00.RP19.SLOT)
External(\_SB.PC00.RP20.SLOT)
External(\_SB.PC00.RP21.SLOT)
External(\_SB.PC00.RP22.SLOT)
External(\_SB.PC00.RP23.SLOT)
External(\_SB.PC00.RP24.SLOT)
External(\_SB.PC00.PEG0.SLOT)
External(\_SB.PC00.PEG1.SLOT)
External(\_SB.PC00.PEG2.SLOT)
External(\_SB.PC00.PEG3.SLOT)

External(\_SB.PC00.RP01.L23D, MethodObj)
External(\_SB.PC00.RP02.L23D, MethodObj)
External(\_SB.PC00.RP03.L23D, MethodObj)
External(\_SB.PC00.RP04.L23D, MethodObj)
External(\_SB.PC00.RP05.L23D, MethodObj)
External(\_SB.PC00.RP06.L23D, MethodObj)
External(\_SB.PC00.RP07.L23D, MethodObj)
External(\_SB.PC00.RP08.L23D, MethodObj)
External(\_SB.PC00.RP09.L23D, MethodObj)
External(\_SB.PC00.RP10.L23D, MethodObj)
External(\_SB.PC00.RP11.L23D, MethodObj)
External(\_SB.PC00.RP12.L23D, MethodObj)
External(\_SB.PC00.RP13.L23D, MethodObj)
External(\_SB.PC00.RP14.L23D, MethodObj)
External(\_SB.PC00.RP15.L23D, MethodObj)
External(\_SB.PC00.RP16.L23D, MethodObj)
External(\_SB.PC00.RP17.L23D, MethodObj)
External(\_SB.PC00.RP18.L23D, MethodObj)
External(\_SB.PC00.RP19.L23D, MethodObj)
External(\_SB.PC00.RP20.L23D, MethodObj)
External(\_SB.PC00.RP21.L23D, MethodObj)
External(\_SB.PC00.RP22.L23D, MethodObj)
External(\_SB.PC00.RP23.L23D, MethodObj)
External(\_SB.PC00.RP24.L23D, MethodObj)
External(\_SB.PC00.PEG0.L23D, MethodObj)
External(\_SB.PC00.PEG1.L23D, MethodObj)
External(\_SB.PC00.PEG2.L23D, MethodObj)
External(\_SB.PC00.PEG3.L23D, MethodObj)

External(\_SB.PC00.RP01.DL23, MethodObj)
External(\_SB.PC00.RP02.DL23, MethodObj)
External(\_SB.PC00.RP03.DL23, MethodObj)
External(\_SB.PC00.RP04.DL23, MethodObj)
External(\_SB.PC00.RP05.DL23, MethodObj)
External(\_SB.PC00.RP06.DL23, MethodObj)
External(\_SB.PC00.RP07.DL23, MethodObj)
External(\_SB.PC00.RP08.DL23, MethodObj)
External(\_SB.PC00.RP09.DL23, MethodObj)
External(\_SB.PC00.RP10.DL23, MethodObj)
External(\_SB.PC00.RP11.DL23, MethodObj)
External(\_SB.PC00.RP12.DL23, MethodObj)
External(\_SB.PC00.RP13.DL23, MethodObj)
External(\_SB.PC00.RP14.DL23, MethodObj)
External(\_SB.PC00.RP15.DL23, MethodObj)
External(\_SB.PC00.RP16.DL23, MethodObj)
External(\_SB.PC00.RP17.DL23, MethodObj)
External(\_SB.PC00.RP18.DL23, MethodObj)
External(\_SB.PC00.RP19.DL23, MethodObj)
External(\_SB.PC00.RP20.DL23, MethodObj)
External(\_SB.PC00.RP21.DL23, MethodObj)
External(\_SB.PC00.RP22.DL23, MethodObj)
External(\_SB.PC00.RP23.DL23, MethodObj)
External(\_SB.PC00.RP24.DL23, MethodObj)
External(\_SB.PC00.PEG0.DL23, MethodObj)
External(\_SB.PC00.PEG1.DL23, MethodObj)
External(\_SB.PC00.PEG2.DL23, MethodObj)
External(\_SB.PC00.PEG3.DL23, MethodObj)

External(\_SB.PC00.XHCI, DeviceObj)
External(\_SB.PC00.XDCI, DeviceObj)
External(GBES)
If (LNotEqual(GBES,0)) {
  External(\_SB.PC00.GLAN, DeviceObj)
}
External(\_SB.PC00.XHCI.MEMB)
External(\_SB.PC00.XDCI.D0I3)
External(\_SB.PC00.XDCI.XDCB)
External(\GBEP)
External(\_SB.PC00.XHCI.RHUB, DeviceObj)
External(\_SB.PC00.XHCI.RHUB.SS01, DeviceObj)
External(\_SB.PC00.XHCI.RHUB.SS02, DeviceObj)
External(\_SB.PC00.XHCI.RHUB.HS01, DeviceObj) //xHCI HSP port 1
External(\_SB.PC00.XHCI.RHUB.HS02, DeviceObj) //xHCI HSP port 2

External(PEP0)
External(XHPR)
External(RCG0, IntObj)     // RTD3 Config Setting0(BIT0:Reserved, BIT1:Reserved, BIT6:Card Reader, BIT7:WWAN, BIT8:WSB SIP FAB1 Card reader)
External(RCG1, IntObj)     // RTD3 Config Setting1(BIT0:Sata Port0, BIT1:Sata Port1, BIT2:Sata Port2, BIT3:Sata Port3)
External(\GPRW, MethodObj)
External(P8XH, MethodObj)
External(XDST, IntObj)

//
// Externs common to ULT0RTD3.asl and FFRDRTD3.asl and exclude for BRRTD3.asl
//

// GPIO methods
External(\_SB.SPMV, MethodObj)
External(\_SB.SGRA, MethodObj)
External(\_SB.SGWP, MethodObj)
External(\_SB.GGIV, MethodObj)
External(\_SB.GGOV, MethodObj)
External(\_SB.SGOV, MethodObj)
External(\_SB.SGII, MethodObj)
External(\_SB.CAGS, MethodObj)
External(\_SB.ISME, MethodObj)


// RTD3 devices and variables
External(\_SB.PC00.I2C0, DeviceObj) //I2C0 Controller
External(\_SB.PC00.I2C0.TPD0, DeviceObj) // Touch pad
External(\_SB.PC00.I2C1, DeviceObj) //I2C1 Controller
External(\_SB.PC00.I2C1.TPL1, DeviceObj) // Touch panel
External(\_SB.PC00.LPCB.H_EC.SPT2)            // SATA_CABLE_PWR_EN bit in EC
External(\_SB.PC00.LPCB.H_EC.ECMD, MethodObj) // EC Command method
External(\_SB.PC00.LPCB.H_EC.ECAV, IntObj)    // EC Driver loaded flag
External(\_SB.PC00.LPCB.H_EC.ECRD, MethodObj) // EC Read Method
External(\_SB.PC00.LPCB.H_EC.ECWT, MethodObj) // EC Write Method

External(\UAMS)
External(SDS0,FieldUnitObj)
External(SDS1,FieldUnitObj)
External(IC1D,FieldUnitObj)
External(IC1S,FieldUnitObj)
External(IC0D,FieldUnitObj)
External(AUDD,FieldUnitObj)
External(SHSB,FieldUnitObj)
External(VRRD,FieldUnitObj)

External(SPCO,MethodObj)

External(\_SB.CSD0, MethodObj)
External(\_SB.CSD3, MethodObj)
External(DVID)

External(\TBTS, IntObj) // TBT support enable/disable
External(\TEDC, IntObj) // TBT Endpoint Device Connected
External(\TRDO, IntObj)
External(\TRD3, IntObj)
External(\TBPE, IntObj)
External(\TOFF, IntObj)
External(\RPS0, IntObj)
External(\RPT0, IntObj)
External(\DTRO, IntObj)
External(\DTRC, IntObj)
External(\DTRD, IntObj)
External(\DTWA, IntObj)

/**@file
 VER2 GPIO ASL header

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2020 Intel Corporation.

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

//
// Definition for GPIO groups and pads
//
#ifndef _GPIO_ACPI_DEFINES_VER2_
#define _GPIO_ACPI_DEFINES_VER2_

#include "Pins/GpioPinsVer2Lp.h"
#include "Pins/GpioPinsVer2H.h"

#define GPIO_VER2_LP_ACPI_HID "INT34C5"
#define GPIO_VER2_H_ACPI_HID  "INT34C6"
#define GPIO_VER2_P_ACPI_HID  "INTC1055" //ADL-P GPIO Controller
#define GPIO_VER2_M_ACPI_HID  "INTC1057" //ADL-M GPIO Controller

//
// Cnvi GPIO Pin
//
#define CNV_BT_HOST_WAKEB  GPIO_VER2_LP_VGPIO4
#define CNV_BTEN           GPIO_VER2_LP_VGPIO0

//
// TGL-PCH-LP
//
#define GPIO_VER2_LP_DRIVER_GPP_B0  0
#define GPIO_VER2_LP_DRIVER_GPP_B1  1
#define GPIO_VER2_LP_DRIVER_GPP_B2  2
#define GPIO_VER2_LP_DRIVER_GPP_B3  3
#define GPIO_VER2_LP_DRIVER_GPP_B4  4
#define GPIO_VER2_LP_DRIVER_GPP_B5  5
#define GPIO_VER2_LP_DRIVER_GPP_B6  6
#define GPIO_VER2_LP_DRIVER_GPP_B7  7
#define GPIO_VER2_LP_DRIVER_GPP_B8  8
#define GPIO_VER2_LP_DRIVER_GPP_B9  9
#define GPIO_VER2_LP_DRIVER_GPP_B10 10
#define GPIO_VER2_LP_DRIVER_GPP_B11 11
#define GPIO_VER2_LP_DRIVER_GPP_B12 12
#define GPIO_VER2_LP_DRIVER_GPP_B13 13
#define GPIO_VER2_LP_DRIVER_GPP_B14 14
#define GPIO_VER2_LP_DRIVER_GPP_B15 15
#define GPIO_VER2_LP_DRIVER_GPP_B16 16
#define GPIO_VER2_LP_DRIVER_GPP_B17 17
#define GPIO_VER2_LP_DRIVER_GPP_B18 18
#define GPIO_VER2_LP_DRIVER_GPP_B19 19
#define GPIO_VER2_LP_DRIVER_GPP_B20 20
#define GPIO_VER2_LP_DRIVER_GPP_B21 21
#define GPIO_VER2_LP_DRIVER_GPP_B22 22
#define GPIO_VER2_LP_DRIVER_GPP_B23 23

#define GPIO_VER2_LP_DRIVER_GPP_T0  32
#define GPIO_VER2_LP_DRIVER_GPP_T1  33
#define GPIO_VER2_LP_DRIVER_GPP_T2  34
#define GPIO_VER2_LP_DRIVER_GPP_T3  35
#define GPIO_VER2_LP_DRIVER_GPP_T4  36
#define GPIO_VER2_LP_DRIVER_GPP_T5  37
#define GPIO_VER2_LP_DRIVER_GPP_T6  38
#define GPIO_VER2_LP_DRIVER_GPP_T7  39
#define GPIO_VER2_LP_DRIVER_GPP_T8  40
#define GPIO_VER2_LP_DRIVER_GPP_T9  41
#define GPIO_VER2_LP_DRIVER_GPP_T10 42
#define GPIO_VER2_LP_DRIVER_GPP_T11 43
#define GPIO_VER2_LP_DRIVER_GPP_T12 44
#define GPIO_VER2_LP_DRIVER_GPP_T13 45
#define GPIO_VER2_LP_DRIVER_GPP_T14 46
#define GPIO_VER2_LP_DRIVER_GPP_T15 47

#define GPIO_VER2_LP_DRIVER_GPP_A0  64
#define GPIO_VER2_LP_DRIVER_GPP_A1  65
#define GPIO_VER2_LP_DRIVER_GPP_A2  66
#define GPIO_VER2_LP_DRIVER_GPP_A3  67
#define GPIO_VER2_LP_DRIVER_GPP_A4  68
#define GPIO_VER2_LP_DRIVER_GPP_A5  69
#define GPIO_VER2_LP_DRIVER_GPP_A6  70
#define GPIO_VER2_LP_DRIVER_GPP_A7  71
#define GPIO_VER2_LP_DRIVER_GPP_A8  72
#define GPIO_VER2_LP_DRIVER_GPP_A9  73
#define GPIO_VER2_LP_DRIVER_GPP_A10 74
#define GPIO_VER2_LP_DRIVER_GPP_A11 75
#define GPIO_VER2_LP_DRIVER_GPP_A12 76
#define GPIO_VER2_LP_DRIVER_GPP_A13 77
#define GPIO_VER2_LP_DRIVER_GPP_A14 78
#define GPIO_VER2_LP_DRIVER_GPP_A15 79
#define GPIO_VER2_LP_DRIVER_GPP_A16 80
#define GPIO_VER2_LP_DRIVER_GPP_A17 81
#define GPIO_VER2_LP_DRIVER_GPP_A18 82
#define GPIO_VER2_LP_DRIVER_GPP_A19 83
#define GPIO_VER2_LP_DRIVER_GPP_A20 84
#define GPIO_VER2_LP_DRIVER_GPP_A21 85
#define GPIO_VER2_LP_DRIVER_GPP_A22 86
#define GPIO_VER2_LP_DRIVER_GPP_A23 87

#define GPIO_VER2_LP_DRIVER_GPP_R0  352
#define GPIO_VER2_LP_DRIVER_GPP_R1  353
#define GPIO_VER2_LP_DRIVER_GPP_R2  354
#define GPIO_VER2_LP_DRIVER_GPP_R3  355
#define GPIO_VER2_LP_DRIVER_GPP_R4  356
#define GPIO_VER2_LP_DRIVER_GPP_R5  357
#define GPIO_VER2_LP_DRIVER_GPP_R6  358
#define GPIO_VER2_LP_DRIVER_GPP_R7  359

#define GPIO_VER2_LP_DRIVER_GPP_S0  96
#define GPIO_VER2_LP_DRIVER_GPP_S1  97
#define GPIO_VER2_LP_DRIVER_GPP_S2  98
#define GPIO_VER2_LP_DRIVER_GPP_S3  99
#define GPIO_VER2_LP_DRIVER_GPP_S4  100
#define GPIO_VER2_LP_DRIVER_GPP_S5  101
#define GPIO_VER2_LP_DRIVER_GPP_S6  102
#define GPIO_VER2_LP_DRIVER_GPP_S7  103

#define GPIO_VER2_LP_DRIVER_GPP_H0  128
#define GPIO_VER2_LP_DRIVER_GPP_H1  129
#define GPIO_VER2_LP_DRIVER_GPP_H2  130
#define GPIO_VER2_LP_DRIVER_GPP_H3  131
#define GPIO_VER2_LP_DRIVER_GPP_H4  132
#define GPIO_VER2_LP_DRIVER_GPP_H5  133
#define GPIO_VER2_LP_DRIVER_GPP_H6  134
#define GPIO_VER2_LP_DRIVER_GPP_H7  135
#define GPIO_VER2_LP_DRIVER_GPP_H8  136
#define GPIO_VER2_LP_DRIVER_GPP_H9  137
#define GPIO_VER2_LP_DRIVER_GPP_H10 138
#define GPIO_VER2_LP_DRIVER_GPP_H11 139
#define GPIO_VER2_LP_DRIVER_GPP_H12 140
#define GPIO_VER2_LP_DRIVER_GPP_H13 141
#define GPIO_VER2_LP_DRIVER_GPP_H14 142
#define GPIO_VER2_LP_DRIVER_GPP_H15 143
#define GPIO_VER2_LP_DRIVER_GPP_H16 144
#define GPIO_VER2_LP_DRIVER_GPP_H17 145
#define GPIO_VER2_LP_DRIVER_GPP_H18 146
#define GPIO_VER2_LP_DRIVER_GPP_H19 147
#define GPIO_VER2_LP_DRIVER_GPP_H20 148
#define GPIO_VER2_LP_DRIVER_GPP_H21 149
#define GPIO_VER2_LP_DRIVER_GPP_H22 150
#define GPIO_VER2_LP_DRIVER_GPP_H23 151

#define GPIO_VER2_LP_DRIVER_GPP_D0  160
#define GPIO_VER2_LP_DRIVER_GPP_D1  161
#define GPIO_VER2_LP_DRIVER_GPP_D2  162
#define GPIO_VER2_LP_DRIVER_GPP_D3  163
#define GPIO_VER2_LP_DRIVER_GPP_D4  164
#define GPIO_VER2_LP_DRIVER_GPP_D5  165
#define GPIO_VER2_LP_DRIVER_GPP_D6  166
#define GPIO_VER2_LP_DRIVER_GPP_D7  167
#define GPIO_VER2_LP_DRIVER_GPP_D8  168
#define GPIO_VER2_LP_DRIVER_GPP_D9  169
#define GPIO_VER2_LP_DRIVER_GPP_D10 170
#define GPIO_VER2_LP_DRIVER_GPP_D11 171
#define GPIO_VER2_LP_DRIVER_GPP_D12 172
#define GPIO_VER2_LP_DRIVER_GPP_D13 173
#define GPIO_VER2_LP_DRIVER_GPP_D14 174
#define GPIO_VER2_LP_DRIVER_GPP_D15 175
#define GPIO_VER2_LP_DRIVER_GPP_D16 176
#define GPIO_VER2_LP_DRIVER_GPP_D17 177
#define GPIO_VER2_LP_DRIVER_GPP_D18 178
#define GPIO_VER2_LP_DRIVER_GPP_D19 179

#define GPIO_VER2_LP_DRIVER_GPP_U0  192
#define GPIO_VER2_LP_DRIVER_GPP_U1  193
#define GPIO_VER2_LP_DRIVER_GPP_U2  194
#define GPIO_VER2_LP_DRIVER_GPP_U3  195
#define GPIO_VER2_LP_DRIVER_GPP_U4  196
#define GPIO_VER2_LP_DRIVER_GPP_U5  197
#define GPIO_VER2_LP_DRIVER_GPP_U6  198
#define GPIO_VER2_LP_DRIVER_GPP_U7  199
#define GPIO_VER2_LP_DRIVER_GPP_U8  200
#define GPIO_VER2_LP_DRIVER_GPP_U9  201
#define GPIO_VER2_LP_DRIVER_GPP_U10 202
#define GPIO_VER2_LP_DRIVER_GPP_U11 203
#define GPIO_VER2_LP_DRIVER_GPP_U12 204
#define GPIO_VER2_LP_DRIVER_GPP_U13 205
#define GPIO_VER2_LP_DRIVER_GPP_U14 206
#define GPIO_VER2_LP_DRIVER_GPP_U15 207
#define GPIO_VER2_LP_DRIVER_GPP_U16 208
#define GPIO_VER2_LP_DRIVER_GPP_U17 209
#define GPIO_VER2_LP_DRIVER_GPP_U18 210
#define GPIO_VER2_LP_DRIVER_GPP_U19 211

#define GPIO_VER2_LP_DRIVER_VGPIO0  224
#define GPIO_VER2_LP_DRIVER_VGPIO4  225
#define GPIO_VER2_LP_DRIVER_VGPIO5  226
#define GPIO_VER2_LP_DRIVER_VGPIO6  227
#define GPIO_VER2_LP_DRIVER_VGPIO7  228
#define GPIO_VER2_LP_DRIVER_VGPIO8  229
#define GPIO_VER2_LP_DRIVER_VGPIO9  230
#define GPIO_VER2_LP_DRIVER_VGPIO10 231
#define GPIO_VER2_LP_DRIVER_VGPIO11 232
#define GPIO_VER2_LP_DRIVER_VGPIO12 233
#define GPIO_VER2_LP_DRIVER_VGPIO13 234
#define GPIO_VER2_LP_DRIVER_VGPIO18 235
#define GPIO_VER2_LP_DRIVER_VGPIO19 236
#define GPIO_VER2_LP_DRIVER_VGPIO20 237
#define GPIO_VER2_LP_DRIVER_VGPIO21 238
#define GPIO_VER2_LP_DRIVER_VGPIO22 239
#define GPIO_VER2_LP_DRIVER_VGPIO23 240
#define GPIO_VER2_LP_DRIVER_VGPIO24 241
#define GPIO_VER2_LP_DRIVER_VGPIO25 242
#define GPIO_VER2_LP_DRIVER_VGPIO30 243
#define GPIO_VER2_LP_DRIVER_VGPIO31 244
#define GPIO_VER2_LP_DRIVER_VGPIO32 245
#define GPIO_VER2_LP_DRIVER_VGPIO33 246
#define GPIO_VER2_LP_DRIVER_VGPIO34 247
#define GPIO_VER2_LP_DRIVER_VGPIO35 248
#define GPIO_VER2_LP_DRIVER_VGPIO36 249
#define GPIO_VER2_LP_DRIVER_VGPIO37 250

#define GPIO_VER2_LP_DRIVER_GPP_C0  256
#define GPIO_VER2_LP_DRIVER_GPP_C1  257
#define GPIO_VER2_LP_DRIVER_GPP_C2  258
#define GPIO_VER2_LP_DRIVER_GPP_C3  259
#define GPIO_VER2_LP_DRIVER_GPP_C4  260
#define GPIO_VER2_LP_DRIVER_GPP_C5  261
#define GPIO_VER2_LP_DRIVER_GPP_C6  262
#define GPIO_VER2_LP_DRIVER_GPP_C7  263
#define GPIO_VER2_LP_DRIVER_GPP_C8  264
#define GPIO_VER2_LP_DRIVER_GPP_C9  265
#define GPIO_VER2_LP_DRIVER_GPP_C10 266
#define GPIO_VER2_LP_DRIVER_GPP_C11 267
#define GPIO_VER2_LP_DRIVER_GPP_C12 268
#define GPIO_VER2_LP_DRIVER_GPP_C13 269
#define GPIO_VER2_LP_DRIVER_GPP_C14 270
#define GPIO_VER2_LP_DRIVER_GPP_C15 271
#define GPIO_VER2_LP_DRIVER_GPP_C16 272
#define GPIO_VER2_LP_DRIVER_GPP_C17 273
#define GPIO_VER2_LP_DRIVER_GPP_C18 274
#define GPIO_VER2_LP_DRIVER_GPP_C19 275
#define GPIO_VER2_LP_DRIVER_GPP_C20 276
#define GPIO_VER2_LP_DRIVER_GPP_C21 277
#define GPIO_VER2_LP_DRIVER_GPP_C22 278
#define GPIO_VER2_LP_DRIVER_GPP_C23 279

#define GPIO_VER2_LP_DRIVER_GPP_F0  288
#define GPIO_VER2_LP_DRIVER_GPP_F1  289
#define GPIO_VER2_LP_DRIVER_GPP_F2  290
#define GPIO_VER2_LP_DRIVER_GPP_F3  291
#define GPIO_VER2_LP_DRIVER_GPP_F4  292
#define GPIO_VER2_LP_DRIVER_GPP_F5  293
#define GPIO_VER2_LP_DRIVER_GPP_F6  294
#define GPIO_VER2_LP_DRIVER_GPP_F7  295
#define GPIO_VER2_LP_DRIVER_GPP_F8  296
#define GPIO_VER2_LP_DRIVER_GPP_F9  297
#define GPIO_VER2_LP_DRIVER_GPP_F10 298
#define GPIO_VER2_LP_DRIVER_GPP_F11 299
#define GPIO_VER2_LP_DRIVER_GPP_F12 300
#define GPIO_VER2_LP_DRIVER_GPP_F13 301
#define GPIO_VER2_LP_DRIVER_GPP_F14 302
#define GPIO_VER2_LP_DRIVER_GPP_F15 303
#define GPIO_VER2_LP_DRIVER_GPP_F16 304
#define GPIO_VER2_LP_DRIVER_GPP_F17 305
#define GPIO_VER2_LP_DRIVER_GPP_F18 306
#define GPIO_VER2_LP_DRIVER_GPP_F19 307
#define GPIO_VER2_LP_DRIVER_GPP_F20 308
#define GPIO_VER2_LP_DRIVER_GPP_F21 309
#define GPIO_VER2_LP_DRIVER_GPP_F22 310
#define GPIO_VER2_LP_DRIVER_GPP_F23 311

#define GPIO_VER2_LP_DRIVER_GPP_E0  320
#define GPIO_VER2_LP_DRIVER_GPP_E1  321
#define GPIO_VER2_LP_DRIVER_GPP_E2  322
#define GPIO_VER2_LP_DRIVER_GPP_E3  323
#define GPIO_VER2_LP_DRIVER_GPP_E4  324
#define GPIO_VER2_LP_DRIVER_GPP_E5  325
#define GPIO_VER2_LP_DRIVER_GPP_E6  326
#define GPIO_VER2_LP_DRIVER_GPP_E7  327
#define GPIO_VER2_LP_DRIVER_GPP_E8  328
#define GPIO_VER2_LP_DRIVER_GPP_E9  329
#define GPIO_VER2_LP_DRIVER_GPP_E10 330
#define GPIO_VER2_LP_DRIVER_GPP_E11 331
#define GPIO_VER2_LP_DRIVER_GPP_E12 332
#define GPIO_VER2_LP_DRIVER_GPP_E13 333
#define GPIO_VER2_LP_DRIVER_GPP_E14 334
#define GPIO_VER2_LP_DRIVER_GPP_E15 335
#define GPIO_VER2_LP_DRIVER_GPP_E16 336
#define GPIO_VER2_LP_DRIVER_GPP_E17 337
#define GPIO_VER2_LP_DRIVER_GPP_E18 338
#define GPIO_VER2_LP_DRIVER_GPP_E19 339
#define GPIO_VER2_LP_DRIVER_GPP_E20 340
#define GPIO_VER2_LP_DRIVER_GPP_E21 341
#define GPIO_VER2_LP_DRIVER_GPP_E22 342
#define GPIO_VER2_LP_DRIVER_GPP_E23 343

#define GPIO_VER2_LP_IOAPIC_GPP_B0  0x18
#define GPIO_VER2_LP_IOAPIC_GPP_B1  0x19
#define GPIO_VER2_LP_IOAPIC_GPP_B2  0x1A
#define GPIO_VER2_LP_IOAPIC_GPP_B3  0x1B
#define GPIO_VER2_LP_IOAPIC_GPP_B4  0x1C
#define GPIO_VER2_LP_IOAPIC_GPP_B5  0x1D
#define GPIO_VER2_LP_IOAPIC_GPP_B6  0x1E
#define GPIO_VER2_LP_IOAPIC_GPP_B7  0x1F
#define GPIO_VER2_LP_IOAPIC_GPP_B8  0x20
#define GPIO_VER2_LP_IOAPIC_GPP_B9  0x21
#define GPIO_VER2_LP_IOAPIC_GPP_B10 0x22
#define GPIO_VER2_LP_IOAPIC_GPP_B11 0x23
#define GPIO_VER2_LP_IOAPIC_GPP_B12 0x24
#define GPIO_VER2_LP_IOAPIC_GPP_B13 0x25
#define GPIO_VER2_LP_IOAPIC_GPP_B14 0x26
#define GPIO_VER2_LP_IOAPIC_GPP_B15 0x27
#define GPIO_VER2_LP_IOAPIC_GPP_B16 0x28
#define GPIO_VER2_LP_IOAPIC_GPP_B17 0x29
#define GPIO_VER2_LP_IOAPIC_GPP_B18 0x2A
#define GPIO_VER2_LP_IOAPIC_GPP_B19 0x2B
#define GPIO_VER2_LP_IOAPIC_GPP_B20 0x2C
#define GPIO_VER2_LP_IOAPIC_GPP_B21 0x2D
#define GPIO_VER2_LP_IOAPIC_GPP_B22 0x2E
#define GPIO_VER2_LP_IOAPIC_GPP_B23 0x2F

#define GPIO_VER2_LP_IOAPIC_GPP_T0  0x30
#define GPIO_VER2_LP_IOAPIC_GPP_T1  0x31
#define GPIO_VER2_LP_IOAPIC_GPP_T2  0x32
#define GPIO_VER2_LP_IOAPIC_GPP_T3  0x33
#define GPIO_VER2_LP_IOAPIC_GPP_T4  0x34
#define GPIO_VER2_LP_IOAPIC_GPP_T5  0x35
#define GPIO_VER2_LP_IOAPIC_GPP_T6  0x36
#define GPIO_VER2_LP_IOAPIC_GPP_T7  0x37
#define GPIO_VER2_LP_IOAPIC_GPP_T8  0x38
#define GPIO_VER2_LP_IOAPIC_GPP_T9  0x39
#define GPIO_VER2_LP_IOAPIC_GPP_T10 0x3A
#define GPIO_VER2_LP_IOAPIC_GPP_T11 0x3B
#define GPIO_VER2_LP_IOAPIC_GPP_T12 0x3C
#define GPIO_VER2_LP_IOAPIC_GPP_T13 0x3D
#define GPIO_VER2_LP_IOAPIC_GPP_T14 0x3E
#define GPIO_VER2_LP_IOAPIC_GPP_T15 0x3F

#define GPIO_VER2_LP_IOAPIC_GPP_A0  0x40
#define GPIO_VER2_LP_IOAPIC_GPP_A1  0x41
#define GPIO_VER2_LP_IOAPIC_GPP_A2  0x42
#define GPIO_VER2_LP_IOAPIC_GPP_A3  0x43
#define GPIO_VER2_LP_IOAPIC_GPP_A4  0x44
#define GPIO_VER2_LP_IOAPIC_GPP_A5  0x45
#define GPIO_VER2_LP_IOAPIC_GPP_A6  0x46
#define GPIO_VER2_LP_IOAPIC_GPP_A7  0x47
#define GPIO_VER2_LP_IOAPIC_GPP_A8  0x48
#define GPIO_VER2_LP_IOAPIC_GPP_A9  0x49
#define GPIO_VER2_LP_IOAPIC_GPP_A10 0x4A
#define GPIO_VER2_LP_IOAPIC_GPP_A11 0x4B
#define GPIO_VER2_LP_IOAPIC_GPP_A12 0x4C
#define GPIO_VER2_LP_IOAPIC_GPP_A13 0x4D
#define GPIO_VER2_LP_IOAPIC_GPP_A14 0x4E
#define GPIO_VER2_LP_IOAPIC_GPP_A15 0x4F
#define GPIO_VER2_LP_IOAPIC_GPP_A16 0x50
#define GPIO_VER2_LP_IOAPIC_GPP_A17 0x51
#define GPIO_VER2_LP_IOAPIC_GPP_A18 0x52
#define GPIO_VER2_LP_IOAPIC_GPP_A19 0x53
#define GPIO_VER2_LP_IOAPIC_GPP_A20 0x54
#define GPIO_VER2_LP_IOAPIC_GPP_A21 0x55
#define GPIO_VER2_LP_IOAPIC_GPP_A22 0x56
#define GPIO_VER2_LP_IOAPIC_GPP_A23 0x57

#define GPIO_VER2_LP_IOAPIC_GPP_R0  0x58
#define GPIO_VER2_LP_IOAPIC_GPP_R1  0x59
#define GPIO_VER2_LP_IOAPIC_GPP_R2  0x5A
#define GPIO_VER2_LP_IOAPIC_GPP_R3  0x5B
#define GPIO_VER2_LP_IOAPIC_GPP_R4  0x5C
#define GPIO_VER2_LP_IOAPIC_GPP_R5  0x5D
#define GPIO_VER2_LP_IOAPIC_GPP_R6  0x5E
#define GPIO_VER2_LP_IOAPIC_GPP_R7  0x5F

#define GPIO_VER2_LP_IOAPIC_GPD0    0x60
#define GPIO_VER2_LP_IOAPIC_GPD1    0x61
#define GPIO_VER2_LP_IOAPIC_GPD2    0x62
#define GPIO_VER2_LP_IOAPIC_GPD3    0x63
#define GPIO_VER2_LP_IOAPIC_GPD4    0x64
#define GPIO_VER2_LP_IOAPIC_GPD5    0x65
#define GPIO_VER2_LP_IOAPIC_GPD6    0x66
#define GPIO_VER2_LP_IOAPIC_GPD7    0x67
#define GPIO_VER2_LP_IOAPIC_GPD8    0x68
#define GPIO_VER2_LP_IOAPIC_GPD9    0x69
#define GPIO_VER2_LP_IOAPIC_GPD10   0x6A
#define GPIO_VER2_LP_IOAPIC_GPD11   0x6B

#define GPIO_VER2_LP_IOAPIC_GPP_S0  0x6C
#define GPIO_VER2_LP_IOAPIC_GPP_S1  0x6D
#define GPIO_VER2_LP_IOAPIC_GPP_S2  0x6E
#define GPIO_VER2_LP_IOAPIC_GPP_S3  0x6F
#define GPIO_VER2_LP_IOAPIC_GPP_S4  0x70
#define GPIO_VER2_LP_IOAPIC_GPP_S5  0x71
#define GPIO_VER2_LP_IOAPIC_GPP_S6  0x72
#define GPIO_VER2_LP_IOAPIC_GPP_S7  0x73

#define GPIO_VER2_LP_IOAPIC_GPP_H0  0x74
#define GPIO_VER2_LP_IOAPIC_GPP_H1  0x75
#define GPIO_VER2_LP_IOAPIC_GPP_H2  0x76
#define GPIO_VER2_LP_IOAPIC_GPP_H3  0x77
#define GPIO_VER2_LP_IOAPIC_GPP_H4  0x18
#define GPIO_VER2_LP_IOAPIC_GPP_H5  0x19
#define GPIO_VER2_LP_IOAPIC_GPP_H6  0x1A
#define GPIO_VER2_LP_IOAPIC_GPP_H7  0x1B
#define GPIO_VER2_LP_IOAPIC_GPP_H8  0x1C
#define GPIO_VER2_LP_IOAPIC_GPP_H9  0x1D
#define GPIO_VER2_LP_IOAPIC_GPP_H10 0x1E
#define GPIO_VER2_LP_IOAPIC_GPP_H11 0x1F
#define GPIO_VER2_LP_IOAPIC_GPP_H12 0x20
#define GPIO_VER2_LP_IOAPIC_GPP_H13 0x21
#define GPIO_VER2_LP_IOAPIC_GPP_H14 0x22
#define GPIO_VER2_LP_IOAPIC_GPP_H15 0x23
#define GPIO_VER2_LP_IOAPIC_GPP_H16 0x24
#define GPIO_VER2_LP_IOAPIC_GPP_H17 0x25
#define GPIO_VER2_LP_IOAPIC_GPP_H18 0x26
#define GPIO_VER2_LP_IOAPIC_GPP_H19 0x27
#define GPIO_VER2_LP_IOAPIC_GPP_H20 0x28
#define GPIO_VER2_LP_IOAPIC_GPP_H21 0x29
#define GPIO_VER2_LP_IOAPIC_GPP_H22 0x2A
#define GPIO_VER2_LP_IOAPIC_GPP_H23 0x2B

#define GPIO_VER2_LP_IOAPIC_GPP_D0  0x2C
#define GPIO_VER2_LP_IOAPIC_GPP_D1  0x2D
#define GPIO_VER2_LP_IOAPIC_GPP_D2  0x2E
#define GPIO_VER2_LP_IOAPIC_GPP_D3  0x2F
#define GPIO_VER2_LP_IOAPIC_GPP_D4  0x30
#define GPIO_VER2_LP_IOAPIC_GPP_D5  0x31
#define GPIO_VER2_LP_IOAPIC_GPP_D6  0x32
#define GPIO_VER2_LP_IOAPIC_GPP_D7  0x33
#define GPIO_VER2_LP_IOAPIC_GPP_D8  0x34
#define GPIO_VER2_LP_IOAPIC_GPP_D9  0x35
#define GPIO_VER2_LP_IOAPIC_GPP_D10 0x36
#define GPIO_VER2_LP_IOAPIC_GPP_D11 0x37
#define GPIO_VER2_LP_IOAPIC_GPP_D12 0x38
#define GPIO_VER2_LP_IOAPIC_GPP_D13 0x39
#define GPIO_VER2_LP_IOAPIC_GPP_D14 0x3A
#define GPIO_VER2_LP_IOAPIC_GPP_D15 0x3B
#define GPIO_VER2_LP_IOAPIC_GPP_D16 0x3C
#define GPIO_VER2_LP_IOAPIC_GPP_D17 0x3D
#define GPIO_VER2_LP_IOAPIC_GPP_D18 0x3E
#define GPIO_VER2_LP_IOAPIC_GPP_D19 0x3F

#define GPIO_VER2_LP_IOAPIC_GPP_U0  0x40
#define GPIO_VER2_LP_IOAPIC_GPP_U1  0x41
#define GPIO_VER2_LP_IOAPIC_GPP_U2  0x42
#define GPIO_VER2_LP_IOAPIC_GPP_U3  0x43
#define GPIO_VER2_LP_IOAPIC_GPP_U4  0x44
#define GPIO_VER2_LP_IOAPIC_GPP_U5  0x45
#define GPIO_VER2_LP_IOAPIC_GPP_U6  0x46
#define GPIO_VER2_LP_IOAPIC_GPP_U7  0x47
#define GPIO_VER2_LP_IOAPIC_GPP_U8  0x48
#define GPIO_VER2_LP_IOAPIC_GPP_U9  0x49
#define GPIO_VER2_LP_IOAPIC_GPP_U10 0x4A
#define GPIO_VER2_LP_IOAPIC_GPP_U11 0x4B
#define GPIO_VER2_LP_IOAPIC_GPP_U12 0x4C
#define GPIO_VER2_LP_IOAPIC_GPP_U13 0x4D
#define GPIO_VER2_LP_IOAPIC_GPP_U14 0x4E
#define GPIO_VER2_LP_IOAPIC_GPP_U15 0x4F
#define GPIO_VER2_LP_IOAPIC_GPP_U16 0x50
#define GPIO_VER2_LP_IOAPIC_GPP_U17 0x51
#define GPIO_VER2_LP_IOAPIC_GPP_U18 0x52
#define GPIO_VER2_LP_IOAPIC_GPP_U19 0x53

#define GPIO_VER2_LP_IOAPIC_VGPIO4  0x54

#define GPIO_VER2_LP_IOAPIC_GPP_F0  0x56
#define GPIO_VER2_LP_IOAPIC_GPP_F1  0x57
#define GPIO_VER2_LP_IOAPIC_GPP_F2  0x58
#define GPIO_VER2_LP_IOAPIC_GPP_F3  0x59
#define GPIO_VER2_LP_IOAPIC_GPP_F4  0x5A
#define GPIO_VER2_LP_IOAPIC_GPP_F5  0x5B
#define GPIO_VER2_LP_IOAPIC_GPP_F6  0x5C
#define GPIO_VER2_LP_IOAPIC_GPP_F7  0x5D
#define GPIO_VER2_LP_IOAPIC_GPP_F8  0x5E
#define GPIO_VER2_LP_IOAPIC_GPP_F9  0x5F
#define GPIO_VER2_LP_IOAPIC_GPP_F10 0x60
#define GPIO_VER2_LP_IOAPIC_GPP_F11 0x61
#define GPIO_VER2_LP_IOAPIC_GPP_F12 0x62
#define GPIO_VER2_LP_IOAPIC_GPP_F13 0x63
#define GPIO_VER2_LP_IOAPIC_GPP_F14 0x64
#define GPIO_VER2_LP_IOAPIC_GPP_F15 0x65
#define GPIO_VER2_LP_IOAPIC_GPP_F16 0x66
#define GPIO_VER2_LP_IOAPIC_GPP_F17 0x67
#define GPIO_VER2_LP_IOAPIC_GPP_F18 0x68
#define GPIO_VER2_LP_IOAPIC_GPP_F19 0x69
#define GPIO_VER2_LP_IOAPIC_GPP_F20 0x6A
#define GPIO_VER2_LP_IOAPIC_GPP_F21 0x6B
#define GPIO_VER2_LP_IOAPIC_GPP_F22 0x6C
#define GPIO_VER2_LP_IOAPIC_GPP_F23 0x6D

#define GPIO_VER2_LP_IOAPIC_GPP_C0  0x6E
#define GPIO_VER2_LP_IOAPIC_GPP_C1  0x6F
#define GPIO_VER2_LP_IOAPIC_GPP_C2  0x70
#define GPIO_VER2_LP_IOAPIC_GPP_C3  0x71
#define GPIO_VER2_LP_IOAPIC_GPP_C4  0x72
#define GPIO_VER2_LP_IOAPIC_GPP_C5  0x73
#define GPIO_VER2_LP_IOAPIC_GPP_C6  0x74
#define GPIO_VER2_LP_IOAPIC_GPP_C7  0x75
#define GPIO_VER2_LP_IOAPIC_GPP_C8  0x76
#define GPIO_VER2_LP_IOAPIC_GPP_C9  0x77
#define GPIO_VER2_LP_IOAPIC_GPP_C10 0x18
#define GPIO_VER2_LP_IOAPIC_GPP_C11 0x19
#define GPIO_VER2_LP_IOAPIC_GPP_C12 0x1A
#define GPIO_VER2_LP_IOAPIC_GPP_C13 0x1B
#define GPIO_VER2_LP_IOAPIC_GPP_C14 0x1C
#define GPIO_VER2_LP_IOAPIC_GPP_C15 0x1D
#define GPIO_VER2_LP_IOAPIC_GPP_C16 0x1E
#define GPIO_VER2_LP_IOAPIC_GPP_C17 0x1F
#define GPIO_VER2_LP_IOAPIC_GPP_C18 0x20
#define GPIO_VER2_LP_IOAPIC_GPP_C19 0x21
#define GPIO_VER2_LP_IOAPIC_GPP_C20 0x22
#define GPIO_VER2_LP_IOAPIC_GPP_C21 0x23
#define GPIO_VER2_LP_IOAPIC_GPP_C22 0x24
#define GPIO_VER2_LP_IOAPIC_GPP_C23 0x25

#define GPIO_VER2_LP_IOAPIC_GPP_E0  0x26
#define GPIO_VER2_LP_IOAPIC_GPP_E1  0x27
#define GPIO_VER2_LP_IOAPIC_GPP_E2  0x28
#define GPIO_VER2_LP_IOAPIC_GPP_E3  0x29
#define GPIO_VER2_LP_IOAPIC_GPP_E4  0x2A
#define GPIO_VER2_LP_IOAPIC_GPP_E5  0x2B
#define GPIO_VER2_LP_IOAPIC_GPP_E6  0x2C
#define GPIO_VER2_LP_IOAPIC_GPP_E7  0x2D
#define GPIO_VER2_LP_IOAPIC_GPP_E8  0x2E
#define GPIO_VER2_LP_IOAPIC_GPP_E9  0x2F
#define GPIO_VER2_LP_IOAPIC_GPP_E10 0x30
#define GPIO_VER2_LP_IOAPIC_GPP_E11 0x31
#define GPIO_VER2_LP_IOAPIC_GPP_E12 0x32
#define GPIO_VER2_LP_IOAPIC_GPP_E13 0x33
#define GPIO_VER2_LP_IOAPIC_GPP_E14 0x34
#define GPIO_VER2_LP_IOAPIC_GPP_E15 0x35
#define GPIO_VER2_LP_IOAPIC_GPP_E16 0x36
#define GPIO_VER2_LP_IOAPIC_GPP_E17 0x37
#define GPIO_VER2_LP_IOAPIC_GPP_E18 0x38
#define GPIO_VER2_LP_IOAPIC_GPP_E19 0x39
#define GPIO_VER2_LP_IOAPIC_GPP_E20 0x3A
#define GPIO_VER2_LP_IOAPIC_GPP_E21 0x3B
#define GPIO_VER2_LP_IOAPIC_GPP_E22 0x3C
#define GPIO_VER2_LP_IOAPIC_GPP_E23 0x3D

//
// TGL-PCH-H
//
#define GPIO_VER2_H_DRIVER_GPP_A0             0
#define GPIO_VER2_H_DRIVER_GPP_A1             1
#define GPIO_VER2_H_DRIVER_GPP_A2             2
#define GPIO_VER2_H_DRIVER_GPP_A3             3
#define GPIO_VER2_H_DRIVER_GPP_A4             4
#define GPIO_VER2_H_DRIVER_GPP_A5             5
#define GPIO_VER2_H_DRIVER_GPP_A6             6
#define GPIO_VER2_H_DRIVER_GPP_A7             7
#define GPIO_VER2_H_DRIVER_GPP_A8             8
#define GPIO_VER2_H_DRIVER_GPP_A9             9
#define GPIO_VER2_H_DRIVER_GPP_A10            10
#define GPIO_VER2_H_DRIVER_GPP_A11            11
#define GPIO_VER2_H_DRIVER_GPP_A12            12
#define GPIO_VER2_H_DRIVER_GPP_A13            13
#define GPIO_VER2_H_DRIVER_GPP_A14            14

#define GPIO_VER2_H_DRIVER_GPP_R0             32
#define GPIO_VER2_H_DRIVER_GPP_R1             33
#define GPIO_VER2_H_DRIVER_GPP_R2             34
#define GPIO_VER2_H_DRIVER_GPP_R3             35
#define GPIO_VER2_H_DRIVER_GPP_R4             36
#define GPIO_VER2_H_DRIVER_GPP_R5             37
#define GPIO_VER2_H_DRIVER_GPP_R6             38
#define GPIO_VER2_H_DRIVER_GPP_R7             39
#define GPIO_VER2_H_DRIVER_GPP_R8             40
#define GPIO_VER2_H_DRIVER_GPP_R9             41
#define GPIO_VER2_H_DRIVER_GPP_R10            42
#define GPIO_VER2_H_DRIVER_GPP_R11            43
#define GPIO_VER2_H_DRIVER_GPP_R12            44
#define GPIO_VER2_H_DRIVER_GPP_R13            45
#define GPIO_VER2_H_DRIVER_GPP_R14            46
#define GPIO_VER2_H_DRIVER_GPP_R15            47
#define GPIO_VER2_H_DRIVER_GPP_R16            48
#define GPIO_VER2_H_DRIVER_GPP_R17            49
#define GPIO_VER2_H_DRIVER_GPP_R18            50
#define GPIO_VER2_H_DRIVER_GPP_R19            51

#define GPIO_VER2_H_DRIVER_GPP_B0             64
#define GPIO_VER2_H_DRIVER_GPP_B1             65
#define GPIO_VER2_H_DRIVER_GPP_B2             66
#define GPIO_VER2_H_DRIVER_GPP_B3             67
#define GPIO_VER2_H_DRIVER_GPP_B4             68
#define GPIO_VER2_H_DRIVER_GPP_B5             69
#define GPIO_VER2_H_DRIVER_GPP_B6             70
#define GPIO_VER2_H_DRIVER_GPP_B7             71
#define GPIO_VER2_H_DRIVER_GPP_B8             72
#define GPIO_VER2_H_DRIVER_GPP_B9             73
#define GPIO_VER2_H_DRIVER_GPP_B10            74
#define GPIO_VER2_H_DRIVER_GPP_B11            75
#define GPIO_VER2_H_DRIVER_GPP_B12            76
#define GPIO_VER2_H_DRIVER_GPP_B13            77
#define GPIO_VER2_H_DRIVER_GPP_B14            78
#define GPIO_VER2_H_DRIVER_GPP_B15            79
#define GPIO_VER2_H_DRIVER_GPP_B16            80
#define GPIO_VER2_H_DRIVER_GPP_B17            81
#define GPIO_VER2_H_DRIVER_GPP_B18            82
#define GPIO_VER2_H_DRIVER_GPP_B19            83
#define GPIO_VER2_H_DRIVER_GPP_B20            84
#define GPIO_VER2_H_DRIVER_GPP_B21            85
#define GPIO_VER2_H_DRIVER_GPP_B22            86
#define GPIO_VER2_H_DRIVER_GPP_B23            87

#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_0      96
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_1      97
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_2      98
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_3      99
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_4      100
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_5      101
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_6      102
#define GPIO_VER2_H_DRIVER_GPP_VGPIO_0_7      103

#define GPIO_VER2_H_DRIVER_GPP_D0             128
#define GPIO_VER2_H_DRIVER_GPP_D1             129
#define GPIO_VER2_H_DRIVER_GPP_D2             130
#define GPIO_VER2_H_DRIVER_GPP_D3             131
#define GPIO_VER2_H_DRIVER_GPP_D4             132
#define GPIO_VER2_H_DRIVER_GPP_D5             133
#define GPIO_VER2_H_DRIVER_GPP_D6             134
#define GPIO_VER2_H_DRIVER_GPP_D7             135
#define GPIO_VER2_H_DRIVER_GPP_D8             136
#define GPIO_VER2_H_DRIVER_GPP_D9             137
#define GPIO_VER2_H_DRIVER_GPP_D10            138
#define GPIO_VER2_H_DRIVER_GPP_D11            139
#define GPIO_VER2_H_DRIVER_GPP_D12            140
#define GPIO_VER2_H_DRIVER_GPP_D13            141
#define GPIO_VER2_H_DRIVER_GPP_D14            142
#define GPIO_VER2_H_DRIVER_GPP_D15            143
#define GPIO_VER2_H_DRIVER_GPP_D16            144
#define GPIO_VER2_H_DRIVER_GPP_D17            145
#define GPIO_VER2_H_DRIVER_GPP_D18            146
#define GPIO_VER2_H_DRIVER_GPP_D19            147
#define GPIO_VER2_H_DRIVER_GPP_D20            148
#define GPIO_VER2_H_DRIVER_GPP_D21            149
#define GPIO_VER2_H_DRIVER_GPP_D22            150
#define GPIO_VER2_H_DRIVER_GPP_D23            151

#define GPIO_VER2_H_DRIVER_GPP_C0             160
#define GPIO_VER2_H_DRIVER_GPP_C1             161
#define GPIO_VER2_H_DRIVER_GPP_C2             162
#define GPIO_VER2_H_DRIVER_GPP_C3             163
#define GPIO_VER2_H_DRIVER_GPP_C4             164
#define GPIO_VER2_H_DRIVER_GPP_C5             165
#define GPIO_VER2_H_DRIVER_GPP_C6             166
#define GPIO_VER2_H_DRIVER_GPP_C7             167
#define GPIO_VER2_H_DRIVER_GPP_C8             168
#define GPIO_VER2_H_DRIVER_GPP_C9             169
#define GPIO_VER2_H_DRIVER_GPP_C10            170
#define GPIO_VER2_H_DRIVER_GPP_C11            171
#define GPIO_VER2_H_DRIVER_GPP_C12            172
#define GPIO_VER2_H_DRIVER_GPP_C13            173
#define GPIO_VER2_H_DRIVER_GPP_C14            174
#define GPIO_VER2_H_DRIVER_GPP_C15            175
#define GPIO_VER2_H_DRIVER_GPP_C16            176
#define GPIO_VER2_H_DRIVER_GPP_C17            177
#define GPIO_VER2_H_DRIVER_GPP_C18            178
#define GPIO_VER2_H_DRIVER_GPP_C19            179
#define GPIO_VER2_H_DRIVER_GPP_C20            180
#define GPIO_VER2_H_DRIVER_GPP_C21            181
#define GPIO_VER2_H_DRIVER_GPP_C22            182
#define GPIO_VER2_H_DRIVER_GPP_C23            183

#define GPIO_VER2_H_DRIVER_GPP_S0             192
#define GPIO_VER2_H_DRIVER_GPP_S1             193
#define GPIO_VER2_H_DRIVER_GPP_S2             194
#define GPIO_VER2_H_DRIVER_GPP_S3             195
#define GPIO_VER2_H_DRIVER_GPP_S4             196
#define GPIO_VER2_H_DRIVER_GPP_S5             197
#define GPIO_VER2_H_DRIVER_GPP_S6             198
#define GPIO_VER2_H_DRIVER_GPP_S7             199

#define GPIO_VER2_H_DRIVER_GPP_G0             224
#define GPIO_VER2_H_DRIVER_GPP_G1             225
#define GPIO_VER2_H_DRIVER_GPP_G2             226
#define GPIO_VER2_H_DRIVER_GPP_G3             227
#define GPIO_VER2_H_DRIVER_GPP_G4             228
#define GPIO_VER2_H_DRIVER_GPP_G5             229
#define GPIO_VER2_H_DRIVER_GPP_G6             230
#define GPIO_VER2_H_DRIVER_GPP_G7             231
#define GPIO_VER2_H_DRIVER_GPP_G8             232
#define GPIO_VER2_H_DRIVER_GPP_G9             233
#define GPIO_VER2_H_DRIVER_GPP_G10            234
#define GPIO_VER2_H_DRIVER_GPP_G11            235
#define GPIO_VER2_H_DRIVER_GPP_G12            236
#define GPIO_VER2_H_DRIVER_GPP_G13            237
#define GPIO_VER2_H_DRIVER_GPP_G14            238
#define GPIO_VER2_H_DRIVER_GPP_G15            239

#define GPIO_VER2_H_DRIVER_VGPIO0             256
#define GPIO_VER2_H_DRIVER_VGPIO4             257
#define GPIO_VER2_H_DRIVER_VGPIO5             258
#define GPIO_VER2_H_DRIVER_VGPIO6             259
#define GPIO_VER2_H_DRIVER_VGPIO7             260
#define GPIO_VER2_H_DRIVER_VGPIO8             261
#define GPIO_VER2_H_DRIVER_VGPIO9             262
#define GPIO_VER2_H_DRIVER_VGPIO10            263
#define GPIO_VER2_H_DRIVER_VGPIO11            264
#define GPIO_VER2_H_DRIVER_VGPIO12            265
#define GPIO_VER2_H_DRIVER_VGPIO13            266
#define GPIO_VER2_H_DRIVER_VGPIO18            267
#define GPIO_VER2_H_DRIVER_VGPIO19            268
#define GPIO_VER2_H_DRIVER_VGPIO20            269
#define GPIO_VER2_H_DRIVER_VGPIO21            270
#define GPIO_VER2_H_DRIVER_VGPIO22            271
#define GPIO_VER2_H_DRIVER_VGPIO23            272
#define GPIO_VER2_H_DRIVER_VGPIO24            273
#define GPIO_VER2_H_DRIVER_VGPIO25            274
#define GPIO_VER2_H_DRIVER_VGPIO30            275
#define GPIO_VER2_H_DRIVER_VGPIO31            276
#define GPIO_VER2_H_DRIVER_VGPIO32            277
#define GPIO_VER2_H_DRIVER_VGPIO33            278
#define GPIO_VER2_H_DRIVER_VGPIO34            279
#define GPIO_VER2_H_DRIVER_VGPIO35            280
#define GPIO_VER2_H_DRIVER_VGPIO36            281
#define GPIO_VER2_H_DRIVER_VGPIO37            282

#define GPIO_VER2_H_DRIVER_GPP_E0             288
#define GPIO_VER2_H_DRIVER_GPP_E1             289
#define GPIO_VER2_H_DRIVER_GPP_E2             290
#define GPIO_VER2_H_DRIVER_GPP_E3             291
#define GPIO_VER2_H_DRIVER_GPP_E4             292
#define GPIO_VER2_H_DRIVER_GPP_E5             293
#define GPIO_VER2_H_DRIVER_GPP_E6             294
#define GPIO_VER2_H_DRIVER_GPP_E7             295
#define GPIO_VER2_H_DRIVER_GPP_E8             296
#define GPIO_VER2_H_DRIVER_GPP_E9             297
#define GPIO_VER2_H_DRIVER_GPP_E10            298
#define GPIO_VER2_H_DRIVER_GPP_E11            299
#define GPIO_VER2_H_DRIVER_GPP_E12            300

#define GPIO_VER2_H_DRIVER_GPP_F0             320
#define GPIO_VER2_H_DRIVER_GPP_F1             321
#define GPIO_VER2_H_DRIVER_GPP_F2             322
#define GPIO_VER2_H_DRIVER_GPP_F3             323
#define GPIO_VER2_H_DRIVER_GPP_F4             324
#define GPIO_VER2_H_DRIVER_GPP_F5             325
#define GPIO_VER2_H_DRIVER_GPP_F6             326
#define GPIO_VER2_H_DRIVER_GPP_F7             327
#define GPIO_VER2_H_DRIVER_GPP_F8             328
#define GPIO_VER2_H_DRIVER_GPP_F9             329
#define GPIO_VER2_H_DRIVER_GPP_F10            330
#define GPIO_VER2_H_DRIVER_GPP_F11            331
#define GPIO_VER2_H_DRIVER_GPP_F12            332
#define GPIO_VER2_H_DRIVER_GPP_F13            333
#define GPIO_VER2_H_DRIVER_GPP_F14            334
#define GPIO_VER2_H_DRIVER_GPP_F15            335
#define GPIO_VER2_H_DRIVER_GPP_F16            336
#define GPIO_VER2_H_DRIVER_GPP_F17            337
#define GPIO_VER2_H_DRIVER_GPP_F18            338
#define GPIO_VER2_H_DRIVER_GPP_F19            339
#define GPIO_VER2_H_DRIVER_GPP_F20            340
#define GPIO_VER2_H_DRIVER_GPP_F21            341
#define GPIO_VER2_H_DRIVER_GPP_F22            342
#define GPIO_VER2_H_DRIVER_GPP_F23            343

#define GPIO_VER2_H_DRIVER_GPP_H0             352
#define GPIO_VER2_H_DRIVER_GPP_H1             353
#define GPIO_VER2_H_DRIVER_GPP_H2             354
#define GPIO_VER2_H_DRIVER_GPP_H3             355
#define GPIO_VER2_H_DRIVER_GPP_H4             356
#define GPIO_VER2_H_DRIVER_GPP_H5             357
#define GPIO_VER2_H_DRIVER_GPP_H6             358
#define GPIO_VER2_H_DRIVER_GPP_H7             359
#define GPIO_VER2_H_DRIVER_GPP_H8             360
#define GPIO_VER2_H_DRIVER_GPP_H9             361
#define GPIO_VER2_H_DRIVER_GPP_H10            362
#define GPIO_VER2_H_DRIVER_GPP_H11            363
#define GPIO_VER2_H_DRIVER_GPP_H12            364
#define GPIO_VER2_H_DRIVER_GPP_H13            365
#define GPIO_VER2_H_DRIVER_GPP_H14            366
#define GPIO_VER2_H_DRIVER_GPP_H15            367
#define GPIO_VER2_H_DRIVER_GPP_H16            368
#define GPIO_VER2_H_DRIVER_GPP_H17            369
#define GPIO_VER2_H_DRIVER_GPP_H18            370
#define GPIO_VER2_H_DRIVER_GPP_H19            371
#define GPIO_VER2_H_DRIVER_GPP_H20            372
#define GPIO_VER2_H_DRIVER_GPP_H21            373
#define GPIO_VER2_H_DRIVER_GPP_H22            374
#define GPIO_VER2_H_DRIVER_GPP_H23            375

#define GPIO_VER2_H_DRIVER_GPP_J0             384
#define GPIO_VER2_H_DRIVER_GPP_J1             385
#define GPIO_VER2_H_DRIVER_GPP_J2             386
#define GPIO_VER2_H_DRIVER_GPP_J3             387
#define GPIO_VER2_H_DRIVER_GPP_J4             388
#define GPIO_VER2_H_DRIVER_GPP_J5             389
#define GPIO_VER2_H_DRIVER_GPP_J6             390
#define GPIO_VER2_H_DRIVER_GPP_J7             391
#define GPIO_VER2_H_DRIVER_GPP_J8             392
#define GPIO_VER2_H_DRIVER_GPP_J9             393

#define GPIO_VER2_H_DRIVER_GPP_K0             416
#define GPIO_VER2_H_DRIVER_GPP_K1             417
#define GPIO_VER2_H_DRIVER_GPP_K2             418
#define GPIO_VER2_H_DRIVER_GPP_K3             419
#define GPIO_VER2_H_DRIVER_GPP_K4             420
#define GPIO_VER2_H_DRIVER_GPP_K5             421
#define GPIO_VER2_H_DRIVER_GPP_K6             422
#define GPIO_VER2_H_DRIVER_GPP_K7             423
#define GPIO_VER2_H_DRIVER_GPP_K8             424
#define GPIO_VER2_H_DRIVER_GPP_K9             425
#define GPIO_VER2_H_DRIVER_GPP_K10            426
#define GPIO_VER2_H_DRIVER_GPP_K11            427

#define GPIO_VER2_H_DRIVER_GPP_I0             448
#define GPIO_VER2_H_DRIVER_GPP_I1             449
#define GPIO_VER2_H_DRIVER_GPP_I2             450
#define GPIO_VER2_H_DRIVER_GPP_I3             451
#define GPIO_VER2_H_DRIVER_GPP_I4             452
#define GPIO_VER2_H_DRIVER_GPP_I5             453
#define GPIO_VER2_H_DRIVER_GPP_I6             454
#define GPIO_VER2_H_DRIVER_GPP_I7             455
#define GPIO_VER2_H_DRIVER_GPP_I8             456
#define GPIO_VER2_H_DRIVER_GPP_I9             457
#define GPIO_VER2_H_DRIVER_GPP_I10            458
#define GPIO_VER2_H_DRIVER_GPP_I11            459
#define GPIO_VER2_H_DRIVER_GPP_I12            460
#define GPIO_VER2_H_DRIVER_GPP_I13            461
#define GPIO_VER2_H_DRIVER_GPP_I14            462

#define GPIO_VER2_H_IOAPIC_GPP_A0   0x18
#define GPIO_VER2_H_IOAPIC_GPP_A1   0x19
#define GPIO_VER2_H_IOAPIC_GPP_A2   0x1A
#define GPIO_VER2_H_IOAPIC_GPP_A3   0x1B
#define GPIO_VER2_H_IOAPIC_GPP_A4   0x1C
#define GPIO_VER2_H_IOAPIC_GPP_A5   0x1D
#define GPIO_VER2_H_IOAPIC_GPP_A6   0x1E
#define GPIO_VER2_H_IOAPIC_GPP_A7   0x1F
#define GPIO_VER2_H_IOAPIC_GPP_A8   0x20
#define GPIO_VER2_H_IOAPIC_GPP_A9   0x21
#define GPIO_VER2_H_IOAPIC_GPP_A10  0x22
#define GPIO_VER2_H_IOAPIC_GPP_A11  0x23
#define GPIO_VER2_H_IOAPIC_GPP_A12  0x24
#define GPIO_VER2_H_IOAPIC_GPP_A13  0x25
#define GPIO_VER2_H_IOAPIC_GPP_A14  0x26
#define GPIO_VER2_H_IOAPIC_GPP_A15  0x27
#define GPIO_VER2_H_IOAPIC_GPP_A16  0x28
#define GPIO_VER2_H_IOAPIC_GPP_A17  0x29
#define GPIO_VER2_H_IOAPIC_GPP_A18  0x2A
#define GPIO_VER2_H_IOAPIC_GPP_A19  0x2B
#define GPIO_VER2_H_IOAPIC_GPP_A20  0x2C
#define GPIO_VER2_H_IOAPIC_GPP_A21  0x2D
#define GPIO_VER2_H_IOAPIC_GPP_A22  0x2E
#define GPIO_VER2_H_IOAPIC_GPP_A23  0x2F

#define GPIO_VER2_H_IOAPIC_GPP_R0   0x37
#define GPIO_VER2_H_IOAPIC_GPP_R1   0x38
#define GPIO_VER2_H_IOAPIC_GPP_R2   0x39
#define GPIO_VER2_H_IOAPIC_GPP_R3   0x3A
#define GPIO_VER2_H_IOAPIC_GPP_R4   0x3B
#define GPIO_VER2_H_IOAPIC_GPP_R5   0x3C
#define GPIO_VER2_H_IOAPIC_GPP_R6   0x3D
#define GPIO_VER2_H_IOAPIC_GPP_R7   0x3E

#define GPIO_VER2_H_IOAPIC_GPP_B0   0x30
#define GPIO_VER2_H_IOAPIC_GPP_B1   0x31
#define GPIO_VER2_H_IOAPIC_GPP_B2   0x32
#define GPIO_VER2_H_IOAPIC_GPP_B3   0x33
#define GPIO_VER2_H_IOAPIC_GPP_B4   0x34
#define GPIO_VER2_H_IOAPIC_GPP_B5   0x35
#define GPIO_VER2_H_IOAPIC_GPP_B6   0x36
#define GPIO_VER2_H_IOAPIC_GPP_B7   0x37
#define GPIO_VER2_H_IOAPIC_GPP_B8   0x38
#define GPIO_VER2_H_IOAPIC_GPP_B9   0x39
#define GPIO_VER2_H_IOAPIC_GPP_B10  0x3A
#define GPIO_VER2_H_IOAPIC_GPP_B11  0x3B
#define GPIO_VER2_H_IOAPIC_GPP_B12  0x3C
#define GPIO_VER2_H_IOAPIC_GPP_B13  0x3D
#define GPIO_VER2_H_IOAPIC_GPP_B14  0x3E
#define GPIO_VER2_H_IOAPIC_GPP_B15  0x3F
#define GPIO_VER2_H_IOAPIC_GPP_B16  0x40
#define GPIO_VER2_H_IOAPIC_GPP_B17  0x41
#define GPIO_VER2_H_IOAPIC_GPP_B18  0x42
#define GPIO_VER2_H_IOAPIC_GPP_B19  0x43
#define GPIO_VER2_H_IOAPIC_GPP_B20  0x44
#define GPIO_VER2_H_IOAPIC_GPP_B21  0x45
#define GPIO_VER2_H_IOAPIC_GPP_B22  0x46
#define GPIO_VER2_H_IOAPIC_GPP_B23  0x47

#define GPIO_VER2_H_IOAPIC_GPP_C0   0x48
#define GPIO_VER2_H_IOAPIC_GPP_C1   0x49
#define GPIO_VER2_H_IOAPIC_GPP_C2   0x4A
#define GPIO_VER2_H_IOAPIC_GPP_C3   0x4B
#define GPIO_VER2_H_IOAPIC_GPP_C4   0x4C
#define GPIO_VER2_H_IOAPIC_GPP_C5   0x4D
#define GPIO_VER2_H_IOAPIC_GPP_C6   0x4E
#define GPIO_VER2_H_IOAPIC_GPP_C7   0x4F
#define GPIO_VER2_H_IOAPIC_GPP_C8   0x50
#define GPIO_VER2_H_IOAPIC_GPP_C9   0x51
#define GPIO_VER2_H_IOAPIC_GPP_C10  0x52
#define GPIO_VER2_H_IOAPIC_GPP_C11  0x53
#define GPIO_VER2_H_IOAPIC_GPP_C12  0x54
#define GPIO_VER2_H_IOAPIC_GPP_C13  0x55
#define GPIO_VER2_H_IOAPIC_GPP_C14  0x56
#define GPIO_VER2_H_IOAPIC_GPP_C15  0x57
#define GPIO_VER2_H_IOAPIC_GPP_C16  0x58
#define GPIO_VER2_H_IOAPIC_GPP_C17  0x59
#define GPIO_VER2_H_IOAPIC_GPP_C18  0x5A
#define GPIO_VER2_H_IOAPIC_GPP_C19  0x5B
#define GPIO_VER2_H_IOAPIC_GPP_C20  0x5C
#define GPIO_VER2_H_IOAPIC_GPP_C21  0x5D
#define GPIO_VER2_H_IOAPIC_GPP_C22  0x5E
#define GPIO_VER2_H_IOAPIC_GPP_C23  0x5F

#define GPIO_VER2_H_IOAPIC_GPP_D0   0x60
#define GPIO_VER2_H_IOAPIC_GPP_D1   0x61
#define GPIO_VER2_H_IOAPIC_GPP_D2   0x62
#define GPIO_VER2_H_IOAPIC_GPP_D3   0x63
#define GPIO_VER2_H_IOAPIC_GPP_D4   0x64
#define GPIO_VER2_H_IOAPIC_GPP_D5   0x65
#define GPIO_VER2_H_IOAPIC_GPP_D6   0x66
#define GPIO_VER2_H_IOAPIC_GPP_D7   0x67
#define GPIO_VER2_H_IOAPIC_GPP_D8   0x68
#define GPIO_VER2_H_IOAPIC_GPP_D9   0x69
#define GPIO_VER2_H_IOAPIC_GPP_D10  0x6A
#define GPIO_VER2_H_IOAPIC_GPP_D11  0x6B
#define GPIO_VER2_H_IOAPIC_GPP_D12  0x6C
#define GPIO_VER2_H_IOAPIC_GPP_D13  0x6D
#define GPIO_VER2_H_IOAPIC_GPP_D14  0x6E
#define GPIO_VER2_H_IOAPIC_GPP_D15  0x6F
#define GPIO_VER2_H_IOAPIC_GPP_D16  0x70
#define GPIO_VER2_H_IOAPIC_GPP_D17  0x71
#define GPIO_VER2_H_IOAPIC_GPP_D18  0x72
#define GPIO_VER2_H_IOAPIC_GPP_D19  0x73
#define GPIO_VER2_H_IOAPIC_GPP_D20  0x74
#define GPIO_VER2_H_IOAPIC_GPP_D21  0x75
#define GPIO_VER2_H_IOAPIC_GPP_D22  0x76
#define GPIO_VER2_H_IOAPIC_GPP_D23  0x77

#define GPIO_VER2_H_IOAPIC_GPP_S0   0x3F
#define GPIO_VER2_H_IOAPIC_GPP_S1   0x40
#define GPIO_VER2_H_IOAPIC_GPP_S2   0x41
#define GPIO_VER2_H_IOAPIC_GPP_S3   0x42
#define GPIO_VER2_H_IOAPIC_GPP_S4   0x43
#define GPIO_VER2_H_IOAPIC_GPP_S5   0x44
#define GPIO_VER2_H_IOAPIC_GPP_S6   0x45
#define GPIO_VER2_H_IOAPIC_GPP_S7   0x46

#define GPIO_VER2_H_IOAPIC_GPP_G0   0x18
#define GPIO_VER2_H_IOAPIC_GPP_G1   0x19
#define GPIO_VER2_H_IOAPIC_GPP_G2   0x1A
#define GPIO_VER2_H_IOAPIC_GPP_G3   0x1B
#define GPIO_VER2_H_IOAPIC_GPP_G4   0x1C
#define GPIO_VER2_H_IOAPIC_GPP_G5   0x1D
#define GPIO_VER2_H_IOAPIC_GPP_G6   0x1E
#define GPIO_VER2_H_IOAPIC_GPP_G7   0x1F
#define GPIO_VER2_H_IOAPIC_GPP_G8   0x20
#define GPIO_VER2_H_IOAPIC_GPP_G9   0x21
#define GPIO_VER2_H_IOAPIC_GPP_G10  0x22
#define GPIO_VER2_H_IOAPIC_GPP_G11  0x23
#define GPIO_VER2_H_IOAPIC_GPP_G12  0x24
#define GPIO_VER2_H_IOAPIC_GPP_G13  0x25
#define GPIO_VER2_H_IOAPIC_GPP_G14  0x26
#define GPIO_VER2_H_IOAPIC_GPP_G15  0x27

#define GPIO_VER2_H_IOAPIC_VGPIO4   0x28

#define GPIO_VER2_H_IOAPIC_GPD0     0x29
#define GPIO_VER2_H_IOAPIC_GPD1     0x2A
#define GPIO_VER2_H_IOAPIC_GPD2     0x2B
#define GPIO_VER2_H_IOAPIC_GPD3     0x2C
#define GPIO_VER2_H_IOAPIC_GPD4     0x2D
#define GPIO_VER2_H_IOAPIC_GPD5     0x2E
#define GPIO_VER2_H_IOAPIC_GPD6     0x2F
#define GPIO_VER2_H_IOAPIC_GPD7     0x30
#define GPIO_VER2_H_IOAPIC_GPD8     0x31
#define GPIO_VER2_H_IOAPIC_GPD9     0x32
#define GPIO_VER2_H_IOAPIC_GPD10    0x33
#define GPIO_VER2_H_IOAPIC_GPD11    0x34
#define GPIO_VER2_H_IOAPIC_GPD12    0x35

#define GPIO_VER2_H_IOAPIC_GPP_E0   0x35
#define GPIO_VER2_H_IOAPIC_GPP_E1   0x36
#define GPIO_VER2_H_IOAPIC_GPP_E2   0x37
#define GPIO_VER2_H_IOAPIC_GPP_E3   0x38
#define GPIO_VER2_H_IOAPIC_GPP_E4   0x39
#define GPIO_VER2_H_IOAPIC_GPP_E5   0x3A
#define GPIO_VER2_H_IOAPIC_GPP_E6   0x3B
#define GPIO_VER2_H_IOAPIC_GPP_E7   0x3C
#define GPIO_VER2_H_IOAPIC_GPP_E8   0x3D
#define GPIO_VER2_H_IOAPIC_GPP_E9   0x3E
#define GPIO_VER2_H_IOAPIC_GPP_E10  0x3F
#define GPIO_VER2_H_IOAPIC_GPP_E11  0x40
#define GPIO_VER2_H_IOAPIC_GPP_E12  0x41

#define GPIO_VER2_H_IOAPIC_GPP_F0   0x42
#define GPIO_VER2_H_IOAPIC_GPP_F1   0x43
#define GPIO_VER2_H_IOAPIC_GPP_F2   0x44
#define GPIO_VER2_H_IOAPIC_GPP_F3   0x45
#define GPIO_VER2_H_IOAPIC_GPP_F4   0x46
#define GPIO_VER2_H_IOAPIC_GPP_F5   0x47
#define GPIO_VER2_H_IOAPIC_GPP_F6   0x48
#define GPIO_VER2_H_IOAPIC_GPP_F7   0x49
#define GPIO_VER2_H_IOAPIC_GPP_F8   0x4A
#define GPIO_VER2_H_IOAPIC_GPP_F9   0x4B
#define GPIO_VER2_H_IOAPIC_GPP_F10  0x4C
#define GPIO_VER2_H_IOAPIC_GPP_F11  0x4D
#define GPIO_VER2_H_IOAPIC_GPP_F12  0x4E
#define GPIO_VER2_H_IOAPIC_GPP_F13  0x4F
#define GPIO_VER2_H_IOAPIC_GPP_F14  0x50
#define GPIO_VER2_H_IOAPIC_GPP_F15  0x51
#define GPIO_VER2_H_IOAPIC_GPP_F16  0x52
#define GPIO_VER2_H_IOAPIC_GPP_F17  0x53
#define GPIO_VER2_H_IOAPIC_GPP_F18  0x54
#define GPIO_VER2_H_IOAPIC_GPP_F19  0x55
#define GPIO_VER2_H_IOAPIC_GPP_F20  0x56
#define GPIO_VER2_H_IOAPIC_GPP_F21  0x57
#define GPIO_VER2_H_IOAPIC_GPP_F22  0x58
#define GPIO_VER2_H_IOAPIC_GPP_F23  0x59

#define GPIO_VER2_H_IOAPIC_GPP_H0   0x5A
#define GPIO_VER2_H_IOAPIC_GPP_H1   0x5B
#define GPIO_VER2_H_IOAPIC_GPP_H2   0x5C
#define GPIO_VER2_H_IOAPIC_GPP_H3   0x5D
#define GPIO_VER2_H_IOAPIC_GPP_H4   0x5E
#define GPIO_VER2_H_IOAPIC_GPP_H5   0x5F
#define GPIO_VER2_H_IOAPIC_GPP_H6   0x60
#define GPIO_VER2_H_IOAPIC_GPP_H7   0x61
#define GPIO_VER2_H_IOAPIC_GPP_H8   0x62
#define GPIO_VER2_H_IOAPIC_GPP_H9   0x63
#define GPIO_VER2_H_IOAPIC_GPP_H10  0x64
#define GPIO_VER2_H_IOAPIC_GPP_H11  0x65
#define GPIO_VER2_H_IOAPIC_GPP_H12  0x66
#define GPIO_VER2_H_IOAPIC_GPP_H13  0x67
#define GPIO_VER2_H_IOAPIC_GPP_H14  0x68
#define GPIO_VER2_H_IOAPIC_GPP_H15  0x69
#define GPIO_VER2_H_IOAPIC_GPP_H16  0x6A
#define GPIO_VER2_H_IOAPIC_GPP_H17  0x6B
#define GPIO_VER2_H_IOAPIC_GPP_H18  0x6C
#define GPIO_VER2_H_IOAPIC_GPP_H19  0x6D
#define GPIO_VER2_H_IOAPIC_GPP_H20  0x6E
#define GPIO_VER2_H_IOAPIC_GPP_H21  0x6F
#define GPIO_VER2_H_IOAPIC_GPP_H22  0x70
#define GPIO_VER2_H_IOAPIC_GPP_H23  0x71

#define GPIO_VER2_H_IOAPIC_GPP_K0   0x72
#define GPIO_VER2_H_IOAPIC_GPP_K1   0x73
#define GPIO_VER2_H_IOAPIC_GPP_K2   0x74
#define GPIO_VER2_H_IOAPIC_GPP_K3   0x75
#define GPIO_VER2_H_IOAPIC_GPP_K4   0x76
#define GPIO_VER2_H_IOAPIC_GPP_K5   0x77
#define GPIO_VER2_H_IOAPIC_GPP_K6   0x18
#define GPIO_VER2_H_IOAPIC_GPP_K7   0x19
#define GPIO_VER2_H_IOAPIC_GPP_K8   0x1A
#define GPIO_VER2_H_IOAPIC_GPP_K9   0x1B
#define GPIO_VER2_H_IOAPIC_GPP_K10  0x1C
#define GPIO_VER2_H_IOAPIC_GPP_K11  0x1D

#define GPIO_VER2_H_IOAPIC_GPP_J0   0x1E
#define GPIO_VER2_H_IOAPIC_GPP_J1   0x1F
#define GPIO_VER2_H_IOAPIC_GPP_J2   0x20
#define GPIO_VER2_H_IOAPIC_GPP_J3   0x21
#define GPIO_VER2_H_IOAPIC_GPP_J4   0x22
#define GPIO_VER2_H_IOAPIC_GPP_J5   0x23
#define GPIO_VER2_H_IOAPIC_GPP_J6   0x24
#define GPIO_VER2_H_IOAPIC_GPP_J7   0x25
#define GPIO_VER2_H_IOAPIC_GPP_J8   0x26
#define GPIO_VER2_H_IOAPIC_GPP_J9   0x27

#define GPIO_VER2_H_IOAPIC_GPP_I0   0x28
#define GPIO_VER2_H_IOAPIC_GPP_I1   0x29
#define GPIO_VER2_H_IOAPIC_GPP_I2   0x2A
#define GPIO_VER2_H_IOAPIC_GPP_I3   0x2B
#define GPIO_VER2_H_IOAPIC_GPP_I4   0x2C
#define GPIO_VER2_H_IOAPIC_GPP_I5   0x2D
#define GPIO_VER2_H_IOAPIC_GPP_I6   0x2E
#define GPIO_VER2_H_IOAPIC_GPP_I7   0x2F
#define GPIO_VER2_H_IOAPIC_GPP_I8   0x30
#define GPIO_VER2_H_IOAPIC_GPP_I9   0x31
#define GPIO_VER2_H_IOAPIC_GPP_I10  0x32
#define GPIO_VER2_H_IOAPIC_GPP_I11  0x33
#define GPIO_VER2_H_IOAPIC_GPP_I12  0x34
#define GPIO_VER2_H_IOAPIC_GPP_I13  0x35
#define GPIO_VER2_H_IOAPIC_GPP_I14  0x36

#endif // _GPIO_ACPI_DEFINES_VER2_

/**@file

@copyright
 INTEL CONFIDENTIAL
 Copyright (c) 2015 - 2017 Intel Corporation. All rights reserved
 This software and associated documentation (if any) is furnished
 under a license and may only be used or copied in accordance
 with the terms of the license. Except as permitted by the
 license, no part of this software or documentation may be
 reproduced, stored in a retrieval system, or transmitted in any
 form or by any means without the express written consent of
 Intel Corporation.
 This file contains an 'Intel Peripheral Driver' and is uniquely
 identified as "Intel Reference Module" and is licensed for Intel
 CPUs and chipsets under the terms of your license agreement with
 Intel or your vendor. This file may be modified by the user, subject
 to additional terms of the license agreement.

@par Specification Reference:
**/


//
// Definition for MSPDRTREQ bits, which are used for ASL code to
// trigger requests for ModPHY SPD gating.
//
#ifndef _HSIO_DEFINE_ASL_
#define _HSIO_DEFINE_ASL_

#define MODPHY_SPD_GATING_PCIE_RP1    0
#define MODPHY_SPD_GATING_PCIE_RP2    1
#define MODPHY_SPD_GATING_PCIE_RP3    2
#define MODPHY_SPD_GATING_PCIE_RP4    3
#define MODPHY_SPD_GATING_PCIE_RP5    4
#define MODPHY_SPD_GATING_PCIE_RP6    5
#define MODPHY_SPD_GATING_PCIE_RP7    6
#define MODPHY_SPD_GATING_PCIE_RP8    7
#define MODPHY_SPD_GATING_PCIE_RP9    8
#define MODPHY_SPD_GATING_PCIE_RP10   9
#define MODPHY_SPD_GATING_PCIE_RP11   10
#define MODPHY_SPD_GATING_PCIE_RP12   11
#define MODPHY_SPD_GATING_PCIE_RP13   12
#define MODPHY_SPD_GATING_PCIE_RP14   13
#define MODPHY_SPD_GATING_PCIE_RP15   14
#define MODPHY_SPD_GATING_PCIE_RP16   15
#define MODPHY_SPD_GATING_PCIE_RP17   16
#define MODPHY_SPD_GATING_PCIE_RP18   17
#define MODPHY_SPD_GATING_PCIE_RP19   18
#define MODPHY_SPD_GATING_PCIE_RP20   19
#define MODPHY_SPD_GATING_SATA        20
#define MODPHY_SPD_GATING_GBE         21
#define MODPHY_SPD_GATING_XHCI        22
#define MODPHY_SPD_GATING_XDCI        23
#define MODPHY_SPD_GATING_UFS         24

#endif // _HSIO_DEFINE_ASL_


#define RCG1_RTD3_PRT0_ENABLED 0x01
#define RCG1_RTD3_PRT1_ENABLED 0x02
#define RCG1_RTD3_PRT2_ENABLED 0x04
#define RCG1_RTD3_PRT3_ENABLED 0x08
#define RCG1_RTD3_PRT4_ENABLED 0x10
#define RCG1_RTD3_PRT5_ENABLED 0x20
#define RCG1_RTD3_NVM1_ENABLED 0x40
#define RCG1_RTD3_NVM2_ENABLED 0x80
#define RCG1_RTD3_NVM3_ENABLED 0x100

//
// GPIO states mapping
//
#define PIN_GPIO_ACTIVE_LOW 0
#define PIN_GPIO_ACTIVE_HIGH 1

//
// Touch panel bus speed
//
#define TCH_PNL_BUS_SPEED_400K  1
#define TCH_PNL_BUS_SPEED_1M    2


External(\_SB.PC00.HDAS, DeviceObj)
External(\_SB.PC00.HDAS.VDID)
External(PEPC)
External(WRTO)
External(PRST)
External(WPRP)
External(WFCP)
External(PFCP)
External(WWKP)
External(WBRS)
External(PBRS)
External(GPDI)
External(GPLI)
External(GPLP)
External(GPLR)
External(GPI1)
External(TPP1)
External(TPR1)
External(PPDI)
External(PPLI)
External(PPLP)
External(PPLR)
External(PPI1)
External(PPP1)
External(PPR1)
External(P0PE)
External(P0PP)
External(P0RE)
External(P0RP)
External(P0WP)
External(PRP0)
External(PSW2)
External(RPN2)
External(PSP1)
External(PS1P)
External(PSR1)
External(SR1P)
External(PSP2)
External(PS2P)
External(PSR2)
External(SR2P)
External(WLWK)
External(SATP)
External(STPP)
External(SSDP)
External(SDPP)
External(SSDR)
External(SDRP)
External(SD2P)
External(SDP1)
External(SD2R)
External(SDR1)
External(TPLS)
External(\_SB.CPID)
External(PG0E)
External(PG1E)
External(PG2E)
External(PG3E)
External(\_SB.GGPE, MethodObj)
External(\_SB.PEPD, DeviceObj)
External(\_SB.GHPO, MethodObj)
External(\_SB.SHPO, MethodObj)

External(\_SB.PC00.LPCB.H_EC.PVOL)
External(\_SB.PC00.XHCI.RHUB.HS14, DeviceObj)
External(\_SB.PC00.RP04.PXSX.WIST, MethodObj)
External(\_SB.GBTR, MethodObj)
External(\_SB.BTRK, MethodObj)
External(\_SB.PC00.UA00.BTH0, DeviceObj)
External(\_SB.PC00.PEG0.PEGP, DeviceObj)
External(\_SB.PC00.RP17.PXSX, DeviceObj)
External(\_SB.PC00.I2C3, DeviceObj)
External(\_SB.PC00.I2C3.TPL1, DeviceObj)
External(\_SB.PC00.I2C3.TPL1._STA, MethodObj)
External(P1PE)
External(P1PP)
External(P1RE)
External(P1RP)
External(P1WP)
External(PRP1)
External(P2PE)
External(P2PP)
External(P2RE)
External(P2RP)
External(P2WP)
External(PRP2)
External(P3PE)
External(P3PP)
External(P3RE)
External(P3RP)
External(P3WP)
External(PRP3)

External(SPPR) // PchNvs SataPortPresence
External(\PSOC, MethodObj) // PS_ON control method
External(\PSOS, MethodObj) // PS_ON status method

//
// Platform power distribution description.
// Keep the power resources in the "\" scope
// to allow Windows to disable them if they are not
// referenced by any devices. Windows will not turn off
// unused power resources located in device scope.
//
Scope(\) {

  Name(GPOM, 0) // Global mask to track PS_ON consent from IPs.

  //
  // Global power removal veto tracker. Gathers information from all IPs about power
  // removal consent.
  // Arg0 - Interface index, 0 - SATA, 1 - PCIe, 2 - TCSS PD
  // Arg1 - 0: Allow power removal, 1: veto power removal
  //
  Method(GPRV, 2, Serialized) {
    ShiftLeft(0x1, Arg0, Local0)
    If(Arg1) {
      Or(\GPOM, Local0, \GPOM)
    } Else {
      And(\GPOM, Not(Local0), \GPOM)
    }
    If(LEqual(\GPOM, 0)) {
      \PSOC(1)
    } Else {
      \PSOC(0)
    }
  }

  Name(PCPB, 0x0) // PCIe core power veto bitmask, default - allow for core power removal

  //
  // PCIe slots core power removal permission
  // aggregation.
  // Arg0 - PCIe index in the aggregation bitmask
  // Arg1 - 0: agree to core power down, 1: veto core power down
  // Indexing:
  // RP09 - index 0
  // RP21 - index 1
  // PEG0 - index 2
  //
  Method(PCPA, 2, Serialized) {
    ShiftLeft(0x1, Arg0, Local0)
    If(Arg1) {
      Or(\PCPB, Local0, \PCPB)
    } Else {
      And(\PCPB, Not(Local0), \PCPB)
    }
    If(LEqual(PCPB, 0)) {
      \GPRV(1, 0)
    } Else {
      \GPRV(1, 1)
    }
  }

  Name(SATM, 0) // SATA ports disable bitmask. Each bit represents SATA port.

  //
  // Update SATA bitmask that allow for PS_ON entry
  // Arg0 - SATA port index
  // Arg1 - 0: SATA disable, 1: SATA enable
  //
  Method(STMC, 2, Serialized) {
    //
    // This is just to clear the junk values on SATM variables since it might be modified
    // unexpectedly by RST driver via _DSM method.
    //
    And(\SATM, SPPR, Local0)
    Store (Local0, SATM)
    ShiftLeft(0x1, Arg0, Local0)
    If(Arg1) {
      Or(\SATM, Local0, \SATM)
    } Else {
      And(\SATM, Not(Local0), \SATM)
    }
    If(LEqual(\SATM, 0)) {
      \GPRV(0, 0)
    } Else {
      \GPRV(0, 1)
    }
  }

  //
  // Get the SATA port status in the mask
  // Arg0 - SATA port index
  // @return 0: SATA disabled, 1: SATA enabled
  //
  Method(STMS, 1, Serialized) {
    ShiftLeft(0x1, Arg0, Local0)
    And(Local0, \SATM, Local1)
    If(Local1) {
      Return(1)
    } Else {
      Return(0)
    }
  }

  //
  // PCIe power budgeting support.
  //
  External(\AUPL)        // Auxilary power limit
  Name(AURB, 0xFFFFFFFF) // Auxilary power remaining budget. Initialized on demand to \AUPL value by budgeting method.

  //
  // Reserve auxilary power budget.
  // Arg0 - 0: release, 1: reserve
  // Arg1 - power in mW
  //
  // @retval 0 - Request denied, remaining power not updated
  // @retval 1 - Request accepted, remaining power updated
  //
  Method(RAPC, 2, Serialized) {
    If(LEqual(\AURB, 0xFFFFFFFF)) {
      Store(\AUPL, \AURB)
    }
    If(Arg0) {
      If(LGreaterEqual(\AURB, Arg1)) {
        Subtract(\AURB, Arg1, \AURB)
        Return(1)
      } Else {
        Return(0)
      }
    } Else {
      Add(Arg1, \AURB, \AURB)
      Return(1)
    }
  } //End of RAPC
} // End of Scope(\)

// PCIe root ports - START
    ///
    /// PCIE RTD3 - PCIE SLOT 2 - X4 CONNECTOR
    ///
    Scope(\_SB.PC00.RP21) {
      Name(RSTG, Package() {0, 0})
      Store(PSR1, Index(RSTG, 0))
      Store(SR1P, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(PSP1, Index(PWRG, 0))
      Store(PS1P, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P0WP, WAKG)
      Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 5)
      Name(PSPL, 3300)
      Method(BCPR, 1, Serialized) {\PCPA(1, Arg0)}
      /** @file
        _DSD Methods for PCIe auxilary power budgeting support.
        Include it in the Pch PCIe root port scope that supports aux. power budgeting
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2020 Intel Corporation.
      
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
      Name (_DSD, Package () {
        //
        // This _DSD object informs Windows PCIe bus driver that
        // this root ports supports auxilary power budgeting.
        //
        ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
        Package () {
        },
        //
        // Adding _DSD support for PCI root ports implementing fundamental device reset
        // The _DSD is queried by the OS driver to check the presence of a device reset pin on the Root Port
        //
        ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
        Package () {
          Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
        }
      })

      /** @file
        Methods for PCIe auxilary power budgeting support.
        Include it in the PCIe root port scope that supports aux. power budgeting
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2020 Intel Corporation.
      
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
      
      Name(CURP, 0) // Currently used auxilary power on this PCIe slot.
      
      //
      // To use this code define in the platform specific file following names
      // RAPC - Platform wide power budgeting. Located in the "\" scope.
      // PSPL - PCIe slot auxilary power limit. Located in the PCIe root port scope.
      // BCPR - Block core power removal on the slot. Located in the PCIe root port scope.
      //
      
      //
      // Auxilary power allocation method.
      // Arg0 - New power to be allocated
      //
      // @return 0 - power allocation failed, 1 - power allocation succeded
      //
      Method(PALC, 1, Serialized) {
        If(LGreater(Arg0, PSPL)) {
          Return(0)
        } Else {
           If(LGreater(Arg0, CURP)) {
            //
            // If the power request is greater then what we are using right now
            // then determine how much more power we have to reserve and try to resrve it.
            //
            Subtract(Arg0, CURP, Local0)
            If(RAPC(1, Local0)) {
              //
              // If the power request has been accepted then update currently used power
              // and return success to the driver.
              //
              Store(Arg0, CURP)
              Return(1)
            } Else {
              Return(0)
            }
          } Else {
            //
            // If the power request is lower or equal then what we are using right now
            // simply obtain the difference and release the power to the platform.
            //
            Subtract(CURP, Arg0, Local0)
            RAPC(0, Local0) // We don't care about the status since it is release
            Return(1)
          }
        }
      }
      
      //
      // PCIe auxilary power budget initialization.
      // This method will be called from reference code during _INI
      // method execution for the root port.
      //
      Method(PINI, 0, Serialized) {
        //
        // At init time allocate PCIe CEM form factor defined auxilary power for the slot
        // which is 1238mW.
        //
        If(PALC(1238)) {
          BCPR(0)
        } Else {
          BCPR(1)
        }
      }
      
      //
      // PCIe power budget allocation.
      // This method will be called from reference code
      // during PCIe _DSM function 10 evaluation.
      // On each call to this method the current power used by the slot
      // will be updated to reflect last successfully negotiated value.
      //
      // Arg0 - New requested auxilary power from the driver in mW.
      //
      // @return Alocation status as defined by PCIe _DSM function index 11
      //
      Method(PPBA, 1, Serialized) {
        //
        // Value of 0x80000000 signifies that bus driver wants to block core power
        // removal for entire PCI hierarchy connected to this root port.
        //
        If(LEqual(Arg0, 0x80000000)) {
          BCPR(1)
          Return(2)
        } Else {
          If(PALC(Arg0)) {
            BCPR(0)
            Return(1)
          } Else {
            BCPR(1)
            Return(0)
          }
        }
      }
      

      /** @file
        ACPI RTD3 SSDT table for PCIe
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2011 - 2020 Intel Corporation.
      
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
      
      /// @details
      /// Code in this file uses following variables:
      /// SCLK: ICC Clock number - optional
      /// WAKG: WAKE GPIO pad - optional
      /// Below objects should be defined according to the format described in PinDriverLib.asl
      /// RSTG: reset pin definition - mandatory
      /// PWRG: power GPIO pad - optional
      /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
      /// @defgroup pcie_scope PCIe Root Port Scope **/
      
      //
      // AcpiPinDriverLib imports(from DSDT in platform)
      //
      External(\PIN.STA, MethodObj)
      External(\PIN.ON, MethodObj)
      External(\PIN.OFF, MethodObj)
      //
      // GpioLib imports(DSDT)
      //
      External(\_SB.SHPO, MethodObj)
      
      //
      // HSIO lib imports
      //
      External(\_SB.PSD0, MethodObj)
      External(\_SB.PSD3, MethodObj)
      //
      // External decalarations for optional objects.
      // Defined by board specific code.
      //
      External(WAKG)
      External(PWRG)
      External(SCLK)
      External(WAKP)
      
      Name(LNRD, 0) // Delay before PERST# assertion in us
      
      //
      // Update PERST# assertion delay.
      // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LLessEqual(Arg0, 10000)) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      // WAKE enable on PCIe device.
      Name(WKEN, 0)
      
      Name(_S0W, 4)
      
      Method(_DSW, 3)
      {
      /// This method is used to enable/disable wake from PCIe (WKEN)
        If(Arg1)
        { /// If entering Sx, need to disable WAKE# from generating runtime PME
          Store(0, WKEN)
        } Else {  /// If Staying in S0
          If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
          { ///- Set PME
            Store(1, WKEN)
          } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
            Store(0, WKEN)
          }
        }
      
      /** @defgroup pcie_dsw PCIE _DSW **/
      } // End _DSW
      
      //
      // PCIe slot power resource definition
      //
      PowerResource(PXP, 0, 0) {
        Method(_STA, 0) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return(0)
          }
          Return(PSTA())
        }
      
        Method(_ON) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Turn on slot power
          //
          PON()
      
          //
          // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
          //
          L23D()
        }
      
        Method(_OFF) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Trigger L2/L3 ready entry flow in rootport
          //
          DL23()
      
          //
          // Turn off slot power
          //
          POFF()
        }
      }
      
      // Returns the status of PCIe slot core power
      Method(PSTA, 0) {
        //
        // RESET# assertion is mandatory for PCIe RTD3
        // So if RESET# is asserted the whole slot is off
        //
        If(\PIN.STA(RSTG)) {
          Return(0)
        } Else {
          Return (1)
        }
      }
      
      // Turn on power to PCIe Slot
      // Since this method is also used by the remapped devices to turn on power to the slot
      // this method should not make any access to the PCie config space.
      Method(PON) {
        // Restore power to the modPHY
        \_SB.PSD0(SLOT)
      
        // Turn ON Power for PCIe Slot
        If(CondRefOf(PWRG)) {
          \PIN.ON(PWRG)
          Sleep(PEP0)
        }
      
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 1)
        }
      
        // De-Assert Reset Pin
        \PIN.OFF(RSTG)
      }
      
      // Turn off power to PCIe Slot
      // Since this method is also used by the remapped devices to turn off power to the slot
      // this method should not make any access to the PCIe config space.
      Method(POFF) {
      
        // Assert Reset Pin after the delay passed from the bus driver
        // Reset pin is mandatory for correct PCIe RTD3 flow
        Divide(LNRD, 1000, Local0, Local1)
        Sleep(Local1)
        \PIN.ON(RSTG)
      
        // Enable modPHY power gating
        // This must be done after the device has been put in reset
        \_SB.PSD3(SLOT)
      
        //
        // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
        // This is done through sending a PMC IPC command.
        //
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 0)
        }
      
        // Power OFF for Slot
        If(CondRefOf(PWRG)) {
          // If WAKP has not been defined we can safely disable power.
          // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
          // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
          If(CondRefOf (WAKP)) {
            If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
              \PIN.OFF(PWRG)
            }
          } Else {
            \PIN.OFF(PWRG)
          }
        }
      
        // enable WAKE
        If(CondRefOf (WAKG)) {
          If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
            \_SB.SHPO(WAKG, 0)
          }
        }
      }
      
      Method(_PR0) {
        Return(Package(){PXP})
      }
      
      Method(_PR3) {
        Return(Package(){PXP})
      }

    }

    ///
    /// PCIE RTD3 - PCIE SLOT 3 - X4 CONNECTOR
    ///
    Scope(\_SB.PC00.RP09) {
      Name(RSTG, Package() {0, 0})
      Store(PSR2, Index(RSTG, 0))
      Store(SR2P, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(PSP2, Index(PWRG, 0))
      Store(PS2P, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(PSW2, WAKG)
      Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 4)
      //
      // CEM slot power limit
      // note: even though PCIe CEM form factor
      // defines maximum auxilary power as 1238mW
      // our PCIe CEM slots can safely handle 3300mW.
      //
      Name(PSPL, 3300)
      //
      // Block core power removal.
      // Arg0 - 0: Allow for core power removal, 1: block core power removal
      //
      Method(BCPR, 1, Serialized) {\PCPA(0, Arg0)}
      /** @file
        _DSD Methods for PCIe auxilary power budgeting support.
        Include it in the Pch PCIe root port scope that supports aux. power budgeting
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2020 Intel Corporation.
      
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
      Name (_DSD, Package () {
        //
        // This _DSD object informs Windows PCIe bus driver that
        // this root ports supports auxilary power budgeting.
        //
        ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
        Package () {
        },
        //
        // Adding _DSD support for PCI root ports implementing fundamental device reset
        // The _DSD is queried by the OS driver to check the presence of a device reset pin on the Root Port
        //
        ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
        Package () {
          Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
        }
      })

      /** @file
        Methods for PCIe auxilary power budgeting support.
        Include it in the PCIe root port scope that supports aux. power budgeting
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2020 Intel Corporation.
      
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
      
      Name(CURP, 0) // Currently used auxilary power on this PCIe slot.
      
      //
      // To use this code define in the platform specific file following names
      // RAPC - Platform wide power budgeting. Located in the "\" scope.
      // PSPL - PCIe slot auxilary power limit. Located in the PCIe root port scope.
      // BCPR - Block core power removal on the slot. Located in the PCIe root port scope.
      //
      
      //
      // Auxilary power allocation method.
      // Arg0 - New power to be allocated
      //
      // @return 0 - power allocation failed, 1 - power allocation succeded
      //
      Method(PALC, 1, Serialized) {
        If(LGreater(Arg0, PSPL)) {
          Return(0)
        } Else {
           If(LGreater(Arg0, CURP)) {
            //
            // If the power request is greater then what we are using right now
            // then determine how much more power we have to reserve and try to resrve it.
            //
            Subtract(Arg0, CURP, Local0)
            If(RAPC(1, Local0)) {
              //
              // If the power request has been accepted then update currently used power
              // and return success to the driver.
              //
              Store(Arg0, CURP)
              Return(1)
            } Else {
              Return(0)
            }
          } Else {
            //
            // If the power request is lower or equal then what we are using right now
            // simply obtain the difference and release the power to the platform.
            //
            Subtract(CURP, Arg0, Local0)
            RAPC(0, Local0) // We don't care about the status since it is release
            Return(1)
          }
        }
      }
      
      //
      // PCIe auxilary power budget initialization.
      // This method will be called from reference code during _INI
      // method execution for the root port.
      //
      Method(PINI, 0, Serialized) {
        //
        // At init time allocate PCIe CEM form factor defined auxilary power for the slot
        // which is 1238mW.
        //
        If(PALC(1238)) {
          BCPR(0)
        } Else {
          BCPR(1)
        }
      }
      
      //
      // PCIe power budget allocation.
      // This method will be called from reference code
      // during PCIe _DSM function 10 evaluation.
      // On each call to this method the current power used by the slot
      // will be updated to reflect last successfully negotiated value.
      //
      // Arg0 - New requested auxilary power from the driver in mW.
      //
      // @return Alocation status as defined by PCIe _DSM function index 11
      //
      Method(PPBA, 1, Serialized) {
        //
        // Value of 0x80000000 signifies that bus driver wants to block core power
        // removal for entire PCI hierarchy connected to this root port.
        //
        If(LEqual(Arg0, 0x80000000)) {
          BCPR(1)
          Return(2)
        } Else {
          If(PALC(Arg0)) {
            BCPR(0)
            Return(1)
          } Else {
            BCPR(1)
            Return(0)
          }
        }
      }
      

      /** @file
        ACPI RTD3 SSDT table for PCIe
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2011 - 2020 Intel Corporation.
      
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
      
      /// @details
      /// Code in this file uses following variables:
      /// SCLK: ICC Clock number - optional
      /// WAKG: WAKE GPIO pad - optional
      /// Below objects should be defined according to the format described in PinDriverLib.asl
      /// RSTG: reset pin definition - mandatory
      /// PWRG: power GPIO pad - optional
      /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
      /// @defgroup pcie_scope PCIe Root Port Scope **/
      
      //
      // AcpiPinDriverLib imports(from DSDT in platform)
      //
      External(\PIN.STA, MethodObj)
      External(\PIN.ON, MethodObj)
      External(\PIN.OFF, MethodObj)
      //
      // GpioLib imports(DSDT)
      //
      External(\_SB.SHPO, MethodObj)
      
      //
      // HSIO lib imports
      //
      External(\_SB.PSD0, MethodObj)
      External(\_SB.PSD3, MethodObj)
      //
      // External decalarations for optional objects.
      // Defined by board specific code.
      //
      External(WAKG)
      External(PWRG)
      External(SCLK)
      External(WAKP)
      
      Name(LNRD, 0) // Delay before PERST# assertion in us
      
      //
      // Update PERST# assertion delay.
      // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LLessEqual(Arg0, 10000)) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      // WAKE enable on PCIe device.
      Name(WKEN, 0)
      
      Name(_S0W, 4)
      
      Method(_DSW, 3)
      {
      /// This method is used to enable/disable wake from PCIe (WKEN)
        If(Arg1)
        { /// If entering Sx, need to disable WAKE# from generating runtime PME
          Store(0, WKEN)
        } Else {  /// If Staying in S0
          If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
          { ///- Set PME
            Store(1, WKEN)
          } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
            Store(0, WKEN)
          }
        }
      
      /** @defgroup pcie_dsw PCIE _DSW **/
      } // End _DSW
      
      //
      // PCIe slot power resource definition
      //
      PowerResource(PXP, 0, 0) {
        Method(_STA, 0) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return(0)
          }
          Return(PSTA())
        }
      
        Method(_ON) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Turn on slot power
          //
          PON()
      
          //
          // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
          //
          L23D()
        }
      
        Method(_OFF) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Trigger L2/L3 ready entry flow in rootport
          //
          DL23()
      
          //
          // Turn off slot power
          //
          POFF()
        }
      }
      
      // Returns the status of PCIe slot core power
      Method(PSTA, 0) {
        //
        // RESET# assertion is mandatory for PCIe RTD3
        // So if RESET# is asserted the whole slot is off
        //
        If(\PIN.STA(RSTG)) {
          Return(0)
        } Else {
          Return (1)
        }
      }
      
      // Turn on power to PCIe Slot
      // Since this method is also used by the remapped devices to turn on power to the slot
      // this method should not make any access to the PCie config space.
      Method(PON) {
        // Restore power to the modPHY
        \_SB.PSD0(SLOT)
      
        // Turn ON Power for PCIe Slot
        If(CondRefOf(PWRG)) {
          \PIN.ON(PWRG)
          Sleep(PEP0)
        }
      
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 1)
        }
      
        // De-Assert Reset Pin
        \PIN.OFF(RSTG)
      }
      
      // Turn off power to PCIe Slot
      // Since this method is also used by the remapped devices to turn off power to the slot
      // this method should not make any access to the PCIe config space.
      Method(POFF) {
      
        // Assert Reset Pin after the delay passed from the bus driver
        // Reset pin is mandatory for correct PCIe RTD3 flow
        Divide(LNRD, 1000, Local0, Local1)
        Sleep(Local1)
        \PIN.ON(RSTG)
      
        // Enable modPHY power gating
        // This must be done after the device has been put in reset
        \_SB.PSD3(SLOT)
      
        //
        // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
        // This is done through sending a PMC IPC command.
        //
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 0)
        }
      
        // Power OFF for Slot
        If(CondRefOf(PWRG)) {
          // If WAKP has not been defined we can safely disable power.
          // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
          // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
          If(CondRefOf (WAKP)) {
            If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
              \PIN.OFF(PWRG)
            }
          } Else {
            \PIN.OFF(PWRG)
          }
        }
      
        // enable WAKE
        If(CondRefOf (WAKG)) {
          If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
            \_SB.SHPO(WAKG, 0)
          }
        }
      }
      
      Method(_PR0) {
        Return(Package(){PXP})
      }
      
      Method(_PR3) {
        Return(Package(){PXP})
      }

    }

    ///
    /// PCH M.2 SSD RTD3
    ///
    Scope(\_SB.PC00.RP17) {
      Name(RSTG, Package() {0, 0})
      Store(SSDR, Index(RSTG, 0))
      Store(SDRP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(SSDP, Index(PWRG, 0))
      Store(SDPP, Index(PWRG, 1))
      Name(WAKG, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(WAKP, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 2)
      /** @file
        ACPI RTD3 SSDT table for PCIe
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2011 - 2020 Intel Corporation.
      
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
      
      /// @details
      /// Code in this file uses following variables:
      /// SCLK: ICC Clock number - optional
      /// WAKG: WAKE GPIO pad - optional
      /// Below objects should be defined according to the format described in PinDriverLib.asl
      /// RSTG: reset pin definition - mandatory
      /// PWRG: power GPIO pad - optional
      /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
      /// @defgroup pcie_scope PCIe Root Port Scope **/
      
      //
      // AcpiPinDriverLib imports(from DSDT in platform)
      //
      External(\PIN.STA, MethodObj)
      External(\PIN.ON, MethodObj)
      External(\PIN.OFF, MethodObj)
      //
      // GpioLib imports(DSDT)
      //
      External(\_SB.SHPO, MethodObj)
      
      //
      // HSIO lib imports
      //
      External(\_SB.PSD0, MethodObj)
      External(\_SB.PSD3, MethodObj)
      //
      // External decalarations for optional objects.
      // Defined by board specific code.
      //
      External(WAKG)
      External(PWRG)
      External(SCLK)
      External(WAKP)
      
      Name(LNRD, 0) // Delay before PERST# assertion in us
      
      //
      // Update PERST# assertion delay.
      // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LLessEqual(Arg0, 10000)) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      // WAKE enable on PCIe device.
      Name(WKEN, 0)
      
      Name(_S0W, 4)
      
      Method(_DSW, 3)
      {
      /// This method is used to enable/disable wake from PCIe (WKEN)
        If(Arg1)
        { /// If entering Sx, need to disable WAKE# from generating runtime PME
          Store(0, WKEN)
        } Else {  /// If Staying in S0
          If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
          { ///- Set PME
            Store(1, WKEN)
          } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
            Store(0, WKEN)
          }
        }
      
      /** @defgroup pcie_dsw PCIE _DSW **/
      } // End _DSW
      
      //
      // PCIe slot power resource definition
      //
      PowerResource(PXP, 0, 0) {
        Method(_STA, 0) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return(0)
          }
          Return(PSTA())
        }
      
        Method(_ON) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Turn on slot power
          //
          PON()
      
          //
          // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
          //
          L23D()
        }
      
        Method(_OFF) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return()
          }
      
          //
          // Trigger L2/L3 ready entry flow in rootport
          //
          DL23()
      
          //
          // Turn off slot power
          //
          POFF()
        }
      }
      
      // Returns the status of PCIe slot core power
      Method(PSTA, 0) {
        //
        // RESET# assertion is mandatory for PCIe RTD3
        // So if RESET# is asserted the whole slot is off
        //
        If(\PIN.STA(RSTG)) {
          Return(0)
        } Else {
          Return (1)
        }
      }
      
      // Turn on power to PCIe Slot
      // Since this method is also used by the remapped devices to turn on power to the slot
      // this method should not make any access to the PCie config space.
      Method(PON) {
        // Restore power to the modPHY
        \_SB.PSD0(SLOT)
      
        // Turn ON Power for PCIe Slot
        If(CondRefOf(PWRG)) {
          \PIN.ON(PWRG)
          Sleep(PEP0)
        }
      
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 1)
        }
      
        // De-Assert Reset Pin
        \PIN.OFF(RSTG)
      }
      
      // Turn off power to PCIe Slot
      // Since this method is also used by the remapped devices to turn off power to the slot
      // this method should not make any access to the PCIe config space.
      Method(POFF) {
      
        // Assert Reset Pin after the delay passed from the bus driver
        // Reset pin is mandatory for correct PCIe RTD3 flow
        Divide(LNRD, 1000, Local0, Local1)
        Sleep(Local1)
        \PIN.ON(RSTG)
      
        // Enable modPHY power gating
        // This must be done after the device has been put in reset
        \_SB.PSD3(SLOT)
      
        //
        // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
        // This is done through sending a PMC IPC command.
        //
        If(CondRefOf(SCLK)) {
          SPCO(SCLK, 0)
        }
      
        // Power OFF for Slot
        If(CondRefOf(PWRG)) {
          // If WAKP has not been defined we can safely disable power.
          // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
          // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
          If(CondRefOf (WAKP)) {
            If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
              \PIN.OFF(PWRG)
            }
          } Else {
            \PIN.OFF(PWRG)
          }
        }
      
        // enable WAKE
        If(CondRefOf (WAKG)) {
          If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
            \_SB.SHPO(WAKG, 0)
          }
        }
      }
      
      Method(_PR0) {
        Return(Package(){PXP})
      }
      
      Method(_PR3) {
        Return(Package(){PXP})
      }

      Scope(\_SB.PC00.RP17.PXSX) {
        Name (SD3E, 1)
        /** @file
          ACPI RTD3 SSDT table functions for M.2 SSD support
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2017 - 2018 Intel Corporation.
        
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
        
        //
        // This code should be included in the scope of the PCIe root port that is connected to the M.2 slot
        //
          External(SLTS)
          External(PAHC, MethodObj) // Checks if the connected device is AHCI drive
          External(PNVM, MethodObj) // Checks if the connected device is NVME drive
        
          Name(_S0W,0x04)
        
          //
          // PCIe D3Cold support hacks ACPI specification in order to work around bug in Windows PCIe driver.
          // For storage we want to return power resources from root port's _PR0 so that we won't get unexpected D3Cold entry.
          //
          If(LEqual(SLTS,1)){
            Method(_PR0, Zero, NotSerialized, 0, PkgObj){
              Return(^^_PR0())
            }
            Method(_PR3, Zero, NotSerialized, 0, PkgObj){
              Return(^^_PR0())
            }
          }
        
          Method(_PS0,0,Serialized){
          }
        
          Method(_PS3,0,Serialized){
          }
        
          If (CondRefOf(SD3E)) {
            If (LEqual (SD3E, 1)) {
              Name (_DSD,
                Package () {
                  ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
                  // Enable D3 Support for NVMe Storage
                  Package () {
                    Package (2) {"StorageD3Enable",1},  // 1 - Enable; 0 - Disable
                  }
                }
              )
            }
          }
        
          Device(MINI){
            Method(_STA,0,Serialized){
              If(PAHC()){
                Return(0x0F)
              }Else {
                Return(0x00)
              }
            }
        
            //
            // Declare MINI device as a SATA drive connected to the port 0 of the SATA controller
            //
            Name(_ADR,0x0000FFFF)
            Name(_S0W,0x04)
        
            Method(_PS0,0,Serialized){
            }
        
            Method(_PS3,0,Serialized){
            }
        
            //
            // PCIe D3Cold support hacks ACPI specification in order to work around bug in Windows PCIe driver.
            // For storage we want to return power resources from root port's _PR0 so that we won't get unexpected D3Cold entry.
            //
            If(PAHC()){
              Method(_PR0, Zero, NotSerialized, 0, PkgObj){
                Return(^^^_PR0())
              }
              Method(_PR3, Zero, NotSerialized, 0, PkgObj){
                Return(^^^_PR0())
              }
            }
          }
        

      }
    }

    ///
    /// CPU PCIE RTD3 - CPU PCIE SLOT 1 [B0.D6.F0]
    ///
    Scope(\_SB.PC00.PEG0) {
      If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        Name(RSTG, Package() {0, 0})
        Store(P0RE, Index(RSTG, 0))
        Store(P0RP, Index(RSTG, 1))
        Name(PWRG, Package() {0, 0})
        Store(P0PE, Index(PWRG, 0))
        Store(P0PP, Index(PWRG, 1))
        Name(WAKG, 0)
        Store(P0WP, WAKG)
        Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
//-        Name(SCLK, 3)	//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby-
        /** @file
          ACPI RTD3 SSDT table for CPU PCIe(DEKEL PHY)
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2018 - 2020 Intel Corporation.
        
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
        
        /// @details
        /// Code in this file uses following variables:
        /// SCLK: ICC Clock number - optional
        /// WAKG: WAKE GPIO pad - optional
        /// Below objects should be defined according to the format described in PinDriverLib.asl
        /// RSTG: reset pin definition - mandatory
        /// PWRG: power GPIO pad - optional
        /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
        /// @defgroup pcie_scope PCIe Root Port Scope **/
        
        //
        // AcpiPinDriverLib imports(from DSDT in platform)
        //
        External(\PIN.STA, MethodObj)
        External(\PIN.ON, MethodObj)
        External(\PIN.OFF, MethodObj)
        //
        // GpioLib imports(DSDT)
        //
        External(\_SB.SHPO, MethodObj)
        
        //
        // External decalarations for optional objects.
        // Defined by board specific code.
        //
        External(WAKG)
        External(PWRG)
        External(SCLK)
        External(WAKP)
        
        Name(LNRD, 0) // Delay before PERST# assertion in us
        
        //
        // Update PERST# assertion delay.
        // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
        // Arg0 - New delay value in microseconds. Max is 10ms
        //
        // @return Last sucessfully negotiated value in us. 0 if no such value exists.
        //
        Method(UPRD, 1, Serialized) {
          If(LLessEqual(Arg0, 10000)) {
            // If the value does not exceed the limit
            // Update last negotiated value and calculate the value in ms.
            Store(Arg0, LNRD)
          }
          Return(LNRD)
        }
        
        // WAKE enable on PCIe device.
        Name(WKEN, 0)
        
        Name(_S0W, 4)
        
        Method(_DSW, 3)
        {
        /// This method is used to enable/disable wake from PCIe (WKEN)
          If(Arg1)
          { /// If entering Sx, need to disable WAKE# from generating runtime PME
            Store(0, WKEN)
          } Else {  /// If Staying in S0
            If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
            { ///- Set PME
              Store(1, WKEN)
            } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
              Store(0, WKEN)
            }
          }
        
        /** @defgroup pcie_dsw PCIE _DSW **/
        } // End _DSW
        
        //
        // PCIe slot power resource definition
        //
        PowerResource(PXP, 0, 0) {
          Method(_STA, 0) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return(0)
            }
            Return(PSTA())
          }
        
          Method(_ON) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Turn on slot power
            //
            PON()
        
            //
            // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
            //
            L23D()
          }
        
          Method(_OFF) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Trigger L2/L3 ready entry flow in rootport
            //
            DL23()
        
            //
            // Turn off slot power
            //
            POFF()
          }
        }
        
        // Returns the status of PCIe slot core power
        Method(PSTA, 0) {
          //
          // RESET# assertion is mandatory for PCIe RTD3
          // So if RESET# is asserted the whole slot is off
          //
          If(\PIN.STA(RSTG)) {
            Return(0)
          } Else {
            Return (1)
          }
        }
        
        // Turn on power to PCIe Slot
        // Since this method is also used by the remapped devices to turn on power to the slot
        // this method should not make any access to the PCie config space.
        Method(PON) {
        
          // Turn ON Power for PCIe Slot
          If(CondRefOf(PWRG)) {
            \PIN.ON(PWRG)
            Sleep(PEP0)
          }
        
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 1)
          }
        
          // De-Assert Reset Pin
          \PIN.OFF(RSTG)
        }
        
        // Turn off power to PCIe Slot
        // Since this method is also used by the remapped devices to turn off power to the slot
        // this method should not make any access to the PCIe config space.
        Method(POFF) {
        
          // Assert Reset Pin after the delay passed from the bus driver
          // Reset pin is mandatory for correct PCIe RTD3 flow
          Divide(LNRD, 1000, Local0, Local1)
          Sleep(Local1)
          \PIN.ON(RSTG)
        
          //
          // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
          // This is done through sending a PMC IPC command.
          //
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 0)
          }
        
          // Power OFF for Slot
          If(CondRefOf(PWRG)) {
            // If WAKP has not been defined we can safely disable power.
            // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
            // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
            If(CondRefOf (WAKP)) {
              If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
                \PIN.OFF(PWRG)
              }
            } Else {
              \PIN.OFF(PWRG)
            }
          }
        
          // enable WAKE
          If(CondRefOf (WAKG)) {
            If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
              \_SB.SHPO(WAKG, 0)
            }
          }
        }
        
        Method(_PR0) {
          Return(Package(){PXP})
        }
        
        Method(_PR3) {
          Return(Package(){PXP})
        }


        Scope(\_SB.PC00.PEG0.PEGP) {
          ///
          /// If AHCI/NVMe drive connected to GEN4 PCIe controller, change GPIO configuration for it
          ///
          If(LEqual(\SLTS,1)) {
            Store(SD2R, Index(RSTG, 0))
            Store(SDR1, Index(RSTG, 1))
            Store(SD2P, Index(PWRG, 0))
            Store(SDP1, Index(PWRG, 1))
            Store(0, WAKG)
          }
          Name (SD3E, 0)
          /** @file
            ACPI RTD3 SSDT table functions for M.2 SSD support
          
          @copyright
            INTEL CONFIDENTIAL
            Copyright 2017 - 2018 Intel Corporation.
          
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
          
          //
          // This code should be included in the scope of the PCIe root port that is connected to the M.2 slot
          //
            External(SLTS)
            External(PAHC, MethodObj) // Checks if the connected device is AHCI drive
            External(PNVM, MethodObj) // Checks if the connected device is NVME drive
          
            Name(_S0W,0x04)
          
            //
            // PCIe D3Cold support hacks ACPI specification in order to work around bug in Windows PCIe driver.
            // For storage we want to return power resources from root port's _PR0 so that we won't get unexpected D3Cold entry.
            //
            If(LEqual(SLTS,1)){
              Method(_PR0, Zero, NotSerialized, 0, PkgObj){
                Return(^^_PR0())
              }
              Method(_PR3, Zero, NotSerialized, 0, PkgObj){
                Return(^^_PR0())
              }
            }
          
            Method(_PS0,0,Serialized){
            }
          
            Method(_PS3,0,Serialized){
            }
          
            If (CondRefOf(SD3E)) {
              If (LEqual (SD3E, 1)) {
                Name (_DSD,
                  Package () {
                    ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
                    // Enable D3 Support for NVMe Storage
                    Package () {
                      Package (2) {"StorageD3Enable",1},  // 1 - Enable; 0 - Disable
                    }
                  }
                )
              }
            }
          
            Device(MINI){
              Method(_STA,0,Serialized){
                If(PAHC()){
                  Return(0x0F)
                }Else {
                  Return(0x00)
                }
              }
          
              //
              // Declare MINI device as a SATA drive connected to the port 0 of the SATA controller
              //
              Name(_ADR,0x0000FFFF)
              Name(_S0W,0x04)
          
              Method(_PS0,0,Serialized){
              }
          
              Method(_PS3,0,Serialized){
              }
          
              //
              // PCIe D3Cold support hacks ACPI specification in order to work around bug in Windows PCIe driver.
              // For storage we want to return power resources from root port's _PR0 so that we won't get unexpected D3Cold entry.
              //
              If(PAHC()){
                Method(_PR0, Zero, NotSerialized, 0, PkgObj){
                  Return(^^^_PR0())
                }
                Method(_PR3, Zero, NotSerialized, 0, PkgObj){
                  Return(^^^_PR0())
                }
              }
            }
          

        }
      }
    }

//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby >>*
//EIP572188 [USI][Lenovo-AIO][M90a-2] 05A BIOS + GPU Card has hang issue and cannot run AMDPX>>*
    ///
    /// CPU PCIE RTD3 - CPU PCIE SLOT 2 [B0.D1.F0]
    ///
    Scope(\_SB.PC00.PEG1) {
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        Method (PPRW, 0) { Return (GPRW (GGPE (WAKG), 4))}
      }
      Name(RSTG, Package() {0, 0})
      Store(P1RE, Index(RSTG, 0))
      Store(P1RP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(P1PE, Index(PWRG, 0))
      Store(P1PP, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P1WP, WAKG)
      Name(WAKP, 0)
      Name(SCLK, 0)
      Name(PSPL, 3300)
      Method(BCPR, 1, Serialized) {\PCPA(2, Arg0)}
      /** @file
        Methods for PCIe auxilary power budgeting support.
        Include it in the PCIe root port scope that supports aux. power budgeting
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2020 Intel Corporation.
      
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
      
      Name(CURP, 0) // Currently used auxilary power on this PCIe slot.
      
      //
      // To use this code define in the platform specific file following names
      // RAPC - Platform wide power budgeting. Located in the "\" scope.
      // PSPL - PCIe slot auxilary power limit. Located in the PCIe root port scope.
      // BCPR - Block core power removal on the slot. Located in the PCIe root port scope.
      //
      
      //
      // Auxilary power allocation method.
      // Arg0 - New power to be allocated
      //
      // @return 0 - power allocation failed, 1 - power allocation succeded
      //
      Method(PALC, 1, Serialized) {
        If(LGreater(Arg0, PSPL)) {
          Return(0)
        } Else {
           If(LGreater(Arg0, CURP)) {
            //
            // If the power request is greater then what we are using right now
            // then determine how much more power we have to reserve and try to resrve it.
            //
            Subtract(Arg0, CURP, Local0)
            If(RAPC(1, Local0)) {
              //
              // If the power request has been accepted then update currently used power
              // and return success to the driver.
              //
              Store(Arg0, CURP)
              Return(1)
            } Else {
              Return(0)
            }
          } Else {
            //
            // If the power request is lower or equal then what we are using right now
            // simply obtain the difference and release the power to the platform.
            //
            Subtract(CURP, Arg0, Local0)
            RAPC(0, Local0) // We don't care about the status since it is release
            Return(1)
          }
        }
      }
      
      //
      // PCIe auxilary power budget initialization.
      // This method will be called from reference code during _INI
      // method execution for the root port.
      //
      Method(PINI, 0, Serialized) {
        //
        // At init time allocate PCIe CEM form factor defined auxilary power for the slot
        // which is 1238mW.
        //
        If(PALC(1238)) {
          BCPR(0)
        } Else {
          BCPR(1)
        }
      }
      
      //
      // PCIe power budget allocation.
      // This method will be called from reference code
      // during PCIe _DSM function 10 evaluation.
      // On each call to this method the current power used by the slot
      // will be updated to reflect last successfully negotiated value.
      //
      // Arg0 - New requested auxilary power from the driver in mW.
      //
      // @return Alocation status as defined by PCIe _DSM function index 11
      //
      Method(PPBA, 1, Serialized) {
        //
        // Value of 0x80000000 signifies that bus driver wants to block core power
        // removal for entire PCI hierarchy connected to this root port.
        //
        If(LEqual(Arg0, 0x80000000)) {
          BCPR(1)
          Return(2)
        } Else {
          If(PALC(Arg0)) {
            BCPR(0)
            Return(1)
          } Else {
            BCPR(1)
            Return(0)
          }
        }
      }
      


      if (PG1E == 1) {
        /** @file
          ACPI RTD3 SSDT table for CPU PCIe(DEKEL PHY)
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2018 - 2020 Intel Corporation.
        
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
        
        /// @details
        /// Code in this file uses following variables:
        /// SCLK: ICC Clock number - optional
        /// WAKG: WAKE GPIO pad - optional
        /// Below objects should be defined according to the format described in PinDriverLib.asl
        /// RSTG: reset pin definition - mandatory
        /// PWRG: power GPIO pad - optional
        /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
        /// @defgroup pcie_scope PCIe Root Port Scope **/
        
        //
        // AcpiPinDriverLib imports(from DSDT in platform)
        //
        External(\PIN.STA, MethodObj)
        External(\PIN.ON, MethodObj)
        External(\PIN.OFF, MethodObj)
        //
        // GpioLib imports(DSDT)
        //
        External(\_SB.SHPO, MethodObj)
        
        //
        // External decalarations for optional objects.
        // Defined by board specific code.
        //
        External(WAKG)
        External(PWRG)
        External(SCLK)
        External(WAKP)
        
        Name(LNRD, 0) // Delay before PERST# assertion in us
        
        //
        // Update PERST# assertion delay.
        // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
        // Arg0 - New delay value in microseconds. Max is 10ms
        //
        // @return Last sucessfully negotiated value in us. 0 if no such value exists.
        //
        Method(UPRD, 1, Serialized) {
          If(LLessEqual(Arg0, 10000)) {
            // If the value does not exceed the limit
            // Update last negotiated value and calculate the value in ms.
            Store(Arg0, LNRD)
          }
          Return(LNRD)
        }
        
        // WAKE enable on PCIe device.
        Name(WKEN, 0)
        
        Name(_S0W, 4)
        
        Method(_DSW, 3)
        {
        /// This method is used to enable/disable wake from PCIe (WKEN)
          If(Arg1)
          { /// If entering Sx, need to disable WAKE# from generating runtime PME
            Store(0, WKEN)
          } Else {  /// If Staying in S0
            If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
            { ///- Set PME
              Store(1, WKEN)
            } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
              Store(0, WKEN)
            }
          }
        
        /** @defgroup pcie_dsw PCIE _DSW **/
        } // End _DSW
        
        //
        // PCIe slot power resource definition
        //
        PowerResource(PXP, 0, 0) {
          Method(_STA, 0) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return(0)
            }
            Return(PSTA())
          }
        
          Method(_ON) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Turn on slot power
            //
            PON()
        
            //
            // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
            //
            L23D()
          }
        
          Method(_OFF) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Trigger L2/L3 ready entry flow in rootport
            //
            DL23()
        
            //
            // Turn off slot power
            //
            POFF()
          }
        }
        
        // Returns the status of PCIe slot core power
        Method(PSTA, 0) {
          //
          // RESET# assertion is mandatory for PCIe RTD3
          // So if RESET# is asserted the whole slot is off
          //
          If(\PIN.STA(RSTG)) {
            Return(0)
          } Else {
            Return (1)
          }
        }
        
        // Turn on power to PCIe Slot
        // Since this method is also used by the remapped devices to turn on power to the slot
        // this method should not make any access to the PCie config space.
        Method(PON) {
        
          // Turn ON Power for PCIe Slot
          If(CondRefOf(PWRG)) {
            \PIN.ON(PWRG)
            Sleep(PEP0)
          }
        
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 1)
          }
        
          // De-Assert Reset Pin
          \PIN.OFF(RSTG)
        }
        
        // Turn off power to PCIe Slot
        // Since this method is also used by the remapped devices to turn off power to the slot
        // this method should not make any access to the PCIe config space.
        Method(POFF) {
        
          // Assert Reset Pin after the delay passed from the bus driver
          // Reset pin is mandatory for correct PCIe RTD3 flow
          Divide(LNRD, 1000, Local0, Local1)
          Sleep(Local1)
          \PIN.ON(RSTG)
        
          //
          // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
          // This is done through sending a PMC IPC command.
          //
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 0)
          }
        
          // Power OFF for Slot
          If(CondRefOf(PWRG)) {
            // If WAKP has not been defined we can safely disable power.
            // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
            // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
            If(CondRefOf (WAKP)) {
              If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
                \PIN.OFF(PWRG)
              }
            } Else {
              \PIN.OFF(PWRG)
            }
          }
        
          // enable WAKE
          If(CondRefOf (WAKG)) {
            If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
              \_SB.SHPO(WAKG, 0)
            }
          }
        }
        
        Method(_PR0) {
          Return(Package(){PXP})
        }
        
        Method(_PR3) {
          Return(Package(){PXP})
        }

      } else {
      }
    }
//EIP572188 [USI][Lenovo-AIO][M90a-2] 05A BIOS + GPU Card has hang issue and cannot run AMDPX<<*
//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby <<*
    ///
    /// CPU PCIE RTD3 - CPU PCIE SLOT 3 [B0.D1.F1]
    ///
    Scope(\_SB.PC00.PEG2) {
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        Method (PPRW, 0) { Return (GPRW (GGPE (WAKG), 4))}
      }
      Name(RSTG, Package() {0, 0})
      Store(P2RE, Index(RSTG, 0))
      Store(P2RP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(P2PE, Index(PWRG, 0))
      Store(P2PP, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P2WP, WAKG)
      Name(WAKP, 0)
      Name(SCLK, 4) //EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby*
      if (PG2E == 1) {
        /** @file
          ACPI RTD3 SSDT table for CPU PCIe(DEKEL PHY)
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2018 - 2020 Intel Corporation.
        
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
        
        /// @details
        /// Code in this file uses following variables:
        /// SCLK: ICC Clock number - optional
        /// WAKG: WAKE GPIO pad - optional
        /// Below objects should be defined according to the format described in PinDriverLib.asl
        /// RSTG: reset pin definition - mandatory
        /// PWRG: power GPIO pad - optional
        /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
        /// @defgroup pcie_scope PCIe Root Port Scope **/
        
        //
        // AcpiPinDriverLib imports(from DSDT in platform)
        //
        External(\PIN.STA, MethodObj)
        External(\PIN.ON, MethodObj)
        External(\PIN.OFF, MethodObj)
        //
        // GpioLib imports(DSDT)
        //
        External(\_SB.SHPO, MethodObj)
        
        //
        // External decalarations for optional objects.
        // Defined by board specific code.
        //
        External(WAKG)
        External(PWRG)
        External(SCLK)
        External(WAKP)
        
        Name(LNRD, 0) // Delay before PERST# assertion in us
        
        //
        // Update PERST# assertion delay.
        // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
        // Arg0 - New delay value in microseconds. Max is 10ms
        //
        // @return Last sucessfully negotiated value in us. 0 if no such value exists.
        //
        Method(UPRD, 1, Serialized) {
          If(LLessEqual(Arg0, 10000)) {
            // If the value does not exceed the limit
            // Update last negotiated value and calculate the value in ms.
            Store(Arg0, LNRD)
          }
          Return(LNRD)
        }
        
        // WAKE enable on PCIe device.
        Name(WKEN, 0)
        
        Name(_S0W, 4)
        
        Method(_DSW, 3)
        {
        /// This method is used to enable/disable wake from PCIe (WKEN)
          If(Arg1)
          { /// If entering Sx, need to disable WAKE# from generating runtime PME
            Store(0, WKEN)
          } Else {  /// If Staying in S0
            If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
            { ///- Set PME
              Store(1, WKEN)
            } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
              Store(0, WKEN)
            }
          }
        
        /** @defgroup pcie_dsw PCIE _DSW **/
        } // End _DSW
        
        //
        // PCIe slot power resource definition
        //
        PowerResource(PXP, 0, 0) {
          Method(_STA, 0) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return(0)
            }
            Return(PSTA())
          }
        
          Method(_ON) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Turn on slot power
            //
            PON()
        
            //
            // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
            //
            L23D()
          }
        
          Method(_OFF) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Trigger L2/L3 ready entry flow in rootport
            //
            DL23()
        
            //
            // Turn off slot power
            //
            POFF()
          }
        }
        
        // Returns the status of PCIe slot core power
        Method(PSTA, 0) {
          //
          // RESET# assertion is mandatory for PCIe RTD3
          // So if RESET# is asserted the whole slot is off
          //
          If(\PIN.STA(RSTG)) {
            Return(0)
          } Else {
            Return (1)
          }
        }
        
        // Turn on power to PCIe Slot
        // Since this method is also used by the remapped devices to turn on power to the slot
        // this method should not make any access to the PCie config space.
        Method(PON) {
        
          // Turn ON Power for PCIe Slot
          If(CondRefOf(PWRG)) {
            \PIN.ON(PWRG)
            Sleep(PEP0)
          }
        
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 1)
          }
        
          // De-Assert Reset Pin
          \PIN.OFF(RSTG)
        }
        
        // Turn off power to PCIe Slot
        // Since this method is also used by the remapped devices to turn off power to the slot
        // this method should not make any access to the PCIe config space.
        Method(POFF) {
        
          // Assert Reset Pin after the delay passed from the bus driver
          // Reset pin is mandatory for correct PCIe RTD3 flow
          Divide(LNRD, 1000, Local0, Local1)
          Sleep(Local1)
          \PIN.ON(RSTG)
        
          //
          // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
          // This is done through sending a PMC IPC command.
          //
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 0)
          }
        
          // Power OFF for Slot
          If(CondRefOf(PWRG)) {
            // If WAKP has not been defined we can safely disable power.
            // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
            // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
            If(CondRefOf (WAKP)) {
              If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
                \PIN.OFF(PWRG)
              }
            } Else {
              \PIN.OFF(PWRG)
            }
          }
        
          // enable WAKE
          If(CondRefOf (WAKG)) {
            If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
              \_SB.SHPO(WAKG, 0)
            }
          }
        }
        
        Method(_PR0) {
          Return(Package(){PXP})
        }
        
        Method(_PR3) {
          Return(Package(){PXP})
        }

      } else {
      }
    }

    ///
    /// CPU PCIE RTD3 - CPU PCIE SLOT 4 [B0.D1.F2]
    ///
    Scope(\_SB.PC00.PEG3) {
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        Method (PPRW, 0) { Return (GPRW (GGPE (WAKG), 4))}
      }
      Name(RSTG, Package() {0, 0})
      Store(P3RE, Index(RSTG, 0))
      Store(P3RP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(P3PE, Index(PWRG, 0))
      Store(P3PP, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P3WP, WAKG)
      Name(WAKP, 0)
//-      Name(SCLK, 0) //EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby-
      if (PG3E == 1) {
        /** @file
          ACPI RTD3 SSDT table for CPU PCIe(DEKEL PHY)
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2018 - 2020 Intel Corporation.
        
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
        
        /// @details
        /// Code in this file uses following variables:
        /// SCLK: ICC Clock number - optional
        /// WAKG: WAKE GPIO pad - optional
        /// Below objects should be defined according to the format described in PinDriverLib.asl
        /// RSTG: reset pin definition - mandatory
        /// PWRG: power GPIO pad - optional
        /// WAKP: Flag to indicate that power gating must not be performed if WAKE is enabled - optional
        /// @defgroup pcie_scope PCIe Root Port Scope **/
        
        //
        // AcpiPinDriverLib imports(from DSDT in platform)
        //
        External(\PIN.STA, MethodObj)
        External(\PIN.ON, MethodObj)
        External(\PIN.OFF, MethodObj)
        //
        // GpioLib imports(DSDT)
        //
        External(\_SB.SHPO, MethodObj)
        
        //
        // External decalarations for optional objects.
        // Defined by board specific code.
        //
        External(WAKG)
        External(PWRG)
        External(SCLK)
        External(WAKP)
        
        Name(LNRD, 0) // Delay before PERST# assertion in us
        
        //
        // Update PERST# assertion delay.
        // This function will be called from reference code during PCIe _DSM function index 11 evaluation.
        // Arg0 - New delay value in microseconds. Max is 10ms
        //
        // @return Last sucessfully negotiated value in us. 0 if no such value exists.
        //
        Method(UPRD, 1, Serialized) {
          If(LLessEqual(Arg0, 10000)) {
            // If the value does not exceed the limit
            // Update last negotiated value and calculate the value in ms.
            Store(Arg0, LNRD)
          }
          Return(LNRD)
        }
        
        // WAKE enable on PCIe device.
        Name(WKEN, 0)
        
        Name(_S0W, 4)
        
        Method(_DSW, 3)
        {
        /// This method is used to enable/disable wake from PCIe (WKEN)
          If(Arg1)
          { /// If entering Sx, need to disable WAKE# from generating runtime PME
            Store(0, WKEN)
          } Else {  /// If Staying in S0
            If(LAnd(Arg0, Arg2)) ///- Check if Exiting D0 and arming for wake
            { ///- Set PME
              Store(1, WKEN)
            } Else { ///- Disable runtime PME, either because staying in D0 or disabling wake
              Store(0, WKEN)
            }
          }
        
        /** @defgroup pcie_dsw PCIE _DSW **/
        } // End _DSW
        
        //
        // PCIe slot power resource definition
        //
        PowerResource(PXP, 0, 0) {
          Method(_STA, 0) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return(0)
            }
            Return(PSTA())
          }
        
          Method(_ON) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Turn on slot power
            //
            PON()
        
            //
            // Trigger L2/L3 ready exit flow in rootport - transition link to Detect
            //
            L23D()
          }
        
          Method(_OFF) {
            If (LEqual (VDID, 0xFFFFFFFF)) {
              Return()
            }
        
            //
            // Trigger L2/L3 ready entry flow in rootport
            //
            DL23()
        
            //
            // Turn off slot power
            //
            POFF()
          }
        }
        
        // Returns the status of PCIe slot core power
        Method(PSTA, 0) {
          //
          // RESET# assertion is mandatory for PCIe RTD3
          // So if RESET# is asserted the whole slot is off
          //
          If(\PIN.STA(RSTG)) {
            Return(0)
          } Else {
            Return (1)
          }
        }
        
        // Turn on power to PCIe Slot
        // Since this method is also used by the remapped devices to turn on power to the slot
        // this method should not make any access to the PCie config space.
        Method(PON) {
        
          // Turn ON Power for PCIe Slot
          If(CondRefOf(PWRG)) {
            \PIN.ON(PWRG)
            Sleep(PEP0)
          }
        
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 1)
          }
        
          // De-Assert Reset Pin
          \PIN.OFF(RSTG)
        }
        
        // Turn off power to PCIe Slot
        // Since this method is also used by the remapped devices to turn off power to the slot
        // this method should not make any access to the PCIe config space.
        Method(POFF) {
        
          // Assert Reset Pin after the delay passed from the bus driver
          // Reset pin is mandatory for correct PCIe RTD3 flow
          Divide(LNRD, 1000, Local0, Local1)
          Sleep(Local1)
          \PIN.ON(RSTG)
        
          //
          // On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
          // This is done through sending a PMC IPC command.
          //
          If(CondRefOf(SCLK)) {
            SPCO(SCLK, 0)
          }
        
          // Power OFF for Slot
          If(CondRefOf(PWRG)) {
            // If WAKP has not been defined we can safely disable power.
            // If WAKP is defined this slot does not supply device with auxilary power and we have to keep primary power
            // to allow for WAKE. If WAKP is not equal to 0 and WKEN has been enabled do not disable the power.
            If(CondRefOf (WAKP)) {
              If(LOr(LEqual(WAKP, 0), LNot(WKEN))) {
                \PIN.OFF(PWRG)
              }
            } Else {
              \PIN.OFF(PWRG)
            }
          }
        
          // enable WAKE
          If(CondRefOf (WAKG)) {
            If(LAnd(LNotEqual(WAKG, 0), WKEN)) {
              \_SB.SHPO(WAKG, 0)
            }
          }
        }
        
        Method(_PR0) {
          Return(Package(){PXP})
        }
        
        Method(_PR3) {
          Return(Package(){PXP})
        }

      } else {
      }
    }
// PCIe root ports - END

//
// SATA - START
//
  Scope(\_SB.PC00.SAT0) {
    Scope(PRT0) {
      Name(_S0W, 4)
      Method(SPON) {
        \STMC(0, 1)
      }
      Method(SPOF) {
        \STMC(0, 0)
      }
      //
      // Check with PRES method if SATA port is present
      // and if OS will be able to enumerate it. We can't return
      // PowerResources for devices that won't be enumerated since
      // Windows won't turn off power resources for such devices.
      //
      External(PRES, MethodObj)
      If (PRES()) {
        Method(_PR0) {Return(Package() {SPR0})}
        Method(_PR3) {Return(Package() {SPR0})}
      }
      //
      // Note: SATA PRT4 on RKL-S is conencted to M.2 slot
      // and will be powered up from the auxilary power supply during
      // PS_ON so it does not depend on ATX power resource.
      //
      PowerResource(SPR0, 0, 0) {
        Method(_STA) {Return(\STMS(0))}
        Method(_ON) {\STMC(0, 1)}
        Method(_OFF) {\STMC(0, 0)}
      }
    }

    Scope(PRT1) {
      Name(_S0W, 4)
      Method(SPON) {
        \STMC(1, 1)
      }
      Method(SPOF) {
        \STMC(1, 0)
      }
      //
      // Check with PRES method if SATA port is present
      // and if OS will be able to enumerate it. We can't return
      // PowerResources for devices that won't be enumerated since
      // Windows won't turn off power resources for such devices.
      //
      External(PRES, MethodObj)
      If (PRES()) {
        Method(_PR0) {Return(Package() {SPR1})}
        Method(_PR3) {Return(Package() {SPR1})}
      }
      PowerResource(SPR1, 0, 0) {
        Method(_STA) {Return(\STMS(1))}
        Method(_ON) {\STMC(1, 1)}
        Method(_OFF) {\STMC(1, 0)}
      }
    }

    Scope(PRT2) {
      Name(_S0W, 4)
      Method(SPON) {
        \STMC(2, 1)
      }
      Method(SPOF) {
        \STMC(2, 0)
      }
      //
      // Check with PRES method if SATA port is present
      // and if OS will be able to enumerate it. We can't return
      // PowerResources for devices that won't be enumerated since
      // Windows won't turn off power resources for such devices.
      //
      External(PRES, MethodObj)
      If (PRES()) {
        Method(_PR0) {Return(Package() {SPR2})}
        Method(_PR3) {Return(Package() {SPR2})}
      }
      PowerResource(SPR2, 0, 0) {
        Method(_STA) {Return(\STMS(2))}
        Method(_ON) {\STMC(2, 1)}
        Method(_OFF) {\STMC(2, 0)}
      }
    }

    Scope(PRT3) {
      Name(_S0W, 4)
      Method(SPON) {
        \STMC(3, 1)
      }
      Method(SPOF) {
        \STMC(3, 0)
      }
      //
      // Check with PRES method if SATA port is present
      // and if OS will be able to enumerate it. We can't return
      // PowerResources for devices that won't be enumerated since
      // Windows won't turn off power resources for such devices.
      //
      External(PRES, MethodObj)
      If (PRES()) {
        Method(_PR0) {Return(Package() {SPR3})}
        Method(_PR3) {Return(Package() {SPR3})}
      }
      PowerResource(SPR3, 0, 0) {
        Method(_STA) {Return(\STMS(3))}
        Method(_ON) {\STMC(3, 1)}
        Method(_OFF) {\STMC(3, 0)}
      }
    }

    Scope(PRT5) {
      Name(_S0W, 4)
      Method(SPON) {
        \STMC(5, 1)
      }
      Method(SPOF) {
        \STMC(5, 0)
      }
      //
      // Check with PRES method if SATA port is present
      // and if OS will be able to enumerate it. We can't return
      // PowerResources for devices that won't be enumerated since
      // Windows won't turn off power resources for such devices.
      //
      External(PRES, MethodObj)
      If (PRES()) {
        Method(_PR0) {Return(Package() {SPR5})}
        Method(_PR3) {Return(Package() {SPR5})}
      }
      PowerResource(SPR5, 0, 0) {
        Method(_STA) {Return(\STMS(5))}
        Method(_ON) {\STMC(5, 1)}
        Method(_OFF) {\STMC(5, 0)}
      }
    }
    //Add RTD3 RST Remap support
    If(And(RCG1_RTD3_NVM1_ENABLED, RCG1)) {
      Scope(NVM1){
        /** @file
          ACPI RTD3 support for remapped drives
        
         @copyright
          INTEL CONFIDENTIAL
          Copyright 2017 Intel Corporation.
        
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
        // Power resource for NVMx (remapped) device.
        
        //
        // DSDT imports
        //
        External(IR3D, MethodObj)
        External(RPON, MethodObj)
        External(RPOF, MethodObj)
        External(_ADR, IntObj)
        
        Method(_S0W) {
         Return(4)
        }
        
        Name(_PR0, Package(){NVPR})
        Name(_PR3, Package(){NVPR})
        
        PowerResource(NVPR, 0, 0) { // Power Resource for remapped devices
          Name(_STA, 0x01)
        
          Method(_ON, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPON()
            Store(0x1, _STA);
          }
        
          Method(_OFF, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPOF()
            Store(0x0, _STA);
          }
        }
        

      }
    }

    If(And(RCG1_RTD3_NVM2_ENABLED, RCG1)) {
      Scope(NVM2){
        /** @file
          ACPI RTD3 support for remapped drives
        
         @copyright
          INTEL CONFIDENTIAL
          Copyright 2017 Intel Corporation.
        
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
        // Power resource for NVMx (remapped) device.
        
        //
        // DSDT imports
        //
        External(IR3D, MethodObj)
        External(RPON, MethodObj)
        External(RPOF, MethodObj)
        External(_ADR, IntObj)
        
        Method(_S0W) {
         Return(4)
        }
        
        Name(_PR0, Package(){NVPR})
        Name(_PR3, Package(){NVPR})
        
        PowerResource(NVPR, 0, 0) { // Power Resource for remapped devices
          Name(_STA, 0x01)
        
          Method(_ON, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPON()
            Store(0x1, _STA);
          }
        
          Method(_OFF, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPOF()
            Store(0x0, _STA);
          }
        }
        

      }
    }

    If(And(RCG1_RTD3_NVM3_ENABLED, RCG1)) {
      Scope(NVM3){
        /** @file
          ACPI RTD3 support for remapped drives
        
         @copyright
          INTEL CONFIDENTIAL
          Copyright 2017 Intel Corporation.
        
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
        // Power resource for NVMx (remapped) device.
        
        //
        // DSDT imports
        //
        External(IR3D, MethodObj)
        External(RPON, MethodObj)
        External(RPOF, MethodObj)
        External(_ADR, IntObj)
        
        Method(_S0W) {
         Return(4)
        }
        
        Name(_PR0, Package(){NVPR})
        Name(_PR3, Package(){NVPR})
        
        PowerResource(NVPR, 0, 0) { // Power Resource for remapped devices
          Name(_STA, 0x01)
        
          Method(_ON, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPON()
            Store(0x1, _STA);
          }
        
          Method(_OFF, 0) {
            //
            // If RAID support has been added check if RTD3 isn't blocked - IR3D method
            // If RTD3 is blocked return.
            //
            If (IR3D()) {
              Return()
            }
            RPOF()
            Store(0x0, _STA);
          }
        }
        

      }
    }
  }

//
// SATA - END
//
//
// USB - START
//

// Note:- The USB3/2 Type-A ports doesnt require D3 cold. Since these are user connectable
// ports and needs device insertion detection to enumerate the device with screen off.
// USB3 controller should attain Link down state which is supported as part of spec for USB3.
/** @file
  ACPI RTD3 Common Code for USB.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2018 Intel Corporation.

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

  //
  // Defining PSx methods for informing _psx method of XHCI.RHUB device
  // in PchXHCi.asl file that RTD3 is supported by platform or not. So depending
  // on these function it will Set/clear XHCI bit in MODPHY register. So don't
  // remove this functions.
  //
  Scope(\_SB.PC00.XHCI.RHUB){ //USB XHCI RHUB
    /// PS0X method is called by PS0 method in PchXHCi.asl
    Method(PS0X,0,Serialized)
    {
    }
    ///@defgroup XHCI_rhub_ps0x XHCI RHUB PS0X Method

    /// PS2X method is called by PS2 method in PchXHCIi.asl
    Method(PS2X,0,Serialized)
    {
    } // End of PS2 method
    ///@defgroup XHCI_rhub_ps2x XHCI RHUB PS2X Method

    /// PS3X method is called by _PS3 method in PchXHCi.asl
    Method(PS3X,0,Serialized)
    {
    } // End of PS3 method
    ///@defgroup XHCI_rhub_ps3x XHCI RHUB PS3X Method
  }


/** @file
  Intel ACPI sample code for Connectivity devices

 @copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2019 Intel Corporation.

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

@par Specification
**/

#include <Library/PchInfoLib.h>

External(\_SB.PC00.XHCI.RHUB.HS08, DeviceObj)
External(\_SB.PC00.XHCI.RHUB.HS10, DeviceObj)
External(\_SB.PC00.XHCI.RHUB.HS14, DeviceObj)
External(\_SB.PC00.CNIP, MethodObj)
External(PCHS)
External(CNVI)
External(CBTC)
External(\_SB.GBTR, MethodObj)
External(\_SB.BTRK, MethodObj)
//
// Report BT power resource if CNVi is present and BT interface is USB.
//
If (AND (\_SB.PC00.CNIP (), LEqual (CBTC, 1))) {
  If (LEqual (PCHS, PCH_LP)) {
    Scope(\_SB.PC00.XHCI.RHUB.HS10)
    {
      //
      // Power resource object for CNVi BT
      //
      PowerResource(BTPR, 0, 0)
      {
        Method(_STA, 0)
        {
          If(LEqual (\_SB.GBTR (), 1)) {
            Return (0x01)
          } Else {
            Return (0x00)
          }
        }
        Method(_ON, 0, Serialized)
        {
          \_SB.BTRK (0x01) // Turn on BT
        }
        Method(_OFF, 0, Serialized)
        {
          \_SB.BTRK (0x00) // Turn off BT
        }
      }
    } // Scope(\_SB.PC00.XHCI.RHUB.HS10)
  } ElseIf (LEqual (PCHS, PCH_H)) {
    Scope(\_SB.PC00.XHCI.RHUB.HS14)
    {
      //
      // Power resource object for CNVi BT
      //
      PowerResource(BTPR, 0, 0)
      {
        Method(_STA, 0)
        {
          If(LEqual (\_SB.GBTR (), 1)) {
            Return (0x01)
          } Else {
            Return (0x00)
          }
        }
        Method(_ON, 0, Serialized)
        {
          \_SB.BTRK (0x01) // Turn on BT
        }
        Method(_OFF, 0, Serialized)
        {
          \_SB.BTRK (0x00) // Turn off BT
        }
      }
    } // Scope(\_SB.PC00.XHCI.RHUB.HS14)
  } // If (LEqual(PCHS, PCHL))
} // If (AND (\_SB.PC00.CNIP (), LEqual (CBTC, 1)))


//
// Report BT device if CNVd is present
// RKL S M.2 Hybrid-E routing
//   USB:  HS14
//   PCIe: RP04
//
If (LOr (LAnd (\_SB.PC00.CNIP (), LEqual (CBTC, 1)), \_SB.PC00.RP04.PXSX.WIST ())) {
  Scope(\_SB.PC00.XHCI.RHUB.HS14) {
    If(\_SB.PC00.RP04.PXSX.WIST ()) {
      //
      // Power resource object for CNVd BT
      //
      PowerResource (DBTP, 0, 0)
      {
        Method(_STA, 0)
        {
          If(LEqual (\_SB.GBTR (), 1)) {
            Return (0x1)
          } Else {
            Return (0x0)
          }
        }
        Method(_ON, 0, Serialized) { // Turn on BT Core
          \_SB.BTRK (0x01)
        }
        Method(_OFF, 0, Serialized) { // Turn off BT Core
          \_SB.BTRK (0x00)
        }
      }
    }
    Name(_S0W, 2) // S0 Device Wake State
    Method (_PR0) { // Power Resource required to support D0
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
    Method (_PR2) { // Power Resource required to support D2
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
    Method (_PR3) { // Power Resource required to support D3
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
  } // Scope(\_SB.PC00.XHCI.RHUB.HS14)
}

//
// Report BT power resource if CNVd BT is UART.
//
If (LEqual (SDS9, 2)) { // Only required for CNVd BT over UART selection
  Scope (\_SB.PC00.UA00.BTH0) {
    Method(_PS0, 0, Serialized)
    {
      \_SB.BTRK (0x01) // Turn on BT
    }
    Method(_PS3, 0, Serialized)
    {
      \_SB.BTRK (0x00) // Turn off BT
    }
  }
}

External(XDCE)
//
// XDCI - start
//
  If(LEqual(XDCE,1)) {
    Scope(\_SB)
    {
      //
      // Dummy power resource for USB D3 cold support
      //
      PowerResource(USBC, 0, 0)
      {
        Method(_STA) { Return (0xF) }
        Method(_ON) {}
        Method(_OFF) {}
      }
    }

    Scope(\_SB.PC00.XDCI)
    {
      OperationRegion (GENR, SystemMemory, Add(And(XDCB, 0xFFFFFFFFFFFFFF00), 0x10F81C), 0x4)  //AON MMIO - 10F81C: APBFC_U3PMU_CFG5
      Field (GENR, WordAcc, NoLock, Preserve)
      {
            ,   2,
        CPME,   1,    //bit2 core_pme_en
        U3EN,   1,    //bit3 u3_pme_en
        U2EN,   1     //bit4 u2_pme_en
      }

      Method (_PS3, 0, NotSerialized)
      {
        Store (One, CPME)
        Store (One, U2EN)
        Store (One, U3EN)

        \_SB.CSD3(MODPHY_SPD_GATING_XDCI)
      }
      Method (_PS0, 0, NotSerialized)
      {
        Store (Zero, CPME)
        Store (Zero, U2EN)
        Store (Zero, U3EN)

        If(LEqual(DVID,0xFFFF)) {
          Return(Zero)
        }

        \_SB.CSD0(MODPHY_SPD_GATING_XDCI)
      }

      Method (_RMV, 0, NotSerialized)  // _RMV: Removal Status
      {
        Return (Zero)
      }

      Method (_PR3, 0, NotSerialized)  // _PR3: Power Resources for D3hot
      {
        Return (Package (0x01)
        {
          USBC // return dummy package
        })
      }
    } // Scope(\_SB.PC00.XDCI)
  } // XDCE
//
// XDCI - end
//

//
// USB - END
//

If (LNotEqual(GBES,0)) {
  Scope(\_SB.PC00.GLAN)
  {
    Method (_PS3, 0, NotSerialized)
    {
      \_SB.CSD3(MODPHY_SPD_GATING_GBE)
    }
    Method (_PS0, 0, NotSerialized)
    {
      If(LNot(GBED)){  // If GBE_FDIS_PMC == 0
        \_SB.CSD0(MODPHY_SPD_GATING_GBE)
      }
    }
  } // Scope(\_SB.PC00.GLAN)
}

//
// Human Interface Devices Start
//

//
    //
    // PCH I2C3 - TouchPanel Power control
    //
    Scope(\_SB.PC00.I2C3){
      /// PS0X Method, called by PS0 method in PchSerialIo.asl
      Method(PS0X,0,Serialized)
      {
      }
      /// PS3X Method, called by PS3 method in PchSerialIo.asl
      Method(PS3X,0,Serialized)
      {
      }
      /// \ref i2c3_pr_pxtc
      ///@defgroup i2c3_scope  I2C3 Scope
      PowerResource(PXTC, 0, 0){
        Method(_STA){
          Return(PSTA())
        }

        Method(_ON){
          PON()
        }

        Method(_OFF){
          POFF()
        }
      } // End PXTC
      /// Variable:
      Name(ONTM, 0) ///ONTM: 0 - Not in Speculative ON ; Non-Zero - elapsed time in Nanosecs after Physical ON
      Method(PSTA){
        If(LEqual(\_SB.GGOV(GPLP),1)) {
          Return(0x01)
        } Else {
          Return(0x00)
        }
      }
      Method(PON, 0) /// _ON Method \n Turn on
      {
        // De-Assert GPIO RST
        \_SB.SGOV(GPLR, PPLR)
        // drive pwr high
        \_SB.SGOV(GPLP, PPLP)
        // update ONTM
        Store(Timer(), ONTM)
        // enable int line
        \_SB.SGRA(GPLI, PPLI)
      }
      Method(POFF, 0)  /// _OFF method \n Turn off
      {
        // disable int line
        Xor(PPLI, 1, Local0)
        \_SB.SGRA(GPLI, Local0)
        // drive pwr low
        Xor(PPLP, 1, Local0)
        \_SB.SGOV(GPLP, Local0)
        // Assert GPIO RST
        Xor(PPLR, 1, Local0)
        \_SB.SGOV(GPLR, Local0)
        // update ONTM
        Store(Zero , ONTM)  ///- Clear ONTM
      }

      Scope(TPL1){
        Name (TD_P, Package(){\_SB.PC00.I2C3.PXTC})               // TD_P - Touch Device Power Package

        Alias(IC1D, TD_D)                                         // TD_D - Touch Device power on delay
        Alias(\_SB.PC00.I2C3.ONTM, TD_C)                          // TD_C - Touch Device I2C controller power on timestamp

        /** @file
          ACPI RTD3 I2C Touch Device SSDT table
        
        @copyright
          INTEL CONFIDENTIAL
          Copyright 2011 - 2016 Intel Corporation.
        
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
        
          /// Include Rtd3I2cTouchDev.asl under Touch Device scope for RTD3 support \n
          /// Input parameters: \n
          ///- TD_T - Touch Device type
          ///- TD_P - Touch Device Power Package
          ///- TD_D - Touch Device power on delay
          ///- TD_C - Touch Device I2C controller power on timestamp
        
          ///@addtogroup i2c1_touchdev_scope
        
          /// PS0X Method
          Method(PS0X,0,Serialized)
          {
        
            If(LEqual(TD_C,Zero))               /// Check if I2C controller is powered on
            {
              Return()
            }
        
            ///
            /// Make sure "D0 delay" (TD_D) delay is elapsed before returning _PS0 \n
            /// Variables:
            ///- Local0: Elapse time since the _ON method \n
            ///- VRRD: VR Rampup Delay \n
            ///- TD_D: Time required for device to be ready after power on \n
            ///- Local1 = TD_D + VRRD: Need to incorporate VRRD since the _ON method no longer has VR Rampup Delay \n
            ///- So only need sleep for (Local1 - Local0), the amount of time remaining since the _ON method \n
            ///
            Divide(Subtract(Timer(), TD_C), 10000, , Local0) /// Store Elapsed time in ms, ignore remainder \n
            Add(TD_D, VRRD, Local1)             /// Incorporate VR Rampup Delay \n
            If(LLess(Local0, Local1))           /// Do not sleep if already past the delay requirement (TD_D + VRRD) for Touch Device \n
            {
              ///- Else, delay for power ramp
              Sleep(Subtract(Local1, Local0))   ///- Sleep (TD_D + VRRD - time elapsed)
            }
        
          ///@defgroup i2c1_touchdev_ps0    I2C1 Touch Device _PS0 Method
          }
        
          Method(PS3X,0,Serialized)
          {
          ///@defgroup i2c1_touchdev_ps3        I2C1 Touch Device _PS3 Method
          }
        
          Method(_PR0, Zero, NotSerialized, 0, PkgObj)    /// _PR0 Method
          {
            If(LEqual(_STA(),0xF))              /// Check if Touch Device is enabled
            {
              Return(TD_P)                      ///- Return Device Specific Power Package (TD_P) if enabled
            } Else {
              Return(Package() {})              ///- Return NULL Power Package if disabled
            }
        
          ///@defgroup i2c1_touchdev_pr0        I2C1 Touch Device _PR0 Method
          }
        
          Method(_PR3, Zero, NotSerialized, 0, PkgObj)    /// _PR3 Method
          {
            If(LEqual(_STA(),0xF))              /// Check if Touch Device is enabled
            {
              Return(TD_P)                      ///- Return Device Specific Power Package (TD_P) if enabled
            } Else {
              Return(Package() {})              ///- Return NULL Power Package if disabled
            }
        
          ///@defgroup i2c1_touchdev_pr3        I2C1 Touch Device _PR3 Method
          }
        ///@defgroup i2c1_touchdev_scope        I2C1 Touch Device Common Library

        Method(_PS0) { PS0X() }
        Method(_PS3) { PS3X() }
      }// End Of Scope(TPL1)

    }//  Scope(\_SB.PC00.I2C3)

//
    //Power Resource for Audio Codec
    Scope(\_SB.PC00)
    {
      PowerResource(PAUD, 0, 0) {
        /// Namespace variable used:
        Name(PSTA, One) /// PSTA: Physical Power Status of Codec 0 - OFF; 1-ON
        Name(ONTM, Zero) /// ONTM: 0 - Not in Speculative ON ; Non-Zero - elapsed time in Nanosecs after Physical ON

        Name(_STA, One) /// _STA: PowerResource Logical Status 0 - OFF; 1-ON

        ///@defgroup pr_paud Power Resource for onboard Audio CODEC

        Method(_ON, 0){     /// _ON method \n
          Store(One, _STA)        ///- Set Logocal power state
          PUAM() ///- Call PUAM() to tansition Physical state to match current logical state
                    ///@addtogroup pr_paud
        } // End _ON

        Method(_OFF, 0){    /// _OFF method \n
          Store(Zero, _STA)    ///- Set the current power state
          PUAM() ///- Call PUAM() to tansition Physical state to match current logical state
        ///@addtogroup pr_paud
        } // End _OFF

        ///  PUAM - Power Resource User Absent Mode for onboard Audio CODEC
        ///  Arguments:
        ///
        ///  Uses:
        ///      _STA - Variable updated by Power Resource _ON/_OFF methods \n
        ///      \\UAMS - Variable updated by GUAM method to show User absent present \n
        ///      ONTM - Local variable to store ON time during Speculative ON \n
        /// ______________________________
        // |  Inputs      |   Outputs    |
        // ______________________________
        // | _STA | \UAMS | GPIO | ONTM |
        // ______________________________
        // |   1  |   0   | ON   |   !0 |
        // |   1  |   !0  | ON   |   !0 |
        // |   0  |   0   | ON   |   !0 |
        // |   0  |   !0  | OFF  |   0  |
        // ______________________________
                    /**
                    <table>
                    <tr> <th colspan="2"> Inputs <th colspan="2"> Output
                    <tr> <th>_STA <th> \\UAMS <th> GPIO <th>ONTM
                    <tr> <td>1 <td>0 <td>ON <td>!0
                    <tr> <td>1 <td>!0<td>ON <td>!0
                    <tr> <td>0 <td>0 <td>ON <td>!0
                    <tr> <td>0 <td>!0<td>OFF<td> 0
                    </table>
                    **/
        ///@addtogroup pr_paud_puam
        Method(PUAM, 0, Serialized)
        {
                // power rail = NOT there for ICL U
                // Note:- Audio Power enable need not be implemented by default and need rework if we need power control.
          If (LAnd(LEqual(^_STA, Zero), LNotEqual(\UAMS, Zero))) { ///New state = OFF Check if (_STA ==0 && \UAMS != 0) \n
          } Else { /// New state = ON (_STA=1) or (_STA=0 and \UAMS=0)
            /// Turn power on \n
            If(LNotEqual(^PSTA, One)) { ///- Skip below if Power Resource is already in ON
              Store(One, ^PSTA)  ///- >> Set PSTA to 1
              Store(Timer(), ^ONTM) ///- >> Start the timer for this PR
            }
          }
        ///@defgroup pr_paud_puam Power Resource User Absent Mode for onboard Audio CODEC
        } //PUAM
      } //PAUD
    } //Scope(\_SB.PC00)

//
// Check HDAS (HD-Audio) controller present
//
    If(LNotEqual(\_SB.PC00.HDAS.VDID, 0xFFFFFFFF)) {
      Scope(\_SB.PC00.HDAS) {
        Method(PS0X,0,Serialized)     /// Platform D0 Method for HD-A Controller
        {
          If(LEqual(\_SB.PC00.PAUD.ONTM, Zero)){    ///- Check if ONTM=0
            Return()
          }

          ///
          ///- Make sure "D0 delay" (AUDD) delay is elapsed before returning _PS0
          ///- Local0: Elapse time since the _ON method
          ///- VRRD: VR Rampup Delay
          ///- AUDD: Time required for device to be ready after power on
          ///- Local1 = AUDD + VRRD: Need to incorporate VRRD since the _ON method no longer has VR Rampup Delay
          ///- So only need sleep for (Local1 - Local0), the amount of time remaining since the _ON method
          ///
          Divide(Subtract(Timer(), \_SB.PC00.PAUD.ONTM), 10000, , Local0) ///- Store Elapsed time in ms, ignore remainder
          Add(AUDD, VRRD, Local1) ///- Incorporate VR Rampup Delay
          If(LLess(Local0, Local1)) { ///- Do not sleep if already past the delay requirement audio
            ///- Delay for device init
            Sleep(Subtract(Local1, Local0)) ///- Sleep (AUDD + VRRD - time elapsed)
          }
        }

        ///Associate _PR0 with \ref pr_paud
        Name(_PR0, Package(){\_SB.PC00.PAUD})
      ///@defgroup hdef_scope       Intel High Definition Audio Scope
      }
    }// If(LNotEqual(\_SB.PC00.HDAS.VDID, 0xFFFFFFFF))
//GPE Event handling - Start
  Scope(\_GPE) {
    //
    // Alternate _L6F(), to handle 2-tier RTD3 GPE events here
    //
    Method(AL6F) {
      // X4 PCIe Connector (SLOT2) wake event
      If (\_SB.ISME(P0WP))
      {
        \_SB.SHPO(P0WP, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP21, 0x02)   // device wake
        \_SB.CAGS(P0WP)
      }

      //X4 PCIe Connector (SLOT3) wake event
      If (\_SB.ISME(PSW2))
      {
        \_SB.SHPO(PSW2, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP09, 0x02)     // device wake
        \_SB.CAGS(PSW2)    // Clear GPE event status
      }

      // WLAN wake event
      If (\_SB.ISME(WLWK))
      {
        \_SB.SHPO(WLWK, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP04, 0x02)      // device wake
        \_SB.CAGS(WLWK)    // WIFI_WAKE_N
      }
    }
  } //Scope(\_GPE)
//GPE Event handling - End
} // End SSDT
