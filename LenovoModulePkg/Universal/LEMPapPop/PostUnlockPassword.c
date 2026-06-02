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
#include <Protocol\LEMErrorMessage.h>
#include <Library\OEMEMLib.h>
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#include <LEMTseEsa.h>
#endif
#include <LEMCommonDef.h>
#include "PostUnlockPasswordLcl.h"
#include <Include/Protocol/AMIPostMgr.h>
#include <Include/LEMTseEsa.h>
#include <Library/HobLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <Setup.h>
#include <Library\BaseMemoryLib.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------
extern EFI_GUID gAmiTseAdminPasswordValidGuid;
extern EFI_GUID gAmiTseUserPasswordValidGuid;
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
LEM_PASSWORD_STORE_PROTOCOL     *pLnvPasswordStoreProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *pLnvPasswordEncodeProtocol = NULL;
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
#ifndef PROJ_EC_DEVICE_NAME
#define PROJ_EC_DEVICE_NAME \
    {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}
#endif
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
/**
    Clear Post Error 0199
        Lenovo Desktop POST Error Specification 
        When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
        password in the POST ,then this error should be cleared at next boot

    @param 
    
    @retval VOID
    
**/
static
void
LEMClearPostError0199Function(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
    LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL    *mLemPostF2AndCorrectPassClear0199 = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LEMClearPostError0199Function \n"));
    
    Status = pBS->LocateProtocol(&LenovoClearPost0199ErrorGuid, NULL, &mLemPostF2AndCorrectPassClear0199);
    if(EFI_ERROR(Status)) return;
    
    mLemPostF2AndCorrectPassClear0199->LEMCorrectPasswordInput();
    mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

    return;
}
#endif

