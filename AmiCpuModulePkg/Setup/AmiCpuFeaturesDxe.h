//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCpuFeaturesDxe.h
    Ami cpu features dxe header file.

**/

#ifndef __AMI_CPUFEATURES_DXE_H__
#define __AMI_CPUFEATURES_DXE_H__

#include <Token.h>
#include <SetupVariable.h>
#include <CpuCspLib.h>
#include <CpuInfoHob.h>
#include <Cpu.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>

#ifdef __cplusplus
extern "C" {
#endif

#define B_MSR_PLATFORM_INFO_PFAT_ENABLE_MASK                          BIT35

#define MSR_PLAT_FRMW_PROT_CTRL                                       0x00000110
#define B_MSR_PLAT_FRMW_PROT_CTRL_LK                                  BIT0
#define B_MSR_PLAT_FRMW_PROT_CTRL_PFAT_ENABLE_MASK                    BIT1
#define B_MSR_PLAT_FRMW_PROT_CTRL_S1                                  BIT2

#define MSR_TEMPERATURE_TARGET                                        0x000001A2
#define MSR_PACKAGE_POWER_SKU_UNIT                                    0x606
#define MSR_PACKAGE_POWER_SKU                                         0x614

//Cstate
#define C3_STATE   3
#define C6_STATE   6
#define C7_STATE   7
#define C8_STATE   8
#define C9_STATE   9
#define C10_STATE 10

UINT32
CheckSmxCapabilitiesOnChipset (
  VOID
  )
;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

