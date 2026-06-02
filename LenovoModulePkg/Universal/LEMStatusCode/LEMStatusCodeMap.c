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
// $Header:\Universal\LEMStatusCode\LEMStatusCodeMap.c   2013/10/31 17:55:59    DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/10/31 17:56:05  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMStatusCode\LEMStatusCodeMap.c $
//
// 1. 2013/10/31 17:56:08	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMStatusCodeMap.c
//
// Description: 
//   Define the lenovo style beep code.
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
 //derek debug//bit4-bit7 represent beep type and bit0-bit3 represent beep num(only for pure beep)

    { DXE_ARCH_PROTOCOL_NOT_AVAILABLE, 0x12 },     //2 short
    { DXE_NO_CON_OUT, 0x60 },                   //1 long 1 short
    //-    { DXE_NO_CON_IN, 0x60 },                       //1 long 1 long 1 short 1 short 1 short
//    { DXE_INVALID_PASSWORD, 0x70 },                //1 long 1 short 1 short
    { DXE_FLASH_UPDATE_FAILED, 0x80 },             //1 long 1 short 1 short 1 short
    { DXE_RESET_NOT_AVAILABLE, 0x14 },             //4 short
//    { DXE_PCI_BUS_OUT_OF_RESOURCES, 0x04},         //4 long
/*        
    { DXE_ARCH_PROTOCOL_NOT_AVAILABLE, 4 },
    { DXE_NO_CON_OUT, 5 },
    { DXE_NO_CON_IN, 5 },
    { DXE_INVALID_PASSWORD, 1 },
    { DXE_FLASH_UPDATE_FAILED, 6 },
    { DXE_RESET_NOT_AVAILABLE, 7 },
    { DXE_PCI_BUS_OUT_OF_RESOURCES, 8},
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
