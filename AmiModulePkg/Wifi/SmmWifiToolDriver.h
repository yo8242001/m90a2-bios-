//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __SMM_WIFI_TOOL_DRIVER__
#define __SMM_WIFI_TOOL_DRIVER__

#include <Uefi.h>
#include <PiSmm.h>

#include <Library/BaseLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/AmiBufferValidationLib.h>

#include <Protocol/SmmCpu.h>
#include <Protocol/SmmVariable.h>
#include <Protocol/SmmSwDispatch2.h>

#define WIFI_TOOL_SMI_NUMBER ((UINT8)0xEA)
#define WIFI_TOOL_SUCCESS ((UINT8)0x00)
#define WIFI_TOOL_FAIL ((UINT8)0x01)

/**
    AMI Wi-Fi Tool request type.
**/
enum WIFI_TOOL_REQUEST_TYPE {
    RequestTypeRead = 0x0,
    RequestTypeWrite,
    RequestTypeClearAll,
    RequestTypeGetCount,
    RequestTypeMax
};

#endif//__SMM_WIFI_TOOL_DRIVER__
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
