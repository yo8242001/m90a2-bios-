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

//******************************************************************************
// $Header:\LenovoPkg\Universal\ErrorMessage\F2HotKeyAndCorrectPassClr0199.c  2014/11/14 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2014/11/14 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\F2HotKeyAndCorrectPassClr0199.c $
//
// 1. 2014/11/14 11:00:11 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: F2HotKeyAndCorrectPassClr0199.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\VariableWrite.h>
#include <Protocol\LEMErrorMessage.h>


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

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199

/**
    Procedure:    LEMClearPostError0199Function
    Description:  Clear LENOVO Error Message 0199 variable
        
    @param[in]VOID
    
    @retval VOID
    
**/
EFI_STATUS
LEMClearPostError0199Function(
)
{
    EFI_STATUS                  Status = EFI_NOT_FOUND;
    UINTN                       VariableSize;
    UINT8                       SysPwdInvalidError = 0;
    UINT8                       LEMHadInputCorrectPass = 0;
    UINT8                       LEMPostF2Pressed = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMClearPostError0199Function entry \n"));
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(LEMHadInputCorrectPassVarName,
                     &gLenovoGlobalVariableGuid,
                     NULL,
                     &VariableSize,
                     &LEMHadInputCorrectPass);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pRS->GetVariable(LEMPostF2HotKeyPressedVarName,
                     &gLenovoGlobalVariableGuid,
                     NULL,
                     &VariableSize,
                     &LEMPostF2Pressed);
    if(EFI_ERROR(Status)) return Status;
    
    //if user choses "F2 to resume" and inputs the 
    //correct password in the POST, then this error should be cleared
    if(!(LEMHadInputCorrectPass && LEMPostF2Pressed)) return EFI_SUCCESS;
    
    Status = pRS->GetVariable(LEMPSW199ErrorVarName,
                     &gLenovoGlobalVariableGuid,
                     NULL,
                     &VariableSize,
                     &SysPwdInvalidError);
    //variable not found ,return
    if(EFI_ERROR(Status) || (!SysPwdInvalidError)) return Status;

    //Clear error
    SysPwdInvalidError = 0;
    Status = pRS->SetVariable(LEMPSW199ErrorVarName,
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     sizeof(UINT8),
                     &SysPwdInvalidError
                 );
    LEM_DEBUG (( DEBUG_INFO, "[LEM] clear SysPwdInvalidError %r \n",Status));
    
    return EFI_SUCCESS;
}

/**
    Procedure:    LEMPostF2HotKeyPressedFunction
    Description:  When Press F2 HotKey on POST set variable L"LEMPostF2Pressed"
        
    @param[in]VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMPostF2HotKeyPressedFunction(
)
{
    EFI_STATUS                  Status = EFI_NOT_FOUND;
    UINTN                       VariableSize;
    UINT8                       LEMPostF2Pressed = 0;
    
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(LEMPostF2HotKeyPressedVarName,
                     &gLenovoGlobalVariableGuid,
                     NULL,
                     &VariableSize,
                     &LEMPostF2Pressed);
    if(!EFI_ERROR(Status) && LEMPostF2Pressed) return EFI_SUCCESS;
    
    LEMPostF2Pressed = 1;
    Status = pRS->SetVariable(LEMPostF2HotKeyPressedVarName,
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_BOOTSERVICE_ACCESS,
                     sizeof(UINT8),
                     &LEMPostF2Pressed
                 );
    LEM_DEBUG (( DEBUG_INFO, "[LEM] set LEMPostF2HotKeyPressed %r \n",Status));
    
    return EFI_SUCCESS;
}

/**
    Procedure:    LEMCorrectPasswordInputFunction
    Description:  When Input Correct password on POST set variable L"LEMHadInputCorrectPass"
        
    @param[in]VOID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMCorrectPasswordInputFunction(
)
{
    EFI_STATUS                  Status = EFI_NOT_FOUND;
    UINTN                       VariableSize;
    UINT8                       LEMHadInputCorrectPass = 0;
    
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(LEMHadInputCorrectPassVarName,
                     &gLenovoGlobalVariableGuid,
                     NULL,
                     &VariableSize,
                     &LEMHadInputCorrectPass);
	if(!EFI_ERROR(Status) && LEMHadInputCorrectPass) return EFI_SUCCESS;

	LEMHadInputCorrectPass = 1;
	Status = pRS->SetVariable(LEMHadInputCorrectPassVarName,
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_BOOTSERVICE_ACCESS,
                     sizeof(UINT8),
                     &LEMHadInputCorrectPass
                 );
    LEM_DEBUG (( DEBUG_INFO, "[LEM] set LEMHadInputCorrectPass %r \n",Status));
    
    return EFI_SUCCESS;
}
#endif

/**
    Procedure:    F2HotKeyAndCorrectPassClr0199EntryPoint
    Description:  Entry point for function
                  if user choses ¡°F2 to resume¡± and inputs the 
                  correct password in the POST, then this error 0199 should be cleared at next boot
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
F2HotKeyAndCorrectPassClr0199EntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    EFI_HANDLE                  Handle = NULL;
    EFI_GUID                    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
    LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL    *mLemPostF2AndCorrectPassClear0199 = NULL;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL), &mLemPostF2AndCorrectPassClear0199);
    if(EFI_ERROR(Status)) return Status;
    
    mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199	= LEMClearPostError0199Function;
    mLemPostF2AndCorrectPassClear0199->LEMPostF2HotKeyPressed 	= LEMPostF2HotKeyPressedFunction;
    mLemPostF2AndCorrectPassClear0199->LEMCorrectPasswordInput 	= LEMCorrectPasswordInputFunction;
    
    Status = pBS->InstallProtocolInterface (
            &Handle,
            &LenovoClearPost0199ErrorGuid,
            EFI_NATIVE_INTERFACE,
            mLemPostF2AndCorrectPassClear0199);

#endif
    
    return EFI_SUCCESS;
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