/**
    Main function for the password unlock process.
    
    First we full a password feature's table according to the post flag ,
    and then choose which password unlocking type we will execute depending
    on this table.
        goto exit; and return
    
    @param 
    
    @retval VOID
    
**/
VOID
PostUnlockPasswordMain(
  IN LNV_POST_UNLOCK_PASSWORD *PostUnlockPassword
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VarSize = 0;
    AMITSESETUP                     *AMITSESetupVar = NULL;
    AMI_POST_MANAGER_PROTOCOL       *pAmiPostMgr = NULL;
    EFI_GUID       AmiPostManagerProtocolGuid =  AMI_POST_MANAGER_PROTOCOL_GUID;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  PostUnlockPasswordMain entry \n"));
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&pLnvPasswordStoreProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLemPasswordStoreProtocolGuid = %r \n", Status ));
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&pLnvPasswordEncodeProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gEfiLenovoPasswordEncodeProtocolGuid = %r \n", Status ));
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol( (EFI_GUID *)&AmiPostManagerProtocolGuid,NULL,(void**)&pAmiPostMgr );
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate AmiPostManagerProtocolGuid = %r \n", Status ));
    if(EFI_ERROR(Status)) return;
    
    Status = FillPostUnlockPasswordTbl( PostUnlockPassword );
    LEM_DEBUG (( DEBUG_VERBOSE , "  FillPostUnlockPasswordTbl %r \n",Status));
    LEM_DEBUG (( DEBUG_VERBOSE , "  PAP NormalSystemBoot MaintenanceBootMode WindowsFirmwareUpdate ReadyToBootEnterMebx \n" ));
    LEM_DEBUG (( DEBUG_VERBOSE , "  __________%x________________%x__________________%x______________________%x \n", 
                                            PostUnlockPassword->PAP.NormalSystemBoot,
                                                             PostUnlockPassword->PAP.MaintenanceBootMode,
                                                                                 PostUnlockPassword->PAP.WindowsFirmwareUpdate,
                                                                                                       PostUnlockPassword->PAP.ReadyToBootEnterMebx));
    LEM_DEBUG (( DEBUG_VERBOSE , "  POP NormalSystemBoot MaintenanceBootMode WindowsFirmwareUpdate ReadyToBootEnterMebx \n" ));
    LEM_DEBUG (( DEBUG_VERBOSE , "  __________%x________________%x__________________%x______________________%x \n", 
                                            PostUnlockPassword->POP.NormalSystemBoot,
                                                             PostUnlockPassword->POP.MaintenanceBootMode,
                                                                                 PostUnlockPassword->POP.WindowsFirmwareUpdate,
                                                                                                       PostUnlockPassword->POP.ReadyToBootEnterMebx));
    if(EFI_ERROR(Status)) return;
    
    //no PAP && POP unlock UI needed
    if((PostUnlockPassword->PAP.PostUnlockPasswordUI == 0)
        && (PostUnlockPassword->POP.PostUnlockPasswordUI == 0)
       ) return;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(AMITSESETUP), &AMITSESetupVar);
    LEM_DEBUG (( DEBUG_ERROR, "  AllocatePool AMITSESetupVar %r \n",Status));
    if(EFI_ERROR(Status)) return;
    
    VarSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
                      &gAmiTseSetupVarGuid,
                      NULL,
                      &VarSize,
                      AMITSESetupVar );
    LEM_DEBUG (( DEBUG_ERROR, "  GetVariable AMITSESetup %r \n",Status));
    if(EFI_ERROR(Status)) return;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "PAPPostUnlockPasswordUI = %x ,Installed = %x \n",PostUnlockPassword->PAP.PostUnlockPasswordUI,PostUnlockPassword->PAP.Installed));
    if(PostUnlockPassword->PAP.ReadyToBootEnterMebx||
            (PostUnlockPassword->PAP.PostUnlockPasswordUI && PostUnlockPassword->PAP.Installed))
    {
        //PAP
        while(PostUnlockPassword->PAP.PostUnlockPasswordUI)
        {
            if( PostUnlockPassword->PAP.UseHdpTryPassword )
            {
                Status = FingerPrintUnlockPassword( PostUnlockPassword, LEM_ADMINISTRATOR_PASSWORD, AMITSESetupVar );
                if(!EFI_ERROR(Status)) break;
                
                //for FingerPrint
                Status = UnlockPasswordAutomatically( PostUnlockPassword, LEM_ADMINISTRATOR_PASSWORD, AMITSESetupVar );
                if(!EFI_ERROR(Status)) break;
                
                Status = HDPUnlockPassword( PostUnlockPassword, LEM_ADMINISTRATOR_PASSWORD, AMITSESetupVar );
                if(!EFI_ERROR(Status)) break;
                
    #if LEMNvmeSecurity_SUPPORT
                Status = NVMePasswordUnlockPassword( PostUnlockPassword, LEM_ADMINISTRATOR_PASSWORD, AMITSESetupVar );
                if(!EFI_ERROR(Status)) break;
    #endif
            }
            
            Status = PostUnlockPasswordUI( PostUnlockPassword, LEM_ADMINISTRATOR_PASSWORD, AMITSESetupVar );
            if(!EFI_ERROR(Status)) break;
        }
        if(PostUnlockPassword->PAP.PostUnlockPasswordUI)
        {
    #if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
            LEMClearPostError0199Function();
    #endif
            
            LEMEfiLibNamedEventSignal (&gAmiTseAdminPasswordValidGuid);
            
            //PAP Unlock success, no need POP Password UI
            PostUnlockPassword->POP.PostUnlockPasswordUI = 0;
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "POPPostUnlockPasswordUI = %x ,Installed = %x \n",PostUnlockPassword->POP.PostUnlockPasswordUI,PostUnlockPassword->POP.Installed));
    //POP
    while(PostUnlockPassword->POP.PostUnlockPasswordUI)
    {
        if( PostUnlockPassword->POP.UseHdpTryPassword )
        {
            Status = FingerPrintUnlockPassword( PostUnlockPassword, LEM_POWER_ON_PASSWORD, AMITSESetupVar );
            if(!EFI_ERROR(Status)) break;
            
            Status = UnlockPasswordAutomatically( PostUnlockPassword, LEM_POWER_ON_PASSWORD, AMITSESetupVar );
            if(!EFI_ERROR(Status)) break;
            
            Status = HDPUnlockPassword( PostUnlockPassword, LEM_POWER_ON_PASSWORD, AMITSESetupVar );
            if(!EFI_ERROR(Status)) break;
            
#if LEMNvmeSecurity_SUPPORT
            Status = NVMePasswordUnlockPassword( PostUnlockPassword, LEM_POWER_ON_PASSWORD, AMITSESetupVar );
            if(!EFI_ERROR(Status)) break;
#endif
        }
        
        Status = PostUnlockPasswordUI( PostUnlockPassword, LEM_POWER_ON_PASSWORD, AMITSESetupVar );
        if(!EFI_ERROR(Status)) break;
    }
    if(PostUnlockPassword->POP.PostUnlockPasswordUI)
    {
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
        LEMClearPostError0199Function();
#endif
        
        LEMEfiLibNamedEventSignal (&gAmiTseUserPasswordValidGuid);
    }
    
    if(AMITSESetupVar) pBS->FreePool(AMITSESetupVar);
    
    return;
}

