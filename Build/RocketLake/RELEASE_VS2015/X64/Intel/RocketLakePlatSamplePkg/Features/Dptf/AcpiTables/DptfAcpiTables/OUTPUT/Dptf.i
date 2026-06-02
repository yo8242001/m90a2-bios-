#undef MIN
#undef MAX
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
/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017-2019 Intel Corporation.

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

Scope(\_SB.IETM)
{
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function >+
    //HWM IO base
    OperationRegion(PMCA, SystemIO, 0x60, 10)
    Field(PMCA, ByteAcc, NoLock, Preserve) {
    Offset(0x02),
         IO62, 8,
    Offset(0x06),
         IO66, 8,
    }

    Method(WCMF, 0){
        Store(30,Local0)
        While(Local0)
        { //Wait IBF free
            Decrement(Local0)
            If(LEqual(And(IO66,0x08), 0))
            {
                Break
            }
            Sleep(1)
        }
    }

    Method(WIBF, 0){
        Store(3000,Local0)
        While(Local0)
        { //Wait IBF free
            Decrement(Local0)
            If(LEqual(And(IO66,0x02), 0))
            {
                Break
            }
            Stall(1)
        }
    }
    
    Method(WOBF, 0){
        Store(3000,Local0)
        While(Local0)
        { //Wait IBF free
            Decrement(Local0)
            If(LEqual(And(IO66,0x01), 0))
            {
                Break
            }
            Stall(1)
        }
    }
            
    Mutex(MECS, 0)  //Mutex for get/set EC data 
            
    //GECS: Get the ec space value
    //input: Arg0 - page number
    //       Arg1 - reg offset
    //output:  the value of the offset
    Method (GECS, 2) {
      WIBF()
      Acquire(MECS, 0xFFFF)
      Store(Arg0, IO66)
      Sleep(10)
      WCMF()
      If(LNotEqual(Arg1,0xff))
      {
          Store(Arg1, IO62)
          Sleep(10)
          WOBF()
          Store(IO62, Local0)     
      }
      Release(MECS)
      Return(Local0)
    }
//EIP567024 [USI][Lenovo-AIO][M90a-2]Implement OEM variable for DTT function <+
    // KTOC (Kelvin to Celsius)
    //
    // This control method converts from 10ths of degree Kelvin to Celsius.
    //
    // Arguments: (1)
    //   Arg0 - Temperature in 10ths of degree Kelvin
    // Return Value:
    //   Temperature in Celsius
    //
    Method(KTOC,1,Serialized)
    {
      If(LGreater(Arg0,2732)) // make sure we have a temperature above zero Celcius
      {
        Return(Divide(Subtract(Arg0, 2732), 10))
      } Else {
        Return(0) // negative temperatures Celcius are changed to 0 degrees Celcius
      }
    }

    // CTOK (Celsius to Kelvin)
    //
    // This control method converts from Celsius to 10ths of degree Kelvin.
    //
    // Arguments: (1)
    //   Arg0 - Temperature in Celsius
    // Return Value:
    //   Temperature in 10ths of degree Kelvin
    //
    Method(CTOK,1,Serialized)
    {
      Return(Add(Multiply(Arg0,10),2732))
    }

    // C10K (Celsius to Kelvin)
    //
    // This control method converts from 10ths of degree Celsius (16 bit signed) to 10ths of degree Kelvin.
    // This method works only for temperatures upto absolute 0 Kelvin.
    //
    // Arguments: (1)
    //   Arg0 - Temperature in 10ths of degree Celsius (16 bit signed value)
    // Return Value:
    //   Temperature in 10ths of degree Kelvin
    //
    Method(C10K,1,Serialized)
    {
      Name(TMP1, Buffer(16) {0})
      CreateByteField(TMP1, 0x00, TMPL)
      CreateByteField(TMP1, 0x01, TMPH)

      Add(Arg0, 2732, Local0)
      Store(And(Local0,0xFF),TMPL)
      Store(ShiftRight(And(Local0,0xFF00),0x8),TMPH)

      ToInteger(TMP1, Local1)
      Return(Local1)

    }

    // K10C (Kelvin to Celsius)
    //
    // This control method converts from 10ths of degree Kelvin to 10ths of degree Celsius (16 bit signed).
    // This method works only for temperatures upto 0 degree celsius. Temperatures below 0 deg celsius are changed to 0 deg C.
    //
    // Arguments: (1)
    //   Arg0 - Temperature in 10ths of degree Kelvin
    // Return Value:
    //   Temperature in 10ths of degree Celsius (16 bit signed value)
    //
    Method(K10C,1,Serialized)
    {
      If(LGreater(Arg0,2732)) // make sure we have a temperature above zero Celcius
      {
        Return(Subtract(Arg0, 2732))
      } Else {
        Return(0) // negative temperatures Celcius are changed to 0 degrees Celcius
      }

    }
}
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
External (\_SB.PC00.LPCB.H_EC.UVTH, FieldUnitObj)

