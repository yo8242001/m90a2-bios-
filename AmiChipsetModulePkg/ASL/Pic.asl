//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file PIC.ASL

  This file contains ACPI methods implementation for SB PIC controller

*/

Device(PIC) {
    Name(_HID,EISAID("PNP0000"))    // Hardware Device ID
    Name(_CRS, ResourceTemplate()
    {
        IO(Decode16, 0x20, 0x20, 0, 0x2)
        IO(Decode16, 0xA0, 0xA0, 0, 0x2)
//      IRQ(Edge, ActiveHigh, Exclusive ){2}
        IRQNoFlags(){2}
    })
}   // End of PIC

