//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//**********************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\OemExBootOrderTokens.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\OemExBootOrderTokens.c $
// 
// 1. 2012/10/24 14:37	CathyZhou
//

/**
     Name:   OemExBootOrderTokens.c
     
     Description:
             This file does not add any code. It has, all the string tokens that
             are used by Minisetup, to fake the usage to strgather.exe. Add to
             this list, the new string tokens that are defined in
             AmiTSEStrstr.uni and to be used by Minisetup
 
**/

//Following code is to force strgatherer to include these strings
#if 0
STRING_TOKEN(STR_BOOT_UEFI_BOOT_ORDER)
STRING_TOKEN(STR_BOOT_LEGACY_BOOT_ORDER)
STRING_TOKEN(STR_HARD_DRIVE);
STRING_TOKEN(STR_BOOT_USB_HARD_DRIVE);
STRING_TOKEN(STR_BOOT_USB_FLOPPY_CD);
STRING_TOKEN(STR_BOOT_ATAPI_CD);
STRING_TOKEN(STR_DISKETTE_DRIVE);
STRING_TOKEN(STR_PCMCIA);
STRING_TOKEN(STR_NETWORK);
STRING_TOKEN(STR_OTHERS);
STRING_TOKEN(STR_UNKNOWN);

STRING_TOKEN(STR_OEM_USB_FLOPPY);
STRING_TOKEN(STR_OEM_USB_HDD);
STRING_TOKEN(STR_OEM_USB_CDROM);
STRING_TOKEN(STR_OEM_USB_KEY);

STRING_TOKEN(STR_PCIE_SLOT_00);
STRING_TOKEN(STR_PCIE_SLOT_01);
STRING_TOKEN(STR_PCIE_SLOT_02);
STRING_TOKEN(STR_PCIE_SLOT_03);
STRING_TOKEN(STR_PCIE_SLOT_04);
STRING_TOKEN(STR_PCIE_SLOT_05);
STRING_TOKEN(STR_PCIE_SLOT_06);
STRING_TOKEN(STR_PCIE_SLOT_07);
STRING_TOKEN(STR_PCIE_SLOT_08);
STRING_TOKEN(STR_PCIE_SLOT_09);
STRING_TOKEN(STR_PCIE_SLOT_10);
STRING_TOKEN(STR_PCIE_SLOT_11);
STRING_TOKEN(STR_PCIE_SLOT_12);
STRING_TOKEN(STR_PCIE_SLOT_13);
STRING_TOKEN(STR_PCIE_SLOT_14);
STRING_TOKEN(STR_PCIE_SLOT_15);

STRING_TOKEN(STR_PCIE_SLOT_16);
STRING_TOKEN(STR_PCIE_SLOT_17);
STRING_TOKEN(STR_PCIE_SLOT_18);
STRING_TOKEN(STR_PCIE_SLOT_19);
STRING_TOKEN(STR_PCIE_SLOT_20);
STRING_TOKEN(STR_PCIE_SLOT_21);
STRING_TOKEN(STR_PCIE_SLOT_22);
STRING_TOKEN(STR_PCIE_SLOT_23);
STRING_TOKEN(STR_PCIE_SLOT_24);
STRING_TOKEN(STR_PCIE_SLOT_25);
STRING_TOKEN(STR_PCIE_SLOT_26);
STRING_TOKEN(STR_PCIE_SLOT_27);
STRING_TOKEN(STR_PCIE_SLOT_28);
STRING_TOKEN(STR_PCIE_SLOT_29);
STRING_TOKEN(STR_PCIE_SLOT_30);
STRING_TOKEN(STR_PCIE_SLOT_31);

STRING_TOKEN(STR_OEM_SATA_PORT0);
STRING_TOKEN(STR_OEM_SATA_PORT1);
STRING_TOKEN(STR_OEM_SATA_PORT2);
STRING_TOKEN(STR_OEM_SATA_PORT3);
STRING_TOKEN(STR_OEM_SATA_PORT4);
STRING_TOKEN(STR_OEM_SATA_PORT5);
STRING_TOKEN(STR_OEM_SATA_PORT6);
STRING_TOKEN(STR_OEM_SATA_PORT7);
STRING_TOKEN(STR_OEM_SATA_PORT8);
STRING_TOKEN(STR_OEM_SATA_PORT9);
STRING_TOKEN(STR_OEM_SATA_PORT10);
STRING_TOKEN(STR_OEM_SATA_PORT11);
STRING_TOKEN(STR_OEM_SATA_PORT12);
STRING_TOKEN(STR_OEM_SATA_PORT13);
STRING_TOKEN(STR_OEM_SATA_PORT14);
STRING_TOKEN(STR_OEM_SATA_PORT15);
STRING_TOKEN(STR_OEM_SATA_PORT16);

STRING_TOKEN(STR_NETWORK_1);
STRING_TOKEN(STR_NETWORK_2);
STRING_TOKEN(STR_NETWORK_3);
STRING_TOKEN(STR_NETWORK_4);
STRING_TOKEN(STR_NETWORK_5);
STRING_TOKEN(STR_NETWORK_6);
STRING_TOKEN(STR_NETWORK_7);
STRING_TOKEN(STR_NETWORK_8);
STRING_TOKEN(STR_NETWORK_9);
STRING_TOKEN(STR_NETWORK_10);
STRING_TOKEN(STR_NETWORK_11);
STRING_TOKEN(STR_NETWORK_12);
STRING_TOKEN(STR_NETWORK_13);
STRING_TOKEN(STR_NETWORK_14);
STRING_TOKEN(STR_NETWORK_15);
STRING_TOKEN(STR_NETWORK_16);

STRING_TOKEN(STR_VMD_1);
STRING_TOKEN(STR_VMD_2);
STRING_TOKEN(STR_VMD_3);
STRING_TOKEN(STR_VMD_4);

STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE);
STRING_TOKEN(STR_CONFIRM_POPUPMENU_UPGRADE_CAPSULE);
STRING_TOKEN(STR_INVALID_POPUPMENU_UPGRADE_IMAGE);
#endif


//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
