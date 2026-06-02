/** @file
  ACPI uPEP Support

 @copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2020 Intel Corporation.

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

External(\_SB.PC00.DPOF)
External(\_SB.PC00.RP05.TBNF, MethodObj)
External(\_SB.PC00.RP21.TBNF, MethodObj)
External(THCE) // TCSS XHCI Device Enable
External(TDCE) // TCSS XDCI Device Enable
External(TRE0) // TCSS ItbtPcie PCIE RP 0 Device Enable
External(TRE1) // TCSS ItbtPcie PCIE RP 1 Device Enable
External(TRE2) // TCSS ItbtPcie PCIE RP 2 Device Enable
External(TRE3) // TCSS ItbtPcie PCIE RP 3 Device Enable
External(DME0) // TCSS ITBT DMA0
External(DME1) // TCSS ITBT DMA1
External(SLTS) // CPU PCIe Slot selection
External(STPC, MethodObj)
External (\PSON) // Indicates if PS_ON is enabled
External (\_SB.PC00.XHCI.PSLI, MethodObj) // PD PS_ON Low Power S0 idle Method
External(\GUMA, IntObj) // Graphic card is UMA or Discrete    //EIP586657[USI][Lenovo-AIO][M90a-2] Some CPUs can¡¦t enter the OS++  
External(\_SB.CPID) //EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby+


Scope (\_SB.PC00.RP01.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP02.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP03.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP04.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP05.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP06.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP07.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP08.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP09.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP10.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP11.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP12.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP13.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP14.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP15.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP16.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP17.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP18.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP19.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP20.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP21.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP22.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP23.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.RP24.PXSX)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.PEG0.PEGP)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.PEG1.PEGP)
{
  Include("PepPcieEndpoint.asl")
}

Scope (\_SB.PC00.PEG2.PEGP)
{
  Include("PepPcieEndpoint.asl")
}

If (LGreaterEqual(MPGN, 4)) {
  Scope (\_SB.PC00.PEG3.PEGP)
  {
    Include("PepPcieEndpoint.asl")
  }
}

#define PEP_ENABLE_CONSTRAINT_AT_INDEX(ConstraintPackage, ConstraintIndex) Store (0x01, Index (DeRefOf(Index (ConstraintPackage, ConstraintIndex)), 1))
Scope(\_SB)
{
  Device (PEPD)
  {
    Name (_HID, "INT33A1")
    Name (_CID, EISAID ("PNP0D80"))
    Name (_UID, 0x1)

    Name(PPD0, Package() {"\\_SB.PC00.SAT0",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}})
    Name(PPD3, Package() {"\\_SB.PC00.SAT0",               0x0, Package() {0, Package() {0xFF, 3}}})
    Name(PRD0, Package() {0, Package() {0xFF, 0, 0x81}})
    Name(PRD3, Package() {0, Package() {0xFF, 3}})
    Name(WWD3, Package() {"\\_SB.PC00.RP04",               0x0, Package() {0, Package() {0xFF, 3}}})
    Name(DEVY, Package() // uPEP Device List
    {
      //
      // 1: ACPI Device Descriptor: Fully Qualified name-string
      // 2: Enabled/Disabled Field
      //      0 = This device is disabled and applies no constraints
      //     1+ = This device is enabled and applies constraints
      // 3: Constraint Package: entry per LPI state in LPIT
      //     a. Associated LPI State UID
      //         ID == 0xFF: same constraints apply to all states in LPIT
      //     b: minimum Dx state as pre-condition
      //     c: (optional) OEM specific OEM may provide an additional encoding
      //         which further defines the D-state Constraint
      //            0x0-0x7F - Reserved
      //            0x80-0xFF - OEM defined
      //
      Package() {"\\_SB.PR00",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  0 - SB.PR00
      Package() {"\\_SB.PR01",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  1 - SB.PR01
      Package() {"\\_SB.PR02",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  2 - SB.PR02
      Package() {"\\_SB.PR03",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  3 - SB.PR03
      Package() {"\\_SB.PR04",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  4 - SB.PR04
      Package() {"\\_SB.PR05",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  5 - SB.PR05
      Package() {"\\_SB.PR06",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  6 - SB.PR06
      Package() {"\\_SB.PR07",                    0x0, Package() {0, Package() {0xFF, 0}}},                   //  7 - SB.PR07
      Package() {"\\_SB.PC00.GFX0",               0x1, Package() {0, Package() {0xFF, 3}}},                   //  8 - Gfx
      Package() {"\\_SB.PC00.SAT0",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             //  9 - SATA
      Package() {"\\_SB.PC00.UA00",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 10 - UART0
      Package() {"\\_SB.PC00.UA01",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 11 - UART1
      Package() {"\\_SB.PC00.I2C0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 12 - I2C0
      Package() {"\\_SB.PC00.I2C1",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 13 - I2C1
      Package() {"\\_SB.PC00.XHCI",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 14 - XHCI
      Package() {"\\_SB.PC00.HDAS",               0x1, Package() {0, Package() {0xFF, 0, 0x81}}},             // 15 - cAVS (HDAudio) //EIP593104 [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" *	  
      Package() {"\\_SB.PC00.PEMC",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 16 - EMMC
      Package() {"\\_SB.PC00.PSDC",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 17 - SCS SD Card (PCI Mode)
      Package() {"\\_SB.PC00.I2C2",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 18 - I2C2
      Package() {"\\_SB.PC00.I2C3",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 19 - I2C3
      Package() {"\\_SB.PC00.I2C4",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 20 - I2C4
      Package() {"\\_SB.PC00.I2C5",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 21 - I2C5
      Package() {"\\_SB.PC00.UA02",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 22 - UART2
      Package() {"\\_SB.PC00.SPI0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 23 - SPI0
      Package() {"\\_SB.PC00.SPI1",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 24 - SPI1
      Package() {"\\_SB.PC00.RP01",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 25 - RP01
      Package() {"\\_SB.PC00.RP02",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 26 - RP02
      Package() {"\\_SB.PC00.RP03",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 27 - RP03
      Package() {"\\_SB.PC00.RP04",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 28 - RP04
//EIP593104B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" >> --
//EIP589841 [USI][Lenovo-AIO][M90a-2][WHQL] Modern Standby Basic Requirement Test on AC-power Source fail >> *
      Package() {"\\_SB.PC00.RP05",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 29 - RP05 //EIP593104 [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" *	  
//EIP589841 [USI][Lenovo-AIO][M90a-2][WHQL] Modern Standby Basic Requirement Test on AC-power Source fail << *
//EIP593104B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" << --
      Package() {"\\_SB.PC00.RP06",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 30 - RP06
      Package() {"\\_SB.PC00.RP07",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 31 - RP07 //EIP596891 [USI][Lenovo-AIO][M90a-2]Cannot enter msb with some wifi cards 
      Package() {"\\_SB.PC00.RP08",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 32 - RP08
      Package() {"\\_SB.PC00.RP09",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 33 - RP09
      Package() {"\\_SB.PC00.RP10",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 34 - RP10
      Package() {"\\_SB.PC00.RP11",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 35 - RP11
      Package() {"\\_SB.PC00.RP12",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 36 - RP12
      Package() {"\\_SB.PC00.RP13",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 37 - RP13
      Package() {"\\_SB.PC00.RP14",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 38 - RP14
      Package() {"\\_SB.PC00.RP15",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 39 - RP15
      Package() {"\\_SB.PC00.RP16",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 40 - RP16
      Package() {"\\_SB.PC00.RP17",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 41 - RP17
      Package() {"\\_SB.PC00.RP18",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 42 - RP18
      Package() {"\\_SB.PC00.RP19",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 43 - RP19
      Package() {"\\_SB.PC00.RP20",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 44 - RP20
      Package() {"\\_SB.PC00.SAT0.VOL0",          0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 45 - RAID
      Package() {"\\_SB.PR08",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 46 - SB.PR08
      Package() {"\\_SB.PR09",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 47 - SB.PR09
      Package() {"\\_SB.PR10",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 48 - SB.PR10
      Package() {"\\_SB.PR11",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 49 - SB.PR11
      Package() {"\\_SB.PR12",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 50 - SB.PR12
      Package() {"\\_SB.PR13",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 51 - SB.PR13
      Package() {"\\_SB.PR14",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 52 - SB.PR14
      Package() {"\\_SB.PR15",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 53 - SB.PR15
      Package() {"\\_SB.PC00.SPI2",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 54 - SPI2
      Package() {"\\_SB.PC00.CNVW",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 55 - CNVi WiFi
      Package() {"\\_SB.PC00.IPU0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 56 - IPU0
      Package() {"\\_SB.PC00.HECI",               0x1, Package() {0, Package() {0xFF, 0, 0x81}}},             // 57 - CSME
      Package() {"\\_SB.PC00.GLAN",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 58 - LAN(GBE)
      Package() {"\\_SB.PC00.PEG0",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 59 - PEG0
      Package() {"\\_SB.PC00.THC0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 60 - THC0
      Package() {"\\_SB.PC00.THC1",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 61 - THC1
      Package() {"\\_SB.PC00.HDAS.IDA",           0x1, Package() {0, Package() {0xFF, 3}}},                   // 62 - IDA
      Package() {"USB\\VID_8087&PID_0AC9&MI*",    0x0, Package() {0, Package() {0xFF, 2}}},                   // 63 - CDC MBIM
      Package() {"\\_SB.PC00.I2C6",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 64 - I2C6
      Package() {"\\_SB.PC00.PEG1",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 65 - PEG1 //EIP583413* //EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID*
      Package() {"\\_SB.PC00.TXHC",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 66 - TCSS XHCI
      Package() {"\\_SB.PC00.TXDC",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 67 - TCSS XDCI
      Package() {"\\_SB.PC00.TRP0",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 68 - TCSS ITBT PCIe RP0 on Segment0
      Package() {"\\_SB.PC00.TRP1",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 69 - TCSS ITBT PCIe RP1 on Segment0
      Package() {"\\_SB.PC00.TRP2",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 70 - TCSS ITBT PCIe RP2 on Segment0
      Package() {"\\_SB.PC00.TRP3",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 71 - TCSS ITBT PCIe RP3 on Segment0
      Package() {"\\_SB.PC01.TRP0",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 72 - TCSS ITBT PCIe RP0 on Segment1
      Package() {"\\_SB.PC01.TRP1",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 73 - TCSS ITBT PCIe RP1 on Segment1
      Package() {"\\_SB.PC01.TRP2",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 74 - TCSS ITBT PCIe RP2 on Segment1
      Package() {"\\_SB.PC01.TRP3",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 75 - TCSS ITBT PCIe RP3 on Segment1
      Package() {"\\_SB.PC00.TDM0",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 76 - TCSS DMA0
      Package() {"\\_SB.PC00.TDM1",               0x0, Package() {0, Package() {0xFF, 3}}},                   // 77 - TCSS DMA1
      Package() {"\\_SB.PC00.GNA0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 78 - GNA0
      Package() {"\\_SB.PC00.VMD0",               0x1, Package() {0, Package() {0xFF, 3}}},                   // 79 - VMD0
//EIP593104 B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" >> --
//EIP589841 [USI][Lenovo-AIO][M90a-2][WHQL] Modern Standby Basic Requirement Test on AC-power Source fail >> *
      Package() {"\\_SB.PC00.RP21",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 80 - RP21 //EIP593104 [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" *
//EIP589841 [USI][Lenovo-AIO][M90a-2][WHQL] Modern Standby Basic Requirement Test on AC-power Source fail << *
//EIP593104 B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" << --
      Package() {"\\_SB.PC00.RP22",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 81 - RP22
      Package() {"\\_SB.PC00.RP23",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 82 - RP23
      Package() {"\\_SB.PC00.RP24",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 83 - RP24
      Package() {"\\_SB.PC00.SAT0.PRT0",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 84 - PRT0
      Package() {"\\_SB.PC00.SAT0.PRT1",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 85 - PRT1
      Package() {"\\_SB.PC00.SAT0.PRT2",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 86 - PRT2
      Package() {"\\_SB.PC00.SAT0.PRT3",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 87 - PRT3
      Package() {"\\_SB.PC00.SAT0.PRT4",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 88 - PRT4
      Package() {"\\_SB.PC00.SAT0.PRT5",          0x0, Package() {0, Package() {0xFF, 3}}},                   // 89 - PRT5
      Package() {"\\_SB.PC00.HEC3",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 90 - HEC3
      Package() {"\\_SB.PC00.PEG2",               0x0, Package() {0, Package() {0xFF, 0, 0x81}}},             // 91 - PEG2	//EIP564252 [USI][Lenovo-AIO][M90a2] [Modern standby]PEP checker error.
      Package() {"\\_SB.PC00.PEG3",               0x0, Package() {0, Package() {0xFF, 0}}},                   // 92 - PEG3
      Package() {"\\_SB.PR16",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 93 - SB.PR16
      Package() {"\\_SB.PR17",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 94 - SB.PR17
      Package() {"\\_SB.PR18",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 95 - SB.PR18
      Package() {"\\_SB.PR19",                    0x0, Package() {0, Package() {0xFF, 0}}},                   // 96 - SB.PR19
//EIP596891 [USI][Lenovo-AIO][M90a-2]Cannot enter msb with some wifi cards >> --
//EIP593104 B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" >> ++
//-      Package() {"\\_SB.PC00.RP07.PXSX",          0x1, Package() {0, Package() {0xFF, 3}}},             // 97 - RP07
//EIP593104 B [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" << ++
//EIP596891 [USI][Lenovo-AIO][M90a-2]Cannot enter msb with some wifi cards << --
    })

    //
    // Get User Configured PEP Constraint
    // Arguments: (2)
    //    Arg0 - low bit index in PEPC
    //    Arg1 - high bit index in PEPC
    // Returns: 0 ->no constraint; 1->D0 F1; 3->D3
    //
    Method(GUCP, 2, Serialized) {
      If (LEqual(And(PEPC, Arg0), Arg0)) {
        If (LEqual(And(PEPC, Or(Arg1, Arg0)), Or(Arg1, Arg0))) {
          Return(3)
        } Else {
          Return(1)
        }
      } Else {
        Return(0)
      }
    }

    //
    // Get PEP Constraints of PCH/CPU PCIe Root Port of specific EP type
    // Arguments: (1)
    //    Arg0 - PCIE EP Device type
    //         0->Other
    //         1->Storage
    //         2->LAN - PCH
    //         3->WLAN - PCH
    //         4->GFX - CPU
    //         5->PEG2
    //         6->PEG3   
    //         99->Invalid (EP absent)
    // Returns: PeP constrant per EP type
    //         0 ->no constraint; 1->D0 F1; 3->D3
    //
    Method(GRPC, 1, Serialized) {
      If(LEqual (Arg0, 1)) {
        Return(GUCP(BIT33, BIT34))
      }

      If(LEqual (Arg0, 2)) {
        Return(GUCP(BIT35, BIT36))
      }

      If(LEqual (Arg0, 3)) {
        If(LGreaterEqual(OSYS,2015)){
          Return(GUCP(BIT37, BIT38))
        }
        Return(0)
      }

      If(LEqual (Arg0, 4)) {
        Return(GUCP(BIT39, BIT40))
      }

      If(LEqual (Arg0, 0)) {
        Return(GUCP(BIT41, BIT42))
      }
      If(LEqual (Arg0, 5)) {
        Return(GUCP(BIT43, BIT44))
      }
      If(LEqual (Arg0, 6)) {
        Return(GUCP(BIT45, BIT46))
      }

      Return(0)
    }

    //
    // Enable uPEP constraint and set a D-state Constraint for the specified Root Port.
    //
    // Arguments: (2)
    //   Arg0 - Constraint to Apply(0->no constraint; 1->D0 F1 constraint; 3: D3 F0 constraint)
    //   Arg1 -  Index of PCIe RP in uPEP Device List
    // Return Value:
    //   None
    //
    Method(DSDF, 2, Serialized) {
      If (LAnd(LNotEqual (Arg0, 0), LNotEqual (Arg1, Ones))) {
        Store (Arg1, Local0)
        If (LEqual (Arg0, 3)) {
          Store (PRD3, Index (DeRefOf(Index (\_SB.PEPD.DEVY, Local0)), 2)) // RP PEP Constraint Set To D3
        }

        If (LEqual (Arg0, 1)) {
          Store (PRD0, Index (DeRefOf(Index (\_SB.PEPD.DEVY, Local0)), 2)) // RP PEP Constraint Set To D0/F1
        }
        Store (0x01, Index (DeRefOf(Index (\_SB.PEPD.DEVY, Local0)), 1)) // Enable PCIE RP PEP Constraint
      }
    }

    //
    // Get the offset of the given object in package - \_SB.PEPD.DEVY
    //
    // Arguments: (1)
    //   Arg0 - The string looking for
    // Return: The offset of the Arg0 string object
    //            Ones return if Arg0 string not found
    //
    Method (PARS, 1, Serialized) {
      Store (SizeOf (\_SB.PEPD.DEVY), Local0)//how many entries to worry about?
      Store (0, Local1) //use this as index value
      While (LGreater(Local0, Local1)) {
        Store (Derefof(Index (\_SB.PEPD.DEVY, Local1)), Local2) //grab the first package
        Store (Derefof(Index (Local2, 0)), Local3) //grab the first object inside package
        If (LEqual(Local3, Arg0)) { //check to see if object matches string
          Return(Local1) //return the index of the object
        }
        Local1++
      }
      Return(Ones)
    }

    //
    // Configure pep Constraint of PCH RP01~RP28 and CPU PEG0~PEG2
    //
    // Arguments: (0)
    // Return Value:
    //   None
    //
    Method(RPPC, 0, Serialized) {
      DSDF(GRPC(\_SB.PC00.RP01.PXSX.GRPT()), PARS("\\_SB.PC00.RP01"))
      DSDF(GRPC(\_SB.PC00.RP02.PXSX.GRPT()), PARS("\\_SB.PC00.RP02"))
      DSDF(GRPC(\_SB.PC00.RP03.PXSX.GRPT()), PARS("\\_SB.PC00.RP03"))
      DSDF(GRPC(\_SB.PC00.RP04.PXSX.GRPT()), PARS("\\_SB.PC00.RP04"))
      DSDF(GRPC(\_SB.PC00.RP05.PXSX.GRPT()), PARS("\\_SB.PC00.RP05"))
      DSDF(GRPC(\_SB.PC00.RP06.PXSX.GRPT()), PARS("\\_SB.PC00.RP06"))
      DSDF(GRPC(\_SB.PC00.RP07.PXSX.GRPT()), PARS("\\_SB.PC00.RP07"))
      DSDF(GRPC(\_SB.PC00.RP08.PXSX.GRPT()), PARS("\\_SB.PC00.RP08"))
      DSDF(GRPC(\_SB.PC00.RP09.PXSX.GRPT()), PARS("\\_SB.PC00.RP09"))
      DSDF(GRPC(\_SB.PC00.RP10.PXSX.GRPT()), PARS("\\_SB.PC00.RP10"))
      DSDF(GRPC(\_SB.PC00.RP11.PXSX.GRPT()), PARS("\\_SB.PC00.RP11"))
      DSDF(GRPC(\_SB.PC00.RP12.PXSX.GRPT()), PARS("\\_SB.PC00.RP12"))
      DSDF(GRPC(\_SB.PC00.RP13.PXSX.GRPT()), PARS("\\_SB.PC00.RP13"))
      DSDF(GRPC(\_SB.PC00.RP14.PXSX.GRPT()), PARS("\\_SB.PC00.RP14"))
      DSDF(GRPC(\_SB.PC00.RP15.PXSX.GRPT()), PARS("\\_SB.PC00.RP15"))
      DSDF(GRPC(\_SB.PC00.RP16.PXSX.GRPT()), PARS("\\_SB.PC00.RP16"))
      DSDF(GRPC(\_SB.PC00.RP17.PXSX.GRPT()), PARS("\\_SB.PC00.RP17"))
      DSDF(GRPC(\_SB.PC00.RP18.PXSX.GRPT()), PARS("\\_SB.PC00.RP18"))
      DSDF(GRPC(\_SB.PC00.RP19.PXSX.GRPT()), PARS("\\_SB.PC00.RP19"))
      DSDF(GRPC(\_SB.PC00.RP20.PXSX.GRPT()), PARS("\\_SB.PC00.RP20"))
      DSDF(GRPC(\_SB.PC00.RP21.PXSX.GRPT()), PARS("\\_SB.PC00.RP21"))
      DSDF(GRPC(\_SB.PC00.RP22.PXSX.GRPT()), PARS("\\_SB.PC00.RP22"))
      DSDF(GRPC(\_SB.PC00.RP23.PXSX.GRPT()), PARS("\\_SB.PC00.RP23"))
      DSDF(GRPC(\_SB.PC00.RP24.PXSX.GRPT()), PARS("\\_SB.PC00.RP24"))
      DSDF(GRPC(\_SB.PC00.PEG0.PEGP.GRPT()), PARS("\\_SB.PC00.PEG0"))
//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby >>*
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) { // CometLake CPU
        DSDF(GRPC(\_SB.PC00.PEG1.PEGP.GRPT()), PARS("\\_SB.PC00.PEG1"))
      }
      else{ //RocketLake CPU
        DSDF(GRPC(5), PARS("\\_SB.PC00.PEG1")) // Link with PEG2
      }
//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby <<*
     
      //DSDF(GRPC(\_SB.PC00.PEG2.PEGP.GRPT()), PARS("\\_SB.PC00.PEG2"))
      DSDF(GRPC(5), PARS("\\_SB.PC00.PEG2"))
      If (LGreaterEqual(MPGN, 4)) {
        //DSDF(GRPC(\_SB.PC00.PEG3.PEGP.GRPT()), PARS("\\_SB.PC00.PEG3"))
        DSDF(GRPC(6), PARS("\\_SB.PC00.PEG3"))
      }
    }

    Method(SPDE, 0, Serialized) {
      External (\ESPC) // Indicates if constraints should be enumerated
      //
      // Below methods check for drive presence in SATA port
      //
      External (\_SB.PC00.SAT0.PRT0.PRES, MethodObj)
      External (\_SB.PC00.SAT0.PRT1.PRES, MethodObj)
      External (\_SB.PC00.SAT0.PRT2.PRES, MethodObj)
      External (\_SB.PC00.SAT0.PRT3.PRES, MethodObj)
      External (\_SB.PC00.SAT0.PRT4.PRES, MethodObj)
      External (\_SB.PC00.SAT0.PRT5.PRES, MethodObj)

      If (LNot(\ESPC)) {
        Return ()
      }

      If (\_SB.PC00.SAT0.PRT0.PRES()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 84)
      }
      If (\_SB.PC00.SAT0.PRT1.PRES()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 85)
      }
      If (\_SB.PC00.SAT0.PRT2.PRES()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 86)
      }
      If (\_SB.PC00.SAT0.PRT3.PRES()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 87)
      }
      If (\_SB.PC00.SAT0.PRT4.PRES()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 88)
      }
      If (\_SB.PC00.SAT0.PRT5.PRES ()) {
        PEP_ENABLE_CONSTRAINT_AT_INDEX (DEVY, 89)
      }
    }

    Name(BCCD, Package() // Bugcheck Critical Device(s)
    {
      //
      // 1: ACPI Device Descriptor: Fully Qualified name string
      // 2: Package of packages: 1 or more specific commands to power up critical device
      //  2a: Package: GAS-structure describing location of PEP accessible power control
      //    Refer to ACPI 5.0 spec section 5.2.3.1 for details
      //    a: Address Space ID (0 = System Memory)
      //       NOTE: A GAS Address Space of 0x7F (FFH) indicates remaining package
      //             elements are Intel defined
      //    b: Register bit width (32 = DWORD)
      //    c: Register bit offset
      //    d: Access size (3 = DWORD Access)
      //    e: Address (for System Memory = 64-bit physical address)
      //  2b: Package containing:
      //    a: AND mask !V not applicable for all Trigger Types
      //    b: Value (bits required to power up the critical device)
      //    c: Trigger Type:
      //         0 = Read
      //         1 = Write
      //         2 = Write followed by Read
      //         3 = Read Modify Write
      //         4 = Read Modify Write followed by Read
      //  2c: Power up delay: Time delay before next operation in uSec
      //
      Package() {"\\_SB.PC00.SAT0", Package() {
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   16000}                        // Power up delay = 16ms
        }
      },
      Package() {"\\_SB.PC00.SAT0.PRT0", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   16000}                        // Power up delay = 16ms
        }
      },
      Package() {"\\_SB.PC00.SAT0.PRT1", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   16000}                        // Power up delay = 16ms
        }
      },
      Package() {"\\_SB.PC00.SAT0.PRT2", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   16000}                        // Power up delay = 16ms
        }
      },
      Package() {"\\_SB.PC00.SAT0.PRT3", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   16000}                        // Power up delay = 16ms
        }
      },
      Package() {"\\_SB.PC00.RP01.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP02.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP03.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP04.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP05.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP06.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP07.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP08.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP09.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP10.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP11.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP12.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP13.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP14.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP15.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP16.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP17.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP18.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP19.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP20.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP21.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP22.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP23.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
      Package() {"\\_SB.PC00.RP24.PXSX", Package(){
        Package() {Package() {1, 8, 0, 1, 0xB2}, // GAS Structure 8-bit IO Port
                   Package() {0x0, 0xCD, 0x1},   // Write 0xCD
                   100000}                       // Power up delay = 100ms
        }
      },
    })

    //
    // _DSD to notify OSPM about CEC PS_ON support.
    //
    Name (_DSD, Package (0x02) { // Using Name object to be compatible for different OSPM
      ToUUID ("daffd814-6eba-4d8c-8a91-bc9bbf4aa301"),
      Package (0x01) {
        Package (0x02) {
          "intel-cec-pson-switching-enabled-in-s0",
          0 // to be updated in PSOP
        }
      }
    })

    Method (PSOP, 0, NotSerialized) { // PSON Pep Check
      //
      // Loop through _DSD object to find index for UUID of interest.
      // Stride length is 2 because list of properties comes right after the corresponding UUID.
      //
      For (Local0 = Zero, Local0 < SizeOf(_DSD), Local0 += 2) {
        If (LNotEqual(DerefOf(_DSD[Local0]), ToUUID("daffd814-6eba-4d8c-8a91-bc9bbf4aa301"))) {
          // skip if not the uuid of interest
          Continue
        }
        // get the package associated with this UUID
        Local1 = DerefOf (_DSD[Add(Local0, 1)])
        For (Local2 = Zero, Local2 < SizeOf(Local1), Increment(Local2)) {
          // get the key/value pair at the index
          Local3 = DerefOf(Local1[Local2])
          If (LAnd(LEqual("intel-cec-pson-switching-enabled-in-s0", DerefOf(Local3[Zero])), PSON)) {
            DerefOf(DerefOf(_DSD[Local0 + 1])[Local2])[One] = One
          }
        }
      }
      Return
    }

    Method(_STA, 0x0, NotSerialized)
    {
      If(LOr(LGreaterEqual(OSYS,2015), LAnd(LGreaterEqual(OSYS,2012),LEqual(S0ID, 1))))
      {
        PSOP () // Update _DSD
        Return(0xf)
      }
      Return(0)
    }

    //EIP563019 [USI][Lenovo-AIO][M90a-2][Modern standby]Into/exit Modern standby, BIOS need send command to EC. >>
    OperationRegion(PMCA, SystemIO, 0x60, 10)
    Field(PMCA, ByteAcc, NoLock, Preserve) {
    Offset(0x02),
         IO62, 8,
    Offset(0x06),
         IO66, 8,
    }
   //EIP563019 [USI][Lenovo-AIO][M90a-2][Modern standby]Into/exit Modern standby, BIOS need send command to EC. << 
    Method(_DSM, 0x4, Serialized)
    {

      If(LEqual(Arg0,ToUUID("c4eb40a0-6cd2-11e2-bcfd-0800200c9a66")))
      {
        // Number of Functions (including this one)
        If(LEqual(Arg2, Zero))
        {
          Return(Buffer(One){0x7F})
        }
        // Device Constraints Enumeration
        If(LEqual(Arg2, One))
        {
          If (LEqual(S0ID, 0)) {
            Return(Package() {})
          }

          //
          // SATA port drive constraint enumeration
          //
          SPDE()

          // Update uPEP device list based on PEPC (Low Power S0 Constraint)
          // Bit[1:0] - Storage (0:None, 1:Storage Controller, 2:Raid)
          // Bit[2]   - En/Dis UART0
          // Bit[3]   - En/Dis UART1
          // Bit[4]   - Reserved
          // Bit[5]   - En/Dis I2C0
          // Bit[6]   - En/Dis I2C1
          // Bit[7]   - En/Dis XHCI
          // Bit[8]   - En/Dis HD Audio (includes ADSP)
          // Bit[9]   - En/Dis Gfx
          // Bit[10]  - En/Dis PR0
          // Bit[11]  - En/Dis EMMC
          // Bit[12]  - En/Dis SDXC
          // Bit[13]  - En/Dis I2C2
          // Bit[14]  - En/Dis I2C3
          // Bit[15]  - En/Dis I2C4
          // Bit[16]  - En/Dis I2C5
          // Bit[17]  - En/Dis UART2
          // Bit[18]  - En/Dis SPI0
          // Bit[19]  - En/Dis SPI1
          // Bit[20]  - En/Dis SPI2
          // Bit[21]  - En/Dis IPU0
          // Bit[22]  - En/Dis CSME
          // Bit[23]  - En/Dis LAN(GBE)
          // Bit[24]  - Reserved
          // Bit[25]  - En/Dis THC0
          // Bit[26]  - En/Dis THC1
          // Bit[27]  - En/Dis IDA
          // Bit[28]  - En/Dis I2C6
          // Bit[29]  - En/Dis TCSS IPs
          // Bit[30]  - En/Dis GNA0
          // Bit[31]  - En/Dis VMD0
          // Bit[32]  - En/Dis HECI3
          // Bit[34:33] - PCIe Storage(0:None, 1:D0F1, 3:D3)
          // Bit[36:35] - PCIe Lan(0:None, 1:D0F1, 3:D3)
          // Bit[38:37] - PCIe Wlan(0:None, 1:D0F1, 3:D3)
          // Bit[40:39] - PCIe Gfx(0:None, 1:D0F1, 3:D3)
          // Bit[42:41] - PCIe Other(0:None, 1:D0F1, 3:D3)

          If(LEqual(And(PEPC, BIT0), 1)) // PEPC Bit[1:0] - Storage (1:Adapter D0/F1 or 3:Adapter D3)
          {
            // Constraint for SATA Controller (SAT0)
            If(LEqual(And(PEPC, Or(BIT1, BIT0)), 1)) // PEPC Bit[1:0] - Storage (1:Adapter D0/F1)
            {
              Store (PPD0, Index (DEVY, 9)) // 9 - SATA Adapter D0
            } ElseIf(LEqual(And(PEPC, Or(BIT1, BIT0)), 3)) // PEPC Bit[1:0] - Storage (3:Adapter D3)
            {
              Store (PPD3, Index (DEVY, 9)) // 9 - SATA Adapter D3
            }
           Store (0x01, Index (DeRefOf(Index (DEVY, 9)), 1)) // Set PEP enabled
          } ElseIf(LEqual(And(PEPC, Or(BIT1, BIT0)), 2)) // PEPC Bit[1:0] - Storage (0:None, 1:Adapter D0/F1, 2:Raid, 3:Adapter D3)
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 45)), 1)) // 45 - RAID
          }
//EIP586657 [USI][Lenovo-AIO][M90a-2] Some CPUs can't enter the OS >>*
//EIP564252 [USI][Lenovo-AIO][M90a2] [Modern standby]PEP checker error. >>	
//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby >>-
//-          If(LEqual(GUMA, 0))  //implement only dGPU exist //EIP586657[USI][Lenovo-AIO][M90a-2] Some CPUs can't enter the OS>>++
//-{
//-          
//-          If(\_SB.PC00.PEG2.PEGP.PRES()){
//-              Store (0x01, Index (DeRefOf(Index (DEVY, 91)), 1)) // 94 - PEG2
//-          }
//-          If(\_SB.PC00.PEG3.PEGP.PRES()){
//-              Store (0x01, Index (DeRefOf(Index (DEVY, 92)), 1)) // 95 - PEG3
//-          }
//-}//EIP586657[USI][Lenovo-AIO][M90a-2] Some CPUs can't enter the OS<<++
//EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby <<-
//EIP593104 [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" >> --
// -	  If(\_SB.PC00.RP05.PRES()){
// -              Store (0x01, Index (DeRefOf(Index (DEVY, 29)), 1)) // 95 - PR05
// -          }

// -	  If(\_SB.PC00.RP21.PRES()){
// -              Store (0x01, Index (DeRefOf(Index (DEVY, 80)), 1)) // 95 - PR05
// -          }
//EIP593104 [Lenovo][USI][M90a-2] Modern Standby fail: "HW/SW drips 0%"/"Audio HDA PEP check error" --	  

//EIP564252 [USI][Lenovo-AIO][M90a2] [Modern standby]PEP checker error. <<
//EIP586657 [USI][Lenovo-AIO][M90a-2] Some CPUs can't enter the OS <<*
	  
          //Apply all the PCIe root ports constraint based on user choice
          RPPC()

          If(LAnd(LGreaterEqual(OSYS, 2015), LNotEqual(WRTO, 0))) {
            //
            // WRTO - WWAN RTD3 Option
            //   3: D3/L2
            //   1: D0/L1.2
            //   0: Disabled
            //
            If(\_SB.PC00.RP04.PXSX.WWST()) {
              If(LEqual(WRTO, 3)) {
                // Put D3 constraint on WWAN RP
                Store ("\\_SB.PC00.RP04", Index (WWD3, 0))
                Store (WWD3, Index (DEVY, 28))                     // 28 - RP04 D3
                Store (0x01, Index (DeRefOf(Index (DEVY, 28)), 1)) // 28 - RP04 WWAN
              }
              If(LEqual(WRTO, 1)) {
                // Put D2 constraint on CDC MBIM
                Store (0x1, Index (DeRefOf(Index (DEVY, 63)), 1)) // 63 - CDC MBIM
              }
            }
          }

          If(LEqual(And(PEPC, BIT2), 0)) // PEPC Bit[2] - En/Dis UART0
          {
            // Disabled UA00
            Store (0x00, Index (DeRefOf(Index (DEVY, 10)), 1)) // 10 - UART0
          }

          If(LEqual(And(PEPC, BIT3), 0)) // PEPC Bit[3] - En/Dis UART1
          {
            // Disabled UA01
            Store (0x00, Index (DeRefOf(Index (DEVY, 11)), 1)) // 11 - UART1
          }

          If(LEqual(And(PEPC, BIT5), 0)) // PEPC Bit[5] - En/Dis I2C0
          {
            // Disabled I2C0
            Store (0x00, Index (DeRefOf(Index (DEVY, 12)), 1)) // 12 - I2C0
          }

          If(LEqual(And(PEPC, BIT6), 0))  // PEPC Bit[6] - En/Dis I2C1
          {
            // Disabled I2C1
            Store (0x00, Index (DeRefOf(Index (DEVY, 13)), 1)) // 13 - I2C1
          }

          If(LEqual(And(PEPC, BIT7), 0))  // PEPC Bit[7] - En/Dis XHCI
          {
            // Disabled XHCI
            Store (0x00, Index (DeRefOf(Index (DEVY, 14)), 1)) // 14 - XHCI
          }

          If(LEqual(And(PEPC, BIT8), 0)) // PEPC Bit[8] - En/Dis Azalia
          {
            // Disabled Azalia
            Store (0x00, Index (DeRefOf(Index (DEVY, 15)), 1)) // 15 - HD Audio (includes ADSP)
          }

          If(LEqual(And(PEPC, BIT9), 0)) // PEPC Bit[9] - En/Dis Gfx
          {
            // Disabled Gfx
            Store (0x00, Index (DeRefOf(Index (DEVY, 8)), 1)) // 8 - Gfx
          }

          // Apply PEP constraints for CPU,
          // Based on number of threads
          If (LGreaterEqual(TCNT, 1))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 0)), 1))  // 0 - PR00
          }
          If (LGreaterEqual(TCNT, 2))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 1)), 1))  // 1 - PR01
          }
          If (LGreaterEqual(TCNT, 3))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 2)), 1))  // 2 - PR02
          }
          If (LGreaterEqual(TCNT, 4))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 3)), 1))  // 3 - PR03
          }
          If (LGreaterEqual(TCNT, 5))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 4)), 1))  // 4 - PR04
          }
          If (LGreaterEqual(TCNT, 6))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 5)), 1))  // 5 - PR05
          }
          If (LGreaterEqual(TCNT, 7))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 6)), 1))  // 6 - PR06
          }
          If (LGreaterEqual(TCNT, 8))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 7)), 1))  // 7 - PR07
          }
          If (LGreaterEqual(TCNT, 9))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 46)), 1))  // 46 - PR08
          }
          If (LGreaterEqual(TCNT, 10))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 47)), 1))  // 47 - PR09
          }
          If (LGreaterEqual(TCNT, 11))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 48)), 1))  // 48 - PR10
          }
          If (LGreaterEqual(TCNT, 12))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 49)), 1))  // 49 - PR11
          }
          If (LGreaterEqual(TCNT, 13))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 50)), 1))  // 50 - PR12
          }
          If (LGreaterEqual(TCNT, 14))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 51)), 1))  // 51 - PR13
          }
          If (LGreaterEqual(TCNT, 15))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 52)), 1))  // 52 - PR14
          }
          If (LGreaterEqual(TCNT, 16))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 53)), 1))  // 53 - PR15
          }
          If (LGreaterEqual(TCNT, 17))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 93)), 1))  // 93 - PR16
          }
          If (LGreaterEqual(TCNT, 18))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 94)), 1))  // 94 - PR17
          }
          If (LGreaterEqual(TCNT, 19))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 95)), 1))  // 95 - PR18
          }
          If (LGreaterEqual(TCNT, 20))
          {
            Store (0x01, Index (DeRefOf(Index (DEVY, 96)), 1))  // 96 - PR19
          }

          If(LEqual(And(PEPC, BIT10), 0)) // PEPC Bit[10] - En/Dis CPU
          {
            // Disabled PEP PR0
            Store (0x00, Index (DeRefOf(Index (DEVY, 0)), 1))   // 0 -  PR00
            Store (0x00, Index (DeRefOf(Index (DEVY, 1)), 1))   // 1 -  PR01
            Store (0x00, Index (DeRefOf(Index (DEVY, 2)), 1))   // 2 -  PR02
            Store (0x00, Index (DeRefOf(Index (DEVY, 3)), 1))   // 3 -  PR03
            Store (0x00, Index (DeRefOf(Index (DEVY, 4)), 1))   // 4 -  PR04
            Store (0x00, Index (DeRefOf(Index (DEVY, 5)), 1))   // 5 -  PR05
            Store (0x00, Index (DeRefOf(Index (DEVY, 6)), 1))   // 6 -  PR06
            Store (0x00, Index (DeRefOf(Index (DEVY, 7)), 1))   // 7 -  PR07
            Store (0x00, Index (DeRefOf(Index (DEVY, 46)), 1))  // 46 - PR08
            Store (0x00, Index (DeRefOf(Index (DEVY, 47)), 1))  // 47 - PR09
            Store (0x00, Index (DeRefOf(Index (DEVY, 48)), 1))  // 48 - PR10
            Store (0x00, Index (DeRefOf(Index (DEVY, 49)), 1))  // 49 - PR11
            Store (0x00, Index (DeRefOf(Index (DEVY, 50)), 1))  // 50 - PR12
            Store (0x00, Index (DeRefOf(Index (DEVY, 51)), 1))  // 51 - PR13
            Store (0x00, Index (DeRefOf(Index (DEVY, 52)), 1))  // 52 - PR14
            Store (0x00, Index (DeRefOf(Index (DEVY, 53)), 1))  // 53 - PR15
            Store (0x00, Index (DeRefOf(Index (DEVY, 93)), 1))  // 93 - PR16
            Store (0x00, Index (DeRefOf(Index (DEVY, 94)), 1))  // 94 - PR17
            Store (0x00, Index (DeRefOf(Index (DEVY, 95)), 1))  // 95 - PR18
            Store (0x00, Index (DeRefOf(Index (DEVY, 96)), 1))  // 96 - PR19
          }

          If(LOr(LEqual(And(PEPC, BIT11), 0), LEqual(EMCE,0))) // PEPC Bit[11] - En/Dis eMMC
          {
            // Disabled eMMC
            Store (0x00, Index (DeRefOf(Index (DEVY, 16)), 1)) // 16 - EMMC
          }

          If(LOr(LEqual(And(PEPC, BIT12), 0), LEqual(SDCE,0))) // PEPC Bit[12] - En/Dis SDXC
          {
            // Disabled SDXC
            Store (0x00, Index (DeRefOf(Index (DEVY, 17)), 1)) // 17 - SCS SD Card (PCI Mode)
          }

          If(LEqual(And(PEPC, BIT13), 0)) { // PEPC Bit[13] - En/Dis I2C2
            Store (0x00, Index (DeRefOf(Index (DEVY, 18)), 1)) // 18 - I2C2
          }

          If(LEqual(And(PEPC, BIT14),0)) { // PEPC Bit[14] - En/Dis I2C3
            Store (0x00, Index (DeRefOf(Index (DEVY, 19)), 1)) // 19 - I2C3
          }

          If(LEqual(And(PEPC, BIT15), 0)) { // PEPC Bit[15] - En/Dis I2C4
            Store (0x00, Index (DeRefOf(Index (DEVY, 20)), 1)) // 20 - I2C4
          }

          If(LEqual(And(PEPC, BIT16), 0)) { // PEPC Bit[16] - En/Dis I2C5
            Store (0x00, Index (DeRefOf(Index (DEVY, 21)), 1)) // 21 - I2C5
          }

          If(LEqual(And(PEPC, BIT17), 0)) { // PEPC Bit[17] - En/Dis UART2
            Store (0x00, Index (DeRefOf(Index (DEVY, 22)), 1)) // 22 - UART2
          }

          If(LEqual(And(PEPC, BIT18), 0)) { // PEPC Bit[18] - En/Dis SPI0
            Store (0x00, Index (DeRefOf(Index (DEVY, 23)), 1)) // 23 - SPI0
          }

          If(LEqual(And(PEPC, BIT19), 0)) { // PEPC Bit[19] - En/Dis SPI1
            Store (0x00, Index (DeRefOf(Index (DEVY, 24)), 1)) // 24 - SPI1
          }

          If(LEqual(And(PEPC, BIT20), 0)) { // PEPC Bit[20] - En/Dis SPI2
            Store (0x00, Index (DeRefOf(Index (DEVY, 54)), 1)) // 54 - SPI2
          }
          If(LEqual(And(PEPC, BIT21), 0)) { // PEPC Bit[21] - En/Dis IPU0
            Store (0x00, Index (DeRefOf(Index (DEVY, 56)), 1)) // 56 - IPU0
          }

          If(LEqual(And(PEPC, BIT22), 0)) { // PEPC Bit[22] - En/Dis CSME
            Store (0x00, Index (DeRefOf(Index (DEVY, 57)), 1)) // 57 - CSME
          }

          If(LOr(LEqual(And(PEPC, BIT23), 0), LEqual(GBES,0))) { // PEPC Bit[23] - En/Dis LAN(GBE)
            Store (0x00, Index (DeRefOf(Index (DEVY, 58)), 1)) // 58 - LAN(GBE)
          }

          If(LEqual(And(PEPC, BIT25), 0)) { // PEPC Bit[25] - En/Dis THC0
            Store (0x00, Index (DeRefOf(Index (DEVY, 60)), 1)) // 60 - THC0
          }

          If(LEqual(And(PEPC, BIT26), 0)) { // PEPC Bit[26] - En/Dis THC1
            Store (0x00, Index (DeRefOf(Index (DEVY, 61)), 1)) // 61 - THC1
          }

//          If(LEqual(And(PEPC, BIT27), 0)) { // PEPC Bit[27] - En/Dis IDA
            Store (0x00, Index (DeRefOf(Index (DEVY, 62)), 1)) // 62 - IDA
//          }
          If(LEqual(And(PEPC, BIT28), 0)) { // PEPC Bit[28] - En/Dis I2C6
            Store (0x00, Index (DeRefOf(Index (DEVY, 64)), 1)) // 64 - I2C6
          }
          If(LNotEqual(And(PEPC, BIT29), 0)) { // PEPC Bit[29] - En/Dis TCSS IPs
//AMI_OVERRIDE_STAT >>> Build error: Disbale Thunderbolt_SUPPOR
#if (ASL_Discrete_TBT_SUPPORT && ASL_Thunderbolt_SUPPORT)          
            If (STPC()) { // Set TBT PEP
              ADBG("TBT PEP Constraint is successfully SET")
            } Else {
              ADBG("TBT PEP Constraint is Failed to SET")
            }
#endif
//AMI_OVERRIDE_END <<< Build error: Disbale Thunderbolt_SUPPOR          
            If(LEqual(THCE, 1)) {
              Store (0x01, Index (DeRefOf(Index (DEVY, 66)), 1)) // 66 - TCSS XHCI
            }
            If(LEqual(TDCE, 1)) {
              Store (0x01, Index (DeRefOf(Index (DEVY, 67)), 1)) // 67 - TCSS XDCI
            }
            If (CondRefOf(\_SB.PC01)) {
              If(LEqual(TRE0, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 72)), 1)) // 72 - TCSS ITBT PCIe RP0 on Segment1
              }
              If(LEqual(TRE1, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 73)), 1)) // 73 - TCSS ITBT PCIe RP1 on Segment1
              }
              If(LEqual(TRE2, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 74)), 1)) // 74 - TCSS ITBT PCIe RP2 on Segment1
              }
              If(LEqual(TRE3, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 75)), 1)) // 75 - TCSS ITBT PCIe RP3 on Segment1
              }
            } Else {
              If(LEqual(TRE0, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 68)), 1)) // 68 - TCSS ITBT PCIe RP0 on Segment0
              }
              If(LEqual(TRE1, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 69)), 1)) // 69 - TCSS ITBT PCIe RP1 on Segment0
              }
              If(LEqual(TRE2, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY, 70)), 1)) // 70 - TCSS ITBT PCIe RP2 on Segment0
              }
              If(LEqual(TRE3, 1)) {
                Store (0x01, Index (DeRefOf(Index (DEVY,71)), 1)) // 71 - TCSS ITBT PCIe RP3 on Segment0
              }
            }
            If(LEqual(DME0, 1)) {
              Store (0x01, Index (DeRefOf(Index (DEVY, 76)), 1)) // 76 - TCSS DMA0
            }
            If(LEqual(DME1, 1)) {
              Store (0x01, Index (DeRefOf(Index (DEVY, 77)), 1)) // 77 - TCSS DMA1
            }
          }

          If(LEqual(And(PEPC, BIT30), 0)) { // PEPC Bit[30] - En/Dis GNA0
            Store (0x00, Index (DeRefOf(Index (DEVY, 78)), 1)) // 78 - GNA0
          }

          If(LEqual(And(PEPC, BIT31), 0)) { // PEPC Bit[31] - En/Dis VMD0
            Store (0x00, Index (DeRefOf(Index (DEVY, 79)), 1)) // 79 - VMD0
          }

          If (CondRefOf(\_SB.PC00.HEC3)) {
            If(LNotEqual(And(PEPC, BIT32), 0)) { // PEPC Bit[32] - En/Dis HECI3
              Store (0x01, Index (DeRefOf(Index (DEVY, 90)), 1)) // 90 - HECI3
            }
          }

          If(LGreaterEqual(OSYS,2015)){ // Add D3 uPEP constraint for PCIe-based WIFI on Win. Threshold
            If(LNotEqual(\_SB.PC00.CNVW.VDID, 0xFFFFFFFF)){
              Store (3, Index(DeRefOf(Index(DeRefOf(Index (DeRefOf(Index (DEVY, 55)), 2)), 1)), 1)) // 55 - CNVi- WiFI
              Store (0, Index(DeRefOf(Index(DeRefOf(Index (DeRefOf(Index (DEVY, 55)), 2)), 1)), 2)) // 55 - CNVi- WiFI
              Store (0x01, Index (DeRefOf(Index (DEVY, 55)), 1)) // 55 - CNVi- WiFI
            }
          }

          Return(DEVY)
        }

        // BCCD
        If(LEqual(Arg2, 2))
        {
          Return(BCCD)
        }

        // Screen off notification
        If(LEqual(Arg2, 0x3))
        {
          // no action for screen off
          If(LEqual(S0ID, 1)) { //S0ID: >=1: CS 0: non-CS
//EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC >>+	  
            Store(0x96, IO66) 
            Sleep(100)       
//EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC <<+  
          //  D8XH (0, 0xC5)
          //  D8XH (1, 0)
          }
        }

        // Screen on notification
        If(LEqual(Arg2, 0x4))
        {
          // no action for screen on
//EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC >>+	  
          Store(0x97, IO66) 
          Sleep(100)        
//EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC <<+          
	  If(LEqual(S0ID, 1)) { //S0ID: >=1: CS 0: non-CS
           // D8XH (0, 0xC5)
           // D8XH (1, 0xAB)
//AMI_OVERRIDE_STAT >>> Build error: Disbale Thunderbolt_SUPPOR
#if (ASL_Discrete_TBT_SUPPORT && ASL_Thunderbolt_SUPPORT)              
            If (LEqual(DTRT, 1)) { // TBT RTD3 support is enabled
              If (CondRefOf(\_SB.PC00.RP05.TBNF)) { //If RP05 TBNF Exists
                \_SB.PC00.RP05.TBNF() // TBT Nofity to wake up TBT attached display.
              }
              If (CondRefOf(\_SB.PC00.RP21.TBNF)) { //If RP21 TBNF Exists
                \_SB.PC00.RP21.TBNF() // TBT Nofity to wake up TBT attached display.
              }
            }
#endif            
//AMI_OVERRIDE_END <<< Build error: Disbale Thunderbolt_SUPPOR
          }
        }

        // resiliency phase entry (deep standby entry)
        If(LEqual(Arg2, 0x5))
        {
          If(LEqual(S0ID, 1)) { //S0ID: >=1: CS 0: non-CS
            // call method specific to CS platforms when the system is in a
            // standby state with very limited SW activities
            \GUAM(1) // 0x01 - Power State Standby (CS Resiliency Entry)
          }
          Store(0x92, IO66)	//EIP563019 [USI][Lenovo-AIO][M90a-2][Modern standby]Into/exit Modern standby, BIOS need send command to EC.
          Sleep(100)            //EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC >>+
	  If (CondRefOf (\_SB.PC00.XHCI.PSLI)) {
            \_SB.PC00.XHCI.PSLI (5)
          } else {
          }
          \_SB.PC00.LPCB.H_EC.ECNT (1) // 0x01 - Call method to notify EC of Idle Resiliency entry
        }

        // resiliency phase exit (deep standby exit)
        If(LEqual(Arg2, 0x6))
        {
          If(LEqual(S0ID, 1)) { //S0ID: >=1: CS 0: non-CS
            // call method specific to CS platforms when the system is in a
            // standby state with very limited SW activities
            \GUAM(0) // 0x00 - Power State On (CS Resiliency Exit)
          }
          Store(0x93, IO66)	//EIP563019 [USI][Lenovo-AIO][M90a-2][Modern standby]Into/exit Modern standby, BIOS need send command to EC.
          Sleep(100)            //EIP586049 [Lenovo][USI][M90a-2] Check for ModS command sending to EC >>+   
          \_SB.PC00.LPCB.H_EC.ECNT(0) // 0x00 - Call method to notify EC of Idle Resiliency exit
          If (CondRefOf (\_SB.PC00.XHCI.PSLI)) {
            \_SB.PC00.XHCI.PSLI (6)
          } else {
          }

        }
      }// If(LEqual(Arg0,ToUUID("c4eb40a0-6cd2-11e2-bcfd-0800200c9a66")))
      Return (Buffer() {0})
    } // Method(_DSM)
  } //device (PEPD)
} // End Scope(\_SB)
