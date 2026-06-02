//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include "ConsoleDisplay.h"
#include "variable.h"
#include "Library/UefiLib.h"

// Function to handle selection of the file system
extern EFI_STATUS TseLaunchFileSystem (UINT32 Variable);

VOID TerminalUIHandleLaunchFileSystem(VOID)
{
    TseLaunchFileSystem(VARIABLE_ID_ADD_BOOT_OPTION);
}

VOID TerminalUIHandleLaunchFileSystemDriver(VOID)
{
    TseLaunchFileSystem(VARIABLE_ID_ADD_DRIVER_OPTION);
}
