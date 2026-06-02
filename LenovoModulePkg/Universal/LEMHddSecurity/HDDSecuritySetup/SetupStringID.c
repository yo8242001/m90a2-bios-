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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\SetupStringID.c   2012/10/24 14:37   luciferli $
//
// $Revision: 1 $
//
// $Date:2012/10/24 14:37  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\SetupStringID.c $
// 
// 1. 2012/10/24 14:37	luciferli
//

//**********************************************************************
//<AMI_FHDR_START>
//
// Name:		SetupStringID.c
//
// Description:
//
//
//<AMI_FHDR_END>
//**********************************************************************
#include "Token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"

STRING_REF    SetupStrID_SataPort0    = STRING_TOKEN(STR_HDDSEC_SATA_PORT0);
STRING_REF    SetupStrID_Port0Disable = STRING_TOKEN(STR_SATA_PORT_0_DISABLE_PW);
STRING_REF    SetupStrID_Port0User    = STRING_TOKEN(STR_SATA_PORT_0_USER_PW);
STRING_REF    SetupStrID_Port0Master  = STRING_TOKEN(STR_SATA_PORT_0_MASTER_PW);

STRING_REF    SetupStrID_SataPort1    = STRING_TOKEN(STR_HDDSEC_SATA_PORT1);
STRING_REF    SetupStrID_Port1Disable = STRING_TOKEN(STR_SATA_PORT_1_DISABLE_PW);
STRING_REF    SetupStrID_Port1User    = STRING_TOKEN(STR_SATA_PORT_1_USER_PW);
STRING_REF    SetupStrID_Port1Master  = STRING_TOKEN(STR_SATA_PORT_1_MASTER_PW);

STRING_REF    SetupStrID_SataPort2    = STRING_TOKEN(STR_HDDSEC_SATA_PORT2);
STRING_REF    SetupStrID_Port2Disable = STRING_TOKEN(STR_SATA_PORT_2_DISABLE_PW);
STRING_REF    SetupStrID_Port2User    = STRING_TOKEN(STR_SATA_PORT_2_USER_PW);
STRING_REF    SetupStrID_Port2Master  = STRING_TOKEN(STR_SATA_PORT_2_MASTER_PW);

STRING_REF    SetupStrID_SataPort3    = STRING_TOKEN(STR_HDDSEC_SATA_PORT3);
STRING_REF    SetupStrID_Port3Disable = STRING_TOKEN(STR_SATA_PORT_3_DISABLE_PW);
STRING_REF    SetupStrID_Port3User    = STRING_TOKEN(STR_SATA_PORT_3_USER_PW);
STRING_REF    SetupStrID_Port3Master  = STRING_TOKEN(STR_SATA_PORT_3_MASTER_PW);

STRING_REF    SetupStrID_SataPort4    = STRING_TOKEN(STR_HDDSEC_SATA_PORT4);
STRING_REF    SetupStrID_Port4Disable = STRING_TOKEN(STR_SATA_PORT_4_DISABLE_PW);
STRING_REF    SetupStrID_Port4User    = STRING_TOKEN(STR_SATA_PORT_4_USER_PW);
STRING_REF    SetupStrID_Port4Master  = STRING_TOKEN(STR_SATA_PORT_4_MASTER_PW);

STRING_REF    SetupStrID_SataPort5    = STRING_TOKEN(STR_HDDSEC_SATA_PORT5);
STRING_REF    SetupStrID_Port5Disable = STRING_TOKEN(STR_SATA_PORT_5_DISABLE_PW);
STRING_REF    SetupStrID_Port5User    = STRING_TOKEN(STR_SATA_PORT_5_USER_PW);
STRING_REF    SetupStrID_Port5Master  = STRING_TOKEN(STR_SATA_PORT_5_MASTER_PW);

STRING_REF    SetupStrID_SataPort6    = STRING_TOKEN(STR_HDDSEC_SATA_PORT6);
STRING_REF    SetupStrID_Port6Disable = STRING_TOKEN(STR_SATA_PORT_6_DISABLE_PW);
STRING_REF    SetupStrID_Port6User    = STRING_TOKEN(STR_SATA_PORT_6_USER_PW);
STRING_REF    SetupStrID_Port6Master  = STRING_TOKEN(STR_SATA_PORT_6_MASTER_PW);

STRING_REF    SetupStrID_SataPort7    = STRING_TOKEN(STR_HDDSEC_SATA_PORT7);
STRING_REF    SetupStrID_Port7Disable = STRING_TOKEN(STR_SATA_PORT_7_DISABLE_PW);
STRING_REF    SetupStrID_Port7User    = STRING_TOKEN(STR_SATA_PORT_7_USER_PW);
STRING_REF    SetupStrID_Port7Master  = STRING_TOKEN(STR_SATA_PORT_7_MASTER_PW);

