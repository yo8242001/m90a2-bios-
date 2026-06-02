//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardPeiApRecoveryCapsule.h
    This file is used for BIOS Guard flash tool executed "/recovery" and "/capsule".

**/

#ifndef _BIOS_GUARD_PEI_AP_RECOVERY_CAPSULELIB_H_
#define _BIOS_GUARD_PEI_AP_RECOVERY_CAPSULELIB_H_

#include <PiPei.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/DebugLib.h>
#include <BiosGuard.h>
#include "AmiCertificate.h"
#include <FlashUpd.h>
#include <CpuRegs.h>
#include <Setup.h>
#include "Token.h"
#include <Ppi/SiPolicy.h>
#include <Library/ConfigBlockLib.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Library/MmPciLib.h>
#include <Library/IoLib.h>
#include <Library/PcdLib.h>
#include <AmiBiosGuard.h>
#include <SetupVariable.h>
#include <Register/PchRegs.h>
#include <AmiPchRegsPmc.h>
#include <AmiPchRegsLpc.h>
#include <PolicyUpdateMacro.h>
#include <FspmUpd.h>

EFI_STATUS
EFIAPI
BiosGuardSiPreMemPolicyOverride (
    IN EFI_PEI_SERVICES                   **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR          *NotifyDescriptor,
    IN VOID                               *InvokePpi
);

static EFI_PEI_NOTIFY_DESCRIPTOR BiosGuardSiPreMemPolicyOverrideNotifyList[] = {
    {   EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK |  EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gSiPreMemPolicyPpiGuid,
        BiosGuardSiPreMemPolicyOverride
    },
};

#endif

