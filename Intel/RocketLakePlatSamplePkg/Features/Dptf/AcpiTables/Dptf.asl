/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 1999 - 2020 Intel Corporation.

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

#include "CpuPowerMgmt.h"

DefinitionBlock (
  "Dptf.aml",
  "SSDT",
  2,
  "DptfTb",
  "DptfTabl",
  0x1000
  )
{

External(\P8XH, MethodObj)
External(\TSOD, IntObj)
External(\PNHM, IntObj)
External(\TCNT, IntObj)
External(\PWRS, IntObj)
External(\CRTT, IntObj)
External(\ACTT, IntObj)
External(\PSVT, IntObj)
External(\ATPC, IntObj)
External(\PTPC, IntObj)

External(\DPTF, IntObj) // EnableDptf
External(\DCFE, IntObj) // EnableDCFG

External(\SADE, IntObj) // EnableSaDevice

External(\FND1, IntObj) // EnableFan1Device
External(\FND2, IntObj) // EnableFan2Device
External(\FND3, IntObj) // EnableFan3Device
External(\CFPS, IntObj) // CpuFanPwmPortSelect

External(\S2DE, IntObj) // EnableSen2Participant
External(\SSP2, IntObj) // SensorSamplingPeriodSen2

External(\S3DE, IntObj) // EnableSen3Participant
External(\SSP3, IntObj) // SensorSamplingPeriodSen3

External(\S4DE, IntObj) // EnableSen4Participant
External(\SSP4, IntObj) // SensorSamplingPeriodSen4

External(\S5DE, IntObj) // EnableSen5Participant
External(\SSP5, IntObj) // SensorSamplingPeriodSen5

External(\S6DE, IntObj) // EnableDgpuParticipant
External(\SSP6, IntObj) // SensorSamplingPeriodSen6

External(\CHGE, IntObj) // EnableChargerParticipant
External(\PWRE, IntObj) // EnablePowerParticipant
External(\PPPR, IntObj) // PowerParticipantPollingRate

External(\BATR, IntObj) // EnableBatteryParticipant
External(\IN34, IntObj) // EnableInt3400Device. New ACPI ID is INTC1040

External(\PPSZ, IntObj) // PPCC Step Size
External(\PF00, IntObj) // PR00 _PDC Flags

External(\ODV0, IntObj) // OemDesignVariable0
External(\ODV1, IntObj) // OemDesignVariable1
External(\ODV2, IntObj) // OemDesignVariable2
External(\ODV3, IntObj) // OemDesignVariable3
External(\ODV4, IntObj) // OemDesignVariable4
External(\ODV5, IntObj) // OemDesignVariable5

External(\GUMA, IntObj) // Graphic card is UMA or Discrete     //EIP578713 
External(\DPDS, IntObj) // DPTF driver is installed            //EIP581809  

External(\_TZ.ETMD, IntObj)
External(\_TZ.TZ00, ThermalZoneObj)

External(\_SB.PC00, DeviceObj)
External(\_SB.PC00.TCPU, DeviceObj)
External(\_SB.PC00.MC.MHBR, FieldUnitObj)

External(\_SB.PC00.LPCB.H_EC, DeviceObj)
External(\_SB.PC00.LPCB.H_EC.ECAV, IntObj)
External(\_SB.PC00.LPCB.H_EC.ECMD, MethodObj)    // EC Command Method
External(\_SB.PC00.LPCB.H_EC.ECRD, MethodObj)    // EC Read Method
External(\_SB.PC00.LPCB.H_EC.ECWT, MethodObj)    // EC Write Method
External(\_SB.PC00.LPCB.H_EC.ECF2, OpRegionObj)

//
// Sensors
//
External(\_SB.PC00.LPCB.H_EC.TSR1, FieldUnitObj) // Sensor Temperature Values
External(\_SB.PC00.LPCB.H_EC.TSR2, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSR3, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSR4, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSR5, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSI,  FieldUnitObj)  // Sensor Select
External(\_SB.PC00.LPCB.H_EC.HYST, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSHT, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSLT, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.TSSR, FieldUnitObj)

External(\_SB.PC00.LPCB.H_EC.PPSL, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PPSH, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PINV, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PENV, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PSTP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CMDR, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CFSP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.DFSP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.GFSP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CPUP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PMAX, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PLMX, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PECH, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CFAN, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.B1RC, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.B1FC, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.BAT1._BST, MethodObj)
External(\_SB.PC00.LPCB.H_EC.BAT1._BIX, MethodObj)
External(\_SB.PC00.LPCB.H_EC.BMAX, FieldUnitObj)
//
// Power Boss
//
External(\_SB.PC00.LPCB.H_EC.PWRT, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PBSS, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.VMIN, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PSOC, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.AVOL, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.ACUR, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.ARTG, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CTYP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.BICC, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.PROP, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.AP01, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.AP02, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.AP10, FieldUnitObj)

External(\_SB.PC00.LPCB.H_EC.PPWR, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.CHGR, FieldUnitObj)
External(\_SB.PC00.LPCB.H_EC.FCHG, FieldUnitObj)

External(\_SB.CPPC, FieldUnitObj)
External(\_SB.PR00, ProcessorObj)
External(\_SB.PR00._PSS, MethodObj)
External(\_SB.PR00.TPSS, PkgObj)
External(\_SB.PR00.LPSS, PkgObj)
External(\_SB.PR00._PPC, MethodObj)
External(\_SB.PR00._TSS, MethodObj)
External(\_SB.CFGD, FieldUnitObj)
External(\_SB.PR00.TSMF, PkgObj)
External(\_SB.PR00.TSMC, PkgObj)
External(\_SB.PR00._PTC, MethodObj)
External(\_SB.PR00._TSD, MethodObj)
External(\_SB.PR00._TPC, IntObj)
External(\_SB.PR01, ProcessorObj)
External(\_SB.PR02, ProcessorObj)
External(\_SB.PR03, ProcessorObj)
External(\_SB.PR04, ProcessorObj)
External(\_SB.PR05, ProcessorObj)
External(\_SB.PR06, ProcessorObj)
External(\_SB.PR07, ProcessorObj)
External(\_SB.PR08, ProcessorObj)
External(\_SB.PR09, ProcessorObj)
External(\_SB.PR10, ProcessorObj)
External(\_SB.PR11, ProcessorObj)
External(\_SB.PR12, ProcessorObj)
External(\_SB.PR13, ProcessorObj)
External(\_SB.PR14, ProcessorObj)
External(\_SB.PR15, ProcessorObj)

External(\_SB.CLVL, FieldUnitObj)
External(\_SB.CBMI, FieldUnitObj)
External(\_SB.PL10, FieldUnitObj)
External(\_SB.PL20, FieldUnitObj)
External(\_SB.PLW0, FieldUnitObj)
External(\_SB.CTC0, FieldUnitObj)
External(\_SB.TAR0, FieldUnitObj)
External(\_SB.PL11, FieldUnitObj)
External(\_SB.PL21, FieldUnitObj)
External(\_SB.PLW1, FieldUnitObj)
External(\_SB.CTC1, FieldUnitObj)
External(\_SB.TAR1, FieldUnitObj)
External(\_SB.PL12, FieldUnitObj)
External(\_SB.PL22, FieldUnitObj)
External(\_SB.PLW2, FieldUnitObj)
External(\_SB.CTC2, FieldUnitObj)
External(\_SB.TAR2, FieldUnitObj)
External(\_SB.APSV, FieldUnitObj)
External(\_SB.AAC0, FieldUnitObj)
External(\_SB.ACRT, FieldUnitObj)
External(\_SB.PAGD, DeviceObj)
External(\_SB.PAGD._PUR, PkgObj)
External(\_SB.PAGD._STA, MethodObj)

External(\_SB.LBAI, DeviceObj)

// Platform-Wide OS Capable externals
External(\_SB.OSCP, IntObj)

// Intel Proprietary Wake up Event support externals.
External(\_SB.HIDD.HPEM, MethodObj)
External(\_SB.SLPB, DeviceObj)
External(HIDW, MethodObj)
External(HIWC, MethodObj)

External(\PCHE, FieldUnitObj) // EnablePchFivrParticipant
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
External(\FANF, IntObj) // FanFail
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+

External(\_SB.CPID) //EIP698784 [USI][Lenovo-AIO][M90a-2] Update DPTF table only for M838z2
//EIP581809 >>>
Name(PDPS, 1) //Previous DPTF driver status. 0: Not available, 1: Available 
//EIP581809 <<<

Scope(\_SB)
{
  //
  // DPTF Thermal Zone Device
  //
  //
  Device(IETM)
  {
    //
    // Intel DPTF Thermal Framework Device
    //
    Name(_HID, "INTC1040")

    //-------------------------------------------
    //  Intel Proprietary Wake up Event solution
    //-------------------------------------------
    Method(_DSM, 0x4, Serialized, 0, {IntObj, BuffObj}, {BuffObj, IntObj, IntObj, PkgObj})
    {
      If(CondRefOf(HIWC)) {
        If(HIWC(Arg0)) {
          If(CondRefOf(HIDW)) {
            Return (HIDW(Arg0, Arg1, Arg2, Arg3))
          }
        }
      }
      Return(Buffer(One) { 0x00 }) // Guid mismatch
    }

    // _STA (Status)
    //
    // This object returns the current status of a device.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing a device status bitmap:
    //    Bit 0 - Set if the device is present.
    //    Bit 1 - Set if the device is enabled and decoding its resources.
    //    Bit 2 - Set if the device should be shown in the UI.
    //    Bit 3 - Set if the device is functioning properly (cleared if device failed its diagnostics).
    //    Bit 4 - Set if the battery is present.
    //    Bits 5-31 - Reserved (must be cleared).
    //
    Method(_STA)
    {
     If(LAnd(LEqual(\DPTF,1),LEqual(\IN34,1))){
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    //
    // Save original trip points so _OSC method can enable/disable Legacy thermal policies by manipulating trip points.
    //
    Name (PTRP,0)  // Passive trip point
    Name (PSEM,0)  // Passive semaphore
    Name (ATRP,0)  // Active trip point
    Name (ASEM,0)  // Active semaphore
    Name (YTRP,0)  // Critical trip point
    Name (YSEM,0)  // Critical semaphore

    // _OSC (Operating System Capabilities)
    //
    // This object is evaluated by each DPTF policy implementation to communicate to the platform of the existence and/or control transfer.
    //
    // Arguments: (4)
    //   Arg0 - A Buffer containing a UUID
    //   Arg1 - An Integer containing a Revision ID of the buffer format
    //   Arg2 - An Integer containing a count of entries in Arg3
    //   Arg3 - A Buffer containing a list of DWORD capabilities
    // Return Value:
    //   A Buffer containing a list of capabilities
    //
    Method(_OSC, 4,Serialized,,BuffObj,{BuffObj,IntObj,IntObj,BuffObj})
    {

      // Point to Status DWORD in the Arg3 buffer (STATUS)
      CreateDWordField(Arg3, 0, STS1)

      // Point to Caps DWORDs of the Arg3 buffer (CAPABILITIES)
      CreateDWordField(Arg3, 4, CAP1)

      //
      // _OSC needs to validate the Revision.
      //
      // IF Unsupported Revision
      //  Return Unsupported Revision _OSC Failure
      //
      //    STS0[0] = Reserved
      //    STS0[1] = _OSC Failure
      //    STS0[3] = Unsupported Revision
      //    STS0[4] = Capabilities masked
      //
      
//EIP581809 >>>        
      Store (1, DPDS)
//EIP581809 <<<

      If(LNot(LEqual(Arg1, 1)))
      {
        //
        // Return Unsupported Revision _OSC Failure
        //
        And(STS1,0xFFFFFF00,STS1)
        Or(STS1,0xA,STS1)
        Return(Arg3)
      }

      If(LNot(LEqual(Arg2, 2)))
      {
        //
        // Return Argument 3 Buffer Count not sufficient
        //
        And(STS1,0xFFFFFF00,STS1)
        Or(STS1,0x2,STS1)
        Return(Arg3)
      }

      //
      // Save Auto Passive Trip Point
      //
      If(CondRefOf(\_SB.APSV)){
        If(LEqual(PSEM,0)){
          Store(1,PSEM)
          Store(\_SB.APSV,PTRP)  // use semaphore so variable is only initialized once
        }
      }
      //
      // Save Auto Active Trip Point
      //
      If(CondRefOf(\_SB.AAC0)){
        If(LEqual(ASEM,0)){
          Store(1,ASEM)
          Store(\_SB.AAC0,ATRP)  // use semaphore so variable is only initialized once
        }
      }
      //
      // Save Auto Critical Trip Point
      //
      If(CondRefOf(\_SB.ACRT)){
        If(LEqual(YSEM,0)){
          Store(1,YSEM)
          Store(\_SB.ACRT,YTRP)  // use semaphore so variable is only initialized once
        }
      }

      // CAP1 contains 4 bits. 1st bit is to indicate that Intel(R) Dynamic Tuning is enabled and wants to enabled some policy.
      // Bios can ignore that 1st bit(indicated by "x" in following table) and
      // only look at bits which are dedicated to each policy as shown in following table.
      // When the bit0 is zero the all CAP bits will be zero.
      // 001x: Enable Active Policy
      // 010x: Enable Passive Policy
      // 100x: Enable Critical Policy
      // 011x: Enable Active/Passive Policy
      // 101x: Enable Active/Critical Policy
      // 110x: Enable Passive/Critical Policy
      // 111x: Enable Active/Passive/Critical Policy
      // xxx0: Disabled all of the Intel(R) Dynamic Tuning Policies.

      //
      // Verify the Intel(R) Dynamic Tuning UUID.
      //
      If(LEqual(Arg0, ToUUID ("B23BA85D-C8B7-3542-88DE-8DE2FFCFD698"))){  // Intel(R) Dynamic Tuning GUID
        If(Not(And(STS1, 0x01))) // Test Query Flag
        { // Not a query operation, so process the request
          If(And(CAP1, 0x1)){  // Validate Intel(R) Dynamic Tuning input, When the bit0 is zero then no Intel(R) Dynamic Tuning policy is enabled.
            If(And(CAP1, 0x2)){  // Enable Active Policy. Nullify the legacy thermal zone.
              Store(110,\_SB.AAC0)
              Store(0, \_TZ.ETMD)  // Legacy Active TM Management relies on this variable.
            } Else{  // re-enable legacy thermal zone with active trip point
              Store(ATRP,\_SB.AAC0)
              Store(1, \_TZ.ETMD)
            }
            If(And(CAP1,0x4)){  // Enable Passive Policy. Nullify the legacy thermal zone.
              Store(110,\_SB.APSV)
            }Else{  // re-enable legacy thermal zone with passive trip point
              Store(PTRP,\_SB.APSV)
            }
            If(And(CAP1, 0x8)){  // Enable Critical Policy. Nullify the legacy thermal zone.
              Store(210,\_SB.ACRT)
            }Else{  // re-enable legacy thermal zone with critical trip point
              Store(YTRP,\_SB.ACRT)
            }
          } Else{
            Store(YTRP,\_SB.ACRT) // re-enable legacy thermal zone with critical trip point
            Store(PTRP,\_SB.APSV) // re-enable legacy thermal zone with passive trip point
            Store(ATRP,\_SB.AAC0) // re-enable legacy thermal zone with active trip point
            Store(1, \_TZ.ETMD)
          }
          // Send notification to legacy thermal zone for legacy policy to be enabled/disabled
          If(CondRefOf(\_TZ.TZ00)){
            Notify(\_TZ.TZ00, 0x81)
          }
        }
        Return(Arg3)
      }

      Return(Arg3)
    }

    // DCFG (DPTF Configuration)
    //
    // Returns a DWORD data representing the desired behavior of DPTF besides supported DSP and participants.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the DPTF Configuration bitmap:
    //    Bit 0 = Generic UI Access Control (0 - enable as default, 1 - disable access)
    //    Bit 1 = Restricted UI Access Control ( 0 - enable as default, 1 - disable access )
    //    Bit 2 = Shell Access Control ( 0 - enable as default, 1 - disable access)
    //    Bit 3 = Environment Monitoring Report Control ( 0 - report is allowed as default, 1 - No environmental monitoring report to Microsoft )
    //    Bit 4 = Thermal Mitigation Report Control ( 0 - No mitigation report to Microsoft as default, 1 - report is allowed)
    //    Bit 5 = Thermal Policy Report Control ( 0 - No policy report to Microsoft as default, 1 - report is allowed)
    //    Bits[31:6] - Reserved (must be cleared).
    //
    Method(DCFG)
    {
      Return(\DCFE)
    }

    // ODVP (Oem Design Variables Package)
    //
    // Variables for OEM's to customize DPTF behavior based on platform changes.
    //
    Name(ODVX,Package(){0,0,0,0,0,0})

    // ODVP (Oem Design Variables Package)
    //
    // Variables for OEM's to customize DPTF behavior based on platform changes.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   Package of integers
    //
    Method(ODVP,0,Serialized,,PkgObj)
    {
      Store(\ODV0,Index(ODVX,0))
      Store(\ODV1,Index(ODVX,1))
      Store(\ODV2,Index(ODVX,2))
      Store(\ODV3,Index(ODVX,3))
      Store(\ODV4,Index(ODVX,4))
      Store(\ODV5,Index(ODVX,5))
      Return(ODVX)
    }

  } // End IETM Device
} // End \_SB Scope
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
Scope(\_SB.PC00.LPCB.H_EC) // Open scope to Embedded Controller
{
  //
  // Create a Mutex for PATx methods to prevent Sx resume race condition problems asscociated with EC commands.
  //
  Mutex(PATM, 0)

  // Define the cycle variable for timer.
  Name (CYCE, 0)
  
  OperationRegion(PRT0,SystemIO,0x80,2)
  Field(PRT0,WordAcc,Lock,Preserve)
  {
    P80B, 16
  }
  
  Name(P80T, 0) // temp buffer for P80

  Method(D8XH,2,Serialized)
  {
      If(LEqual(Arg0,0))    // Write Port 80h
      {
        Store(Or(And(P80T,0xFF00),Arg1),P80T)
      }
      If(LEqual(Arg0,1))    // Write Port 81h
      {
        Store(Or(And(P80T,0x00FF),ShiftLeft(Arg1,8)),P80T)
      }
      Store(P80T,P80B)
  }
  
  //HWM IO base 
  OperationRegion(HWMP, SystemIO, 0xA20, 7)                                          
  Field(HWMP, ByteAcc, NoLock,Preserve)
  {
      Offset(0x05),
      HWMI, 8,            
      HWMD, 8             
  }

  OperationRegion(TPMP, SystemIO, 0xB2, 1)
  Field(TPMP, ByteAcc, NoLock, Preserve) 
  {
      SMIL, 8,
  }
  
  Method(_Q86)
  {
  
      D8XH(0, 0x86)
      D8XH(1, 0x86)
      
      Notify (\_SB.LBAI,0x81)

  }
  
  Method(_Q57)
  {   
        D8XH(0, 0x57)
        D8XH(1, 0x57)
  
        Notify (\_SB.IETM, 0xA0)
        Store(0, CYCE)
        Store(0, FANF)
        While (LLess (CYCE, 5))
        {
            Store (\_SB.IETM.IOKV, Local4)
            
            //500PRM = 1.35*10^6/(2*DATA) => DATA > 1350 = 0x546 report fan-fail
            Store (0x18, HWMI)
            Store (HWMD, Local2)
            
            Store (0x0D, HWMI)
            Store (HWMD, Local3)
            If (LAnd(LEqual (Local2, 0xff),LEqual (Local3, 0xff)))
            {
            
                D8XH(0, 0x58)
                D8XH(1, 0x58)
                Store (1, \FANF)
                //-Store(ASL_SetFanFailSwSmi, SMIL)
            }Elseif(LGreater (Local2, 0x5))
            {
            
                D8XH(0, 0x59)
                D8XH(1, 0x59)
                Store (1, \FANF)
                //-Store(ASL_SetFanFailSwSmi, SMIL)
            }Elseif(LAnd(LEqual (Local2, 0x5),LGreaterEqual(Local3, 0x46))) // Fan speed < 500 rpm (0x18/0x0D > 0x0546)
            {
                       
                D8XH(0, 0x60)
                D8XH(1, 0x60)
                Store (1, \FANF)
                //-Store(ASL_SetFanFailSwSmi, SMIL)
            }
            Elseif(LAnd(LEqual (Local2, 0x5),LLess(Local3, 0x46)))         // Fan speed >= 500 rpm (0x18/0x0D <= 0x0546)
            {
            
                D8XH(0, 0x61)
                D8XH(1, 0x61)
                Store (0, \FANF)  
            }
            
            If (LNotEqual (\FANF, ODV1))
            {           
                D8XH(0, 0x66)
                D8XH(1, 0x66)
                //-Store(ASL_SetFanFailSwSmi, SMIL)       
                Store (\FANF, ODV1)                  
            }           

            If (LNotEqual (Local4, 0xff))  //if get IMOK
            {
                If (LEqual (\FANF, 0))  //if get IMOK
                {
                    Break
                }
            }
            Else{
                D8XH(0, 0x67)
                D8XH(1, 0x67)
                Store (\FANF, ODV1)            
            }
            
            Sleep(50)
            Increment (CYCE)
        }
        
        If (LNotEqual (Local4, 0xff))  //if get IMOK
        {
            //Host must write 0 to clear FS_CHK_STS in time.
            //\_SB.IETM.SECS (0x0F, 0x36, 0)            

            //restore ff to IMOK            
            Store (0xff, \_SB.IETM.IOKV) 
            //Store(0x4F, IO66)
            \_SB.IETM.GECS (0x4F, 0xff)
        }
        Else{
            Store (0x1, ODV1)
        }
//EIP581809 >>>        
  	If (LNotEqual (DPDS, PDPS))  //if DPTF fail
        { 
  	    Store(DPDS, PDPS)
            Store(ASL_SetDptfFailSwSmi, SMIL)
        } 
//EIP581809 <<<
        Notify(\_SB.IETM, 0x88)
  }
  
  Method(_Q4E)
  {
  
      D8XH(0, 0x4E)
      D8XH(1, 0x4E)
      
      //Store(0x4E, IO66)
      \_SB.IETM.GECS (0x4E, 0xff)
  }
  
}
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+
//
// EC support code
//
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
#if 0
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+
Scope(\_SB.PC00.LPCB.H_EC) // Open scope to Embedded Controller
{
  //
  // Create a Mutex for PATx methods to prevent Sx resume race condition problems asscociated with EC commands.
  //
  Mutex(PATM, 0)

  // _QF1 (Query - Embedded Controller Query F1)
  //
  // Handler for EC generated SCI number F1.
  //
  // Arguments: (0)
  //   None
  // Return Value:
  //   None
  //
  Method(_QF1)
  { // Thermal sensor threshold crossing event handler
    Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSSR)), Local0)
    While(Local0) // Ensure that events occuring during execution
    {             // of this handler are not dropped
      \_SB.PC00.LPCB.H_EC.ECWT(0, RefOf(\_SB.PC00.LPCB.H_EC.TSSR)) // clear all status bits
      If(And(Local0, 0x10))
      { // BIT4: Sensor 5 Threshold Crossed
        //-Notify(\_SB.PC00.LPCB.H_EC.SEN5, 0x90)
      }
      If(And(Local0, 0x8))
      { // BIT3: Sensor 4 Threshold Crossed
        //-Notify(\_SB.PC00.LPCB.H_EC.SEN4, 0x90)
      }
      If(And(Local0, 0x4))
      { // BIT2: Sensor 3 Threshold Crossed
        //-Notify(\_SB.PC00.LPCB.H_EC.SEN3, 0x90)
      }
      If(And(Local0, 0x2))
      { // BIT1: Sensor 2 Threshold Crossed
        //-Notify(\_SB.PC00.LPCB.H_EC.SEN2, 0x90)
      }
      If(And(Local0, 0x1))
      { // BIT0: Sensor 1 (Dgpu) Threshold Crossed
        //-Notify(\_SB.PC00.LPCB.H_EC.DGPU, 0x90)
      }
      Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSSR)), Local0)
    }
  }

} // End \_SB.PC00.LPCB.H_EC Scope
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
#endif
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+
//AMI_OVERRIDE_START >>> For OEM Include ASL use ELINK
Include("DptfIncludeFile.asl")
//
// DPTF Helper functions.
//
//  Include("HelperFunctions.asl")


