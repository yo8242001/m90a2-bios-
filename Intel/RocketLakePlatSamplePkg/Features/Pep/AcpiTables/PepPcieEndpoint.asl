/** @file
  ACPI uPEP Support for PCIe RP Endpoint Type checking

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

  // Include PepPcieEndpoint.asl for PCIe RP PEP support
  // Input parameters:

  External(WIST, MethodObj)

  OperationRegion(PCCX,PCI_Config,0x0,16) // PCI Config Space Access
  Field(PCCX,ByteAcc, NoLock, Preserve) {
    DVID, 32, // Vendor&Device ID,
    Offset(9),
    PIXX, 8, // Programming Interface
    SCCX, 8, // Sub Class Code
    BCCX, 8, // Base Class Code
  }

  //
  // Check if EP(End Point) device is present.
  // @return 0: EP device is absent, 1: root port is present
  //
  Method(PRES, Zero, Serialized) {
    If(LEqual (DVID, 0xFFFFFFFF)) {
      Return(0)
    } Else {
      Return(1)
    }
  }

  Method(PAHC, Zero, Serialized) // Check if PCIe AHCI Controller
  {
    If(LEqual(BCCX, 0x01)){ // Check Sub Class Code and Base Class Code
      If(LEqual(SCCX, 0x06)){
        If(LEqual(PIXX, 0x01)){
          Return(0x01)
        }
      }
    }
    Return(0x00)
  }

  Method(PNVM, Zero, Serialized) // Check if PCIe NVMe
  {
    If(LEqual(BCCX, 0x01)){ // Check Sub Class Code and Base Class Code
      If(LEqual(SCCX, 0x08)){
        If(LEqual(PIXX, 0x02)){
          Return(0x01)
        }
      }
    }
    Return(0x00)
  }

  Method(ISST, Zero, Serialized) //check if storage device
  {
    If(LOr(PAHC(), PNVM()))
    {
      Return(0x01)
    }
    Return(0x00)
  }

  Method(ISLN, Zero, Serialized) // Check if PCIe LAN device
  {
    If(LEqual(BCCX, 0x02)){ // Check Sub Class Code and Base Class Code
      If(LEqual(SCCX, 0x00)){
        If(LEqual(PIXX, 0x00)){
          Return(0x01)
        }
      }
    }
    Return(0x00)
  }

  Method(ISGX, Zero, Serialized) // Check if PCIe GFX device
  {
    If(LEqual(BCCX, 0x03)){ // Check Sub Class Code and Base Class Code
      If(LEqual(SCCX, 0x00)){
        If(LEqual(PIXX, 0x00)){
          Return(0x01)
        }
      }
    }
    Return(0x00)
  }

  //
  // Get EP(End Point) device type
  // Arguments: (0)
  // Return:
  //         0->Other
  //         1->Storage
  //         2->LAN - PCH
  //         3->WLAN - PCH
  //         4->GFX -CPU
  //         99->Invalid (EP absent)
  //
  Method(GRPT, Zero, Serialized) {
     If(PRES()) {
       If(LOr(PAHC(), PNVM())) {
         Return(1);
       }

       If(ISLN()) {
         Return(2);
       }

       If (CondRefOf(^WIST)) {//only PCH RP has wifi controller support
         If(^WIST()) {
           Return(3);
         }
       }

       If(ISGX()) {
         return(4);
       }

       Return(0);
     }

     Return(99);
  }
