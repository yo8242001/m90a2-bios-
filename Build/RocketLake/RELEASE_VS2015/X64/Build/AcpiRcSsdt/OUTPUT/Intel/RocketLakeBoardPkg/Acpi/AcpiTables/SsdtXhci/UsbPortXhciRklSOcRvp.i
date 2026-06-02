#undef MIN
#undef MAX
/**@file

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

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/

DefinitionBlock (
    "UsbPortXhciRklSOcRvp.aml",
    "SSDT",
    0x02,       // SHAD revision.
                // A Revision field value greater than or equal to 2 signifies that integers
                // declared within the Definition Block are to be evaluated as 64-bit values
    "INTEL",    // OEM ID (6 byte string)
    "xh_rksoc", // OEM table ID  (8 byte string) BoardIdRklSUdimm
    0x0         // OEM version of DSDT table (4 byte Integer)
    )
{
  External(\_SB.PC00.XHCI.RHUB.HS01, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS02, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS03, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS04, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS05, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS06, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS07, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS08, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS09, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS10, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS11, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS12, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS13, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.HS14, DeviceObj)

  External(\_SB.PC00.XHCI.RHUB.SS01, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS02, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS03, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS04, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS05, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS06, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS07, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS08, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS09, DeviceObj)
  External(\_SB.PC00.XHCI.RHUB.SS10, DeviceObj)

  External(\_SB.PC00.RP03.PXSX.WIST, MethodObj)

  Method (GPLD, 2, Serialized) {
    //
    // Arg0:  Visible
    // Arg1:  Group position
    //
    Name(PCKG, Package() { Buffer(0x10) {} })
    CreateField(DerefOf(Index(PCKG,0)), 0, 7, REV)
    Store(2,REV)
    CreateField(DerefOf(Index(PCKG,0)), 7, 1, RGB)
    Store(1,RGB)
    CreateField(DerefOf(Index(PCKG,0)), 64, 1, VISI) // Arg 0
    Store(Arg0, VISI)
    CreateField(DerefOf(Index(PCKG,0)), 87, 8, GPOS) // Arg 1
    Store(Arg1, GPOS)
    return (PCKG)
  }

  Method (GUPC, 2, Serialized) {
    /*
    Arg0: Connectable
    Non-Zero value: Connectable

    Arg1: Type
    0x00: Type A connector
    0x01: Mini-AB connector
    0x02: ExpressCard
    0x03: USB 3 Standard-A connector
    0x04: USB 3 Standard-B connector
    0x05: USB 3 Micro-B connector
    0x06: USB 3 Micro-AB connector
    0x07: USB 3 Power-B connector
    0x08: Type C connector - USB2-only
    0x09: Type C connector - USB2 and SS with Switch
    0x0A: Type C connector - USB2 and SS without Switch
    0x0B - 0xFE: Reserved
    0xFF: Proprietary connector
    */
    Name(PCKG, Package(4) { 0xFF, 0xFF, 0, 0 } )
    Store(Arg0,Index(PCKG,0))
    Store(Arg1,Index(PCKG,1))
    return (PCKG)
  }

  //
  // PCH XHCI Ports
  //
  Scope (\_SB.PC00.XHCI.RHUB.HS01) {  // Maps to BP USB3.1/2 Gen1 Type-A
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x01))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS02) {  // Maps to BP USB3.1/2 Gen1 Type-A
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x02))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS03) {  // Maps to BP USB2.0 Type-A with Dual Stacked + RJ45 connector
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,0x03))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS04) {  // Maps to BP USB2.0 Type-A with Dual Stacked + RJ45 connector
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,0x04))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS05) {  // Maps to FP USB3.0 Type-A connector
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x05))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS06) {  // Maps to FP USB3.0 Type-A connector
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x06))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS07) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS08) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS09) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS10) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS11) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS12) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS13) {  // FP USB2.0 Type-A conncector
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,0x13))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS14) {  // FP USB2.0 Type-A conncector
      Method (_UPC) {
        Return (GUPC (0,0x00))
      }
      Method (_PLD) {
        Return (GPLD (0,0x14))
      }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS01) {  // Maps to BP USB3.1 Gen1 Type-A
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x01))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS02) {  // Maps to BP USB3.1 Gen1 Type-A
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x02))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS03) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS04) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS05) {  // Maps to FP USB3.1 Gen1 connector
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x05))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS06) {  // Maps to FP USB3.1 Gen1 connector
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,0x06))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS07) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS08) {  // Not Used
    Method (_UPC) {
      Return (GUPC (0,0))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS09) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0x00))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS10) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0x00))
    }
  }
}
