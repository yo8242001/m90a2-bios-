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
    "UsbPortXhciRklSSodimmRvp.aml",
    "SSDT",
    0x02,       // SHAD revision.
                // A Revision field value greater than or equal to 2 signifies that integers
                // declared within the Definition Block are to be evaluated as 64-bit values
    "INTEL",    // OEM ID (6 byte string)
    "xh_rkss4", // OEM table ID  (8 byte string) BoardIdRklSUdimm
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

  External(\_SB.PC00.RP04.PXSX.WIST, MethodObj)
  External(\_SB.GGIV, MethodObj)  //EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail ++
  External(\_SB.UBTC.RUCC, MethodObj)

  External(ATDV)
  External(BTSE)
  External(BTBR)
  External(BED2)
  External(BED3)
  External(BTLE)
  External(BTL2)
  External(BTLL)
  External(CECV)
  External(BOID)  //EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail ++

  External (\_SB.PC00.XHCI, DeviceObj)
  External (PPOE, IntObj) // PD PD_ON Enabled

  If (LNotEqual (PPOE, 0)) { // Only if PD PS_ON is enabled
    Scope (\_SB.PC00.XHCI) {
      Include ("EcLessPd.asl")
      Method (_PR0) {
        Return (Package() {PDPG})
      }

      Method (_PR3) {
        Return (Package() {PDPG})
      }
    } // End Scope (\_SB.PC00.XHCI)
  } // End Only if PD PS_ON is enabled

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

//EIP573865  [USI][Lenovo-AIO][M90a-2][Internal]WHQL-USB Exposed Port porting >>/*
  //
  // PCH XHCI Ports
  //
  Scope (\_SB.PC00.XHCI.RHUB.HS01) {  // SIDE TYPE-A P1
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,1))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS02) {  // SIDE TYPE-A P2
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,2))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS03) {  // SIDE TYPE-C P3
    Method (_UPC) {
      Return (GUPC (1,0x0A))
    }
    Method (_PLD) {
      Return (GPLD (1,3))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS04) {  // REAR TYPE-A P4
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,4))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS05) {  // REAR TYPE-A P5
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,5))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS06) {  // REAR TYPE-A P6(PO)
    Method (_UPC) {
      Return (GUPC (1,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,6))
    }
  }

//EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail >>/*
  Scope (\_SB.PC00.XHCI.RHUB.HS07) {  // REAR TYPE-A P7
    Method (_UPC) {
      If(LOr(LEqual(BOID,3), LOr(LEqual(BOID, 1),LEqual(BOID, 0))))
      {
        Return (GUPC (1,0x00))
      }Else{
        Return (GUPC (0,0x00))
      }
    }
    Method (_PLD) {
      If(LOr(LEqual(BOID,3), LOr(LEqual(BOID, 1),LEqual(BOID, 0))))
      {
        Return (GPLD (1,7))
      }Else{
        Return (GPLD (0,0))
      }
    }
  }
//EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail >>*/

  Scope (\_SB.PC00.XHCI.RHUB.HS08) {  // CAMERA
    Method (_UPC) {
//    Return (GUPC (0,0xFF))    //EIP575916 [USI][Lenovo-AIO][M90a-2][WHQL] Camera Driver Rotation, Registration, Metadata, and Dependency System Test fail --
      Return (GUPC (0xFF,0xFF)) //EIP575916 [USI][Lenovo-AIO][M90a-2][WHQL] Camera Driver Rotation, Registration, Metadata, and Dependency System Test fail ++
    }
    Method (_PLD) {
    //Return (GPLD (1,8)) //EIP575230 [USI][Lenovo-AIO][M90a-2] Internal hardware camera and touch screen icon are display in Devices and Printers. --
      Return (GPLD (0,8)) //EIP575230 [USI][Lenovo-AIO][M90a-2] Internal hardware camera and touch screen icon are display in Devices and Printers. ++
    }
//EIP575916 [USI][Lenovo-AIO][M90a-2][WHQL] Camera Driver Rotation, Registration, Metadata, and Dependency System Test fail >>++
    Device(Wcam)
    {
      Name(_ADR, 0x08)
      Name(_PLD, Package(1) {
        Buffer(0x14) {
                0x82, 0x00, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0x24, 0x1D, 0x00, 0x00,
                0x00, 0x00, 0x00, 0x00,
                0xCD, 0x00, 0xA0, 0x00
        }
      })
    }
    Device(CAM1)
    {
      Name(_ADR, 0x0A)
      Name(_PLD, Package(1) {
        Buffer(0x14) {
              0x82, 0x00, 0x00, 0x00,
              0x00, 0x00, 0x00, 0x00,
              0x24, 0x1D, 0x00, 0x07,
              0x00, 0x00, 0x00, 0x00,
              0xFF, 0xFF, 0xFF, 0xFF
        }
      })
    } 
//EIP575916 [USI][Lenovo-AIO][M90a-2][WHQL] Camera Driver Rotation, Registration, Metadata, and Dependency System Test fail <<++
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS09) {  // TOUCH
    Method (_UPC) {
      Return (GUPC (0,0xFF))
    }
    Method (_PLD) {
    //Return (GPLD (1,9)) //EIP575230 [USI][Lenovo-AIO][M90a-2] Internal hardware camera and touch screen icon are display in Devices and Printers. --
      Return (GPLD (0,9)) //EIP575230 [USI][Lenovo-AIO][M90a-2] Internal hardware camera and touch screen icon are display in Devices and Printers. ++
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS10) {  // CR
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (1,10))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS11) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS12) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS13) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.HS14) {  // Maps to M.2 BT
    Method (_UPC) {
      Return (GUPC (0,0xFF))
    }
    Method (_PLD) {
      Return (GPLD (0,14))
    }
    If (\_SB.PC00.RP04.PXSX.WIST()) {
      Include("AntennaDiversity.asl")
      Include("BtRegulatory.asl")
      Include("GeneralPurposeConfig.asl")
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS01) {  // SIDE USB3.1 G2
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,1))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS02) {  // SIDE USB3.1 G2
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,2))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS03) {  // SIDE Type-C G2
    Method (_UPC) {
      Return (GUPC (1,0x0A))
    }
    Method (_PLD) {
      Return (GPLD (1,3))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS04) {  // REAR USB3.1 G1
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,4))
    }
  }

//EIP598944 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail in 18A.>>/*
  Scope (\_SB.PC00.XHCI.RHUB.SS05) {  // REAR USB3.1 G1
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,5))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS06) {  // REAR USB3.1 G1
    Method (_UPC) {
      Return (GUPC (1,0x03))
    }
    Method (_PLD) {
      Return (GPLD (1,6))
    }
  }
//EIP598944 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail in 18A.<<*/

//EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail >>/*
  Scope (\_SB.PC00.XHCI.RHUB.SS07) {  // REAR USB3.1 G1
    Method (_UPC) {
      If(LOr(LEqual(BOID,3), LOr(LEqual(BOID, 1),LEqual(BOID, 0))))
      {
        Return (GUPC (1,0x03))
      }Else{
        Return (GUPC (0,0x00))
      }
    }
    Method (_PLD) {
      If(LOr(LEqual(BOID,3), LOr(LEqual(BOID, 1),LEqual(BOID, 0))))
      {
        Return (GPLD (1,7))
      }Else{
        Return (GPLD (0,0))
      }
    }
  }
//EIP575900 [USI][Lenovo-AIO][M90a-2][WHQL] USB Exposed Port System Test fail >>*/

  Scope (\_SB.PC00.XHCI.RHUB.SS08) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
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
      Return (GPLD (0,0))
    }
  }

  Scope (\_SB.PC00.XHCI.RHUB.SS10) {  // Not used
    Method (_UPC) {
      Return (GUPC (0,0x00))
    }
    Method (_PLD) {
      Return (GPLD (0,0))
    }
  }
//EIP573865  [USI][Lenovo-AIO][M90a-2][Internal]WHQL-USB Exposed Port porting >>*/
}
