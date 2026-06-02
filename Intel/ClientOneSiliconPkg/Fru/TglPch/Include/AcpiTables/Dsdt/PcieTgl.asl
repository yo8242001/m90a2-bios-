/**@file
  PCI Express ACPI definitions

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

External(\_SB.PC00.RP01.PPRW, MethodObj)
External(\_SB.PC00.RP02.PPRW, MethodObj)
External(\_SB.PC00.RP03.PPRW, MethodObj)
External(\_SB.PC00.RP04.PPRW, MethodObj)
External(\_SB.PC00.RP05.PPRW, MethodObj)
External(\_SB.PC00.RP06.PPRW, MethodObj)
External(\_SB.PC00.RP07.PPRW, MethodObj)
External(\_SB.PC00.RP08.PPRW, MethodObj)
External(\_SB.PC00.RP09.PPRW, MethodObj)
External(\_SB.PC00.RP10.PPRW, MethodObj)
External(\_SB.PC00.RP11.PPRW, MethodObj)
External(\_SB.PC00.RP12.PPRW, MethodObj)
External(\_SB.PC00.RP13.PPRW, MethodObj)
External(\_SB.PC00.RP14.PPRW, MethodObj)
External(\_SB.PC00.RP15.PPRW, MethodObj)
External(\_SB.PC00.RP16.PPRW, MethodObj)
External(\_SB.PC00.RP17.PPRW, MethodObj)
External(\_SB.PC00.RP18.PPRW, MethodObj)
External(\_SB.PC00.RP19.PPRW, MethodObj)
External(\_SB.PC00.RP20.PPRW, MethodObj)
External(\_SB.PC00.RP21.PPRW, MethodObj)
External(\_SB.PC00.RP22.PPRW, MethodObj)
External(\_SB.PC00.RP23.PPRW, MethodObj)
External(\_SB.PC00.RP24.PPRW, MethodObj)
External(VMDE)
External(VMR1)
External(VMR2)
External(VMR3)

Scope(\_SB.PC00) {

  Name (SIPV, 14)

  //
  // PCIE Root Port #01
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP01) {
#else
  Scope(\_SB_.PC00.RP01) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA1, 0)) {
        Return (RPA1)
      } Else {
        Return (0x001C0000)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 1)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR1, LTRZ)
        Store (PML1, LMSL)
        Store (PNL1, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x1) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x01),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP01.PPRW)) {
        Return (\_SB.PC00.RP01.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#01"

  //
  // PCIE Root Port #02
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP02) {
#else
  Scope(\_SB_.PC00.RP02) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA2, 0)) {
        Return (RPA2)
      } Else {
        Return (0x001C0001)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 2)
    Method (_INI)
    {
        If(PRES()) {
        Store (LTR2, LTRZ)
        Store (PML2, LMSL)
        Store (PNL2, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x1) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x02),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP02.PPRW)) {
        Return (\_SB.PC00.RP02.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port #02"

  //
  // PCIE Root Port #03
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP03) {
#else
  Scope(\_SB_.PC00.RP03) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA3, 0)) {
        Return (RPA3)
      } Else {
        Return (0x001C0002)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 3)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR3, LTRZ)
        Store (PML3, LMSL)
        Store (PNL3, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x1) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x04),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP03.PPRW)) {
        Return (\_SB.PC00.RP03.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#03"

  //
  // PCIE Root Port #04
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP04) {
#else
  Scope(\_SB_.PC00.RP04) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA4, 0)) {
        Return (RPA4)
      } Else {
        Return (0x001C0003)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 4)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR4, LTRZ)
        Store (PML4, LMSL)
        Store (PNL4, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x1) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x08),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP04.PPRW)) {
        Return (\_SB.PC00.RP04.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#04"

  //
  // PCIE Root Port #05
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP05) {
#else
  Scope(\_SB_.PC00.RP05) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA5, 0)) {
        Return (RPA5)
      } Else {
        Return (0x001C0004)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 5)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR5, LTRZ)
        Store (PML5, LMSL)
        Store (PNL5, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x2) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x10),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP05.PPRW)) {
        Return (\_SB.PC00.RP05.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#05"

  //
  // PCIE Root Port #06
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP06) {
#else
  Scope(\_SB_.PC00.RP06) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA6, 0)) {
        Return (RPA6)
      } Else {
        Return (0x001C0005)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 6)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR6, LTRZ)
        Store (PML6, LMSL)
        Store (PNL6, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x2) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x20),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP06.PPRW)) {
        Return (\_SB.PC00.RP06.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#06"

  //
  // PCIE Root Port #07
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP07) {
#else
  Scope(\_SB_.PC00.RP07) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA7, 0)) {
        Return (RPA7)
      } Else {
        Return (0x001C0006)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 7)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR7, LTRZ)
        Store (PML7, LMSL)
        Store (PNL7, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x2) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x40),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP07.PPRW)) {
        Return (\_SB.PC00.RP07.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#07"

  //
  // PCIE Root Port #08
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP08) {
#else
  Scope(\_SB_.PC00.RP08) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA8, 0)) {
        Return (RPA8)
      } Else {
        Return (0x001C0007)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 8)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR8, LTRZ)
        Store (PML8, LMSL)
        Store (PNL8, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x2) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR1),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR1,0x80),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP08.PPRW)) {
        Return (\_SB.PC00.RP08.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#08"

  //
  // PCIE Root Port #09
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP09) {
#else
  Scope(\_SB_.PC00.RP09) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPA9, 0)) {
        Return (RPA9)
      } Else {
        Return (0x001D0000)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 9)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTR9, LTRZ)
        Store (PML9, LMSL)
        Store (PNL9, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x4) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x01),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP09.PPRW)) {
        Return (\_SB.PC00.RP09.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#09"

  //
  // PCIE Root Port #10
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP10) {
#else
  Scope(\_SB_.PC00.RP10) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAA, 0)) {
        Return (RPAA)
      } Else {
        Return (0x001D0001)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 10)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRA, LTRZ)
        Store (PMLA, LMSL)
        Store (PNLA, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x4) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x02),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP10.PPRW)) {
        Return (\_SB.PC00.RP10.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#10"

  //
  // PCIE Root Port #11
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP11) {
#else
  Scope(\_SB_.PC00.RP11) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAB, 0)) {
        Return (RPAB)
      } Else {
        Return (0x001D0002)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 11)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRB, LTRZ)
        Store (PMLB, LMSL)
        Store (PNLB, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x4) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x04),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP11.PPRW)) {
        Return (\_SB.PC00.RP11.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#11"

  //
  // PCIE Root Port #12
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP12) {
#else
  Scope(\_SB_.PC00.RP12) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAC, 0)) {
        Return (RPAC)
      } Else {
        Return (0x001D0003)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 12)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRC, LTRZ)
        Store (PMLC, LMSL)
        Store (PNLC, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x4) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x08),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP12.PPRW)) {
        Return (\_SB.PC00.RP12.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#12"

  //
  // PCIE Root Port #13
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP13) {
#else
  Scope(\_SB_.PC00.RP13) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAD, 0)) {
        Return (RPAD)
      } Else {
        Return (0x001D0004)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 13)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRD, LTRZ)
        Store (PMLD, LMSL)
        Store (PNLD, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x8) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x10),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP13.PPRW)) {
        Return (\_SB.PC00.RP13.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#13"

  //
  // PCIE Root Port #14
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP14) {
#else
  Scope(\_SB_.PC00.RP14) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAE, 0)) {
        Return (RPAE)
      } Else {
        Return (0x001D0005)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 14)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRE, LTRZ)
        Store (PMLE, LMSL)
        Store (PNLE, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x8) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x20),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP14.PPRW)) {
        Return (\_SB.PC00.RP14.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#14"

  //
  // PCIE Root Port #15
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP15) {
#else
  Scope(\_SB_.PC00.RP15) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAF, 0)) {
        Return (RPAF)
      } Else {
        Return (0x001D0006)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 15)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRF, LTRZ)
        Store (PMLF, LMSL)
        Store (PNLF, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x8) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x40),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP15.PPRW)) {
        Return (\_SB.PC00.RP15.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#15"

  //
  // PCIE Root Port #16
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device(RP16) {
#else
  Scope(\_SB_.PC00.RP16) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAG, 0)) {
        Return (RPAG)
      } Else {
        Return (0x001D0007)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 16)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRG, LTRZ)
        Store (PMLG, LMSL)
        Store (PNLG, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x8) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR2),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR2,0x80),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP16.PPRW)) {
        Return (\_SB.PC00.RP16.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#16"

  //
  // PCIE Root Port #17
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP17) {
#else
  Scope(\_SB_.PC00.RP17) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAH, 0)) {
        Return (RPAH)
      } Else {
        Return (0x001B0000)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 17)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRH, LTRZ)
        Store (PMLH, LMSL)
        Store (PNLH, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x10) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x01),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP17.PPRW)) {
        Return (\_SB.PC00.RP17.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#17"

  //
  // PCIE Root Port #18
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP18) {
#else
  Scope(\_SB_.PC00.RP18) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAI, 0)) {
        Return (RPAI)
      } Else {
        Return (0x001B0001)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 18)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRI, LTRZ)
        Store (PMLI, LMSL)
        Store (PNLI, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x10) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x02),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP18.PPRW)) {
        Return (\_SB.PC00.RP18.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#18"

  //
  // PCIE Root Port #19
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP19) {
#else
  Scope(\_SB_.PC00.RP19) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAJ, 0)) {
        Return (RPAJ)
      } Else {
        Return (0x001B0002)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 19)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRJ, LTRZ)
        Store (PMLJ, LMSL)
        Store (PNLJ, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x10) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x04),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP19.PPRW)) {
        Return (\_SB.PC00.RP19.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#19"

  //
  // PCIE Root Port #20
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP20) {
#else
  Scope(\_SB_.PC00.RP20) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAK, 0)) {
        Return (RPAK)
      } Else {
        Return (0x001B0003)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 20)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRK, LTRZ)
        Store (PMLK, LMSL)
        Store (PNLK, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x10) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x08),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP20.PPRW)) {
        Return (\_SB.PC00.RP20.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#20"

  //
  // PCIE Root Port #21
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP21) {
#else
  Scope(\_SB_.PC00.RP21) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAL, 0)) {
        Return (RPAL)
      } Else {
        Return (0x001B0004)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 21)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRL, LTRZ)
        Store (PMLL, LMSL)
        Store (PNLL, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x20) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x10),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP21.PPRW)) {
        Return (\_SB.PC00.RP21.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR04)
        }                                          // APIC mode
      }
      Return (PD04)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#21"

  //
  // PCIE Root Port #22
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP22) {
#else
  Scope(\_SB_.PC00.RP22) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAM, 0)) {
        Return (RPAM)
      } Else {
        Return (0x001B0005)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 22)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRM, LTRZ)
        Store (PMLM, LMSL)
        Store (PNLM, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x20) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x20),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP22.PPRW)) {
        Return (\_SB.PC00.RP22.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR05)
        }                                          // APIC mode
      }
      Return (PD05)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#22"

  //
  // PCIE Root Port #23
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP23) {
#else
  Scope(\_SB_.PC00.RP23) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAN, 0)) {
        Return (RPAN)
      } Else {
        Return (0x001B0006)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 23)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRN, LTRZ)
        Store (PMLN, LMSL)
        Store (PNLN, LNSL)
        If(CondRefOf(PINI)) {PINI()}
        If (HBSL & 0x20) {
          Store (1, HBCS)
        }
        If(LAnd(CondRefOf(VMR3),CondRefOf(VMDE))) {
          If(LAnd(LEqual(VMDE,1),LEqual(And(VMR3,0x40),0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include("PchPcieCommon.asl")
    Method(_PRW, 0) {
      If(CondRefOf(\_SB.PC00.RP23.PPRW)) {
        Return (\_SB.PC00.RP23.PPRW())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR06)
        }                                          // APIC mode
      }
      Return (PD06)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#23"

  //
  // PCIE Root Port #24
  //
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
  Device (RP24) {
#else
  Scope(\_SB_.PC00.RP24) {
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_ADR, 0) {
      If (LNotEqual (RPAO, 0)) {
        Return (RPAO)
      } Else {
        Return (0x001B0007)
      }
    }
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
    //
    // Pass LTRx to LTRZ so PchPcieCommon.asl can be reused for PCIes.
    //
    Name (SLOT, 24)
    Method (_INI)
    {
      If(PRES()) {
        Store (LTRO, LTRZ)
        Store (PMLO, LMSL)
        Store (PNLO, LNSL)
        If(CondRefOf(PINI)) {PINI()}

        If(LAnd (CondRefOf (VMR3), CondRefOf (VMDE))) {
          If(LAnd (LEqual (VMDE,1), LEqual (And (VMR3,0x80), 0x01))) {
            Store (1, PRMV)
          }
        }
      }
    }
    Include ("PchPcieCommon.asl")
    Method (_PRW, 0) {
      If (CondRefOf (\_SB.PC00.RP24.PPRW)) {
        Return (\_SB.PC00.RP24.PPRW ())
      }
      Return (GPRW (0x69, 4))                      // can wakeup from S4 state
    }
// AMI_OVERRIDE_START >>> Device RP0X is generated in PCI_TREE.ASL
#if 0
    Method (_PRT, 0) {
      If (CondRefOf (PICM)) {
        If (PICM) {
          Return (AR07)
        }                                          // APIC mode
      }
      Return (PD07)                                // PIC Mode
    }                                              // end _PRT
#endif
// AMI_OVERRIDE_END <<< Device RP0X is generated in PCI_TREE.ASL
  }                                                // end "PCIE Root Port#24"
}
