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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//**********************************************************************
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetupTokens.c   2012/10/24 14:37   Cathyzhou $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetupTokens.c $
// 
// 1. 2012/10/24 14:37	CathyZhou
//

//**********************************************************************
//<AMI_FHDR_START>
//
// Name:		HddSecSetupTokens.c
//
// Description:
// This file does not add any code. It has, all the string tokens that
// are used by Minisetup, to fake the usage to strgather.exe. Add to
// this list, the new string tokens that are defined in
// AmiTSEStrstr.uni and to be used by Minisetup
//
//<AMI_FHDR_END>
//**********************************************************************


//Following code is to force strgatherer to include these strings
#if 0
STRING_TOKEN(STR_HDP_ERASE_UNIT_CONFIGURATION)
STRING_TOKEN(STR_HDP_ERASE_UNIT_CONFIGURATION_HELP)
STRING_TOKEN(STR_HDD_SEC_CONFIGURATION);
STRING_TOKEN(STR_HDD_SEC_CONFIGURATION_HELP);

STRING_TOKEN(STR_HDDSEC_SATA_PORT0);
STRING_TOKEN(STR_SATA_PORT_0_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_0_USER_PW);
STRING_TOKEN(STR_SATA_PORT_0_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT1);
STRING_TOKEN(STR_SATA_PORT_1_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_1_USER_PW);
STRING_TOKEN(STR_SATA_PORT_1_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT2);
STRING_TOKEN(STR_SATA_PORT_2_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_2_USER_PW);
STRING_TOKEN(STR_SATA_PORT_2_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT3);
STRING_TOKEN(STR_SATA_PORT_3_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_3_USER_PW);
STRING_TOKEN(STR_SATA_PORT_3_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT4);
STRING_TOKEN(STR_SATA_PORT_4_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_4_USER_PW);
STRING_TOKEN(STR_SATA_PORT_4_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT5);
STRING_TOKEN(STR_SATA_PORT_5_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_5_USER_PW);
STRING_TOKEN(STR_SATA_PORT_5_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT6);
STRING_TOKEN(STR_SATA_PORT_6_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_6_USER_PW);
STRING_TOKEN(STR_SATA_PORT_6_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT7);
STRING_TOKEN(STR_SATA_PORT_7_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_7_USER_PW);
STRING_TOKEN(STR_SATA_PORT_7_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT8);
STRING_TOKEN(STR_SATA_PORT_8_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_8_USER_PW);
STRING_TOKEN(STR_SATA_PORT_8_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT9);
STRING_TOKEN(STR_SATA_PORT_9_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_9_USER_PW);
STRING_TOKEN(STR_SATA_PORT_9_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT10);
STRING_TOKEN(STR_SATA_PORT_10_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_10_USER_PW);
STRING_TOKEN(STR_SATA_PORT_10_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT11);
STRING_TOKEN(STR_SATA_PORT_11_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_11_USER_PW);
STRING_TOKEN(STR_SATA_PORT_11_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT12);
STRING_TOKEN(STR_SATA_PORT_12_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_12_USER_PW);
STRING_TOKEN(STR_SATA_PORT_12_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT13);
STRING_TOKEN(STR_SATA_PORT_13_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_13_USER_PW);
STRING_TOKEN(STR_SATA_PORT_13_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT14);
STRING_TOKEN(STR_SATA_PORT_14_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_14_USER_PW);
STRING_TOKEN(STR_SATA_PORT_14_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT15);
STRING_TOKEN(STR_SATA_PORT_15_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_15_USER_PW);
STRING_TOKEN(STR_SATA_PORT_15_MASTER_PW);

STRING_TOKEN(STR_HDDSEC_SATA_PORT16);
STRING_TOKEN(STR_SATA_PORT_16_DISABLE_PW);
STRING_TOKEN(STR_SATA_PORT_16_USER_PW);
STRING_TOKEN(STR_SATA_PORT_16_MASTER_PW);

STRING_TOKEN(STR_MASTER_PASSWORD_HELP);
STRING_TOKEN(STR_HARD_DISK_PASSWORD_HELP);
STRING_TOKEN(STR_REQUIRE_HDP_ON_RESTART);
STRING_TOKEN(STR_REQUIRE_HDP_ON_RESTART_HELP);
STRING_TOKEN(STR_SETUP_WARNING);
STRING_TOKEN(STR_HD_FROZEN_WARNING_MSG);
#endif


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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
