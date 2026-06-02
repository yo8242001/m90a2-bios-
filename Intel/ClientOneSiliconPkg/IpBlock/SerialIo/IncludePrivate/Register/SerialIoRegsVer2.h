/** @file
  Device IDs for Serial IO Controllers for TGL PCH

  Conventions:

  - Register definition format:
    Prefix_[GenerationName]_[ComponentName]_SubsystemName_RegisterSpace_RegisterName
  - Prefix:
    Definitions beginning with "R_" are registers
    Definitions beginning with "B_" are bits within registers
    Definitions beginning with "V_" are meaningful values within the bits
    Definitions beginning with "S_" are register size
    Definitions beginning with "N_" are the bit position
  - [GenerationName]:
    Three letter acronym of the generation is used (e.g. SKL,KBL,CNL etc.).
    Register name without GenerationName applies to all generations.
  - [ComponentName]:
    This field indicates the component name that the register belongs to (e.g. PCH, SA etc.)
    Register name without ComponentName applies to all components.
    Register that is specific to -H denoted by "_PCH_H_" in component name.
    Register that is specific to -N denoted by "_PCH_N_" in component name.
    Register that is specific to -LP denoted by "_PCH_LP_" in component name.
  - SubsystemName:
    This field indicates the subsystem name of the component that the register belongs to
    (e.g. PCIE, USB, SATA, GPIO, PMC etc.).
  - RegisterSpace:
    MEM - MMIO space register of subsystem.
    IO  - IO space register of subsystem.
    PCR - Private configuration register of subsystem.
    CFG - PCI configuration space register of subsystem.
  - RegisterName:
    Full register name.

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
#ifndef _SERIAL_IO_REGS_VER2_H_
#define _SERIAL_IO_REGS_VER2_H_

#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C0     0x200
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C1     0x204
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C2     0x208
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C3     0x20C
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C4     0x210
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C5     0x214
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C6     0x218
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_I2C7     0x21C

#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI0     0x23C
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI1     0x240
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI2     0x244
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI3     0x248
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI4     0x24C
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI5     0x250
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_SPI6     0x254

#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART0    0x220
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART1    0x224
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART2    0x228
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART3    0x22C
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART4    0x230
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART5    0x234
#define R_VER2_SERIAL_IO_PCR_PCICFGCTRL_UART6    0x238

//
//  Serial IO I2C0 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C0_DEVICE_ID       0xA0E8
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C0_DEVICE_ID        0x43E8
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C0_DEVICE_ID        0x51E8

//
//  Serial IO I2C1 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C1_DEVICE_ID       0xA0E9
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C1_DEVICE_ID        0x43E9
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C1_DEVICE_ID        0x51E9

//
//  Serial IO I2C2 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C2_DEVICE_ID       0xA0EA
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C2_DEVICE_ID        0x43EA
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C2_DEVICE_ID        0x51EA

//
//  Serial IO I2C3 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C3_DEVICE_ID       0xA0EB
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C3_DEVICE_ID        0x43EB
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C3_DEVICE_ID        0x51EB

//
//  Serial IO I2C4 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C4_DEVICE_ID       0xA0C5
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C4_DEVICE_ID        0x43AD  // 0x43C5 used by PCI Express Root Port #22
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C4_DEVICE_ID        0x51C5

//
//  Serial IO I2C5 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C5_DEVICE_ID       0xA0C6
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C5_DEVICE_ID        0x43AE // 0x43C6 used by PCI Express Root Port #23
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C5_DEVICE_ID        0x51C6
//
//  Serial IO I2C6 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C6_DEVICE_ID       0xA0D8
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C6_DEVICE_ID        0x43D8
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C6_DEVICE_ID        0x51D8

//
//  Serial IO I2C7 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_I2C7_DEVICE_ID       0xA0D9
#define V_VER2_PCH_H_SERIAL_IO_CFG_I2C7_DEVICE_ID        0x43D9
#define V_VER2_PCH_P_SERIAL_IO_CFG_I2C7_DEVICE_ID        0x51D9

//
//  Serial IO SPI0 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI0_DEVICE_ID       0xA0AA
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI0_DEVICE_ID        0x43AA
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI0_DEVICE_ID        0x51AA

//
//  Serial IO SPI1 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI1_DEVICE_ID       0xA0AB
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI1_DEVICE_ID        0x43AB
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI1_DEVICE_ID        0x51AB

//
//  Serial IO SPI2 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI2_DEVICE_ID       0xA0FB
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI2_DEVICE_ID        0x43FB
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI2_DEVICE_ID        0x51FB
//
//  Serial IO SPI3 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI3_DEVICE_ID       0xA0FD
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI3_DEVICE_ID        0x43FD
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI3_DEVICE_ID        0x51FD

//
//  Serial IO SPI4 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI4_DEVICE_ID       0xA0FE
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI4_DEVICE_ID        0x43FE
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI4_DEVICE_ID        0x51FE

//
//  Serial IO SPI5 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI5_DEVICE_ID       0xA0E6
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI5_DEVICE_ID        0x43E6
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI5_DEVICE_ID        0x51E6

//
//  Serial IO SPI6 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_SPI6_DEVICE_ID       0xA0E7
#define V_VER2_PCH_H_SERIAL_IO_CFG_SPI6_DEVICE_ID        0x43E7
#define V_VER2_PCH_P_SERIAL_IO_CFG_SPI6_DEVICE_ID        0x51E7

//
//  Serial IO UART0 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART0_DEVICE_ID      0xA0A8
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART0_DEVICE_ID       0x43A8
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART0_DEVICE_ID       0x51A8

//
//  Serial IO UART1 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART1_DEVICE_ID      0xA0A9
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART1_DEVICE_ID       0x43A9
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART1_DEVICE_ID       0x51A9

//
//  Serial IO UART2 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART2_DEVICE_ID      0xA0C7
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART2_DEVICE_ID       0x43A7 // 0x43C7 used by PCI Express Root Port #24
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART2_DEVICE_ID       0x51C7

//
//  Serial IO UART3 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART3_DEVICE_ID      0xA0DA
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART3_DEVICE_ID       0x43DA
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART3_DEVICE_ID       0x51DA

//
//  Serial IO UART4 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART4_DEVICE_ID      0xA0DB
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART4_DEVICE_ID       0x43DB
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART4_DEVICE_ID       0x51DB

//
//  Serial IO UART5 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART5_DEVICE_ID      0xA0DC
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART5_DEVICE_ID       0x43DC
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART5_DEVICE_ID       0x51DC

//
//  Serial IO UART6 Controller Registers
//
#define V_VER2_PCH_LP_SERIAL_IO_CFG_UART6_DEVICE_ID      0xA0DD
#define V_VER2_PCH_H_SERIAL_IO_CFG_UART6_DEVICE_ID       0x43DD
#define V_VER2_PCH_P_SERIAL_IO_CFG_UART6_DEVICE_ID       0x51DD

#endif //_SERIAL_IO_REGS_VER2_H_
