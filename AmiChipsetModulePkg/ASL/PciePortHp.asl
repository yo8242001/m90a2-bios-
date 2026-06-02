//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file PciEPortHP.ASL

  This file contains ACPI methods implementation for Pci Express hot plug port

*/

// PCI Express Root Complex Port
OperationRegion (PXRC, PCI_Config, 0x00, 0x100)
Field (PXRC, AnyAcc, NoLock, Preserve)
{
  // Root Status Register
  offset (0x60),
  , 16,
  PMS, 1,         // PME Status
  PMP, 1,         // PME Pending
  //Miscellaneous Port Config Register
  offset (0xD8),
  , 30,
  HPE, 1,         // HotPlug SCI Enable
  PCE, 1,         // PME  SCI Enable
  , 30,
  HPS, 1,         // HotPlug SCI Status
  PCS, 1,         // PM SCI Status
}

// Clear Sleep Statuses
Method(CSS, 0) {
  Store(1, PMS)
  Store(1, PCS)
  Store(1, PMS)
}

// PCI Express Port Prepare To Sleep Method
Method(SPRT, 1) {
  // Clear Statuses
  CSS()
  // Enable Wake Events
  // If(LGreater(Arg0,3)){Store(0,PCE)} //we are able to wake from S1 and S3 only
  // Else {
  Store(1,PCE)
  CSS()
  // }
}

Method(WPRT, 1) {
  // Disable Wake events
  Store(0, PCE)
  // Clear SleepStatuses
  CSS()
}

Name(TPXB, 0x0)

Method (_INI, 0, NotSerialized) {
    if(Lequal(^H000._SUN,10)){
        Store(TPXB, \XB0A)
    } else {
        if(Lequal(^H000._SUN,20)){
            Store(^TPXB, \XB14)
        } 
    } 

    EGPE ()          //enable GPE message generation for ACPI hotplug support
}



//Method to enable GPE event generation in RC bridge.
Method (EGPE, 0, Serialized) 
{
        Store(0x61, DBG8)       // DBG8 name translates to IO port 80h
//Porting:
//Program RC to do it HERE
/*
    Store(Rwpe(0x480aa), Local0)
        Or (Local0, 0x1f, Local0)   // Clear status bits for hot plug events
      Wbpe (0x480aa, Local0)    

    Store(Rwpe(0x480a8), Local0)
        Or (Local0, 0x1f, Local0)   // Enable hot plug events
      Wbpe (0x480a8, Local0)    

        Store (Rwpe(0x48188), Local0)
        Or (Local0, 0x08, Local0)   // Enable ACPI mode for hot plug events
      Wbpe (0x48188, Local0)    
*/
}

    
Method(HPEH, 1){
    if(Lequal(Arg0, ^H000._SUN)){
        //Calling "H"andler of "H"ot-"P"lug "E"vent
        Return(\_SB.PC00.HHPE(TPXB))
    } else {
        Return (0xFF)
    }
}

