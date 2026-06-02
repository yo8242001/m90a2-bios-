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
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library\PcdLib.h>
#include <LEMCommonDef.h>
#include "PostUnlockPasswordLcl.h"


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
    Lnv PasswordCheckInstalled
    
    @param 
    
    @retval UINT32
    
**/
UINT32
LnvPasswordCheckInstalled(
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LEM_PASSWORD_TYPE   LnvPswInstalled = LEM_INVALID_PASSWORD_TYPE;
    UINTN               VarSize = 0;
    CHAR16              ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP         AMITSESetupVar;
    
    
    VarSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
                      &gAmiTseSetupVarGuid,
                      NULL,
                      &VarSize,
                      &AMITSESetupVar );
    LEM_DEBUG (( DEBUG_ERROR, "  GetVariable AMITSESetup %r \n",Status));
    if(EFI_ERROR(Status)) return LnvPswInstalled;
    
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvPswInstalled |= LEM_ADMINISTRATOR_PASSWORD;
    if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvPswInstalled |= LEM_POWER_ON_PASSWORD;
#if LEM_SMP_SUPPORT
    if(MemCmp( (VOID*)AMITSESetupVar.SystemPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvPswInstalled |= LEM_SYSTEM_MANAGEMENT_PASSWORD;
#endif
    
    return LnvPswInstalled;
}

/**
    PostUnlockPasswordUI
        UI to unlock Password
        Both User and Admin password can unlock POP
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw
    
    @retval VOID
    
**/
EFI_STATUS 
UnlockPasswordAutomatically(
    IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPsw,
    IN UINT8 PasswordType,
    IN AMITSESETUP *AMITSESetupVar
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          dPswBufferSize = 0;
    BOOLEAN                         IsPasswordMatch = FALSE;    //default
    UINT8                           EncodedBuffer[LEM_PASSWORD_LENGTH];
    
    
    if(PostUnlockPsw == NULL) return EFI_INVALID_PARAMETER;
    if(
       (PasswordType != LEM_ADMINISTRATOR_PASSWORD)
    && (PasswordType != LEM_POWER_ON_PASSWORD)
      ) return EFI_INVALID_PARAMETER;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  UnlockPasswordAutomatically entry \n" ));
    
    // 2. check someone want to unlock POP automatically
    
    dPswBufferSize = LEM_PASSWORD_LENGTH;
    Status = pLnvPasswordStoreProtocol->ReadSystemPAP( &dPswBufferSize, EncodedBuffer);
    LEM_DEBUG (( DEBUG_VERBOSE , "  ReadSystemPAP = %r \n", Status ));
    if(!EFI_ERROR(Status))
    {
        if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->AdminPassword, LEM_PASSWORD_LENGTH))
        {
            IsPasswordMatch = TRUE;
        }
    }
    
    if(PasswordType == LEM_ADMINISTRATOR_PASSWORD)
    {
        if(PostUnlockPsw->PAP.POPEqualToPAP)
        {
            dPswBufferSize = LEM_PASSWORD_LENGTH;
            Status = pLnvPasswordStoreProtocol->ReadSystemPOP( &dPswBufferSize, EncodedBuffer);
            LEM_DEBUG (( DEBUG_VERBOSE , "  ReadSystemPOP = %r \n", Status ));
            if(!EFI_ERROR(Status))
            {
                if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH))
                {
                    IsPasswordMatch = TRUE;
                }
            }
        }
    }
    
    if(PasswordType == LEM_POWER_ON_PASSWORD)
    {
        dPswBufferSize = LEM_PASSWORD_LENGTH;
        Status = pLnvPasswordStoreProtocol->ReadSystemPOP( &dPswBufferSize, EncodedBuffer);
        LEM_DEBUG (( DEBUG_VERBOSE , "  ReadSystemPOP = %r \n", Status ));
        if(!EFI_ERROR(Status))
        {
            if(!MemCmp( (VOID*)EncodedBuffer, (VOID*)AMITSESetupVar->UserPassword, LEM_PASSWORD_LENGTH))
            {
                IsPasswordMatch = TRUE;
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsPasswordMatch = %x \n", IsPasswordMatch));
    if(IsPasswordMatch)
    {
        return EFI_SUCCESS;
    }
    
    //password not match
    return EFI_UNSUPPORTED;
}

/**
    Fill PostUnlockPassword Tbl
    
    @param IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPassword
    
    @retval EFI_SUCCESS  Default value.
    
**/
EFI_STATUS
FillPostUnlockPasswordTbl(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPassword
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_PASSWORD_TYPE               LnvPasswordInstalled = LEM_INVALID_PASSWORD_TYPE;
    UINT8                           LnvPostPasswordPromoteUI;   //default - POST_FLAG_DEFAULT_VALUE
                                                                //0 - Password Promote UI done/No need
    BOOLEAN                         IsPOPNotRequired = FALSE;
    LEM_POST_FLAG_PROTOCOL          *PostFlagProtocol = NULL;
    UINT16                          PcdLnvRequirePswAtReadyToBoot = 0;
    UINT8                           IsHdpRequired = 0;          //Auto 1;NO 0
    UINT8                           PasswordCheckBeforeF12List = 0 ; //1:SVP has been checked
    
    //Check if any type of password has been installed
    LnvPasswordInstalled = LnvPasswordCheckInstalled();
    
    PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
    if((PcdLnvRequirePswAtReadyToBoot & BIT0)||(PcdLnvRequirePswAtReadyToBoot & BIT1))
    {
        if(!(LnvPasswordInstalled & LEM_ADMINISTRATOR_PASSWORD)
            && !(LnvPasswordInstalled & LEM_POWER_ON_PASSWORD)
            && !(LnvPasswordInstalled & LEM_SYSTEM_MANAGEMENT_PASSWORD))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  no password installed \n"));
            return EFI_NOT_FOUND;
        }
    }
    else{
        if(!(LnvPasswordInstalled & LEM_ADMINISTRATOR_PASSWORD)
            && !(LnvPasswordInstalled & LEM_POWER_ON_PASSWORD))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  no password installed \n"));
            return EFI_NOT_FOUND;
        }
    } 
        
    
    //With password, process next,first step to check the UI interface has been showed.
    //If been showed ,return.
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate PostFlagProtocol = %r \n", Status));
    if(EFI_ERROR(Status)) return Status;
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, LnvPostPasswordPromoteUI, sizeof(UINT8), &LnvPostPasswordPromoteUI);
    LEM_DEBUG (( DEBUG_VERBOSE , "  LnvPostPasswordPromoteUI = %x \n", LnvPostPasswordPromoteUI));
    if(LnvPostPasswordPromoteUI == 0)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Post Password Promote UI had already done \n"));
        return EFI_ALREADY_STARTED;
    }
    //Post Password Promote UI need only once
    LnvPostPasswordPromoteUI = 0;
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LnvPostPasswordPromoteUI, sizeof(UINT8), &LnvPostPasswordPromoteUI);
    
    IsPOPNotRequired = FALSE;
    // If system reset after POP checking , we can skip POP checking 
    POST_FLAG_READ_MARCO(PostFlagProtocol, IsPOPNotRequired, sizeof(BOOLEAN), &IsPOPNotRequired); 
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsPOPNotRequired = %x \n", IsPOPNotRequired));
    //Get value of IsHdpRequired
    POST_FLAG_READ_MARCO(PostFlagProtocol, IsHdpRequired, sizeof(UINT8),&IsHdpRequired);
    LEM_DEBUG (( DEBUG_VERBOSE, "IsHdpRequired %x\n",IsHdpRequired));
    //See if password has been checked before F12 menu
    POST_FLAG_READ_MARCO(PostFlagProtocol, LnvPasswordCheckBeforeF12List, sizeof(UINT8), &PasswordCheckBeforeF12List); 
    LEM_DEBUG (( DEBUG_VERBOSE , "  PasswordCheckBeforeF12List = %x \n", PasswordCheckBeforeF12List));
    
    PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
    LEM_DEBUG (( DEBUG_VERBOSE , "  current LnvRequirePswAtReadyToBootEnterMebx = %x \n",PcdLnvRequirePswAtReadyToBoot )) ;
    
    if(IsPOPNotRequired == FALSE)
    {
        PostUnlockPassword->POP.NormalSystemBoot = 1;
        PostUnlockPassword->POP.UseHdpTryPassword = 1;
    }
    //SVP has been checked before F12 list , skip password checking
    if( PasswordCheckBeforeF12List & BIT2 )
    {
        PostUnlockPassword->POP.NormalSystemBoot = 0;
        PostUnlockPassword->POP.UseHdpTryPassword = 0;
    }
    
    if(IsSystemMaintenanceBootMode())
    {
        PostUnlockPassword->PAP.MaintenanceBootMode = 1;
    }
    
