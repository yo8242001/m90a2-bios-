//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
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

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Include\LEMFastBoot.h>
#include <Include\Protocol\LEMPostFlagProtocol.h>
#include <Protocol/LEMErrorMessage.h>
#include <GenericVar.h>
//GDBG+>>
#include <AmiCspLib.h>
//GDBG+<<

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
 Check LEM hot key during fast boot .
     
 @retval TRUE      Hot key pressed during fast boot.
 @retval FALSE     Hot key not pressed . 
                   
 */
//EIP540594 Stop Fastboot by LEM Hotkey-S
BOOLEAN 
EFIAPI 
FastbootCheckLEMHotKey()
{
    EFI_STATUS              Status;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    EFI_GUID                gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    UINT8   FastBootHotkeyAbort  = 0;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Locate PostFlagProtocol Status = %r \n",Status));

    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(PostFlagProtocol, FastBootHotkeyAbort , sizeof(UINT8),&FastBootHotkeyAbort );

        if (FastBootHotkeyAbort  != 0 && FastBootHotkeyAbort  != 0xFF){
            
            return TRUE;
        }
    }
    
    return FALSE;  
}
//EIP540594 Stop Fastboot by LEM Hotkey-S

/**
 Check DMBM BootKey VAR during fast boot .
     
 @retval TRUE      DMBM BootKey VAR exist and BootKey != 0 during fast boot.
 @retval FALSE     DMBM BootKey VAR not exist or BootKey == 0. 
                   
 */
BOOLEAN 
EFIAPI 
FastbootCheckDMBMBootKey()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VariableSize;
    UINT8                           pDMBMBootKey = 0;
    
    LEM_DEBUG((DEBUG_VERBOSE,"FastbootCheckDMBMBootKey Entry \n"));
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
            L"DMBMBootKey",
            &gLenovoDmVariableGuid,
            NULL,
            &VariableSize,
            &pDMBMBootKey
            );
    if(!EFI_ERROR(Status)){
        if(pDMBMBootKey != 0 ) return TRUE;
    }
    
    return FALSE;  
}

/**
 Check POST Error during fast boot .
     
 @retval TRUE      POST error detected during fast boot.
 @retval FALSE     no POST error. 
                   
 */
EFI_STATUS 
EFIAPI 
LEMFastbootCheckPOSTError()
{
    
#ifdef ErrorMessage_SUPPORT
    
    EFI_STATUS  Status;
    EFI_GUID                    gEfiPostErrorMessageProtocolGuid = EFI_ERROR_MESSAGE_PROTOCOL_GUID;
    EFI_ERROR_MESSAGE_PROTOCOL  *mPostErrorMessage;
    SYSTEM_ERROR_MESSAGE        *ErrorMessage;
        
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Fast Boot] LEMFastbootCheckPOSTError entry \n"));

    Status = pBS->LocateProtocol(
            &gEfiPostErrorMessageProtocolGuid,
            NULL,
            &mPostErrorMessage
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Locate EfiPostErrorMessageProtocol Status = %r \n" , Status ));
    if (EFI_ERROR(Status)) return Status;
    
    ErrorMessage = mPostErrorMessage->ErrorMessageHeader;
    while(ErrorMessage->NextError != NULL) {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ErrorNumber = %x \n" , ErrorMessage->ErrorNumber ));
        if((ErrorMessage->ErrorNumber != 0x0000) && 
            (ErrorMessage->ErrorNumber != 0xffff) && 
            (ErrorMessage->ErrorString != NULL)) {
                return EFI_UNSUPPORTED; 
            }
        ErrorMessage = ErrorMessage->NextError;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMFastbootCheckPOSTError End \n"));
    
    return EFI_SUCCESS;
}

/**
 LemFastBootCheckRestoreExBootSequence
 */
EFI_STATUS
LemFastBootCheckRestoreExBootSequence()
{
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINT8       *Buffer = NULL;  
    UINTN       VarSize = 0;
    
    Status = pRS->GetVariable (L"BackupExPrimaryBootSequence",
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &VarSize,
                                Buffer);
    
    if(Status == EFI_BUFFER_TOO_SMALL) return EFI_UNSUPPORTED;

#endif    
    return EFI_SUCCESS ;
}

//GDBG+>>
EFI_STATUS 
EFIAPI 
OemCheckNotAfterG3 (
)
{
    EFI_STATUS              Status;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    EFI_GUID                gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    
    UINT8   LEMAfterG3 = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] OemCheckNotAfterG3 entry \n"));
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(PostFlagProtocol, LEMAfterG3, sizeof(UINT8),&LEMAfterG3);
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]  LEMAfterG3 = %x \n" , LEMAfterG3 ));
        if ( LEMAfterG3 == 1 ){
            return EFI_UNSUPPORTED;
        }
        else{
            return EFI_SUCCESS;
        }
    }
    
    return EFI_SUCCESS;
}
//GDBG+<<

/**
 LEM Fastboot Before TseHandshake
     
 @retval EFI_ABORTED            Boot fail, return to normal boot.
 @retval EFI_SUCCESS            There have some problem so tse back to fastboot, 
                                use fastboot's boot function to boot.
 */
EFI_STATUS 
EFIAPI 
LEMFastbootBeforeTseHandshake()
{
    EFI_STATUS Status;
    EFI_HANDLE Handle = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Fast Boot] LEMFastbootBeforeTseHandshake entry \n"));
    
    Status = pBS->InstallProtocolInterface (
                        &Handle,
                        &gLEMFastbootBeforeTseHandshakeGuid,
                        EFI_NATIVE_INTERFACE,
                        NULL
                        );
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  error!!! FastBoot Failure, return to BDS \n"));
        
        return Status;  //return non EFI_SUCCESS will return to normal boot
    }
    
    //keep fast boot, return EFI_SUCCESS
    return EFI_SUCCESS;
}
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>+
/**
 LemFastBootCheckHddpwdSetFlag
 */
EFI_STATUS
LemFastBootCheckHddpwdSetFlag()
{
    EFI_STATUS                   Status = EFI_SUCCESS ;
    UINTN                        VarSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    LNV_ANY_PASSWORD_PRESENT     AnyPasswordPresent  ;
    
    Status = pRS->GetVariable (
                    LnvAnyPasswordPresentVarName,
                    &gLenovoGlobalVariableGuid,
                    NULL,&VarSize,
                    &AnyPasswordPresent);
    
    LEM_DEBUG (( DEBUG_INFO , "[LFB] Get AnyPasswordPresent Status = %r , Value = %x \n" , Status , AnyPasswordPresent.HddPasswordPresent ));
    
    if(!EFI_ERROR(Status))
    {
        if ( AnyPasswordPresent.HddPasswordPresent == TRUE )
        {
            return EFI_UNSUPPORTED ;
        }
    }
    
    return EFI_SUCCESS ;
    
}
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<+
/**
 LEMAmiFastbootFlowStart
 */
EFI_STATUS 
EFIAPI 
LEMAmiFastbootFlowStart()
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Fast Boot] Ami FastBootFlowList Start \n"));
    
    return EFI_SUCCESS;
}

/**
 AmiFastBootFail
 */
VOID 
EFIAPI 
LEMAmiFastBootFail()
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Fast Boot] Fast Boot Fail, Return to Normal Mode \n"));
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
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