Scope(\_SB.PC00.TCPU) // SA Thermal Device
{
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\SADE,1)){
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    //
    // Define an OpRegion for the Intel(R) Dynamic Tuning Technology MSR's accessed via MCHBAR+0x5000
    //
    OperationRegion (MBAR, SystemMemory, Add(ShiftLeft(\_SB.PC00.MC.MHBR,15),0x5000), 0x1000)
      Field (MBAR, ByteAcc, NoLock, Preserve)
      {
        Offset (0x930), // PACKAGE_POWER_SKU (MCHBAR+0x5930)
        PTDP, 15,       // TDP Package Power [14:0]
        ,      1,       // reserved [15]
        PMIN, 15,       // Minimal Package Power [30:16]
        ,      1,       // Reserved [31]
        PMAX, 15,       // Maximal Package Power [46:32]
        ,      1,       // Reserved [47]
        TMAX,  7,       // Maximal Time Window [54:48]
        Offset (0x938), // PACKAGE_POWER_SKU_UNIT (MCHBAR+0x5938)
        PWRU,  4,       // Power Units [3:0]
        ,      4,       // Reserved [7:4]
        EGYU,  5,       // Energy Units [12:8]
        ,      3,       // Reserved [15:13]
        TIMU,  4,       // Time Units [19:16]
        Offset (0x958), // PLATFORM_INFO (MCHBAR+0x5958)
            , 32,       // [31:0]
        LPMS,  1,       // LPM Support [32]
        CTNL,  2,       // CONFIG_TDP_NUM_LEVELS [34:33]
        Offset(0x978),
        PCTP,  8,       // Package Temperature.(MCHBAR+ 0x5978)
        Offset (0x998), // RP_STATE_CAP_0_0_0_MCHBAR_PCU (MCHBAR+0x5998)
        RP0C,  8,       // [7:0] RP0_CAP,  These fields indicate the maximum RPx base frequency capability for the Integrated GFX Engine (GT).
        RP1C,  8,       // [15:8] RP1_CAP,  Values are in units of 100 MHz.
        RPNC,  8,       // [23:16] RPN_CAP
        Offset (0xF3C), // CONFIG_TDP_NOMINAL (MCHBAR+0x5F3C)
        TRAT,  8,       // TDP Ratio [7:0]
        Offset (0xF40), // CONFIG_TDP_LEVEL1 (MCHBAR+0x5F40)
        PTD1, 15,       // Package TDP [14:0]
        ,      1,       // reserved [15]
        TRA1,  8,       // TDP Ratio [23:16]
        ,      8,       // reserved [31:24]
        PMX1, 15,       // Package MAX Power [46:32]
        ,      1,       // reserved [47]
        PMN1, 15,       // Package MIN Power [62:48]
        Offset (0xF48), // CONFIG_TDP_LEVEL2 (MCHBAR+0x5F48)
        PTD2, 15,       // Package TDP [14:0]
        ,      1,       // reserved [15]
        TRA2,  8,       // TDP Ratio [23:16]
        ,      8,       // reserved [31:24]
        PMX2, 15,       // Package MAX Power [46:32]
        ,      1,       // reserved [47]
        PMN2, 15,       // Package MIN Power [62:48]
        Offset (0xF50), // CONFIG_TDP_CONTROL (MCHBAR+0x5F50)
        CTCL,  2,       // TDP Level [1:0]
        ,     29,       // reserved [30:2]
        CLCK,  1,       // Config TDP Lock [31]
        Offset (0xF54), // TURBO_ACTIVATION_RATIO (MCHBAR+0x5F54)
        MNTR,  8,       // Max Non Turbo Ratio [7:0]
      }

    Name(XPCC,0) // semaphore to record when PPCC gets called for the first time

    // PPCC (Participant Power Control Capabilities)
    //
    // The PPCC object evaluates to a package of packages that indicates to Intel(R) Dynamic Tuning Technology processor
    // participant the power control capabilities.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   PPCC package of packages
    //
    Method(PPCC,0,Serialized,,PkgObj)
    {
      If(LAnd(LEqual(XPCC,0),CondRefOf(\_SB.CBMI))){
        Switch(ToInteger(\_SB.CBMI)){ // use the boot index from PPM to choose the PL for PPCC
          case(0){
            If(LAnd(LGreaterEqual(\_SB.CLVL,1),LLessEqual(\_SB.CLVL,3))){
              CPL0() // copy PL0 values to PPCC
              Store(1,XPCC)
            }
          }
          case(1){
            If(LOr(LEqual(\_SB.CLVL,2),LEqual(\_SB.CLVL,3))){
              CPL1() // copy PL1 values to PPCC
              Store(1,XPCC)
            }
          }
          case(2){
            If(LEqual(\_SB.CLVL,3)){
              CPL2() // copy PL2 values to PPCC
              Store(1,XPCC)
            }
          }
        }
      }
      Return(NPCC)
    }

    // PPCC (Participant Power Control Capabilities)
    //
    // The PPCC object evaluates to a package of packages that indicates to Intel(R) Dynamic Tuning Technology processor
    // participant the power control capabilities.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   PPCC package of packages
    //
    // PPCC will be initialized by the _INI method with power on default values from the PPM code.
    //
    Name (NPCC, Package()
    {                          // Field Name : Field Type
      2,                       // Revision : DWordConst

      Package ()               // Power Limit 1
      {
        0,                     // PowerLimitIndex : DWordConst = 0
        35000,                 // PowerLimitMinimum : DWordConst
        45000,                 // PowerLimitMaximum : DWordConst
        28000,                 // TimeWindowMinimum : DWordConst
        32000,                 // TimeWindowMaximum : DWordConst
        1000                   // StepSize : DWordConst
      },
      Package ()               // Power Limit 2
      {
        1,                     // PowerLimitIndex : DWordConst = 1
        56250,                 // PowerLimitMinimum : DWordConst
        56250,                 // PowerLimitMaximum : DWordConst
        0,                     // TimeWindowMinimum : DWordConst
        0,                     // TimeWindowMaximum : DWordConst
        1000                   // StepSize : DWordConst
      }
    }) // End of PPCC object

    // CPNU (Convert Power Number from MMIO register to correct Units)
    //
    // Arguments: (1)
    //   Arg0 = Number to be converted
    //   Arg1 = Units desired
    //     0 = Watts
    //     1 = MilliWatts
    // Return Value:
    //   Converted integer
    //
    Method(CPNU,2,Serialized,,IntObj)
    {
      Name(CNVT,0) // converted number
      Name(PPUU,0) // units
      Name(RMDR,0) // remainder

      if (LEqual(PWRU,0)) {  // use PACKAGE_POWER_SKU_UNIT - Power Units[3:0]
        Store(1,PPUU)
      } else {
        ShiftLeft(Decrement(PWRU),2,PPUU) // get units
      }
      Divide(Arg0,PPUU,RMDR,CNVT) // convert Arg0 to Watts

      if(LEqual(Arg1,0)){
        Return(CNVT)              // return in watts
      } else {
        Multiply(CNVT,1000,CNVT)  // convert to milliwatts
        Multiply(RMDR,1000,RMDR)  // convert remainder to a useful integer
        Divide(RMDR,PPUU,,RMDR)   // convert remainder to watts
        Add(CNVT,RMDR,CNVT)       // add the integer part and the fraction part together
        Return(CNVT)              // return in milliwatts
      }
    }

    // CPL0 (Copy PL0 power limits to PPCC)
    //
    // Arguments:
    //   None
    // Return Value:
    //   None
    //
    Method(CPL0,0)
    {
      Store (2,Index(\_SB.PC00.TCPU.NPCC,0))                                         // Revision
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),0))                       // PowerLimitIndex
      Store (125,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),1))                     // PowerLimitMinimum
      Store (CPNU(\_SB.PL10,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),2))       // PowerLimitMaximum
      Multiply (\_SB.PLW0,1000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),3))       // TimeWindowMinimum
      Add (Multiply(\_SB.PLW0,1000),4000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),4))// TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),5))                    // StepSize
      Store (1,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),0))                       // PowerLimitIndex
      Store (CPNU(\_SB.PL20,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),1))       // PowerLimitMinimum
      Store (CPNU(\_SB.PL20,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),2))       // PowerLimitMaximum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),3))                       // TimeWindowMinimum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),4))                       // TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),5))                    // StepSize
    }

    // CPL1 (Copy PL1 power limits to PPCC)
    //
    // Arguments:
    //   None
    // Return Value:
    //   None
    //
    Method(CPL1,0)
    {
      Store (2,Index(\_SB.PC00.TCPU.NPCC,0))                                         // Revision
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),0))                       // PowerLimitIndex
      Store (125,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),1))                     // PowerLimitMinimum
      Store (CPNU(\_SB.PL11,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),2))       // PowerLimitMaximum
      Multiply (\_SB.PLW1,1000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),3))       // TimeWindowMinimum
      Add (Multiply(\_SB.PLW1,1000),4000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),4))// TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),5))                    // StepSize
      Store (1,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),0))                       // PowerLimitIndex
      Store (CPNU(\_SB.PL21,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),1))       // PowerLimitMinimum
      Store (CPNU(\_SB.PL21,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),2))       // PowerLimitMaximum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),3))                       // TimeWindowMinimum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),4))                       // TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),5))                    // StepSize
    }

    // CPL2 (Copy PL2 power limits to PPCC)
    //
    // Arguments:
    //   None
    // Return Value:
    //   None
    //
    Method(CPL2,0)
    {
      Store (2,Index(\_SB.PC00.TCPU.NPCC,0))                                         // Revision
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),0))                       // PowerLimitIndex
      Store (125,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),1))                     // PowerLimitMinimum
      Store (CPNU(\_SB.PL12,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),2))       // PowerLimitMaximum
      Multiply (\_SB.PLW2,1000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),3))       // TimeWindowMinimum
      Add (Multiply(\_SB.PLW2,1000),4000,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),4))// TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,1)),5))                    // StepSize
      Store (1,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),0))                       // PowerLimitIndex
      Store (CPNU(\_SB.PL22,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),1))       // PowerLimitMinimum
      Store (CPNU(\_SB.PL22,1),Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),2))       // PowerLimitMaximum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),3))                       // TimeWindowMinimum
      Store (0,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),4))                       // TimeWindowMaximum
      Store (PPSZ,Index(DerefOf(Index(\_SB.PC00.TCPU.NPCC,2)),5))                    // StepSize
    }

    Name (LSTM,0)            // Last temperature reported

    // _PPC (Performance Present Capabilities)
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the range of states supported
    //   0 - States 0 through nth state are available (all states available)
    //   1 - States 1 through nth state are available
    //   2 - States 2 through nth state are available
    //   ...
    //   n - State n is available only
    //
    Name(_PPC,0)

    // SPPC (Set Participant Performance Capability)
    //
    // SPPC is a control method object that takes one integer parameter that will indicate the maximum allowable
    // P-State for OSPM to use at any given time.
    //
    // Arguments: (1)
    //   Arg0 - integer
    // Return Value:
    //   None
    //
    Method(SPPC,1,Serialized)
    {
      If (CondRefOf(\_SB.CPPC)){
        Store(Arg0, \_SB.CPPC) // Note: \_SB.CPPC must be an Integer not a Method
      }
      Switch(ToInteger(\TCNT)){
        Case(16){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
          Notify(\_SB.PR07, 0x80)  // Tell PR07 driver to re-eval _PPC
          Notify(\_SB.PR08, 0x80)  // Tell PR08 driver to re-eval _PPC
          Notify(\_SB.PR09, 0x80)  // Tell PR09 driver to re-eval _PPC
          Notify(\_SB.PR10, 0x80)  // Tell PR10 driver to re-eval _PPC
          Notify(\_SB.PR11, 0x80)  // Tell PR11 driver to re-eval _PPC
          Notify(\_SB.PR12, 0x80)  // Tell PR12 driver to re-eval _PPC
          Notify(\_SB.PR13, 0x80)  // Tell PR13 driver to re-eval _PPC
          Notify(\_SB.PR14, 0x80)  // Tell PR14 driver to re-eval _PPC
          Notify(\_SB.PR15, 0x80)  // Tell PR15 driver to re-eval _PPC
        }
        Case(14){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
          Notify(\_SB.PR07, 0x80)  // Tell PR07 driver to re-eval _PPC
          Notify(\_SB.PR08, 0x80)  // Tell PR08 driver to re-eval _PPC
          Notify(\_SB.PR09, 0x80)  // Tell PR09 driver to re-eval _PPC
          Notify(\_SB.PR10, 0x80)  // Tell PR10 driver to re-eval _PPC
          Notify(\_SB.PR11, 0x80)  // Tell PR11 driver to re-eval _PPC
          Notify(\_SB.PR12, 0x80)  // Tell PR12 driver to re-eval _PPC
          Notify(\_SB.PR13, 0x80)  // Tell PR13 driver to re-eval _PPC
        }
        Case(12){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
          Notify(\_SB.PR07, 0x80)  // Tell PR07 driver to re-eval _PPC
          Notify(\_SB.PR08, 0x80)  // Tell PR08 driver to re-eval _PPC
          Notify(\_SB.PR09, 0x80)  // Tell PR09 driver to re-eval _PPC
          Notify(\_SB.PR10, 0x80)  // Tell PR10 driver to re-eval _PPC
          Notify(\_SB.PR11, 0x80)  // Tell PR11 driver to re-eval _PPC
        }
        Case(10){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
          Notify(\_SB.PR07, 0x80)  // Tell PR07 driver to re-eval _PPC
          Notify(\_SB.PR08, 0x80)  // Tell PR08 driver to re-eval _PPC
          Notify(\_SB.PR09, 0x80)  // Tell PR09 driver to re-eval _PPC
        }
        Case(8){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
          Notify(\_SB.PR07, 0x80)  // Tell PR07 driver to re-eval _PPC
        }
        Case(7){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
          Notify(\_SB.PR06, 0x80)  // Tell PR06 driver to re-eval _PPC
        }
        Case(6){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
          Notify(\_SB.PR05, 0x80)  // Tell PR05 driver to re-eval _PPC
        }
        Case(5){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
          Notify(\_SB.PR04, 0x80)  // Tell PR04 driver to re-eval _PPC
        }
        Case(4){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
          Notify(\_SB.PR03, 0x80)  // Tell PR03 driver to re-eval _PPC
        }
        Case(3){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
          Notify(\_SB.PR02, 0x80)  // Tell PR02 driver to re-eval _PPC
        }
        Case(2){
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
          Notify(\_SB.PR01, 0x80)  // Tell PR01 driver to re-eval _PPC
        }
        Default{
          Notify(\_SB.PR00, 0x80)  // Tell PR00 driver to re-eval _PPC
        }
      }
    }

    // SPUR (Set _PUR)
    //
    // This object takes an integer as argument that indicates the number of Logical processors that
    // must be idled by the OSPM. This object's implementation must modify the NumProcessors field
    // of the _PUR object implemented in the processor aggregator object definition and also must
    // notify the processor aggregator object with code 0x80 to allow the OSPM to re-evaluate _PUR.
    //
    // Arguments: (1)
    //   number of Logical processors that that must be idled by the OSPM
    // Return Value:
    //   None
    //
    Method(SPUR,1,,,IntObj)
    {
      If(LLessEqual(Arg0,\TCNT)){ // bounds check the argument
        If(LEqual(\_SB.PAGD._STA, 0x0F)){ // check if _PUR is enabled
          Store(Arg0, Index(\_SB.PAGD._PUR, 1))
          Notify (\_SB.PAGD, 0x80)
        }
      }
    }

    // PCCC (Participant Current Control Capabilities)
    //
    // The PCCC object evaluates to a package of packages that indicates to Intel(R) Dynamic Tuning Technology processor participant the Icc control capabilities.
    //
    // Arguments: (0)
    //   None
    //
    // Return Value:
    //   A package of packages as described below:
    //
    //    Package()
    //    {
    //      0x80000000,       // DWordConst, Revision
    //      Package ()
    //      {
    //        0x80000000,     // DWordConst, CurrentLimitMinimum in milli Amps
    //        0x80000000,     // DWordConst, CurrentLimitMaximum in milli Amps
    //      }
    //    }
    Method(PCCC,0,Serialized,,PkgObj)
    {
      Store (1,Index(PCCX,0))  // Revision
      Switch(ToInteger(CPNU(PTDP,0))){    // SKU check
        case(57){
          Store (43000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (95000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        case(47){
          Store (39000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (85000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        case(37){
          Store (29000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (55000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        case(25){
          Store (16000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (32000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        case(15){
          Store (14000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (32000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        case(11){
          Store (14000,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (25000,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
        Default{ // UNKNOWN SKU
          Store (0xFF,Index(DerefOf(Index(PCCX,1)),0))       // CurrentLimitMinimum
          Store (0xFF,Index(DerefOf(Index(PCCX,1)),1))       // CurrentLimitMaximum
        }
      } // End of Switch(PTDP)

      Return(PCCX)
    } // End of PCCC object

    // PCCX (Participant Current Control Capabilities temp structure)
    //
    // This is used to pass data from the PCCC object to the PDRT object.
    //
    Name (PCCX, Package()
    {
      0x80000000,       // DWordConst, Revision

      Package ()
      {
        0x80000000,     // DWordConst, CurrentLimitMinimum
        0x80000000      // DWordConst, CurrentLimitMaximum
      }
    }) // End of PCCC object

    // KEFF (VR efficiency Table)
    //
    // This object evaluates to a package of packages that indicates the VR efficiency factor for various processor power.
    //
    // Arguments: (0)
    //   None
    //
    // Return Value:
    //   A package of packages.
    //
    Name(KEFF, Package()
    {
      // Processor PMAX, Efficiency
      Package () {444, 0},
      Package () {463, 39},
      Package () {481, 75},
      Package () {499, 108},
      Package () {518, 139},
      Package () {536, 168},
      Package () {554, 195},
      Package () {573, 221},
      Package () {591, 244},
      Package () {609, 267},
      Package () {628, 287},
      Package () {812, 445},
      Package () {983, 551},
      Package () {1163, 621},
      Package () {1342, 673},
      Package () {1527, 710},
      Package () {1704, 742},
      Package () {1885, 767},
      Package () {2072, 785},
      Package () {2255, 802},
      Package () {6044, 897},
      Package () {11740, 924},
      Package () {17576, 926},
      Package () {23605, 919},
      Package () {29821, 909},
      Package () {36223, 898},
      Package () {42856, 886},
      Package () {49723, 873},
      Package () {56870, 858},
      Package () {64380, 842}
    })

    Name (CEUP, Package()
    {
      0x80000000,
      0x80000000,
      0x80000000,
      0x80000000,
      0x80000000,
      0x80000000
    })

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
// AMI_OVERRIDE_START >>> When setup item "_TMP1 Object" or "_TMP2 Object" is enable, the method "TMPX" change to "_TMP".
    Method(TMPX,0,Serialized)
// AMI_OVERRIDE_END <<< When setup item "_TMP1 Object" or "_TMP2 Object" is enable, the method "TMPX" change to "_TMP".
    {
      Return((\_SB.IETM.CTOK(PCTP)))
    }

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
      Notify(\_SB.PC00.TCPU, 0x91) // notify the participant of a trip point change event
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

    Name(PTYP, 0x00)

    // _PSS (Performance Supported States)
    //
    // This optional object indicates to OSPM the number of supported processor performance states that any given system can support.
    //
    // Arguments: (1)
    //   None
    // Return Value:
    //   A variable-length Package containing a list of Pstate sub-packages as described below
    //
    // Return Value Information
    //   Package {
    //   PState [0] // Package - Performance state 0
    //   ....
    //   PState [n] // Package - Performance state n
    //   }
    //
    //   Each Pstate sub-Package contains the elements described below:
    //   Package {
    //     CoreFrequency     // Integer (DWORD)
    //     Power             // Integer (DWORD)
    //     Latency           // Integer (DWORD)
    //     BusMasterLatency  // Integer (DWORD)
    //     Control           // Integer (DWORD)
    //     Status            // Integer (DWORD)
    //   }
    //
    // Stub for the Actual CPU _PSS method.
    //
    Method(_PSS,,,,PkgObj)
    {
      If(CondRefOf(\_SB.PR00._PSS))
      { // Ensure _PSS is present
        Return(\_SB.PR00._PSS())
      } Else {
        Return(Package()
          {
            Package(){0,0,0,0,0,0},
            Package(){0,0,0,0,0,0}
          }
        )
      }
    }

    // _TSS (Throttling Supported States)
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   A variable-length Package containing a list of Tstate sub-packages as described below
    //
    // Return Value Information
    //   Package {
    //   TState [0] // Package - Throttling state 0
    //   ....
    //   TState [n] // Package - Throttling state n
    //   }
    //
    //   Each Tstate sub-Package contains the elements described below:
    //   Package {
    //     Percent // Integer (DWORD)
    //     Power   // Integer (DWORD)
    //     Latency // Integer (DWORD)
    //     Control // Integer (DWORD)
    //     Status  // Integer (DWORD)
    //   }
    //
    Method(_TSS,)
    {
      If(CondRefOf(\_SB.PR00._TSS))
      { // Ensure _TSS is present
        Return(\_SB.PR00._TSS())
      } Else {
        Return(Package()
          {
            Package(){1,0,0,0,0}
          }
        )
      }
    }

    // _TPC (Throttling Present Capabilities)
    //
    // This optional object is a method that dynamically indicates to OSPM the number of throttling states currently supported by the platform.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the number of states supported:
    //   0 - states 0 .. nth state available (all states available)
    //   1 - state 1 .. nth state available
    //   2 - state 2 .. nth state available
    //   ...
    //   n - state n available only
    //
    Method(_TPC)
    {
      If(CondRefOf(\_SB.PR00._TPC))
      { // Ensure _TPC is present
        Return(\_SB.PR00._TPC)
      } Else {
        Return(0)
      }
    }

    // _PTC (Processor Throttling Control)
    //
    // _PTC is an optional object that defines a processor throttling control interface alternative to the I/O address spaced-based P_BLK throttling control register (P_CNT)
    //
    //  PF00[2] = ACPI object indicating if OSPM is capable of direct access to On Demand throttling MSR
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   A Package as described below
    //
    // Return Value Information
    //   Package {
    //     ControlRegister // Buffer (Resource Descriptor)
    //     StatusRegister // Buffer (Resource Descriptor)
    //   }
    //
    Method(_PTC,,,,PkgObj)
    {
      If(LAnd(CondRefOf(\PF00),LNotEqual(\PF00,0x80000000))) // is object present and initialized?
      {
        If(And(\PF00, 0x0004)) { // does OS support MSR interface?
          Return(Package() {
          ResourceTemplate(){Register(FFixedHW, 0, 0, 0)},
          ResourceTemplate(){Register(FFixedHW, 0, 0, 0)} }) // if OS supports MSR interface
        } Else {
          Return(Package() {
          ResourceTemplate(){Register(SystemIO, 5, 0, PCH_ACPI_PBLK)},
          ResourceTemplate(){Register(SystemIO, 5, 0, PCH_ACPI_PBLK)} }) // if OS support IO based interface
        }
      } Else {
        Return(Package() {
        ResourceTemplate(){Register(FFixedHW, 0, 0, 0)},
        ResourceTemplate(){Register(FFixedHW, 0, 0, 0)} }) // if object is not present or not initialized then return MSR interface
      }
    }

    // _TSD (T-State Dependency)
    //
    // This optional object provides T-state control cross logical processor dependency information to OSPM.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   A variable-length Package containing a list of T-state dependency Packages as described below.
    //
    // Return Value Information
    //   Package {
    //     NumEntries    // Integer
    //     Revision      // Integer (BYTE)
    //     Domain        // Integer (DWORD)
    //     CoordType     // Integer (DWORD)
    //     NumProcessors // Integer (DWORD)
    //   }
    //
    Method(_TSD,)
    {
      If(CondRefOf(\_SB.PR00._TSD))
      { // Ensure _TSD is present
        Return(\_SB.PR00._TSD())
      } Else {
        Return(Package()
          {
            Package(){5,0,0,0xFC,0}
          }
        )
      }
    }

    // _TDL (T-state Depth Limit)
    //
    // This optional object evaluates to the _TSS entry number of the lowest power throttling state that OSPM may use.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the Throttling Depth Limit _TSS entry number:
    //   0 - throttling disabled.
    //   1 - state 1 is the lowest power T-state available.
    //   2 - state 2 is the lowest power T-state available.
    //   ...
    //   n - state n is the lowest power T-state available.
    //
    Method(_TDL)
    {
      If(LAnd(CondRefOf(\_SB.PR00._TSS),CondRefOf(\_SB.CFGD)))
      { // Ensure _TSS is present
        If(And(\_SB.CFGD, PPM_TSTATE_FINE_GRAINED))
        {
          Return(Subtract(SizeOf(\_SB.PR00.TSMF),1))
        } Else {
          Return(Subtract(SizeOf(\_SB.PR00.TSMC),1))
        }
      } Else {
        Return(0)
      }
    }

    // _PDL (P-state Depth Limit)
    //
    // This optional object evaluates to the _PSS entry number of the lowest performance P-state
    // that OSPM may use when performing passive thermal control.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the P-state Depth Limit _PSS entry number:
    //   Integer containing the P-state Depth Limit _PSS entry number:
    //   0 - P0 is the only P-state available for OSPM use
    //   1 - state 1 is the lowest power P-state available
    //   2 - state 2 is the lowest power P-state available
    //   ...
    //   n - state n is the lowest power P-state available
    //
    Method(_PDL)
    {
      If(CondRefOf(\_SB.PR00._PSS))
      { // Ensure _PSS is present
        //
        // \_SB.OSCP[10] = Platform-Wide OS Capable for no limit 16 P-states
        //
        If(And(\_SB.OSCP, 0x0400))
        {
          Return(Subtract(SizeOf(\_SB.PR00.TPSS),1))
        } Else {
          Return(Subtract(SizeOf(\_SB.PR00.LPSS),1))
        }
      } Else {
        Return(0)
      }
    }

    // Default values for Tjmax.
    Name (TJMX,110)  // Tjmax to calculate ACx trip point

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      // OxMs can change this to a non-zero value if the polling is desired
      Return(0)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary
    // x is a value between 0 and 9 that designates multiple active cooling levels of the thermal zone.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC0,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(TJMX),Local1) // Tjmax
      Subtract(Local1, 10, Local1)       // AC0 = Tjmax-10

      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This optional object, if present under a thermal zone, returns the
    //  temperature trip point at which OSPM must start or stop Active cooling,
    //  where x is a value between 0 and 9 that designates multiple active cooling levels of the thermal zone.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC1,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(TJMX),Local1) // Tjmax
      Subtract(Local1, 30, Local1)       // AC1 = AC0-20 or  Tjmax-30

      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    Method(_AC2,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(TJMX),Local1) // Tjmax
      Subtract(Local1, 40, Local1)       // AC2 = AC0-30 or  Tjmax-40

      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    Method(_AC3,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(TJMX),Local1) // Tjmax
      Subtract(Local1, 55, Local1)       // AC3 = AC0-45 or  Tjmax-55

      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    Method(_AC4,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(TJMX),Local1) // Tjmax
      Subtract(Local1, 70, Local1)       // AC4 = AC0-60 or  Tjmax-70

      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(TJMX)) // passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(TJMX))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(TJMX))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(TJMX))
    }

    // UVTH (Under Voltage Threshold.)
    // UVTH is a command which BIOS sends to EC. [15:0]
    //
    // Arguments: (1)
    //   Arg0 should be sent by Intel(R) Dynamic Tuning Technology driver in response to power delivery capability changes. The unit is 1mV.
    // Return Value:
    //   None
    //
    Method(UVTH,1,Serialized)
    {
      If (LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
      {
        Store (Arg0, Local0)
        \_SB.PC00.LPCB.H_EC.ECWT (Arg0, RefOf(\_SB.PC00.LPCB.H_EC.UVTH)) // power delivery capability changed
        \_SB.PC00.LPCB.H_EC.ECMD (0x17)
      }
    }

}// End Scope(\_SB.PC00.TCPU)

/** @file
  Intel ACPI Reference Code for Intel Configurable TDP

@copyright
  INTEL CONFIDENTIAL
  Copyright 1999 - 2018 Intel Corporation.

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

Scope(\_SB.IETM)
{
   Name (CTSP, Package ()
    {
    //
    // ConfigTDP Policy
    //
      ToUUID("E145970A-E4C1-4d73-900E-C9C5A69DD067")
    })
}

Scope(\_SB.PC00.TCPU)
{
    // TDPL (Thermal Design Power List)
    //
    // Returns the list of all supported Configurable TDP points available for the participant device.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   Package () // Zeroth TDP State
    //   {
    //     TDPPower, // DWordConst
    //     Frequency, // DWordConst
    //     TDPControl, // DWordConst
    //     FrequencyControl, // DWordConst
    //     Reserved1, // DWordConst
    //   },
    //     .
    //     .
    //     .
    //   Package () // Last TDP State
    //   {
    //     TDPPower, // DWordConst
    //     Frequency, // DWordConst
    //     TDPControl, // DWordConst
    //     FrequencyControl, // DWordConst
    //     Reserved1, // DWordConst
    //   }
    //
    Method(TDPL,0,Serialized,,PkgObj)
    {
        Name(AAAA,0) // PACKAGE_POWER_SKU
        Name(BBBB,0) // CONFIG_TDP_LEVEL1
        Name(CCCC,0) // CONFIG_TDP_LEVEL2

        Store(CTNL, Local0)  // CONFIG_TDP_NUM_LEVELS
        If(LOr(LEqual(Local0,1),LEqual(Local0,2))){ // check for CTDP support
          Store(\_SB.CLVL,Local0)  // use PPM supplied value for CTDP level
        }
        Else{
          Return(Package (){0}) // no CTDP support
        }

        If(LEqual(CLCK,1)){  // check the CONFIG_TDP_LOCK bit
          Store(1,Local0)
        }

        Store(CPNU(\_SB.PL10,1),AAAA)  // convert Custom 0 Power Limit1 to milliwatts
        Store(CPNU(\_SB.PL11,1),BBBB)  // convert Custom 1 Power Limit1 to milliwatts
        Store(CPNU(\_SB.PL12,1),CCCC)  // convert Custom 2 Power Limit1 to milliwatts

        //
        // Define a package of packages that contain 5 DWords.
        //
        Name (TMP1, Package (1){
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000}
        })
        Name (TMP2, Package (2){
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000},
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000}
        })
        Name (TMP3, Package (3){
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000},
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000},
            Package (){0x80000000,0x80000000,0x80000000,0x80000000,0x80000000}
        })

        //
        // if 3 TDP's, use PL0, PL1 and PL2 values
        //
        If(LEqual(Local0,3)){
          If (LGreater(AAAA,BBBB)){
            If (LGreater(AAAA,CCCC)){
              If (LGreater(BBBB,CCCC)){
                // abc
                Store(0,Local3)
                Store(0,LEV0)
                Store(1,Local4)
                Store(1,LEV1)
                Store(2,Local5)
                Store(2,LEV2)
                }Else{
                // acb
                Store(0,Local3)
                Store(0,LEV0)
                Store(1,Local5)
                Store(2,LEV1)
                Store(2,Local4)
                Store(1,LEV2)
              }
            }Else{
              // cab
              Store(0,Local5)
              Store(2,LEV0)
              Store(1,Local3)
              Store(0,LEV1)
              Store(2,Local4)
              Store(1,LEV2)
            }
          }Else{  // b > a here
            If(LGreater(BBBB,CCCC)){
              If(LGreater(AAAA,CCCC)){
                // bac
                Store(0,Local4)
                Store(1,LEV0)
                Store(1,Local3)
                Store(0,LEV1)
                Store(2,Local5)
                Store(2,LEV2)
              }Else{
                // bca
                Store(0,Local4)
                Store(1,LEV0)
                Store(1,Local5)
                Store(2,LEV1)
                Store(2,Local3)
                Store(0,LEV2)
              }
            }Else{
              // cba
              Store(0,Local5)
              Store(2,LEV0)
              Store(1,Local4)
              Store(1,LEV1)
              Store(2,Local3)
              Store(0,LEV2)
            }
          }

          // copy for PL0
          Store(Add(\_SB.TAR0,1),Local1)
          Multiply(Local1,100,Local2)
          Store(AAAA,Index(DeRefOf(Index(TMP3, Local3)),0))
          Store(Local2,Index(DeRefOf(Index(TMP3, Local3)),1))
          Store(\_SB.CTC0,Index(DeRefOf(Index(TMP3, Local3)),2))
          Store(Local1,Index(DeRefOf(Index(TMP3, Local3)),3))
          Store(0,Index(DeRefOf(Index(TMP3, Local3)),4))

          // copy for PL1
          Store(Add(\_SB.TAR1,1),Local1)
          Multiply(Local1,100,Local2)
          Store(BBBB,Index(DeRefOf(Index(TMP3, Local4)),0))
          Store(Local2,Index(DeRefOf(Index(TMP3, Local4)),1))
          Store(\_SB.CTC1,Index(DeRefOf(Index(TMP3, Local4)),2))
          Store(Local1,Index(DeRefOf(Index(TMP3, Local4)),3))
          Store(0,Index(DeRefOf(Index(TMP3, Local4)),4))

          // copy for PL2
          Store(Add(\_SB.TAR2,1),Local1)
          Multiply(Local1,100,Local2)
          Store(CCCC,Index(DeRefOf(Index(TMP3, Local5)),0))
          Store(Local2,Index(DeRefOf(Index(TMP3, Local5)),1))
          Store(\_SB.CTC2,Index(DeRefOf(Index(TMP3, Local5)),2))
          Store(Local1,Index(DeRefOf(Index(TMP3, Local5)),3))
          Store(0,Index(DeRefOf(Index(TMP3, Local5)),4))

          Return(TMP3)
        }

        //
        // if 2 TDP's, use PL0 and PL1 values
        //
        If(LEqual(Local0,2)){
          If(LGreater(AAAA,BBBB)){
            Store(0,Local3) // store PL0 in Zeroth package
            Store(1,Local4) // store PL1 in next package
            Store(0,LEV0)
            Store(1,LEV1)
            Store(0,LEV2) // level 2 is not used so put 0 for safety
          }Else{
            Store(0,Local4) // store PL1 in Zeroth package
            Store(1,Local3) // store PL0 in next package
            Store(1,LEV0)
            Store(0,LEV1)
            Store(0,LEV2) // level 2 is not used so put 0 for safety
          }

          // copy for PL0
          Store(Add(\_SB.TAR0,1),Local1)
          Multiply(Local1,100,Local2)
          Store(AAAA,Index(DeRefOf(Index(TMP2, Local3)),0))
          Store(Local2,Index(DeRefOf(Index(TMP2, Local3)),1))
          Store(\_SB.CTC0,Index(DeRefOf(Index(TMP2, Local3)),2))
          Store(Local1,Index(DeRefOf(Index(TMP2, Local3)),3))
          Store(0,Index(DeRefOf(Index(TMP2, Local3)),4))

          // copy for PL1
          Store(Add(\_SB.TAR1,1),Local1)
          Multiply(Local1,100,Local2)
          Store(BBBB,Index(DeRefOf(Index(TMP2, Local4)),0))
          Store(Local2,Index(DeRefOf(Index(TMP2, Local4)),1))
          Store(\_SB.CTC1,Index(DeRefOf(Index(TMP2, Local4)),2))
          Store(Local1,Index(DeRefOf(Index(TMP2, Local4)),3))
          Store(0,Index(DeRefOf(Index(TMP2, Local4)),4))

          Return(TMP2)
        }

        //
        // if 1 TDP, return one PL based on boot index
        //
        If(LEqual(Local0,1)){
          Switch(ToInteger(\_SB.CBMI)){
            case(0){
              // copy for PL0
              Store(Add(\_SB.TAR0,1),Local1)
              Multiply(Local1,100,Local2)
              Store(AAAA,Index(DeRefOf(Index(TMP1, 0)),0))
              Store(Local2,Index(DeRefOf(Index(TMP1, 0)),1))
              Store(\_SB.CTC0,Index(DeRefOf(Index(TMP1, 0)),2))
              Store(Local1,Index(DeRefOf(Index(TMP1, 0)),3))
              Store(0,Index(DeRefOf(Index(TMP1, 0)),4))
              Store(0,LEV0)
              Store(0,LEV1)
              Store(0,LEV2)
            }

            case(1){
              // copy for PL1
              Store(Add(\_SB.TAR1,1),Local1)
              Multiply(Local1,100,Local2)
              Store(BBBB,Index(DeRefOf(Index(TMP1, 0)),0))
              Store(Local2,Index(DeRefOf(Index(TMP1, 0)),1))
              Store(\_SB.CTC1,Index(DeRefOf(Index(TMP1, 0)),2))
              Store(Local1,Index(DeRefOf(Index(TMP1, 0)),3))
              Store(0,Index(DeRefOf(Index(TMP1, 0)),4))
              Store(1,LEV0)
              Store(1,LEV1)
              Store(1,LEV2)
            }

            case(2){
              // copy for PL2
              Store(Add(\_SB.TAR2,1),Local1)
              Multiply(Local1,100,Local2)
              Store(CCCC,Index(DeRefOf(Index(TMP1, 0)),0))
              Store(Local2,Index(DeRefOf(Index(TMP1, 0)),1))
              Store(\_SB.CTC2,Index(DeRefOf(Index(TMP1, 0)),2))
              Store(Local1,Index(DeRefOf(Index(TMP1, 0)),3))
              Store(0,Index(DeRefOf(Index(TMP1, 0)),4))
              Store(2,LEV0)
              Store(2,LEV1)
              Store(2,LEV2)
            }
          }

          Return(TMP1)
        }

        Return(0) // we should never get here, this eliminates a compiler warning
    } // End of TDPL object

    //
    // Returns the max TDP configurable for the platform.
    //
    Name(MAXT,0)

    // TDPC (Thermal Design Power Capabilities)
    //
    // The TDPC object evaluates to an integer that identifies the maximum usable TDP point
    // from the table returned by the TDPL object at any given time.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   This value is the zero based index into the TDPL object's entries.
    //
    Method(TDPC)  // For CRB, please return 0.
    {
      Return(MAXT)    // Return valid TDP point.
    }//end Method(TDPC)

    Name(LEV0,0)
    Name(LEV1,0)
    Name(LEV2,0)

    // STDP (Set current operating TDP Point)
    //
    // The STDP object communicates to the platform BIOS the current operating TDP point whenever it is changed due to any reason.
    // In response to this object evaluation, the platform BIOS modifies the packages returned in PPCC object and notifies the driver of
    // a change in power limit capabilities as appropriate.
    //
    // Arguments: (1)
    //   Arg0 = Config TDP level selected
    //     0 = Highest Level values from MSR
    //     1 = Middle Level values from MSR
    //     2 = Lowest Level values from MSR
    //     3 = reserved
    // Return Value:
    //   None
    //
    // Currently we are using hard coded values for the PPCC values.
    // A future reference code release will use PPCC values from the PPM reference code.
    // This will allow PPCC values to be selected from SETUP options.
    //
    Method(STDP,1,Serialized)
    {
      If (LGreaterEqual(Arg0,\_SB.CLVL)){ // bounds check the input
        Return() // invalid input
      }

      //
      // translate requested index value to the correct PL using the sorted TDPL value.
      //
      Switch (ToInteger(Arg0)){
        Case (0) {
          Store(LEV0,Local0)
        }
        Case (1) {
          Store(LEV1,Local0)
        }
        Case (2) {
          Store(LEV2,Local0)
        }
      }

      Switch (ToInteger(Local0)){
        Case (0) {
          CPL0() // copy PL0 values to PPCC
        }
        Case (1) {
          CPL1() // copy PL1 values to PPCC
        }
        Case (2) {
          CPL2() // copy PL2 values to PPCC
        }
      }

      Notify (\_SB.PC00.TCPU, 0x83)    // Send a Power Capabilities Changed notification to self
    }//end Method(STDP)

}//end Scope(\_SB.PC00.TCPU)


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

Scope(\_SB.PC00.LPCB.H_EC)
{

  Device(TFN1)
  {
    Name(_HID, "INTC1044")  // Intel(R) Dynamic Tuning Technology Fan Device
    Name(_UID, "TFN1")
    Name(_STR, Unicode ("Fan 1"))
    Name(PTYP, 0x04)

    Name(FON, 1) // Indicates if Fan is ON Currently
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(FND1,1)){
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _FIF (Fan Information)
    //
    // The optional _FIF object provides OSPM with fan device capability information.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A Package containing the fan device parameters.
    //
    Method(_FIF)
    {
        Return (Package (){
        0,                            // Revision:Integer
        1,                            // FineGrainControl:Integer Boolean
        2,                            // StepSize:Integer DWORD
        0                             // LowSpeedNotificationSupport:Integer Boolean
        })
    }

    // _FPS (Fan Performance States)
    //
    // Evaluates to a variable-length package containing a list of packages that describe the fan device's performance states.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A variable-length Package containing a Revision ID and a list of Packages that describe the fan device's performance states.
    //
    Method(_FPS,,,,PkgObj)
    {
        Return (Package()
        {
          0,    // Revision:Integer
          //        Control,  TripPoint,    Speed,  NoiseLevel, Power
          Package(){100,      0xFFFFFFFF,   12000,  500,        5000},
          Package(){ 95,      0xFFFFFFFF,   11600,  475,        4750},
          Package(){ 90,      0xFFFFFFFF,   11200,  450,        4500},
          Package(){ 85,      0xFFFFFFFF,   10500,  425,        4250},
          Package(){ 80,      0xFFFFFFFF,    9800,  400,        4000},
          Package(){ 70,      0xFFFFFFFF,    9300,  350,        3500},
          Package(){ 60,      0xFFFFFFFF,    7400,  300,        3000},
          Package(){ 50,      0xFFFFFFFF,    6300,  250,        2500},
          Package(){ 40,      0xFFFFFFFF,    5100,  200,        2000},
          Package(){ 30,      0xFFFFFFFF,    3800,  150,        1500},
          Package(){ 25,      0xFFFFFFFF,    3200,  125,        1250},
          Package(){  0,      0xFFFFFFFF,       0,    0,           0} // OFF
        })
    }

    // _FSL (Fan Set Level)
    //
    // The optional _FSL object is a control method that OSPM evaluates to set a fan device's speed (performance state) to a specific level.
    //
    // Arguments: (1)
    //  Arg0 - Level (Integer): conveys to the platform the fan speed level to be set.
    // Return Value:
    //  None
    //
    // Argument Information
    //  Arg0: Level. If the fan supports fine-grained control, Level is a percentage of maximum level (0-100)
    //  that the platform is to engage the fan. If the fan does not support fine-grained control,
    //  Level is a Control field value from a package in the _FPS object's package list.
    //  A Level value of zero causes the platform to turn off the fan.
    //
    Method(_FSL,1,Serialized)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        If(LNot(LEqual(Arg0,\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)))))
        { // EC implementation-specific PWM port control
          \_SB.PC00.LPCB.H_EC.ECWT(CFPS, RefOf(\_SB.PC00.LPCB.H_EC.PPSL))
          \_SB.PC00.LPCB.H_EC.ECWT(0, RefOf(\_SB.PC00.LPCB.H_EC.PPSH))
          \_SB.PC00.LPCB.H_EC.ECWT(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), RefOf(\_SB.PC00.LPCB.H_EC.PINV))
          \_SB.PC00.LPCB.H_EC.ECWT(Arg0, RefOf(\_SB.PC00.LPCB.H_EC.PENV))
          \_SB.PC00.LPCB.H_EC.ECWT(100, RefOf(\_SB.PC00.LPCB.H_EC.PSTP))
          \_SB.PC00.LPCB.H_EC.ECMD(0x1a)      // Command to turn the fan on
        }
      }
    }

    Name(TFST, Package()
    {
        0,          // Revision:Integer
        0xFFFFFFFF, // Control:Integer DWORD
        0xFFFFFFFF  // Speed:Integer DWORD
    })

    //_FST (Fan Status)
    //
    // The optional _FST object provides status information for the fan device.
    //
    // Arguments: (0)
    //  None
    // Return Value:
    //  A Package containing fan device status information
    //
    Method(_FST,0,Serialized,,PkgObj)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), Index(TFST, 1))
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.CFSP)), Index(TFST, 2))
      }
      Return(TFST)
    }

  } // End TFN1 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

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

Scope(\_SB.PC00.LPCB.H_EC)
{

  Device(TFN2)
  {
    Name(_HID, EISAID("INT3404"))  // Intel(R) Dynamic Tuning Technology Fan Device
    Name(_UID, "TFN2")
    Name(_STR, Unicode ("DDR Fan"))
    Name(PTYP, 0x04)

    Name(FON, 1) // Indicates if Fan is ON Currently
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(FND2,1)){
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _FIF (Fan Information)
    //
    // The optional _FIF object provides OSPM with fan device capability information.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A Package containing the fan device parameters.
    //
    Method(_FIF)
    {
        Return (Package (){
        0,                            // Revision:Integer
        1,                            // FineGrainControl:Integer Boolean
        2,                            // StepSize:Integer DWORD
        0                             // LowSpeedNotificationSupport:Integer Boolean
        })
    }

    // _FPS (Fan Performance States)
    //
    // Evaluates to a variable-length package containing a list of packages that describe the fan device's performance states.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A variable-length Package containing a Revision ID and a list of Packages that describe the fan device's performance states.
    //
    Method(_FPS,,,,PkgObj)
    {
        Return (Package()
        {
          0,    // Revision:Integer
          //        Control,  TripPoint,    Speed,  NoiseLevel, Power
          Package(){100,      0xFFFFFFFF,   12000,  500,        5000},
          Package(){ 95,      0xFFFFFFFF,   11600,  475,        4750},
          Package(){ 90,      0xFFFFFFFF,   11200,  450,        4500},
          Package(){ 85,      0xFFFFFFFF,   10500,  425,        4250},
          Package(){ 80,      0xFFFFFFFF,    9800,  400,        4000},
          Package(){ 70,      0xFFFFFFFF,    9300,  350,        3500},
          Package(){ 60,      0xFFFFFFFF,    7400,  300,        3000},
          Package(){ 50,      0xFFFFFFFF,    6300,  250,        2500},
          Package(){ 40,      0xFFFFFFFF,    5100,  200,        2000},
          Package(){ 30,      0xFFFFFFFF,    3800,  150,        1500},
          Package(){ 25,      0xFFFFFFFF,    3200,  125,        1250},
          Package(){  0,      0xFFFFFFFF,       0,    0,           0} // OFF
        })
    }

    // _FSL (Fan Set Level)
    //
    // The optional _FSL object is a control method that OSPM evaluates to set a fan device's speed (performance state) to a specific level.
    //
    // Arguments: (1)
    //  Arg0 - Level (Integer): conveys to the platform the fan speed level to be set.
    // Return Value:
    //  None
    //
    // Argument Information
    //  Arg0: Level. If the fan supports fine-grained control, Level is a percentage of maximum level (0-100)
    //  that the platform is to engage the fan. If the fan does not support fine-grained control,
    //  Level is a Control field value from a package in the _FPS object's package list.
    //  A Level value of zero causes the platform to turn off the fan.
    //
    Method(_FSL,1,Serialized)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        If(LNot(LEqual(Arg0,\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)))))
        { // EC implementation-specific PWM port control
          \_SB.PC00.LPCB.H_EC.ECWT(7, RefOf(\_SB.PC00.LPCB.H_EC.PPSL))
          \_SB.PC00.LPCB.H_EC.ECWT(0, RefOf(\_SB.PC00.LPCB.H_EC.PPSH))
          \_SB.PC00.LPCB.H_EC.ECWT(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), RefOf(\_SB.PC00.LPCB.H_EC.PINV))
          \_SB.PC00.LPCB.H_EC.ECWT(Arg0, RefOf(\_SB.PC00.LPCB.H_EC.PENV))
          \_SB.PC00.LPCB.H_EC.ECWT(100, RefOf(\_SB.PC00.LPCB.H_EC.PSTP))
          \_SB.PC00.LPCB.H_EC.ECMD(0x1a)      // Command to turn the fan on
        }
      }
    }

    Name(TFST, Package()
    {
        0,          // Revision:Integer
        0xFFFFFFFF, // Control:Integer DWORD
        0xFFFFFFFF  // Speed:Integer DWORD
    })

    //_FST (Fan Status)
    //
    // The optional _FST object provides status information for the fan device.
    //
    // Arguments: (0)
    //  None
    // Return Value:
    //  A Package containing fan device status information
    //
    Method(_FST,0,Serialized,,PkgObj)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), Index(TFST, 1))
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.DFSP)), Index(TFST, 2))
      }
      Return(TFST)
    }

  } // End TFN1 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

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

Scope(\_SB.PC00.LPCB.H_EC)
{

  Device(TFN3)
  {
    Name(_HID, EISAID("INT3404"))  // Intel(R) Dynamic Tuning Technology Fan Device
    Name(_UID, "TFN3")
    Name(_STR, Unicode ("GFX Fan"))
    Name(PTYP, 0x04)

    Name(FON, 1) // Indicates if Fan is ON Currently
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(FND3,1)){
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _FIF (Fan Information)
    //
    // The optional _FIF object provides OSPM with fan device capability information.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A Package containing the fan device parameters.
    //
    Method(_FIF)
    {
        Return (Package (){
        0,                            // Revision:Integer
        1,                            // FineGrainControl:Integer Boolean
        2,                            // StepSize:Integer DWORD
        0                             // LowSpeedNotificationSupport:Integer Boolean
        })
    }

    // _FPS (Fan Performance States)
    //
    // Evaluates to a variable-length package containing a list of packages that describe the fan device's performance states.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  A variable-length Package containing a Revision ID and a list of Packages that describe the fan device's performance states.
    //
    Method(_FPS,,,,PkgObj)
    {
        Return (Package()
        {
          0,    // Revision:Integer
          //        Control,  TripPoint,    Speed,  NoiseLevel, Power
          Package(){100,      0xFFFFFFFF,   12000,  500,        5000},
          Package(){ 95,      0xFFFFFFFF,   11600,  475,        4750},
          Package(){ 90,      0xFFFFFFFF,   11200,  450,        4500},
          Package(){ 85,      0xFFFFFFFF,   10500,  425,        4250},
          Package(){ 80,      0xFFFFFFFF,    9800,  400,        4000},
          Package(){ 70,      0xFFFFFFFF,    9300,  350,        3500},
          Package(){ 60,      0xFFFFFFFF,    7400,  300,        3000},
          Package(){ 50,      0xFFFFFFFF,    6300,  250,        2500},
          Package(){ 40,      0xFFFFFFFF,    5100,  200,        2000},
          Package(){ 30,      0xFFFFFFFF,    3800,  150,        1500},
          Package(){ 25,      0xFFFFFFFF,    3200,  125,        1250},
          Package(){  0,      0xFFFFFFFF,       0,    0,           0} // OFF
        })
    }

    // _FSL (Fan Set Level)
    //
    // The optional _FSL object is a control method that OSPM evaluates to set a fan device's speed (performance state) to a specific level.
    //
    // Arguments: (1)
    //  Arg0 - Level (Integer): conveys to the platform the fan speed level to be set.
    // Return Value:
    //  None
    //
    // Argument Information
    //  Arg0: Level. If the fan supports fine-grained control, Level is a percentage of maximum level (0-100)
    //  that the platform is to engage the fan. If the fan does not support fine-grained control,
    //  Level is a Control field value from a package in the _FPS object's package list.
    //  A Level value of zero causes the platform to turn off the fan.
    //
    Method(_FSL,1,Serialized)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        If(LNot(LEqual(Arg0,\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)))))
        { // EC implementation-specific PWM port control
          \_SB.PC00.LPCB.H_EC.ECWT(4, RefOf(\_SB.PC00.LPCB.H_EC.PPSL))
          \_SB.PC00.LPCB.H_EC.ECWT(0, RefOf(\_SB.PC00.LPCB.H_EC.PPSH))
          \_SB.PC00.LPCB.H_EC.ECWT(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), RefOf(\_SB.PC00.LPCB.H_EC.PINV))
          \_SB.PC00.LPCB.H_EC.ECWT(Arg0, RefOf(\_SB.PC00.LPCB.H_EC.PENV))
          \_SB.PC00.LPCB.H_EC.ECWT(100, RefOf(\_SB.PC00.LPCB.H_EC.PSTP))
          \_SB.PC00.LPCB.H_EC.ECMD(0x1a)      // Command to turn the fan on
        }
      }
    }

    Name(TFST, Package()
    {
        0,          // Revision:Integer
        0xFFFFFFFF, // Control:Integer DWORD
        0xFFFFFFFF  // Speed:Integer DWORD
    })

    //_FST (Fan Status)
    //
    // The optional _FST object provides status information for the fan device.
    //
    // Arguments: (0)
    //  None
    // Return Value:
    //  A Package containing fan device status information
    //
    Method(_FST,0,Serialized,,PkgObj)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PENV)), Index(TFST, 1))
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.GFSP)), Index(TFST, 2))
      }
      Return(TFST)
    }

  } // End TFN1 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

Scope(\_SB.PC00.LPCB.H_EC)
{

  Device(CHRG)  // Charger participant
  {
    Name(_HID, "INTC1043")
    Name(_UID, "CHRG")
    Name(_STR, Unicode ("Charger"))
    Name(PTYP, 0x0B)

    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\CHGE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    Name(PSSS, 0) // Participant Performance Supported States (PPSS) packge size

    // PPSS (Participant Performance Supported States)
    //
    // This object evaluates to a packaged list of information about available power performance states.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   Package of packages
    //
    Name (PPS1, Package()
    {
      Package ()     // Zeroth Power/Performance State
      {
        100,         // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        0,           // DWordConst: Control
        3500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        85,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        1,           // DWordConst: Control
        3000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        71,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        2,           // DWordConst: Control
        2500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        57,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        3,           // DWordConst: Control
        2000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        42,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        4,           // DWordConst: Control
        1500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        28,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        5,           // DWordConst: Control
        1000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        14,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        6,           // DWordConst: Control
        500,         // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Last Power/Performance State
      {
        0,           // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        7,           // DWordConst: Control
        0,           // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      }
    })

    Name (PPS2, Package()  // Fast Charging Enabled.
    {
      Package ()     // Zeroth Power/Performance State
      {
        100,         // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        0,           // DWordConst: Control
        4500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        88,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        1,           // DWordConst: Control
        4000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        77,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        2,           // DWordConst: Control
        3500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        66,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        3,           // DWordConst: Control
        3000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        55,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        4,           // DWordConst: Control
        2500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        44,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        5,           // DWordConst: Control
        2000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Power/Performance State
      {
        33,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        6,           // DWordConst: Control
        1500,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Last Power/Performance State
      {
        22,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        7,           // DWordConst: Control
        1000,        // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Last Power/Performance State
      {
        11,          // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        8,           // DWordConst: Control
        500,         // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      },
      Package ()     // Last Power/Performance State
      {
        0,           // DWordConst: Performance
        0,           // DWordConst: Power
        0,           // DWordConst: TransitionLatency
        0,           // Boolean DWordConst : Linear
        9,           // DWordConst: Control
        0,           // DWordConst: RawPerformance
        "MilliAmps", // String: RawUnit
        0            // DWordConst: Reserved1
      }
    })

    Method(PPSS, 0, Serialized, ,PkgObj)
    {
      If (LEqual(ECRD(RefOf(FCHG)), 1)) { // Check Fast Charging is Enabled
        Return (PPS2)
      } Else {
        Return (PPS1)
      }
    }

    // PCAL
    //
    // Calculate the size of the PPSS package object and updates the global object that stores it.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   None
    Method(PCAL, 0, Serialized)
    {
      If (LEqual(ECRD(RefOf(FCHG)), 1)) { // Check Fast Charging is Enabled
        Store(SizeOf(PPS2), PSSS)
      } Else {
        Store(SizeOf(PPS1), PSSS)
      }
    }

    // PPPC (Participant Performance Present Capabilities)
    //
    // PPPC evaluates to an integer that will indicate the maximum allowable P-State for OSPM
    // to use at any given time.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   P states
    //
    Method(PPPC, 0)
    {
      PCAL() // Calculate the size of the relevant PPSS package.
      If (\PWRS) { // return 0 for AC, Pn for DC
        Return(0)
      } Else {
        Return(Subtract(PSSS,1))
      }
    }

    // SPPC (Set Participant Performance Capability)
    //
    // SPPC is a control method object that takes one integer parameter that will indicate the maximum
    // allowable P-State for OSPM to use at any given time.
    //
    // Arguments: (1)
    //   Arg0 - integer
    // Return Value:
    //   None
    //
    Method(SPPC,1,Serialized)
    {
      PCAL() // Calculate the size of the relevant PPSS package.

      // BIOS translates P-state to charge amps and writes CMD/DATA to EC
      If (LLessEqual(ToInteger(Arg0), Subtract(PSSS, 1))) { // bounds check requested P-state
        If (LEqual(ECRD(RefOf(FCHG)), 1)) { // Check Fast Charging is Enabled
          Store(DeRefOf(Index(DeRefOf(Index(PPS2,Arg0)),5)),Local1) // get Charge Rate amp value
        } Else {
          Store(DeRefOf(Index(DeRefOf(Index(PPS1,Arg0)),5)),Local1) // get Charge Rate amp value
        }
        \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.CHGR)) // write amp value to EC
        \_SB.PC00.LPCB.H_EC.ECMD(0x37) // Set Charge Rate
      }
    }

    // PPDL (Participant P-state Depth Limit)
    //
    // Indicates dynamically a lower limit on the number of control states currently supported.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the P-state Depth Limit _PSS entry number:
    //   0 - P0 is the only P-state available for OSPM use
    //   1 - state 1 is the lowest power P-state available
    //   2 - state 2 is the lowest power P-state available
    //   n - state n is the lowest power P-state available
    //
    Method(PPDL, 0)
    {
      PCAL() // Calculate the size of the relevant PPSS package.
      Return(Subtract(PSSS,1))
    }

  } // End CHRG Device
}// end Scope(\_SB.PC00.LPCB.H_EC)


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

External (\_SB.PC00.LPCB.H_EC.PBOK, FieldUnitObj)

Scope(\_SB)
{

  Device(TPWR)  // Power participant
  {
    Name(_HID, "INTC1047") // Intel(R) Dynamic Tuning Technology platform power device
    Name(_UID, "TPWR")
    Name(_STR, Unicode ("Platform Power"))
    Name(PTYP, 0x11)
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If(LEqual(\PWRE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // PSOC (Platform State of Charge)
    //
    // This object evaluates to the remaining battery state of charge in %.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   remaining battery charge in %
    //
    Method(PSOC)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,0)) // check EC opregion available
      {
        Return (0) // EC not available
      }
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)),0)) // prevent divide by zero
      {
        Return (0) // Full charge cannot be 0, indicate malfunction in battery
      }
      If(LGreater(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1RC)),\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)))) // remaining charge > full charge
      {
        Return(0) // Remaining Charge cannot be greater than Full Charge, this illegal value indicates the battery is malfunctioning
      }
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1RC)),\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)))) // remaining charge == full charge
      {
        Return(100) // indicate battery is fully charged
      }
      If(LLess(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1RC)),\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)))) // (RC*100)/FC=percent
      {
        Multiply(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1RC)),100,Local0) // RC*100
        Divide(Local0,\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)),Local2,Local1) // divide by FC
        Divide(Local2,100,,Local2) // account for the remainder in percent
        Divide(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.B1FC)),200,,Local3) // what number is 0.5%?
        If(LGreaterEqual(Local2,Local3)){ // round up if the remainder is equal or above .5
          Add(Local1,1,Local1)
        }
        Return(Local1) // current charge in percent
      } Else {
        Return (0) // avoid compiler warning
      }
    }

    // PSRC (Power SouRCe)
    //
    // The PSRC object provides power source type.
    //
    // Arguments: (0)
    //   None
    // Return Value:(enumeration which Intel(R) Dynamic Tuning Technology driver expects)
    //   Bit[3:0] = Power Resource Type
    //   0x00 = DC
    //   0x01 = AC
    //   0x02 = USB
    //   Bit[7:4] = Power Delivery State Change Sequence Number
    //
    // Notes: (Bitmap from EC)
    // PwrSrcType Bit[0] = 0 <DC>, Bit[0] = 1 <AC>, Bit[1] = 1 <USB-PD>, Bit[2] = 1 <Wireless Charging>
    // Bit[7:4]  = Power Delivery State Change Sequence Number

    Method (PSRC, 0, Serialized)
    {
     If (LEqual(\_SB.PC00.LPCB.H_EC.ECAV,0))
      {
        Return(0) // EC not available, default to battery
      } Else {
        Store (\_SB.PC00.LPCB.H_EC.ECRD (RefOf(\_SB.PC00.LPCB.H_EC.PWRT)),Local0)
        And (Local0, 0xF0, Local1) // Keep Bit[7:4], clear Bit[3:0] in Local1
      }

        Switch (ToInteger(And(ToInteger(Local0),0x07))) // Switch Power Source Type Bits [3:0]
        {
          Case (0x0) { // Power source is DC
            Or (Local1, 0x00, Local1)
          }
          Case (0x1) { // Power source is AC
            Or (Local1, 0x01, Local1)
          }
          Case (0x2) { // Power source is USB-PD
            Or (Local1, 0x02, Local1)
          }
          Default {
            Or (Local1, 0x00, Local1) //default to battery
          }
        } // end of switch case check
      Return(Local1)
    }

    // ARTG (Adapter RaTinG)
    //
    // The ARTG object provides AC adapter rating in mW.
    // ARTG should return 0 if PSRC is DC (0).
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   AC adapter rating in mW
    //
    Method(ARTG)
    {
      If(LEqual((And(PSRC(),0x07)),1)) // Check Power Source Type Bits [3:0]
      {
        If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
        {
          Multiply(\_SB.PC00.LPCB.H_EC.ARTG,10,Local0) // Becasue of EC-space constraint EC can only send 2bytes=15000mW but system uses 150000mW, hence bios is multiplying this value by 10.
          Return(Local0)
        } Else {
          Return(90000) // 90 watts
        }
      } Else {
        Return(0)
      }
    }

    // PROP (Platform Rest Of worst case Power)
    //
    // This object provides maximum worst case platform rest of power.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   power in milliwatts
    //
    Method(PROP)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
      {
        Multiply(\_SB.PC00.LPCB.H_EC.PROP,1000,Local0) // EC sending value in Watts, converting it to mW
        Return(Local0)
      } Else {
       Return(25000) // 25 watts
      }
    }

    // PBOK
    //
    // PBOK is a command which BIOS sends to EC.
    // It will have a parameter which is the sequence number.
    //
    // Arguments: (1)
    //   Arg0 should be sent by Intel(R) Dynamic Tuning Technology driver which will be corresponding to Power delivery state change sequence number.
    //   Bit[3:0] = Power Delivery State Change Sequence number
    // Return Value:
    //   None
    //
    Method(PBOK,1,Serialized)
    {
      If (LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
      {
        Store (And(Arg0, 0x000F), Local0)
        \_SB.PC00.LPCB.H_EC.ECWT (Local0, RefOf(\_SB.PC00.LPCB.H_EC.PBOK)) // Store sequence number
        \_SB.PC00.LPCB.H_EC.ECMD (0x15)
      }
    }

  } // End TPWR Device
}// end Scope(\_SB)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2020 Intel Corporation.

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

#include <Register/PmcRegs.h>

External(IPCS, MethodObj)  // IPC Command Send (Read/Write)

Scope(\_SB)
{
  Device(TPCH)  // PCH FIVR Participant
  {
    Name(_HID, "INTC1045")
    Name(_UID, "TPCH")
    Name(_STR, Unicode("Intel PCH FIVR Participant"))
    Name(PTYP, 0x05)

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
      If(LEqual(\PCHE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // RFC0 (Set PCH FIVR RFI value)
    //
    // Set PCH FIVR RFI Value
    //
    // Arguments:
    //   Arg0: PCH FIVR RFI Control0 Setting Value.
    // Return Value:
    //   An empty package as w/a to resolve EVAL failure in DPTF driver ESIF shell
    //
    Method(RFC0, 1, Serialized)
    {
      //
      // Need to perform Logic Write (subcommand 0x01)
      //
      IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_WRITE, 0x8, V_PMC_PWRM_IPC_SUBCMD_RFI_CTRL0_LOGIC, Arg0, 0, 0)
      Return(Package(){0})
    }

    // RFC1 (Set PCH FIVR RFI value)
    //
    // Set PCH FIVR RFI Value
    //
    // Arguments:
    //   Arg0: PCH FIVR RFI Control4 Setting Value.
    // Return Value:
    //   An empty package as w/a to resolve EVAL failure in DPTF driver ESIF shell
    //
    Method(RFC1, 1, Serialized)
    {
      //
      // Need to perform Logic Write (subcommand 0x01)
      //
      IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_WRITE, 0x8, V_PMC_PWRM_IPC_SUBCMD_RFI_CTRL4_LOGIC, Arg0, 0, 0)
      Return(Package(){0})
    }

    // SEMI (Set PCH FIVR EMI value)
    //
    // Set PCH FIVR EMI Value
    //
    // Arguments:
    //   Arg0: PCH FIVR EMI Control Setting Value.
    // Return Value:
    //   An empty package as w/a to resolve EVAL failure in DPTF driver ESIF shell
    //
    Method(SEMI, 1, Serialized)
    {
      //
      // Need to perform Logic Write (subcommand 0x01)
      //
      IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_WRITE, 0x8, V_PMC_PWRM_IPC_SUBCMD_EMI_CTRL0_LOGIC, Arg0, 0, 0)
      Return(Package(){0})
    }

    // PKG (Truncate Package recieved from IPC)
    //
    // Arguments:
    //   Arg0: Package returned from the IPCS read call from the Pmc.
    // Return Value:
    //   Return Package with just the Status and ReadBuf0.
    //   Status returns 0 for success and 2 for device error
    //
    Method(PKGC, 1, Serialized)
    {
      //
      // Convert to Pchp Return Package
      //
      Name(PPKG, Package (2) {
        Zero, // Status (DWORD)
        Zero  // ReadBuf0 (DWORD)
      })
      Store(DerefOf(Index(Arg0, 0)), Index(PPKG, 0))
      Store(DerefOf(Index(Arg0, 1)), Index(PPKG, 1))
      Return(PPKG)
    }

    // GFC0 (Get PCH FIVR RFI_CONTROL0 register)
    //
    // Get PCH FIVR RFI_CONTROL0 register
    //
    // Arguments:
    //   None.
    // Return Value:
    //   Package containing two ACPI integers- IPCS Status & PCH FIVR RFI_CONTROL0 register value
    //
    Method(GFC0, 0, Serialized)
    {
      //
      // Need to perform Logic Read (subcommand 0x00)
      //
      Store(IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_READ, 0x8, V_PMC_PWRM_IPC_SUBCMD_RFI_CTRL0_LOGIC, 0, 0, 0), Local0)
      Store(\_SB.TPCH.PKGC(Local0), Local1)
      Return(Local1)
    }

    // GFC1 (Get PCH FIVR RFI_CONTROL4 register)
    //
    // Get PCH FIVR RFI_CONTROL4 register
    //
    // Arguments:
    //   None.
    // Return Value:
    //   Package containing two ACPI integers- IPCS Status & PCH FIVR RFI_CONTROL4 register value
    //
    Method(GFC1, 0, Serialized)
    {
      //
      // Need to perform Logic Read (subcommand 0x00)
      //
      Store(IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_READ, 0x8, V_PMC_PWRM_IPC_SUBCMD_RFI_CTRL4_LOGIC, 0, 0, 0), Local0)
      Store(\_SB.TPCH.PKGC(Local0), Local1)
      Return(Local1)
    }

    // GEMI (Get PCH FIVR EMI value)
    //
    // Get PCH FIVR EMI Value
    //
    // Arguments:
    //   None.
    // Return Value:
    //   Package containing two ACPI integers- IPCS Status & PCH FIVR EMI Control Setting Value.
    //
    Method(GEMI, 0, Serialized)
    {
      //
      // Need to perform Logic Read (subcommand 0x00)
      //
      Store(IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_READ, 0x8, V_PMC_PWRM_IPC_SUBCMD_EMI_CTRL0_LOGIC, 0, 0, 0), Local0)
      Store(\_SB.TPCH.PKGC(Local0), Local1)
      Return(Local1)
    }

    // GFFS (Get PCH FIVR FFFC_FAULT_STATUS register)
    //
    // Get PCH FIVR FFFC_FAULT_STATUS register
    //
    // Arguments:
    //   None.
    // Return Value:
    //   Package containing two ACPI integers- IPCS Status & PCH FIVR FFFC_FAULT_STATUS register value
    //
    Method(GFFS, 0, Serialized)
    {
      //
      // Need to perform Logic Read (subcommand 0x00)
      //
      Store(IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_READ, 0x8, V_PMC_PWRM_IPC_SUBCMD_FFFC_FAULT_STATUS, 0, 0, 0), Local0)
      Store(\_SB.TPCH.PKGC(Local0), Local1)
      Return(Local1)
    }

    // GFCS (Get PCH FIVR FFFC_RFI_STATUS register)
    //
    // Get PCH FIVR FFFC_RFI_STATUS register
    //
    // Arguments:
    //   None.
    // Return Value:
    //   Package containing two ACPI integers- IPCS Status & PCH FIVR FFFC_RFI_STATUS register value
    //
    Method(GFCS, 0, Serialized)
    {
      //
      // Need to perform Logic Read (subcommand 0x00)
      //
      Store(IPCS(V_PMC_PWRM_IPC_CMD_COMMAND_FIVR, V_PMC_PWRM_IPC_CMD_CMD_ID_FIVR_READ, 0x8, V_PMC_PWRM_IPC_SUBCMD_FFFC_RFI_STATUS, 0, 0, 0), Local0)
      Store(\_SB.TPCH.PKGC(Local0), Local1)
      Return(Local1)
    }

  } // End TPCH device
} // End Scope (\_SB)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2019 Intel Corporation.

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
External (\_SB.PC00.LPCB.H_EC.RBHF, FieldUnitObj)
External (\_SB.PC00.LPCB.H_EC.VBNL, FieldUnitObj)
External (\_SB.PC00.LPCB.H_EC.CMPP, FieldUnitObj)

Scope(\_SB)
{

  Device(BAT1)  // Battery Participant
  {
    Name(_HID, "INTC1050") // Intel(R) Dynamic Tuning Battery Participant
    Name(_UID, "1")
    Name(_STR, Unicode ("Battery 1 Participant"))
    Name(PTYP, 0x0C)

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
      If(LEqual(\BATR,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // PMAX (Platform MAXimum)
    //
    // The PMAX object provides maximum power that can be supported by the battery in mW.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   maximum power in mW
    //
    Method(PMAX,0,Serialized)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
      {
        // convert PMAX from signed to unsigned integer
        // PMAX Value = (NOT(OR(FFFF0000, ECValue))+1) * 10.
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.BMAX)),Local0)
        If(Local0){ // don't convert a zero
          Not(Or(0xFFFF0000,Local0,Local0),Local0) // make it a 32 bit value before inverting the bits
          Multiply(Add(1,Local0,Local0),10,Local0) // add 1 and multiply by 10
        }
        Return(Local0)
      } Else {
        Return(0) // EC not available
      }
    }

    // CTYP (Charger TYPe)
    //
    // The CTYP object provides charger type.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //  0x01 = Traditional
    //  0x02 = Hybrid
    //  0x03 = NVDC
    //
    Method(CTYP)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) // Check If EC opregion is available
      {
        Return(\_SB.PC00.LPCB.H_EC.CTYP)
      } Else {
        Return(3)
      }
    }

    // PBSS (Power Battery Steady State)
    //
    // Returns max sustained power for battery.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   power in milliwatts
    //
    Method(PBSS)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.PBSS)),Local0)
        Return(Local0)
       }
       Return(100)
    }

    // DPSP (Intel(R) Dynamic Tuning Technology Battery Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use event notification for PMAX and PBSS..
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then report 300; if the sampling period is 0.5 seconds, then will report 5.
    //
    Method(DPSP,0,Serialized)
    {
      Return(\PPPR)
    }

    // RBHF (Battery high frequency impedance)
    //
    // The RBHF The high frequency impedance value that can be obtained from battery fuel gauge. The unit is 1mOhm.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   high frequency impedance value in mOhm
    //

    Method(RBHF)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.RBHF)),Local0)
        Return(Local0)
       }
       Return(0xFFFFFFFF)   //battery fuel gauge not supported.
    }

    // VBNL (Battery No-Load Voltage)
    //
    // The battery instantaneous no-load voltage that can be obtained from battery fuel gauge. The unit is 1mV.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   battery no-load voltage value in mV
    //

    Method(VBNL)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.VBNL)),Local0)
        Return(Local0)
       }
       Return(0xFFFFFFFF)   //battery fuel gauge not supported.
    }

    // CMPP (Maximum peak current)
    //
    // The battery discharge current capability for at least 1ms, in 1mA unit
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   battery discharge current value in mA
    //

    Method(CMPP)
    {
      If(LEqual(\_SB.PC00.LPCB.H_EC.ECAV,1)) {
        Store(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.CMPP)),Local0)
        Return(Local0)
       }
       Return(0xFFFFFFFF)   //battery fuel gauge not supported.
    }

  } // End Battery Participant
}// end Scope(\_SB)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2019 Intel Corporation.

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

Scope(\_SB) //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
{

  Device(SEN2)
  {
    Name(_HID, "INTC1043")  // Intel(R) Dynamic Tuning Technology Temperature Sensor Device
    Name(_UID, "SEN2")
    Name(_STR, Unicode ("eSIO VR Sen")) // Near GT VR //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    Name(PTYP, 0x03)
    Name(CTYP,0)  // Mode
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\S2DE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
    Method(_TMP, 0, Serialized)
    {
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function >+    
      /*
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Return(\_SB.IETM.C10K(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSR2))))
      } Else {
        Return(3000)
      }
      */
//EIP601631 >>>      
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register >>*      
      //Store(\_SB.IETM.GECS (0x80, 0x04), Local0)   // EC Space page1,offset 4 as VRM temp
      Store (0x2A, \_SB.PC00.LPCB.H_EC.HWMI)
      Store(\_SB.PC00.LPCB.H_EC.HWMD, Local0)
      //Store(\_SB.IETM.GECS (0x80, 0x03), Local0)   // EC Space page1,offset 3 as VRM temp
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register <<*    
//EIP601631 <<<   
      Return (\_SB.IETM.CTOK(Local0)) 
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function <+      
    }

    // Number of Aux Trips available
    Name(PATC, 2)

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT0, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x1, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSLT)) // Sensor Low Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT1, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x1, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSHT)) // Sensor High Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // Thermal Sensor Hysteresis, 2 degrees
    Name(GTSH, 20)

    Name(LSTM,0)  // Last temperature reported

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
      Notify(\_SB.SEN2, 0x91) // notify the participant of a trip point change event //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

   // Default values for trip points for the validation purpose.
    Name (S2AC,60)  // Active0 trip point in celsius
    Name (S2A1,50)  // Active1 trip point in celsius
    Name (S2A2,40)  // Active2 trip point in celsius
    Name (S2PV,65)  // Passive trip point in celsius
    Name (S2CC,80)  // Critical trip point in celsius
    Name (S2C3,70)  // Critical s3 trip point in celsius
    Name (S2HP,75)  // Hot trip point in celsius
    Name (SSP2,0)   // Thermal Sampling Period

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      Return(SSP2)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC0,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(S2AC),Local1) // Active Cooling Policy
      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC1,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2A1))
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC2,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2A2))
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2PV)) // Passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2CC))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2C3))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S2HP))
    }

  } // End SEN2 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

Scope(\_SB) //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
{

  Device(SEN3)
  {
    Name(_HID, "INTC1043")  // Intel(R) Dynamic Tuning Technology Temperature Sensor Device
    Name(_UID, "SEN3")
    Name(_STR, Unicode ("eSIO SYS Sen")) // Ambient //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    Name(PTYP, 0x03)
    Name(CTYP,0)  // Mode
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\S3DE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
    Method(_TMP,0,Serialized)
    {
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function >+    
      /*
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Return(\_SB.IETM.C10K(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSR3))))
      } Else {
        Return(3000)
      }
      */
//EIP601631 >>>  
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register >>*    
      Store (0x29, \_SB.PC00.LPCB.H_EC.HWMI)
      Store(\_SB.PC00.LPCB.H_EC.HWMD, Local0)    
      //Store(\_SB.IETM.GECS (0x80, 0x05), Local0)   // EC Space page1,offset 5 as SEN3 eSIO SYS
      //Store(\_SB.IETM.GECS (0x80, 0x04), Local0)   // EC Space page1,offset 4 as SEN3 eSIO SYS
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register <<*    
//EIP601631 <<<    
      Return (\_SB.IETM.CTOK(Local0)) 
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function <+      
    }

    // Number of Aux Trips available
    Name(PATC, 2)

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT0, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSLT)) // Sensor Low Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A)// Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT1, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSHT)) // Sensor High Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // Thermal Sensor Hysteresis, 2 degrees
    Name(GTSH, 20)

    Name(LSTM,0)  // Last temperature reported

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
      Notify(\_SB.SEN3, 0x91) // notify the participant of a trip point change event //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

   // Default values for trip points for the validation purpose.
    Name (S3AC,60)  // Active0 trip point in celsius
    Name (S3A1,50)  // Active1 trip point in celsius
    Name (S3A2,40)  // Active2 trip point in celsius
    Name (S3PV,65)  // Passive trip point in celsius
    Name (S3CC,80)  // Critical trip point in celsius
    Name (S3C3,70)  // Critical s3 trip point in celsius
    Name (S3HP,75)  // Hot trip point in celsius
    Name (SSP3,0)   // Thermal Sampling Period

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      Return(SSP3)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC3,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(S3AC),Local1) // Active Cooling Policy
      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC4,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3A1))
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC5,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3A2))
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3PV)) // Passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3CC))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3C3))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S3HP) )
    }

  } // End SEN3 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2019 Intel Corporation.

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

