//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdateDxeCpuPolicy.c
    AmiUpdateDxeCpuPolicy driver to update Cpu policy during Dxe.

**/

#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiOemUpdateDxePolicyLib.h>
#include <Protocol/CpuPolicyProtocol.h>

/**
    Ami DXE driver to update Cpu policy during Dxe

    @param[in]  Event                  The Event this notify function registered to.
    @param[in]  Context                Pointer to the context data.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiUpdateDxeCpuPolicy(
    IN EFI_EVENT                Event,
    IN VOID                     *Context
)
{
    EFI_STATUS                  Status;
    UINT16                      BoardId;
    DXE_CPU_POLICY_PROTOCOL     *DxeCpuPolicy;
    
    DEBUG((EFI_D_INFO, "AmiUpdateDxeCpuPolicy Start.\n"));
    
    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR(Status);
    
    Status = gBS->LocateProtocol (&gDxeCpuPolicyProtocolGuid, NULL, (VOID **) &DxeCpuPolicy);
    ASSERT_EFI_ERROR(Status); 
    
    AmiOemUpdateDxeCpuPolicy(DxeCpuPolicy, BoardId);
    
    DEBUG((EFI_D_INFO, "AmiUpdateDxeCpuPolicy End.\n"));

    gBS->CloseEvent (Event);
    
    return EFI_SUCCESS;
}
