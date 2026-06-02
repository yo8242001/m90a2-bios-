//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CpuPei.h
    Cpu Pei header file

**/

#ifndef __CPU_PEI_H__
#define __CPU_PEI_H__

#ifndef PEI_COMPILE
#define PEI_COMPILE	//This is used in Cpu.h.
#endif

#include <Token.h>
#include <Cpu.h>
#include <CpuCspLib.h>
#include <AmiNbMiscLib.h>
#include <AmiStatusCodes.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/BaseMemoryLib.h>
#include <Include/AmiHobs.h>

#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
