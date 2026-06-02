//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file PciEPort.ASL

  This file contains ACPI methods implementation for Pci Express root port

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

