//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: /Aptio/Projects/Venice(LENOVO)/IbexPeak/Lenovo/OEMSWSMI/LenovoSetupSwSmi/SetupLoadDefault/SetupLoadDefaultDXE.c 1     09/02/06 3:5 $
//
//******************************************************************************
// Revision History
// ----------------
//
// 2     12/17/07 11:20a Duly Du
// Fix issue that setup load default can not be changed by SMI tool on some boards
// It should not be dependent on Monotonic counter.
//
// 1     11/15/07 18:00p Duly Du
// Create Setup Load Default DXE module, clear SLD_Flag variable if needed
//
//******************************************************************************
// Module specific Includes
#include "Efi.h"
#include <DXE.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\Variable.h>
#include "Setup.h"
#include <GenericVar.h>


/**
    Procedure:    SetupLoadDefaultDxe_Init
    Description:  
        
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SetupLoadDefaultDxe_Init(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VariableSize = 0;
    UINT32                      AmiTseSetupAttr = 0;
//LEM_D20110627_SometimesGetPWDError >>>
    EFI_GUID                    gAmiTseSetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                 AmiTseData = {0};
//LEM_D20110627_SometimesGetPWDError <<<
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetupLoadDefaultDxe_Init entry \n"));
    
//LEM_D20110627_SometimesGetPWDError >>>
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable ( L"AMITSESetup",
                      &gAmiTseSetupGuid,
                      &AmiTseSetupAttr,
                      &VariableSize,
                      &AmiTseData );
    if(EFI_ERROR(Status)){
        AmiTseSetupAttr = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS;    //L"AMITSESetup"
        MemSet((VOID*)&AmiTseData, sizeof(AMITSESETUP), 0);
        AmiTseData.AMISilentBoot = DEFAULT_QUIET_BOOT;
        
        pRS->SetVariable (  L"AMITSESetup",
                &gAmiTseSetupGuid,
                AmiTseSetupAttr,
                VariableSize,
                &AmiTseData );
    }
//LEM_D20110627_SometimesGetPWDError <<<
    
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
