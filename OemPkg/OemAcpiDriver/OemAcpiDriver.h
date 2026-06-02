//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************

//*************************************************************************
// $Header: /Lenovo\OEMEM\AcpiDriverSupport\AcpiDriverSupport.h
//
//******************************************************************************
// Revision History
// ----------------
//
//
//******************************************************************************

#ifndef _BIOS_ACPI_DRIVER_H
#define _BIOS_ACPI_DRIVER_H

#pragma pack(1)

#define  THERMAL_MEM_GUID \
{ 0xb0bf671d, 0xbc88, 0x4a18, 0x95, 0x48, 0xd2, 0xd1, 0xbb, 0x80, 0x7e, 0xca}

EFI_GUID gThermalMemGuid = THERMAL_MEM_GUID ;

typedef struct _BIOS_ACPI_DRIVER_STRUCTURE
{
	UINT32	SKSG;	//Signature-''PMDB"
	UINT16	SKLG;	//Total Length
	UINT16	SKVR;	//Version
	UINT16	SKCR;	//CRC
	UINT16	SKCM;	//Command type
	UINT32	RESERVED;

	UINT16	SCMD;	//sub command type 
	UINT32	Status;	//Status
	UINT32	Value1;
	UINT32	Value2;
	UINT8	Buffer[0x1f00/8];   //MessageID
}BIOS_ACPI_DRIVER_STRUCTURE;

typedef struct {
	UINT8   TITM;	
}ACPI_DRIVER_THERMAL_STRUCTURE;

#pragma pack()

#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
