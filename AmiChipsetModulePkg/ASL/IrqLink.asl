//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

Scope(\_SB) {
// Use this information when determining the Possible IRQs that can be
// used in a given system.
//
// The following IRQs are always in use by legacy devices:
//    0  = System Timer
//    2  = 8259 PIC
//    8  = RTC
//    9  = SCI Interrupt (It may be used, we choose not to)
//    13 = Co-processor Error
//
// The following may be in use by legacy devices:
//    1  = If using PS/2 Keyboard
//    3  = If COMx Port Enabled and IRQ = 3
//    4  = If COMx Port Enabled and IRQ = 4
//    5  = If LPT Port Enabled and IRQ = 5
//    6  = If FDC Enabled
//    7  = If LPT Port Enabled and IRQ = 7
//    12 = If using PS/2 Mouse
//    14 = Primary IDE (If populated and in Compatibility Mode)
//    15 = Secondary IDE (If populated and in Compatibility Mode)
//
// The following will never be in use by legacy devices:
//    10 = Assign to PARC, PCRC, PERC, PGRC
//    11 = Assign to PBRC, PDRC, PFRC, PHRC

Device(LNKA)        // PARC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))  // PCI Interrupt Link Device

  Name(_UID,1)      // Unique to other Link Devices

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRA, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKA disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKA enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLA,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLA,1,IRQ0)
    Store (PIRA, IRQ0)

    Return(RTLA)
  }
  
  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRA, 0x80 ,PIRA)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRA)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSA)
  }
}

Device(LNKB)        // PBRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,2)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRB, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKB disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKB enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLB,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {10}
    })

    CreateWordField(RTLB,1,IRQ0)
    Store (PIRB, IRQ0)

    Return(RTLB)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRB, 0x80 ,PIRB)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRB)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSB)
  } 
}

Device(LNKC)        // PCRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,3)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRC, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKC disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKC enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLC,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLC,1,IRQ0)
    Store (PIRC, IRQ0)

    Return(RTLC)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRC, 0x80 ,PIRC)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRC)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSC)
  }
}

Device(LNKD)        // PDRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,4)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRD, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKD disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKD enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLD,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLD,1,IRQ0)
    Store (PIRD, IRQ0)

    Return(RTLD)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRD, 0x80 ,PIRD)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRD)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSD)
  }
}

Device(LNKE)        // PERC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,5)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRE, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKE disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKE enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLE,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLE,1,IRQ0)
    Store (PIRE, IRQ0)

    Return(RTLE)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRE, 0x80 ,PIRE)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRE)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSE)
  }
}

Device(LNKF)        // PFRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,6)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRF, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKF disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKF enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLF,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLF,1,IRQ0)
    Store (PIRF, IRQ0)

    Return(RTLF)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRF, 0x80 ,PIRF)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRF)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSF)
  }
}

Device(LNKG)        // PGRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,7)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRG, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKG disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKG enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLG,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLG,1,IRQ0)
    Store (PIRG, IRQ0)

    Return(RTLG)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRG, 0x80 ,PIRG)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRG)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSG)
  }
}

Device(LNKH)        // PHRC Routing Resource
{
  Name(_HID,EISAID("PNP0C0F"))

  Name(_UID,8)

  // PCI IRQ Status.
  Method(_STA,0,Serialized)
  {
    And(PIRH, 0x80, Local0)
    If(Local0){
      Return (0x0009) // LNKH disabled/present/not visible in UI
    } Else {
      Return (0x000B) // LNKH enabled
    }
  }

  // Current IRQ Resource Setting.
  Method(_CRS,0,Serialized)
  {
    Name(RTLH,ResourceTemplate()
    {
      IRQ(Level,ActiveLow,Shared) {11}
    })

    CreateWordField(RTLH,1,IRQ0)
    Store (PIRH, IRQ0)

    Return(RTLH)
  }

  // Disable PIRQ routing
  Method(_DIS)
  {
    Or(PIRH, 0x80 ,PIRH)
  }
  
  // Set IRQ Resource Setting.
  Method(_SRS, 1) // ARG0 = PnP Resource String 
  {
    CreateWordField(ARG0, 0x01, IRA)// IRQ Low Mask
    FindSetRightBit(IRA, Local0)
    Decrement(Local0)
    Store(Local0, PIRH)
  }

  // Possible IRQ Resource Setting.
  Method(_PRS,0)
  {
    Return(PRSH)
  }
}
}// end of \_SB

