/**@file
  Integrated SATA TGL controller ACPI methods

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

Scope (\_SB.PC00) {
  Device (SAT0) {
    Name(_ADR, 0x00170000)

    Method(_PS0,0,Serialized) {
      //
      // Call CSD0 only if ST_FDIS_PMC == 0
      //
      If(LEqual(PCHS, PCHL)) {
        If(LNot(SCFD)){
          \_SB.CSD0(MODPHY_SPD_GATING_SATA)
        }
      }
    }

    Method(_PS3,0,Serialized) {
      If(LEqual(PCHS, PCHL)) {
        \_SB.CSD3(MODPHY_SPD_GATING_SATA)
      }
    }

    Include("Sata.asl")
    Include("RstRemapping.asl")
    Include("RstRaid.asl")
  }
}
