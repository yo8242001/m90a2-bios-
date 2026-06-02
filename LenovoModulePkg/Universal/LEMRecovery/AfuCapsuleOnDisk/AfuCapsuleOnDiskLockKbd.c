//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Lock Kbd

    @param Event 
    @param Context 

    @retval VOID
    
**/
VOID
AfuCapsuleOnDiskLockKbdFun
(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_HANDLE                          *SimpleTextInHandle;
    UINTN                               HandleNum = 0, Index = 0;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *SimpleTextIn = NULL;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *SimpleTextInEx = NULL;
    
    
    // Locate Simple Text Input Protocol Handle Buffer
    Status = pBS->LocateHandleBuffer (  ByProtocol,
                                        &gEfiSimpleTextInProtocolGuid,
                                        NULL,
                                        &HandleNum,
                                        &SimpleTextInHandle  );
    if ( EFI_ERROR ( Status ) ) return ;
       
    // Search USB keyboard and Generic PS2 Keyboard Device Path
    for ( Index = 0; Index < HandleNum; Index++ )
    {
        // Locate Simple Text Input Protocol
        Status = pBS->HandleProtocol (  SimpleTextInHandle[Index],
                                        &gEfiSimpleTextInProtocolGuid,
                                        (VOID **)&SimpleTextIn  );
        if ( EFI_ERROR ( Status ) ) continue;
        
        // Uninstall Simple Text Input Protocol for stopping keyboard
        Status = pBS->UninstallProtocolInterface (
                                    SimpleTextInHandle[Index],
                                    &gEfiSimpleTextInProtocolGuid,
                                    SimpleTextIn );
        if ( EFI_ERROR ( Status ) ) continue;
        
        // Locate Simple Text Input EX Protocol.
        Status = pBS->HandleProtocol (
                                SimpleTextInHandle[Index],
                                &gEfiSimpleTextInputExProtocolGuid,
                                (VOID **)&SimpleTextInEx  );
        if ( EFI_ERROR ( Status ) ) continue;
        
        // Uninstall Simple Text Input EX Protocol for stopping
        // SIO keyboard.
        Status = pBS->UninstallProtocolInterface (
                                SimpleTextInHandle[Index],
                                &gEfiSimpleTextInputExProtocolGuid,
                                SimpleTextInEx );
        if ( EFI_ERROR ( Status ) ) continue;
    }
    
    return;
}

/**
    Afu Capsule On Disk Lock Kbd

    @param 
    
    @retval 
    
**/
VOID
AfuCapsuleOnDiskLockKbd(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       ConInConnectEvt;
    VOID            *ConInNotifyReg;
    EFI_EVENT       ConInExConnectEvt;
    VOID            *ConInExNotifyReg;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] AfuCapsuleOnDiskLockKbd entry \n" )) ;
    
    Status = RegisterProtocolCallback(
            &gEfiSimpleTextInProtocolGuid,
            AfuCapsuleOnDiskLockKbdFun,
            NULL,
            &ConInConnectEvt,
            &ConInNotifyReg);
    
    Status = RegisterProtocolCallback(
            &gEfiSimpleTextInputExProtocolGuid,
            AfuCapsuleOnDiskLockKbdFun,
            NULL,
            &ConInExConnectEvt,
            &ConInExNotifyReg);
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
