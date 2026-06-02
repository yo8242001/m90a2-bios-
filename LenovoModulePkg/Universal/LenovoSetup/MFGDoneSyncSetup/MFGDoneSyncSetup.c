//*                  Copyright (c) 1985-2020, AMI.                      *

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include "token.h"
#include <Setup.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Library/ManufactureLib.h>

/**
    Sync MFGDone value to LEM_SETUP_MFGDONE,
    LEM_SETUP_MFGDONE can be used in setup .sd files

    @param EFI_HANDLE         ImageHandle,
    @param EFI_SYSTEM_TABLE   *SystemTable 
    
    @retval EFI_STATUS
    
**/

EFI_STATUS MFGDoneSyncSetupEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VarSize = 0;
    LEM_SETUP_MFGDONE               LemSetupMFGDone;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MFGDoneSyncSetup Entry \n"));
    InitAmiLib(ImageHandle,SystemTable);
    
    MemSet((void *)&LemSetupMFGDone, sizeof(LEM_SETUP_MFGDONE), 0);
    VarSize = sizeof (LEM_SETUP_MFGDONE);
    
    //sync MfgDone value, LEM_SETUP_MFGDONE can be used in setup
    LemSetupMFGDone.MFGDone = CheckMfgDone()? 1 : 0;
    Status = pRS->SetVariable ( L"LemSetupMFGDoneVar",
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                VarSize,
                                &LemSetupMFGDone
                                );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Set 'LemSetupMFGDoneVarName' %r\n",Status));

    return Status;
}

