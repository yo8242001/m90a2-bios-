//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NvmeUnlockPei.h

**/
#include <Uefi.h>
#include <PiPei.h>
#include <Library/PeiServicesLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>
#include <Library/LockBoxLib.h>
#include <Ppi/OpalDeviceInfo.h>
#include <Ppi/SmmCommunication.h>
#include <Protocol/SmmCommunication.h>
#include <IndustryStandard/Pci22.h>
#include <NvmeRstPwdIncludes.h>

EFI_STATUS
EFIAPI
PostScriptTableCallback(
    IN  EFI_PEI_SERVICES               **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR      *NotifyDesc,
    IN  VOID                           *InvokePpi
);
