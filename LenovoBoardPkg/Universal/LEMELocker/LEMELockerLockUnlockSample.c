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
// $Header: LenovoPkg\Universal\LEMELocker\ELockerLockUnlockSample\ELockerLockUnlockSample.c $
//
// $Revision: 1 $
//

//*************************************************************************
/** @file ELockerLockUnlockSample
   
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


//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

/**
    This is the sample function for the locker to lock .
  
    @param[in] None

    @retval None      
**/
VOID
LEMELockerLockSample(
)
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    TRACE((-1, "[LEM] LEMELockerLockSample entry \n"));
    
    return;
}

/**
    This is the sample function for the locker to unlock.
  
    @param[in] None

    @retval None      
**/
VOID
LEMELockerUnlockSample(
)
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    TRACE((-1, "[LEM] LEMELockerUnlockSample entry \n"));
    
    return;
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
