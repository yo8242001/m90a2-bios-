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

//*************************************************************************
// $Header: \LenovoPkg\Universal\Computrace\ComputraceLib.h     2017/01/04 17:33:33 IvanHu $
//
// $Revision: 1 $
//
// $Date: 2017/01/04 17:33:33 $
//*************************************************************************
// Revision History
// ----------------
// $Log: \LenovoPkg\Universal\Computrace\ComputraceLib.h $ 
// 
// 1     2017/01/04 17:33:33 IvanHu
//
//**********************************************************************
#ifndef __COMPUTRACE_LIB_HEADER__
#define __COMPUTRACE_LIB_HEADER__

#include "efi.h"

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define ABSOLUTE_VENDOR_GUID \
  { 0x69d88529, 0xdb90, 0x4e0f, 0x83, 0x9b, 0xbf, 0xc1, 0xb8, 0x9e, 0xa9, 0x89 }

EFI_GUID gOptROMSection = {0x31e5caf3, 0xa471, 0x4e73, 0x9f, 0x93, 0x6f, 0x59, 0xdd, 0x44, 0x24, 0xf1};

#define ATAPI_DEVICE                   0x8000

// Define computrace feature
#define  COMPUTRACE_IDENTIFY            0x01

// Define computrace sub ID
#define COMPUTRACE_ROM_ENABLE          0x01
#define COMPUTRACE_ROM_DISABLE         0x02
#define COMPUTRACE_ROM_SHOW_MSG        0x03
#define COMPUTRACE_ROM_NO_SHOW_MSG     0x04
#define COMPUTRACE_ROM_GET_STS         0x05

// Define computrace flags
#define COMPUTRACE_ENABLE_FLAG         BIT0
#define MEMORY_MISMATCH_FLAG           BIT1
#define HDD_MISMATCH_FLAG              BIT2
#define CDROM_MISMATCH_FLAG            BIT3
#define COMPUTRACE_FLAG_MASK           0x0f//BIT0+BIT1+BIT2+BIT3
#define COMPUTRACE_MISMATCH_FLAG_MASK  0x0e//BIT1+BIT2+BIT3

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
VOID OnComputraceReadyToBoot (IN EFI_EVENT	Event, IN void *Context);
//VOID OnComputraceLegacyBoot ( EFI_EVENT Event, VOID *Context );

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
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