Scope(\_SB) //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
{

  Device(SEN4)
  {
  
//EIP601631 >>>     
    OperationRegion( ECBM, SystemIO, 0xA60, 0x02 )
    Field( ECBM, ByteAcc, NoLock, Preserve ) {
        ECMX, 8,
        ECMD, 8,
    }
//EIP601631 <<<    
            
    Name(_HID, "INTC1043")  // Intel(R) Dynamic Tuning Technology Temperature Sensor Device
    Name(_UID, "SEN4")

    Name(_STR, Unicode ("eSIO GPU Sen")) // Near Battery Charger //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    Name(PTYP, 0x03)
    Name(CTYP,0)  // Mode
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\S4DE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
    Method(_TMP,0,Serialized)
    {
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function >+    
      /*
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Return(\_SB.IETM.C10K(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSR4))))
      } Else {
        Return(3000)
      }
      */
//EIP601631 >>>  
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register >>*         
      //Store(\_SB.IETM.GECS (0x80, 0x06), Local0)  // EC Space page1,offset 6 as SEN4 eSIO GPU
      Store(0x62, ECMX)
      Store(ECMD, Local0)
      //Store(\_SB.IETM.GECS (0x80, 0x05), Local0)  // EC Space page1,offset 5 as SEN4 eSIO GPU
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register <<*    
//EIP601631 <<<     
      Return (\_SB.IETM.CTOK(Local0)) 
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function <+      
    }

    // Number of Aux Trips available
    Name(PATC, 2)

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT0, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x3, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSLT)) // Sensor Low Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) //Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT1, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x3, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSHT)) // Sensor High Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // Thermal Sensor Hysteresis, 2 degrees
    Name(GTSH, 20)

    Name(LSTM,0)  // Last temperature reported

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
      Notify(\_SB.SEN4, 0x91) // notify the participant of a trip point change event //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

   // Default values for trip points for the validation purpose.
    Name (S4AC,60)  // Active0 trip point in celsius
    Name (S4A1,50)  // Active1 trip point in celsius
    Name (S4A2,40)  // Active2 trip point in celsius
    Name (S4PV,65)  // Passive trip point in celsius
    Name (S4CC,80)  // Critical trip point in celsius
    Name (S4C3,70)  // Critical s3 trip point in celsius
    Name (S4HP,75)  // Hot trip point in celsius
    Name (SSP4,0)   // Thermal Sampling Period

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      Return(SSP4)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC0,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(S4AC),Local1) // Active Cooling Policy
      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC1,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4A1))
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC2,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4A2))
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4PV)) // Passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4CC))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4C3))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S4HP))
    }

  } // End SEN4 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2019 Intel Corporation.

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

