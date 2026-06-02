//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2011, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
#include <EFI.h>
#include <AmiLib.h>
#include "AutoId.h"
#include "minisetup.h"
#include <token.h>
#include <Setup.h>


extern BOOT_FLOW    *gBootFlowTable;
EFI_STATUS LEMOsUpdateCapsuleWrap (BOOT_FLOW *bootFlowPtr);

UINT32
GetCurrentBootFlow(VOID)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          BootFlow = BOOT_FLOW_CONDITION_NORMAL;
    UINTN                           Size = sizeof(UINT32);
    EFI_GUID                        gBootFlowVariableGuid = BOOT_FLOW_VARIABLE_GUID;
    
    
    Status = gRT->GetVariable(L"BootFlow", &gBootFlowVariableGuid, NULL, &Size, &BootFlow);
    
    return BootFlow;
}

VOID
OsUpdateCapsuleWrapLEMOverride(VOID)
{
    BOOT_FLOW *bootFlowPtr;
    
    bootFlowPtr = gBootFlowTable;
    for ( bootFlowPtr = gBootFlowTable;
        bootFlowPtr->Condition != BOOT_FLOW_CONDITION_NULL; bootFlowPtr++ )
    {
        if(bootFlowPtr->Condition == BOOT_FLOW_CONDITION_OS_UPD_CAP)
        {
            bootFlowPtr->CallbackFunction = &LEMOsUpdateCapsuleWrap;
            
            return;
        }
    }
}

//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2011, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
