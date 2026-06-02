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
// $Header: /Aptio/Projects/Venice(LENOVO)/IbexPeak/Lenovo/DMBM/DMBM.h 1     09/02/06 3:54p Charlschen $
//
//******************************************************************************
// Revision History
// ----------------
//
// 2    01/04/09 9:11a 
// Modify the table structure according to Lenovo Dual Mode BIOS Spec 1.4.doc. 
//
// 1    05/15/07 2:33p Chali Gu
//
//******************************************************************************

#ifndef _DMBM_H_
#define _DMBM_H_

#ifdef EFI_PCI_CFG_ADDRESS
#undef EFI_PCI_CFG_ADDRESS
#endif
#define EFI_PCI_CFG_ADDRESS(bus,dev,func,reg) \
 ((UINT64)((((UINTN)bus) << 24) + (((UINTN)dev) << 16) + \
              (((UINTN)func) << 8) + ((UINTN)reg) ))& 0x00000000ffffffff


#define EFI_DMBM_GUID \
 {0xD6CD5CFC, 0x8C6A, 0x40cc, 0x84, 0xf3, 0x2d, 0x0b, 0x95, 0x27, 0xaf,0x61}

#define SEG_ALIGNMENT	0x10

#define EFI_TPL_NOTIFY TPL_NOTIFY
#define _48_BIT_ADDRESS_SUPPORTED 0x0400
#define ATAPI_DEVICE 0x8000
#define FsegmentStart 0xF0000
#define BinaryStart 0xF2400
#define BinarySize 0x10000

#pragma pack(1)

// Table1: BIOS Para Table Contents
typedef struct {
  	UINT8	SignStr[10];	//Value='LegendKirk', Para table indication string. //00h
	UINT8  	TableSize;	    //BIOS Para Table Size (number of bytes in the table) //0Ah
	UINT8	OEMBIOSProvider;	//Reserved (OEM BIOS Provider) //0Bh
	UINT8 	Resvd1[17];	    //Reserved //0Ch
	UINT8 	CMOSParaOffset; //BIOS should reserve a byte in CMOS,and fill its offset here?//1Dh
	UINT16 	Resvd3[1];	    //Reserved 	//1Eh
	UINT8 	BootKey;        //Boot Key  //20h
                //00H: boot to normal OS
                //06H: boot to Numeral  household appliances
                //08H: boot to LEOS
	            //0AH: boot to LEOS, Blue Button is pressed
                //0CH: boot to One-key anti-virus
                //0DH: boot to Driver install
                //0FH: boot to call One Key Recovery function
                //10H: boot to Lenovo Management Solution
	UINT8 	Resvd4[1];		// Reserved	//21h
	UINT8 	Resvd5[6];		// Reserved	//22h
	UINT8 	Resvd6[1];	 	// Reserved  //28h
	UINT8 	Resvd7[1];		// Reserved  //29h
	UINT16 	IDEHDDTotalSectorOffset; //Offset of IDE_HDD0_Total_Sectors //2Ah
	UINT8 	Resvd8[1];		// Reserved//2Ch
	UINT8 	HDDFeatureFlag;	//Flag of HDD Support 48bit Feature //2Dh
				// Bit0:3 indicate if IDE device support HDD 48bit feature;
                //1:Support; 0:Not Support
                //Bit0:Primary Master (Channel 0)
                //Bit1:Primary Slave (Channel 0)
                //Bit2:Secondary Master (Channel 1)
                //Bit3:Secondary Slave (Channel 1)
                //Bit4:Native mode SATA Channel 2 Master
                //Bit5:Native mode SATA Channel 2 Slave
                //Bit6:Native mode SATA Channel 3 Master
                //Bit7:Native mode SATA Channel 3 Slave
	UINT16 	SataTableOffset;	//Offset of  SATA Table,located in F000H segment //2Eh
	UINT8 	NativeSataPMInfo;	//Native mode SATA P.M. Info //30h
                //0=No Device;       
                //1=HDD;
                //2=other Device
	UINT8 	NativeSataPSInfo;   //Native mode SATA P.S. Info //31h
                //0=No Device;       
                //1=HDD;
                //2=other Device
	UINT8 	NativeSataSMInfo;   //Native mode SATA S.M. Info //32h
                //0=No Device;       
                //1=HDD;
                //2=other Device
	UINT8 	NativeSataSSInfo;   //Native mode SATA S.S. Info //33h
                //0=No Device;       
                //1=HDD;
                //2=other Device
} DMBM_PATA_TABLE;

// Table2 : SATA Information Table
typedef struct {
	UINT16	NativeSataPriCmdBlkBase8; 	//Native mode SATA Primary Controller's Command Block base address  (start address of 8-byte I/O space).
	UINT16	NativeSataPriCtlBlkBase4;	//Native mode SATA Primary Controller's Control Block base address  (start address of 4-byte I/O space).
	UINT8	Resvd1[6];	// Reserved//04h
	UINT8	Resvd2[2];	// Reserved//0Ah
	UINT16	NativeSataSecCmdBlkBase8;	//Native mode SATA Secondary Controller's Command Block base address (start address of 8-byte I/O space).
	UINT16	NativeSataSecCtlBlkBase4;	//Native mode SATA Secondary Controller's Control Block base address  (start address of 4-byte I/O space).
	UINT8	Resvd3[6];	// Reserved//10h
	UINT8	Resvd4[2];  // Reserved//16h
}SATA_INFORMATION_TABLE;


//Table3 : Total Sector Para Table of IDE and SATA Native Mode
typedef struct {
	UINT8	IDE_HDD0_Total_Sectors[8];
	UINT8	IDE_HDD1_Total_Sectors[8];
	UINT8	IDE_HDD2_Total_Sectors[8];
	UINT8	IDE_HDD3_Total_Sectors [8];
}HDD_SECTOR_TABLE;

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
