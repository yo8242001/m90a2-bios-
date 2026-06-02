//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtCompatiblity.h

**/
#ifndef _AMT_COMPATIABLITY_H
#define _AMT_COMPATIABLITY_H

#include <MeBiosPayloadHob.h>
#include <MeBiosPayloadData.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>

//OEM Commem Protocol
#define MBP_WRAP_PROTOCOL_GUID \
        { 0x2f5dd2d, 0xad22, 0x4ad0, { 0x83, 0x88, 0xd1, 0x26, 0x5e, 0xab, 0xdc, 0xb7 }}

#endif //_AMT_COMPATIABLITY_H
