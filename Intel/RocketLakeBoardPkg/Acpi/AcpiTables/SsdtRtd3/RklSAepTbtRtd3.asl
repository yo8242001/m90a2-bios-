/** @file
  ACPI RTD3 SSDT table for RKL S UDimm AEP (TBT version)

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

DefinitionBlock (
    "Rtd3.aml",
    "SSDT",
    2,
    "Rtd3",
    "RklSATbt",
    0x1000
    )
{
External(RTD3, IntObj)
External(S0ID)
External(OSYS)
External(HGMD)
External(\ECON, IntObj)
External(\SLTS)
External(GBED)
External(SDS9)
Include ("Rtd3Common.asl")

External(\_SB.PC00.HDAS, DeviceObj)
External(\_SB.PC00.HDAS.VDID)
External(PEPC)
External(WRTO)
External(PRST)
External(WPRP)
External(WFCP)
External(PFCP)
External(WWKP)
External(WBRS)
External(PBRS)
External(GPDI)
External(GPLI)
External(GPLP)
External(GPLR)
External(GPI1)
External(TPP1)
External(TPR1)
External(PPDI)
External(PPLI)
External(PPLP)
External(PPLR)
External(PPI1)
External(PPP1)
External(PPR1)
External(P0PE)
External(P0PP)
External(P0RE)
External(P0RP)
External(P0WP)
External(PRP0)
External(PSPE)
External(PPSP)
External(PSPR)
External(PPSR)
External(PSWP)
External(PSW2)
External(RPN2)
External(PSP1)
External(PS1P)
External(PSR1)
External(SR1P)
External(PSP2)
External(PS2P)
External(PSR2)
External(SR2P)
External(WLWK)
External(SATP)
External(STPP)
External(SSDP)
External(SDPP)
External(SSDR)
External(SDRP)
External(SSP2)
External(SPP2)
External(SSR2)
External(SRP2)
External(SD2P)
External(SDP1)
External(SD2R)
External(SDR1)
External(TPLS)
External(\_SB.PEPD, DeviceObj)
External(\_SB.GHPO, MethodObj)
External(\_SB.SHPO, MethodObj)

External(\_SB.PC00.LPCB.H_EC.PVOL)
External(\_SB.PC00.XHCI.RHUB.HS14, DeviceObj)
External(\_SB.PC00.RP04.PXSX.WIST, MethodObj)
External(\_SB.GBTR, MethodObj)
External(\_SB.BTRK, MethodObj)
External(\_SB.PC00.UA00.BTH0, DeviceObj)
External(\_SB.PC00.PEG0.PEGP, DeviceObj)
External(\_SB.PC00.RP13.PXSX, DeviceObj)
External(\_SB.PC00.RP17.PXSX, DeviceObj)
External(\_SB.PC00.I2C3, DeviceObj)
External(\_SB.PC00.I2C3.TPL1, DeviceObj)
External(\_SB.PC00.I2C3.TPL1._STA, MethodObj)
External(P1PE)
External(P1PP)
External(P1RE)
External(P1RP)
External(P1WP)
External(PRP1)
External(P2PE)
External(P2PP)
External(P2RE)
External(P2RP)
External(P2WP)
External(PRP2)
External(P3PE)
External(P3PP)
External(P3RE)
External(P3RP)
External(P3WP)
External(PRP3)

// PCIe root ports - START
    ///
    /// PCH M.2 SSD RTD3
    ///  SSDP, 32,     // [PchM2SsdPowerEnableGpio           ] Pch M.2 SSD Power Enable Gpio pin
    ///  SDPP, 8,      // [PchM2SsdPowerEnableGpioPolarity   ] Pch M.2 SSD Power Enable Gpio pin polarity
    ///  SSDR, 32,     // [PchM2SsdRstGpio                   ] Pch M.2 SSD Reset Gpio pin
    ///  SDRP, 8,      // [PchM2SsdRstGpioPolarity           ] Pch M.2 SSD Reset Gpio pin polarity
    Scope(\_SB.PC00.RP13) {
      Name(RSTG, Package() {0, 0})
      Store(SSDR, Index(RSTG, 0))
      Store(SDRP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(SSDP, Index(PWRG, 0))
      Store(SDPP, Index(PWRG, 1))
      Name(WAKG, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(WAKP, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 2)
      Include("Rtd3Pcie.asl")
      Scope(\_SB.PC00.RP13.PXSX) {
        Name (SD3E, 1)
        Include("Rtd3PcieSsdStorage.asl")
      }
    }

    ///
    /// PCH M.2 SSD2 RTD3
    ///
    ///  SSP2, 32,     // [PchM2Ssd2PowerEnableGpio          ] Pch M.2 SSD2 Power Enable Gpio pin
    ///  SPP2, 8,      // [PchM2Ssd2PowerEnableGpioPolarity  ] Pch M.2 SSD2 Power Enable Gpio pin polarity
    ///  SSR2, 32,     // [PchM2Ssd2RstGpio                  ] Pch M.2 SSD2 Reset Gpio pin
    ///  SRP2, 8,      // [PchM2Ssd2RstGpioPolarity          ] Pch M.2 SSD2  Reset Gpio pin polarity
  Scope(\_SB.PC00.RP17) {
      Name(RSTG, Package() {0, 0})
      Store(SSR2, Index(RSTG, 0))
      Store(SRP2, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(SSP2, Index(PWRG, 0))
      Store(SPP2, Index(PWRG, 1))
      Name(WAKG, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(WAKP, 0)              // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 4)
      Include("Rtd3Pcie.asl")
      Scope(\_SB.PC00.RP17.PXSX) {
        Name (SD3E, 1)
        Include("Rtd3PcieSsdStorage.asl")
      }
    }

    ///
    /// TBT Back Panel RTD3
    ///
    ///  P0WP, 32,     // [PcieSlot0WakeGpio                 ] Pch Pcie Slot 1 Wake Gpio pin
    ///  PRP0, 8,      // [PcieSlot0RpNumber                 ] Pch Pcie Slot 1 Root Port
    ///  PSP1, 32,     // [PcieSlot1PowerEnableGpio          ] Pch Pcie Slot 1 Power Enable Gpio pin
    ///  PS1P, 8,      // [PcieSlot1PowerEnableGpioPolarity  ] Pch Pcie Slot 1 Power Enable Gpio pin polarity
    ///  PSR1, 32,     // [PcieSlot1RstGpio                  ] Pch Pcie Slot 1 Rest Gpio pin
    ///  SR1P, 8,      // [PcieSlot1RstGpioPolarity          ] Pch Pcie Slot 1 Rest Gpio pin polarity

    Scope(\_SB.PC00.RP05) {
      Name(RSTG, Package() {0, 0})
      Store(PSR1, Index(RSTG, 0))
      Store(SR1P, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(PSP1, Index(PWRG, 0))
      Store(PS1P, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P0WP, WAKG)
      Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 6)
      Name(TUID, 0) // TBT RP Number 0 for RP05
      Include("Rtd3PcieTbt.asl")
      Method (TBNF, 0) {
        // TBT attached Root port specific method and needed for TBT RTD3 only.
        // It's not related to GPE event but handles CS wake up(Screen On event).
        Notify(\_SB.PC00.RP05, 0x02)   // device wake, must match with TBT attached PCIe root port.
      }
   }

    ///
    /// TBT Front Panel RTD3
    ///
    ///  PSP2, 32,     // [PcieSlot2PowerEnableGpio          ] Pcie Slot 2 Power Enable Gpio pin
    ///  PS2P, 8,      // [PcieSlot2PowerEnableGpioPolarity  ] Pcie Slot 2 Power Enable Gpio pin polarity
    ///  PSR2, 32,     // [PcieSlot2RstGpio                  ] Pcie Slot 2 Rest Gpio pin
    ///  SR2P, 8,      // [PcieSlot2RstGpioPolarity          ] Pcie Slot 2 Rest Gpio pin polarity
    ///  PSW2, 32,     // [PcieSlot2WakeGpio                 ] Pcie Slot 2 Wake Gpio pin
    ///  RPN2, 8,      // [PcieSlot2RpNumber                 ] Pcie Slot 2 Root Port Number
    Scope(\_SB.PC00.RP21) {
      Name(RSTG, Package() {0, 0})
      Store(PSR2, Index(RSTG, 0))
      Store(SR2P, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(PSP2, Index(PWRG, 0))
      Store(PS2P, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(PSW2, WAKG)
      Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 5)
      Name(TUID, 1) // TBT RP Number 1 for RP21
      Include("Rtd3PcieTbt.asl")
      Method (TBNF, 0) {
        // TBT attached Root port specific method and needed for TBT RTD3 only.
        // It's not related to GPE event but handles CS wake up(Screen On event).
        Notify(\_SB.PC00.RP21, 0x02)   // device wake, must match with TBT attached PCIe root port.
      }
    }


    ///
    /// PEG PCIE RTD3 - PEG PCIE SLOT 1 - X4 CONNECTOR
    ///
    ///  P0PE, 32,     // [PcieSlot0PowerEnableGpio          ] PEG slot 0 Power Enable Gpio pin
    ///  P0PP, 8,      // [PcieSlot0PowerEnableGpioPolarity  ] PEG slot 0 Power Enable Gpio pin polarity
    ///  P0RE, 32,     // [PcieSlot0RstGpio                  ] PEG slot 0 Reset Gpio pin
    ///  P0RP, 8,      // [PcieSlot0RstGpioPolarity          ] PEG slot 0 Reset Gpio pin polarity


    Scope(\_SB.PC00.PEG0) {
      Name(RSTG, Package() {0, 0})
      Store(P0RE, Index(RSTG, 0))
      Store(P0RP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(P0PE, Index(PWRG, 0))
      Store(P0PP, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P0WP, WAKG)
      Name(WAKP, 0)             // must be defined due to compiler bug, will be removed when fixed https://bugs.acpica.org/show_bug.cgi?id=1432
      Name(SCLK, 3)
      Include("Rtd3CpuPcie.asl")
      ///
      /// PCIe RTD3 - CPU M.2 SSD RTD3
      ///
      ///  SD2P, 32,     // [M2Ssd2PowerEnableGpio         ] PCIe x4 M.2 SSD Power Enable Gpio pin
      ///  SDP1, 8,      // [M2Ssd2PowerEnableGpioPolarity ] PCIe x4 M.2 SSD Power Enable Gpio pin polarity
      ///  SD2R, 32,     // [M2Ssd2RstGpio                 ] PCIe x4 M.2 SSD Reset Gpio pin
      ///  SDR1, 8,      // [M2Ssd2RstGpioPolarity         ] PCIe x4 M.2 SSD Reset Gpio pin polarity
      Scope(\_SB.PC00.PEG0.PEGP) {
        ///
        /// If AHCI/NVMe drive connected to GEN4 PCIe controller, change GPIO configuration for it
        ///
        If(LEqual(\SLTS,1)) {
          Store(SD2R, Index(RSTG, 0))
          Store(SDR1, Index(RSTG, 1))
          Store(SD2P, Index(PWRG, 0))
          Store(SDP1, Index(PWRG, 1))
          Store(0, WAKG)
        }
        Name (SD3E, 1)
        Include("Rtd3PcieSsdStorage.asl")
      }
    }

    ///  P1PE, 32,     // [PegSlot1PwrEnableGpioNo       ] PEG slot 1 Power Enable Gpio pin
    ///  P1PP, 8,      // [PegSlot1PwrEnableGpioPolarity ] PEG slot 1 Power Enable Gpio pin polarity
    ///  P1RE, 32,     // [PegSlot1RstGpioNo             ] PEG slot 1 Reset Gpio
    ///  P1RP, 8,      // [PegSlot1RstGpioPolarity       ] PEG slot 1 Reset Gpio pin polarity
    ///  P1WP, 32,     // [PegSlot1WakeGpioPin           ] PEG slot 1 Wake Gpio pin
    ///  PRP1, 8,      // [PegSlot1RootPort              ] PEG slot 1 Root Port
    Scope(\_SB.PC00.PEG1) {
      Name(RSTG, Package() {0, 0})
      Store(P1RE, Index(RSTG, 0))
      Store(P1RP, Index(RSTG, 1))
      Name(PWRG, Package() {0, 0})
      Store(P1PE, Index(PWRG, 0))
      Store(P1PP, Index(PWRG, 1))
      Name(WAKG, 0)
      Store(P1WP, WAKG)
      Name(WAKP, 0)
      Name(SCLK, 7)
      Include("Rtd3CpuPcie.asl")
    }

// PCIe root ports - END

//
// USB - START
//

// Note:- The USB3/2 Type-A ports doesnt require D3 cold. Since these are user connectable
// ports and needs device insertion detection to enumerate the device with screen off.
// USB3 controller should attain Link down state which is supported as part of spec for USB3.
Include ("Rtd3UsbCommon.asl")  // Do not remove this file.

Include ("Rtd3Cnvi.asl")
//
// Report BT device if CNVd is present
// RKL S M.2 Hybrid-E routing
//   USB:  HS14
//   PCIe: RP04
//
If (LOr (LAnd (\_SB.PC00.CNIP (), LEqual (CBTC, 1)), \_SB.PC00.RP04.PXSX.WIST ())) {
  Scope(\_SB.PC00.XHCI.RHUB.HS14) {
    If(\_SB.PC00.RP04.PXSX.WIST ()) {
      //
      // Power resource object for CNVd BT
      //
      PowerResource (DBTP, 0, 0)
      {
        Method(_STA, 0)
        {
          If(LEqual (\_SB.GBTR (), 1)) {
            Return (0x1)
          } Else {
            Return (0x0)
          }
        }
        Method(_ON, 0, Serialized) { // Turn on BT Core
          \_SB.BTRK (0x01)
        }
        Method(_OFF, 0, Serialized) { // Turn off BT Core
          \_SB.BTRK (0x00)
        }
      }
    }
    Name(_S0W, 2) // S0 Device Wake State
    Method (_PR0) { // Power Resource required to support D0
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
    Method (_PR2) { // Power Resource required to support D2
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
    Method (_PR3) { // Power Resource required to support D3
      If (\_SB.PC00.CNIP ()) {
        Return(Package(){BTPR})
      }
      If(\_SB.PC00.RP04.PXSX.WIST ()){
        Return(Package(){DBTP})
      }
      Return(Package(){}) // - Return NULL Power Package if BT is not present.
    }
  } // Scope(\_SB.PC00.XHCI.RHUB.HS14)
}

//
// Report BT power resource if CNVd BT is UART.
//
If (LEqual (SDS9, 2)) { // Only required for CNVd BT over UART selection
  Scope (\_SB.PC00.UA00.BTH0) {
    Method(_PS0, 0, Serialized)
    {
      \_SB.BTRK (0x01) // Turn on BT
    }
    Method(_PS3, 0, Serialized)
    {
      \_SB.BTRK (0x00) // Turn off BT
    }
  }
}

External(XDCE)
//
// XDCI - start
//
  If(LEqual(XDCE,1)) {
    Scope(\_SB)
    {
      //
      // Dummy power resource for USB D3 cold support
      //
      PowerResource(USBC, 0, 0)
      {
        Method(_STA) { Return (0xF) }
        Method(_ON) {}
        Method(_OFF) {}
      }
    }

    Scope(\_SB.PC00.XDCI)
    {
      OperationRegion (GENR, SystemMemory, Add(And(XDCB, 0xFFFFFFFFFFFFFF00), 0x10F81C), 0x4)  //AON MMIO - 10F81C: APBFC_U3PMU_CFG5
      Field (GENR, WordAcc, NoLock, Preserve)
      {
            ,   2,
        CPME,   1,    //bit2 core_pme_en
        U3EN,   1,    //bit3 u3_pme_en
        U2EN,   1     //bit4 u2_pme_en
      }

      Method (_PS3, 0, NotSerialized)
      {
        Store (One, CPME)
        Store (One, U2EN)
        Store (One, U3EN)

        \_SB.CSD3(MODPHY_SPD_GATING_XDCI)
      }
      Method (_PS0, 0, NotSerialized)
      {
        Store (Zero, CPME)
        Store (Zero, U2EN)
        Store (Zero, U3EN)

        If(LEqual(DVID,0xFFFF)) {
          Return(Zero)
        }

        \_SB.CSD0(MODPHY_SPD_GATING_XDCI)
      }

      Method (_RMV, 0, NotSerialized)  // _RMV: Removal Status
      {
        Return (Zero)
      }

      Method (_PR3, 0, NotSerialized)  // _PR3: Power Resources for D3hot
      {
        Return (Package (0x01)
        {
          USBC // return dummy package
        })
      }
    } // Scope(\_SB.PC00.XDCI)
  } // XDCE
//
// XDCI - end
//

//
// USB - END
//

If (LNotEqual(GBES,0)) {
  Scope(\_SB.PC00.GLAN)
  {
    Method (_PS3, 0, NotSerialized)
    {
      \_SB.CSD3(MODPHY_SPD_GATING_GBE)
    }
    Method (_PS0, 0, NotSerialized)
    {
      If(LNot(GBED)){  // If GBE_FDIS_PMC == 0
        \_SB.CSD0(MODPHY_SPD_GATING_GBE)
      }
    }
  } // Scope(\_SB.PC00.GLAN)
}

//
// Human Interface Devices Start
//

//
    //
    // PCH I2C3 - TouchPanel Power control
    //
    Scope(\_SB.PC00.I2C3){
      /// PS0X Method, called by PS0 method in PchSerialIo.asl
      Method(PS0X,0,Serialized)
      {
      }
      /// PS3X Method, called by PS3 method in PchSerialIo.asl
      Method(PS3X,0,Serialized)
      {
      }
      /// \ref i2c3_pr_pxtc
      ///@defgroup i2c3_scope  I2C3 Scope
      PowerResource(PXTC, 0, 0){
        Method(_STA){
          Return(PSTA())
        }

        Method(_ON){
          PON()
        }

        Method(_OFF){
          POFF()
        }
      } // End PXTC
      /// Variable:
      Name(ONTM, 0) ///ONTM: 0 - Not in Speculative ON ; Non-Zero - elapsed time in Nanosecs after Physical ON
      Method(PSTA){
        If(LEqual(\_SB.GGOV(GPLP),1)) {
          Return(0x01)
        } Else {
          Return(0x00)
        }
      }
      Method(PON, 0) /// _ON Method \n Turn on
      {
        // De-Assert GPIO RST
        \_SB.SGOV(GPLR, PPLR)
        // drive pwr high
        \_SB.SGOV(GPLP, PPLP)
        // update ONTM
        Store(Timer(), ONTM)
        // enable int line
        \_SB.SGRA(GPLI, PPLI)
      }
      Method(POFF, 0)  /// _OFF method \n Turn off
      {
        // disable int line
        Xor(PPLI, 1, Local0)
        \_SB.SGRA(GPLI, Local0)
        // drive pwr low
        Xor(PPLP, 1, Local0)
        \_SB.SGOV(GPLP, Local0)
        // Assert GPIO RST
        Xor(PPLR, 1, Local0)
        \_SB.SGOV(GPLR, Local0)
        // update ONTM
        Store(Zero , ONTM)  ///- Clear ONTM
      }

      Scope(TPL1){
        Name (TD_P, Package(){\_SB.PC00.I2C3.PXTC})               // TD_P - Touch Device Power Package

        Alias(IC1D, TD_D)                                         // TD_D - Touch Device power on delay
        Alias(\_SB.PC00.I2C3.ONTM, TD_C)                          // TD_C - Touch Device I2C controller power on timestamp

        Include("Rtd3I2cTouchDev.asl")
        Method(_PS0) { PS0X() }
        Method(_PS3) { PS3X() }
      }// End Of Scope(TPL1)

    }//  Scope(\_SB.PC00.I2C3)

//
    //Power Resource for Audio Codec
    Scope(\_SB.PC00)
    {
      PowerResource(PAUD, 0, 0) {
        /// Namespace variable used:
        Name(PSTA, One) /// PSTA: Physical Power Status of Codec 0 - OFF; 1-ON
        Name(ONTM, Zero) /// ONTM: 0 - Not in Speculative ON ; Non-Zero - elapsed time in Nanosecs after Physical ON

        Name(_STA, One) /// _STA: PowerResource Logical Status 0 - OFF; 1-ON

        ///@defgroup pr_paud Power Resource for onboard Audio CODEC

        Method(_ON, 0){     /// _ON method \n
          Store(One, _STA)        ///- Set Logocal power state
          PUAM() ///- Call PUAM() to tansition Physical state to match current logical state
                    ///@addtogroup pr_paud
        } // End _ON

        Method(_OFF, 0){    /// _OFF method \n
          Store(Zero, _STA)    ///- Set the current power state
          PUAM() ///- Call PUAM() to tansition Physical state to match current logical state
        ///@addtogroup pr_paud
        } // End _OFF

        ///  PUAM - Power Resource User Absent Mode for onboard Audio CODEC
        ///  Arguments:
        ///
        ///  Uses:
        ///      _STA - Variable updated by Power Resource _ON/_OFF methods \n
        ///      \\UAMS - Variable updated by GUAM method to show User absent present \n
        ///      ONTM - Local variable to store ON time during Speculative ON \n
        /// ______________________________
        // |  Inputs      |   Outputs    |
        // ______________________________
        // | _STA | \UAMS | GPIO | ONTM |
        // ______________________________
        // |   1  |   0   | ON   |   !0 |
        // |   1  |   !0  | ON   |   !0 |
        // |   0  |   0   | ON   |   !0 |
        // |   0  |   !0  | OFF  |   0  |
        // ______________________________
                    /**
                    <table>
                    <tr> <th colspan="2"> Inputs <th colspan="2"> Output
                    <tr> <th>_STA <th> \\UAMS <th> GPIO <th>ONTM
                    <tr> <td>1 <td>0 <td>ON <td>!0
                    <tr> <td>1 <td>!0<td>ON <td>!0
                    <tr> <td>0 <td>0 <td>ON <td>!0
                    <tr> <td>0 <td>!0<td>OFF<td> 0
                    </table>
                    **/
        ///@addtogroup pr_paud_puam
        Method(PUAM, 0, Serialized)
        {
                // power rail = NOT there for ICL U
                // Note:- Audio Power enable need not be implemented by default and need rework if we need power control.
          If (LAnd(LEqual(^_STA, Zero), LNotEqual(\UAMS, Zero))) { ///New state = OFF Check if (_STA ==0 && \UAMS != 0) \n
          } Else { /// New state = ON (_STA=1) or (_STA=0 and \UAMS=0)
            /// Turn power on \n
            If(LNotEqual(^PSTA, One)) { ///- Skip below if Power Resource is already in ON
              Store(One, ^PSTA)  ///- >> Set PSTA to 1
              Store(Timer(), ^ONTM) ///- >> Start the timer for this PR
            }
          }
        ///@defgroup pr_paud_puam Power Resource User Absent Mode for onboard Audio CODEC
        } //PUAM
      } //PAUD
    } //Scope(\_SB.PC00)