Scope(\_SB) //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
{

  Device(SEN5)
  {
    Name(_HID, "INTC1043")  // Intel(R) Dynamic Tuning Technology Temperature Sensor Device
    Name(_UID, "SEN5")
    Name(_STR, Unicode ("eSIO M2 Sen")) // Near memory //EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function +
    Name(PTYP, 0x03)
    Name(CTYP,0)  // Mode
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\S5DE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
    Method(_TMP,0,Serialized)
    {
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function >+    
      /*
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Return(\_SB.IETM.C10K(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSR5))))
      } Else {
        Return(3000)
      }
      */
//EIP601631 >>>  
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register >>*  
      Store (0x2B, \_SB.PC00.LPCB.H_EC.HWMI)
      Store(\_SB.PC00.LPCB.H_EC.HWMD, Local0)      
      //Store(\_SB.IETM.GECS (0x80, 0x07), Local0)  // EC Space page1,offset 7 as SEN5 eSIO M2
      //Store(\_SB.IETM.GECS (0x80, 0x06), Local0)  // EC Space page1,offset 6 as SEN5 eSIO M2   
//EIP571533 [USI][Lenovo-AIO][M90a-2] Modify DTT Sensor source register <<*   
//EIP601631 <<<        
      Return (\_SB.IETM.CTOK(Local0)) 
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function <+      
    }

    // Number of Aux Trips available
    Name(PATC, 2)

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT0,1,Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x4, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSLT)) // Sensor Low Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT1,1,Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x4, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSHT)) // Sensor High Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) //Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // Thermal Sensor Hysteresis, 2 degrees
    Name(GTSH, 20)

    Name(LSTM,0)  // Last temperature reported

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function >+      
      Notify(\_SB.SEN5, 0x91) // notify the participant of a trip point change event
