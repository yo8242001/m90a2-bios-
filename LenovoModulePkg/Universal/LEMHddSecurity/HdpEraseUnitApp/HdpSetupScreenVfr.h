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

//******************************************************************************
// $Header:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpSetupScreen\HdpSetupScreenVfr.h   2012/12/3 9:36:05  DerekLun$
//
// $Revision:x 1
//
// $Date: 2012/12/3 9:36:25 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpSetupScreen\HdpSetupScreenVfr.h $
//
// 1. 2012/12/3 9:36:33  DerekLun
//    Initial Version for Hdp Setup Screen
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  HdpSetupScreenVfr.h
//
// Description:	
//		
//<AMI_FHDR_END>
//******************************************************************************
#ifndef __HDP_ERASE_SETUP_VFR__H__
#define __HDP_ERASE_SETUP_VFR__H__
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
//#include <HdpSetupScreenStrTokens.h>
#include <Token.h>

#ifndef VFRCOMPILE
#include <AmiDxeLib.h>
#endif
#include <Setup.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define HDPERASE_FORM_SET_CLASS 0x41
#define HDPERASE_FORMID 1
#define HDPERASE_INTERACTIVE_KEY 0x2e

#define	HDD_SERIAL_NUMBER 20
//#define TIMER_ONE_SECOND  10000000
#define TIMER_ONE_SECOND    (10 * 1000 * 1000)

//{43DFD6C6-17A9-4774-9305-9C5C7D427E1E}
#define HDPERASE_FORM_SET_GUID { 0x43DFD6C6, 0x17A9, 0x4774, 0x93, 0x05, 0x9C, 0x5C, 0x7d, 0x42, 0x7e, 0x1e }

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
