//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <PiDxe.h>

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include "../NVRAM/NVRAM.h"

//E5C61161-6BF4-49D0-810D-C7287BBB35E6
#define CACHE_VARIABLE_HOB_GUID \
    { \
        0xE5C61161, 0x6BF4, 0x49D0, {0x81, 0x0D, 0xC7, 0x28, 0x7B, 0xBB, 0x35, 0xE6} \
    }