//
// Check HDAS (HD-Audio) controller present
//
    If(LNotEqual(\_SB.PC00.HDAS.VDID, 0xFFFFFFFF)) {
      Scope(\_SB.PC00.HDAS) {
        Method(PS0X,0,Serialized)     /// Platform D0 Method for HD-A Controller
        {
          If(LEqual(\_SB.PC00.PAUD.ONTM, Zero)){    ///- Check if ONTM=0
            Return()
          }

          ///
          ///- Make sure "D0 delay" (AUDD) delay is elapsed before returning _PS0
          ///- Local0: Elapse time since the _ON method
          ///- VRRD: VR Rampup Delay
          ///- AUDD: Time required for device to be ready after power on
          ///- Local1 = AUDD + VRRD: Need to incorporate VRRD since the _ON method no longer has VR Rampup Delay
          ///- So only need sleep for (Local1 - Local0), the amount of time remaining since the _ON method
          ///
          Divide(Subtract(Timer(), \_SB.PC00.PAUD.ONTM), 10000, , Local0) ///- Store Elapsed time in ms, ignore remainder
          Add(AUDD, VRRD, Local1) ///- Incorporate VR Rampup Delay
          If(LLess(Local0, Local1)) { ///- Do not sleep if already past the delay requirement audio
            ///- Delay for device init
            Sleep(Subtract(Local1, Local0)) ///- Sleep (AUDD + VRRD - time elapsed)
          }
        }

        ///Associate _PR0 with \ref pr_paud
        Name(_PR0, Package(){\_SB.PC00.PAUD})
      ///@defgroup hdef_scope       Intel High Definition Audio Scope
      }
    }// If(LNotEqual(\_SB.PC00.HDAS.VDID, 0xFFFFFFFF))
//GPE Event handling - Start
  Scope(\_GPE) {
    //
    // Alternate _L6F(), to handle 2-tier RTD3 GPE events here
    //
    Method(AL6F) {
      // X4 PCIe Connector (SLOT2) wake event
      If (\_SB.ISME(P0WP))
      {
        \_SB.SHPO(P0WP, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP05, 0x02)   // device wake
        \_SB.CAGS(P0WP)
      }

      // X4 PCIe Connector (SLOT3) wake event
      If (\_SB.ISME(PSW2))
      {
        \_SB.SHPO(PSW2, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP21, 0x02)   // device wake
        \_SB.CAGS(PSW2)
      }

      // WLAN wake event
      If (\_SB.ISME(WLWK))
      {
        \_SB.SHPO(WLWK, 1) // set gpio ownership to driver(0=ACPI mode, 1=GPIO mode)
        Notify(\_SB.PC00.RP04, 0x02)      // device wake
        \_SB.CAGS(WLWK)    // WIFI_WAKE_N
      }
    }
  } //Scope(\_GPE)
//GPE Event handling - End
} // End SSDT
