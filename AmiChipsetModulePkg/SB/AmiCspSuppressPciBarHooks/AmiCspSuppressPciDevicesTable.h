#ifndef __AMI_CSP_PCI_BAD_DEVICES_TABLE_H__
#define __AMI_CSP_PCI_BAD_DEVICES_TABLE_H__
/**
 Description:
  This file used for OEM increase Pci Bad Devices List table (Default).
  NOTE: Standard PCI Base Address Registers (Offset 10h - 24h)
 The Rule:
  1. IncompType is icBad64BitBar.
  2. If need to skip specific Pci Devices bar adjusting, please set its BarOffset is 0xFFFF.
**/
//-------------------------------------------------------------------------------------------------------------------------------------
// enum        | UINT16    | UINT16    | UINT16        | UINT16        | UINT16        | UINT16        | UINT16        | UINT16     
// IncompType; | VendorId; | DeviceId; | BarOffset[0]; | BarOffset[1]; | BarOffset[2]; | BarOffset[3]; | BarOffset[4]; | BarOffset[5];
//-------------------------------------------------------------------------------------------------------------------------------------
///
/// Example:
///
/*
//Intel SDXC  B0 D20 F5
{icBad64BitBar,  0x8086,     0x34F8,     0x0010,         0xFFFF,         0xFFFF,         0xFFFF,         0xFFFF,         0xFFFF      },
*/

#endif // __AMI_CSP_PCI_BAD_DEVICES_TABLE_H__
