//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group		           **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**										    **
//*************************************************************************
//*************************************************************************
// $Header: \Lenovo\WMISwSmi\README.TXT $
//
//******************************************************************************
>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
The module need OEM/ODM to porting, AMI Lenovo team only supplys sample code
in here, and the module set default to disabled, if you meet some problems when 
you enable it, we hope OEM/ODM debug it first.
<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<

VB script: Lenovo_BiosPasswordSettings help (please refer to Lenovo.mof file)
    [WmiDataId(1), read]  uint32  PasswordMode;
	0:	LEGACY mode
	Others:	reserved
    [WmiDataId(2), read]  uint32  PasswordState;
    	BIT0==1:	User password is installed
    	BIT1==1:	Administrator password is installed
    	BIT2==1:	Hard disk passwords are installed (refer to Port?HardDiskPasswordState for details)
    [WmiDataId(3), read]  uint32  MinLength;
    	Minimal Password length		(always 1 byte)
    [WmiDataId(4), read]  uint32  MaxLength;
    	Maximal Password length		(always 64 bytes)
    [WmiDataId(5), read]  uint32  SupportedEncodings;
    	BIT0==1		support ASCII password input
    	BIT1==1		support Scancode password input
    [WmiDataId(6), read]  uint32  SupportedKeyboard;
    	BIT0==1		support US keyboard
    	BIT1==1		support France Keyboard
    	BIT2==1		support German Keyboard
    [WmiDataId(7), read]  uint32  Port0HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 0 
    	BIT1==1		Master hard disk password is installed on SATA port 0 
    [WmiDataId(8), read]  uint32  Port1HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 1 
    	BIT1==1		Master hard disk password is installed on SATA port 1 
    [WmiDataId(9), read]  uint32  Port2HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 2 
    	BIT1==1		Master hard disk password is installed on SATA port 2 
    [WmiDataId(10), read]  uint32  Port3HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 3 
    	BIT1==1		Master hard disk password is installed on SATA port 3 
    [WmiDataId(11), read]  uint32  Port4HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 4 
    	BIT1==1		Master hard disk password is installed on SATA port 4 
    [WmiDataId(12), read]  uint32  Port5HardDiskPasswordState;
    	BIT0==1		User hard disk password is installed on SATA port 5 
    	BIT1==1		Master hard disk password is installed on SATA port 5 

//******************************************************************************
// Revision History
// ----------------
//******************************************************************************

1     12/17/10 10:09 Andy Jiang
Create WMI module for Lenovo's request under OS

1.Support Setup under OS features according to 
"Lenovo Setup Under OS BIOS Porting Guide 0.01.doc"

2.Support LENOVO PreloadLanguage feature.

2.Please search WMISwSmi_SUPPORT for all kernel files' modification.

3.Remember to modify SmmChildDispatch.h
          
