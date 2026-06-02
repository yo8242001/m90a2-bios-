//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdatePeiSaPolicy.c
    This file provides services for SA policy update in PEI phase.

**/

#include <Token.h>
#include <Efi.h>
#include <Library/DebugLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Library/AmiOemUpdatePeiPolicyLib.h>
#include <PolicyUpdateMacro.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspsUpd.h>
#endif

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------

/**
    Ami override policy function.

    @param PeiServices pointer to PEI services
    @param SiPreMemPolicyPpi pointer to SiPreMem Pet policy
	@param FspsUpd      Pointer to Fsp-S Upd data

    @retval EFI_STATUS Return EFI status.
**/

VOID
AmiUpdatePeiSaPolicyInit(
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT VOID                 *SiPolicyPpiPtr,
	IN VOID                     *FspsUpd
)
{
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    EFI_STATUS              Status;
#endif
    HOST_BRIDGE_PEI_CONFIG  *HostBridgePeiConfig = NULL;

#if FixedPcdGetBool(PcdFspModeSelection) == 0
    Status = GetConfigBlock((VOID *)SiPolicyPpiPtr, &gHostBridgePeiConfigGuid, (VOID *)&HostBridgePeiConfig);
    ASSERT_EFI_ERROR(Status);
#endif

    // Skip PamLock in RC code, move to SaPamLock in NbDxe.c
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.SkipPamLock, HostBridgePeiConfig->SkipPamLock, TRUE);
}

/**
    This function performs SA PEI Platform Policy initialization.

    @param SiPolicyPpiPtr - The SA Platform Policy PPI instance

    @retval EFI_SUCCESS

**/

EFI_STATUS
EFIAPI
AmiUpdatePeiSaPolicy(
    IN OUT  VOID    *SiPolicyPpiPtr
)
{
    CONST EFI_PEI_SERVICES  **PeiServices;
    EFI_STATUS              Status;
    UINT16                  BoardId;
    VOID                    *FspsUpd = NULL;

    DEBUG((DEBUG_INFO, "AmiUpdatePeiSaPolicy Start.\n"));

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspsUpd = (FSPS_UPD *) PcdGet32 (PcdFspsUpdDataAddress);
    ASSERT (FspsUpd != NULL);
#endif

    PeiServices = GetPeiServicesTablePointer();

    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR (Status);

    AmiUpdatePeiSaPolicyInit(PeiServices, SiPolicyPpiPtr, FspsUpd);

    AmiOemUpdatePeiSaPolicy(PeiServices, SiPolicyPpiPtr, FspsUpd, BoardId);

    DEBUG((DEBUG_INFO, "AmiUpdatePeiSaPolicy End.\n"));

    return EFI_SUCCESS;
}

