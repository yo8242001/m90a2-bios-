//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardPolicyOverride.h
    Header file for BiosGuardPolicyOverride sub-component

**/

#ifndef _BIOS_GUARD_POLICY_OVERRIDE_H_
#define _BIOS_GUARD_POLICY_OVERRIDE_H_

#include <Library/IoLib.h>
#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/MmPciLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Pi/PiFirmwareVolume.h>
#include <Pi/PiFirmwareFile.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Ppi/SiPolicy.h>
#include "BaseCryptLib.h"
#include <Token.h>
#include <SetupVariable.h>

#include <Library/PciSegmentLib.h>
#include <Register/PchRegs.h>
#include <Register/FlashRegs.h>
#include <AmiPchRegsSpi.h>
#include <PolicyUpdateMacro.h>
#include <SaConfigHob.h>
#if FixedPcdGetBool(PcdFspWrapperEnable) == 1
#include <FspsUpd.h>
#endif
#include <PchBdfAssignment.h>

#define BIOS_GUARD_PUB_KEY_FFS_FILE_RAW_GUID \
    {0x8e295870, 0xd377, 0x4b75, {0xbf, 0xdc, 0x9a, 0xe2, 0xf6, 0xdb, 0xde, 0x22}}

#define  KBShift  10
#define  MBShift  20
#define  Disable  0
#define  Enable   1

#if defined(BUILD_WITH_GLUELIB)
#undef SetMem
VOID *
SetMem (
  OUT VOID *Buffer,
  IN UINTN Length,
  IN UINT8 Value
  )
{
  return GlueSetMem (Buffer, Length, Value);
}

#undef CopyMem
VOID *
EFIAPI
CopyMem (
  OUT VOID       *DestinationBuffer,
  IN CONST VOID  *SourceBuffer,
  IN UINTN       Length
  )
{
  return GlueCopyMem (DestinationBuffer, SourceBuffer, Length);
}
#endif

EFI_STATUS
EFIAPI
BiosGuardPolicyOverride (
    IN CONST EFI_PEI_SERVICES       **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDesc,
    IN VOID                         *Ppi
);

#endif

