//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file CommonTraceHubDbgAgent.c
   Defines common functions used by TraceHub Debug Agent library.

*/

//---------------------------------------------------------------------------

#include <CommonTraceHubSupport.h>

#pragma optimize( "", off )

EFI_GUID gTraceHubDebugDataGuid = TRACE_HUB_DATA_GUID;
EFI_GUID gTraceHubDebugBkpDataGuid = TRACE_HUB_BKP_DATA_GUID;

UINTN gThDebugDataBaseAddress = 0;
UINTN gDebugDataBaseAddress = 0;

#pragma optimize( "", on )