//EIP567627 [USI][Lenovo-AIO][M90a-2]Implement 4 Sensor Participants for DTT function <+      
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

   // Default values for trip points for the validation purpose.
    Name (S5AC,60)  // Active0 trip point in celsius
    Name (S5A1,50)  // Active1 trip point in celsius
    Name (S5A2,40)  // Active2 trip point in celsius
    Name (S5PV,65)  // Passive trip point in celsius
    Name (S5CC,80)  // Critical trip point in celsius
    Name (S5C3,70)  // Critical s3 trip point in celsius
    Name (S5HP,75)  // Hot trip point in celsius
    Name (SSP5,0)   // Thermal Sampling Period

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      Return(SSP5)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC0,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(S5AC),Local1) // Active Cooling Policy
      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      } Else {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC1,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5A1))
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC2,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5A2))
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5PV)) // Passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5CC))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5C3))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S5HP) )
    }

  } // End SEN5 Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology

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

Scope(\_SB.PC00.LPCB.H_EC)
{

  Device(DGPU)
  {
    Name(_HID, "INTC1043")  // Intel(R) Dynamic Tuning Technology Temperature Sensor Device
    Name(_UID, "DGPU")
    Name(_STR, Unicode ("Discrete Gpu Sensor"))
    Name(PTYP, 0x03)
    Name(CTYP,0)  // Mode
    // PFLG
    //   0 - Default, participant is on the main board
    //   1 - Participant device is on the docking station
    //   2 - Participant device is on the detachable base
    //   3 - Participant device is an external device (such as a USB device, Intel(R) Dynamic Tuning Technology does not support this type of device today)
    Name(PFLG, 0)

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
      If (LEqual(\S6DE,1)) {
        Return(0x0F)
      } Else {
        Return(0x00)
      }
    }

    // _TMP (Temperature)
    //
    // This control method returns the thermal zone's current operating temperature.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the current temperature of the thermal zone (in tenths of degrees Kelvin)
    //
    Method(_TMP, 0, Serialized)
    {
      If(\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Return(\_SB.IETM.C10K(\_SB.PC00.LPCB.H_EC.ECRD(RefOf(\_SB.PC00.LPCB.H_EC.TSR1))))
      } Else {
        Return(3000)
      }
    }

    // Number of Aux Trips available
    Name(PATC, 2)

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT0, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x0, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSLT)) // Sensor Low Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // PATx (Participant Programmable Auxiliary Trip) - Sets Aux Trip Point
    //
    // The PATx objects shall take a single integer parameter, in tenths of degree Kelvin, which
    // represents the temperature at which the device should notify the participant driver of
    // an auxiliary trip event. A PATx control method returns no value.
    //
    //  Arguments: (1)
    //    Arg0 - temperature in tenths of degree Kelvin
    //  Return Value:
    //    None
    //
    Method(PAT1, 1, Serialized)
    {
      If (\_SB.PC00.LPCB.H_EC.ECAV)
      {
        Store (Acquire(\_SB.PC00.LPCB.H_EC.PATM, 100),Local0)  // Save Acquire result so we can check for Mutex acquired
        If (LEqual(Local0, Zero))  // Check for Mutex acquired
        {
          Store(\_SB.IETM.K10C(Arg0),Local1)
          \_SB.PC00.LPCB.H_EC.ECWT(0x0, RefOf(\_SB.PC00.LPCB.H_EC.TSI)) // Select Thermal Sensor
          \_SB.PC00.LPCB.H_EC.ECWT(0x2, RefOf(\_SB.PC00.LPCB.H_EC.HYST)) // Thermal Sensor Hysteresis, 2 degrees
          \_SB.PC00.LPCB.H_EC.ECWT(Local1, RefOf(\_SB.PC00.LPCB.H_EC.TSHT)) // Sensor High Trip Point
          \_SB.PC00.LPCB.H_EC.ECMD(0x4A) // Set Trip point.
          Release(\_SB.PC00.LPCB.H_EC.PATM)
        }
      }
    }

    // Thermal Sensor Hysteresis, 2 degrees
    Name(GTSH, 20)

    Name(LSTM,0)  // Last temperature reported

    // _DTI (Device Temperature Indication)
    //
    // Conveys the temperature of a device's internal temperature sensor to the platform when a temperature trip point
    // is crossed or when a meaningful temperature change occurs.
    //
    // Arguments: (1)
    //   Arg0 - An Integer containing the current value of the temperature sensor (in tenths Kelvin)
    // Return Value:
    //   None
    //
    Method(_DTI, 1)
    {
      Store(Arg0,LSTM)
      Notify(\_SB.PC00.LPCB.H_EC.DGPU, 0x91) // notify the participant of a trip point change event
    }

    // _NTT (Notification Temperature Threshold)
    //
    // Returns the temperature change threshold for devices containing native temperature sensors to cause
    // evaluation of the _DTI object
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the temperature threshold in tenths of degrees Kelvin.
    //
    Method(_NTT, 0)
    {
      Return(2782)  // 5 degree Celcius, this could be a platform policy with setup item
    }

   // Default values for trip points for the validation purpose.
    Name (S6AC,60)  // Active0 trip point in celsius
    Name (S6A1,50)  // Active1 trip point in celsius
    Name (S6A2,40)  // Active2 trip point in celsius
    Name (S6PV,65)  // Passive trip point in celsius
    Name (S6CC,80)  // Critical trip point in celsius
    Name (S6C3,70)  // Critical s3 trip point in celsius
    Name (S6HP,75)  // Hot trip point in celsius
    Name (S6P2,0)   // Thermal Sampling Period

    // _TSP (Thermal Sampling Period)
    //
    // Sets the polling interval in 10ths of seconds. A value of 0 tells the driver to use interrupts.
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   An Integer containing the polling rate in tenths of seconds.
    //   A value of 0 will specify using interrupts through the ACPI notifications.
    //
    //   The granularity of the sampling period is 0.1 seconds. For example, if the sampling period is 30.0
    //   seconds, then _TSP needs to report 300; if the sampling period is 0.5 seconds, then it will report 5.
    //
    Method(_TSP,0,Serialized)
    {
      Return(SSP6)
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC0,0,Serialized)
    {
      Store(\_SB.IETM.CTOK(S6AC),Local1) // Active Cooling Policy
      If(LGreaterEqual(LSTM,Local1))
      {
        Return(Subtract(Local1,20)) // subtract 2 degrees which is the Hysteresis
      }
      Else
      {
        Return(Local1)
      }
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC1,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6A1))
    }

    // _ACx (Active Cooling)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the active cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_AC2,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6A2))
    }

    // _PSV (Passive)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the passive cooling temperature threshold in tenths of degrees Kelvin
    //
    Method(_PSV,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6PV)) // Passive Cooling Policy
    }

    // _CRT (Critical Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CRT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6CC))
    }

    // _CR3 (Critical Temperature for S3/CS)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    An Integer containing the critical temperature threshold in tenths of degrees Kelvin
    //
    Method(_CR3,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6C3))
    }

    // _HOT (Hot Temperature)
    //
    // This ACPI method is optional.
    // OEM/ODM can directly set the value on Intel(R) Dynamic Tuning Technology UI for the participant and then export the value to BIOS GDDV for storage.
    // The value programmed here is the default value used on Intel RVP for the validation purpose.
    // OEM/ODM can set a different default value for a specific platform if necessary.
    //
    //  Arguments: (0)
    //    None
    //  Return Value:
    //    The return value is an integer that represents the critical sleep threshold tenths of degrees Kelvin.
    //
    Method(_HOT,0,Serialized)
    {
      Return(\_SB.IETM.CTOK(S6HP))
    }

  } // End DGPU Device
}// end Scope(\_SB.PC00.LPCB.H_EC)

