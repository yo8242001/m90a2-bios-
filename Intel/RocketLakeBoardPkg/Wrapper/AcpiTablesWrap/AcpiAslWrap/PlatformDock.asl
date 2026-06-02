//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//*************************************************************************
//<AMI_FHDR_START>
//
// Name:        PlatformDock.asl
//
//<AMI_FHDR_END>
//*************************************************************************

Device (\_SB.PC00.DOCK)
{
	Name(_HID, "ABCD0000")
	Name(_CID, EISAID("PNP0C15"))
	Name(_UID,2)
    Method(_STA)
    {
      Return(0x00)
    }

}
