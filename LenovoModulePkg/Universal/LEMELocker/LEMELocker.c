//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.            **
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
// $Header: LenovoPkg\Universal\LEMELocker\LEMELocker.c $
//
// $Revision: 1 $
//

//*************************************************************************
/** @file LEMELocker.c
   
**/
//*************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Setup.h>
#include "LEMELockerElinks.h"


//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

typedef VOID (LEM_E_LOCKER_HOOK_LIST)(
);
extern LEM_E_LOCKER_HOOK_LIST LEM_E_LOCKER_LOCK_LIST EndOfLEMELockerLockHook;
extern LEM_E_LOCKER_HOOK_LIST LEM_E_LOCKER_UNLOCK_LIST EndOfLEMELockerUnlockHook;

LEM_E_LOCKER_HOOK_LIST* LEMELockerLockHookList[] =
    {LEM_E_LOCKER_LOCK_LIST NULL};

LEM_E_LOCKER_HOOK_LIST* LEMELockerUnlockHookList[] =
    {LEM_E_LOCKER_UNLOCK_LIST NULL};

/**
    LEMELockerLockAction

    @param 
    
    @retval VOID
    
**/
VOID
LEMELockerLockAction(
)
{
    UINTN                       i;
    
    for(i=0; LEMELockerLockHookList[i]; i++)
        LEMELockerLockHookList[i]();
    
    return;
}

/**
    LEMELockerUnlockAction

    @param 
    
    @retval VOID
    
**/
VOID
LEMELockerUnlockAction(
)
{
    UINTN                       i;
    
    for(i=0; LEMELockerUnlockHookList[i]; i++)
        LEMELockerUnlockHookList[i]();
    
    return;
}

/**
    Entry Point

    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMELockerEntry (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              gSetupData;
    UINTN                   VariableSize = 0;
    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
    
    
    InitAmiSmmLib(ImageHandle, SystemTable);
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                              &gEfiSetupGuid,
                              NULL,
                              &VariableSize,
                              &gSetupData);
    if(!EFI_ERROR(Status)){
        if(gSetupData.LEMELock == 1){   //Lock
            LEMELockerLockAction();
        }else{                          //Unlock
            LEMELockerUnlockAction();
        }
    }
    
    return EFI_SUCCESS;
}


//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
