//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiFlashRestorePolicyData.h
    Acoustic header file

**/

#ifndef  __AMI_FLASH_RESTORE_POLICY_DATA_H_
#define  __AMI_FLASH_RESTORE_POLICY_DATA_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include <PchAccess.h>
#include <PchLimits.h>


//---------------------------------------------------------------------------

typedef struct {
  UINT8 SataInterfaceMode;
  UINT8 RstPcieRemapEnabled[PCH_MAX_PCIE_ROOT_PORTS];
  UINT8 HybridStorageMode;
} FLASH_RESTORE_SETUP_POLICY;

EFI_GUID    gFlashRestoreSetupPolicyGuid = { 0x99f59721, 0xf9a2, 0x469a, { 0xaf, 0xde, 0x77, 0xee, 0xf3, 0xa5, 0x86, 0x7d } };
CHAR16      FlashRestoreSetupPolicyName[] = L"FlashRestoreSetupPolicyVar"; 
CHAR16      Monotonic[] = L"MonotonicCounter"; 

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif 