/** @file
  Intel ACPI Reference Code for Intel Dynamic Power Performance Management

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

Scope(\_SB.IETM)
{

   Name(TRT0, Package()    // TRT package when TFN1 is at 100% speed
   {
      // Source                           Target                    Influence  Period    Reserved
      Package(){\_SB.PC00.TCPU,           \_SB.SEN2, 40,        100,      0, 0, 0, 0},
      Package(){\_SB.PC00.LPCB.H_EC.CHRG, \_SB.SEN4, 20,        200,      0, 0, 0, 0}
    })

    // _TRT (Thermal Relationship Table)
    //
    // Arguments: (0)
    //   None
    // Return Value:
    //   A variable-length Package containing a list of Thermal Relationship Packages as described below.
    //
    // Return Value Information
    //   Package {
    //   ThermalRelationship[0] // Package
    //    ...
    //   ThermalRelationship[n] // Package
    //   }
    //
    Method(_TRT,,,,PkgObj)
    {
      Return(TRT0)

    } // End _TRT
}

/** @file
  Intel ACPI Reference Code for Intel Dynamic Power Performance Management

@copyright
  INTEL CONFIDENTIAL
  Copyright 2013 - 2019 Intel Corporation.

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

Scope(\_SB.IETM)
{

  // PTTL (Participant Temperature Tolerance Level)
  // This object evaluates to an integer representing the temperature range within which any change
  // in participant temperature is considered acceptable and no policy actions will be taken by the
  // policy. The temperature tolerance level is expressed in the units of 10s of Kelvin.
  //
  Name (PTTL, 20) // ToleranceLevel

  // Used by passive policy 2.0
  //
  //  Name (PSVT, Package()
  //  {
  //    0x80000000,     // Revision: 1 = true proportional limit, 2 = depth limit
  //    Package() {
  //      "Source",     // Source device: String
  //      "Target",     // Target device: String
  //      0x80000000,   // Priority: for use by passive policy 2.0
  //      0x80000000,   // Sampling Period: in 1/10 of seconds unit
  //      0x80000000,   // Passive Temp: Threshold(1/10 of K) at which Passive Policy 2.0 will take action
  //      0x80000000,   // Domain: type under the source that is controlled
  //      0x80000000,   // Control Knob: type of control knob that need to be exercised
  //      0x80000000,   // Control Value: Depth Limit or Target State which policy will jump to on a thermal condition(based on revision).
  //      0x80000000,   // Step size for this specific control knob
  //      0x80000000,   // Limit Coefficient: 1/10 of units, used with StepSize to control limiting action
  //      0x80000000,   // UnLimit Coefficient: 1/10 of units, used with StepSize to control unlimiting action
  //      0x80000000    // Reserved1
  //    }
  //  })
  Name (PSVT, Package()
  {
    2,
    Package(){\_SB.PC00.LPCB.H_EC.CHRG, \_SB.SEN3, 1, 200, 3182, 14, 0x000A0000, "MAX",   1, 10, 10, 0}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
    Package(){\_SB.PC00.LPCB.H_EC.CHRG, \_SB.SEN3, 1, 200, 3232, 14, 0x000A0000,     1,   1, 10, 10, 0}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
    Package(){\_SB.PC00.LPCB.H_EC.CHRG, \_SB.SEN3, 1, 200, 3282, 14, 0x000A0000,     2,   1, 10, 10, 0}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
    Package(){\_SB.PC00.LPCB.H_EC.CHRG, \_SB.SEN3, 1, 200, 3382, 14, 0x000A0000, "MIN",   1, 10, 10, 0}  //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
  })

}// end Scope(\_SB.IETM)

/** @file
  Intel ACPI Reference Code for Intel Dynamic Power Performance Management

@copyright
  INTEL CONFIDENTIAL
  Copyright 1999 - 2018 Intel Corporation.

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


Scope(\_SB.IETM)
{

    Name(ART1, Package()    // ART package when in Quiet Mode / Passive Cooling Mode
    {
      0, // Revision
      // Source                           Target                    Weight, AC0MaxLevel, AC1MaxLevel, AC21MaxLevel, AC31MaxLevel, AC41MaxLevel, AC51MaxLevel, AC61MaxLevel, AC71MaxLevel, AC81MaxLevel, AC91MaxLevel
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.PC00.TCPU,           100,             80,          60,           40,           30,           20,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF},
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN2, 100,             80,          60,           30,    0xFFFFFFFF,  0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN3, 100,     0xFFFFFFFF,  0xFFFFFFFF,   0xFFFFFFFF,           80,           60,           30,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN4, 100,             80,          60,           30,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN5, 100,             80,          60,           30,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
    })

    Name(ART0, Package()    // ART package when in Performance Mode / Active Cooling Mode
    {
      0,    // Revision
      // Source                           Target                    Weight, AC0MaxLevel, AC1MaxLevel, AC21MaxLevel, AC31MaxLevel, AC41MaxLevel, AC51MaxLevel, AC61MaxLevel, AC71MaxLevel, AC81MaxLevel, AC91MaxLevel
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.PC00.TCPU,           100,            100,          80,           50,           40,           30,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF},
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN2, 100,             80,          50,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN3, 100,     0xFFFFFFFF,  0xFFFFFFFF,   0xFFFFFFFF,          100,           80,           50,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN4, 100,            100,          80,           50,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}, //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      Package(){\_SB.PC00.LPCB.H_EC.TFN1, \_SB.SEN5, 100,            100,          80,           50,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF,   0xFFFFFFFF}  //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
    })

    // _ART (Active Cooling Relationship Table)
    //
    // Arguments:
    //   None
    // Return Value:
    //   A variable-length Package containing a Revision ID and a list of Active Relationship Packages as described below:
    //
    // Return Value Information
    //   Package {
    //   Revision, // Integer - Current revision is: 0
    //   ActiveRelationship[0] // Package
    //   ...
    //   ActiveRelationship[n] // Package
    //   }
    //
    Method(_ART,,,,PkgObj)
    {
      If(\_SB.SEN3.CTYP)
      {
        Return(ART1)
      } Else {
        Return(ART0)
      }
    } // End _ART
}

/** @file
  Intel ACPI Reference Code for Intel Dynamic Power Performance Management

@copyright
  INTEL CONFIDENTIAL
  Copyright 1999 - 2017 Intel Corporation.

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

Scope(\_SB.IETM)
{

    //
    // DPPM Passive Policy 2.0
    //
    Name (DP2P, Package ()
    {
      ToUUID("9E04115A-AE87-4D1C-9500-0F3E340BFE75")
    })

    //
    // DPPM Passive Policy 1.0
    //
    Name (DPSP, Package ()
    {
      ToUUID("42A441D6-AE6A-462B-A84B-4A8CE79027D3")
    })

    //
    // DPPM Active Policy 1.0
    //
    Name (DASP, Package ()
    {
      ToUUID("3A95C389-E4B8-4629-A526-C52C88626BAE")
    })

    //
    // DPPM Active Policy 2.0
    //
    Name (DA2P, Package ()
    {
      ToUUID("0E56FAB6-BDFC-4E8C-8246-40ECFD4D74EA")
    })

    //
    // DPPM Critical Policy
    //
    Name (DCSP, Package ()
    {
      ToUUID("97C68AE7-15FA-499c-B8C9-5DA81D606E0A")
    })

    //
    // Radio Frequency Interference Mitigation
    //
    Name (RFIP, Package ()
    {
      ToUUID("C4CE1849-243A-49F3-B8D5-F97002F38E6A")
    })

    //
    // Power Boss Policy
    //
    Name (POBP, Package ()
    {
      ToUUID("F5A35014-C209-46A4-993A-EB56DE7530A1")
    })

    //
    // Adaptive Performance Policy
    //
    Name (DAPP, Package ()
    {
      ToUUID("63BE270F-1C11-48fd-A6F7-3AF253FF3E2D")
    })

    //
    // Virtual Sensor Policy
    //
    Name (DVSP, Package ()
    {
      ToUUID("6ED722A7-9240-48a5-B479-31EEF723D7CF")
    })

    //
    // PID Policy
    //
    Name (DPID, Package ()
    {
      ToUUID("42496E14-BC1B-46E8-A798-CA915464426F")
    })


} // End Scope(\_SB.IETM)

/** @file
  Intel ACPI Reference Code for Intel(R) Dynamic Tuning Technology
  Used for driver debugging and validation.
@copyright
  INTEL CONFIDENTIAL
  Copyright 2017 - 2020 Intel Corporation.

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


Scope(\_SB.IETM)
{
  // TEVT (Trigger EvenT)
  // Used for Intel(R) Dynamic Tuning Technology driver debugging and validation
  // This function will generate an event of the event code as given in arg1 for the participant given in parameter arg0.
  // Arguments: (2)
  //   Arg0 - The device object name string.
  //   Arg1 - An Integer containing the notification code to be used in Notify.
  // Return Value:
  //   None
  //
  Method(TEVT,2,Serialized,,,{StrObj,IntObj})
  {
    Switch(Arg0)
    {
      case("IETM") {
        Notify(\_SB.IETM, Arg1) // Intel Extended Thermal Manager (Intel(R) Dynamic Tuning Technology Manager)
      }

      case("TCPU") {
        Notify(\_SB.PC00.TCPU, Arg1) // TCPU Participant (SA Thermal Device)
      }

      case("CHRG") {
        Notify(\_SB.PC00.LPCB.H_EC.CHRG, Arg1) // Charger Participant
      }

      case("TPCH") {
        Notify(\_SB.TPCH, Arg1) // PCH FIVR Participant
      }

      case("DGPU") {
        Notify(\_SB.PC00.LPCB.H_EC.DGPU, Arg1) // Sensor Participant
      }

      case("SEN2") {
        Notify(\_SB.SEN2, Arg1) // Sensor Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("SEN3") {
        Notify(\_SB.SEN3, Arg1) // Sensor Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("SEN4") {
        Notify(\_SB.SEN4, Arg1) // Sensor Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("SEN5") {
        Notify(\_SB.SEN5, Arg1) // Sensor Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("TFN1") {
        //-Notify(\_SB.PC00.LPCB.H_EC.TFN1, Arg1) // Fan Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("TFN2") {
        //-Notify(\_SB.PC00.LPCB.H_EC.TFN2, Arg1) // Fan Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("TFN3") {
        //-Notify(\_SB.PC00.LPCB.H_EC.TFN3, Arg1) // Fan Participant //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control +
      }

      case("TPWR") {
        Notify(\_SB.TPWR, Arg1) // Power Participant
      }
    }
  }

} // End Scope(\_SB.IETM)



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
                    0xE5,0x1F,0x94,0x00,0x00,0x00,0x00,0x02,0x00,0x00,0x00,0x40,0x30,0x38,0x30,0x33,
                    0x2D,0x61,0x67,0x64,0x64,0x76,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x4F,0x45,0x4D,0x20,
                    0x45,0x78,0x70,0x6F,0x72,0x74,0x65,0x64,0x20,0x44,0x61,0x74,0x61,0x56,0x61,0x75,
                    0x6C,0x74,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x59,0xEA,0x1F,0x30,
                    0x17,0x45,0x06,0x99,0x79,0xBB,0x87,0x52,0x43,0xC6,0x62,0xEE,0xE8,0x00,0x57,0x80,
                    0xA9,0x1E,0xC2,0xEC,0x22,0x4D,0x0F,0xAE,0x45,0x8C,0xE1,0xF6,0x43,0x04,0x00,0x00,
                    0x52,0x45,0x50,0x4F,0x5D,0x00,0x00,0x00,0x01,0x1B,0x39,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x72,0x87,0xCD,0xFF,0x6D,0x24,0x47,0xDB,0x3D,0x24,0x92,0xB4,0x16,0x6F,
                    0x45,0xD8,0xC3,0xF5,0x66,0x14,0x9F,0x22,0xD7,0xF7,0xDE,0x67,0x90,0x9A,0xA2,0x0D,
                    0x39,0x25,0xAD,0xC3,0x1A,0xAD,0x52,0x0B,0x75,0x38,0xE1,0xA4,0x14,0x43,0xBB,0xF9,
                    0xBB,0x64,0x06,0x86,0x15,0xFA,0x64,0xAD,0xFB,0xD4,0x01,0x87,0xE0,0x96,0x8E,0xDE,
                    0x22,0x80,0x0B,0xAA,0x1E,0x21,0xD4,0x02,0x11,0xB3,0x88,0x48,0x24,0x52,0x2E,0xFB,
                    0xEA,0x62,0xE2,0xAB,0x51,0x58,0x9B,0xC5,0xF2,0xA0,0x00,0x65,0x48,0x26,0x7C,0x36,
                    0xA9,0x2D,0x91,0x9D,0x90,0x46,0x2E,0x1C,0x7B,0xC7,0xCF,0xDC,0x9B,0xF9,0x25,0xD9,
                    0x0C,0xAD,0x5A,0xE6,0x78,0x25,0xBE,0x70,0x18,0x46,0x12,0x8D,0x07,0x14,0xF4,0x82,
                    0x33,0x88,0x16,0x40,0xF5,0xF8,0xFF,0xCA,0xC0,0xAA,0xE8,0xE5,0xA6,0xA4,0xD3,0xE1,
                    0xE7,0x6F,0x1D,0xEB,0xD2,0xDD,0x95,0xA4,0xA8,0x71,0xC0,0x14,0x30,0xE8,0xE1,0x3F,
                    0x1C,0xF8,0x28,0x62,0x85,0xD1,0x97,0xFA,0xBD,0xB3,0x6A,0xB5,0x8C,0x02,0x3C,0xA9,
                    0x3B,0x97,0x55,0x46,0xC5,0x17,0x0C,0x7E,0xD4,0x48,0x0F,0xA4,0x8D,0xEA,0x7B,0xC3,
                    0x5C,0xEB,0x4A,0x68,0xD5,0x9D,0x2A,0xCD,0xAD,0xB4,0x92,0x85,0x7E,0x33,0x17,0x20,
                    0xAC,0x58,0x5A,0x8F,0x58,0x98,0x48,0x69,0xB9,0x97,0xDD,0x3B,0x85,0xAE,0xFC,0x09,
                    0x22,0x75,0xA8,0x66,0x49,0x3D,0x97,0xA7,0xF8,0x20,0x54,0xD4,0x40,0x04,0xA7,0x1B,
                    0x67,0x6A,0xF9,0xA7,0xA3,0x08,0x18,0x7A,0x05,0x93,0x04,0x76,0xB2,0x91,0x1D,0xA6,
                    0x10,0xC2,0x5A,0x16,0xAD,0x4D,0xD7,0x4E,0x2B,0x6B,0x15,0xA3,0xCD,0x47,0x45,0xA1,
                    0xD9,0x50,0xA2,0x83,0x99,0x3E,0x44,0xC6,0xD2,0xEC,0xA6,0x3B,0xEC,0xF4,0x29,0xD9,
                    0xD9,0x2A,0x99,0x71,0xD0,0x06,0x15,0x73,0x90,0xA4,0xFB,0x8C,0x99,0xC1,0x83,0x7E,
                    0x20,0x90,0x7C,0xCA,0xB4,0xDA,0xCB,0x08,0xED,0xF4,0x5E,0xFC,0xD6,0xB0,0xA2,0x5A,
                    0x36,0x57,0x6F,0xD3,0x1A,0xD8,0xDB,0x8D,0x93,0x98,0x60,0xB4,0x4F,0x91,0xD9,0xFD,
                    0x64,0x42,0x6C,0x61,0xA4,0x60,0x04,0x2B,0x08,0x6F,0x0A,0xD3,0x8A,0x3D,0x1B,0x41,
                    0x17,0x8E,0xA4,0x14,0x9C,0x95,0x90,0xCD,0xDC,0x62,0xBA,0x5B,0x43,0x0A,0x3B,0xB4,
                    0x7F,0xC5,0x7E,0x37,0xF2,0xD0,0xE1,0xCC,0xF8,0x8D,0xD4,0x0A,0x97,0xF6,0x8F,0x0D,
                    0xC1,0x48,0xEA,0xF4,0xC3,0xF1,0x44,0xA6,0x3F,0x3F,0xA3,0x37,0x6F,0xAE,0x9C,0x43,
                    0x77,0xD9,0x42,0xEA,0x13,0x6B,0xDF,0xD6,0x32,0xC0,0xC0,0xD7,0x22,0xE1,0xDB,0x24,
                    0x59,0x98,0xFA,0xB4,0x13,0x3B,0xFC,0x34,0xB1,0xA5,0xB5,0xC8,0xD6,0x23,0x7B,0x70,
                    0xA0,0x8B,0x33,0xE2,0x54,0x1E,0xBD,0x70,0x93,0xAA,0x26,0xDF,0x73,0x4E,0x56,0x75,
                    0xE6,0x6B,0x9F,0xC3,0x6C,0x36,0x9A,0x9B,0xFD,0x57,0xD8,0x03,0x82,0xBE,0x72,0x34,
                    0x42,0xCF,0x92,0xFC,0x94,0x82,0xD4,0xCE,0x93,0x13,0x3A,0x6D,0x74,0x4B,0xF6,0xA0,
                    0x2E,0x30,0xC9,0x5C,0x98,0xE0,0xF9,0xE6,0xE0,0x33,0x02,0x69,0x18,0xF0,0x10,0x4F,
                    0xC9,0x25,0x8A,0x71,0x6A,0xB3,0xAB,0xDC,0x2B,0x3A,0x3F,0xDC,0xEF,0xB7,0xB6,0x0E,
                    0x76,0x67,0x3E,0xF9,0xD8,0x8A,0xBC,0x5D,0x06,0x83,0xB9,0xEC,0xAA,0xF0,0x97,0xB4,
                    0x0E,0x65,0x66,0x8D,0x3F,0x90,0xBE,0x7F,0xCF,0xBB,0xEC,0x4E,0x6D,0xC1,0x4E,0x79,
                    0xE5,0xB8,0x88,0xE6,0xA3,0xEC,0x5A,0xAD,0x84,0xDF,0xA6,0x6E,0xC6,0xC7,0x64,0xE8,
                    0xD4,0x1E,0xBB,0xF5,0x6C,0x98,0x4B,0xE6,0x29,0xA4,0x7A,0x8E,0x33,0x63,0x8E,0xC4,
                    0x2C,0x3A,0x00,0x83,0x80,0xB8,0x6E,0x35,0xC9,0x79,0x0D,0x33,0xFA,0x28,0x28,0xE1,
                    0x1E,0x8A,0x3A,0xF3,0x82,0x4E,0x8F,0x4F,0xEA,0x01,0x0F,0x58,0xA4,0xC1,0xF7,0xEA,
                    0xFF,0xC2,0x02,0x6F,0xF7,0x17,0xB5,0x94,0x0E,0xAE,0x9A,0xFB,0x8E,0x4C,0x6F,0x48,
                    0x2B,0xEB,0xF8,0x9C,0x4C,0x85,0x8E,0x77,0x0B,0x26,0x1C,0xCC,0x86,0xC3,0x4D,0xC0,
                    0x02,0x2E,0xE1,0x17,0x4F,0xC0,0x93,0x4E,0x98,0x7B,0x96,0x5C,0x5F,0x4F,0xF2,0x16,
                    0xE6,0xBE,0x34,0x66,0x83,0x2A,0x5C,0x64,0xD6,0x3F,0x15,0xC8,0xF6,0x35,0x40,0x50,
                    0x14,0x82,0x06,0x03,0x6D,0xAF,0xDE,0x28,0x8C,0xBD,0x5B,0x8B,0x5D,0xD1,0x7F,0xF9,
                    0xAE,0x42,0x52,0x93,0x43,0xB2,0x83,0xFD,0x91,0xED,0x2C,0xB6,0x6E,0x4C,0x22,0x5E,
                    0x93,0x5A,0x4F,0x2A,0xD1,0x3B,0xEA,0x22,0x8F,0xFF,0xFF,0x6B,0x71,0x01,0xBC,0x89,
                    0x72,0x79,0x34,0xFC,0x22,0x5E,0xA3,0x29,0x72,0xC2,0xB2,0x59,0xF6,0xEE,0xD9,0x17,
                    0x9E,0x52,0xF8,0xE0,0xAE,0x7D,0x2A,0x84,0xDC,0x17,0xDB,0x82,0x3D,0x4E,0xD7,0xC4,
                    0x48,0xC3,0xAE,0xAB,0xF0,0x7F,0xC7,0xC3,0x09,0xBC,0x8F,0x80,0x60,0xFB,0x48,0x88,
                    0xDB,0x13,0x49,0x8A,0x0F,0x6B,0x13,0x0E,0x1E,0x42,0xD9,0xDA,0x53,0x8B,0x99,0x9C,
                    0x68,0x78,0x3D,0x29,0x01,0xB8,0x3B,0xCF,0xF8,0x7E,0x62,0xC5,0x72,0x6D,0x9A,0x11,
                    0x5F,0x9A,0xBC,0xD5,0x33,0x59,0xEE,0x59,0x86,0x1C,0xC6,0x7A,0x78,0x24,0x94,0x6B,
                    0x49,0x0B,0x33,0x25,0x44,0xDB,0x98,0xAC,0x11,0xB0,0x0A,0x7F,0x2F,0x06,0x11,0xFF,
                    0x0A,0x21,0x01,0x43,0x72,0xD7,0xD7,0x2D,0x69,0x54,0x01,0xE4,0x71,0x00,0xDF,0x4A,
                    0x75,0xA5,0x98,0x20,0x8B,0x29,0xF6,0x15,0x29,0x51,0x23,0x94,0x41,0x03,0xF7,0xD8,
                    0x7F,0xB3,0x2B,0x84,0x10,0x52,0x4A,0xD4,0x09,0xB0,0x3C,0xB8,0x62,0x46,0x0D,0x5F,
                    0x00,0xFF,0x54,0x02,0xF0,0xAB,0x5D,0x7D,0x81,0x20,0x5F,0xBA,0xD1,0xDA,0xF7,0x32,
                    0xCD,0xC5,0x60,0x78,0xC3,0x7F,0x24,0x74,0x50,0x90,0x1F,0xB0,0x51,0x7B,0x53,0x59,
                    0x00,0x32,0x33,0xA1,0x25,0xE8,0x10,0xA3,0x8F,0x94,0xAF,0xC3,0xE9,0xD2,0x9B,0x95,
                    0x51,0x69,0x14,0x61,0x32,0xC5,0xB3,0xD1,0x98,0x66,0xDE,0x0A,0xEA,0xA4,0xFF,0xE7,
                    0x57,0x47,0x45,0xD3,0x87,0x8D,0x9C,0xD1,0x92,0x91,0xA7,0xA0,0x12,0x1C,0xF2,0xDD,
                    0xCE,0x6C,0x3F,0x10,0x9C,0x92,0x40,0x45,0x0E,0x16,0x8E,0x6C,0x86,0xC9,0xEA,0x05,
                    0x38,0xB0,0xB8,0xE5,0xC5,0xDE,0xD9,0x39,0x16,0x04,0x8B,0x1D,0xA0,0x7F,0xFE,0x7F,
                    0x63,0x47,0xCF,0x9D,0xE2,0x49,0xC8,0xB6,0x43,0x4C,0x44,0xBE,0x33,0xC6,0x30,0xF3,
                    0x2D,0xD5,0x2A,0xA5,0x9C,0x59,0x35,0x46,0x78,0x2B,0x48,0x7C,0x98,0x72,0x74,0xCA,
                    0xFB,0xD5,0xA6,0x9A,0xAA,0x0B,0x6C,0xDF,0x77,0x12,0x56,0x12,0xF1,0x29,0x7C,0xB2,
                    0x0D,0xE7,0xD0,0x4F,0xBE,0x19,0x35,0x03,0x0A,0x5F,0x12,0xBF,0xC6,0xD5,0xB0,0x65,
                    0xB1,0xED,0x76,0x60,0x71,0x1A,0x5D,0x63,0xAF,0x4F,0xCC,0xB6,0x7E,0x07,0x77,0x8E,
                    0xB8,0x29,0xD2,0x9A,0x35,0x36,0xC2
                    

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
                    0xE5,0x1F,0x94,0x00,0x00,0x00,0x00,0x02,0x00,0x00,0x00,0x40,0x67,0x64,0x64,0x76,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x4F,0x45,0x4D,0x20,
                    0x45,0x78,0x70,0x6F,0x72,0x74,0x65,0x64,0x20,0x44,0x61,0x74,0x61,0x56,0x61,0x75,
                    0x6C,0x74,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x53,0x6C,0xAF,0x1C,
                    0x77,0xBE,0x91,0x61,0x48,0x4A,0x77,0x36,0xB0,0xC7,0x68,0x29,0x0B,0x87,0xFC,0xFB,
                    0x79,0xE2,0xB5,0xA6,0x8E,0xEE,0x32,0x80,0xBB,0xAE,0xAA,0xC8,0x42,0x04,0x00,0x00,
                    0x52,0x45,0x50,0x4F,0x5D,0x00,0x00,0x00,0x01,0x1B,0x39,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x72,0x87,0xCD,0xFF,0x6D,0x24,0x47,0xDB,0x3D,0x24,0x92,0xB4,0x16,0x6F,
                    0x45,0xD8,0xC3,0xF5,0x66,0x14,0x9F,0x22,0xD7,0xF7,0xDE,0x67,0x90,0x9A,0xA2,0x0D,
                    0x39,0x25,0xAD,0xC3,0x1A,0xAD,0x52,0x0B,0x75,0x38,0xE1,0xA4,0x14,0x41,0x1D,0x90,
                    0xB6,0xCE,0x5E,0xAC,0xC4,0x88,0x5D,0xEC,0xEE,0xE3,0x9B,0x7A,0x01,0x37,0x62,0x59,
                    0xC5,0x51,0x08,0x5B,0xD6,0xBC,0xF9,0xA5,0xDB,0xC5,0x7F,0xE9,0xAB,0x38,0xA0,0x0B,
                    0xF1,0xF9,0x45,0x10,0x7F,0x82,0xDC,0x60,0x30,0x72,0x10,0xE8,0x46,0x23,0x7A,0x59,
                    0xE5,0x2B,0xC0,0x87,0x6E,0x36,0x9D,0xEF,0x06,0x93,0x0C,0x8C,0x60,0x12,0x13,0x3C,
                    0x51,0x3E,0xA2,0xD1,0x85,0x61,0x42,0xB6,0xA1,0x98,0x49,0xE6,0x6E,0xA0,0xCB,0x65,
                    0x43,0xBE,0x42,0x9D,0x50,0x5B,0xBA,0x3F,0x1C,0x4B,0x1C,0x82,0xDB,0xD4,0xA3,0x60,
                    0x0A,0x75,0x6C,0x36,0x11,0x25,0x14,0x90,0xA5,0x25,0x32,0xB5,0xDE,0x44,0x97,0xBF,
                    0xFB,0x13,0x65,0xBF,0xB3,0xAD,0xCA,0xA8,0xCC,0xB0,0xA2,0xB6,0x0E,0xAB,0x6E,0xC6,
                    0x21,0x8F,0x9A,0x7C,0x2B,0xC2,0x45,0x14,0x39,0x6F,0xFD,0xB3,0x8E,0x84,0x23,0xAE,
                    0x49,0xE8,0x1B,0x75,0x91,0xD4,0x8E,0x37,0x77,0xED,0xEF,0xE7,0x87,0x10,0xDF,0x29,
                    0xE4,0x5E,0x7C,0x1E,0xE7,0xD1,0x6F,0xA6,0xAD,0xF7,0x50,0x72,0x8A,0x87,0xFD,0xA2,
                    0xBE,0xA6,0x98,0xDF,0xD5,0x27,0xEC,0x7F,0x20,0x61,0xE6,0x80,0xCA,0x4B,0xA4,0xD8,
                    0x93,0x6D,0x86,0xCC,0x64,0xA4,0x43,0x2A,0x22,0xA1,0xA8,0x58,0xE4,0xB1,0x2C,0x9A,
                    0xCE,0xA7,0x38,0x06,0x2C,0xCC,0x08,0x31,0xD1,0x42,0xCE,0x3F,0x7C,0x7A,0x1D,0x21,
                    0xC4,0x61,0xBE,0xE9,0xC0,0x02,0xEE,0x66,0x7D,0x88,0xAE,0x08,0xA2,0x69,0xF8,0x0D,
                    0xFA,0x8C,0x07,0x0F,0xEB,0xD7,0xBD,0xCD,0x84,0x2A,0x55,0x8D,0xAB,0x14,0x6E,0x4C,
                    0xA5,0x30,0xE2,0x4C,0xBB,0xBA,0x31,0xA1,0x40,0x0E,0xA5,0x78,0x26,0x26,0x50,0x7A,
                    0xC5,0x01,0xAD,0xFD,0x7E,0xC4,0x86,0xAF,0xBA,0xBA,0x5F,0xBA,0x7A,0x22,0x31,0x64,
                    0xD9,0xEB,0xB4,0xBF,0x50,0x10,0xBF,0x4C,0xC9,0xFB,0x71,0x5C,0xD1,0x87,0xEA,0xB2,
                    0x05,0x04,0xDC,0x39,0xE7,0x5F,0x2C,0x4E,0xE7,0xC0,0xEF,0xC5,0xC6,0x5F,0x26,0xB2,
                    0xD3,0x2C,0x2B,0x55,0xEC,0x7A,0xC8,0x3A,0x20,0xEA,0x12,0xD9,0xCA,0xA3,0x7D,0x41,
                    0x2D,0xBE,0x46,0x86,0x82,0xA8,0x45,0x8D,0x79,0x9F,0x2B,0xF2,0xAC,0x11,0x0A,0x45,
                    0x9F,0x47,0x58,0x18,0x45,0xBF,0x5B,0x2C,0x99,0x2E,0x7A,0x5E,0xC0,0x5E,0x26,0xE5,
                    0x44,0x37,0x1D,0xA0,0x36,0xE4,0x2B,0x27,0xC1,0x2B,0xD9,0x70,0xEF,0x9C,0xA4,0x84,
                    0x03,0xB0,0xC6,0x65,0x70,0x2D,0x0F,0x2B,0x0B,0xCC,0x0D,0x30,0x4C,0xE8,0xAC,0x48,
                    0xE6,0x9D,0xC5,0x57,0xC8,0x55,0x6C,0x2F,0x05,0x15,0x25,0x9B,0x54,0xD8,0xBE,0xAF,
                    0x62,0x18,0x01,0xAB,0xED,0xDC,0x76,0xFF,0xAB,0x6C,0x00,0xC1,0xDE,0xD4,0x98,0xB6,
                    0x1E,0xBF,0xB3,0x78,0x1A,0xD5,0x50,0xCE,0x48,0x3B,0x74,0xF9,0x87,0xD3,0xA5,0x9F,
                    0x17,0x42,0x2A,0x14,0x19,0x35,0x9E,0x27,0xCF,0x6F,0xB0,0x15,0x63,0x14,0x71,0x72,
                    0x10,0xCF,0xA4,0xB3,0x41,0x81,0xD2,0xE3,0xD4,0x8F,0x94,0x7F,0x68,0x19,0xEA,0x37,
                    0xE5,0xAB,0xD4,0x06,0xAB,0x4A,0x46,0xD0,0xBE,0xA9,0x26,0x4E,0x5F,0x63,0x5A,0x05,
                    0x19,0xD7,0x82,0xAB,0xA0,0x85,0x5E,0x19,0x4A,0xBD,0x79,0xDB,0xDE,0x16,0xC6,0x0B,
                    0xA0,0x37,0xC6,0x7B,0x58,0xF9,0x03,0x67,0x46,0x74,0x79,0x8B,0x66,0x29,0xA3,0x9C,
                    0x2C,0x07,0xF0,0xBF,0xD7,0x62,0x2C,0x71,0x49,0xAA,0xC0,0x6C,0x35,0x64,0x0B,0xDE,
                    0x00,0x10,0x3A,0x87,0xFD,0xE8,0x6F,0x2D,0x86,0x5B,0xFD,0x72,0x73,0x47,0x24,0xEE,
                    0x2B,0xF0,0xF1,0x8B,0x2C,0xC0,0x87,0x6C,0x31,0xCB,0x56,0xC8,0x7B,0xEF,0x48,0x3E,
                    0x82,0x7E,0x87,0x39,0x5C,0x5D,0x40,0xAD,0xA7,0x5C,0x81,0xAD,0x68,0xD5,0xE2,0x21,
                    0xC8,0x09,0x6C,0x59,0x79,0xA0,0xF0,0xB0,0x18,0xA1,0xD6,0x77,0xF4,0x6F,0xEE,0x57,
                    0x37,0xA4,0xBF,0xA9,0x1E,0x51,0x76,0xF5,0x4E,0x09,0x08,0x78,0x32,0xE9,0x8E,0xC9,
                    0xDC,0x10,0xB7,0xB1,0x16,0xE5,0xC0,0x00,0x7C,0xAE,0x25,0xFE,0xA3,0x6A,0x84,0x48,
                    0x93,0x7A,0xD8,0x4E,0xA3,0xDD,0x88,0xC5,0x98,0xEC,0x13,0xDF,0xB0,0x8E,0x21,0x17,
                    0xED,0xC2,0x0C,0x48,0xA3,0x00,0x8A,0x67,0xED,0x95,0x7B,0xF8,0x16,0xAF,0x22,0x38,
                    0x30,0xCA,0xB5,0xEE,0x07,0x49,0x76,0x41,0xBA,0xB8,0x9B,0x02,0xFA,0x63,0xB6,0xBC,
                    0xB0,0x71,0x27,0xDD,0x27,0xCD,0x2C,0x6B,0x04,0x3D,0x59,0x95,0x88,0x74,0xDC,0xB7,
                    0x0D,0x89,0xEC,0x03,0x73,0x47,0x09,0x5C,0xBA,0x6A,0x18,0xA7,0xFA,0x33,0x31,0x40,
                    0x0B,0xF9,0xD4,0xC9,0xEB,0xF5,0xA4,0x9D,0xD2,0xC0,0xAC,0xF2,0xC8,0xE3,0xD8,0x82,
                    0xB3,0x9C,0x1D,0x68,0xDF,0x46,0x45,0x6F,0xF9,0x89,0x52,0x19,0xCB,0x9E,0xC5,0x3F,
                    0x24,0x15,0x9E,0x52,0x36,0x67,0xF5,0x70,0xFC,0x09,0xA4,0xC3,0x1D,0xD5,0x8E,0x05,
                    0xFC,0x23,0x9D,0xF1,0xBD,0x0B,0x5E,0x6D,0xD5,0xC3,0x52,0xE2,0x9B,0x35,0x12,0xF1,
                    0x06,0x3C,0x7E,0xC5,0x14,0x90,0x4D,0x52,0xAE,0x38,0xAC,0x23,0x50,0xA4,0x36,0x3A,
                    0x9A,0x0B,0xFA,0xDE,0x8D,0x53,0xFB,0x7F,0x2E,0x46,0xA2,0xAF,0x55,0x33,0xE6,0x70,
                    0x4F,0xB2,0xB3,0x2D,0xC1,0x41,0xF6,0xC7,0x70,0xDF,0x2B,0xD8,0x51,0x0C,0x89,0x44,
                    0x4B,0x24,0x63,0x01,0x51,0xA2,0xBC,0xBB,0xE4,0x80,0x16,0x45,0xC0,0xAC,0xD7,0x10,
                    0x23,0xD8,0xFB,0xCF,0x21,0x7F,0x11,0x8E,0x9C,0x1B,0x10,0x62,0xB3,0x48,0x34,0x86,
                    0x0A,0x8E,0x0F,0x58,0x4C,0xB1,0xB0,0xF7,0xE4,0x89,0xFE,0xA3,0xEE,0xEF,0x9F,0x78,
                    0x3D,0xAB,0xB6,0x4E,0x54,0x84,0x42,0xC2,0x37,0xB2,0x7E,0xE8,0x41,0xAB,0xE8,0x39,
                    0x53,0xB5,0x03,0x48,0x99,0x11,0x45,0xAF,0xBE,0x53,0x42,0xBF,0xB0,0x61,0x1E,0xC3,
                    0x82,0xA4,0x92,0xC2,0xB4,0x91,0xD2,0xC6,0x10,0x0E,0xE6,0x65,0x8D,0x6A,0xDA,0xA0,
                    0x98,0x51,0x6D,0xEA,0xF3,0xEA,0x6A,0x26,0x38,0xE9,0xBD,0x4F,0x7B,0xDD,0xAC,0xD4,
                    0x21,0x3D,0xF1,0x8C,0xD0,0x98,0xE1,0x5D,0x65,0xCF,0x60,0xDB,0xEF,0x35,0x03,0x52,
                    0x6E,0x12,0x36,0xD1,0x42,0x25,0x4A,0x87,0xC2,0xEF,0xBA,0x5B,0x3F,0x74,0xD4,0xC3,
                    0x0F,0x01,0x6F,0x22,0xA6,0xFB,0x08,0xB9,0x50,0x77,0xDB,0x5C,0x44,0xDE,0xB4,0x38,
                    0x47,0x4B,0xF5,0x72,0x41,0x44,0x52,0xF3,0x6F,0x5A,0x32,0x00,0x61,0x67,0xD0,0xD3,
                    0xF0,0x50,0xEE,0xE2,0x16,0x3F,0xEA,0xD4,0x41,0x49,0xF8,0x93,0xB2,0xC0,0xFB,0x50,
                    0x36,0xEB,0xA9,0xA3,0x73,0x0A
                    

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
                    0xE5,0x1F,0x94,0x00,0x00,0x00,0x00,0x02,0x00,0x00,0x00,0x40,0x67,0x64,0x64,0x76,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x4F,0x45,0x4D,0x20,
                    0x45,0x78,0x70,0x6F,0x72,0x74,0x65,0x64,0x20,0x44,0x61,0x74,0x61,0x56,0x61,0x75,
                    0x6C,0x74,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x53,0x6C,0xAF,0x1C,
                    0x77,0xBE,0x91,0x61,0x48,0x4A,0x77,0x36,0xB0,0xC7,0x68,0x29,0x0B,0x87,0xFC,0xFB,
                    0x79,0xE2,0xB5,0xA6,0x8E,0xEE,0x32,0x80,0xBB,0xAE,0xAA,0xC8,0x42,0x04,0x00,0x00,
                    0x52,0x45,0x50,0x4F,0x5D,0x00,0x00,0x00,0x01,0x1B,0x39,0x00,0x00,0x00,0x00,0x00,
                    0x00,0x00,0x72,0x87,0xCD,0xFF,0x6D,0x24,0x47,0xDB,0x3D,0x24,0x92,0xB4,0x16,0x6F,
                    0x45,0xD8,0xC3,0xF5,0x66,0x14,0x9F,0x22,0xD7,0xF7,0xDE,0x67,0x90,0x9A,0xA2,0x0D,
                    0x39,0x25,0xAD,0xC3,0x1A,0xAD,0x52,0x0B,0x75,0x38,0xE1,0xA4,0x14,0x41,0x1D,0x90,
                    0xB6,0xCE,0x5E,0xAC,0xC4,0x88,0x5D,0xEC,0xEE,0xE3,0x9B,0x7A,0x01,0x37,0x62,0x59,
                    0xC5,0x51,0x08,0x5B,0xD6,0xBC,0xF9,0xA5,0xDB,0xC5,0x7F,0xE9,0xAB,0x38,0xA0,0x0B,
                    0xF1,0xF9,0x45,0x10,0x7F,0x82,0xDC,0x60,0x30,0x72,0x10,0xE8,0x46,0x23,0x7A,0x59,
                    0xE5,0x2B,0xC0,0x87,0x6E,0x36,0x9D,0xEF,0x06,0x93,0x0C,0x8C,0x60,0x12,0x13,0x3C,
                    0x51,0x3E,0xA2,0xD1,0x85,0x61,0x42,0xB6,0xA1,0x98,0x49,0xE6,0x6E,0xA0,0xCB,0x65,
                    0x43,0xBE,0x42,0x9D,0x50,0x5B,0xBA,0x3F,0x1C,0x4B,0x1C,0x82,0xDB,0xD4,0xA3,0x60,
                    0x0A,0x75,0x6C,0x36,0x11,0x25,0x14,0x90,0xA5,0x25,0x32,0xB5,0xDE,0x44,0x97,0xBF,
                    0xFB,0x13,0x65,0xBF,0xB3,0xAD,0xCA,0xA8,0xCC,0xB0,0xA2,0xB6,0x0E,0xAB,0x6E,0xC6,
                    0x21,0x8F,0x9A,0x7C,0x2B,0xC2,0x45,0x14,0x39,0x6F,0xFD,0xB3,0x8E,0x84,0x23,0xAE,
                    0x49,0xE8,0x1B,0x75,0x91,0xD4,0x8E,0x37,0x77,0xED,0xEF,0xE7,0x87,0x10,0xDF,0x29,
                    0xE4,0x5E,0x7C,0x1E,0xE7,0xD1,0x6F,0xA6,0xAD,0xF7,0x50,0x72,0x8A,0x87,0xFD,0xA2,
                    0xBE,0xA6,0x98,0xDF,0xD5,0x27,0xEC,0x7F,0x20,0x61,0xE6,0x80,0xCA,0x4B,0xA4,0xD8,
                    0x93,0x6D,0x86,0xCC,0x64,0xA4,0x43,0x2A,0x22,0xA1,0xA8,0x58,0xE4,0xB1,0x2C,0x9A,
                    0xCE,0xA7,0x38,0x06,0x2C,0xCC,0x08,0x31,0xD1,0x42,0xCE,0x3F,0x7C,0x7A,0x1D,0x21,
                    0xC4,0x61,0xBE,0xE9,0xC0,0x02,0xEE,0x66,0x7D,0x88,0xAE,0x08,0xA2,0x69,0xF8,0x0D,
                    0xFA,0x8C,0x07,0x0F,0xEB,0xD7,0xBD,0xCD,0x84,0x2A,0x55,0x8D,0xAB,0x14,0x6E,0x4C,
                    0xA5,0x30,0xE2,0x4C,0xBB,0xBA,0x31,0xA1,0x40,0x0E,0xA5,0x78,0x26,0x26,0x50,0x7A,
                    0xC5,0x01,0xAD,0xFD,0x7E,0xC4,0x86,0xAF,0xBA,0xBA,0x5F,0xBA,0x7A,0x22,0x31,0x64,
                    0xD9,0xEB,0xB4,0xBF,0x50,0x10,0xBF,0x4C,0xC9,0xFB,0x71,0x5C,0xD1,0x87,0xEA,0xB2,
                    0x05,0x04,0xDC,0x39,0xE7,0x5F,0x2C,0x4E,0xE7,0xC0,0xEF,0xC5,0xC6,0x5F,0x26,0xB2,
                    0xD3,0x2C,0x2B,0x55,0xEC,0x7A,0xC8,0x3A,0x20,0xEA,0x12,0xD9,0xCA,0xA3,0x7D,0x41,
                    0x2D,0xBE,0x46,0x86,0x82,0xA8,0x45,0x8D,0x79,0x9F,0x2B,0xF2,0xAC,0x11,0x0A,0x45,
                    0x9F,0x47,0x58,0x18,0x45,0xBF,0x5B,0x2C,0x99,0x2E,0x7A,0x5E,0xC0,0x5E,0x26,0xE5,
                    0x44,0x37,0x1D,0xA0,0x36,0xE4,0x2B,0x27,0xC1,0x2B,0xD9,0x70,0xEF,0x9C,0xA4,0x84,
                    0x03,0xB0,0xC6,0x65,0x70,0x2D,0x0F,0x2B,0x0B,0xCC,0x0D,0x30,0x4C,0xE8,0xAC,0x48,
                    0xE6,0x9D,0xC5,0x57,0xC8,0x55,0x6C,0x2F,0x05,0x15,0x25,0x9B,0x54,0xD8,0xBE,0xAF,
                    0x62,0x18,0x01,0xAB,0xED,0xDC,0x76,0xFF,0xAB,0x6C,0x00,0xC1,0xDE,0xD4,0x98,0xB6,
                    0x1E,0xBF,0xB3,0x78,0x1A,0xD5,0x50,0xCE,0x48,0x3B,0x74,0xF9,0x87,0xD3,0xA5,0x9F,
                    0x17,0x42,0x2A,0x14,0x19,0x35,0x9E,0x27,0xCF,0x6F,0xB0,0x15,0x63,0x14,0x71,0x72,
                    0x10,0xCF,0xA4,0xB3,0x41,0x81,0xD2,0xE3,0xD4,0x8F,0x94,0x7F,0x68,0x19,0xEA,0x37,
                    0xE5,0xAB,0xD4,0x06,0xAB,0x4A,0x46,0xD0,0xBE,0xA9,0x26,0x4E,0x5F,0x63,0x5A,0x05,
                    0x19,0xD7,0x82,0xAB,0xA0,0x85,0x5E,0x19,0x4A,0xBD,0x79,0xDB,0xDE,0x16,0xC6,0x0B,
                    0xA0,0x37,0xC6,0x7B,0x58,0xF9,0x03,0x67,0x46,0x74,0x79,0x8B,0x66,0x29,0xA3,0x9C,
                    0x2C,0x07,0xF0,0xBF,0xD7,0x62,0x2C,0x71,0x49,0xAA,0xC0,0x6C,0x35,0x64,0x0B,0xDE,
                    0x00,0x10,0x3A,0x87,0xFD,0xE8,0x6F,0x2D,0x86,0x5B,0xFD,0x72,0x73,0x47,0x24,0xEE,
                    0x2B,0xF0,0xF1,0x8B,0x2C,0xC0,0x87,0x6C,0x31,0xCB,0x56,0xC8,0x7B,0xEF,0x48,0x3E,
                    0x82,0x7E,0x87,0x39,0x5C,0x5D,0x40,0xAD,0xA7,0x5C,0x81,0xAD,0x68,0xD5,0xE2,0x21,
                    0xC8,0x09,0x6C,0x59,0x79,0xA0,0xF0,0xB0,0x18,0xA1,0xD6,0x77,0xF4,0x6F,0xEE,0x57,
                    0x37,0xA4,0xBF,0xA9,0x1E,0x51,0x76,0xF5,0x4E,0x09,0x08,0x78,0x32,0xE9,0x8E,0xC9,
                    0xDC,0x10,0xB7,0xB1,0x16,0xE5,0xC0,0x00,0x7C,0xAE,0x25,0xFE,0xA3,0x6A,0x84,0x48,
                    0x93,0x7A,0xD8,0x4E,0xA3,0xDD,0x88,0xC5,0x98,0xEC,0x13,0xDF,0xB0,0x8E,0x21,0x17,
                    0xED,0xC2,0x0C,0x48,0xA3,0x00,0x8A,0x67,0xED,0x95,0x7B,0xF8,0x16,0xAF,0x22,0x38,
                    0x30,0xCA,0xB5,0xEE,0x07,0x49,0x76,0x41,0xBA,0xB8,0x9B,0x02,0xFA,0x63,0xB6,0xBC,
                    0xB0,0x71,0x27,0xDD,0x27,0xCD,0x2C,0x6B,0x04,0x3D,0x59,0x95,0x88,0x74,0xDC,0xB7,
                    0x0D,0x89,0xEC,0x03,0x73,0x47,0x09,0x5C,0xBA,0x6A,0x18,0xA7,0xFA,0x33,0x31,0x40,
                    0x0B,0xF9,0xD4,0xC9,0xEB,0xF5,0xA4,0x9D,0xD2,0xC0,0xAC,0xF2,0xC8,0xE3,0xD8,0x82,
                    0xB3,0x9C,0x1D,0x68,0xDF,0x46,0x45,0x6F,0xF9,0x89,0x52,0x19,0xCB,0x9E,0xC5,0x3F,
                    0x24,0x15,0x9E,0x52,0x36,0x67,0xF5,0x70,0xFC,0x09,0xA4,0xC3,0x1D,0xD5,0x8E,0x05,
                    0xFC,0x23,0x9D,0xF1,0xBD,0x0B,0x5E,0x6D,0xD5,0xC3,0x52,0xE2,0x9B,0x35,0x12,0xF1,
                    0x06,0x3C,0x7E,0xC5,0x14,0x90,0x4D,0x52,0xAE,0x38,0xAC,0x23,0x50,0xA4,0x36,0x3A,
                    0x9A,0x0B,0xFA,0xDE,0x8D,0x53,0xFB,0x7F,0x2E,0x46,0xA2,0xAF,0x55,0x33,0xE6,0x70,
                    0x4F,0xB2,0xB3,0x2D,0xC1,0x41,0xF6,0xC7,0x70,0xDF,0x2B,0xD8,0x51,0x0C,0x89,0x44,
                    0x4B,0x24,0x63,0x01,0x51,0xA2,0xBC,0xBB,0xE4,0x80,0x16,0x45,0xC0,0xAC,0xD7,0x10,
                    0x23,0xD8,0xFB,0xCF,0x21,0x7F,0x11,0x8E,0x9C,0x1B,0x10,0x62,0xB3,0x48,0x34,0x86,
                    0x0A,0x8E,0x0F,0x58,0x4C,0xB1,0xB0,0xF7,0xE4,0x89,0xFE,0xA3,0xEE,0xEF,0x9F,0x78,
                    0x3D,0xAB,0xB6,0x4E,0x54,0x84,0x42,0xC2,0x37,0xB2,0x7E,0xE8,0x41,0xAB,0xE8,0x39,
                    0x53,0xB5,0x03,0x48,0x99,0x11,0x45,0xAF,0xBE,0x53,0x42,0xBF,0xB0,0x61,0x1E,0xC3,
                    0x82,0xA4,0x92,0xC2,0xB4,0x91,0xD2,0xC6,0x10,0x0E,0xE6,0x65,0x8D,0x6A,0xDA,0xA0,
                    0x98,0x51,0x6D,0xEA,0xF3,0xEA,0x6A,0x26,0x38,0xE9,0xBD,0x4F,0x7B,0xDD,0xAC,0xD4,
                    0x21,0x3D,0xF1,0x8C,0xD0,0x98,0xE1,0x5D,0x65,0xCF,0x60,0xDB,0xEF,0x35,0x03,0x52,
                    0x6E,0x12,0x36,0xD1,0x42,0x25,0x4A,0x87,0xC2,0xEF,0xBA,0x5B,0x3F,0x74,0xD4,0xC3,
                    0x0F,0x01,0x6F,0x22,0xA6,0xFB,0x08,0xB9,0x50,0x77,0xDB,0x5C,0x44,0xDE,0xB4,0x38,
                    0x47,0x4B,0xF5,0x72,0x41,0x44,0x52,0xF3,0x6F,0x5A,0x32,0x00,0x61,0x67,0xD0,0xD3,
                    0xF0,0x50,0xEE,0xE2,0x16,0x3F,0xEA,0xD4,0x41,0x49,0xF8,0x93,0xB2,0xC0,0xFB,0x50,
                    0x36,0xEB,0xA9,0xA3,0x73,0x0A
                    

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
