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


extern BOOT_FLOW    *gBootFlowTable;

VOID
gBootFlowTabledirection(VOID)
{
    BOOT_FLOW *bootFlowPtr;
    
    bootFlowPtr = gBootFlowTable;
    for ( bootFlowPtr = gBootFlowTable;
        bootFlowPtr->Condition != BOOT_FLOW_CONDITION_NULL; bootFlowPtr++ )
    {
        if(bootFlowPtr->Condition == BOOT_FLOW_CONDITION_FIRST_BOOT)
        {
            if(bootFlowPtr->PageFormID == MAIN_MAIN)
                bootFlowPtr->PageFormID = LEM_MAIN_MAIN;
            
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