//
// Processor participant.
//
//  Include("B0d4Participant.asl")
//  Include("B0d4CtdpPolicy.asl")

//
// Fan participant.
//
//  Include("TFN1Participant.asl")

//  Include("TFN2Participant.asl")
//  Include("TFN3Participant.asl")

//
// Participants using device sensors.
//
//  Include("ChrgParticipant.asl")
//  Include("TPwrParticipant.asl")

  //
  // PCH FIVR Participant
  //
//  Include("PchpParticipant.asl")

//
// Participants using battery.
//
//  Include("BatteryParticipant.asl")

//
// Participants using motherboard sensors.
//
//  Include("Sen2Participant.asl")
//  Include("Sen3Participant.asl")
//  Include("Sen4Participant.asl")
//  Include("Sen5Participant.asl")
//  Include("dGpuSensor.asl")

//
// Policy support files
//
//  Include("Trt.asl")
//  Include("Psvt.asl")
//  Include("Art.asl")
//  Include("Dppm.asl")

//
// DPTF Trigger Event function.
//
//  Include("DptfTriggerEvent.asl")
//AMI_OVERRIDE_END <<< For OEM Include ASL use ELINK  

Scope(\_SB.IETM)
{
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
  Name (IOKV, 0xff)
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+
  // GDDV (Get Dptf Data Vault)
  //
  // The data vault can contain APCT, APAT, and PSVT tables.
  //
  //  Arguments: (0)
  //    None
  //  Return Value:
  //    A package containing the data vault
  //
  Method(GDDV,0,Serialized,0,PkgObj)
  {
  
//EIP698784 [USI][Lenovo-AIO][M90a-2] Update DPTF table only for M838z2 >>>  
#if ASL_Project_Type == 1 //For M838z-2
        And (\_SB.CPID, 0xFFFFFFF0, Local0)
          
        If (LAnd ((LEqual (Local0, 0x000A0650)), (LNotEqual (\_SB.CPID, 0x000A0652)))) //CML CPU
        { 
            Return(Package()
            {
                Buffer()
                {
                    Include("BiosDataVaultFileM838z2Cml.asl") // empty data vault for documentation purposes
                }
            }) 
        }
#endif    
//EIP698784 [USI][Lenovo-AIO][M90a-2] Update DPTF table only for M838z2 <<<

//EIP578713 >>>
        If (LEqual(GUMA, 1))    //Graphic card - UMA
        {
            Return(Package()
            {
                Buffer()
                {
//AMI_OVERRIDE_START >>> For OEM Include ASL use ELINK.
                    Include("BiosDataVaultFileUma.asl") // empty data vault for documentation purposes
//AMI_OVERRIDE_END <<< For OEM Include ASL use ELINK.
                }
            })  
        }
        Else                    //Graphic card - Discrete
        {
            Return(Package()
            {
                Buffer()
                {
                    Include("BiosDataVaultFileDis.asl") // empty data vault for documentation purposes
                }
            })  
        }
  }
//EIP578713 <<<

  // IMOK
  //
  // IMOK to test if DPTF is OK and alive.
  //
  // Arguments: (1)
  //   Arg0 - integer
  //  Return Value: (0)
  //    An Integer containing the status of IMOK
  //
  Method(IMOK,1,,,IntObj)
  {
    //It is mainly a stub placeholder
    //OEMs can implement it in a way they choose
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+    
    Store (Arg0, IOKV)
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+    
    Return (Arg0)
  }

} // End Scope(\_SB.IETM)


} // End SSDT
