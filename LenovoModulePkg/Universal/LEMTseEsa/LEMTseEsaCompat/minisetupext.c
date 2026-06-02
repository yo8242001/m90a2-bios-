//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2015, American Megatrends, Inc.        **//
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
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/TseLite/minisetupext.c $
//
// $Author: Arunsb $
//
// $Revision: 50 $
//
// $Date: 5/25/12 1:14a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

/** @file minisetupext.c
    This file contains code for entrypoint and setup loop

**/

#include "minisetup.h"

/**
    Function to check the quick boot enable option

    @param void

    @retval void

        Notes       :   if NVRAM variable field AMISilentBoot = 0, then disable silent
        mode else enable In case of error reading the Setup variable,
        then return as silent boot disable

**/
//VOID CheckEnableQuietBoot( VOID )
VOID
Enable_AMITSESETUP_AMISilentBoot(VOID)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VariableSize = sizeof(AMITSESETUP);
    static EFI_GUID             AmiTseSetupguid = AMITSESETUP_GUID;
    UINT32                      AmiTseSetupAttr = 0;
    AMITSESETUP                 AmiTseData;
    
    MemSet( &AmiTseData, sizeof(AMITSESETUP), 0 );
    
    Status = gRT->GetVariable ( L"AMITSESetup",
                                &AmiTseSetupguid,
                                &AmiTseSetupAttr,
                                &VariableSize,
                                &AmiTseData );
    if(!EFI_ERROR(Status) && AmiTseData.AMISilentBoot) return;
    
    if(EFI_ERROR(Status))
        AmiTseSetupAttr = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS;
    
    AmiTseData.AMISilentBoot = 1;
    Status = gRT->SetVariable ( L"AMITSESetup",
                        &AmiTseSetupguid,
                        AmiTseSetupAttr,
                        VariableSize,
                        &AmiTseData );
    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
