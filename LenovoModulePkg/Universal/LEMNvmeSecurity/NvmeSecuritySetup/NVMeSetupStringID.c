//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

#include "Token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"

STRING_REF    SetupStrID_NVMePort0=	STRING_TOKEN(STR_HDDSEC_NVME_PORT0);
STRING_REF    SetupStrID_NVMePort0Disable=	STRING_TOKEN(STR_NVME_PORT_0_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort0Admin=	STRING_TOKEN(STR_NVME_PORT_0_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort0User=	STRING_TOKEN(STR_NVME_PORT_0_USER_PW);

STRING_REF    SetupStrID_NVMePort1=	STRING_TOKEN(STR_HDDSEC_NVME_PORT1);
STRING_REF    SetupStrID_NVMePort1Disable=	STRING_TOKEN(STR_NVME_PORT_1_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort1Admin=	STRING_TOKEN(STR_NVME_PORT_1_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort1User=	STRING_TOKEN(STR_NVME_PORT_1_USER_PW);

STRING_REF    SetupStrID_NVMePort2=	STRING_TOKEN(STR_HDDSEC_NVME_PORT2);
STRING_REF    SetupStrID_NVMePort2Disable=	STRING_TOKEN(STR_NVME_PORT_2_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort2Admin=	STRING_TOKEN(STR_NVME_PORT_2_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort2User=	STRING_TOKEN(STR_NVME_PORT_2_USER_PW);

STRING_REF    SetupStrID_NVMePort3=	STRING_TOKEN(STR_HDDSEC_NVME_PORT3);
STRING_REF    SetupStrID_NVMePort3Disable=	STRING_TOKEN(STR_NVME_PORT_3_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort3Admin=	STRING_TOKEN(STR_NVME_PORT_3_ADMIN_PW);
STRING_REF    SetupStrID_NVMePort3User=	STRING_TOKEN(STR_NVME_PORT_3_USER_PW);

STRING_REF    SetupStrID_NVMePort4=	STRING_TOKEN(STR_HDDSEC_NVME_PORT4);
STRING_REF    SetupStrID_NVMePort4Disable=	STRING_TOKEN(STR_NVME_PORT_4_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort4Admin=	STRING_TOKEN(STR_NVME_PORT_4_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort4User=	STRING_TOKEN(STR_NVME_PORT_4_USER_PW);

STRING_REF    SetupStrID_NVMePort5=	STRING_TOKEN(STR_HDDSEC_NVME_PORT5);
STRING_REF    SetupStrID_NVMePort5Disable=	STRING_TOKEN(STR_NVME_PORT_5_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort5Admin=	STRING_TOKEN(STR_NVME_PORT_5_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort5User=	STRING_TOKEN(STR_NVME_PORT_5_USER_PW);

STRING_REF    SetupStrID_NVMePort6=	STRING_TOKEN(STR_HDDSEC_NVME_PORT6);
STRING_REF    SetupStrID_NVMePort6Disable=	STRING_TOKEN(STR_NVME_PORT_6_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort6Admin=	STRING_TOKEN(STR_NVME_PORT_6_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort6User=	STRING_TOKEN(STR_NVME_PORT_6_USER_PW);

STRING_REF    SetupStrID_NVMePort7= STRING_TOKEN(STR_HDDSEC_NVME_PORT7);
STRING_REF    SetupStrID_NVMePort7Disable=  STRING_TOKEN(STR_NVME_PORT_7_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort7Admin= STRING_TOKEN(STR_NVME_PORT_7_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort7User=   STRING_TOKEN(STR_NVME_PORT_7_USER_PW);

STRING_REF    SetupStrID_NVMePort8= STRING_TOKEN(STR_HDDSEC_NVME_PORT8);
STRING_REF    SetupStrID_NVMePort8Disable=  STRING_TOKEN(STR_NVME_PORT_8_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort8Admin= STRING_TOKEN(STR_NVME_PORT_8_ADMIN_PW);
STRING_REF    SetupStrID_NVMePort8User=   STRING_TOKEN(STR_NVME_PORT_8_USER_PW); //EIP577869*

STRING_REF    SetupStrID_NVMePort9= STRING_TOKEN(STR_HDDSEC_NVME_PORT9);
STRING_REF    SetupStrID_NVMePort9Disable=  STRING_TOKEN(STR_NVME_PORT_9_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort9Admin= STRING_TOKEN(STR_NVME_PORT_9_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort9User=   STRING_TOKEN(STR_NVME_PORT_9_USER_PW);

STRING_REF    SetupStrID_NVMePort10= STRING_TOKEN(STR_HDDSEC_NVME_PORT10);
STRING_REF    SetupStrID_NVMePort10Disable=  STRING_TOKEN(STR_NVME_PORT_10_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort10Admin= STRING_TOKEN(STR_NVME_PORT_10_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort10User=   STRING_TOKEN(STR_NVME_PORT_10_USER_PW);

STRING_REF    SetupStrID_NVMePort11= STRING_TOKEN(STR_HDDSEC_NVME_PORT11);
STRING_REF    SetupStrID_NVMePort11Disable=  STRING_TOKEN(STR_NVME_PORT_11_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort11Admin= STRING_TOKEN(STR_NVME_PORT_11_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort11User=   STRING_TOKEN(STR_NVME_PORT_11_USER_PW);

STRING_REF    SetupStrID_NVMePort12= STRING_TOKEN(STR_HDDSEC_NVME_PORT12);
STRING_REF    SetupStrID_NVMePort12Disable=  STRING_TOKEN(STR_NVME_PORT_12_DISABLE_PW);
STRING_REF    SetupStrID_NVMePort12Admin= STRING_TOKEN(STR_NVME_PORT_12_ADMIN_PW); //EIP577869*
STRING_REF    SetupStrID_NVMePort12User=   STRING_TOKEN(STR_NVME_PORT_12_USER_PW);


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
