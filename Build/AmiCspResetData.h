//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspResetData.h
    Ami Csp ResetData Header file.

**/
#ifndef __AMI_CSP_RESET_DATA_H__
#define __AMI_CSP_RESET_DATA_H__

#include <AmiPchResetPlatformSpecific.h>
#define AMI_PCH_GLOBAL_RESET_GUID {0x9db31b4c, 0xf5ef, 0x48bb, { 0x94, 0x2b, 0x18, 0x1f, 0x7e, 0x3a, 0x3e, 0x40 }}

UINTN   gAmiSbResetDataSize = sizeof(PCH_RESET_DATA);

PCH_RESET_DATA gAmiSbResetData = {
    PCH_PLATFORM_SPECIFIC_RESET_STRING,
    AMI_PCH_GLOBAL_RESET_GUID
};

#endif