STRING_REF    SetupStrID_SataPort8    = STRING_TOKEN(STR_HDDSEC_SATA_PORT8);
STRING_REF    SetupStrID_Port8Disable = STRING_TOKEN(STR_SATA_PORT_8_DISABLE_PW);
STRING_REF    SetupStrID_Port8User    = STRING_TOKEN(STR_SATA_PORT_8_USER_PW);
STRING_REF    SetupStrID_Port8Master  = STRING_TOKEN(STR_SATA_PORT_8_MASTER_PW);

STRING_REF    SetupStrID_SataPort9    = STRING_TOKEN(STR_HDDSEC_SATA_PORT9);
STRING_REF    SetupStrID_Port9Disable = STRING_TOKEN(STR_SATA_PORT_9_DISABLE_PW);
STRING_REF    SetupStrID_Port9User    = STRING_TOKEN(STR_SATA_PORT_9_USER_PW);
STRING_REF    SetupStrID_Port9Master  = STRING_TOKEN(STR_SATA_PORT_9_MASTER_PW);

STRING_REF    SetupStrID_SataPort10    = STRING_TOKEN(STR_HDDSEC_SATA_PORT10);
STRING_REF    SetupStrID_Port10Disable = STRING_TOKEN(STR_SATA_PORT_10_DISABLE_PW);
STRING_REF    SetupStrID_Port10User    = STRING_TOKEN(STR_SATA_PORT_10_USER_PW);
STRING_REF    SetupStrID_Port10Master  = STRING_TOKEN(STR_SATA_PORT_10_MASTER_PW);

STRING_REF    SetupStrID_SataPort11    = STRING_TOKEN(STR_HDDSEC_SATA_PORT11);
STRING_REF    SetupStrID_Port11Disable = STRING_TOKEN(STR_SATA_PORT_11_DISABLE_PW);
STRING_REF    SetupStrID_Port11User    = STRING_TOKEN(STR_SATA_PORT_11_USER_PW);
STRING_REF    SetupStrID_Port11Master  = STRING_TOKEN(STR_SATA_PORT_11_MASTER_PW);

STRING_REF    SetupStrID_SataPort12    = STRING_TOKEN(STR_HDDSEC_SATA_PORT12);
STRING_REF    SetupStrID_Port12Disable = STRING_TOKEN(STR_SATA_PORT_12_DISABLE_PW);
STRING_REF    SetupStrID_Port12User    = STRING_TOKEN(STR_SATA_PORT_12_USER_PW);
STRING_REF    SetupStrID_Port12Master  = STRING_TOKEN(STR_SATA_PORT_12_MASTER_PW);

STRING_REF    SetupStrID_SataPort13    = STRING_TOKEN(STR_HDDSEC_SATA_PORT13);
STRING_REF    SetupStrID_Port13Disable = STRING_TOKEN(STR_SATA_PORT_13_DISABLE_PW);
STRING_REF    SetupStrID_Port13User    = STRING_TOKEN(STR_SATA_PORT_13_USER_PW);
STRING_REF    SetupStrID_Port13Master  = STRING_TOKEN(STR_SATA_PORT_13_MASTER_PW);

STRING_REF    SetupStrID_SataPort14    = STRING_TOKEN(STR_HDDSEC_SATA_PORT14);
STRING_REF    SetupStrID_Port14Disable = STRING_TOKEN(STR_SATA_PORT_14_DISABLE_PW);
STRING_REF    SetupStrID_Port14User    = STRING_TOKEN(STR_SATA_PORT_14_USER_PW);
STRING_REF    SetupStrID_Port14Master  = STRING_TOKEN(STR_SATA_PORT_14_MASTER_PW);

STRING_REF    SetupStrID_SataPort15    = STRING_TOKEN(STR_HDDSEC_SATA_PORT15);
STRING_REF    SetupStrID_Port15Disable = STRING_TOKEN(STR_SATA_PORT_15_DISABLE_PW);
STRING_REF    SetupStrID_Port15User    = STRING_TOKEN(STR_SATA_PORT_15_USER_PW);
STRING_REF    SetupStrID_Port15Master  = STRING_TOKEN(STR_SATA_PORT_15_MASTER_PW);

STRING_REF    SetupStrID_SataPort16    = STRING_TOKEN(STR_HDDSEC_SATA_PORT16);
STRING_REF    SetupStrID_Port16Disable = STRING_TOKEN(STR_SATA_PORT_16_DISABLE_PW);
STRING_REF    SetupStrID_Port16User    = STRING_TOKEN(STR_SATA_PORT_16_USER_PW);
STRING_REF    SetupStrID_Port16Master  = STRING_TOKEN(STR_SATA_PORT_16_MASTER_PW);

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
