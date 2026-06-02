//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file DMA.ASL
   
  This file contains ACPI methods implementation for SB DMA controller
  
*/

Device(DMAD) {
    Name(_HID,EISAID("PNP0200"))
    Name(_CRS, ResourceTemplate()
    {
        DMA(Compatibility, BusMaster, Transfer8) {4}
        IO(Decode16, 0x0, 0x0, 0, 0x10)
        IO(Decode16, 0x81, 0x81, 0, 0x3)
        IO(Decode16, 0x87, 0x87, 0, 0x1)
        IO(Decode16, 0x89, 0x89, 0, 0x3)
        IO(Decode16, 0x8f, 0x8f, 0, 0x1)
        IO(Decode16, 0xc0, 0xc0, 0, 0x20)
    })
}   // End of DMA

