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
// $Header:\LenovoPkg\Universal\ReqPopOnRst\RequestPOPOnReset.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ReqPopOnRst\RequestPOPOnReset.c $
//
// 2. 2014/4/9 10:52:18 DerekLun $
//   Pop still need when warm reset twice, and improve some code.
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
/**
    Name: RequestPOPOnReset.c
    Description: 
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID  gSetupGuid = SETUP_GUID;

EFI_EVENT  PapInputFlagEvent;
EFI_EVENT  PopInputFlagEvent;
VOID       *PAPInputFlagRegistration ;
VOID       *POPInputFlagRegistration;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   PassWordInputRightFlagCallBack
    Description: Set a NV variable to indicate the input POP/PAP is checked pass
    
    @param[in]EFI_EVENT Event,
    @param[in]VOID      *Context
    
    @retval    
 
**/
VOID
PassWordInputRightFlagCallBack (
    IN EFI_EVENT Event,
    IN VOID      *Context
)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "PassWordInputRightFlagCallBack \n"));
    
    return;
//    UINT8    PassWordInputRightFlag = 1;
/*
    pRS->SetVariable(
                L"PassWordInputData",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                sizeof(UINT8),
                &PassWordInputRightFlag
                );
                */
}
 
/**
    Procedure:   ClearInputValidFlag
    Description: Clear Input Password Invalid flag.
    
    @param[in] 
    
    @retval    
 
**/
EFI_STATUS
ClearInputValidFlag()
{
    EFI_STATUS  Status;
    UINTN   VariableSize;
    UINT8  PassWordInputRightFlag;
    
    // read NV variable
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(
                         L"PassWordInputData",
                         &gLenovoGlobalVariableGuid,
                         NULL,
                         &VariableSize,
                         &PassWordInputRightFlag
                         );  
     //  If "PassWordInputData" is set to 1 , the user input POP is checked pass on last boot.
    if(!EFI_ERROR(Status)){
         //clear flag PassWordInputRight Flag.

        Status = pRS->SetVariable(
                     L"PassWordInputData",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     0,  //size
                     NULL
                     );
    }
    
    return  Status;
}
 
/**
    Procedure:   InitRequestPOPOnResetPostFlag
    Description: entry point
    
    @param[in] 
    
    @retval    
 
**/
EFI_STATUS
InitRequestPOPOnResetPostFlag()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         VariableSize = 0;
    UINT8         PassWordInputRightFlag = 0;
    SETUP_DATA    SetupData;
    BOOLEAN       LastIsWarmReset = FALSE, IsPOPNotRequired = FALSE;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT32        LEMBootMode = 0xFFFFFFFF;
    
    
    //register PAP back function
    Status = RegisterProtocolCallback(
        &gAmiTseAdminPasswordValidGuid, PassWordInputRightFlagCallBack,
        NULL,&PapInputFlagEvent, &PAPInputFlagRegistration
        );
    
    //register POP update callback event
    Status = RegisterProtocolCallback(
        &gAmiTseUserPasswordValidGuid, PassWordInputRightFlagCallBack,
        NULL,&PopInputFlagEvent, &POPInputFlagRegistration
        );
    
    //check warm reset, if not, then clear input valid flag.
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                        &gSetupGuid,
                        NULL,
                        &VariableSize,
                        &SetupData
                    );
    if(EFI_ERROR(Status)) return Status;
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, LEMBootMode, sizeof(UINT32), &LEMBootMode);
    
    IsPOPNotRequired = TRUE;    //Default POP Not Required
    POST_FLAG_READ_MARCO(PostFlagProtocol, LastIsWarmReset, sizeof(BOOLEAN), &LastIsWarmReset);
    if(LastIsWarmReset){
        if(SetupData.ReqPOPonRstQuestion == 1) IsPOPNotRequired = FALSE;
        else IsPOPNotRequired = TRUE;
    }else{
        if((LEMBootMode == BOOT_ON_S4_RESUME) || (LEMBootMode == BOOT_ON_S5_RESUME)){
            if(SetupData.ReqPOPonSystemBoot == 1) IsPOPNotRequired = FALSE;
            else IsPOPNotRequired = TRUE;
        }
        Status = ClearInputValidFlag();
    }
    
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, IsPOPNotRequired, sizeof(BOOLEAN), &IsPOPNotRequired);
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   RequestPOPOnResetEntry
    Description: Entry Point 
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
RequestPOPOnResetEntry(
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = InitRequestPOPOnResetPostFlag();
    
    return EFI_SUCCESS;
}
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
