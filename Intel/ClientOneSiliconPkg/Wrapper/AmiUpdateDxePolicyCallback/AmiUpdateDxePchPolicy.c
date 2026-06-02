//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdateDxePchPolicy.c
    AmiUpdateDxePchPolicy driver to update Pch policy during Dxe.

**/

#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiOemUpdateDxePolicyLib.h>
#include <Protocol/PchPolicy.h>
#include <PchPcieRpConfig.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>

PCH_PCIE_DEVICE_OVERRIDE AmiOverridePcieDeviceUpdateTable[]=
{
// This header file is from the OUTPUTREGISTER "AmiPcieDeviceOverrideTable" in ClientOneSiliconPkg\Wrapper\Wrapper.sdl
  #include <AmiPcieDeviceOverrideTable.h>
};


/**
    Ami DXE driver to update Pch policy during Dxe

    @param[in]  Event                  The Event this notify function registered to.
    @param[in]  Context                Pointer to the context data.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiUpdateDxePchPolicy(
    IN EFI_EVENT                Event,
    IN VOID                     *Context
)
{
    EFI_STATUS                  Status;
    UINT16                      BoardId;
    PCH_POLICY_PROTOCOL         *PchPolicy;
    PCIE_RP_DXE_CONFIG          *PchPcieRpDxeConfig;
    UINT16                      PcieDeviceUpdateTableCounter=0;
    UINT16                      AmiOverridePcieDeviceUpdateTableCounter=0;
    UINTN                       VarSize;
    PCH_PCIE_DEVICE_OVERRIDE    *MergePcieDeviceUpdateTable;
    
    DEBUG((EFI_D_INFO, "AmiUpdateDxePchPolicy Start.\n"));
    
    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
      gBS->CloseEvent (Event);
      return Status;
    }    

    Status = gBS->LocateProtocol (&gPchPolicyProtocolGuid, NULL, (VOID **) &PchPolicy);
    ASSERT_EFI_ERROR(Status);  
    
    //Counter AmiOverridePcieDeviceTable size    
    for (AmiOverridePcieDeviceUpdateTableCounter = 0; AmiOverridePcieDeviceUpdateTable[AmiOverridePcieDeviceUpdateTableCounter].VendorId != 0; AmiOverridePcieDeviceUpdateTableCounter++) {}

    if(AmiOverridePcieDeviceUpdateTableCounter > 0)  {
        Status = GetConfigBlock ((VOID*) PchPolicy, &gPchPcieRpDxeConfigGuid, (VOID*) &PchPcieRpDxeConfig);
        ASSERT_EFI_ERROR (Status);
        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_ERROR, "Failed to GetConfigBlock PchPolicy gPchPcieRpDxeConfigGuid\n"));
            goto OemUpdate;
        } 
    
        //Counter PcieDeviceTable size
        for (PcieDeviceUpdateTableCounter = 0; PchPcieRpDxeConfig->PcieDeviceOverrideTablePtr[PcieDeviceUpdateTableCounter].VendorId != 0; PcieDeviceUpdateTableCounter++) {}        
        // Allocate memory for MergePcieDeviceUpdateTable
        VarSize = (PcieDeviceUpdateTableCounter + AmiOverridePcieDeviceUpdateTableCounter + 1) * sizeof (PCH_PCIE_DEVICE_OVERRIDE);
        MergePcieDeviceUpdateTable = AllocateZeroPool (VarSize);
        if (MergePcieDeviceUpdateTable == NULL) {
            DEBUG ((DEBUG_ERROR, "Failed to allocate MergePcieDeviceUpdateTable size\n"));
            goto OemUpdate;
        }
        // Merge PcieDeviceOverrideTablePtr and AmiOverridePcieDeviceUpdateTable    
        CopyMem (MergePcieDeviceUpdateTable, PchPcieRpDxeConfig->PcieDeviceOverrideTablePtr, PcieDeviceUpdateTableCounter * sizeof (PCH_PCIE_DEVICE_OVERRIDE));
        CopyMem (MergePcieDeviceUpdateTable + PcieDeviceUpdateTableCounter, AmiOverridePcieDeviceUpdateTable, (AmiOverridePcieDeviceUpdateTableCounter + 1) * sizeof (PCH_PCIE_DEVICE_OVERRIDE));
        PchPcieRpDxeConfig->PcieDeviceOverrideTablePtr = MergePcieDeviceUpdateTable;
        DEBUG((EFI_D_INFO, "Override PchPcieRpDxeConfig->PcieDeviceOverrideTablePtr:%X\n",PchPcieRpDxeConfig->PcieDeviceOverrideTablePtr));
    }

OemUpdate:
    AmiOemUpdateDxePchPolicy(PchPolicy, BoardId);     
    
    DEBUG((EFI_D_INFO, "AmiUpdateDxePchPolicy End.\n"));

    gBS->CloseEvent (Event);
    
    return EFI_SUCCESS;
}
