//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file RTC0.ASL

  This file contains ACPI methods implementation for SB real time clock

*/

Device(RTC0) {
    Name(_HID, EISAID("PNP0B00"))
    Name (_CRS, ResourceTemplate()
    {
        IO(Decode16, 0x70, 0x70, 0, 0x2)
        IRQNoFlags(){8}
    })
}   // End RTC

