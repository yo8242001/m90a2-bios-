//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file Timer.ASL

  This file contains ACPI methods implementation for SB timer

*/

Device(TMR) {
    Name(_HID,EISAID("PNP0100"))
    Name(_CRS, ResourceTemplate()
    {
        IO(Decode16, 0x40, 0x40, 0, 0x4)
        IRQNoFlags(){0}
    })
}   // End of TMR

