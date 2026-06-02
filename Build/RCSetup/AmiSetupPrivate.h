/**@file

@copyright
  INTEL CONFIDENTIAL
  Copyright 2010 - 2017 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#ifndef __AmiSetupPrivate__H__
#define __AmiSetupPrivate__H__
#ifdef __cplusplus
extern "C" {
#endif

#ifndef VFRCOMPILE
#include <PlatformBoardType.h>
#include <Protocol/DevicePath.h>
#include <Protocol/DiskInfo.h>
#include <Protocol/IdeControllerInit.h>
#include <Protocol/PciIo.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/HiiLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/IoLib.h>
#include <Library/DevicePathLib.h>
#include <Library/PciSegmentLib.h>
#include <IndustryStandard/Pci30.h>
#include <IndustryStandard/SmBios.h>

EFI_STATUS HiiLibGetString(
  IN EFI_HII_HANDLE HiiHandle, 
  IN STRING_REF StringId, 
  IN OUT UINTN *StringSize, 
  OUT EFI_STRING String
  );

EFI_STRING
EFIAPI
HiiConstructRequestString (
  IN EFI_STRING      RequestString, OPTIONAL
  IN UINTN           Offset,
  IN UINTN           Width
  );

#define INVALID_HII_HANDLE NULL
#endif

#include <Token.h>
#include <SetupVariable.h>
#include <OemSetup.h>
#include <Library/AmiSetupLibrary.h>
#include <Library/PttHeciLib.h>

extern ME_SETUP         mMeSetup;
extern EFI_GUID         gAmiTseNVRAMUpdateGuid;

// AcpiSetup.c
VOID
InitAcpiSetupCallback (
  VOID
  );

// ConnectivitySetup.c
VOID
InitCnvSetupCallback (
  VOID
  );

// CpuSetup.c
EFI_STATUS
EFIAPI
InitCpuMntrDefault (
  IN VOID
  );

VOID
InitCpuSetupCallback (
  VOID
  );

// MeSetup.c
VOID
InitMeSetupCallback (
  VOID
  );

VOID
MeExtractConfig ();

// IccSetup.c
VOID
InitIccSetupCallback (
  VOID
  );

VOID
IccExtractConfig (
  VOID
  );

// OverClockSetup.c
VOID
InitOcSetupCallback (
  VOID
  );

//DebugSetup.c
VOID
InitDebugSetupCallback (
  VOID
  );

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif
