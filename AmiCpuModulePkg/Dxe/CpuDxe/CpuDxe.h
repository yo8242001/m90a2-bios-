//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file CpuDxe.h
    Cpu Dxe header file.

**/

#ifndef __CPU_DXE_H__
#define __CPU_DXE_H__


#include <Token.h>
#include <Cpu.h>
#include <SetupVariable.h>
#include <Protocol/MpService.h>
#include <Protocol/AmiCpuInfo.h>
#include <Protocol/AmiCpuInfo2.h>
#include <Protocol/LegacyBios.h>
#include <Protocol/Cpu.h>
#include <Library/HobLib.h>
#include <Library/PcdLib.h>
#include <Library/CpuCspLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Include/AmiHobs.h>

#define DELAY_CALCULATE_CPU_PERIOD  200     //uS

#ifdef __cplusplus
extern "C" {
#endif

// Define structures used and referenced in this file
typedef struct {
	BOOLEAN LimitCpuidSupport;
	BOOLEAN LimitCpuidEnable;
} CPU_FEATURES_STATUS;

UINT32 * GetPtrToPrivateAmiCpuInfo2Entry(
    IN UINT32 Package,
    IN UINT32 Core,
    IN UINT32 Thread
);

VOID CreatePrivateAmiCpuInfo2();

//APIC ID
//CPU NUM
#define PRIVATE_INFO_NUM_OF_CPU_DATA 2

typedef struct {
    AMI_CPU_INFO_2_PROTOCOL AmiCpuInfo2;
//??? Determine max structure size of UINT32s
    //  UINT32 # of populated Sockets 0
    //  ---------------------
    //  ---------------------
    //  ---Socket #0---
    //  UINT32 # of Cores
    //   ---Core #0---
    //  UINT32 # of Threads
    //   ---Thread #0---
    //  UINT32 APIC ID
    //  UINT32 CPU Num
    //   ---Thread #1---
    //  UINT32 APIC ID
    //  UINT32 CPU Num
    //  ---Core #1---
    //  ....
    //  ---------------------
    //  ---------------------
    //  ---Socket #1---
    //  UINT32 # of Cores
    //  ---Core # 0---
    //  UINT32 # of Threads
    //  ---Thread #0---
    //  ....
} PRIVATE_AMI_CPU_INFO_2_PROTOCOL;

extern PRIVATE_AMI_CPU_INFO_2_PROTOCOL *gPrivateAmiCpuInfo2;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