/**
    Unlock Password Event: event for the PostUnlockPasswordMain.

    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID
PostUnlockPasswordEvent(
  IN EFI_EVENT    Event,
  IN VOID         *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LNV_POST_UNLOCK_PASSWORD        *PostUnlockPassword = NULL;
    
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LNV_POST_UNLOCK_PASSWORD), &PostUnlockPassword);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Allocate LNV_POST_UNLOCK_PASSWORD = %r \n" ,Status));
    if(EFI_ERROR(Status)) return;
    pBS->SetMem( PostUnlockPassword , sizeof(LNV_POST_UNLOCK_PASSWORD) , 0 ) ;
    
    PostUnlockPasswordMain( PostUnlockPassword );
    
    return;
}

/**
  Get the capsule and verify if it is in DevFwUpd support list.

  Many firmware may be programed at one power cycle, if one device is matched,
  it will be considered matched.

  @retval TRUE found the supported in device list for this capsule.
  @retval FALSE any other case.
**/
BOOLEAN
DevFwUpdFindDev (
    VOID
)
{
    VOID                    *HobStart;
    EFI_HOB_UEFI_CAPSULE    *Hob;
    EFI_CAPSULE_HEADER      *Capsule;
    EFI_STATUS              Status;
    SETUP_DATA              SetupData;
    UINTN                   VariableSize = 0;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    EFI_GUID                ECDeviceGuid = PROJ_EC_DEVICE_NAME;

    //Get Setup Variable
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                      &gSetupGuid,
                      NULL,
                      &VariableSize,
                      &SetupData );
    if( EFI_ERROR(Status) ) return FALSE;
    
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return FALSE ; // It shouldn't happened becasue the routine will invoked in capsule mode.

    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
            if(CompareGuid(&Capsule->CapsuleGuid,&ECDeviceGuid)){
                if( SetupData.Flashing_Check_PAP_Enable ) return TRUE;
            }
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);

    return FALSE ;
}

/**
    This is the main entry for the password unlock (PAP&POP) function
    in Post time.

    @param VOID
    
    @retval VOID
**/

VOID PostUnlockPasswordEntry()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    EFI_BOOT_MODE               BootMode;
    EFI_EVENT                   BeforeReadyToBootEvent;
    VOID                        *BeforeReadyToBootReg = NULL;
    EFI_GUID                    gBeforeReadyToBootGuid = LENOVO_BEFORE_READY_TO_BOOT_GUID;
    LNV_POST_UNLOCK_PASSWORD    *PostUnlockPassword = NULL;
    
    
    BootMode = GetBootMode();
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] PostUnlockPassword entry \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "  BootMode = %x \n" ,BootMode));
    
    CheckLVFSBootOption();
    
    if(BootMode == BOOT_ON_FLASH_UPDATE)
    {
        if(RequirePapWhenWindowsFirmwareUpdate() || DevFwUpdFindDev())
        {
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LNV_POST_UNLOCK_PASSWORD), &PostUnlockPassword);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Allocate LNV_POST_UNLOCK_PASSWORD = %r \n" ,Status));
            if(!EFI_ERROR(Status))
            {
                pBS->SetMem( PostUnlockPassword , sizeof(LNV_POST_UNLOCK_PASSWORD) , 0 ) ;
                PostUnlockPassword->PAP.WindowsFirmwareUpdate = 1;
                
                PostUnlockPasswordMain( PostUnlockPassword );
            }
        }
    }
    else
    {
        Status = RegisterProtocolCallback(
                     &gBeforeReadyToBootGuid, PostUnlockPasswordEvent,
                     NULL,&BeforeReadyToBootEvent, &BeforeReadyToBootReg
                 );
    }
#endif
    
    return;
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
