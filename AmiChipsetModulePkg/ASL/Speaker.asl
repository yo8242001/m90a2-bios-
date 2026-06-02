//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file Speaker.ASL

  This file contains ACPI methods implementation for SB speaker

*/

Device(SPKR) {
    Name(_HID,EISAID("PNP0800"))
    Name(_CRS, ResourceTemplate()
    {
        IO(Decode16, 0x61, 0x61, 0, 0x1)
    })
}
