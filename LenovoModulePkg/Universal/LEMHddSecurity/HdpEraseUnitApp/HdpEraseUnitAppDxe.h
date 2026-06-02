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
// $Header:\Universal\LEMHddSecurity\HdpEraseUnitApp\HdpEraseUnitAppDxe.h   2012/12/3 10:47:45  DerekLun$
//
// $Revision:x 1
//
// $Date: 2012/12/3 10:47:49 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMHddSecurity\HdpEraseUnitApp\HdpEraseUnitAppDxe.h $
//
// 1. 2012/12/3 10:47:52  DerekLun
//    Initial Version 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  HdpEraseUnitAppDxe.h
//
// Description:	
//		
//<AMI_FHDR_END>
//******************************************************************************
#ifndef __HDP_ERASE_APP__H__
#define __HDP_ERASE_APP__H__
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Token.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)

typedef struct _LNV_HDPS_INFO
{
	UINT8   	ActualHardDiskPortNumber; 
    UINT8   	SetupDisplayedHardDiskPortNumber;        // default should be the same as ActualHardDiskPortNumber 
    UINT8   	HardDiskPasswordStatus; 
         // = 0 if none of hard disk password was installed 
         // = 1 if only User hard disk password was installed 
         // = 2 if both User and Master password were installed, user login use UHDP 
         // = 3 if both User and Master password were installed, user login use MHDP 
 	UINT8		EnhancedEraseModeSupport;
     // = 0 if enhanced erase mode is supported 
     // = 1 if enhanced erase mode is not supported 
   
	UINT8		Present;
   // = 0 if Hard Disk is not present in this port 
   // = 1 if Hard Disk is present in this port 

    UINT8   	Reserved[15]; 

	UINT8		HardDiskName[40];
	UINT8		HardDiskSerialNumber[20];
//    UINT8       Reserved2[20];
}LNV_HDPS_INFO;


typedef struct _LNV_HDPS_TABLE
{
	CHAR8	Signature[8];//_LNVHDS_
	UINT16	StrucSize;
	UINT8	NumberOfHdd;
	UINT8	Reserved[5];
	LNV_HDPS_INFO	HDS_INFO[SETUP_MAX_HDD_NUMBER];
}LNV_HDPS_TABLE;

typedef struct _LNV_HDPS_TABLE_ADDRESS
{
	CHAR8	Signature[8];//_LNVHDS_
	UINT64	HDPTableAddr;
}LNV_HDPS_TABLE_ADDRESS;

#pragma pack()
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
