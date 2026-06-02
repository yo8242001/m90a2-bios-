/** @file
 Thunderbolt ACPI methods

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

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
#define DTBT_TYPE_PCH                     0x01
#define DTBT_TYPE_PEG                     0x02

#ifndef  BIT29
#define  BIT29    0x20000000
#endif
#define MAX_PEG_RP                        3

External(\_SB.PC00, DeviceObj)
External(\_SB.PC00.GPCB, MethodObj)
External(\_SB.SPC0, MethodObj)
External(\ADBG, MethodObj)
External(\RPA1, MethodObj)
External(\RPA2, MethodObj)
External(\RPA3, MethodObj)
External(\RPA4, MethodObj)
External(\RPA5, MethodObj)
External(\RPA6, MethodObj)
External(\RPA7, MethodObj)
External(\RPA8, MethodObj)
External(\RPA9, MethodObj)
External(\RPAA, MethodObj)
External(\RPAB, MethodObj)
External(\RPAC, MethodObj)
External(\RPAD, MethodObj)
External(\RPAE, MethodObj)
External(\RPAF, MethodObj)
External(\RPAG, MethodObj)
External(\RPAH, MethodObj)
External(\RPAI, MethodObj)
External(\RPAJ, MethodObj)
External(\RPAK, MethodObj)
External(\RPAL, MethodObj)
External(\RPAM, MethodObj)
External(\RPAN, MethodObj)
External(\RPAO, MethodObj)
External(WFEV)
External(\_SB.PC00.PEG0, DeviceObj)
External(\_SB.PC00.PEG1, DeviceObj)
External(\_SB.PC00.PEG2, DeviceObj)
External(\_SB.PC00.PEG3, DeviceObj)
External(\_SB.PC00.RP01, DeviceObj)
External(\_SB.PC00.RP02, DeviceObj)
External(\_SB.PC00.RP03, DeviceObj)
External(\_SB.PC00.RP04, DeviceObj)
External(\_SB.PC00.RP05, DeviceObj)
External(\_SB.PC00.RP06, DeviceObj)
External(\_SB.PC00.RP07, DeviceObj)
External(\_SB.PC00.RP08, DeviceObj)
External(\_SB.PC00.RP09, DeviceObj)
External(\_SB.PC00.RP10, DeviceObj)
External(\_SB.PC00.RP11, DeviceObj)
External(\_SB.PC00.RP12, DeviceObj)
External(\_SB.PC00.RP13, DeviceObj)
External(\_SB.PC00.RP14, DeviceObj)
External(\_SB.PC00.RP15, DeviceObj)
External(\_SB.PC00.RP16, DeviceObj)
External(\_SB.PC00.RP17, DeviceObj)
External(\_SB.PC00.RP18, DeviceObj)
External(\_SB.PC00.RP19, DeviceObj)
External(\_SB.PC00.RP20, DeviceObj)
External(P8XH, MethodObj)
External(OSUM)
External(\_SB.CAGS, MethodObj)
External(\_SB.SGOV, MethodObj)
External(\_SB.PC00.RP02.L23D, MethodObj)
External(\_SB.PC00.RP03.L23D, MethodObj)
External(\_SB.PC00.RP04.L23D, MethodObj)
External(\_SB.PC00.RP05.L23D, MethodObj)
External(\_SB.PC00.RP06.L23D, MethodObj)
External(\_SB.PC00.RP07.L23D, MethodObj)
External(\_SB.PC00.RP08.L23D, MethodObj)
External(\_SB.PC00.RP09.L23D, MethodObj)
External(\_SB.PC00.RP10.L23D, MethodObj)
External(\_SB.PC00.RP11.L23D, MethodObj)
External(\_SB.PC00.RP12.L23D, MethodObj)
External(\_SB.PC00.RP13.L23D, MethodObj)
External(\_SB.PC00.RP14.L23D, MethodObj)
External(\_SB.PC00.RP15.L23D, MethodObj)
External(\_SB.PC00.RP16.L23D, MethodObj)
External(\_SB.PC00.RP17.L23D, MethodObj)
External(\_SB.PC00.RP18.L23D, MethodObj)
External(\_SB.PC00.RP19.L23D, MethodObj)
External(\_SB.PC00.RP20.L23D, MethodObj)
External(\_SB.PC00.RP21.L23D, MethodObj)
External(\_SB.PC00.RP22.L23D, MethodObj)
External(\_SB.PC00.RP23.L23D, MethodObj)
External(\_SB.PC00.RP24.L23D, MethodObj)

External(\_SB.PC00.RP01.DL23, MethodObj)
External(\_SB.PC00.RP02.DL23, MethodObj)
External(\_SB.PC00.RP03.DL23, MethodObj)
External(\_SB.PC00.RP04.DL23, MethodObj)
External(\_SB.PC00.RP05.DL23, MethodObj)
External(\_SB.PC00.RP06.DL23, MethodObj)
External(\_SB.PC00.RP07.DL23, MethodObj)
External(\_SB.PC00.RP08.DL23, MethodObj)
External(\_SB.PC00.RP09.DL23, MethodObj)
External(\_SB.PC00.RP10.DL23, MethodObj)
External(\_SB.PC00.RP11.DL23, MethodObj)
External(\_SB.PC00.RP12.DL23, MethodObj)
External(\_SB.PC00.RP13.DL23, MethodObj)
External(\_SB.PC00.RP14.DL23, MethodObj)
External(\_SB.PC00.RP15.DL23, MethodObj)
External(\_SB.PC00.RP16.DL23, MethodObj)
External(\_SB.PC00.RP17.DL23, MethodObj)
External(\_SB.PC00.RP18.DL23, MethodObj)
External(\_SB.PC00.RP19.DL23, MethodObj)
External(\_SB.PC00.RP20.DL23, MethodObj)
External(\_SB.PC00.RP21.DL23, MethodObj)
External(\_SB.PC00.RP22.DL23, MethodObj)
External(\_SB.PC00.RP23.DL23, MethodObj)
External(\_SB.PC00.RP24.DL23, MethodObj)
External(\_SB.PEPD.DEVY, PkgObj)

External(\_SB.PC00.RTEN, MethodObj)
External(\_SB.PC00.RTDS, MethodObj)
External(\_SB.PC00.RP01.PXP._ON, MethodObj)
External(\_SB.PC00.RP02.PXP._ON, MethodObj)
External(\_SB.PC00.RP03.PXP._ON, MethodObj)
External(\_SB.PC00.RP04.PXP._ON, MethodObj)
External(\_SB.PC00.RP05.PXP._ON, MethodObj)
External(\_SB.PC00.RP06.PXP._ON, MethodObj)
External(\_SB.PC00.RP07.PXP._ON, MethodObj)
External(\_SB.PC00.RP08.PXP._ON, MethodObj)
External(\_SB.PC00.RP09.PXP._ON, MethodObj)
External(\_SB.PC00.RP10.PXP._ON, MethodObj)
External(\_SB.PC00.RP11.PXP._ON, MethodObj)
External(\_SB.PC00.RP12.PXP._ON, MethodObj)
External(\_SB.PC00.RP13.PXP._ON, MethodObj)
External(\_SB.PC00.RP14.PXP._ON, MethodObj)
External(\_SB.PC00.RP15.PXP._ON, MethodObj)
External(\_SB.PC00.RP16.PXP._ON, MethodObj)
External(\_SB.PC00.RP17.PXP._ON, MethodObj)
External(\_SB.PC00.RP18.PXP._ON, MethodObj)
External(\_SB.PC00.RP19.PXP._ON, MethodObj)
External(\_SB.PC00.RP20.PXP._ON, MethodObj)
External(\_SB.PC00.RP21.PXP._ON, MethodObj)
External(\_SB.PC00.RP22.PXP._ON, MethodObj)
External(\_SB.PC00.RP23.PXP._ON, MethodObj)
External(\_SB.PC00.RP24.PXP._ON, MethodObj)
External(\_SB.PEPD.PARS, MethodObj)
External(\_SB.PEPD.DSDF, MethodObj)

Name(TRDO, 0) // 1 during TBT RTD3 _ON
Name(TRD3, 0) // 1 during TBT RTD3 _OFF
Name(TBPE, 0) // Reflects RTD3_PWR_EN value
Name(TOFF, 0) // param to TBT _OFF method
Name(TEDC, 0) // 0 means Assuming no TBT Endpoint Device is connected

  Method (TBON, 0, Serialized) {
    // TBT On process before entering Sx state.
    Switch (ToInteger(\RPS0)) { // TBT Root port Selector
      Case (1) {
        If (CondRefOf(\_SB.PC00.RP01.PXP._ON)) {
          \_SB.PC00.RP01.PXP._ON()
        }
      }
      Case (2) {
        If (CondRefOf(\_SB.PC00.RP02.PXP._ON)) {
          \_SB.PC00.RP02.PXP._ON()
        }
      }
      Case (3) {
        If (CondRefOf(\_SB.PC00.RP03.PXP._ON)) {
          \_SB.PC00.RP03.PXP._ON()
        }
      }
      Case (4) {
        If (CondRefOf(\_SB.PC00.RP04.PXP._ON)) {
          \_SB.PC00.RP04.PXP._ON()
        }
      }
      Case (5) {
        If (CondRefOf(\_SB.PC00.RP05.PXP._ON)) {
          \_SB.PC00.RP05.PXP._ON()
        }
      }
      Case (6) {
        If (CondRefOf(\_SB.PC00.RP06.PXP._ON)) {
          \_SB.PC00.RP06.PXP._ON()
        }
      }
      Case (7) {
        If (CondRefOf(\_SB.PC00.RP07.PXP._ON)) {
          \_SB.PC00.RP07.PXP._ON()
        }
      }
      Case (8) {
        If (CondRefOf(\_SB.PC00.RP08.PXP._ON)) {
          \_SB.PC00.RP08.PXP._ON()
        }
      }
      Case (9) {
        If (CondRefOf(\_SB.PC00.RP09.PXP._ON)) {
          \_SB.PC00.RP09.PXP._ON()
        }
      }
      Case (10) {
        If (CondRefOf(\_SB.PC00.RP10.PXP._ON)) {
          \_SB.PC00.RP10.PXP._ON()
        }
      }
      Case (11) {
        If (CondRefOf(\_SB.PC00.RP11.PXP._ON)) {
          \_SB.PC00.RP11.PXP._ON()
        }
      }
      Case (12) {
        If (CondRefOf(\_SB.PC00.RP12.PXP._ON)) {
          \_SB.PC00.RP12.PXP._ON()
        }
      }
      Case (13) {
        If (CondRefOf(\_SB.PC00.RP13.PXP._ON)) {
          \_SB.PC00.RP13.PXP._ON()
        }
      }
      Case (14) {
        If (CondRefOf(\_SB.PC00.RP14.PXP._ON)) {
          \_SB.PC00.RP14.PXP._ON()
        }
      }
      Case (15) {
        If (CondRefOf(\_SB.PC00.RP15.PXP._ON)) {
          \_SB.PC00.RP15.PXP._ON()
        }
      }
      Case (16) {
        If (CondRefOf(\_SB.PC00.RP16.PXP._ON)) {
          \_SB.PC00.RP16.PXP._ON()
        }
      }
      Case (17) {
        If (CondRefOf(\_SB.PC00.RP17.PXP._ON)) {
          \_SB.PC00.RP17.PXP._ON()
        }
      }
      Case (18) {
        If (CondRefOf(\_SB.PC00.RP18.PXP._ON)) {
          \_SB.PC00.RP18.PXP._ON()
        }
      }
      Case (19) {
        If (CondRefOf(\_SB.PC00.RP19.PXP._ON)) {
          \_SB.PC00.RP19.PXP._ON()
        }
      }
      Case (20) {
        If (CondRefOf(\_SB.PC00.RP20.PXP._ON)) {
          \_SB.PC00.RP20.PXP._ON()
        }
      }
      Case (21) {
        If (CondRefOf(\_SB.PC00.RP21.PXP._ON)) {
          \_SB.PC00.RP21.PXP._ON()
        }
      }
      Case (22) {
        If (CondRefOf(\_SB.PC00.RP22.PXP._ON)) {
          \_SB.PC00.RP22.PXP._ON()
        }
      }
      Case (23) {
        If (CondRefOf(\_SB.PC00.RP23.PXP._ON)) {
          \_SB.PC00.RP23.PXP._ON()
        }
      }
      Case (24) {
        If (CondRefOf(\_SB.PC00.RP24.PXP._ON)) {
          \_SB.PC00.RP24.PXP._ON()
        }
      }
    }//Switch(ToInteger(RPS0)) // TBT Selector
  } // End of TBON    // TODO support 2 TBT

  //
  // Name: TBTD
  // Description: Function to return the TBT RP# device no
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  // Return: TBT RP# device no
  //
  Method(TBTD,2,Serialized)
  {
    If (LEqual(Arg1, DTBT_TYPE_PCH)) {
      Switch(ToInteger(Arg0))
      {
        Case (Package () {1, 2, 3, 4, 5, 6, 7, 8})
        {
          Store(0x1C, Local0) //Device28-Function0...Function7 = 11100.000...111
        }
        Case (Package () {9, 10, 11, 12, 13, 14, 15, 16})
        {
          Store(0x1D, Local0) //Device29-Function0...Function7 = 11101.000...111
        }
        Case (Package () {17, 18, 19, 20, 21, 22, 23, 24})
        {
          Store(0x1B, Local0) //Device27-Function0...Function3 = 11011.000...011
        }
      }
    } ElseIf (LEqual(Arg1, DTBT_TYPE_PEG)) {
      Switch(ToInteger(Arg0))
      {
        Case (Package () {1, 2, 3})
        {
          Store(0x1, Local0) //Device1-Function0...Function2 = 00001.000...010
        }
        Case (Package () {4})
        {
          Store(0x6, Local0) //Device6-Function0 = 00110.000
        }
      }
    } Else {
      Store(0xFF, Local0)
    }


    Return(Local0)
  } // End of Method(TBTD,1)

  //
  // Name: TBTF
  // Description: Function to return the TBT RP# function no
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  // Return: TBT RP# function no
  //
  Method(TBTF,2,Serialized)
  {
    If (LEqual(Arg1, DTBT_TYPE_PCH)) {
      Switch(ToInteger(Arg0))
      {
        Case (1)
        {
          Store(And(\RPA1,0xF), Local0) //Device28-Function0 = 11100.000
        }
        Case (2)
        {
          Store(And(\RPA2,0xF), Local0) //Device28-Function1 = 11100.001
        }
        Case (3)
        {
          Store(And(\RPA3,0xF), Local0) //Device28-Function2 = 11100.010
        }
        Case (4)
        {
          Store(And(\RPA4,0xF), Local0) //Device28-Function3 = 11100.011
        }
        Case (5)
        {
          Store(And(\RPA5,0xF), Local0) //Device28-Function4 = 11100.100
        }
        Case (6)
        {
          Store(And(\RPA6,0xF), Local0) //Device28-Function5 = 11100.101
        }
        Case (7)
        {
          Store(And(\RPA7,0xF), Local0) //Device28-Function6 = 11100.110
        }
        Case (8)
        {
          Store(And(\RPA8,0xF), Local0) //Device28-Function7 = 11100.111
        }
        Case (9)
        {
          Store(And(\RPA9,0xF), Local0) //Device29-Function0 = 11101.000
        }
        Case (10)
        {
          Store(And(\RPAA,0xF), Local0) //Device29-Function1 = 11101.001
        }
        Case (11)
        {
          Store(And(\RPAB,0xF), Local0) //Device29-Function2 = 11101.010
        }
        Case (12)
        {
          Store(And(\RPAC,0xF), Local0) //Device29-Function3 = 11101.011
        }
        Case (13)
        {
          Store(And(\RPAD,0xF), Local0) //Device29-Function4 = 11101.100
        }
        Case (14)
        {
          Store(And(\RPAE,0xF), Local0) //Device29-Function5 = 11101.101
        }
        Case (15)
        {
          Store(And(\RPAF,0xF), Local0) //Device29-Function6 = 11101.110
        }
        Case (16)
        {
          Store(And(\RPAG,0xF), Local0) //Device29-Function7 = 11101.111
        }
        Case (17)
        {
          Store(And(\RPAH,0xF), Local0) //Device27-Function0 = 11011.000
        }
        Case (18)
        {
          Store(And(\RPAI,0xF), Local0) //Device27-Function1 = 11011.001
        }
        Case (19)
        {
          Store(And(\RPAJ,0xF), Local0) //Device27-Function2 = 11011.010
        }
        Case (20)
        {
          Store(And(\RPAK,0xF), Local0) //Device27-Function3 = 11011.011
        }
        Case (21)
        {
          Store(And(\RPAL,0xF), Local0) //Device27-Function4 = 11011.100
        }
        Case (22)
        {
          Store(And(\RPAM,0xF), Local0) //Device27-Function5 = 11011.101
        }
        Case (23)
        {
          Store(And(\RPAN,0xF), Local0) //Device27-Function6 = 11011.110
        }
        Case (24)
        {
          Store(And(\RPAO,0xF), Local0) //Device27-Function7 = 11011.111
        }
      }
    } ElseIf (LEqual(Arg1, DTBT_TYPE_PEG)) {
      Switch(ToInteger(Arg0))
      {
        Case (1)
        {
          Store(0x0, Local0) //Device1-Function0 = 00001.000
        }
        Case (2)
        {
          Store(0x1, Local0) //Device1-Function1 = 00001.001
        }
        Case (3)
        {
          Store(0x2, Local0) //Device1-Function2 = 00001.010
        }
        Case (4)
        {
          Store(0x0, Local0) //Device6-Function0 = 00110.000
        }
      }
    } Else {
      Store(0xFF, Local0)
    }


    Return(Local0)
  } // End of Method(TBTF,1)

  //
  // Name: MMRP
  // Description: Function to return the Pci base address of TBT rootport
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  //

  Method(MMRP, 2, Serialized)
  {
    Store(\_SB.PC00.GPCB(), Local0) // MMIO Base address
    Add(Local0, ShiftLeft(TBTD(Arg0, Arg1), 15), Local0) // Device no
    Add(Local0, ShiftLeft(TBTF(Arg0, Arg1), 12), Local0) // Function no

    Return(Local0)
  } // End of Method(MMRP)

  //
  // Name: MMTB
  // Description: Function to return the Pci base address of TBT Up stream port
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  //
  Method(MMTB, 2, Serialized)
  {

    Store(\_SB.PC00.GPCB(), Local0) // MMIO Base address

    Add(Local0, ShiftLeft(TBTD(Arg0, Arg1), 15), Local0) // Device no
    Add(Local0, ShiftLeft(TBTF(Arg0, Arg1), 12), Local0) // Function no

    OperationRegion (MMMM, SystemMemory, Local0, 0x1A)
    Field (MMMM, AnyAcc, NoLock, Preserve)
    {
      Offset(0x19),
      SBUS, 8
    }
    Store(SBUS, Local2)
    Store(\_SB.PC00.GPCB(), Local0)
    Multiply(Local2, 0x100000, Local2)
    Add(Local2, Local0, Local0) // TBT HR US port


    Return(Local0)
  } // End of Method(MMTB, 1, Serialized)
  //
  // Name: FFTB
  // Description: Function to  Check for FFFF in TBT PCIe
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  // Return: 1 if TBT PCIe space has value FFFF, 0 if not
  //
  Method(FFTB, 2, Serialized)
  {

    Add(MMTB(Arg0, Arg1), 0x548, Local0)
    OperationRegion(PXVD,SystemMemory,Local0,0x08)
    Field(PXVD,DWordAcc, NoLock, Preserve)
    {
      TB2P, 32,
      P2TB, 32
    }

    Store(TB2P, Local1)

    If(LEqual(Local1, 0xFFFFFFFF))
    {
      Return (1)
    }
    Else
    {
      Return (0)
    }
  } // End of Method(FFTB)

  //
  // Name: TPTS
  // Description: TBT Prepare to Sleep.Sends Go2Sx cmd to TBT RPs.
  // Input: Arg0 -> System Sx state
  // Return: 1 if Success, 0 if not
  //
  Method (TPTS, 1, Serialized)
  {
    If(LEqual (RPS0, 0)) { // Return if no root port is selected
      Return (1)
    }
    Store(\MMTB(RPS0, RPT0), Local5)
    OperationRegion(TBD1, SystemMemory, Local5, 0x550)// TBT HR PCICFG MMIO
    Field(TBD1, DWordAcc, NoLock, Preserve) {
      Offset(0x548),
      T2P1, 32,
      P2T1, 32
    }
    Store(\MMRP(RPS0, RPT0), Local6)
    OperationRegion(RP0P, SystemMemory, Local6, 0xB0)
    Field(RP0P, WordAcc, NoLock, Preserve)
    {
      Offset(0xA4),// PMCSR
      PS0V, 2, // PowerState value
    }
    Store(PS0V, Local3)
    if(LEqual(Local3, 0x3))
    {
      Store(0, PS0V)
    }
    //
    // Detect Sx state, S3/S4 need to handle
    //
    If(LAnd(LLess(Arg0, 5), LGreater(Arg0, 2)))
    {
      //
      // Prepare Command and store in local variable
      //
      If(LEqual(DTWA, 1)) {
        // Wake Enabled, GO2SX Command
        Store(0x05, Local4)  //Go2Sx and PCIE2TBT_VLD_B command
      } Else {
        // Wake Disabled, GO2SX_NO_WAKE Command
        Store(0x07, Local4)  //Go2Sx with no wake and PCIE2TBT_VLD_B command
      }

      //
      // Force Power On the device if it is not awake
      //
      Store(T2P1, Local5)
      If(LEqual(Local5, 0xFFFFFFFF)) {
        // Clear Interrupt capability of TBT CIO Plug Event Pin to make sure no SCI is getting generated
        // after applying Force Power.
        \_SB.SPC0(CPG0, 0)
        // Apply Force Power On
        \_SB.TBFP(1, 1)

        Store(200, Local1)
        //
        // Wait loop till device gets awake
        //
        While(LGreater(Local1, 0)) {
          Decrement(Local1)
          Store(T2P1, Local2)
          If(LNotEqual(Local2, 0xFFFFFFFF)) {
            Break
          } Else {
            Sleep(1)
          }
        }
      }
      //
      // Write Go2Sx on RP selected 1
      //
      Store(50, Local1)
      Store(Local4, P2T1) // Write Go2Sx and PCIE2TBT_VLD_B Command to PCIe2TBT
      While(LGreater(Local1, 0))
      {
        Decrement(Local1)
        Store(T2P1, Local2)
        If(LAnd(LEqual(Local2, 0xFFFFFFFF), LEqual(Local1, 0x1)))
        {
          Return(0)
        }
        If(LAnd(LNotEqual(Local2, 0xFFFFFFFF), And(Local2, 1)))
        {
          Break
        }
        Sleep(100)
      }
      Store(0x00, P2T1) // Write 0 to PCIe2TBT

      //
      // Disable Force Power On
      //
      If(LNot(FPEN)) {
        \_SB.TBFP(0, 1)
      }

      // Restore previous power state
      Store(Local3, PS0V)

      //
      // Go2Sx on RP selected 2, if
      //
      If(LEqual (RPS1, 0)) { // Return if root port num 2 is not selected for TBT
        Return (1)
      }
      Store(\MMTB(RPS1, RPT1), Local6)
      OperationRegion(TBD2, SystemMemory, Local6, 0x550)// TBT HR PCICFG MMIO
      Field(TBD2, DWordAcc, NoLock, Preserve) {
        Offset(0x548),
        T2P2, 32,
        P2T2, 32
      }
      Store(\MMRP(RPS1, RPT1), Local6)
      OperationRegion(RP1S, SystemMemory, Local6, 0xB0)
      Field(RP1S, WordAcc, NoLock, Preserve)
      {
        Offset(0xA4),// PMCSR
        PS1V, 2, // PowerState value
      }
      Store(PS1V, Local3)
      if(LEqual(Local3, 0x3))
      {
        Store(0, PS1V)
      }

      //
      // Force Power On the device if it is not awake
      //
      Store(T2P2, Local5)
      If(LEqual(Local5, 0xFFFFFFFF)) {
        // Clear Interrupt capability of TBT CIO Plug Event Pin to make sure no SCI is getting generated
        // after applying Force Power.
        \_SB.SPC0(CPG1, 0)
        // Apply Force Power On
        \_SB.TBFP(1, 0)

        Store(200, Local1)
        //
        // Wait loop till device gets awake
        //
        While(LGreater(Local1, 0)) {
          Decrement(Local1)
          Store(T2P2, Local2)
          If(LNotEqual(Local2, 0xFFFFFFFF)) {
            Break
          } Else {
            Sleep(1)
          }
        }
      }
      //
      // Write Go2Sx on RP selected 2
      //
      Store(200, Local1)
      Store(Local4, P2T2) // Write Go2Sx and PCIE2TBT_VLD_B Command to PCIe2TBT
      While(LGreater(Local1, 0))
      {
        Decrement(Local1)
        Store(T2P2, Local2)
        If(LEqual(Local2, 0xFFFFFFFF))
        {
          Return(0)
        }
        If(And(Local2, 1))
        {
          Break
        }
        Sleep(5)
      }
      Store(0x00, P2T2) // Write 0 to PCIe2TBT

    //
    // Disable Force Power On
    //
    If(LNot(FPEN)) {
      \_SB.TBFP(0, 0)
    }

    // Restore previous power state
    Store(Local3, PS1V)


    } ElseIf (LEqual (Arg0, 5)) { // S5 case
      //
      // Disable Force Power On
      //
      If (LNot (FPEN)) {
        \_SB.TBFP (0, 0)
      }
    }

    Return(1)
  }

Scope(\_GPE)
{
  //
  //
  //OS up Mail Box command execution to host router upstream port each time
  //exiting from Sx State .Avoids intermediate
  //PCIe Scan by OS during resorce allocation
  // Arg0 : PCIe Base address
  //Developer notes: Called twice
  // 1. During OS INIT (booting to OS from S3-S5/Reboot)
  // 2. Up on Hot plug
  //
  Method(DTOU, 1, Serialized)
  {

    Add(Arg0, 0x540, Local0)
    OperationRegion(PXVD,SystemMemory,Local0,0x10)
    Field(PXVD,DWordAcc, NoLock, Preserve)
    {
      Offset(0x08),
      DT2P, 32,
      DP2T, 32
    }

    Store(100, Local1)
    Store(0x0D, DP2T) // Write OS_Up to PCIe2TBT
    While(LGreater(Local1, 0))
    {
      Store(Subtract(Local1, 1), Local1)
      Store(DT2P, Local2)
      //Store(TB2P, Local2)
      If(LEqual(Local2, 0xFFFFFFFF))// Device gone
      {
        Return(2)
      }
      If(And(Local2, 1)) // Done
      {
        break
      }
      Sleep(50)
    }
    //Store(0x00, P2TB) // Write 0 to PCIe2TBT


    Return(1)
  } // End of Method(DTOU, 1, Serialized)

  //
  // Check for FFFF in TBT
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  //

  Method(TBFF, 2, Serialized)
  {

    Store(MMTB(Arg0, Arg1), Local0)
    OperationRegion(PXVD,SystemMemory,Local0,0x4)
    Field(PXVD,DWordAcc, NoLock, Preserve)
    {
      VEDI, 32 // Vendor/Device ID
    }
    Store(VEDI, Local1)

    If(LEqual(Local1, 0xFFFFFFFF))
    {
      Return (DTOU(Local0))
    }
    Else
    {
      Return (0)
    }
  } // End of Method(TBFF, 1, Serialized)

  //
  // Pmem of TBT RP
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  //

  Method(TSUP, 2, Serialized)
  {

    Store(\_SB.PC00.GPCB(), Local0) // MMIO Base address

    Add(Local0, ShiftLeft(TBTD(Arg0, Arg1), 15), Local0) // Device no
    Add(Local0, ShiftLeft(TBTF(Arg0, Arg1), 12), Local0) // Function no


    OperationRegion (MMMM, SystemMemory, Local0, 0x30)
    Field (MMMM, AnyAcc, NoLock, Preserve)
    {
      CMDS, 32,
      Offset(0x19),
      SBUS, 8,
      SBU5, 8,
      Offset(0x1C),
      SEIO, 32,
      MMBL, 32,
      PMBL, 32,

    }


    Return(PMBL)
  } // End of Method(TSUP, 0, Serialized)

  //
  // Wait for secondary bus in TBT RP
  // Input: Arg0 -> Tbt Root Port value from Tbt NVS
  // Input: Arg1 -> Tbt port type value from Tbt NVS
  //

  Method(WSUB, 2, Serialized)
  {

    Store(0, Local0)
    Store(0, Local1)
    While(1)
    {
      Store(TSUP(Arg0, Arg1), Local1)
      If(LGreater(Local1, 0x1FFF1))
      {
        Break
      }
      Else
      {
        Add(Local0, 1, Local0)
        If(LGreater(Local0, 1000))
        {
          Sleep(1000)
        }
        Else
        {
          Sleep(16)
        }
      }
    }
  } // End of Method(WSUB)

  // Wait for _WAK finished
  Method(WWAK)
  {

    Wait(WFEV, 0xFFFF)
    Signal(WFEV) // Set it, to enter on next HP
  } // End of Method(WWAK)

  Method(NTFY, 2, Serialized)
  {

    If(LEqual(DTHN,1))
    {
      If (LEqual(Arg1, DTBT_TYPE_PCH)) {
        Switch(ToInteger(Arg0)) // TBT Selector
        {
          Case (1)
          {
            Notify(\_SB.PC00.RP01,0)
          }
          Case (2)
          {
            Notify(\_SB.PC00.RP02,0)
          }
          Case (3)
          {
            Notify(\_SB.PC00.RP03,0)
          }
          Case (4)
          {
            Notify(\_SB.PC00.RP04,0)
          }
          Case (5)
          {
            Notify(\_SB.PC00.RP05,0)
          }
          Case (6)
          {
            Notify(\_SB.PC00.RP06,0)
          }
          Case (7)
          {
            Notify(\_SB.PC00.RP07,0)
          }
          Case (8)
          {
            Notify(\_SB.PC00.RP08,0)
          }
          Case (9)
          {
            Notify(\_SB.PC00.RP09,0)
          }
          Case (10)
          {
            Notify(\_SB.PC00.RP10,0)
          }
          Case (11)
          {
            Notify(\_SB.PC00.RP11,0)
          }
          Case (12)
          {
            Notify(\_SB.PC00.RP12,0)
          }
          Case (13)
          {
            Notify(\_SB.PC00.RP13,0)
          }
          Case (14)
          {
            Notify(\_SB.PC00.RP14,0)
          }
          Case (15)
          {
            Notify(\_SB.PC00.RP15,0)
          }
          Case (16)
          {
            Notify(\_SB.PC00.RP16,0)
          }
          Case (17)
          {
            Notify(\_SB.PC00.RP17,0)
          }
          Case (18)
          {
            Notify(\_SB.PC00.RP18,0)
          }
          Case (19)
          {
            Notify(\_SB.PC00.RP19,0)
          }
          Case (20)
          {
            Notify(\_SB.PC00.RP20,0)
          }
          Case (21)
          {
            Notify(\_SB.PC00.RP21,0)
          }
          Case (22)
          {
            Notify(\_SB.PC00.RP22,0)
          }
          Case (23)
          {
            Notify(\_SB.PC00.RP23,0)
          }
          Case (24)
          {
            Notify(\_SB.PC00.RP24,0)
          }
        }//Switch(ToInteger(TBSS)) // TBT Selector
      } ElseIf (LEqual(Arg1, DTBT_TYPE_PEG)) {
        Switch(ToInteger(Arg0))
        {
          Case (1)
          {
            Notify(\_SB.PC00.PEG0,0)
          }
          Case (2)
          {
            Notify(\_SB.PC00.PEG1,0)
          }
          Case (3)
          {
            Notify(\_SB.PC00.PEG2,0)
          }
          Case (4)
          {
            If (CondRefOf(\_SB.PC00.PEG3)) {
              Notify(\_SB.PC00.PEG3,0)
            }
          }
        }
      }//Switch(ToInteger(TBSS)) // TBT Selector
    }//If(NOHP())
    P8XH(0,0xC2)
    P8XH(1,0xC2)
  }// End of Method(NTFY)

//
//  TBT BIOS, GPIO 5 filtering,
//  Hot plug of 12V USB devices, into TBT host router, cause electrical noise on PCH GPIOs,
//  This noise cause false hot-plug events, and negatively influence BIOS assisted hot-plug.
//  PCH GPIO does not implement Glitch Filter logic (refer to GPIO HAS) on any GPIO pad. Native functions have to implement their own digital glitch-filter logic
//  if needed. As HW filter was not implemented on PCH, because of that SW workaround should be implemented in BIOS.
//  Register 0x544(Bios mailbox) bit 0 definition:
//  if BIOS reads bit as 1, BIOS will clear the bit and continue normal flow, if bit is 0 BIOS will exit from method
//

  Method(GNIS,2, Serialized)
  {

    If(LEqual(GP5F, 0))
    {
      Return(0)
    }
    //
    // BIOS mailbox command for GPIO filter
    //
    Add(MMTB(Arg0, Arg1), 0x544, Local0)
    OperationRegion(PXVD,SystemMemory,Local0,0x08)

    Field(PXVD,DWordAcc, NoLock, Preserve)
    {
      HPFI, 1,
      Offset(0x4),
      TB2P, 32
    }
    Store(TB2P, Local1)
    ADBG (Concatenate ("TB2P=", ToHexString (Local1)))
    If(LEqual(Local1, 0xFFFFFFFF)) // Disconnect?
    {
      Return(0)
    }
    Store(HPFI, Local2)
    If(LEqual(Local2, 0x01))
    {
      Store(0x00, HPFI)
      Return(0)
    }
    // Any other values treated as a GPIO noise
    Return(1)
  }

  //
  // Method to notify OS about hot plug events
  //
  Method(XTBT,2, Serialized)
  {
    Store(Arg0, DTCP) // Root port to enumerate
    Store(Arg1, DTPT)   // Root port Type
    If(LNotEqual(Arg0, RPS0) && LNotEqual(Arg0, RPS1)) {
      Return ()
    }

    WWAK()
    WSUB(Arg0, Arg1)
    If(GNIS(Arg0, Arg1))
    {
      Return()
    }

    OperationRegion(SPRT,SystemIO, 0xB2,2)
    Field (SPRT, ByteAcc, Lock, Preserve)
    {
      SSMP, 8
    }


    Acquire(OSUM, 0xFFFF)
    Store(TBFF(Arg0, Arg1), Local1)
    If(LEqual(Local1, 1))// Only HR
    {
      Sleep(16)
      Release(OSUM)
      Return ()
    }
    If(LEqual(Local1, 2)) // Disconnect
    {
      NTFY(Arg0, Arg1)
      Sleep(16)
      Release(OSUM)
      Return ()
    }

    NTFY(Arg0, Arg1)
    Sleep(16)
    Release(OSUM)

  } // End of Method(XTBT)

  //
  // Method to call OSPU Mail box command
  // Arg0 : TBT RP Selector / DMA
  // Arg1 : TBT Type (PCH or PEG)
  //
  Method(DINI, 2, Serialized)
  {
    Store(MMRP(Arg0, Arg1), Local0)
    OperationRegion(RP_X,SystemMemory,Local0,0x20)
    Field(RP_X,DWordAcc, NoLock, Preserve)
    {
      REG0, 32,
      REG1, 32,
      REG2, 32,
      REG3, 32,
      REG4, 32,
      REG5, 32,
      REG6, 32,
      REG7, 32
    }
    Store(REG6, Local1)
// AMI_OVERRIDE_START >>> Change temp PCI bus assigned from 0xF0 to token
#if 0
    Store(0x00F0F000, REG6)
#else
    Store(Add(0, ShiftLeft(ASL_TBT_HOST_UPSTREAM_TEMP_BUS, 8)), Local3)
    Store(Add(Local3, ShiftLeft(ASL_TBT_HOST_UPSTREAM_TEMP_BUS, 16)), REG6)
#endif    
// AMI_OVERRIDE_END <<< Change temp PCI bus assigned from 0xF0 to token
    Store(MMTB(Arg0, Arg1), Local2)
    DTOU(Local2)
    Store(Local1, REG6)
  }

} // End of Scope (\_GPE)

Scope (\_SB)
{
  //
  // Name: CGWR [Combined GPIO Write]
  // Description: Function to write into GPIO
  // Input: Arg0 -> GpioPad / Expander pin
  //        Arg1 -> Value
  // Return: Nothing
  //
  Method(CGWR, 2, Serialized)
  {
    // PCH
    If (CondRefOf(\_SB.SGOV))
    {
      \_SB.SGOV(Arg0, Arg1)
    }
  } // End of Method(CGWR, 4, Serialized)

  // Asserts/De-asserts TBT force power
  Method(TBFP, 2)
  {
    If(Arg0)
    {
      // Implementation dependent way to assert TBT force power
      If(LEqual(Arg1, 1)) {
        CGWR(FPG0, FP0L)
      }
      Else {
        CGWR(FPG1, FP1L)
      }
    }
    Else
    {
      // Implementation dependent way to de-assert TBT force power
      If(LEqual(Arg1, 1)) {
        CGWR(FPG0, LNot(FP0L))
      }
      Else {
        CGWR(FPG1, LNot(FP1L))
      }
    }
  }

  // WMI ACPI device to control TBT force power
  Device(WMTF)
  {
    // pnp0c14 is pnp id assigned to WMI mapper
    Name(_HID, "PNP0C14")
    Name(_UID, "TBFP")

    Name(_WDG, Buffer() {
      // {86CCFD48-205E-4A77-9C48-2021CBEDE341}
      0x48, 0xFD, 0xCC, 0x86,
      0x5E, 0x20,
      0x77, 0x4A,
      0x9C, 0x48,
      0x20, 0x21, 0xCB, 0xED, 0xE3, 0x41,
      0x54, 0x42,// Object Id (TB)
      1,         // Instance Count
      0x02       // Flags (WMIACPI_REGFLAG_METHOD)
    })

    // Set TBT force power
    // Arg2 is force power value
    Method(WMTB, 3)
    {
      CreateByteField(Arg2,0,FP)

      If(FP)
      {
        TBFP(1, 1)
      }
      Else
      {
        TBFP(0, 1)
      }
    }
  }
} // End of Scope(\_SB)


If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 1),LEqual(RPS1, 1))))
{
  Scope(\_SB.PC00.RP01)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP01)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 2),LEqual(RPS1, 2))))
{
  Scope(\_SB.PC00.RP02)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP02)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 3),LEqual(RPS1, 3))))
{
  Scope(\_SB.PC00.RP03)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP03)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 4),LEqual(RPS1, 4))))
{
  Scope(\_SB.PC00.RP04)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP04)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 5),LEqual(RPS1, 5))))
{
  Scope(\_SB.PC00.RP05)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP05)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 6),LEqual(RPS1, 6))))
{
  Scope(\_SB.PC00.RP06)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP06)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 7),LEqual(RPS1, 7))))
{
  Scope(\_SB.PC00.RP07)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP07)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 8),LEqual(RPS1, 8))))
{
  Scope(\_SB.PC00.RP08)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP08)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 9),LEqual(RPS1, 9))))
{
  Scope(\_SB.PC00.RP09)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP09)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 10),LEqual(RPS1, 10))))
{
  Scope(\_SB.PC00.RP10)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP10)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 11),LEqual(RPS1, 11))))
{
  Scope(\_SB.PC00.RP11)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP11)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 12),LEqual(RPS1, 12))))
{
  Scope(\_SB.PC00.RP12)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP12)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 13),LEqual(RPS1, 13))))
{
  Scope(\_SB.PC00.RP13)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP13)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 14),LEqual(RPS1, 14))))
{
  Scope(\_SB.PC00.RP14)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP14)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 15),LEqual(RPS1, 15))))
{
  Scope(\_SB.PC00.RP15)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP15)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 16),LEqual(RPS1, 16))))
{
  Scope(\_SB.PC00.RP16)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP16)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 17),LEqual(RPS1, 17))))
{
  Scope(\_SB.PC00.RP17)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP17)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 18),LEqual(RPS1, 18))))
{
  Scope(\_SB.PC00.RP18)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP18)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 19),LEqual(RPS1, 19))))
{
  Scope(\_SB.PC00.RP19)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP19)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 20),LEqual(RPS1, 20))))
{
  Scope(\_SB.PC00.RP20)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.RP20)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 21),LEqual(RPS1, 21))))
{
  Scope(\_SB.PC00.PEG0)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.PEG0)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 22),LEqual(RPS1, 22))))
{
  Scope(\_SB.PC00.PEG1)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.PEG1)
}

If(LAnd(LEqual(TBTS, 1),LOr(LEqual(RPS0, 23),LEqual(RPS1, 23))))
{
  Scope(\_SB.PC00.PEG2)
  {
    Device(HRUS)// Host router Upstream port
    {
      Name(_ADR, 0x00000000)

      Method(_RMV)
      {
        Return(DTAR)
      } // end _RMV
    }
  }//End of Scope(\_SB.PC00.PEG2)
}

//
// Name: STPC
// Description: Function to Set TBT PEP Constraint of TBT rootport in DEVY PEP Package
//
Method (STPC, 0, Serialized) {
  Name (DEVI, 0)  // Device Index

  Store (0, Local0) // Intialise Valid PCH/PEG RP to 0
  If (LAnd (LGreater (RPS0, 0), RPN0)) // TBT1 RP is enable and TBT1 RP Must be Greater Than 0
  {
    If (LEqual (RPT0, DTBT_TYPE_PCH)) {
      If (LLess (RPS0, 10))
      {
        Store (Concatenate("RP0", ToDecimalString(RPS0)), Local1)
        Store (1, Local0) // Initialise Valid PCH RP to 1
      } Else {
        If (LLess (RPS0, 25))
        {
          Store (Concatenate("RP", ToDecimalString(RPS0)), Local1)
          Store (1, Local0) // Initialise Valid PCH RP to 1
        }
      }
    }
    If (LEqual (RPT0, DTBT_TYPE_PEG)) {
      If (LLess (RPS0, MAX_PEG_RP))
      {
        Store (Concatenate("PEG", ToDecimalString(RPS0)), Local1)
        Store (1, Local0) // Initialise Valid PEG RP to 1
      }
    }
  }
  If (LEqual (Local0, 1)) // If Valid PEH/PEG RP is passed
  {
    Store(\_SB.PEPD.PARS(Concatenate("\\_SB.PC00.", Local1)), DEVI) //Get TBT1 RP name and the corresponding PEP constraint index
    \_SB.PEPD.DSDF(3, DEVI) //Set D3 constraint for TBT1 RP
  }

  // For TBT2 Controller Support
  Store (0, Local0) // Intialise Valid PCH/PEG RP to 0
  If (LAnd (LGreater (RPS1, 0), RPN1)) // TBT2 RP is enable and TBT2 RP Must be Greater Than 0
  {
    If (LEqual (RPT1, DTBT_TYPE_PCH)) {
      If (LLess (RPS1, 10))
      {
        Store (Concatenate("RP0", ToDecimalString(RPS1)), Local1)
        Store (1, Local0) // Initialise Valid PCH RP to 1
      } Else {
        If (LLess (RPS1, 25))
        {
          Store (Concatenate("RP", ToDecimalString(RPS1)), Local1)
          Store (1, Local0) // Initialise Valid PCH RP to 1
        }
      }
    }
    If (LEqual (RPT1, DTBT_TYPE_PEG)) {
      If (LLess (RPS1, MAX_PEG_RP))
      {
        Store (Concatenate("PEG", ToDecimalString(RPS1)), Local1)
        Store (1, Local0) // Initialise Valid PEG RP to 1
      }
    }
  }
  If (LEqual (Local0, 1)) // If Valid PCH/PEG RP is passed
  {
    Store(\_SB.PEPD.PARS(Concatenate("\\_SB.PC00.", Local1)), DEVI) //Get TBT2 RP name and the corresponding PEP constraint index
    \_SB.PEPD.DSDF(3, DEVI) //Set D3 constraint for TBT2 RP
  }
  Return (1)
} // End of Method (STPC, 2, Serialized)

//
// Name: TVCF
// Description: Function to return the TBT Variable Value to be Stored After Calculation for TBT Controller
// Input: Arg0 -> Tbt Controller UID number
// Input: Arg1 -> Value to be Operated on TBT Variable
// Input: Arg2 -> TBT Controller Data Width in BITS for the Current Variable
// Input: Arg3 -> TBT Variable Value, On which operation will be conducted.
// Return: TBT Variable Value to be Stored After Calculation
//
Method(TVCF,4)
{

  // Error Handling if Invalid TUID is passed
  If (LGreaterEqual (Arg0, TCPN)) {
    Return (Arg3)
  }


  // Error Handling if Invalid TBT BITS size is Passed
  Multiply (TCPN, Arg2, Local3) // Get TBT Variable Maximum Size in BITS
  If (LGreater (Local3, 32)) {
    Return (Arg3)
  }

  // Get the Starting/Base BIT address of TBT Controller Data in Current Variable
  Multiply (Arg0, Arg2, Local0)

  // Get the Mask Value for TBT
  ShiftLeft (0x1, Arg2, Local1)
  Decrement (Local1)

  // Mask The Value to be operated to Avoid Boundary Crossing
  And (Arg1, Local1, Local2)
  ShiftLeft (Local2, Local0, Local2)
  ShiftLeft (Local1, Local0, Local1)

  // Invert To get Mask Value to Clear TBT Controller Specific BITS in Current Variable
  Not (Local1, Local1)
  // Mask or Clear the Existing TBT Controller Specific BITS value in Current Variable
  And (Arg3, Local1, Local1)
  // Assign new TBT Controller Specific BITS value in Current Variable.
  Or (Local1, Local2, Local2)


  Return (Local2)
} // End of Method(TVCF,4)

//
// Name: TVRF
// Description: Function to return the TBT Controller DATA Value in Passed Variable
// Input: Arg0 -> Tbt Controller UID number
// Input: Arg1 -> TBT Controller Data Width in BITS for the Current Variable
// Input: Arg2 -> TBT Variable Value, On which operation will be conducted.
// Return: TBT Controller Data Value After Calculation
//
Method(TVRF,3)
{

  // Error Handling if Invalid TUID is passed
  If (LGreaterEqual (Arg0, TCPN)) {
    Return (0XFFFF)
  }


  // Error Handling if Invalid TBT BITS size is Passed
  Multiply (TCPN, Arg1, Local3) // Get TBT Variable Maximum Size in BITS
  If (LGreater (Local3, 32)) {
    Return (0XFFFF)
  }

  // Get the Starting/Base BIT address of TBT Controller Data in Current Variable
  Multiply (Arg0, Arg1, Local0)

  // Get the Mask Value for TBT
  ShiftLeft (0x1, Arg1, Local1)
  Decrement (Local1)

  // Read TBT Controller Specific DATA from Passed Variable
  ShiftRight (Arg2, Local0, Local2)
  And (Local2, Local1, Local2)

  Return (Local2)
} // End of Method(TVRF,3)
