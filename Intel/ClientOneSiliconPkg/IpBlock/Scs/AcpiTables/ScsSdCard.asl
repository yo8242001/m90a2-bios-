/**@file
  ACPI description for SCS SD card controller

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

#define R_SCS_CFG_PCS        0x84
#define R_SCS_CFG_PG_CONFIG  0xA2

//
// This file should be included into the SD card device scope.
// This file requires that following names are defined:
// \SDCE - SD card enabled - 1 - enabled, 0 - disabled
//

Method (_STA) {
  If (LEqual (\SDCE, 0)) {
    //
    // This will prevent OSPM from running
    // methods like _PSx for this device.
    //
    Return (0)
  } Else {
    //
    // Report as fully functional and to be shown in UI.
    //
    Return (0xF)
  }
}


// Memory Region to access to the SDHC PCI Configuration Space
OperationRegion(SCSR, PCI_Config, 0x00, 0x100)
Field(SCSR, WordAcc, NoLock, Preserve) {
  Offset(R_SCS_CFG_PCS),         // 0x84, PMCSR - Power Management Control and Status
  PSTA,32,
  Offset(R_SCS_CFG_PG_CONFIG),   // 0xA2, Device PG config
      , 2,
  PGEN, 1         // [BIT2] PGE - PG Enable
}

Method(_PS0, 0, Serialized) {
  Store(0, PGEN) // Disable PG

  And(PSTA, 0xFFFFFFFC, PSTA) // Set BIT[1:0] = 00b - Power State D0
  Store(PSTA, TEMP) // Read Back PMCSR
}

Method(_PS3, 0, Serialized) {
  Store(1, PGEN) // Enable PG

  Or(PSTA, 0x3, PSTA) // Set BIT[1:0] = 11b - Power State D3
  Store(PSTA, TEMP) // Read Back PMCSR
}

// _DSM x86 Device Specific Method
// Arg0: UUID Unique function identifier
// Arg1: Integer Revision Level
// Arg2: Integer Function Index (0 = Return Supported Functions)
// Arg3: Package Parameters
Method (_DSM, 4, Serialized, 0, UnknownObj, {BuffObj, IntObj, IntObj, PkgObj}) {
  If(PCIC(Arg0)) { return(PCID(Arg0,Arg1,Arg2,Arg3)) }

  // Check the UUID
  If(LEqual(Arg0, ToUUID("f6c13ea5-65cd-461f-ab7a-29f7e8d5bd61"))) {
    // Check the revision
    If(LGreaterEqual(Arg1, Zero)) {
      // Switch statement based on the function index.
      Switch(ToInteger(Arg2)) {
        //
        // Function Index 0 the return value is a buffer containing
        // one bit for each function index, starting with zero.
        // Bit 0 - Indicates whether there is support for any functions other than function 0.
        // Bit 1 - Indicates support to clear power control register
        // Bit 2 - Indicates support to set power control register
        // Bit 3 - Indicates support to set 1.8V signalling
        // Bit 4 - Indicates support to set 3.3V signalling
        // Bit 5 - Indicates support for HS200 mode
        // Bit 6 - Indicates support for HS400 mode
        // Bit 9 - Indicates eMMC I/O Driver Strength
        //
        // For SD we have to support functions to
        // set 1.8V signalling and 3.3V signalling [BIT4, BIT3]
        //
        Case(0) {
          Return (Buffer() {0x19})
        }

        //
        // Function Index 3: Set 1.8v signalling.
        // We put a sleep of 100ms in this method to
        // work around a known issue with detecting
        // UHS SD card on PCH. This is to compensate
        // for the SD VR slowness.
        //
        Case(3) {
          Sleep (100)
          Return(Buffer(){0x00})
        }

        //
        // Function Index 4: Set 3.3v signalling.
        // We put a sleep of 100ms in this method to
        // work around a known issue with detecting
        // UHS SD card on PCH. This is to compensate
        // for the SD VR slowness.
        //
        Case(4) {
          Sleep (100)
          Return(Buffer(){0x00})
        }
      }
    }
  }
  Return(Buffer() {0x0})
}
