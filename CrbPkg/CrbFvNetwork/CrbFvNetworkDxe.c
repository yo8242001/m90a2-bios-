//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <Token.h>
#include <Library/DxeServicesTableLib.h>
#include <AmiDxeLib.h>
#include <NetworkStackSetup.h>
#include "CrbFvNetworkDxe.h"
#include <Setup.h>

EFI_STATUS
EFIAPI
FvNetworkDxeEntryPoint(
	IN EFI_HANDLE       ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_HANDLE             FwVolHandle;
    UINTN                  VarSize;
    EFI_STATUS             Status;
    SETUP_DATA             SetupData;
    BOOLEAN                IsPublish = FALSE;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    if (PcdGetEx8(&gCrbPkgTokenSpaceGuid, PcdFvNetworkbePublishedFlag) == 1) {
        return EFI_UNSUPPORTED;
    }

    // Check if Network is enabled
    if (FvNetworkPublishPolicy()) {
        DEBUG((DEBUG_INFO, "Policy to publish FV_NETWORK.\n"));
        IsPublish = TRUE;
    }
    
    if (IsPublish == FALSE){      
        // Check if CSM_SUPPORT is enabled or fastboot is enabled
#if MOVE_CSM_TO_FVNETWORK == 1
        VarSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable (L"Setup", &gSetupVariableGuid, NULL, &VarSize, &SetupData);
        if (!EFI_ERROR (Status)) {
            if ((SetupData.CsmSupport == 0x1) || (SetupData.FastBoot == 0x0))
                IsPublish = TRUE;
        }
#else
        VarSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable (L"Setup", &gSetupVariableGuid, NULL, &VarSize, &SetupData);
        if (!EFI_ERROR (Status)) {
            if (SetupData.FastBoot == 0x0)
                IsPublish = TRUE;
        }
#endif
    }

    if (PcdGetEx8(&gCrbPkgTokenSpaceGuid, PcdFvNetworkPublishFlag) == 1) {
        IsPublish = TRUE;
    }

    if (IsPublish == FALSE) return EFI_UNSUPPORTED;
    
    if (IsPublish == TRUE){
        PcdSetEx8S(&gCrbPkgTokenSpaceGuid, PcdFvNetworkbePublishedFlag, 0x1);
        DEBUG((DEBUG_INFO, "Publish FV_NETWORK region\n"));
        gDS->ProcessFirmwareVolume(
        (VOID *) (UINTN)PcdGet32(PcdFvNetworkBaseAddress),
        PcdGet32(PcdFvNetworkSize),
        &FwVolHandle
        );
    
        gDS->Dispatch();
          
        return EFI_SUCCESS;
    }

    return EFI_UNSUPPORTED;
}
