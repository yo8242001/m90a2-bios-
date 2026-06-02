//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiRtErrorLoggingLib.h
  This file contains Ami Runtime Error Logging library Miscellaneous 
  functions and data structure definitions for both PEI & DXE stages.
  
*/
#ifndef __AMI_RT_ERROR_LOGGING_LIB_H__
#define __AMI_RT_ERROR_LOGGING_LIB_H__

#ifdef __cplusplus
extern "C" {
#endif

UINT32
GetNbPcieContext(
    UINT32  *ErrorSourceId
);

EFI_STATUS
ElogGenerateNmiNow(
    VOID
);

#ifdef __cplusplus
}
#endif
#endif
