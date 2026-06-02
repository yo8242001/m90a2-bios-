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
#include <AMIVfr.h>
#include <Setup.h>
#include <Protocol\LegacyBiosExt.h>
#include <Protocol\AmiHddSecurity.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <GenericVar.h>
#include <LEMTseEsa.h>
#include <LEMHddSecurity.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
//#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
//    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
//#endif

//EFI_GUID gBdsAllDriversConnectedProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;

LEM_PASSWORD_STORE_PROTOCOL *LnvPasswordStore = NULL;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
//------------------------------------------------------------------------------

/**
    Password Update Notification
    
    @param EFI_EVENT Event
    @param VOID *RegContext
    
    @retval VOID
    
**/
VOID PasswordUpdateNotification( EFI_EVENT Event, VOID *RegContext )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_HDD_SECURITY_PROTOCOL   *gAmiHddSecurityProtocol = NULL;
    AMI_HDD_SECURITY_FLAGS      SecurityStatus = 0;
    EFI_HANDLE                  *HandleBuffer = NULL;
    UINTN                       NumHandles = 0;
    UINT8                       i = 0;
    UINTN                       VarSize = 0;
    CHAR16                      ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP                 AMITSESetupVar;
    LNV_ANY_PASSWORD_PRESENT    OrgLnvAnyPasswordPresent;
    LNV_ANY_PASSWORD_PRESENT    LnvAnyPasswordPresent;
    
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  PasswordUpdateNotification start \n"));
    
    if(LnvPasswordStore == NULL)
    {
        Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID**)&LnvPasswordStore);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLemPasswordStoreProtocolGuid %r \n",Status )) ;
        if(EFI_ERROR(Status)) return;
    }
    
    LnvAnyPasswordPresent.Present = 0;  //init to 0
    MemSet( (VOID*)ZeroPassword , sizeof(ZeroPassword), 0x00);
    
    VarSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
                      &gAmiTseSetupVarGuid,
                      NULL,
                      &VarSize,
                      &AMITSESetupVar );
    if(!EFI_ERROR(Status))
    {
        if(MemCmp( (VOID*)AMITSESetupVar.AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvAnyPasswordPresent.Present = 1;
        if(MemCmp( (VOID*)AMITSESetupVar.UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvAnyPasswordPresent.Present = 1;
#if LEM_SMP_SUPPORT
        if(MemCmp( (VOID*)AMITSESetupVar.SystemPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) LnvAnyPasswordPresent.Present = 1;
#endif
    }
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>-    
    /*if(LnvAnyPasswordPresent.Present)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  PAP/SMP/POP present \n"));
        goto exit;
    }
    }*/
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function  <<-    
    Status = pBS->LocateHandleBuffer( ByProtocol,
                      &gAmiHddSecurityProtocolGuid,
                      NULL, &NumHandles, &HandleBuffer);
    LEM_DEBUG (( DEBUG_INFO, "  LocateHandleBuffer %r NumHandles %x \n",Status, NumHandles));
    if(!EFI_ERROR(Status))
    {
        for(i = 0; i < NumHandles; i++)
        {
            Status = pBS->HandleProtocol(HandleBuffer[i], &gAmiHddSecurityProtocolGuid, &gAmiHddSecurityProtocol);
            if(!EFI_ERROR(Status))
            {
                Status = gAmiHddSecurityProtocol->ReturnSecurityStatus(gAmiHddSecurityProtocol, &SecurityStatus);
                //Bit 1 : Security Enabled      //HDP set or not
                if(!EFI_ERROR(Status))
                {
                    if(SecurityStatus & BIT1)
                    {
                        LEM_DEBUG (( DEBUG_VERBOSE, "  HDP present \n"));
                        LnvAnyPasswordPresent.Present = 1;
                        LnvAnyPasswordPresent.HddPasswordPresent = 1 ; //EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>+
                        break;
                    }
                }
            }
        }
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>+		
        if(i == NumHandles) // Had checked all HDD , and no installed password found
            LnvAnyPasswordPresent.HddPasswordPresent = 0 ;
            
        LEM_DEBUG (( DEBUG_VERBOSE, "  HddPasswordPresent  %x \n",LnvAnyPasswordPresent.HddPasswordPresent));
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<+ 		
        if(HandleBuffer) pBS->FreePool(HandleBuffer);
    }
    
//exit: //EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>-
    VarSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    Status = LnvPasswordStore->GetVariable(LnvAnyPasswordPresentVarName,
                                   &gLenovoGlobalVariableGuid,
                                   NULL,
                                   &VarSize,
                                   &OrgLnvAnyPasswordPresent);
    LEM_DEBUG (( DEBUG_VERBOSE, "  OrgLnvAnyPasswordPresent %x, ModLnvAnyPasswordPresent = %x \n",OrgLnvAnyPasswordPresent.Present, LnvAnyPasswordPresent.Present));
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<*
    if(OrgLnvAnyPasswordPresent.Present != LnvAnyPasswordPresent.Present
            || OrgLnvAnyPasswordPresent.HddPasswordPresent != LnvAnyPasswordPresent.HddPasswordPresent)
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<*
    {
        Status = LnvPasswordStore->SetVariable(LnvAnyPasswordPresentVarName,
                                       &gLenovoGlobalVariableGuid,
                                       LNV_ANYPSWPRESENT_VARATTRIBUTES,
                                       sizeof(LNV_ANY_PASSWORD_PRESENT),
                                       &LnvAnyPasswordPresent);
        LEM_DEBUG (( DEBUG_VERBOSE, "  SetVariable LnvAnyPasswordPresentVar %r \n",Status));
    }
    
    return ;
}

/**
    Register Password Update Protocol Notify

    @param
    
    @retval void
    
**/
void
RegisterPasswordUpdateProtocolNotify(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event = NULL;
    VOID                        *pRegistration =  NULL;
    LNV_ANY_PASSWORD_PRESENT    LnvAnyPasswordPresent;
    UINTN                       VariableSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  RegisterPasswordUpdateProtocolNotify start \n"));
    
    VariableSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    Status = pRS->GetVariable( LnvAnyPasswordPresentVarName,
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      &LnvAnyPasswordPresent );
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable LnvAnyPasswordPresentVar %r \n",Status));
    if(EFI_ERROR(Status))
    {
        //init, first power on
        LnvAnyPasswordPresent.Present = 0;
        
        Status = pRS->SetVariable( LnvAnyPasswordPresentVarName,
                          &gLenovoGlobalVariableGuid,
                          LNV_ANYPSWPRESENT_VARATTRIBUTES,
                          sizeof(LNV_ANY_PASSWORD_PRESENT),
                          &LnvAnyPasswordPresent);
        LEM_DEBUG (( DEBUG_VERBOSE, "  init LnvAnyPasswordPresentVar %r \n",Status));
    }
    
    Status = RegisterProtocolCallback(
            &gLenovoPasswordUpdateGuid, PasswordUpdateNotification,
            NULL, &Event, &pRegistration
        );
    
    Status = RegisterProtocolCallback(
            &gBdsAllDriversConnectedProtocolGuid, PasswordUpdateNotification,
            NULL, &Event, &pRegistration
        );
    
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
