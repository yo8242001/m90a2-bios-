//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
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
// $Header:\Universal\LEMStatusCode\LEMStatusCodeMapPei.c   2013/10/31 17:55:27    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/10/31 17:55:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMStatusCode\LEMStatusCodeMapPei.c $
//
// 1. 2013/10/31 17:55:40	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMStatusCodeMapPei.c
//
// Description: 
//    Define the lenovo style beep code.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <LEMStatusCode.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
STATUS_CODE_TO_BYTE_MAP LEMProgressBeepMap[] =
{
//#ifdef PEI_STATUS_CODE
//Recovery
//LEM_D20150731_FL_DisBeepWhenBBRStart-    { PEI_RECOVERY_STARTED, 0x01 },   //derek debug 1 long
//#endif
//#ifdef DXE_STATUS_CODE
//#endif
    {0,0}
};


STATUS_CODE_TO_BYTE_MAP LEMErrorBeepMap[] =
{

//Errors
//derek debug//bit4-bit7 represent beep type and bit0-bit3 represent beep num(only for pure beep)
//Regular boot
    { PEI_MEMORY_NOT_INSTALLED, 0x90 },       //3 short 1 long
    { PEI_MEMORY_INSTALLED_TWICE, 0x11 },     //1 short
    { PEI_DXEIPL_NOT_FOUND, 0x30 },           //1 long 1 long 1 short
    { PEI_DXE_CORE_NOT_FOUND, 0x40 },         //1 long 1 long 1 long 1 short
    { PEI_RESET_NOT_AVAILABLE, 0x50 },           //1 long 1 long 1 short 1 short
//Recovery
    { PEI_RECOVERY_FAILED, 0x03 },               //3 long
//S3 Resume
    { PEI_S3_RESUME_FAILED, 0x13 },              //3 short
//LEM_D20140418_CZ_No_Capsule Start	
    { PEI_RECOVERY_NO_CAPSULE, 0x12 },              //2 short
//LEM_D20140418_CZ_No_Capsule End	
//Errors
//Regular boot
/*
   { PEI_MEMORY_NOT_INSTALLED, 1 },
    { PEI_MEMORY_INSTALLED_TWICE, 1 },
    { PEI_DXEIPL_NOT_FOUND, 3 },
    { PEI_DXE_CORE_NOT_FOUND, 3 },
    { PEI_RESET_NOT_AVAILABLE, 7 },
//Recovery
    { PEI_RECOVERY_FAILED, 4 },
//S3 Resume
    { PEI_S3_RESUME_FAILED, 4 },
*/
    {0,0}
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