//##define SVP BIT0
//##define POP BIT1
    if(PcdLnvRequirePswAtReadyToBoot & BIT0)
    {
        PostUnlockPassword->PAP.ReadyToBootEnterMebx = 1;
        PostUnlockPassword->PAP.UseHdpTryPassword = 0;
    }
    if(PcdLnvRequirePswAtReadyToBoot & BIT1)
    {
        PostUnlockPassword->POP.ReadyToBootEnterMebx = 1;
        PostUnlockPassword->POP.UseHdpTryPassword = 0;
    }
    
    PostUnlockPassword->PAP.Installed = LnvPasswordInstalled & LEM_ADMINISTRATOR_PASSWORD;
    PostUnlockPassword->POP.Installed = LnvPasswordInstalled & LEM_POWER_ON_PASSWORD;
    PostUnlockPassword->SMP.Installed = LnvPasswordInstalled & LEM_SYSTEM_MANAGEMENT_PASSWORD;
    LEM_DEBUG (( DEBUG_VERBOSE , "  SMPInstalled in password.c = %x \n",PostUnlockPassword->SMP.Installed )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  POPInstalled in password.c = %x \n",PostUnlockPassword->POP.Installed )) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  PAPInstalled in password.c = %x \n",PostUnlockPassword->PAP.Installed )) ;
    if( !(LnvPasswordInstalled & LEM_ADMINISTRATOR_PASSWORD) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  PAP not installed \n"));
        if( LnvPasswordInstalled & LEM_POWER_ON_PASSWORD )
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  POP installed \n"));
            PostUnlockPassword->PAP.POPEqualToPAP = 1;    //not needed
        }
    }
    
    if( !(LnvPasswordInstalled & LEM_POWER_ON_PASSWORD) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  no POP installed \n"));
        pBS->SetMem( &PostUnlockPassword->POP , sizeof(LNV_POST_UNLOCK_PASSWORD_PER) , 0 ) ;
    }
    
    if(PostUnlockPassword->PAP.MaintenanceBootMode
    || PostUnlockPassword->PAP.WindowsFirmwareUpdate
       )
    {
        PostUnlockPassword->PAP.UseHdpTryPassword = 0;
        pBS->SetMem( &PostUnlockPassword->POP , sizeof(LNV_POST_UNLOCK_PASSWORD_PER) , 0 ) ;
    }
    
    //If Require HDP on System Boot is set to No , shouldn't use HDP unlock POP automatically.
    if(IsHdpRequired == FALSE)
    {
        PostUnlockPassword->PAP.UseHdpTryPassword = 0;
        PostUnlockPassword->POP.UseHdpTryPassword = 0;
    }
    
    return EFI_SUCCESS; //default
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
