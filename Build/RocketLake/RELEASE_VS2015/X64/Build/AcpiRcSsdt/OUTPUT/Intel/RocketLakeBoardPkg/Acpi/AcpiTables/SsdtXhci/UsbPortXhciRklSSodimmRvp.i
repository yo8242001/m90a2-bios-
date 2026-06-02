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
      /** @file
        ACPI PD SSDT table for the platform has EC-less PD
      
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
      
      // @details
      // Code in this file uses following rules:
      // - Print debug message in the beginning and end of each function method with "[TCSS] xxx Start" and "[TCSS] xxx End"
      // - All local variables and parameters must be dumped at the beginning and right before exit the call
      // - All dumps should give full messages instead of simple ACPI name
      // - All timeout must be specified with interval in comment and print
      
      
      // GPRV is a PS_ON control method implemented in ACPI RTD3 SSDT table
      // for veto              :  GPRV (2, 1)
      // for allowing PD PS_ON :  GPRV (2, 0)
      // the first parameter (2) is an interface index for all commands from TCSS PD
      // the second parameter (either 1 or 0) is for disabling or enabling PS_ON
      External (\GPRV, MethodObj) // PS_ON control method
      // PCH lib imports
      External (\PSOS, MethodObj) // PS_ON status method
      External (\PSON, IntObj)    // Indicates if PS_ON is enabled
      
      External (\_SB.SGOV, MethodObj)
      External (\_SB.GGOV, MethodObj)
      External (\_SB.GGIV, MethodObj)
      
      // External declarations for optional objects.
      // Defined by board specific code or in BIOS settings.
      External (UCMS, IntObj)
      External (PPOE, IntObj)
      External (POVP, IntObj)
      External (PSG1, IntObj)
      External (PSG2, IntObj)
      
      
      #define PSG1_ACTIVATE   1   // Active high
      #define PSG1_DEACTIVATE 0
      
      Name (PDLV, 0) // PD Level
                     // 0 - PD is not in PS_ON mode
                     // 1 - PD request not entering PS_ON mode
                     // 2 - PD is in PS_ON mode
      Name (PDLK, 0) // PD Lock
                     // 0 - platform allows to exit PD PS_ON mode
                     // 1 - platform locks PD PS_ON mode state (power gating).
      
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      //                                                                                                                                            //
      // Debug Methods                                                                                                                              //
      //                                                                                                                                            //
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      
      // PDDP PD PS_ON Mode Debug Method for EC-less Design
      Method (PDDP, 0, Serialized) {
      }
      
      // PDBG PD_PSON Debug Method
      Method (PDBG, 0, Serialized) {
        PDDP ()
      }
      
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      //                                                                                                                                            //
      // PD PS_ON Mode Methods                                                                                                                      //
      //                                                                                                                                            //
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      
      Method (PDOF, 0, Serialized) {
        //  ECless USBC Sx workaround
        PDDP ()
      
        // The feature is only available with EC-less PD design, hence UCMCx for PD must be enabled.
        If (LEqual (UCMS, 2)) {
          // Check if S0IX_EN_TRY_REQ is high,
          // if not then pull high to push PD entering PS_ON state
          If (LNotEqual (\_SB.GGOV (PSG1), PSG1_ACTIVATE)) {
            // Pull PLX_SX_ENTRY_G1_PCH_N GPIO down to notify PD controller
            \_SB.SGOV (PSG1, PSG1_ACTIVATE)
      
            Store (0, Local0)
      
            While (LLess (Local0, 100)) {// Timeout is 1 second
              Sleep (10) // In ms
              // Wait for S0IX_EN_TRY_ACK to high until timeout
              If (LEqual (\_SB.GGIV (PSG2), PSG1_ACTIVATE)) {
                Break
              } Else {
                Increment (Local0)
              }
            }
          } else {
          }
        }
        PDDP ()
      }
      
      Method (PDON) {
        //  ECless USBC Sx workaround
        PDDP ()
      
        // The feature is only available with EC-less PD design, hence UCMCx for PD must be enabled.
        If (LEqual (UCMS, 2)) {
          // Check if S0IX_EN_TRY_REQ is high,
          // if yes then notify PD to exit PS_ON state
          If (LEqual (\_SB.GGOV (PSG1), PSG1_ACTIVATE)) {
            // Pull S0IX_EN_TRY_REQ GPIO to low to notify PD controller
            \_SB.SGOV (PSG1, PSG1_DEACTIVATE)
      
            Store (0, Local0)
            While (LLess (Local0, 100)) { // Timeout is 1 second
              Sleep (10)
      
              // Wait for PD_SX_ACK_G2_FP_PCH to low until timeout
              If (LEqual (\_SB.GGIV (PSG2), PSG1_DEACTIVATE)) {
                Break
              } Else {
                // Time out in 1 sec
                Increment (Local0)
              }
            }
          } else {
          }
        }
        PDDP ()
      }
      
      
      // In some platforms BIOS to PD handshake was limited to only Sx flows and handled during OSPM call to _PTS control method.
      // In order to support PS_ON# during S0ix and still have legacy support for Sx, changes had to be made to the BIOS flow.
      // The following section highlights the changes:
      // - BIOS will configure USB controller and PCIe root port to which TBT controller is connected as a shared power resource package to OSPM.
      // - The new method is invoked when USB controller is in D3 hot and PCIe downstream ports are in D3 cold state.
      // - The high-level flow for entry and exit is described as below:
      //   Entry of the shared power resource package -
      //     - The entry of shared power resource package is only invoked by OSPM after USB host controller is in D3 hot and TBT downstream ports
      //       are in D3 cold, or OSPM invokes low power S0 idle entry indication as a strong hint.
      //     - In order to support better user experience, BIOS may allow PS_ON override check when the devices are in D3 and system is in S0
      //       yet to low power S0 idle.
      //       And when the devices are in D3 state and OSPM signaled low power S0 idle entry as well, BIOS can disable PS_ON override, proceed PD
      //       low power transition in case they don't want to support wake for bus powered devices.
      //
      //
      //    Handshaking is locked when PPEN is invoked back to back.
      //    Handshaking will be unblocked when S0ix exit is invoked.
      //
      //
      //    Power Sequence                          RTD3 Entry    RTD3 Exit
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       0             0
      //
      //    Level - Before                          0             1
      //
      //    PS_ON State                             Veto          No change
      //
      //    Level - After                           1             0
      //
      //    Lock                                    False         False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         0             0
      //     to PS_ON mode)
      //
      //
      //    Power Sequence                          RTD3 Entry    MS Fun#5       RTD3 Exit     RTD3 Entry     MS Fun#6      RTD3 Exit (?? What if no??)
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       0             0              0             0              0             0
      //
      //    Level - Before                          0             1              2             2              2             1
      //
      //    PS_ON State                             Veto          Restore        No change     No change      No change     No change
      //
      //    Level - After                           1             2              2             2              1             0
      //
      //    Lock                                    False         True           True          True           False         False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         0             1              1             1              1             0
      //     to PS_ON mode)
      //
      //
      //
      //    Power Sequence                          MS Fun#5      RTD3 Entry     MS Fun#6      RTD3 Exit      RTD3 entry
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       0             0              0             0              0
      //
      //    Level - Before                          0             1              2             1              0
      //
      //    PS_ON State                             Veto          Restore        No change     No change      Veto
      //
      //    Level - After                           1             2              1             0              1
      //
      //    Lock                                    False         True           False         False          False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         0             1              1             0              0
      //     to PS_ON mode)
      //
      //
      //
      //    Power Sequence                          MS Fun#5      RTD3 Entry     MS Fun#6      MS Fun#5
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       0             0              0             0
      //
      //    Level - Before                          0             1              2             1
      //
      //    PS_ON State                             Veto          Restore        No change     No change
      //
      //    Level - After                           1             2              1             2
      //
      //    Lock                                    False         True           False         True
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         0             1              1             1
      //     to PS_ON mode)
      //
      //
      //
      //    Power Sequence                          RTD3 Entry    RTD3 Exit
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       1             1
      //
      //    Level - Before                          0             1
      //
      //    PS_ON State                             No change     No change
      //
      //    Level - After                           1             0
      //
      //    Lock                                    False         False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         1             0
      //     to PS_ON mode)
      //
      //
      //
      //    Power Sequence                          RTD3 Entry    MS Fun#5       RTD3 Exit     RTD3 Entry     MS Fun#6      RTD3 Exit  (?? What if no??)
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       1             1              1             1              1             1
      //
      //    Level - Before                          0             1              2             2              2             1
      //
      //    PS_ON State                             No change     No change      No change     No change      No change     No change
      //
      //    Level - After                           1             2              2             2              1             0
      //
      //    Lock                                    False         True           True          True           False         False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         1             1              1             1              1             0
      //     to PS_ON mode)
      //
      //
      //    Power Sequence                          MS Fun#5      RTD3 Entry     MS Fun#6      RTD3 Exit      RTD3 entry
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       1             1              1             1              1
      //
      //    Level - Before                          0             1              2             1              0
      //
      //    PS_ON State                             No change     No change      No change     No change      No change
      //
      //    Level - After                           1             2              1             0              1
      //
      //    Lock                                    False         True           False         False          False
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         1             1              1             0              1
      //     to PS_ON mode)
      //
      //
      //    Power Sequence                          MS Fun#5      RTD3 Entry     MS Fun#6      MS Fun#5
      //
      //    USBC_PSON_OVERRIDE_N
      //    (by PD, 0 means override enabled)       1             1              1             1
      //
      //    Level - Before                          0             1              2             1
      //
      //    PS_ON State                             No change     No change      No change     No change
      //
      //    Level - After                           1             2              1             2
      //
      //    Lock                                    False         True           False         True
      //
      //    PLX_SX_ENTRY_G1_PCH
      //    (by BIOS, 1 means to request PD         1             1              1             1
      //     to PS_ON mode)
      //
      
      // NCS1 Method
      Method (NCS1, 0, Serialized) {
      
        If (LEqual (PSON, 1)) {
          PDOF ()
        } else {
        }
      
        GPRV (2, 0)     // Allow PS_ON# (restore)
      }
      
      // XCS1 Method
      Method (XCS1, 0, Serialized) {
        PDON ()
      }
      
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      //                                                                                                                                            //
      // PD PS ON Override Methods                                                                                                                  //
      //                                                                                                                                            //
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      
      // PPEN PD PSON Entry Method
      //   When ENABLE_OVERRIDE (BIOS option) is enabled by platform, BIOS checks if USBC_PSON_OVERRIDE_N is asserted by PD to override PS_ON.
      //   - If USBC_PSON_OVERRIDE_N (PD signal) is asserted, which means "PD PS_ON override" is requested by PD, then BIOS override(veto) PS_ON#.
      //   - If USBC_PSON_OVERRIDE_N (PD signal) is deasserted, then continue with PD handshake to request PD transit to PS_ON state.
      //       # Assert PLX_SX_ENTRY_G1_PCH_N to high
      //       # Wait for PD_SX_ACK_G2_PCH being pulled high by PD or until timeout
      //
      //   Moreover, in order to support better user experience, BIOS may allow PS_ON override check when (1) the devices are in D3 and system is in S0
      //   yet to low power S0 idle or (2) the devices are still in D0 while OSPM gives low power S0 idle entry notification.
      //   And when the devices are in D3 state and OSPM signaled low power S0 idle entry as well, BIOS can disable PS_ON override, proceed PD
      //   PS_ON transition in case they don't want to support wake for bus powered devices. Each one condition upgrade one level
      //   (starting from 0). Once both conditions are satisfied, enforce PD to PS_ON state to support PS_ON unless platform disables
      //   PD PS_ON support.
      
      Method (PPEN, 0, Serialized) {
        PDBG ()
      
        Switch (ToInteger(PDLV)) {
          Case (0) { // This is new cycle of PD PS_ON flow
      
            Increment (PDLV) // Level++
            // POVP is the GPIO pin for USBC_PSON_OVERRIDE_N
            // PPOE is the BIOS setting for PD PS_ON Enable
            //   PPOE = 0 : PD PS_ON disable
            //   PPOE = 1 : PD PS_ON enable
            //   PPOE = 2 : PD PS_ON enable with override enable
            If (LAnd (LEqual (PPOE, 2), LEqual (\_SB.GGIV (POVP), 0))) {
              // PD requests to override(veto) PS_ON
              GPRV (2, 1) // Veto PS_ON#
              Break
            } else {
              // PD doesn't request to override(veto) PS_ON
              // Continue to PD PS_ON enable
              NCS1 ()
              Break
            }
          }
          Case (1) {
            NCS1 ()
            Increment (PDLV) // Level++
            Store (1, PDLK)  // Lock the PD PS_ON override for this group
            Break
          }
          Default {
            If (LEqual (PDLK, 0)) {
            }
          }
        }
      
        PDBG ()
        Return (PDLV)
      }
      
      // PPEX PD PSON Exit Method
      //   When ENABLE_OVERRIDE (BIOS option) is enabled by platform, BIOS checks if PLX_SX_ENTRY_G1_PCH_N (PD signal) is low. If it is, which means
      //   "PD PS_ON" was entered, then BIOS notify PD to exit PS_ON mode as following
      //   - BIOS pulls PLX_SX_ENTRY_G1_PCH_N to high.
      //   - BIOS wait for PD_SX_ACK_G2_PCH being pulled to low by PD or until timeout.
      //
      //   Moreover, in order to support better user experience, BIOS may wait for PD response in USB and PCIe RP _PS0 while PD delay introduce
      //   responsiveness impact.
      
      Method (PPEX, 0, Serialized) {
        PDBG ()
      
        If (LEqual (PDLK, 1)) {
           Return (PDLV)
        }
      
        Switch (ToInteger (PDLV)) {
          Case (0) {  // This is new cycle of PD PS_ON flow
            Break
          }
      
          Case (1) {
            XCS1 () // remove this when the "break" issue will be fixed
            Decrement (PDLV)
            Break
          }
      
          Case (2) {
            Decrement (PDLV)
            Break
          }
          Default {
            If (LEqual (PDLK, 0)) {
            }
          }
        }
      
        PDBG ()
        Return (PDLV)
      }
      
      
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      //                                                                                                                                            //
      // PD PS_ON Low Power S0 idle Method                                                                                                          //
      //                                                                                                                                            //
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      
      // PSLI PD PS_ON Low Power S0 idle Method
      //   Invoke the method by Low Power S0 idle Entry Notification
      //
      // Input: Arg0 -> Low Power S0 idle function#
      //        If Arg0 = 5, execute low power S0 idle entry notification
      //        If Arg0 = 6, execute low power S0 idle exit notification
      
      Method (PSLI, 1, Serialized) {
        Switch (ToInteger (Arg0)) {
          Case (5) {
            If (LLess (PDLV, 1)) {
              Store (1, PDLV)
            }
            PPEN ()
          }
          Case (6) {
            Store (0, PDLK) // Unlock the PD PS_ON override for this group
            Store (1, PDLV)
            PPEX ()
          }
          Default {
          }
        }
      }
      
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      //                                                                                                                                            //
      // PD PS_ON Sleep Method                                                                                                                      //
      //                                                                                                                                            //
      ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
      
      // PSLP PD PS_ON Sleep Method
      //   Invoke the method by Sleep Entry Notification
      //
      // Input: Arg0 -> Sleep type, not used now; placeholder
      
      Method (PSLP, 1, Serialized) {
        Store (1, PDLV)
        PPEN ()
      
        // Reset this group for next Sx exit
        Store (0, PDLV)
        Store (0, PDLK)
      }
      
      
      // A group includes a PCIe RP where the TBT controller connected to, and a set of USB2/3 port or xHCI
      // Each group has unique variable to manage the PD PS_ON flow
      
      Name (PDSA, 0x1) // PD State; variable to save power state
                      // 0 - PD PS_ON request sent, PD is in PS_ON mode
                      // 1 - PD PS_ON request cleared
      
      PowerResource (PDPG,
                        0,
                        0)  // Turn on second, turn off second to last
      {
      
        Method (_STA, 0)
        {
          Return (PDSA)
        }
      
        Method (_ON)
        {
          PPEX ()
          if (LEqual (PDLV, 0)) {
            Store (1, PDSA)  // PD is not in PS_ON mode
          }
        }
      
        Method (_OFF)
        {
          PPEN ()
          if (LEqual (PDLV, 2)) {
            Store (0, PDSA)  // PD is in PS_ON mode
          }
        }
      } // End PowerResource (PDPG)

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
      /** @file
        Intel ACPI Sample Code for connectivity modules
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2017 Intel Corporation.
      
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
      
      Name (SADX, Package()
      {
        0,            // Revision, [0-255]
        Package()     // Configuration for WiFi or BT
        {
          0x07,       // DomainType, 0x7:WiFi Core
          0x80000000, // Switched Antenna Diversity Selection, 0:Antenna1, 1:Antenna2, 2:Diversity, 3:Diversity_Antenna1, 4:Diversity_Antenna2
        },
        Package()
        {
          0x12,       // DomainType, 0x12:Bluetooth Core
          0x80000000, // Switched Antenna Diversity Selection, 0:Antenna1, 1:Antenna2, 2:Diversity, 3:Diversity_Antenna1, 4:Diversity_Antenna2
        }
      })
      
      // SADS (Switched Antenna Diversity Selection)
      //
      // Some WiFi modules have one antenna that mux both BT and Wi-Fi. Antenna diversity allows these devices
      // to use one of the 2 possible antennas with the following options:
      //   1.Antenna1:
      //       Wi-Fi and BT are always connected to antenna #1 and switched antenna diversity is disabled.
      //   2.Antenna2:
      //       Wi-Fi and BT are always connected to antenna #2 and switched antenna diversity is disabled.
      //   3.Diversity:
      //       Wi-Fi and BT are connected to either antenna #1 or antenna #2, according to Wi-Fi algorithm
      //       decision, and switched antenna diversity is enabled.
      //   4.Diversity_Antenna1:
      //       Wi-Fi and BT are connected to either antenna #1 or antenna #2, according to Wi-Fi algorithm
      //       decision, when initially it is connected to antenna #1 and switched antenna diversity is enabled.
      //   5.Diversity_Antenna2:
      //       Wi-Fi and BT are connected to either antenna #1 or antenna #2, according to Wi-Fi algorithm
      //       decision, when initially it is connected to antenna #2 and switched antenna diversity is enabled.
      //
      // Arguments: (0)
      //   None
      // Return Value:
      //
      // Name (SADX, Package()
      // {
      //   Revision,                            // Revision, [0-255]
      //   Package()                            // Configuration for WiFi or BT
      //   {
      //     DomainType,                        // 0x7:WiFi Core, 0x12:Bluetooth Core
      //     SwitchedAntennaDiversitySelection, // 0:Antenna1, 1:Antenna2, 2:Diversity, 3:Diversity_Antenna1, 4:Diversity_Antenna2
      //   },
      //   Package()                            // Configuration for WiFi or BT
      //   {
      //     DomainType,                        // 0x7:WiFi Core, 0x12:Bluetooth Core
      //     SwitchedAntennaDiversitySelection, // 0:Antenna1, 1:Antenna2, 2:Diversity, 3:Diversity_Antenna1, 4:Diversity_Antenna2
      //   }
      // })                                     // End of SADX object
      //
      Method(SADS,0,Serialized)
      {
        Store(\ATDV,Index (DeRefOf (Index (SADX, 1)), 1)) // Switched Antenna Diversity Selection
        Store(\ATDV,Index (DeRefOf (Index (SADX, 2)), 1)) // Switched Antenna Diversity Selection
      
        Return(SADX)
      }

      /** @file
        Intel ACPI Reference Code for connectivity modules
      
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
      
      Name (BRDY, Package()
      {
        0,                      // Revision, DWordConst
        Package()               // Configuration for Bluetooth
        {
          0x12,                 // DomainType, 0x12:Bluetooth Core
          0x80,                 // Bluetooth SAR Enable/Disable
          0x80,                 // Bluetooth SAR BR Modulation
          0x80,                 // Bluetooth SAR EDR2 Modulation
          0x80,                 // Bluetooth SAR EDR3 Modulation
          0x80,                 // Bluetooth SAR LE Modulation
          0x80,                 // Bluetooth SAR LE 2Mhz Modulation
          0x80,                 // Bluetooth SAR LE LR Modulation
        }
      })                        // End of BRDY object
      
      // BRDS (Bluetooth wireless Regulatory Domain SAR)
      //
      // Bluetooth has regulatory limitations which prohibit or allow usage of certain bands or channels as well as limiting the Tx power.
      // This method is used to modify the Bluetooth SAR Tx Power Limit to properly control it
      //
      // Arguments: (0)
      //   None
      // Return Value:
      //
      // Name (BRDS, Package()
      // {
      //   Revision,                        // DWordConst
      //   Package()                        // Configuration for Bluetooth
      //   {
      //     DomainType,                    // DomainType, 0x12:Bluetooth Core
      //     BluetoothSar,                  // Define the mode of SAR control to be used.0: Tx power shall be mandated by device NVM; 1: Tx power shall be the minimum between BIOS SAR table and BT Device NVM (either Module or Platform)
      //     BluetoothSarBrModulation,      // Bluetooth SAR BR Modulation
      //     BluetoothSarEdr2Modulation,    // Bluetooth SAR EDR2 Modulation
      //     BluetoothSarEdr3Modulation,    // Bluetooth SAR EDR3 Modulation
      //     BluetoothSarLeModulation,      // Bluetooth SAR LE Modulation
      //     BluetoothSarLe2MhzModulation,  // Bluetooth SAR LE 2Mhz Modulation
      //     BluetoothSarLeLrModulation,    // Bluetooth SAR LE LR Modulation
      //   }
      // })                                 // End of BRDS object
      //
      
      Method(BRDS,0,Serialized)
      {
        Store(\BTSE,Index (DeRefOf (Index (BRDY, 1)), 1))  // Bluetooth SAR Enable/Disable
        Store(\BTBR,Index (DeRefOf (Index (BRDY, 1)), 2))  // Bluetooth SAR BR Modulation
        Store(\BED2,Index (DeRefOf (Index (BRDY, 1)), 3))  // Bluetooth SAR EDR2 Modulation
        Store(\BED3,Index (DeRefOf (Index (BRDY, 1)), 4))  // Bluetooth SAR EDR3 Modulation
        Store(\BTLE,Index (DeRefOf (Index (BRDY, 1)), 5))  // Bluetooth SAR LE Modulation
        Store(\BTL2,Index (DeRefOf (Index (BRDY, 1)), 6))  // Bluetooth SAR LE 2Mhz Modulation
        Store(\BTLL,Index (DeRefOf (Index (BRDY, 1)), 7))  // Bluetooth SAR LE LR Modulation
      
        Return(BRDY)
      }
      
      Name (ECKY, Package()
      {
        0,                      // Revision, DWordConst
        Package()               // Configuration for Bluetooth
        {
          0x12,                 // DomainType, 0x12:Bluetooth Core
          0x00,                 // External 32kHz clock Valid/Not Valid
        }
      })                        // End of ECKY object
      
      // ECKV (External Clock Valid)
      //
      // CNV has 32kHz clock which is generated internally and supplied from a crystal Osc, mounted on the M.2 CARD.
      // Has high power penalty when Using a 32k sourced from Crystal Osc.
      // There is an option to get an external 32k clock from the platform which will save 0.5 mW in sleep state whereas overall current consumption is 1.8mW.
      // This method is used to specify that platform does have valid external clock to use it.
      //
      // Arguments: (0)
      //   None
      // Return Value:
      //
      // Name (ECKV, Package()
      // {
      //   Revision,                        // DWordConst
      //   Package()                        // Configuration for both WiFi and Bluetooth
      //   {
      //     DomainType,                    // DomainType, 0x7:WiFi Core
      //     CnvExternal32kHzClock,         // External 32kHz clock Valid/Not Valid
      //   }
      // })                                 // End of ECKV object
      //
      
      Method(ECKV,0,Serialized)
      {
        Store(\CECV,Index (DeRefOf (Index (ECKY, 1)), 1))
        Return(ECKY)
      }

      /** @file
        Intel ACPI Sample Code for connectivity modules
      
      @copyright
        INTEL CONFIDENTIAL
        Copyright 2017 Intel Corporation.
      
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
      
      Name (GPCX, Package()
      {
        0,                      // Revision, DWordConst
        Package()               // Configuration for WiFi
        {
          0x07,                 // DomainType, 0x7:WiFi
          Package()
          {
            0,                  // Type:   0 - End of TLV structure
            0,                  // Length: 0
            0,                  // Value:  0
          },
        },
        Package()               // Configuration for Bluetooth
        {
          0x12,                 // DomainType, 0x12:Bluetooth Core
          Package()
          {
            0,                  // Type:   0 - End of TLV structure
            0,                  // Length: 0
            0,                  // Value:  0
          },
        }
      })
      
      // GPC (General Purpose Configuration)
      //
      // The general purpose configuration method allows a general purpose configuration/communication
      // between BIOS and CNV Core's drivers. It allows OEM specific & platform specific configuration
      // notifications to Core's drivers.
      //
      // Arguments: (0)
      //   None
      // Return Value:
      //
      // Name (GPCX, Package()
      // {
      //   0,                      // Revision, DWordConst
      //   Package()               // Configuration for WiFi or BT
      //   {
      //     DomainType,           // 0x7:WiFi  Core, 0x12:Bluetooth Core
      //     Package()             // TLV#1
      //     {
      //       Type,               // The type of configuration which is defined in the structure
      //       Length,             // The length of the value
      //       Value,              // The value/data of the type
      //     },
      //     :
      //     Package()             // TLV#n
      //     {
      //       0,                  // Type 0: End of TLV structure
      //       0,
      //       0,
      //     },
      //   },
      //   Package()               // Configuration for WiFi or BT
      //   {
      //     DomainType,           // 0x7:WiFi  Core, 0x12:Bluetooth Core
      //     Package()             // TLV#1
      //     {
      //       Type,               // The type of configuration which is defined in the structure
      //       Length,             // The length of the value
      //       Value,              // The value/data of the type
      //     },
      //     :
      //     Package()             // TLV#n
      //     {
      //       0,                  // Type 0: End of TLV structure
      //       0,
      //       0,
      //     },
      //   }
      // })
      //
      Method(GPC,0,Serialized)
      {
        Return(GPCX)
      }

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
