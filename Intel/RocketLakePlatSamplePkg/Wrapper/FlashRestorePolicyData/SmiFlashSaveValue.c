//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Dxe.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <AmiCspVariables.h>
#include <AmiFlashRestorePolicyData.h>
#include <Protocol/Smiflash.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

FLASH_RESTORE_SETUP_POLICY  gFlashRestoreSetupPolicy;    
BOOLEAN                     gSmiFlashUpdate = FALSE;


//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
    This function save the Special Setup item value before Flash BIOS.

    @retval VOID
    
**/
VOID
PreserveSetupPolicyData(
    VOID
)
{
    UINTN           VariableSize;
    EFI_STATUS      Status;
    AMI_SB_SETUP    AmiSbSetup;
    UINT32          VarAttr;
    EFI_GUID        AmiSbSetupGuid = AMI_SB_SETUP_GUID;    

    VariableSize = sizeof(AMI_SB_SETUP);
    
    Status = pRS->GetVariable(AMI_SB_SETUP_NAME,
                            &AmiSbSetupGuid,
                            &VarAttr,
                            &VariableSize,
                            &AmiSbSetup);   

    if(!EFI_ERROR(Status) && AmiSbSetup.SataInterfaceMode != 0)
    {
#if Restore_SATA_MODE_SUPPORT        
        {
            UINT32          Index;
            
            gFlashRestoreSetupPolicy.SataInterfaceMode = AmiSbSetup.SataInterfaceMode;
            for(Index = 0; Index < PCH_MAX_PCIE_ROOT_PORTS; Index++)
            {
                gFlashRestoreSetupPolicy.RstPcieRemapEnabled[Index] = AmiSbSetup.RstPcieRemapEnabled[Index];
            }
            gFlashRestoreSetupPolicy.HybridStorageMode = AmiSbSetup.HybridStorageMode;
        }
#endif        
        gSmiFlashUpdate = TRUE;
    }
}

/**
    This function restore special item value for PEI policy.
    Create FlashRestoreSetupPolicyVar variable for PEI phase to update policy.

    @retval VOID
    
**/
VOID
RestoreSetupPolicyData(
    VOID
)
{
    UINTN       VariableSize;
    EFI_STATUS  Status;
    UINT32      VarAttr;

    if (!gSmiFlashUpdate) {
        return;
    }

    //BIOS have flash NVRAM. restore special item value for PEI policy.
    VarAttr = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE;
    
    VariableSize = sizeof(FLASH_RESTORE_SETUP_POLICY);
    
    Status = pRS->SetVariable(FlashRestoreSetupPolicyName,
                            &gFlashRestoreSetupPolicyGuid,
                            VarAttr,
                            VariableSize,
                            &gFlashRestoreSetupPolicy);      
}

