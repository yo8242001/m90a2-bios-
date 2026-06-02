#undef MIN
#undef MAX
/** @file
  This file contains the SystemAgent SSDT Table ASL code.
  It defines a Global NVS table which exchanges datas between OS
  and BIOS.

 @copyright
  INTEL CONFIDENTIAL
  Copyright 2012 - 2016 Intel Corporation.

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
  "SaSsdt.aml",
  "SSDT",
  0x02,
  "SaSsdt",
  "SaSsdt ",
  0x3000
  )
{
  /** @file
    This file contains the device definition of the System Agent
    ACPI reference code.
    Currently defines the device objects for the
    System Agent PCI Express* ports (PEG), iGfx and other devices.
  
   @copyright
    INTEL CONFIDENTIAL
    Copyright 1999 - 2019 Intel Corporation.
  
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
  
  External(\_SB.PC00, DeviceObj)
  External(\_SB.PC00.GFX0, DeviceObj)
  External(\_SB.PC00.IPU0, DeviceObj)
  External(\_SB.PC00.B0D3, DeviceObj)
  External(\_SB.PC00.PCIC, MethodObj)
  External(\_SB.PC00.PCID, MethodObj)
  External(\_SB.CPID)
  External(\GUMA, IntObj) // Graphic card is UMA or Discrete    //EIP586657[USI][Lenovo-AIO][M90a-2] Some CPUs can¡¦t enter the OS++  
  ///
  /// CPU PCIe Root Port
  ///
  /** @file
    This file contains the CPU PCIe Root Port configuration
  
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
  
    This file contains an 'Intel Peripheral Driver' and is uniquely identified as
    "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
    the terms of your license agreement with Intel or your vendor. This file may
    be modified by the user, subject to additional terms of the license agreement.
  
  @par Specification Reference:
  **/
  External(LTRX) // CPU PCIe Root Port 0 Latency Tolerance Reporting Enable
  External(LTRY) // CPU PCIe Root Port 1 Latency Tolerance Reporting Enable
  External(LTRZ) // CPU PCIe Root Port 2 Latency Tolerance Reporting Enable
  External(LTRW) // CPU PCIe Root Port 3 Latency Tolerance Reporting Enable
  External(SMSL) // CPU PCIe Root Port Latency Tolerance Reporting Max Snoop Latency
  External(SNSL) // CPU PCIe Root Port Latency Tolerance Reporting Max No Snoop Latency
  External(PG0E) // CpuPcieRp0Enable <b>0: Disable</b>; 1: Enable
  External(PG1E) // CpuPcieRp1Enable <b>0: Disable</b>; 1: Enable
  External(PG2E) // CpuPcieRp2Enable <b>0: Disable</b>; 1: Enable
  External(PG3E) // CpuPcieRp3Enable <b>0: Disable</b>; 1: Enable
  External(\_SB.PC00.PEG0, DeviceObj)
  External(\_SB.PC00.PEG0._ADR)
  External(\_SB.PC00.PEG1, DeviceObj)
  External(\_SB.PC00.PEG1._ADR)
  External(\_SB.PC00.PEG2, DeviceObj)
  External(\_SB.PC00.PEG2._ADR)
  External(\_SB.PC00.PEG3, DeviceObj)
  External(\_SB.PC00.PEG3._ADR)
  External(\_SB.PC00.PEG0.PEGP, DeviceObj)
  External(\_SB.PC00.PEG1.PEGP, DeviceObj)
  External(\_SB.PC00.PEG2.PEGP, DeviceObj)
  External(\_SB.PC00.PEG3.PEGP, DeviceObj)
  External(\_SB.PC00.PEG1.PPRW, MethodObj)
  External(\_SB.PC00.PEG2.PPRW, MethodObj)
  External(\_SB.PC00.PEG3.PPRW, MethodObj)
  External(\AR02)
  External(\PD02)
  External(\AR0A)
  External(\PD0A)
  External(\AR0B)
  External(\PD0B)
  External(\AR0C)
  External(\PD0C)
  External(VMDE)
  External(VMCP)
  External(MPGN)
  External(\OBFX)
  External(\OBFY)
  External(\OBFZ)
  External(PINI, MethodObj) // Platform specific PCIe root port initialization.
  
  Scope (\_SB.PC00.PEG0) {
    If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
      Name(SLOT, 0) // CPU PCIe root port index 0 corresponds to PEG60 (0/6/0)
  
      Method (_STA, 0x0, NotSerialized) {
        if(PG0E == 1) { // If CPU PCIe RP0 enabled?
          Return(0x0F)
        }
        Return(0x00)
      }
  
      Name(LTEN, 0)
      Name(LMSL, 0)
      Name(LNSL, 0)
      Name(CPMV, 0) // CPU Rp Mapped under VMD
      Name(OBFS, 0)
  
      Method(_INI)
      {
        If(PRES()) {
          Store (LTRX, LTEN)
          Store (SMSL, LMSL)
          Store (SNSL, LNSL)
          If(CondRefOf(PINI)) {PINI()}
          If(LAnd(CondRefOf(VMCP),CondRefOf(VMDE))) {
            If(LAnd(LEqual(VMDE,1),LEqual(VMCP,1))) {
              Store (1, CPMV)
            }
          }
        }
      }
  
      Method(_PRW, 0) {
       Return(GPRW(0x69, 4)) // can wakeup from S4 state
      }
    
  // AMI_OVERRIDE_START >>> _PRT will be generated by PCI_TREE.ASL
  #if 0
      Method(_PRT,0) {
        If(PICM) {
          Return(AR02)
        } // APIC mode
        Return (PD02) // PIC Mode
      } // end _PRT
  #endif
  // AMI_OVERRIDE_END <<< _PRT will be generated by PCI_TREE.ASL
  
      /** @file
        This file contains the CPU PCIe Root Port configuration
      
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
      
        This file contains an 'Intel Peripheral Driver' and is uniquely identified as
        "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
        the terms of your license agreement with Intel or your vendor. This file may
        be modified by the user, subject to additional terms of the license agreement.
      
      @par Specification Reference:
      **/
      
        External(ECR1)
        External(GPRW, MethodObj)
        External(PICM)
        External(PPBA, MethodObj) // PCIe power budget allocation
        External(UPRD, MethodObj) // PCIe update PERST# assertion delay
        External(\_SB.PC00.PC2M, MethodObj)
      
        OperationRegion(PXCS,SystemMemory,\_SB.PC00.PC2M(_ADR),0x1000)
        Field(PXCS,AnyAcc, NoLock, Preserve)
        {
          Offset(0),
          VDID, 32,
          Offset(0x50), // LCTL - Link Control Register
          L0SE, 1,      // 0, L0s Entry Enabled
          , 3,
          LDIS, 1,
          , 3,
          Offset(0x52), // LSTS - Link Status Register
          , 13,
          LASX, 1,      // 0, Link Active Status
          Offset(0x5A), // SLSTS[7:0] - Slot Status Register
          ABPX, 1,      // 0, Attention Button Pressed
          , 2,
          PDCX, 1,      // 3, Presence Detect Changed
          , 2,
          PDSX, 1,      // 6, Presence Detect State
          , 1,
          Offset(0x60), // RSTS - Root Status Register
          , 16,
          PSPX, 1,      // 16,  PME Status
          Offset(0xA4),
          D3HT, 2,      // Power State
          Offset(0xD8), // 0xD8, MPC - Miscellaneous Port Configuration Register
          , 30,
          HPEX, 1,      // 30,  Hot Plug SCI Enable
          PMEX, 1,      // 31,  Power Management SCI Enable
          Offset(0xE0), // 0xE0, SPR - Scratch Pad Register
          SCB0, 1,      // Sticky Scratch Pad Bit SCB0
          Offset(0xE2), // 0xE2, RPPGEN - Root Port Power Gating Enable
          , 2,
          L23E, 1,       // 2,   L23_Rdy Entry Request (L23ER)
          L23R, 1,       // 3,   L23_Rdy to Detect Transition (L23R2DT)
          Offset(0x248),
          ,       7,
          Q0L2,   1,         //L23_Rdy Entry Request for RTD3
          Q0L0,   1,         //L23 to Detect Transition for RTD3
          Offset(0x324), // 0x324 - PCIEDBG
          , 3,
          LEDM, 1,       // PCIEDBG.DMIL1EDM
          Offset(0x328), // 0x328 - PCIESTS1
          , 24,
          LTSM, 8,
          Offset(0xC20),
          ,       4,
          P0AP,   2,         //AFEOVR.RXSQDETOVR
          Offset(0xC38),
          ,       3,
          P0RM,   1,         //CMNSPARE.PCUNOTL1
        }
        Field(PXCS,AnyAcc, NoLock, WriteAsZeros)
        {
          Offset(0xDC), // 0xDC, SMSCS - SMI/SCI Status Register
          , 30,
          HPSX, 1,      // 30,  Hot Plug SCI Status
          PMSX, 1       // 31,  Power Management SCI Status
        }
      
        //
        // L23D method recovers link from L2 or L3 state. Used for RTD3 flows, right after endpoint is powered up and exits reset.
        // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
        // are proprietary and OS drivers don't know about them.
        //
        Method (L23D, 0, Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            Store(1, Q0L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
            Sleep(16)
            Store(0, Local0)
            /// Wait up to 12 ms for transition to Detect
            While(Q0L0) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            //override "robust squelch mechanism"
            Store (0, P0RM)
      
            //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:0 0xc20 BIT4 = 0 & BIT5 = 0
            Store (0, P0AP)
          } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
          {
            If(LNotEqual(SCB0,0x1)) {
              Return()
            }
            /// Set L23_Rdy to Detect Transition  (L23R2DT)
            Store(1, L23R)
            Store(0, Local0)
            /// Wait for transition to Detect
            While(L23R) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            Store(0,SCB0)
      
            /// Once in Detect, wait up to 124 ms for Link Active (typically happens in under 70ms)
            /// Worst case per PCIe spec from Detect to Link Active is:
            /// 24ms in Detect (12+12), 72ms in Polling (24+48), 28ms in Config (24+2+2+2+2)
            Store(0, Local0)
            While(LEqual(LASX,0)) {
              If(Lgreater(Local0, 8))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
          }
        }
      
        //
        // DL23 method puts link to L2 or L3 state. Used for RTD3 flows, before endpoint is powered down.
        // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
        // are proprietary and OS drivers don't know about them.
        //
        Method (DL23, 0, Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            /// Set L23_Rdy Entry Request (L23ER)
            Store(1, Q0L2)
            Sleep(16)
            Store(0, Local0)
            While(Q0L2) {
            If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            //override "robust squelch mechanism"
            Store (1, P0RM)
      
            //Program AFEOVR.RXSQDETOVR: Set 0:1:0 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
            Store (3, P0AP)
          } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
          {
            Store(1, L23E)
            Sleep(16)
            Store(0, Local0)
            While(L23E) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            Store(1,SCB0)
          }
        }
      
        Name(LTRV, Package(){0,0,0,0})
      
        //
        // Check if root port is present.
        // @return 0: root port is disabled, 1: root port is enabled
        //
        Method(PRES) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return(0)
          } Else {
            Return(1)
          }
        }
      
        //
        // _DSM Device Specific Method
        //
        // Arg0: UUID Unique function identifier
        // Arg1: Integer Revision Level
        // Arg2: Integer Function Index (0 = Return Supported Functions)
        // Arg3: Package Parameters
        Method(_DSM, 4, Serialized) {
          //
          // Switch based on which unique function identifier was passed in
          //
          If (LEqual(Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D"))) {
            //
            // _DSM Definitions for Latency Tolerance Reporting
            //
            // Arguments:
            // Arg0: UUID: E5C937D0-3553-4d7a-9117-EA4D19C3434D
            // Arg1: Revision ID: 3
            // Arg2: Function Index: 0, 6, 8, 9
            // Arg3: Empty Package
            //
            // Switch by function index
            //
            Switch(ToInteger(Arg2)) {
              //
              // Function Index:0
              // Standard query - A bitmask of functions supported
              //
              Case (0) {
                Name(OPTS,Buffer(2){0,0})
                CreateBitField(OPTS,0,FUN0)
                CreateBitField(OPTS,6,FUN6)
                CreateBitField(OPTS,4,FUN4)
                CreateBitField(OPTS,8,FUN8)
                CreateBitField(OPTS,9,FUN9)
                CreateBitField(OPTS,10,FUNA)
                CreateBitField(OPTS,11,FUNB)
      
              If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                Store(1,FUN0)
                Store(0,FUN4)
                if(LEqual(LTEN,1)) {
                  Store(1,Fun6)
                }
      
                If (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                  If(CondRefOf(ECR1)) {
                    if(LEqual(ECR1,1)){
                      if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                        Store(1,Fun8)
                        Store(1,Fun9)
                      }
                    }
                  }
                }
      
                If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                  If(CondRefOf(PPBA)) {
                    Store(1,FUNA)
                  }
                  If(CondRefOf(UPRD)) {
                    Store(1,FUNB)
                  }
                }
                Return (OPTS)
              } Else {
                Store(1,FUN0)
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2 or higher
                  if (LTEN){
                    Store(1,FUN6)
                  }
                  if (OBFS){
                    Store(1,FUN4)
                  }
                }
                if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                  if (ECR1){
                    Store(1,FUN8)
                  }
                  if (ECR1){
                    Store(1,FUN9)
                  }
                }
                If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                  If(CondRefOf(PPBA)) {
                    Store(1,FUNA)
                  }
                  Store(1,FUNB)
                }
                return(OPTS)
                }
              }
      
              //
              // Function Index: 4
              //
              Case(4) {
                If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                  if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                    if (OBFS){
                      Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0}) // OBFF capable, offset 4[08h]
                    } else {
                      Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0})
                    }
                  }
                }
              }
              //
              // Function Index: 6
              // LTR Extended Capability Structure
              //
              Case(6) {
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                if (LTEN){
                  Store(And(ShiftRight(LMSL,10),7), Index(LTRV, 0))
                  Store(And(LMSL,0x3FF), Index(LTRV, 1))
                  Store(And(ShiftRight(LNSL,10),7), Index(LTRV, 2))
                  Store(And(LNSL,0x3FF), Index(LTRV, 3))
                  Return (LTRV)
                } else {
                  Return (0)
                }
              }
              }
              Case(8) { //ECR ACPI additions for FW latency optimizations, DSM for Avoiding Power-On Reset Delay Duplication on Sx Resume
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                      return (1)
                    }
                  }
                }
              }
              Case(9) { //ECR ACPI additions for FW latency optimizations, DSM for Specifying Device Readiness Durations
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                      return(Package(5){50000,Ones,Ones,50000,Ones})
                    }
                  }
                }
              }
              //
              //  Function index 10 - negotiate device auxilary power consumption.
              //
              Case(10) {
                If(CondRefOf(PPBA)) {
                  Return(PPBA(Arg3))
                }
              }
              //
              // Function index 11 update delay between PME_TO_Ack and PERST# assertion
              //
              Case(11) {
                If(CondRefOf(UPRD)) {
                  Return(UPRD(Arg3))
                }
              }
            } // End of switch(Arg2)
          } // End of if
          return (Buffer() {0x00})
        } // End of _DSM
      
      
        Method(_PS0,0,Serialized)
        {
          If (LEqual(HPEX, 1)) {
            Store(0, HPEX) // Disable Hot Plug SCI
            Store(1, HPSX) // Clear Hot Plug SCI status
          }
          If (LEqual (PMEX, 1)) {
            Store(0, PMEX) // Disable Power Management SCI
            Store(1, PMSX) // Clear Power Management SCI status
          }
        }
        Method(_PS3,0,Serialized)
        {
          If (LEqual (HPEX, 0)) {
            Store(1, HPEX) // Enable Hot Plug SCI
            Store(1, HPSX) // Clear Hot Plug SCI status
          }
          If (LEqual(PMEX, 0)) {
            Store(1, PMEX) // Enable Power Management SCI
            Store(1, PMSX) // Clear Power Management SCI status
          }
        }
      
        Method (_DSD, 0) {
          If(CondRefOf(PINI)) {
            Return (
              Package () {
                ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
                Package () {
                  Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
                },
                // This _DSD object informs Windows PCIe bus driver that
                // this root ports supports auxilary power budgeting.
                ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
                Package () {
                }
              }
            ) //End of Return ()
          } else {
            Return (
              Package () {
                ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
                Package () {
                  Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
                }
              }
            ) // End of Return ()
          }
        }
      
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          OperationRegion(PEGR,PCI_Config,0xC0,0x30)
          Field(PEGR,DWordAcc,NoLock,Preserve) {
            ,16,
            PSTS, 1,     // PME Status
            offset (44),
            GENG, 1,     // General Message GPE Enable
            ,1,          // Reserved
            PMEG, 1,     // PME GPE Enable
          }
        }
        //
        // PCI_EXP_STS Handler for PCIE Root Port
        //
        Method(HPME,0,Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            //
            // Clear PME status bit
            //
            Store(1,PSTS)
          }
          If(LAnd(LNotEqual(VDID,0xFFFFFFFF), LEqual(PMSX,1))) { //if port exists and has PME SCI Status set...
            Store(1,PMSX) // clear rootport's PME SCI status
            Store(1,PSPX) // consume one pending PME status to prevent it from blocking the queue
            Return(0x01)
          }
          Return(0x00)
        }
      
        //
        // Sub-Method of _L61 Hot-Plug event
        // _L61 event handler should invoke this method to support HotPlug wake event from PEG RP
        //
        Method(HPEV,0,Serialized) {
          If(LAnd(LNotEqual(VDID,0xFFFFFFFF), HPSX)) {
            // Clear HotPlug SCI event status
            Store(1, HPSX)
      
            If(LEqual(PDCX, 1)) {
              // Clear Presence Detect Changed
              Store(1,PDCX)
      
              If(LEqual(PDSX, 0)) {
                // The PCI Express slot is empty, so disable L0s on hot unplug
                //
                Store(0,L0SE)
              }
              // Perform proper notification
              // to the OS.
              Notify(^,0)
            }
          }
        }

    }
  } // PEG0 scope end
  
  Scope (\_SB.PC00.PEG1) {
  
    Name(SLOT, 1) // CPU PCIe root port index 1 corresponds to PEG10 (0/1/0)
  
    Method (_STA, 0x0, NotSerialized) {
      if(PG1E == 1) { // If CPU PCIe RP1 enabled?
        Return(0x0F)
      }
      Return(0x00)
    }
  
    Name(LTEN, 0)
    Name(LMSL, 0)
    Name(LNSL, 0)
    Name(OBFS, 0)
  
    Method(_INI)
    {
      If(PRES()) {
        Store (LTRY, LTEN)
        Store (SMSL, LMSL)
        Store (SNSL, LNSL)
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          Store (OBFX, OBFS)
        }
        If(CondRefOf(PINI)) {PINI()}
      }
    }
  
    Method(_PRW, 0) {
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        If (CondRefOf(\_SB.PC00.PEG1.PPRW)) {
          Return (\_SB.PC00.PEG1.PPRW())
        }
      }
      Return(GPRW(0x69, 4)) // can wakeup from S4 state
    }
    
  // AMI_OVERRIDE_START >>> _PRT will be generated by PCI_TREE.ASL
  #if 0
    Method(_PRT,0) {
      If(PICM) {
        Return(AR02)
      } // APIC mode
      Return (PD02) // PIC Mode
    } // end _PRT
  #endif
  // AMI_OVERRIDE_END <<< _PRT will be generated by PCI_TREE.ASL
  
    /** @file
      This file contains the CPU PCIe Root Port configuration
    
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
    
      This file contains an 'Intel Peripheral Driver' and is uniquely identified as
      "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
      the terms of your license agreement with Intel or your vendor. This file may
      be modified by the user, subject to additional terms of the license agreement.
    
    @par Specification Reference:
    **/
    
      External(ECR1)
      External(GPRW, MethodObj)
      External(PICM)
      External(PPBA, MethodObj) // PCIe power budget allocation
      External(UPRD, MethodObj) // PCIe update PERST# assertion delay
      External(\_SB.PC00.PC2M, MethodObj)
    
      OperationRegion(PXCS,SystemMemory,\_SB.PC00.PC2M(_ADR),0x1000)
      Field(PXCS,AnyAcc, NoLock, Preserve)
      {
        Offset(0),
        VDID, 32,
        Offset(0x50), // LCTL - Link Control Register
        L0SE, 1,      // 0, L0s Entry Enabled
        , 3,
        LDIS, 1,
        , 3,
        Offset(0x52), // LSTS - Link Status Register
        , 13,
        LASX, 1,      // 0, Link Active Status
        Offset(0x5A), // SLSTS[7:0] - Slot Status Register
        ABPX, 1,      // 0, Attention Button Pressed
        , 2,
        PDCX, 1,      // 3, Presence Detect Changed
        , 2,
        PDSX, 1,      // 6, Presence Detect State
        , 1,
        Offset(0x60), // RSTS - Root Status Register
        , 16,
        PSPX, 1,      // 16,  PME Status
        Offset(0xA4),
        D3HT, 2,      // Power State
        Offset(0xD8), // 0xD8, MPC - Miscellaneous Port Configuration Register
        , 30,
        HPEX, 1,      // 30,  Hot Plug SCI Enable
        PMEX, 1,      // 31,  Power Management SCI Enable
        Offset(0xE0), // 0xE0, SPR - Scratch Pad Register
        SCB0, 1,      // Sticky Scratch Pad Bit SCB0
        Offset(0xE2), // 0xE2, RPPGEN - Root Port Power Gating Enable
        , 2,
        L23E, 1,       // 2,   L23_Rdy Entry Request (L23ER)
        L23R, 1,       // 3,   L23_Rdy to Detect Transition (L23R2DT)
        Offset(0x248),
        ,       7,
        Q0L2,   1,         //L23_Rdy Entry Request for RTD3
        Q0L0,   1,         //L23 to Detect Transition for RTD3
        Offset(0x324), // 0x324 - PCIEDBG
        , 3,
        LEDM, 1,       // PCIEDBG.DMIL1EDM
        Offset(0x328), // 0x328 - PCIESTS1
        , 24,
        LTSM, 8,
        Offset(0xC20),
        ,       4,
        P0AP,   2,         //AFEOVR.RXSQDETOVR
        Offset(0xC38),
        ,       3,
        P0RM,   1,         //CMNSPARE.PCUNOTL1
      }
      Field(PXCS,AnyAcc, NoLock, WriteAsZeros)
      {
        Offset(0xDC), // 0xDC, SMSCS - SMI/SCI Status Register
        , 30,
        HPSX, 1,      // 30,  Hot Plug SCI Status
        PMSX, 1       // 31,  Power Management SCI Status
      }
    
      //
      // L23D method recovers link from L2 or L3 state. Used for RTD3 flows, right after endpoint is powered up and exits reset.
      // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
      // are proprietary and OS drivers don't know about them.
      //
      Method (L23D, 0, Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          Store(1, Q0L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
          Sleep(16)
          Store(0, Local0)
          /// Wait up to 12 ms for transition to Detect
          While(Q0L0) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          //override "robust squelch mechanism"
          Store (0, P0RM)
    
          //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:0 0xc20 BIT4 = 0 & BIT5 = 0
          Store (0, P0AP)
        } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
        {
          If(LNotEqual(SCB0,0x1)) {
            Return()
          }
          /// Set L23_Rdy to Detect Transition  (L23R2DT)
          Store(1, L23R)
          Store(0, Local0)
          /// Wait for transition to Detect
          While(L23R) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          Store(0,SCB0)
    
          /// Once in Detect, wait up to 124 ms for Link Active (typically happens in under 70ms)
          /// Worst case per PCIe spec from Detect to Link Active is:
          /// 24ms in Detect (12+12), 72ms in Polling (24+48), 28ms in Config (24+2+2+2+2)
          Store(0, Local0)
          While(LEqual(LASX,0)) {
            If(Lgreater(Local0, 8))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
        }
      }
    
      //
      // DL23 method puts link to L2 or L3 state. Used for RTD3 flows, before endpoint is powered down.
      // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
      // are proprietary and OS drivers don't know about them.
      //
      Method (DL23, 0, Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          /// Set L23_Rdy Entry Request (L23ER)
          Store(1, Q0L2)
          Sleep(16)
          Store(0, Local0)
          While(Q0L2) {
          If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          //override "robust squelch mechanism"
          Store (1, P0RM)
    
          //Program AFEOVR.RXSQDETOVR: Set 0:1:0 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
          Store (3, P0AP)
        } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
        {
          Store(1, L23E)
          Sleep(16)
          Store(0, Local0)
          While(L23E) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          Store(1,SCB0)
        }
      }
    
      Name(LTRV, Package(){0,0,0,0})
    
      //
      // Check if root port is present.
      // @return 0: root port is disabled, 1: root port is enabled
      //
      Method(PRES) {
        If (LEqual (VDID, 0xFFFFFFFF)) {
          Return(0)
        } Else {
          Return(1)
        }
      }
    
      //
      // _DSM Device Specific Method
      //
      // Arg0: UUID Unique function identifier
      // Arg1: Integer Revision Level
      // Arg2: Integer Function Index (0 = Return Supported Functions)
      // Arg3: Package Parameters
      Method(_DSM, 4, Serialized) {
        //
        // Switch based on which unique function identifier was passed in
        //
        If (LEqual(Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D"))) {
          //
          // _DSM Definitions for Latency Tolerance Reporting
          //
          // Arguments:
          // Arg0: UUID: E5C937D0-3553-4d7a-9117-EA4D19C3434D
          // Arg1: Revision ID: 3
          // Arg2: Function Index: 0, 6, 8, 9
          // Arg3: Empty Package
          //
          // Switch by function index
          //
          Switch(ToInteger(Arg2)) {
            //
            // Function Index:0
            // Standard query - A bitmask of functions supported
            //
            Case (0) {
              Name(OPTS,Buffer(2){0,0})
              CreateBitField(OPTS,0,FUN0)
              CreateBitField(OPTS,6,FUN6)
              CreateBitField(OPTS,4,FUN4)
              CreateBitField(OPTS,8,FUN8)
              CreateBitField(OPTS,9,FUN9)
              CreateBitField(OPTS,10,FUNA)
              CreateBitField(OPTS,11,FUNB)
    
            If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
              Store(1,FUN0)
              Store(0,FUN4)
              if(LEqual(LTEN,1)) {
                Store(1,Fun6)
              }
    
              If (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                      Store(1,Fun8)
                      Store(1,Fun9)
                    }
                  }
                }
              }
    
              If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                If(CondRefOf(PPBA)) {
                  Store(1,FUNA)
                }
                If(CondRefOf(UPRD)) {
                  Store(1,FUNB)
                }
              }
              Return (OPTS)
            } Else {
              Store(1,FUN0)
              if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2 or higher
                if (LTEN){
                  Store(1,FUN6)
                }
                if (OBFS){
                  Store(1,FUN4)
                }
              }
              if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                if (ECR1){
                  Store(1,FUN8)
                }
                if (ECR1){
                  Store(1,FUN9)
                }
              }
              If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                If(CondRefOf(PPBA)) {
                  Store(1,FUNA)
                }
                Store(1,FUNB)
              }
              return(OPTS)
              }
            }
    
            //
            // Function Index: 4
            //
            Case(4) {
              If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                  if (OBFS){
                    Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0}) // OBFF capable, offset 4[08h]
                  } else {
                    Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0})
                  }
                }
              }
            }
            //
            // Function Index: 6
            // LTR Extended Capability Structure
            //
            Case(6) {
              if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
              if (LTEN){
                Store(And(ShiftRight(LMSL,10),7), Index(LTRV, 0))
                Store(And(LMSL,0x3FF), Index(LTRV, 1))
                Store(And(ShiftRight(LNSL,10),7), Index(LTRV, 2))
                Store(And(LNSL,0x3FF), Index(LTRV, 3))
                Return (LTRV)
              } else {
                Return (0)
              }
            }
            }
            Case(8) { //ECR ACPI additions for FW latency optimizations, DSM for Avoiding Power-On Reset Delay Duplication on Sx Resume
              If(CondRefOf(ECR1)) {
                if(LEqual(ECR1,1)){
                  if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                    return (1)
                  }
                }
              }
            }
            Case(9) { //ECR ACPI additions for FW latency optimizations, DSM for Specifying Device Readiness Durations
              If(CondRefOf(ECR1)) {
                if(LEqual(ECR1,1)){
                  if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                    return(Package(5){50000,Ones,Ones,50000,Ones})
                  }
                }
              }
            }
            //
            //  Function index 10 - negotiate device auxilary power consumption.
            //
            Case(10) {
              If(CondRefOf(PPBA)) {
                Return(PPBA(Arg3))
              }
            }
            //
            // Function index 11 update delay between PME_TO_Ack and PERST# assertion
            //
            Case(11) {
              If(CondRefOf(UPRD)) {
                Return(UPRD(Arg3))
              }
            }
          } // End of switch(Arg2)
        } // End of if
        return (Buffer() {0x00})
      } // End of _DSM
    
    
      Method(_PS0,0,Serialized)
      {
        If (LEqual(HPEX, 1)) {
          Store(0, HPEX) // Disable Hot Plug SCI
          Store(1, HPSX) // Clear Hot Plug SCI status
        }
        If (LEqual (PMEX, 1)) {
          Store(0, PMEX) // Disable Power Management SCI
          Store(1, PMSX) // Clear Power Management SCI status
        }
      }
      Method(_PS3,0,Serialized)
      {
        If (LEqual (HPEX, 0)) {
          Store(1, HPEX) // Enable Hot Plug SCI
          Store(1, HPSX) // Clear Hot Plug SCI status
        }
        If (LEqual(PMEX, 0)) {
          Store(1, PMEX) // Enable Power Management SCI
          Store(1, PMSX) // Clear Power Management SCI status
        }
      }
    
      Method (_DSD, 0) {
        If(CondRefOf(PINI)) {
          Return (
            Package () {
              ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
              Package () {
                Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
              },
              // This _DSD object informs Windows PCIe bus driver that
              // this root ports supports auxilary power budgeting.
              ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
              Package () {
              }
            }
          ) //End of Return ()
        } else {
          Return (
            Package () {
              ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
              Package () {
                Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
              }
            }
          ) // End of Return ()
        }
      }
    
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        OperationRegion(PEGR,PCI_Config,0xC0,0x30)
        Field(PEGR,DWordAcc,NoLock,Preserve) {
          ,16,
          PSTS, 1,     // PME Status
          offset (44),
          GENG, 1,     // General Message GPE Enable
          ,1,          // Reserved
          PMEG, 1,     // PME GPE Enable
        }
      }
      //
      // PCI_EXP_STS Handler for PCIE Root Port
      //
      Method(HPME,0,Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          //
          // Clear PME status bit
          //
          Store(1,PSTS)
        }
        If(LAnd(LNotEqual(VDID,0xFFFFFFFF), LEqual(PMSX,1))) { //if port exists and has PME SCI Status set...
          Store(1,PMSX) // clear rootport's PME SCI status
          Store(1,PSPX) // consume one pending PME status to prevent it from blocking the queue
          Return(0x01)
        }
        Return(0x00)
      }
    
      //
      // Sub-Method of _L61 Hot-Plug event
      // _L61 event handler should invoke this method to support HotPlug wake event from PEG RP
      //
      Method(HPEV,0,Serialized) {
        If(LAnd(LNotEqual(VDID,0xFFFFFFFF), HPSX)) {
          // Clear HotPlug SCI event status
          Store(1, HPSX)
    
          If(LEqual(PDCX, 1)) {
            // Clear Presence Detect Changed
            Store(1,PDCX)
    
            If(LEqual(PDSX, 0)) {
              // The PCI Express slot is empty, so disable L0s on hot unplug
              //
              Store(0,L0SE)
            }
            // Perform proper notification
            // to the OS.
            Notify(^,0)
          }
        }
      }

  } // PEG1 scope end
  
  Scope (\_SB.PC00.PEG2) {
  
    Name(SLOT, 2) // CPU PCIe root port index 2 corresponds to PEG11 (0/1/1)
  
    Method (_STA, 0x0, NotSerialized) {
      if(PG2E == 1) { // If CPU PCIe RP2 enabled?
        Return(0x0F)
      }
      Return(0x00)
    }
  
    Name(LTEN, 0)
    Name(LMSL, 0)
    Name(LNSL, 0)
    Name(OBFS, 0)
  
    Method(_INI)
    {
      If(PRES()) {
        Store (LTRZ, LTEN)
        Store (SMSL, LMSL)
        Store (SNSL, LNSL)
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          Store (OBFY, OBFS)
        }
        If(CondRefOf(PINI)) {PINI()}
      }
    }
  
    Method(_PRW, 0) {
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        If (CondRefOf(\_SB.PC00.PEG2.PPRW)) {
          Return (\_SB.PC00.PEG2.PPRW())
        }
      }
      Return(GPRW(0x69, 4)) // can wakeup from S4 state
    }
    
  // AMI_OVERRIDE_START >>> _PRT will be generated by PCI_TREE.ASL
  #if 0
    Method(_PRT,0) {
      If(PICM) {
        Return(AR0A)
      } // APIC mode
      Return (PD0A) // PIC Mode
    } // end _PRT
  #endif
  // AMI_OVERRIDE_END <<< _PRT will be generated by PCI_TREE.ASL
  
    /** @file
      This file contains the CPU PCIe Root Port configuration
    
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
    
      This file contains an 'Intel Peripheral Driver' and is uniquely identified as
      "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
      the terms of your license agreement with Intel or your vendor. This file may
      be modified by the user, subject to additional terms of the license agreement.
    
    @par Specification Reference:
    **/
    
      External(ECR1)
      External(GPRW, MethodObj)
      External(PICM)
      External(PPBA, MethodObj) // PCIe power budget allocation
      External(UPRD, MethodObj) // PCIe update PERST# assertion delay
      External(\_SB.PC00.PC2M, MethodObj)
    
      OperationRegion(PXCS,SystemMemory,\_SB.PC00.PC2M(_ADR),0x1000)
      Field(PXCS,AnyAcc, NoLock, Preserve)
      {
        Offset(0),
        VDID, 32,
        Offset(0x50), // LCTL - Link Control Register
        L0SE, 1,      // 0, L0s Entry Enabled
        , 3,
        LDIS, 1,
        , 3,
        Offset(0x52), // LSTS - Link Status Register
        , 13,
        LASX, 1,      // 0, Link Active Status
        Offset(0x5A), // SLSTS[7:0] - Slot Status Register
        ABPX, 1,      // 0, Attention Button Pressed
        , 2,
        PDCX, 1,      // 3, Presence Detect Changed
        , 2,
        PDSX, 1,      // 6, Presence Detect State
        , 1,
        Offset(0x60), // RSTS - Root Status Register
        , 16,
        PSPX, 1,      // 16,  PME Status
        Offset(0xA4),
        D3HT, 2,      // Power State
        Offset(0xD8), // 0xD8, MPC - Miscellaneous Port Configuration Register
        , 30,
        HPEX, 1,      // 30,  Hot Plug SCI Enable
        PMEX, 1,      // 31,  Power Management SCI Enable
        Offset(0xE0), // 0xE0, SPR - Scratch Pad Register
        SCB0, 1,      // Sticky Scratch Pad Bit SCB0
        Offset(0xE2), // 0xE2, RPPGEN - Root Port Power Gating Enable
        , 2,
        L23E, 1,       // 2,   L23_Rdy Entry Request (L23ER)
        L23R, 1,       // 3,   L23_Rdy to Detect Transition (L23R2DT)
        Offset(0x248),
        ,       7,
        Q0L2,   1,         //L23_Rdy Entry Request for RTD3
        Q0L0,   1,         //L23 to Detect Transition for RTD3
        Offset(0x324), // 0x324 - PCIEDBG
        , 3,
        LEDM, 1,       // PCIEDBG.DMIL1EDM
        Offset(0x328), // 0x328 - PCIESTS1
        , 24,
        LTSM, 8,
        Offset(0xC20),
        ,       4,
        P0AP,   2,         //AFEOVR.RXSQDETOVR
        Offset(0xC38),
        ,       3,
        P0RM,   1,         //CMNSPARE.PCUNOTL1
      }
      Field(PXCS,AnyAcc, NoLock, WriteAsZeros)
      {
        Offset(0xDC), // 0xDC, SMSCS - SMI/SCI Status Register
        , 30,
        HPSX, 1,      // 30,  Hot Plug SCI Status
        PMSX, 1       // 31,  Power Management SCI Status
      }
    
      //
      // L23D method recovers link from L2 or L3 state. Used for RTD3 flows, right after endpoint is powered up and exits reset.
      // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
      // are proprietary and OS drivers don't know about them.
      //
      Method (L23D, 0, Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          Store(1, Q0L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
          Sleep(16)
          Store(0, Local0)
          /// Wait up to 12 ms for transition to Detect
          While(Q0L0) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          //override "robust squelch mechanism"
          Store (0, P0RM)
    
          //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:0 0xc20 BIT4 = 0 & BIT5 = 0
          Store (0, P0AP)
        } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
        {
          If(LNotEqual(SCB0,0x1)) {
            Return()
          }
          /// Set L23_Rdy to Detect Transition  (L23R2DT)
          Store(1, L23R)
          Store(0, Local0)
          /// Wait for transition to Detect
          While(L23R) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          Store(0,SCB0)
    
          /// Once in Detect, wait up to 124 ms for Link Active (typically happens in under 70ms)
          /// Worst case per PCIe spec from Detect to Link Active is:
          /// 24ms in Detect (12+12), 72ms in Polling (24+48), 28ms in Config (24+2+2+2+2)
          Store(0, Local0)
          While(LEqual(LASX,0)) {
            If(Lgreater(Local0, 8))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
        }
      }
    
      //
      // DL23 method puts link to L2 or L3 state. Used for RTD3 flows, before endpoint is powered down.
      // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
      // are proprietary and OS drivers don't know about them.
      //
      Method (DL23, 0, Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          /// Set L23_Rdy Entry Request (L23ER)
          Store(1, Q0L2)
          Sleep(16)
          Store(0, Local0)
          While(Q0L2) {
          If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          //override "robust squelch mechanism"
          Store (1, P0RM)
    
          //Program AFEOVR.RXSQDETOVR: Set 0:1:0 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
          Store (3, P0AP)
        } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
        {
          Store(1, L23E)
          Sleep(16)
          Store(0, Local0)
          While(L23E) {
            If(Lgreater(Local0, 4))
            {
              Break
            }
            Sleep(16)
            Increment(Local0)
          }
          Store(1,SCB0)
        }
      }
    
      Name(LTRV, Package(){0,0,0,0})
    
      //
      // Check if root port is present.
      // @return 0: root port is disabled, 1: root port is enabled
      //
      Method(PRES) {
        If (LEqual (VDID, 0xFFFFFFFF)) {
          Return(0)
        } Else {
          Return(1)
        }
      }
    
      //
      // _DSM Device Specific Method
      //
      // Arg0: UUID Unique function identifier
      // Arg1: Integer Revision Level
      // Arg2: Integer Function Index (0 = Return Supported Functions)
      // Arg3: Package Parameters
      Method(_DSM, 4, Serialized) {
        //
        // Switch based on which unique function identifier was passed in
        //
        If (LEqual(Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D"))) {
          //
          // _DSM Definitions for Latency Tolerance Reporting
          //
          // Arguments:
          // Arg0: UUID: E5C937D0-3553-4d7a-9117-EA4D19C3434D
          // Arg1: Revision ID: 3
          // Arg2: Function Index: 0, 6, 8, 9
          // Arg3: Empty Package
          //
          // Switch by function index
          //
          Switch(ToInteger(Arg2)) {
            //
            // Function Index:0
            // Standard query - A bitmask of functions supported
            //
            Case (0) {
              Name(OPTS,Buffer(2){0,0})
              CreateBitField(OPTS,0,FUN0)
              CreateBitField(OPTS,6,FUN6)
              CreateBitField(OPTS,4,FUN4)
              CreateBitField(OPTS,8,FUN8)
              CreateBitField(OPTS,9,FUN9)
              CreateBitField(OPTS,10,FUNA)
              CreateBitField(OPTS,11,FUNB)
    
            If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
              Store(1,FUN0)
              Store(0,FUN4)
              if(LEqual(LTEN,1)) {
                Store(1,Fun6)
              }
    
              If (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                      Store(1,Fun8)
                      Store(1,Fun9)
                    }
                  }
                }
              }
    
              If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                If(CondRefOf(PPBA)) {
                  Store(1,FUNA)
                }
                If(CondRefOf(UPRD)) {
                  Store(1,FUNB)
                }
              }
              Return (OPTS)
            } Else {
              Store(1,FUN0)
              if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2 or higher
                if (LTEN){
                  Store(1,FUN6)
                }
                if (OBFS){
                  Store(1,FUN4)
                }
              }
              if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                if (ECR1){
                  Store(1,FUN8)
                }
                if (ECR1){
                  Store(1,FUN9)
                }
              }
              If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                If(CondRefOf(PPBA)) {
                  Store(1,FUNA)
                }
                Store(1,FUNB)
              }
              return(OPTS)
              }
            }
    
            //
            // Function Index: 4
            //
            Case(4) {
              If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                  if (OBFS){
                    Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0}) // OBFF capable, offset 4[08h]
                  } else {
                    Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0})
                  }
                }
              }
            }
            //
            // Function Index: 6
            // LTR Extended Capability Structure
            //
            Case(6) {
              if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
              if (LTEN){
                Store(And(ShiftRight(LMSL,10),7), Index(LTRV, 0))
                Store(And(LMSL,0x3FF), Index(LTRV, 1))
                Store(And(ShiftRight(LNSL,10),7), Index(LTRV, 2))
                Store(And(LNSL,0x3FF), Index(LTRV, 3))
                Return (LTRV)
              } else {
                Return (0)
              }
            }
            }
            Case(8) { //ECR ACPI additions for FW latency optimizations, DSM for Avoiding Power-On Reset Delay Duplication on Sx Resume
              If(CondRefOf(ECR1)) {
                if(LEqual(ECR1,1)){
                  if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                    return (1)
                  }
                }
              }
            }
            Case(9) { //ECR ACPI additions for FW latency optimizations, DSM for Specifying Device Readiness Durations
              If(CondRefOf(ECR1)) {
                if(LEqual(ECR1,1)){
                  if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                    return(Package(5){50000,Ones,Ones,50000,Ones})
                  }
                }
              }
            }
            //
            //  Function index 10 - negotiate device auxilary power consumption.
            //
            Case(10) {
              If(CondRefOf(PPBA)) {
                Return(PPBA(Arg3))
              }
            }
            //
            // Function index 11 update delay between PME_TO_Ack and PERST# assertion
            //
            Case(11) {
              If(CondRefOf(UPRD)) {
                Return(UPRD(Arg3))
              }
            }
          } // End of switch(Arg2)
        } // End of if
        return (Buffer() {0x00})
      } // End of _DSM
    
    
      Method(_PS0,0,Serialized)
      {
        If (LEqual(HPEX, 1)) {
          Store(0, HPEX) // Disable Hot Plug SCI
          Store(1, HPSX) // Clear Hot Plug SCI status
        }
        If (LEqual (PMEX, 1)) {
          Store(0, PMEX) // Disable Power Management SCI
          Store(1, PMSX) // Clear Power Management SCI status
        }
      }
      Method(_PS3,0,Serialized)
      {
        If (LEqual (HPEX, 0)) {
          Store(1, HPEX) // Enable Hot Plug SCI
          Store(1, HPSX) // Clear Hot Plug SCI status
        }
        If (LEqual(PMEX, 0)) {
          Store(1, PMEX) // Enable Power Management SCI
          Store(1, PMSX) // Clear Power Management SCI status
        }
      }
    
      Method (_DSD, 0) {
        If(CondRefOf(PINI)) {
          Return (
            Package () {
              ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
              Package () {
                Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
              },
              // This _DSD object informs Windows PCIe bus driver that
              // this root ports supports auxilary power budgeting.
              ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
              Package () {
              }
            }
          ) //End of Return ()
        } else {
          Return (
            Package () {
              ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
              Package () {
                Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
              }
            }
          ) // End of Return ()
        }
      }
    
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        OperationRegion(PEGR,PCI_Config,0xC0,0x30)
        Field(PEGR,DWordAcc,NoLock,Preserve) {
          ,16,
          PSTS, 1,     // PME Status
          offset (44),
          GENG, 1,     // General Message GPE Enable
          ,1,          // Reserved
          PMEG, 1,     // PME GPE Enable
        }
      }
      //
      // PCI_EXP_STS Handler for PCIE Root Port
      //
      Method(HPME,0,Serialized) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          //
          // Clear PME status bit
          //
          Store(1,PSTS)
        }
        If(LAnd(LNotEqual(VDID,0xFFFFFFFF), LEqual(PMSX,1))) { //if port exists and has PME SCI Status set...
          Store(1,PMSX) // clear rootport's PME SCI status
          Store(1,PSPX) // consume one pending PME status to prevent it from blocking the queue
          Return(0x01)
        }
        Return(0x00)
      }
    
      //
      // Sub-Method of _L61 Hot-Plug event
      // _L61 event handler should invoke this method to support HotPlug wake event from PEG RP
      //
      Method(HPEV,0,Serialized) {
        If(LAnd(LNotEqual(VDID,0xFFFFFFFF), HPSX)) {
          // Clear HotPlug SCI event status
          Store(1, HPSX)
    
          If(LEqual(PDCX, 1)) {
            // Clear Presence Detect Changed
            Store(1,PDCX)
    
            If(LEqual(PDSX, 0)) {
              // The PCI Express slot is empty, so disable L0s on hot unplug
              //
              Store(0,L0SE)
            }
            // Perform proper notification
            // to the OS.
            Notify(^,0)
          }
        }
      }

  } // PEG2 scope end
  
  If (CondRefOf(\_SB.PC00.PEG3)) {
    Scope (\_SB.PC00.PEG3) {
  
      Name(SLOT, 3) // CPU PCIe root port index 3 corresponds to PEG12 (0/1/2)
  
      Method (_STA, 0x0, NotSerialized) {
        if(PG3E == 1) { // If CPU PCIe RP3 enabled?
          Return(0x0F)
        }
        Return(0x00)
      }
  
      Name(LTEN, 0)
      Name(LMSL, 0)
      Name(LNSL, 0)
      Name(OBFS, 0)
  
      Method(_INI)
      {
        If(PRES()) {
          Store (LTRW, LTEN)
          Store (SMSL, LMSL)
          Store (SNSL, LNSL)
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            Store (OBFZ, OBFS)
          }
          If(CondRefOf(PINI)) {PINI()}
        }
      }
  
      Method(_PRW, 0) {
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          If (CondRefOf(\_SB.PC00.PEG3.PPRW)) {
            Return (\_SB.PC00.PEG3.PPRW())
          }
        }
        Return(GPRW(0x69, 4)) // can wakeup from S4 state
      }
      
  // AMI_OVERRIDE_START >>> _PRT will be generated by PCI_TREE.ASL
  #if 0
      Method(_PRT,0) {
        If(PICM) {
          Return(AR0B)
        } // APIC mode
        Return (PD0B) // PIC Mode
      } // end _PRT
  #endif
  // AMI_OVERRIDE_END <<< _PRT will be generated by PCI_TREE.ASL
  
      /** @file
        This file contains the CPU PCIe Root Port configuration
      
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
      
        This file contains an 'Intel Peripheral Driver' and is uniquely identified as
        "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
        the terms of your license agreement with Intel or your vendor. This file may
        be modified by the user, subject to additional terms of the license agreement.
      
      @par Specification Reference:
      **/
      
        External(ECR1)
        External(GPRW, MethodObj)
        External(PICM)
        External(PPBA, MethodObj) // PCIe power budget allocation
        External(UPRD, MethodObj) // PCIe update PERST# assertion delay
        External(\_SB.PC00.PC2M, MethodObj)
      
        OperationRegion(PXCS,SystemMemory,\_SB.PC00.PC2M(_ADR),0x1000)
        Field(PXCS,AnyAcc, NoLock, Preserve)
        {
          Offset(0),
          VDID, 32,
          Offset(0x50), // LCTL - Link Control Register
          L0SE, 1,      // 0, L0s Entry Enabled
          , 3,
          LDIS, 1,
          , 3,
          Offset(0x52), // LSTS - Link Status Register
          , 13,
          LASX, 1,      // 0, Link Active Status
          Offset(0x5A), // SLSTS[7:0] - Slot Status Register
          ABPX, 1,      // 0, Attention Button Pressed
          , 2,
          PDCX, 1,      // 3, Presence Detect Changed
          , 2,
          PDSX, 1,      // 6, Presence Detect State
          , 1,
          Offset(0x60), // RSTS - Root Status Register
          , 16,
          PSPX, 1,      // 16,  PME Status
          Offset(0xA4),
          D3HT, 2,      // Power State
          Offset(0xD8), // 0xD8, MPC - Miscellaneous Port Configuration Register
          , 30,
          HPEX, 1,      // 30,  Hot Plug SCI Enable
          PMEX, 1,      // 31,  Power Management SCI Enable
          Offset(0xE0), // 0xE0, SPR - Scratch Pad Register
          SCB0, 1,      // Sticky Scratch Pad Bit SCB0
          Offset(0xE2), // 0xE2, RPPGEN - Root Port Power Gating Enable
          , 2,
          L23E, 1,       // 2,   L23_Rdy Entry Request (L23ER)
          L23R, 1,       // 3,   L23_Rdy to Detect Transition (L23R2DT)
          Offset(0x248),
          ,       7,
          Q0L2,   1,         //L23_Rdy Entry Request for RTD3
          Q0L0,   1,         //L23 to Detect Transition for RTD3
          Offset(0x324), // 0x324 - PCIEDBG
          , 3,
          LEDM, 1,       // PCIEDBG.DMIL1EDM
          Offset(0x328), // 0x328 - PCIESTS1
          , 24,
          LTSM, 8,
          Offset(0xC20),
          ,       4,
          P0AP,   2,         //AFEOVR.RXSQDETOVR
          Offset(0xC38),
          ,       3,
          P0RM,   1,         //CMNSPARE.PCUNOTL1
        }
        Field(PXCS,AnyAcc, NoLock, WriteAsZeros)
        {
          Offset(0xDC), // 0xDC, SMSCS - SMI/SCI Status Register
          , 30,
          HPSX, 1,      // 30,  Hot Plug SCI Status
          PMSX, 1       // 31,  Power Management SCI Status
        }
      
        //
        // L23D method recovers link from L2 or L3 state. Used for RTD3 flows, right after endpoint is powered up and exits reset.
        // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
        // are proprietary and OS drivers don't know about them.
        //
        Method (L23D, 0, Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            Store(1, Q0L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
            Sleep(16)
            Store(0, Local0)
            /// Wait up to 12 ms for transition to Detect
            While(Q0L0) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            //override "robust squelch mechanism"
            Store (0, P0RM)
      
            //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:0 0xc20 BIT4 = 0 & BIT5 = 0
            Store (0, P0AP)
          } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
          {
            If(LNotEqual(SCB0,0x1)) {
              Return()
            }
            /// Set L23_Rdy to Detect Transition  (L23R2DT)
            Store(1, L23R)
            Store(0, Local0)
            /// Wait for transition to Detect
            While(L23R) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            Store(0,SCB0)
      
            /// Once in Detect, wait up to 124 ms for Link Active (typically happens in under 70ms)
            /// Worst case per PCIe spec from Detect to Link Active is:
            /// 24ms in Detect (12+12), 72ms in Polling (24+48), 28ms in Config (24+2+2+2+2)
            Store(0, Local0)
            While(LEqual(LASX,0)) {
              If(Lgreater(Local0, 8))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
          }
        }
      
        //
        // DL23 method puts link to L2 or L3 state. Used for RTD3 flows, before endpoint is powered down.
        // This flow is implemented in ASL because rootport registers used for L2/L3 entry/exit
        // are proprietary and OS drivers don't know about them.
        //
        Method (DL23, 0, Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            /// Set L23_Rdy Entry Request (L23ER)
            Store(1, Q0L2)
            Sleep(16)
            Store(0, Local0)
            While(Q0L2) {
            If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            //override "robust squelch mechanism"
            Store (1, P0RM)
      
            //Program AFEOVR.RXSQDETOVR: Set 0:1:0 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
            Store (3, P0AP)
          } ElseIf ((LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)))
          {
            Store(1, L23E)
            Sleep(16)
            Store(0, Local0)
            While(L23E) {
              If(Lgreater(Local0, 4))
              {
                Break
              }
              Sleep(16)
              Increment(Local0)
            }
            Store(1,SCB0)
          }
        }
      
        Name(LTRV, Package(){0,0,0,0})
      
        //
        // Check if root port is present.
        // @return 0: root port is disabled, 1: root port is enabled
        //
        Method(PRES) {
          If (LEqual (VDID, 0xFFFFFFFF)) {
            Return(0)
          } Else {
            Return(1)
          }
        }
      
        //
        // _DSM Device Specific Method
        //
        // Arg0: UUID Unique function identifier
        // Arg1: Integer Revision Level
        // Arg2: Integer Function Index (0 = Return Supported Functions)
        // Arg3: Package Parameters
        Method(_DSM, 4, Serialized) {
          //
          // Switch based on which unique function identifier was passed in
          //
          If (LEqual(Arg0, ToUUID ("E5C937D0-3553-4d7a-9117-EA4D19C3434D"))) {
            //
            // _DSM Definitions for Latency Tolerance Reporting
            //
            // Arguments:
            // Arg0: UUID: E5C937D0-3553-4d7a-9117-EA4D19C3434D
            // Arg1: Revision ID: 3
            // Arg2: Function Index: 0, 6, 8, 9
            // Arg3: Empty Package
            //
            // Switch by function index
            //
            Switch(ToInteger(Arg2)) {
              //
              // Function Index:0
              // Standard query - A bitmask of functions supported
              //
              Case (0) {
                Name(OPTS,Buffer(2){0,0})
                CreateBitField(OPTS,0,FUN0)
                CreateBitField(OPTS,6,FUN6)
                CreateBitField(OPTS,4,FUN4)
                CreateBitField(OPTS,8,FUN8)
                CreateBitField(OPTS,9,FUN9)
                CreateBitField(OPTS,10,FUNA)
                CreateBitField(OPTS,11,FUNB)
      
              If (LEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                Store(1,FUN0)
                Store(0,FUN4)
                if(LEqual(LTEN,1)) {
                  Store(1,Fun6)
                }
      
                If (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                  If(CondRefOf(ECR1)) {
                    if(LEqual(ECR1,1)){
                      if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                        Store(1,Fun8)
                        Store(1,Fun9)
                      }
                    }
                  }
                }
      
                If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                  If(CondRefOf(PPBA)) {
                    Store(1,FUNA)
                  }
                  If(CondRefOf(UPRD)) {
                    Store(1,FUNB)
                  }
                }
                Return (OPTS)
              } Else {
                Store(1,FUN0)
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2 or higher
                  if (LTEN){
                    Store(1,FUN6)
                  }
                  if (OBFS){
                    Store(1,FUN4)
                  }
                }
                if (LGreaterEqual(Arg1, 3)){ // test Arg1 for Revision ID: 3
                  if (ECR1){
                    Store(1,FUN8)
                  }
                  if (ECR1){
                    Store(1,FUN9)
                  }
                }
                If (LGreaterEqual(Arg1, 4)) { //test Arg1 for Revision ID: 4
                  If(CondRefOf(PPBA)) {
                    Store(1,FUNA)
                  }
                  Store(1,FUNB)
                }
                return(OPTS)
                }
              }
      
              //
              // Function Index: 4
              //
              Case(4) {
                If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
                  if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                    if (OBFS){
                      Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0}) // OBFF capable, offset 4[08h]
                    } else {
                      Return (Buffer () {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0})
                    }
                  }
                }
              }
              //
              // Function Index: 6
              // LTR Extended Capability Structure
              //
              Case(6) {
                if (LGreaterEqual(Arg1, 2)){ // test Arg1 for Revision ID: 2
                if (LTEN){
                  Store(And(ShiftRight(LMSL,10),7), Index(LTRV, 0))
                  Store(And(LMSL,0x3FF), Index(LTRV, 1))
                  Store(And(ShiftRight(LNSL,10),7), Index(LTRV, 2))
                  Store(And(LNSL,0x3FF), Index(LTRV, 3))
                  Return (LTRV)
                } else {
                  Return (0)
                }
              }
              }
              Case(8) { //ECR ACPI additions for FW latency optimizations, DSM for Avoiding Power-On Reset Delay Duplication on Sx Resume
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                      return (1)
                    }
                  }
                }
              }
              Case(9) { //ECR ACPI additions for FW latency optimizations, DSM for Specifying Device Readiness Durations
                If(CondRefOf(ECR1)) {
                  if(LEqual(ECR1,1)){
                    if (LGreaterEqual(Arg1, 3)) { // test Arg1 for Revision ID: 3
                      return(Package(5){50000,Ones,Ones,50000,Ones})
                    }
                  }
                }
              }
              //
              //  Function index 10 - negotiate device auxilary power consumption.
              //
              Case(10) {
                If(CondRefOf(PPBA)) {
                  Return(PPBA(Arg3))
                }
              }
              //
              // Function index 11 update delay between PME_TO_Ack and PERST# assertion
              //
              Case(11) {
                If(CondRefOf(UPRD)) {
                  Return(UPRD(Arg3))
                }
              }
            } // End of switch(Arg2)
          } // End of if
          return (Buffer() {0x00})
        } // End of _DSM
      
      
        Method(_PS0,0,Serialized)
        {
          If (LEqual(HPEX, 1)) {
            Store(0, HPEX) // Disable Hot Plug SCI
            Store(1, HPSX) // Clear Hot Plug SCI status
          }
          If (LEqual (PMEX, 1)) {
            Store(0, PMEX) // Disable Power Management SCI
            Store(1, PMSX) // Clear Power Management SCI status
          }
        }
        Method(_PS3,0,Serialized)
        {
          If (LEqual (HPEX, 0)) {
            Store(1, HPEX) // Enable Hot Plug SCI
            Store(1, HPSX) // Clear Hot Plug SCI status
          }
          If (LEqual(PMEX, 0)) {
            Store(1, PMEX) // Enable Power Management SCI
            Store(1, PMSX) // Clear Power Management SCI status
          }
        }
      
        Method (_DSD, 0) {
          If(CondRefOf(PINI)) {
            Return (
              Package () {
                ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
                Package () {
                  Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
                },
                // This _DSD object informs Windows PCIe bus driver that
                // this root ports supports auxilary power budgeting.
                ToUUID("6B4AD420-8FD3-4364-ACF8-EB94876FD9EB"),
                Package () {
                }
              }
            ) //End of Return ()
          } else {
            Return (
              Package () {
                ToUUID("FDF06FAD-F744-4451-BB64-ECD792215B10"),
                Package () {
                  Package (2) {"FundamentalDeviceResetTriggeredOnD3ToD0", 1},
                }
              }
            ) // End of Return ()
          }
        }
      
        If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
          OperationRegion(PEGR,PCI_Config,0xC0,0x30)
          Field(PEGR,DWordAcc,NoLock,Preserve) {
            ,16,
            PSTS, 1,     // PME Status
            offset (44),
            GENG, 1,     // General Message GPE Enable
            ,1,          // Reserved
            PMEG, 1,     // PME GPE Enable
          }
        }
        //
        // PCI_EXP_STS Handler for PCIE Root Port
        //
        Method(HPME,0,Serialized) {
          If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
            //
            // Clear PME status bit
            //
            Store(1,PSTS)
          }
          If(LAnd(LNotEqual(VDID,0xFFFFFFFF), LEqual(PMSX,1))) { //if port exists and has PME SCI Status set...
            Store(1,PMSX) // clear rootport's PME SCI status
            Store(1,PSPX) // consume one pending PME status to prevent it from blocking the queue
            Return(0x01)
          }
          Return(0x00)
        }
      
        //
        // Sub-Method of _L61 Hot-Plug event
        // _L61 event handler should invoke this method to support HotPlug wake event from PEG RP
        //
        Method(HPEV,0,Serialized) {
          If(LAnd(LNotEqual(VDID,0xFFFFFFFF), HPSX)) {
            // Clear HotPlug SCI event status
            Store(1, HPSX)
      
            If(LEqual(PDCX, 1)) {
              // Clear Presence Detect Changed
              Store(1,PDCX)
      
              If(LEqual(PDSX, 0)) {
                // The PCI Express slot is empty, so disable L0s on hot unplug
                //
                Store(0,L0SE)
              }
              // Perform proper notification
              // to the OS.
              Notify(^,0)
            }
          }
        }

    } // PEG3 scope end
  }
  
  Scope(\_SB.PC00.PEG0.PEGP) {
  
    //
    // Windows defined _DSD that informs the OS
    // that it should support D3 on this storage device.
    //
    Name (_DSD, Package () {
      ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
      Package () {
        Package (2) {"StorageD3Enable", 1}
      }
    })
  
    Method(_PRW, 0) {
      Return(GPRW(0x69, 4)) // can wakeup from S4 state
    }
  }
  
  Scope(\_SB.PC00.PEG1.PEGP) {
    //
    // Windows defined _DSD that informs the OS
    // that it should support D3 on this storage device.
    //
    Name (_DSD, Package () {
      ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
      Package () {
        Package (2) {"StorageD3Enable", 1}
      }
    })
  
    If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
      OperationRegion(PCIS, PCI_Config, 0x00, 0x100)
      Field(PCIS, AnyAcc, NoLock, Preserve) {
        Offset(0),
        PVID, 16,
        PDID, 16,
      }
    }
  
    Method(_PRW, 0) {
      Return(GPRW(0x69, 4)) // can wakeup from S4 state
    }
  }
  
  Scope(\_SB.PC00.PEG2.PEGP) {
  
    //
    // Windows defined _DSD that informs the OS
    // that it should support D3 on this storage device.
    //
    Name (_DSD, Package () {
      ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
      Package () {
        Package (2) {"StorageD3Enable", 1}
      }
    })
  
    If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
      OperationRegion(PCIS, PCI_Config, 0x00, 0x100)
      Field(PCIS, AnyAcc, NoLock, Preserve) {
        Offset(0),
        PVID, 16,
        PDID, 16,
      }
    }
  
    Method(_PRW, 0) {
      Return(GPRW(0x69, 4)) // can wakeup from S4 state
    }
  }
  
  If (CondRefOf(\_SB.PC00.PEG3)) {
    Scope(\_SB.PC00.PEG3.PEGP) {
      // Windows defined _DSD that informs the OS
      // that it should support D3 on this storage device.
      //
      Name (_DSD, Package () {
        ToUUID("5025030F-842F-4AB4-A561-99A5189762D0"),
        Package () {
          Package (2) {"StorageD3Enable", 1}
        }
      })
  
      If (LNotEqual (And (\_SB.CPID, 0xFFFFFFF0), 0x000A0670)) {
        OperationRegion(PCIS, PCI_Config, 0x00, 0x100)
        Field(PCIS, AnyAcc, NoLock, Preserve) {
          Offset(0),
          PVID, 16,
          PDID, 16,
        }
      }
  
      Method(_PRW, 0) {
        Return(GPRW(0x69, 4)) // can wakeup from S4 state
      }
    }
  }

  /** @file
    This file contains the GPE Event handling methods
    PCIE ACPI Reference Code.
  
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
  External(\_SB.ISME, MethodObj)
  External(\_SB.SHPO, MethodObj)
  External(\_SB.CAGS, MethodObj)
  External(\_SB.PC00.PEG0, DeviceObj)
  External(\_SB.PC00.PEG1, DeviceObj)
  External(\_SB.PC00.PEG2, DeviceObj)
  External(\_SB.PC00.PEG3, DeviceObj)
  External(\P0WK)
  External(\P1WK)
  External(\P2WK)
  External(\P3WK)
  
  //GPE Event handling - Start
  Scope(\_GPE) {
    //
    // _L6F Method call for PEG0/1/2/3 ports to handle 2-tier RTD3 GPE events
    //
    Method(P0L6,0)
    {
      // PEG0 Device Wake Event
      If (\_SB.ISME(P0WK))
      {
        \_SB.SHPO(P0WK, 1)             // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.PEG0, 0x02)   // device wake
        \_SB.CAGS(P0WK)                // Clear GPE status bit for PEG0 WAKE
      }
    }
  
    Method(P1L6,0)
    {
      // PEG1 Device Wake Event
      If (\_SB.ISME(P1WK))
      {
        \_SB.SHPO(P1WK, 1)             // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.PEG1, 0x02)   // device wake
        \_SB.CAGS(P1WK)                // Clear GPE status bit for PEG1 WAKE
      }
    }
  
    Method(P2L6,0)
    {
      // PEG2 Device Wake Event
      If (\_SB.ISME(P2WK))
      {
        \_SB.SHPO(P2WK, 1)             // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.PEG2, 0x02)   // device wake
        \_SB.CAGS(P2WK)                // Clear GPE status bit for PEG2 WAKE
      }
    }
  
    If (CondRefOf(\_SB.PC00.PEG3)) {
      Method(P3L6,0)
      {
        // PEG2 Device Wake Event
        If (\_SB.ISME(P3WK))
        {
          \_SB.SHPO(P3WK, 1)             // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
          Notify(\_SB.PC00.PEG3, 0x02)   // device wake
          \_SB.CAGS(P3WK)                // Clear GPE status bit for PEG2 WAKE
        }
      }
    }
  } //Scope(\_GPE)
  

  
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>* 
  //If (
  //    LOr (LEqual ((And (\_SB.CPID, 0xFFFFFFF0)), 0x000A0650),
  //         LEqual ((And (\_SB.CPID, 0xFFFFFFF0)), 0x000A0660))
  //   )
    /** @file
      This file contains the device definitions of the SystemAgent
      PCIE ACPI Reference Code.
    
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
    /** @file
      This file contains external objects needed for PegCommon.asl
      PCIE ACPI Reference Code.
    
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
    External(\P1PE)
    External(\P1PP)
    External(\P1RE)
    External(\P1RP)
    External(\P2PE)
    External(\P2PP)
    External(\P2RE)
    External(\P2RP)
    External(\P3PE)
    External(\P3PP)
    External(\P3RE)
    External(\P3RP)
    External(\DLPW)
    External(\DLHR)
    External(\EECP)
    External(\XBAS)
    External(\GBAS)
    External(\OBFA)
    External(\P0UB)
    External(\P1UB)
    External(\P2UB)
    External(\PCSL)
    External(\PBGE)
    External(\CPEX)
    External(\EEC1)
    External(\EEC2)
    External(\SBN0)
    External(\SBN1)
    External(\SBN2)
    External(\_SB.GGOV, MethodObj)
    External(\_SB.SHPO, MethodObj)
    External(\_SB.SGOV, MethodObj)
    External(P8XH, MethodObj)
    External(SPCO,MethodObj)
    External(RC7A)
    External(OSYS)

    ///
    /// P.E.G. Root Port D1F0
    ///
    Scope(\_SB.PC00.PEG1) {
      Name (WKGE, 0)
      //
      // Save PEG_AFELN0VMTX2_OFFSET recipe for all lanes
      //
      Method(SAVR) {
        Store (PA0V, AFL0)
        Store (PA1V, AFL1)
        Store (PA2V, AFL2)
        Store (PA3V, AFL3)
        Store (PA4V, AFL4)
        Store (PA5V, AFL5)
        Store (PA6V, AFL6)
        Store (PA7V, AFL7)
        Store (PA8V, AFL8)
        Store (PA9V, AFL9)
        Store (PAAV, AFLA)
        Store (PABV, AFLB)
        Store (PACV, AFLC)
        Store (PADV, AFLD)
        Store (PAEV, AFLE)
        Store (PAFV, AFLF)
      }
      //
      // Restore PEG_AFELN0VMTX2_OFFSET recipe for all lanes
      //
      Method(RAVR) {
        Store (AFL0, PA0V)
        Store (AFL1, PA1V)
        Store (AFL2, PA2V)
        Store (AFL3, PA3V)
        Store (AFL4, PA4V)
        Store (AFL5, PA5V)
        Store (AFL6, PA6V)
        Store (AFL7, PA7V)
        Store (AFL8, PA8V)
        Store (AFL9, PA9V)
        Store (AFLA, PAAV)
        Store (AFLB, PABV)
        Store (AFLC, PACV)
        Store (AFLD, PADV)
        Store (AFLE, PAEV)
        Store (AFLF, PAFV)
        //
        // Ask pCode to restore PCIE_CR_AFE_PH3_CFG[2:0]_BND_[7:0]_PRV(31:0)
        //
        Store (0, Local0)
        Store (1, PRST)
        While (LEqual(PRST, 1)) {
          Sleep (1)
          Increment (Local0)
          If (LEqual(Local0, 100)) {
            Break
          }
        }
      }
      /** @file
        This file contains the System Agent PCIE DSM method definition.
      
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
      
      Name(LNRD, 0) // Last negotiated PERST# assertion delay in us
      
      //
      // Update PERST# assertion delay.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LNot(LGreater(Arg0, 10000))) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      

      /**-------------------------------------------------------
       Runtime Device Power Management for PEG1 slot - Begin
      -------------------------------------------------------
       Note:
            Runtime Device Power Management can be achieved by using _PRx or _PSx or both
    
       Name: PG01
       Description: Declare a PowerResource object for PEG1 slot device
      **/
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*  
    #if 0
      PowerResource(PG01, 0, 0) {
        Name(_STA, One)
        Method(_ON, 0, Serialized) {
          If(LGreater(OSYS,2009)) {
            PGON(0)
            Store(One, _STA)
          }
        }
        Method(_OFF, 0, Serialized) {
          If(LGreater(OSYS,2009)) {
            PGOF(0)
            Store(Zero, _STA)
          }
        }
      } //End of PowerResource(PG01, 0, 0)
    
      Name(_PR0,Package(){PG01})
      Name(_PR2,Package(){PG01})
      Name(_PR3,Package(){PG01})
    #endif
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<* 
      ///
      /// This method is used to enable/disable wake from PEG1 (WKGE)
      ///
      Method(_DSW, 3)
      {
        If(Arg1)
        {
          Store(0, WKGE)        /// If entering Sx, need to disable WAKE# from generating runtime PME
        }
        Else
        { /// If Staying in S0
          If(LAnd(Arg0, Arg2))  ///- Check if Exiting D0 and arming for wake
          {
            Store(1, WKGE)      ///- Set PME
          } Else {
            Store(0, WKGE)    ///- Disable runtime PME, either because staying in D0 or disabling wake
          }
        }
      } // End _DSW
    
      ///
      /// This method is used to change the GPIO ownership back to ACPI and will be called in PEG OFF Method
      ///
      Method(P1EW, 0)
      {
        If(WKGE)
        {
          If(LNotEqual(P1GP, 0x0))
          {
            If(LEqual(P1GP, 0x1))      // GPIO mode
            {
              \_SB.SGOV(P1WK, 0x1)
              \_SB.SHPO(P1WK, 0x0)     // set gpio ownership to ACPI(0=ACPI mode, 1=GPIO mode)
            }
          }
        }
      } // End P1EW
    
      Method(_S0W, 0) {
        Return(4) //D3cold is supported
      }
    
      /**-------------------------------------------------------
       Runtime Device Power Management for PEG1 slot - End
      -------------------------------------------------------**/
    } // end "P.E.G. Root Port D1F0"
    
    ///
    /// P.E.G. Root Port D1F1
    ///
    Scope(\_SB.PC00.PEG2) {
      Name(WKGE, 0)
    
      /** @file
        This file contains the System Agent PCIE DSM method definition.
      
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
      
      Name(LNRD, 0) // Last negotiated PERST# assertion delay in us
      
      //
      // Update PERST# assertion delay.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LNot(LGreater(Arg0, 10000))) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      

      /**-------------------------------------------------------
       Runtime Device Power Management for PEG1 slot - Begin
         -------------------------------------------------------
       Note:
            Runtime Device Power Management can be achieved by using _PRx or _PSx or both
    
       Name: PG02
       Description: Declare a PowerResource object for PEG1 slot device
      **/
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*  
    #if 0
      PowerResource(PG02, 0, 0) {
        Name(_STA, One)
        Method(_ON, 0, Serialized)
        {
          If(LGreater(OSYS,2009)) {
            PGON(1)
            Store(One, _STA)
          }
        }
    
        Method(_OFF, 0, Serialized) {
          If(LGreater(OSYS,2009)) {
            PGOF(1)
            Store(Zero, _STA)
          }
        }
      } //End of PowerResource(PG02, 0, 0)
    
    
      Name(_PR0,Package(){PG02})
      Name(_PR2,Package(){PG02})
      Name(_PR3,Package(){PG02})
    #endif
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<* 
    
      ///
      /// This method is used to enable/disable wake from PEG2 (WKGE)
      ///
      Method(_DSW, 3)
      {
        If(Arg1)
        {
          Store(0, WKGE)        /// If entering Sx, need to disable WAKE# from generating runtime PME
        }
        Else
        { /// If Staying in S0
          If(LAnd(Arg0, Arg2))  ///- Check if Exiting D0 and arming for wake
          {
            Store(1, WKGE)      ///- Set PME
          } Else {
            Store(0, WKGE)    ///- Disable runtime PME, either because staying in D0 or disabling wake
          }
        }
      } // End _DSW
    
      ///
      /// This method is used to change the GPIO ownership back to ACPI and will be called in PEG OFF Method
      ///
      Method(P2EW, 0)
      {
        If(WKGE)
        {
          If(LNotEqual(P2GP, 0x0))
          {
            If(LEqual(P2GP, 0x1))      // GPIO mode
            {
              \_SB.SGOV(P2WK, 0x1)
              \_SB.SHPO(P2WK, 0x0)     // set gpio ownership to ACPI(0=ACPI mode, 1=GPIO mode)
            }
          }
        }
      } // End P2EW
    
      Method(_S0W, 0) {
        Return(4) //D3cold is supported
      }
    
      /**-------------------------------------------------------
       Runtime Device Power Management for PEG2 slot - End
      -------------------------------------------------------**/
    
    } // end "P.E.G. Root Port D1F1"
    
    ///
    /// P.E.G. Root Port D1F2
    ///
    Scope(\_SB.PC00.PEG3) {
      Name(WKGE, 0)
    
      /** @file
        This file contains the System Agent PCIE DSM method definition.
      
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
      
      Name(LNRD, 0) // Last negotiated PERST# assertion delay in us
      
      //
      // Update PERST# assertion delay.
      // Arg0 - New delay value in microseconds. Max is 10ms
      //
      // @return Last sucessfully negotiated value in us. 0 if no such value exists.
      //
      Method(UPRD, 1, Serialized) {
        If(LNot(LGreater(Arg0, 10000))) {
          // If the value does not exceed the limit
          // Update last negotiated value and calculate the value in ms.
          Store(Arg0, LNRD)
        }
        Return(LNRD)
      }
      
      

    
      /**-------------------------------------------------------
       Runtime Device Power Management for PEG2 slot - Begin
         -------------------------------------------------------
       Note:
            Runtime Device Power Management can be achieved by using _PRx or _PSx or both
    
       Name: PG03
       Description: Declare a PowerResource object for PEG2 slot device
      **/
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*  
    #if 0
      PowerResource(PG03, 0, 0) {
        Name(_STA, One)
         Method(_ON, 0, Serialized) {
           If(LGreater(OSYS,2009)) {
             PGON(2)
             Store(One, _STA)
           }
         }
         Method(_OFF, 0, Serialized) {
           If(LGreater(OSYS,2009)) {
             PGOF(2)
             Store(Zero, _STA)
           }
         }
      } //End of PowerResource(PG03, 0, 0)
    
    
      Name(_PR0,Package(){PG03})
      Name(_PR2,Package(){PG03})
      Name(_PR3,Package(){PG03})
    #endif
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<* 
    
      ///
      /// This method is used to enable/disable wake from PEG3 (WKGE)
      ///
      Method(_DSW, 3)
      {
        If(Arg1)
        {
          Store(0, WKGE)        /// If entering Sx, need to disable WAKE# from generating runtime PME
        }
        Else
        { /// If Staying in S0
          If(LAnd(Arg0, Arg2))  ///- Check if Exiting D0 and arming for wake
          {
            Store(1, WKGE)      ///- Set PME
          } Else {
            Store(0, WKGE)    ///- Disable runtime PME, either because staying in D0 or disabling wake
          }
        }
      } // End _DSW
    
      ///
      /// This method is used to change the GPIO ownership back to ACPI and will be called in PEG OFF Method
      ///
      Method(P3EW, 0)
      {
        If(WKGE)
        {
          If(LNotEqual(P3GP, 0x0))
          {
            If(LEqual(P3GP, 0x1))      // GPIO mode
            {
              \_SB.SGOV(P3WK, 0x1)
              \_SB.SHPO(P3WK, 0x0)     // set gpio ownership to ACPI(0=ACPI mode, 1=GPIO mode)
            }
          }
        }
      } // End P3EW
    
    
      Method(_S0W, 0) {
        Return(4) //D3cold is supported
      }
    
      /**-------------------------------------------------------
         Runtime Device Power Management for PEG3 slot - End
      -------------------------------------------------------**/
    
    } // end "P.E.G. Root Port D1F2"
    
    Scope (\_SB.PC00) {
        Name (P1GP, 1)
        Name (PWG1, 0)
        Name (PWA1, 0)
        Name (PWE1, 0)
        Name (HRG1, 0)
        Name (HRA1, 0)
        Name (HRE1, 0)
        Store (P1PE, PWG1)
        Store (P1PP, PWA1)
        Store (P1RE, HRG1)
        Store (P1RP, HRA1)
    
        Name (P2GP, 1)
        Name (PWG2, 0)
        Name (PWA2, 0)
        Name (PWE2, 0)
        Name (HRG2, 0)
        Name (HRA2, 0)
        Name (HRE2, 0)
        Store (P2PE, PWG2)
        Store (P2PP, PWA2)
        Store (P2RE, HRG2)
        Store (P2RP, HRA2)
    
        Name (P3GP, 1)
        Name (PWG3, 0)
        Name (PWA3, 0)
        Name (PWE3, 0)
        Name (HRG3, 0)
        Name (HRA3, 0)
        Name (HRE3, 0)
        Store (P3PE, PWG3)
        Store (P3PP, PWA3)
        Store (P3RE, HRG3)
        Store (P3RP, HRA3)
    
        Name (P1SC, 7)
        Name (P2SC, 9)
        Name (P3SC, 0)
    
        Name(IVID, 0xFFFF) //Invalid Vendor ID
    
        Name(PEBA, 0) //PCIE base address
    
        Name(PION, 0) //PEG index for ON Method
        Name(PIOF, 0) //PEG index for OFF Method
    
        Name(PBUS, 0) //PEG Rootport bus no
        Name(PDEV, 0) //PEG Rootport device no
        Name(PFUN, 0) //PEG Rootport function no
    
        Name(EBUS, 0) //Endpoint bus no
        Name(EDEV, 0) //Endpoint device no
        Name(EFN0, 0) //Endpoint function no 0
        Name(EFN1, 1) //Endpoint function no 1
    
        Name(LTRS, 0)
        Name(OBFS, 0)
    
        //Save-Restore variables
        Name(INDX, 0x0)
        Name(DSOF, 0x06) //Device status PCI offset
        Name(CPOF, 0x34) //Capabilities pointer PCI offset
        Name(SBOF, 0x19) //PCI-2-PCI Secondary Bus number
        // PEG1 Endpoint variable to save/restore Link Capability, Link control, Subsytem VendorId and Device Id
        Name (ELC0, 0x00000000)
        Name (ECP0, 0xffffffff)
        Name (H0VI, 0x0000)
        Name (H0DI, 0x0000)
        // PEG2 Endpoint variable to save/restore Link Capability, Link control, Subsytem VendorId and Device Id
        Name (ELC1, 0x00000000)
        Name (ECP1, 0xffffffff)
        Name (H1VI, 0x0000)
        Name (H1DI, 0x0000)
        // PEG3 Endpoint variable to save/restore Link Capability, Link control, Subsytem VendorId and Device Id
        Name (ELC2, 0x00000000)
        Name (ECP2, 0xffffffff)
        Name (H2VI, 0x0000)
        Name (H2DI, 0x0000)
        //One time save variables
        Name(TIDX, 0x0)
        Name(OTSD, 0) //One time save Controller/Endpoint information is done or not
        Name(MXPG, 3) //Max PEG count
        //Bundle power variables
        Name(FBDL, 0x0) //BndlPwrdnFirst
        Name(CBDL, 0x0) //BndlPwrdnCount
        Name(MBDL, 0x0) //MaxBndlPwrdnCount
        Name(HSTR, 0x0) //HwStrap
        Name(LREV, 0x0) //LaneReversal
        //Link waiting timeout variables
        Name(TCNT, 0)
        Name(LDLY, 300) //300 ms
        // PEG_AFELN[15:0]VMTX2_OFFSET variables
        Name(AFL0, 0)
        Name(AFL1, 0)
        Name(AFL2, 0)
        Name(AFL3, 0)
        Name(AFL4, 0)
        Name(AFL5, 0)
        Name(AFL6, 0)
        Name(AFL7, 0)
        Name(AFL8, 0)
        Name(AFL9, 0)
        Name(AFLA, 0)
        Name(AFLB, 0)
        Name(AFLC, 0)
        Name(AFLD, 0)
        Name(AFLE, 0)
        Name(AFLF, 0)
        //
        // Define a Memory Region for PEG1 root port that will allow access to its
        // Register Block.
        //
        OperationRegion(OPG0, SystemMemory, Add(XBAS,0x8000), 0x1000)
        Field(OPG0, AnyAcc,NoLock,Preserve)
        {
          Offset(0),
          P0VI,   16,        //Vendor ID PCI offset
          P0DI,   16,        //Device ID PCI offset
          Offset(0x06),
          DSO0,   16,        //Device status PCI offset
          Offset(0x34),
          CPO0,   8,         //Capabilities pointer PCI offset
          Offset(0x0B0),
          ,       4,
          P0LD,   1,         //Link Disable
          Offset(0x11A),
          ,       1,
          P0VC,   1,         //VC0RSTS.VC0NP
          Offset(0x214),
          ,       16,
          P0LS,   4,         //PEGSTS.LKS
          Offset(0x248),
          ,       7,
          Q0L2,   1,         //L23_Rdy Entry Request for RTD3
          Q0L0,   1,         //L23 to Detect Transition for RTD3
          Offset(0x504),
          HST0,  32,
          Offset(0x508),
          P0TR,   1,         //TRNEN.TREN
          Offset(0x70C),
          PA0V,  32,         //PEG_AFELN0VMTX2_OFFSET
          Offset(0x71C),
          PA1V,  32,         //PEG_AFELN1VMTX2_OFFSET
          Offset(0x72C),
          PA2V,  32,         //PEG_AFELN2VMTX2_OFFSET
          Offset(0x73C),
          PA3V,  32,         //PEG_AFELN3VMTX2_OFFSET
          Offset(0x74C),
          PA4V,  32,         //PEG_AFELN4VMTX2_OFFSET
          Offset(0x75C),
          PA5V,  32,         //PEG_AFELN5VMTX2_OFFSET
          Offset(0x76C),
          PA6V,  32,         //PEG_AFELN6VMTX2_OFFSET
          Offset(0x77C),
          PA7V,  32,         //PEG_AFELN7VMTX2_OFFSET
          Offset(0x78C),
          PA8V,  32,         //PEG_AFELN8VMTX2_OFFSET
          Offset(0x79C),
          PA9V,  32,         //PEG_AFELN9VMTX2_OFFSET
          Offset(0x7AC),
          PAAV,  32,         //PEG_AFELNAVMTX2_OFFSET
          Offset(0x7BC),
          PABV,  32,         //PEG_AFELNBVMTX2_OFFSET
          Offset(0x7CC),
          PACV,  32,         //PEG_AFELNCVMTX2_OFFSET
          Offset(0x7DC),
          PADV,  32,         //PEG_AFELNDVMTX2_OFFSET
          Offset(0x7EC),
          PAEV,  32,         //PEG_AFELNEVMTX2_OFFSET
          Offset(0x7FC),
          PAFV,  32,         //PEG_AFELNFVMTX2_OFFSET
          Offset(0x91C),
          ,       31,
          BSP1,   1,
          Offset(0x93C),
          ,       31,
          BSP2,   1,
          Offset(0x95C),
          ,       31,
          BSP3,   1,
          Offset(0x97C),
          ,       31,
          BSP4,   1,
          Offset(0x99C),
          ,       31,
          BSP5,   1,
          Offset(0x9BC),
          ,       31,
          BSP6,   1,
          Offset(0x9DC),
          ,       31,
          BSP7,   1,
          Offset(0x9FC),
           ,       31,
          BSP8,   1,
          Offset(0xC20),
          ,       4,
          P0AP,   2,         //AFEOVR.RXSQDETOVR
          Offset(0xC38),
          ,       3,
          P0RM,   1,         //CMNSPARE.PCUNOTL1
          Offset(0xC3C),
          ,       31,
          PRST,   1,
          Offset(0xC74),
          P0LT,   4,         //LTSSM_FSM_RESTORE.LTSSM_FSM_PS
          Offset(0xD0C),
          LRV0,  32,
        }
        //
        // Define a Memory Region for Endpoint on CPU PCIE RP 01 - BDF 010
        //
        OperationRegion (PCS0, SystemMemory, Add(XBAS,ShiftLeft(SBN0,20)), 0xF0)
        Field(PCS0, DWordAcc, Lock, Preserve)
        {
            Offset(0x0),
            D0VI, 16,
            Offset(0x2C),
            S0VI, 16,
            S0DI, 16,
        }
        OperationRegion (CAP0, SystemMemory, Add(Add(XBAS,ShiftLeft(SBN0,20)),EECP),0x14)
        Field(CAP0,DWordAcc, NoLock,Preserve)
        {
            Offset(0x0C),                    // Link Capabilities Register
            LCP0,   32,                      // Link Capabilities Register Data
            Offset(0x10),
            LCT0,   16,                      // Link Control register
        }
        //
        // Define a Memory Region for PEG1 root port that will allow access to its
        // Register Block.
        //
        OperationRegion(OPG1, SystemMemory, Add(XBAS,0x9000), 0x1000)
        Field(OPG1, AnyAcc,NoLock,Preserve)
        {
          Offset(0),
          P1VI,   16,        //Vendor ID PCI offset
          P1DI,   16,        //Device ID PCI offset
          Offset(0x06),
          DSO1,   16,        //Device status PCI offset
          Offset(0x34),
          CPO1,   8,         //Capabilities pointer PCI offset
          Offset(0x0B0),
          ,       4,
          P1LD,   1,         //Link Disable
          Offset(0x11A),
          ,       1,
          P1VC,   1,         //VC0RSTS.VC0NP
          Offset(0x214),
          ,       16,
          P1LS,   4,         //PEGSTS.LKS
          Offset(0x248),
          ,       7,
          Q1L2,   1,         //L23_Rdy Entry Request for RTD3
          Q1L0,   1,         //L23 to Detect Transition for RTD3
          Offset(0x504),
          HST1,  32,
          Offset(0x508),
          P1TR,   1,         //TRNEN.TREN
          Offset(0xC20),
          ,       4,
          P1AP,   2,         //AFEOVR.RXSQDETOVR
          Offset(0xC38),
          ,       3,
          P1RM,   1,         //CMNSPARE.PCUNOTL1
          Offset(0xC74),
          P1LT,   4,         //LTSSM_FSM_RESTORE.LTSSM_FSM_PS
          Offset(0xD0C),
          LRV1,  32,
        }
        //
        // Define a Memory Region for Endpoint on CPU PCIE RP 02 - BDF 011
        //
        OperationRegion (PCS1, SystemMemory, Add(XBAS,ShiftLeft(SBN1,20)), 0xF0)
        Field(PCS1, DWordAcc, Lock, Preserve)
        {
            Offset(0x0),
            D1VI, 16,
            Offset(0x2C),
            S1VI, 16,
            S1DI, 16,
        }
        OperationRegion (CAP1, SystemMemory, Add(Add(XBAS,ShiftLeft(SBN1,20)),EEC1),0x14)
        Field(CAP1,DWordAcc, NoLock,Preserve)
        {
            Offset(0x0C),    // Link Capabilities Register
            LCP1,   32,      // Link Capabilities Register Data
            Offset(0x10),
            LCT1,   16,      // Link Control register
        }
        //
        // Define a Memory Region for PEG2 root port that will allow access to its
        // Register Block.
        //
        OperationRegion(OPG2, SystemMemory, Add(XBAS,0xA000), 0x1000)
        Field(OPG2, AnyAcc,NoLock,Preserve)
        {
          Offset(0),
          P2VI,   16,        //Vendor ID PCI offset
          P2DI,   16,        //Device ID PCI offset
          Offset(0x06),
          DSO2,   16,        //Device status PCI offset
          Offset(0x34),
          CPO2,   8,         //Capabilities pointer PCI offset
          Offset(0x0B0),
          ,       4,
          P2LD,   1,         //Link Disable
          Offset(0x11A),
          ,       1,
          P2VC,   1,         //VC0RSTS.VC0NP
          Offset(0x214),
          ,       16,
          P2LS,   4,         //PEGSTS.LKS
          Offset(0x248),
          ,       7,
          Q2L2,   1,         //L23_Rdy Entry Request for RTD3
          Q2L0,   1,         //L23 to Detect Transition for RTD3
          Offset(0x504),
          HST2,  32,
          Offset(0x508),
          P2TR,   1,         //TRNEN.TREN
          Offset(0xC20),
          ,       4,
          P2AP,   2,         //AFEOVR.RXSQDETOVR
          Offset(0xC38),
          ,       3,
          P2RM,   1,         //CMNSPARE.PCUNOTL1
          Offset(0xC74),
          P2LT,   4,         //LTSSM_FSM_RESTORE.LTSSM_FSM_PS
          Offset(0xD0C),
          LRV2,  32,
        }
        //
        // Define a Memory Region for Endpoint on CPU PCIE RP 03 - BDF 012
        //
        OperationRegion (PCS2, SystemMemory, Add(XBAS,ShiftLeft(SBN2,20)), 0xF0)
        Field(PCS2, DWordAcc, Lock, Preserve)
        {
            Offset(0x0),
            D2VI, 16,
            Offset(0x2C),
            S2VI, 16,
            S2DI, 16,
        }
        OperationRegion (CAP2, SystemMemory, Add(Add(XBAS,ShiftLeft(SBN2,20)),EEC2),0x14)
        Field(CAP2,DWordAcc, NoLock,Preserve)
        {
            Offset(0x0C),    // Link Capabilities Register
            LCP2,   32,      // Link Capabilities Register Data
            Offset(0x10),
            LCT2,   16,      // Link Control register
        }
        //
        // Name: PGON
        // Description: Function to put the Pcie Endpoint in ON state
        // Input: Arg0 -> PEG index
        // Return: Nothing
        //
        Method(PGON,1,Serialized)
        {
          Store(Arg0, PION)
          //
          // Check for the GPIO support on PEG1/2/3 Configuration and Return if it is not supported.
          //
          If (LEqual(PION, 0))
          {
            If (LEqual(P1GP, 0x0))
            {
              Return ()
            }
          }
          ElseIf (LEqual(PION, 1))
          {
            If (LEqual(P2GP, 0x0))
            {
              Return ()
            }
          }
          ElseIf (LEqual(PION, 2))
          {
            If (LEqual(P3GP, 0x0))
            {
              Return ()
            }
          }
          Store(\XBAS, PEBA)
          Store(GDEV(PION), PDEV)
          Store(GFUN(PION), PFUN)
          /// de-assert CLK_REQ MSK
          PGSC(Arg0, 1)
          If (LEqual(CCHK(PION, 1), 0))
          {
            Return ()
          }
          //Power on the Endpoint
          GPPR(PION, 1)
          // Restore PEG Recipe before program L23R2DT
          \_SB.PC00.PEG1.RAVR()
            RTEN(PION)  // Link Enable for RTD3
          //Program BND*SPARE.BNDL_PWRDN
          //PowerOff unused bundles for PEGs
          //Ref: HSW_PCIe_HAS_1.0.docx [Table 15 - Bifurcation and reversal port and pin mappings]
    
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>-       
          //If (LNotEqual(PBGE, 0))
          //{
          //  If (SBDL(PION))
          //  {
          //    //PowerUpAllBundles
          //    PUAB(PION)
          //    //Get BndlPwrdnCount
          //    Store (GUBC(PION), CBDL) //BndlPwrdnCount
          //    //Get MaxBndlPwrdnCount
          //    Store(GMXB(PION), MBDL)
          //    If (LGreater(CBDL, MBDL))
          //    {
          //      Store(MBDL, CBDL)
          //    }
          //    //PowerDownUnusedBundles
          //    PDUB(PION, CBDL)
          //  }
          //}
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<-       
          // Re-store the DGPU Subsystem VendorID, DeviceID & Link control register data
          If (LEqual(PION, 0))
          {
            Store(H0VI, S0VI)
            Store(H0DI, S0DI)
            Or(And(ELC0,0x0043),And(LCT0,0xFFBC),LCT0)
          }
          ElseIf (LEqual(PION, 1))
          {
            Store(H1VI, S1VI)
            Store(H1DI, S1DI)
            Or(And(ELC1,0x0043),And(LCT1,0xFFBC),LCT1)
          }
          ElseIf (LEqual(PION, 2))
          {
            Store(H2VI, S2VI)
            Store(H2DI, S2DI)
            Or(And(ELC2,0x0043),And(LCT2,0xFFBC),LCT2)
          }
          Return ()
        } // End of Method(PGON,1,Serialized)
        //
        // Name: PGOF
        // Description: Function to put the Pcie Endpoint in OFF state
        // Input: Arg0 -> PEG index
        // Return: Nothing
        //
        Method(PGOF,1,Serialized)
        {
          Store(Arg0, PIOF)
          //
          // Check for the GPIO support on PEG1/2/3 Configuration and Return if it is not supported.
          //
          If (LEqual(PIOF, 0))
          {
            If (LEqual(P1GP, 0x0))
            {
              Return ()
            }
          }
          ElseIf (LEqual(PIOF, 1))
          {
            If (LEqual(P2GP, 0x0))
            {
              Return ()
            }
          }
          ElseIf (LEqual(PIOF, 2))
          {
            If (LEqual(P3GP, 0x0))
            {
              Return ()
            }
          }
    
          Store(\XBAS, PEBA)
          Store(GDEV(PIOF), PDEV)
          Store(GFUN(PIOF), PFUN)
    
          If (LEqual(CCHK(PIOF, 0), 0))
          {
    
            Return ()
          }
    
          // Save Endpoint Link Control register, Subsystem VendorID & Device ID, Link capability Data
          If (LEqual(Arg0, 0)) //PEG10
          {
            Store(LCT0, ELC0)
            Store(S0VI, H0VI)
            Store(S0DI, H0DI)
            Store(LCP0, ECP0)
          }
          ElseIf (LEqual(Arg0, 1)) //PEG11
          {
            Store(LCT1, ELC1)
            Store(S1VI, H1VI)
            Store(S1DI, H1DI)
            Store(LCP1, ECP1)
          }
          ElseIf (LEqual(Arg0, 2)) //PEG12
          {
            Store(LCT2, ELC2)
            Store(S2VI, H2VI)
            Store(S2DI, H2DI)
            Store(LCP2, ECP2)
          }
          \_SB.PC00.PEG1.SAVR()
            RTDS(PIOF)
          // PowerOff all bundles for PEGs
          // Program BND*SPARE.BNDL_PWRDN
          //Ref: HSW_PCIe_HAS_1.0.docx [Table 15 - Bifurcation and reversal port and pin mappings]
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>-       
          //If (LNotEqual(PBGE, 0))
          //{
          //  If (SBDL(PIOF))
          //  {
          //    //Get MaxBndlPwrdnCount
          //    Store(GMXB(PIOF), MBDL)
          //    //PowerDownUnusedBundles
          //    PDUB(PIOF, MBDL)
          //  }
          //}
    //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<-       
          /// assert CLK_REQ MSK
          ///
          /// On RTD3 entry, BIOS will instruct the PMC to disable source clocks.
          /// This is done through sending a PMC IPC command.
          ///
          PGSC(Arg0, 0)
          //
          // Delay PERST# assertion for the time passed by the driver.
          //
          If(LEqual(Arg0, 0)) {
            Divide(\_SB.PC00.PEG1.LNRD, 1000, Local0, Local1)
            Sleep(Local1)
          } ElseIf(LEqual(Arg0, 1)) {
            Divide(\_SB.PC00.PEG2.LNRD, 1000, Local0, Local1)
            Sleep(Local1)
          } ElseIf(LEqual(Arg0, 2)) {
            Divide(\_SB.PC00.PEG3.LNRD, 1000, Local0, Local1)
            Sleep(Local1)
          }
          //Power-off the Endpoint
          GPPR(PIOF, 0)
          //Method to set Wake GPIO ownership from GPIO to ACPI for Device Initiated RTD3
          DIWK(PIOF)
          Return ()
        } // End of Method(PGOF,1,Serialized)
        //
        // Name: MMRD
        // Description: Function to read a Dword from PCIE-MMIO
        // Input: Arg0 -> PCIE base address
        //        Arg1 -> Bus
        //        Arg2 -> Device
        //        Arg3 -> Function
        //        Arg4 -> Register offset
        // Return: Dword data read from PCIE-MMIO
        //
        Method(MMRD, 5, Serialized)
        {
          Store(Arg0, Local7)
          Or(Local7, ShiftLeft(Arg1, 20), Local7)
          Or(Local7, ShiftLeft(Arg2, 15), Local7)
          Or(Local7, ShiftLeft(Arg3, 12), Local7)
          Or(Local7, Arg4, Local7)
    
          OperationRegion(PC00, SystemMemory, Local7, 4)
          Field(PC00, ByteAcc,NoLock,Preserve)
          {
            TEMP, 32
          }
    
          Return(TEMP)
        } // End of Method(MMRD,5)
    
    
        //
        // Name: GULC
        // Description: Function to determine the Unused lanes
        //              To determine how many lanes we can shut-off to save power.
        //              For eg: if x4 card is plugged in x16 slot [16-4=12] we can shut-off 12 lanes to save power
        // Input: Arg0 -> Endpoint's Link Capabilities Register
        // Return: Number of lanes that is not used & can be shut-off to save power
        //
        Method(GULC,1)
        {
          Store(MMRD(PEBA, PBUS, PDEV, PFUN, 0x0AC), Local7)
          ShiftRight(Local7, 4, Local7)
          And(Local7,0x3F,Local7)
    
          Store(Arg0, Local6)
          ShiftRight(Local6, 4, Local6)
          And(Local6,0x3F,Local6)
    
          //Local7: PEG Controller's Maximum Link Width [LCAP.MLW]
          //Local6: Endpoint's Maximum Link Width
          If (LGreater(Local7, Local6))
          {
            Subtract (Local7, Local6, Local0)
          }
          Else
          {
            Store (0, Local0)
          }
    
          Return(Local0) //Unused lanes count
        } // End of Method(GULC,1)
    
        //
        // Name: GMXB
        // Description: Function to determine the max bundles supported in a given PEG controller
        //              For eg: x16 slot has 16 lanes [16/2 = 8 bundles]
        // Input: Arg0 -> PEG index
        // Return: Max bundles supported for the given PEG controller
        //
        Method(GMXB,1)
        {
          //HSTR: HwStrap [FUSESCMN.PEG1CFGSEL]
          If (LEqual(Arg0, 0))  {
            Store(HST0, HSTR)
          }
          ElseIf(LEqual(Arg0, 1)) {
            Store(HST1, HSTR)
          }
          ElseIf(LEqual(Arg0, 2)) {
            Store(HST2, HSTR)
          }
    
          ShiftRight(HSTR, 16, HSTR)
          And(HSTR, 0x3, HSTR)
    
          If (LEqual(Arg0, 0)) //PEG10
          {
            If (LEqual(HSTR, 3)) //SA_PEG_x16_x0_x0
            {
              Store (8, Local0)
            }
            Else
            {
              Store (4, Local0)
            }
          }
          ElseIf (LEqual(Arg0, 1)) //PEG11
          {
            If (LEqual(HSTR, 2)) //SA_PEG_x8_x8_x0
            {
              Store (4, Local0)
            }
            ElseIf (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              Store (2, Local0)
            }
          }
          ElseIf (LEqual(Arg0, 2)) //PEG12
          {
            If (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              Store (2, Local0)
            }
            ElseIf (LEqual(HSTR, 1)) //SA_PEG_x8_x0_x4
            {
              Store (2, Local0)
            }
          }
    
          Return(Local0)
        } // End of Method(GMXB,1)
    
        //
        // Name: PUAB
        // Description: Function to Power Up all the bundles in a given PEG controller
        //              During _OFF call bundles will be powered down
        //              During _ON call bundles needs to be powered up
        // Input: Arg0 -> PEG index
        // Return: Nothing
        //
        Method(PUAB,1)
        {
          Store (0, FBDL) //BndlPwrdnFirst
          Store (0, CBDL) //BndlPwrdnCount
    
          //HSTR: HwStrap [FUSESCMN.PEG1CFGSEL]
          //LREV: LaneReversal [PEGTST.LANEREVSTS]
          If (LEqual(Arg0, 0))  {
            Store(HST0, HSTR)
            Store(LRV0, LREV)
          }
          ElseIf(LEqual(Arg0, 1)) {
            Store(HST1, HSTR)
            Store(LRV1, LREV)
          }
          ElseIf(LEqual(Arg0, 2)) {
            Store(HST2, HSTR)
            Store(LRV2, LREV)
          }
    
          ShiftRight(HSTR, 16, HSTR)
          And(HSTR, 0x3, HSTR)
    
          ShiftRight(LREV, 20, LREV)
          And(LREV, 0x1, LREV)
    
          If (LEqual(Arg0, 0)) //PEG10
          {
            If (LEqual(HSTR, 3)) //SA_PEG_x16_x0_x0
            {
              Store (0, FBDL)
              Store (8, CBDL)
            }
            Else
            {
              If(LEqual(LREV,0))
              {
                Store (0, FBDL)
                Store (4, CBDL)
              }
              Else
              {
                Store (4, FBDL)
                Store (4, CBDL)
              }
            }
          }
          ElseIf (LEqual(Arg0, 1)) //PEG11
          {
            If (LEqual(HSTR, 2)) //SA_PEG_x8_x8_x0
            {
              If(LEqual(LREV,0))
              {
                Store (4, FBDL)
                Store (4, CBDL)
              }
              Else
              {
                Store (0, FBDL)
                Store (4, CBDL)
              }
            }
            ElseIf (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              If(LEqual(LREV,0))
              {
                Store (4, FBDL)
                Store (2, CBDL)
              }
              Else
              {
                Store (2, FBDL)
                Store (2, CBDL)
              }
            }
          }
          ElseIf (LEqual(Arg0, 2)) //PEG12
          {
            If (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              If(LEqual(LREV,0))
              {
                Store (6, FBDL)
                Store (2, CBDL)
              }
              Else
              {
                Store (0, FBDL)
                Store (2, CBDL)
              }
            }
            ElseIf (LEqual(HSTR, 1)) //SA_PEG_x8_x0_x4
            {
              If(LEqual(LREV,0))
              {
                Store (6, FBDL)
                Store (2, CBDL)
              }
              Else
              {
                Store (0, FBDL)
                Store (2, CBDL)
              }
            }
          }
    
          Store (1, INDX)
          If (LNotEqual(CBDL,0))
          {
            While(LLessEqual(INDX, CBDL))
            {
              If(LEqual(P0VI, IVID))
              {
    
              }
              ElseIf(LNotEqual(P0VI, IVID))
              {
                If(LEqual(FBDL,0))
                {
                  Store (0, BSP1)
                }
                If(LEqual(FBDL,1))
                {
                  Store (0, BSP2)
                }
                If(LEqual(FBDL,2))
                {
                  Store (0, BSP3)
                }
                If(LEqual(FBDL,3))
                {
                  Store (0, BSP4)
                }
                If(LEqual(FBDL,4))
                {
                  Store (0, BSP5)
                }
                If(LEqual(FBDL,5))
                {
                  Store (0, BSP6)
                }
                If(LEqual(FBDL,6))
                {
                  Store (0, BSP7)
                }
                If(LEqual(FBDL,7))
                {
                  Store (0, BSP8)
                }
              }
              Increment (FBDL)
              Increment (INDX)
            }
          }
        } // End of Method(PUAB,1)
    
        //
        // Name: PDUB
        // Description: Function to Power Down the unused bundles in a given PEG controller
        //              During _OFF call bundles will be powered down
        //              During _ON call bundles needs to be powered up [switch off only the unused bundles]
        // Input: Arg0 -> PEG index
        //        Arg1 -> BndlPwrdnCount
        // Return: Nothing
        //
        Method(PDUB,2)
        {
          Store (0, FBDL) //BndlPwrdnFirst
          Store (Arg1, CBDL) //BndlPwrdnCount
    
          If (LEqual(CBDL,0))
          {
            // All lanes are used. Do nothing
            Return ()
          }
    
          //HSTR: HwStrap [FUSESCMN.PEG1CFGSEL]
          //LREV: LaneReversal [PEGTST.LANEREVSTS]
          If (LEqual(Arg0, 0))  {
            Store(HST0, HSTR)
            Store(LRV0, LREV)
          }
          ElseIf(LEqual(Arg0, 1)) {
            Store(HST1, HSTR)
            Store(LRV1, LREV)
          }
          ElseIf(LEqual(Arg0, 2)) {
            Store(HST2, HSTR)
            Store(LRV2, LREV)
          }
    
          ShiftRight(HSTR, 16, HSTR)
          And(HSTR, 0x3, HSTR)
    
          ShiftRight(LREV, 20, LREV)
          And(LREV, 0x1, LREV)
    
          If (LEqual(Arg0, 0)) //PEG10
          {
            If (LEqual(HSTR, 3)) //SA_PEG_x16_x0_x0
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(8, CBDL), FBDL) //8 - (UnusedLanes / 2)
              }
              Else
              {
                Store (0, FBDL)
              }
            }
            Else
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(4, CBDL), FBDL) //4 - (UnusedLanes / 2)
              }
              Else
              {
                Store (4, FBDL)
              }
            }
          }
          ElseIf (LEqual(Arg0, 1)) //PEG11
          {
            If (LEqual(HSTR, 2)) //SA_PEG_x8_x8_x0
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(8, CBDL), FBDL) //8 - (UnusedLanes / 2)
              }
              Else
              {
                Store (0, FBDL)
              }
            }
            ElseIf (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(6, CBDL), FBDL) //6 - (UnusedLanes / 2)
              }
              Else
              {
                Store (2, FBDL)
              }
            }
          }
          ElseIf (LEqual(Arg0, 2)) //PEG12
          {
            If (LEqual(HSTR, 0)) //SA_PEG_x8_x4_x4
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(8, CBDL), FBDL) //8 - (UnusedLanes / 2)
              }
              Else
              {
                Store (0, FBDL)
              }
            }
            ElseIf (LEqual(HSTR, 1)) //SA_PEG_x8_x0_x4
            {
              If(LEqual(LREV,0))
              {
                Store (Subtract(8, CBDL), FBDL) //8 - (UnusedLanes / 2)
              }
              Else
              {
                Store (0, FBDL)
              }
            }
          }
    
          Store (1, INDX)
          While(LLessEqual(INDX, CBDL)) //< Check that bundles need to be powered down
          {
            If(LEqual(P0VI, IVID))
            {
    
            }
            ElseIf(LNotEqual(P0VI, IVID))
            {
              If(LEqual(FBDL,0))
              {
                Store (1, BSP1)
              }
              If(LEqual(FBDL,1))
              {
                Store (1, BSP2)
              }
              If(LEqual(FBDL,2))
              {
                Store (1, BSP3)
              }
              If(LEqual(FBDL,3))
              {
                Store (1, BSP4)
              }
              If(LEqual(FBDL,4))
              {
                Store (1, BSP5)
              }
              If(LEqual(FBDL,5))
              {
                Store (1, BSP6)
              }
              If(LEqual(FBDL,6))
              {
                Store (1, BSP7)
              }
              If(LEqual(FBDL,7))
              {
                Store (1, BSP8)
              }
            }
            Increment (FBDL)
            Increment (INDX)
          }
        } // End of Method(PDUB,2)
    
        //
        // Name: SBDL
        // Description: Function to check whether Bundle power down is enabled in setup or not
        // Input: Arg0 -> PEG index
        // Return: 0 - Disabled, 1 - Enabled
        //
        Method(SBDL,1)
        {
    
          If (LEqual(Arg0, 0))
          {
            If (LEqual(P0UB, 0x00))
            {
              Return(0)
            }
          }
          ElseIf (LEqual(Arg0, 1))
          {
            If (LEqual(P1UB, 0x00))
            {
              Return(0)
            }
          }
          ElseIf (LEqual(Arg0, 2))
          {
            If (LEqual(P2UB, 0x00))
            {
              Return(0)
            }
          }
          Else
          {
            Return(0)
          }
    
          Return(1)
        } // End of Method(SBDL,1)
    
    
        //
        // Name: GUBC
        // Description: Function to determine the Unused bundles
        //              To determine how many bundles we can shut-off to save power.
        //              For eg: if x4 card is plugged in x16 slot [16-4=12] we can shut-off 12/2=6 bundles to save power
        // Input: Arg0 -> PEG index
        // Return: Number of bundles that is not used & can be shut-off to save power
        //
        Method(GUBC,1)
        {
          //Local7: Unused bundle count
          //Local6: Endpoint's Link Capabilities Register data
          Store(0, Local7)
    
          //Re-store the Endpoint's Link Capabilities Register data
          If (LEqual(Arg0, 0))
          {
            Store(LCP0, Local6)
          }
          ElseIf (LEqual(Arg0, 1))
          {
            Store(LCP1, Local6)
          }
          ElseIf (LEqual(Arg0, 2))
          {
            Store(LCP2, Local6)
          }
    
          If (LEqual(Arg0, 0))
          {
            If (LEqual(P0UB, 0xFF)) //AUTO
            {
              Store (GULC(Local6), Local5) //UnusedLanes
              Store (Divide(Local5,2), Local7) //BndlPwrdnCount
            }
            ElseIf (LNotEqual (P0UB, 0x00)) //1...8 bundles
            {
              Store (P0UB, Local7) //BndlPwrdnCount
            }
          }
          ElseIf (LEqual(Arg0, 1))
          {
            If (LEqual(P1UB, 0xFF)) //AUTO
            {
              Store (GULC(Local6), Local5) //UnusedLanes
              Store (Divide(Local5,2), Local7) //BndlPwrdnCount
            }
            ElseIf (LNotEqual (P1UB, 0x00)) //1...8 bundles
            {
              Store (P1UB, Local7) //BndlPwrdnCount
            }
          }
          ElseIf (LEqual(Arg0, 2))
          {
            If (LEqual(P2UB, 0xFF)) //AUTO
            {
              Store (GULC(Local6), Local5) //UnusedLanes
              Store (Divide(Local5,2), Local7) //BndlPwrdnCount
            }
            ElseIf (LNotEqual (P2UB, 0x00)) //1...8 bundles
            {
              Store (P2UB, Local7) //BndlPwrdnCount
            }
          }
    
          Return(Local7) //Unused bundles count
        } // End of Method(GUBC,1)
    
        //
        // Name: DIWK
        // Description: Function which set the GPIO ownership to ACPI for device initiated RTD3
        // Input: PEG Index
        // Return: Nothing
        //
        Method(DIWK,1)
        {
          If (LEqual(Arg0, 0))
          {
            \_SB.PC00.PEG1.P1EW()
          }
          ElseIf (LEqual(Arg0, 1))
          {
            \_SB.PC00.PEG2.P2EW()
          }
          ElseIf (LEqual(Arg0, 2))
          {
            \_SB.PC00.PEG3.P3EW()
          }
        }
    
        //
        // Name: GDEV
        // Description: Function to return the PEG device no for the given PEG index
        // Input: Arg0 -> PEG index
        // Return: PEG device no for the given PEG index
        //
        Method(GDEV,1)
        {
          If(LEqual(Arg0, 0))
          {
            Store(0x1, Local0) //Device1-Function0 = 00001.000
          }
          ElseIf(LEqual(Arg0, 1))
          {
            Store(0x1, Local0) //Device1-Function1 = 00001.001
          }
          ElseIf(LEqual(Arg0, 2))
          {
            Store(0x1, Local0) //Device1-Function2 = 00001.010
          }
    
          Return(Local0)
        } // End of Method(GDEV,1)
    
        //
        // Name: GFUN
        // Description: Function to return the PEG function no for the given PEG index
        // Input: Arg0 -> PEG index
        // Return: PEG function no for the given PEG index
        //
        Method(GFUN,1)
        {
          If(LEqual(Arg0, 0))
          {
            Store(0x0, Local0) //Device1-Function0 = 00001.000
          }
          ElseIf(LEqual(Arg0, 1))
          {
            Store(0x1, Local0) //Device1-Function1 = 00001.001
          }
          ElseIf(LEqual(Arg0, 2))
          {
            Store(0x2, Local0) //Device1-Function2 = 00001.010
          }
    
          Return(Local0)
        } // End of Method(GFUN,1)
    
        //
        // Name: CCHK
        // Description: Function to check whether _ON/_OFF sequence is allowed to execute for the given PEG controller or not
        // Input: Arg0 -> PEG index
        //        Arg1 -> 0 means _OFF sequence, 1 means _ON sequence
        // Return: 0 - Don't execute the flow, 1 - Execute the flow
        //
        Method(CCHK,2)
        {
    
          //Check for Referenced PEG controller is present or not
          If(LEqual(Arg0, 0))
          {
            Store(P0VI, Local7)
          }
          ElseIf(LEqual(Arg0, 1))
          {
            Store(P1VI, Local7)
          }
          ElseIf(LEqual(Arg0, 2))
          {
            Store(P2VI, Local7)
          }
    
          If(LEqual(Local7, IVID))
          {
            Return(0)
          }
    
          If(LNotEqual(Arg0, 0))
          {
            //Check for PEG1 controller presence
            Store(P0VI, Local7)
            If(LEqual(Local7, IVID))
            {
              Return(0)
            }
          }
    
          //If Endpoint is not present[already disabled] before executing PGOF then don't call the PGOF method
          //If Endpoint is present[already enabled] before executing PGON then don't call the PGON method
          If(LEqual(Arg1, 0))
          {
            //_OFF sequence condition check
            If(LEqual(Arg0, 0))
            {
              If(LEqual(SGPI(P1GP, PWE1, PWG1, PWA1), 0))
              {
                Return(0)
              }
            }
            If(LEqual(Arg0, 1))
            {
              If(LEqual(SGPI(P2GP, PWE2, PWG2, PWA2), 0))
              {
                Return(0)
              }
            }
            If(LEqual(Arg0, 2))
            {
              If(LEqual(SGPI(P3GP, PWE3, PWG3, PWA3), 0))
              {
                Return(0)
              }
            }
          }
          ElseIf(LEqual(Arg1, 1))
          {
            //_ON sequence condition check
            If(LEqual(Arg0, 0))
            {
              If(LEqual(SGPI(P1GP, PWE1, PWG1, PWA1), 1))
              {
                Return(0)
              }
            }
            If(LEqual(Arg0, 1))
            {
              If(LEqual(SGPI(P2GP, PWE2, PWG2, PWA2), 1))
              {
                Return(0)
              }
            }
            If(LEqual(Arg0, 2))
            {
              If(LEqual(SGPI(P3GP, PWE3, PWG3, PWA3), 1))
              {
                Return(0)
              }
            }
          }
    
          Return(1)
        } // End of Method(CCHK,2)
    
    
        //
        // Name: NTFY
        // Description: Function to issue Notify command for the given PEG controller
        // Input: Arg0 -> PEG index
        //        Arg1 -> Notification value
        // Return: Nothing
        //
        Method(NTFY,2)
        {
    
          If (LEqual(Arg0, 0))
          {
            Notify(\_SB.PC00.PEG1,Arg1)
          }
          ElseIf (LEqual(Arg0, 1))
          {
            Notify(\_SB.PC00.PEG2,Arg1)
          }
          ElseIf (LEqual(Arg0, 2))
          {
            Notify(\_SB.PC00.PEG3,Arg1)
          }
        } // End of Method(NTFY,2)
    
        //
        // Name: GPPR
        // Description: Function to do Endpoint ON/OFF using GPIOs
        //              There are two GPIOs currently used to control Third Party Vendor[TPV] DGPU Endpoint devices:
        //              (1) DGPU_PWR_EN [used for Power control]
        //              (2) DGPU_HOLD_RST[used for Reset control]
        // Input: Arg0 -> PEG index
        //        Arg1 -> 0 means _OFF sequence, 1 means _ON sequence
        // Return: Nothing
        //
        Method(GPPR,2)
        {
    
          If(LEqual(Arg1, 0))
          {
            //_OFF sequence GPIO programming
            If(LEqual(Arg0, 0))
            {
              SGPO(P1GP, HRE1, HRG1, HRA1, 1) // Assert PCIe0/dGPU_HOLD_RST# (PERST#)
              Sleep(DLHR)                     // As per the PCIe spec, Wait for 'given'ms after Assert the Reset
              SGPO(P1GP, PWE1, PWG1, PWA1, 0) // Deassert PCIe0/dGPU_PWR_EN#
            }
    
            If(LEqual(Arg0, 1))
            {
              SGPO(P2GP, HRE2, HRG2, HRA2, 1) // Assert PCIe1_HOLD_RST# (PERST#)
              Sleep(DLHR)                     // As per the PCIe spec, Wait for 'given'ms after Assert the Reset
              SGPO(P2GP, PWE2, PWG2, PWA2, 0) // Deassert PCIe1_PWR_EN#
            }
    
            If(LEqual(Arg0, 2))
            {
              SGPO(P3GP, HRE3, HRG3, HRA3, 1) // Assert PCIe2_HOLD_RST# (PERST#)
              Sleep(DLHR)                     // As per the PCIe spec, Wait for 'given'ms after Assert the Reset
              SGPO(P3GP, PWE3, PWG3, PWA3, 0) // Deassert PCIe2_PWR_EN#
            }
          }
          ElseIf(LEqual(Arg1, 1))
          {
            //_ON sequence GPIO programming
            If(LEqual(Arg0, 0))
            {
              SGPO(P1GP, PWE1, PWG1, PWA1, 1) //Assert dGPU_PWR_EN#
    
              Sleep(DLPW) // Wait for 'given'ms for power to get stable
              SGPO(P1GP, HRE1, HRG1, HRA1, 0) //Deassert dGPU_HOLD_RST# as per the PCIe spec
    
              Sleep(DLHR) // Wait for 'given'ms after Deassert
            }
    
            If(LEqual(Arg0, 1))
            {
              SGPO(P2GP, PWE2, PWG2, PWA2, 1) //Assert dGPU_PWR_EN#
    
              Sleep(DLPW) // Wait for 'given'ms for power to get stable
              SGPO(P2GP, HRE2, HRG2, HRA2, 0) //Deassert dGPU_HOLD_RST# as per the PCIe spec
    
              Sleep(DLHR) // Wait for 'given'ms after Deassert
            }
    
            If(LEqual(Arg0, 2))
            {
              SGPO(P3GP, PWE3, PWG3, PWA3, 1) //Assert dGPU_PWR_EN#
    
              Sleep(DLPW) // Wait for 'given'ms for power to get stable
              SGPO(P3GP, HRE3, HRG3, HRA3, 0) //Deassert dGPU_HOLD_RST# as per the PCIe spec
    
              Sleep(DLHR) // Wait for 'given'ms after Deassert
            }
          }
        } // End of Method(GPPR,2)
    
        //
        // Name: SGPO [PCIe GPIO Write]
        // Description: Function to write into PCIe GPIO
        // Input: Arg0 -> Gpio Support
        //        Arg1 -> Expander Number
        //        Arg2 -> Gpio Number
        //        Arg3 -> Active Information
        //        Arg4 -> Value to write
        // Return: Nothing
        //
        Method(SGPO, 5, Serialized)
        {
          //
          // Invert if Active Low
          //
          If (LEqual(Arg3,0))
          {
            Not(Arg4, Arg4)
            And(Arg4, 0x01, Arg4)
          }
          If (LEqual(Arg0, 0x01))
          {
            //
            // PCH based GPIO
            //
            If (CondRefOf(\_SB.SGOV))
            {
              \_SB.SGOV(Arg2, Arg4)
            }
          }
        } // End of Method(SGPO)
    
        //
        // Name: SGPI [PCIe GPIO Read]
        // Description: Function to Read from PCIe GPIO
        // Input: Arg0 -> Gpio Support
        //        Arg1 -> Expander Number
        //        Arg2 -> Gpio Number
        //        Arg3 -> Active Information
        // Return: GPIO value
        //
        
        Method(SGPI, 4, Serialized)
        {
          If (LEqual(Arg0, 0x01))
          {
            //
            // PCH based GPIO
            //
            If (CondRefOf(\_SB.GGOV))
            {
              Store(\_SB.GGOV(Arg2), Local0)
            }
          }
          //
          // Invert if Active Low
          //
          If (LEqual(Arg3,0))
          {
            Not(Local0, Local0)
            And (Local0, 0x01, Local0)
          }
    
          Return(Local0)
        } // End of Method(SGPI)
    
        //
        // Name: PGSC [PEG port source clock control]
        // Description: Function to enable/disable PEG port source clocks
        // Input: Arg0 -> PEG index
        //        Arg1 -> Enable/Disable Clock (0 = Disable, 1 = Enable)
        // Return: Nothing
        //
        Method(PGSC, 2, Serialized)
        {
          If(LEqual(Arg0, 0)) {       // CPU PCIE RP 01 - BDF 010
            Store (P1SC, Local0)
          } ElseIf(LEqual(Arg0, 1)) { // CPU PCIE RP 02 - BDF 011
            Store (P2SC, Local0)
          } ElseIf(LEqual(Arg0, 2)) { // CPU PCIE RP 03 - BDF 012
            Store (P3SC, Local0)
          } Else {
            Return()
          }
    
          SPCO (Local0, Arg1)
        }
    
    
    } // End of Scope (\_SB.PC00)

      /** @file
        This file contains the device definitions of the SystemAgent
        PCIE ACPI Reference Code.
      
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
      
          //
          // Name: RTEN
          // Description: Function to Enable the link for RTD3 [RCTL.L22DT]
          // Input: PEG Index
          // Return: Nothing
          //
          Method(RTEN,1)
          {
            If (LEqual(Arg0, 0))
            {
              Store(1, Q0L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
              Sleep(16)
              Store(0, Local0)
              /// Wait up to 12 ms for transition to Detect
              While(Q0L0) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (0, P0RM)
      
              //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:0 0xc20 BIT4 = 0 & BIT5 = 0
              Store (0, P0AP)
            }
            ElseIf (LEqual(Arg0, 1))
            {
              Store(1, Q1L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
              Sleep(16)
              Store(0, Local0)
              /// Wait up to 12 ms for transition to Detect
              While(Q1L0) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (0, P1RM)
      
              //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:1 0xc20 BIT4 = 0 & BIT5 = 0
              Store (0, P1AP)
            }
            ElseIf (LEqual(Arg0, 2))
            {
              Store(1, Q2L0) /// Set L23_Rdy to Detect Transition  (L23R2DT)
              Sleep(16)
              Store(0, Local0)
              /// Wait up to 12 ms for transition to Detect
              While(Q2L0) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (0, P2RM)
      
              //Program AFEOVR.RXSQDETOVR : Additional Power savings: Set 0:1:2 0xc20 BIT4 = 0 & BIT5 = 0
              Store (0, P2AP)
            }
          } // End of Method(RTEN,1)
      
          //
          // Name: RTDS
          // Description: Function to Disable link for RTD3 [RCTL.L23ER]
          // Input: PEG Index
          // Return: Nothing
          //
          Method(RTDS,1)
          {
            If (LEqual(Arg0, 0))
            {
              /// Set L23_Rdy Entry Request (L23ER)
              Store(1, Q0L2)
              Sleep(16)
              Store(0, Local0)
              While(Q0L2) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (1, P0RM)
      
              //Program AFEOVR.RXSQDETOVR: Set 0:1:0 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
              Store (3, P0AP)
            }
            ElseIf (LEqual(Arg0, 1))
            {
              /// Set L23_Rdy Entry Request (L23ER)
              Store(1, Q1L2)
              Sleep(16)
              Store(0, Local0)
              While(Q1L2) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (1, P1RM)
      
              //Program AFEOVR.RXSQDETOVR: Set 0:1:1 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
              Store (3, P1AP)
            }
            ElseIf (LEqual(Arg0, 2))
            {
              /// Set L23_Rdy Entry Request (L23ER)
              Store(1, Q2L2)
              Sleep(16)
              Store(0, Local0)
              While(Q2L2) {
                If(Lgreater(Local0, 4))
                {
                  Break
                }
                Sleep(16)
                Increment(Local0)
              }
              //override "robust squelch mechanism"
              Store (1, P2RM)
      
              //Program AFEOVR.RXSQDETOVR: Set 0:1:2 0xc20 BIT4 = 1 & BIT5 = 1: 11 = Squelch detector output overridden to 1
              Store (3, P2AP)
            }
          } // End of Method(RTDS,1)
      
      } // End of Scope (\_SB.PCI0)

  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<* 
}
