/**@file
 UCMC Device of ACPI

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
External (\PMC4)

//------------------------
// Expose UCMC devices under I2C based on setup option setting.
//------------------------

Device (PD01) {
  Name (_HID, "INT3515")
  Name (_UID, Zero)

  //
  // Arg0: UUID = {E5C937D0-3553-4d7a-9117-EA4D19C3434D}
  // Arg1: Revision ID
  // Arg2: Function Index
  // Arg3: Connection status
  //
  Method (_DSM, 4, Serialized) {
    If(LEqual (Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D") )) {
      Switch (ToInteger (Arg2)) {
        //
        // Function 0: Function Support Query
        //
        Case (0) {
          Return (Buffer(){0x03})
        }
        //
        // Function 1 : Attach/Detach method
        //
        Case (1) {
          If (UTCE) {
            //
            // USBC S0ix workaround for ECless system
            // If device connected, clear PM_CFG4 bit31 to override PS_ON#, otherwise set PM_CFG4 bit31
            //
            If (LEqual(Arg3, 1)) {
              Store (And (PMC4, ~BIT31), PMC4)
            } Else {
              Store (Or (PMC4, BIT31), PMC4)
            }
          }
        }
      }
    }
  }

  Name (SBFI, ResourceTemplate () {
    Interrupt (ResourceConsumer, Level, ActiveLow, Exclusive, , , UCMI) {0}
    Interrupt (ResourceConsumer, Level, ActiveLow, Exclusive, , , UCMG) {0}
    Interrupt (ResourceConsumer, Level, ActiveLow, Exclusive, , , UCMT) {0}
    Interrupt (ResourceConsumer, Level, ActiveLow, Exclusive, , , UCMF) {0}
  })
  CreateDWordField (SBFI, UCMI._INT, INT1)
  CreateDWordField (SBFI, UCMG._INT, INT2)
  CreateDWordField (SBFI, UCMT._INT, INT3)
  CreateDWordField (SBFI, UCMF._INT, INT4)

  Method (_CRS, 0x0, NotSerialized) {
    Return (ConcatenateResTemplate (UCMM (I2CX), SBFI))
  }

  Method (_INI) {
    // Update APIC interrupt descriptor
    Store (INUM (UCG1), INT1)
    Store (INUM (UCG2), INT2)
    Store (INUM (UCG3), INT3)
    Store (INUM (UCG4), INT4)
  }

  Method (_STA, 0x0, NotSerialized) {
    If (LAnd (UCMS, LAnd (LEqual (UTCE, 1), I2CS (I2CN)))) {
      Return (0x0F)
    } Else {
      Return (0x00)
    }
  } // Method (STA)
} //Device (PD01)

Device (PD02) {
  Name (_HID, "CYP0006")
  Name (_UID, PD_DEVICE_UID)
  Name (_DDN, "Cypress CCG6 USB PD Controller")

  //
  // Arg0: UUID = {E5C937D0-3553-4d7a-9117-EA4D19C3434D}
  // Arg1: Revision ID
  // Arg2: Function Index
  // Arg3: Connection status
  //
  Method (_DSM, 4, Serialized) {
    If (LEqual (Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D") )) {
      Switch (ToInteger (Arg2)) {
        //
        // Function 0: Function Support Query
        //
        Case (0) {
          Return (Buffer(){0x03})
        }
        //
        // Function 1 : Attach/Detach method
        //
        Case (1) {
          If (UTCE) {
            //
            // USBC S0ix workaround for ECless system
            // If device connected, clear PM_CFG4 bit31 to override PS_ON#, otherwise set PM_CFG4 bit31
            //
            If (LEqual (Arg3, 1)) {
              Store (And (PMC4, ~BIT31), PMC4)
            } Else {
              Store (Or (PMC4, BIT31), PMC4)
            }
          }
        }
      }
    }
  }

  Method (UCYP, 1, Serialized) {
    Switch (ToInteger (Arg0)) {
      Case (SERIAL_IO_I2C1) {
        If (LEqual (I2CN, SERIAL_IO_I2C_PD02)) {
          Name (UCM6, ResourceTemplate () {
          I2CSerialBus (0x40, ControllerInitiated, 400000, AddressingMode7Bit, "\\_SB.PC00.I2C1", 0, ResourceConsumer,,)
          })
          Return (UCM6)
        } Else {
          Name (UCM7, ResourceTemplate () {
          // Change the 0x42h address to be 0x08h as a temp workaround
          I2CSerialBus (0x08, ControllerInitiated, 400000, AddressingMode7Bit, "\\_SB.PC00.I2C1", 0, ResourceConsumer,,)
          })
          Return (UCM7)
        }
      }
      Default {
        Name (UCM8, ResourceTemplate () {
          // Change the 0x42h address to be 0x08h as a temp workaround
          I2CSerialBus (0x08, ControllerInitiated, 400000, AddressingMode7Bit, "\\_SB.PC00.I2C1", 0, ResourceConsumer,,)
          })
          Return (UCM8)
      }
    }
  } // Method UCYP

  Name (SBFI, ResourceTemplate () {
    GpioInt (Edge, ActiveBoth, Shared, Pullup, 0x0000, "\\_SB.GPI0", , ResourceConsumer, UCMI) {0xF}
    GpioIo (Shared, PullUp, 0, 0, IoRestrictionOutputOnly, "\\_SB.GPI0",,, BTE1) {0xF}
  })

  CreateWordField (SBFI, UCMI._PIN, INT1)
  CreateWordField (SBFI, BTE1._PIN, BTEA)

  Method (_INI) {
    // Update APIC interrupt descriptor
    Store (GNUM (UCG1), INT1)
    Store (GNUM (UCG1), BTEA)

  }

  Method (_CRS, 0x0, NotSerialized) {
    Return (ConcatenateResTemplate (UCYP (I2CX), SBFI))
  }

  Method (_STA, 0x0, NotSerialized) {

    If (LAnd (UCMS, LAnd (LEqual (UTCE, 2), I2CS (I2CN)))) {
      Return (0x0F)
    } Else {
      Return (0x00)
    }
  } // Method (STA)
} //Device (PD02)
