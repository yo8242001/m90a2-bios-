//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Library/PrintLib.h>
#include <Library/DxeServicesLib.h>
#include <Library/DebugLib.h>

#include <Setup.h>

#include <SecureBoot.h>
#include <AmiSecureBootLib.h>
//Lenovo_eModule_Files_Override Start
#include <GenericVar.h>
#include <Protocol/AmiBdsConnectDrivers.h>
#include <Include\OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Guid/AmiGlobalVariable.h>
//Lenovo_eModule_Files_Override end

//Lenovo_eModule_Files_Override Start
//Lenovo Albert & Tony's request by mail 2018/6/30
//MFGDone not set, secure boot load default to deployed mode
BOOLEAN
InManufactureMode(
)
{
    EFI_STATUS              Status;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    EFI_GUID                        gRomHoleReplacementProtocolGuid = ROMHOLE_REPLACEMENT_PROTOCOL_GUID;
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status)){
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(SysManuSetting.MFGDone == 1) return FALSE;
    }
    return TRUE;
}

#if CUSTOMIZED_SECURE_BOOT_DEPLOYMENT && DEFAULT_SECURE_BOOT_DEPLOYED_MODE
void ForceSetDeployedMode ()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  Attributes=0;
    UINTN                   Size = sizeof(UINT32);
    UINT32                  Count = 0;
    UINT8                   DeployedMode;
    UINT8                   SetupMode;
    UINT8                   AfterFlashSetSecureBootModeVar;
        
    // if mfgdone not be set, after flash will load factory default and set deployed mode
    if(InManufactureMode()){           
        Status = pRS->GetVariable(L"MonotonicCounter", &gAmiGlobalVariableGuid, NULL, &Size, &Count);
        LEM_DEBUG (( DEBUG_INFO, "GetVariable 'MonotonicCounter' is %r, Count is %x\n",Status,Count));
        if((Status == EFI_NOT_FOUND) || (Count<3)){
             //load factory default
             AmiInstallSecureBootDefaults(RESET_NV_KEYS | SET_NV_DEFAULT_KEYS);    // erase+set
             
             Size = 1;
             Status = pRS->GetVariable(EFI_SETUP_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &Size, &SetupMode);
             if(!EFI_ERROR(Status) && (SetupMode == USER_MODE)){
                 //is a flag
                 AfterFlashSetSecureBootModeVar = 1;
                 Status = pRS->SetVariable (LnvAfterFlashSetSecureBootModeVarName,
                                           &gLenovoGlobalVariableGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &AfterFlashSetSecureBootModeVar);
                 LEM_DEBUG (( DEBUG_INFO, "SetVariable 'LnvAfterFlashSetSecureBootModeVarName' is %r\n",Status));
                 if(EFI_ERROR(Status)) return;
                     
                 //set deployed mode
                 DeployedMode = 1;
                 Status = pRS->SetVariable(EFI_DEPLOYED_MODE_NAME,&gEfiGlobalVariableGuid, 
                                             EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &DeployedMode);    
                 LEM_DEBUG (( DEBUG_INFO, "SetVariable 'DeployedMode' is %r\n",Status));
                 
                 if(!EFI_ERROR(Status)){
                     //delete flag
                     pRS->SetVariable( LnvAfterFlashSetSecureBootModeVarName,
                                       &gLenovoGlobalVariableGuid, 0, 0, NULL );
                 }
             }
        }        
    }        
}
#endif 

#if defined SECURE_BOOT_MODULE_REVISION && SECURE_BOOT_MODULE_REVISION >= 20
/**
  Mail Box Set Secure Boot Mode

**/
VOID
LenovoMailBoxSetSecureBootModeFun (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_STATUS      Status2 = EFI_SUCCESS;
    LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR      MailBoxSecureBootModeVar = {0};
    UINTN           Size = 0;
    UINT8           AuditMode = 0;
    UINT8           DeployedMode = 0;
    EFI_BOOT_MODE   BootMode = BOOT_WITH_FULL_CONFIGURATION;
    
    
    if(Event) pBS->CloseEvent(Event);
    
    BootMode = GetBootMode();
    LEM_DEBUG (( DEBUG_INFO, "  BootMode %x \n",BootMode));
    if(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE) return;
    
    Size = sizeof(LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR);
    Status = pRS->GetVariable (LenovoMailBoxSecureBootModeVarName,
                      &gLenovoGlobalSmiFlashSaveVarGuid, NULL, &Size, &MailBoxSecureBootModeVar);
    LEM_DEBUG (( DEBUG_INFO, "  Get LenovoMailBoxSecureBootModeVar %r \n",Status));
    if( !EFI_ERROR(Status) )
    {
        if( MailBoxSecureBootModeVar.Signature == LENOVO_MAIL_BOX_SIGNATURE )   //check Signature
        {
            switch( MailBoxSecureBootModeVar.SecureBootModeAction )
            {
                case LenovoEnterAuditMode:
                    //FORCE_AUDIT_KEY
                    AuditMode = 1;
                    Status2 = pRS->SetVariable(EFI_AUDIT_MODE_NAME, &gEfiGlobalVariableGuid, 
                                      EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &AuditMode);
                    LEM_DEBUG (( DEBUG_INFO, "  Set AuditMode %r \n",Status2));
                    break;
                    
                case LenovoEnterDeployedMode:
                    //FORCE_DEPLOYED_KEY
                    DeployedMode = 1;
                    Status2 = pRS->SetVariable(EFI_DEPLOYED_MODE_NAME, &gEfiGlobalVariableGuid, 
                                      EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &DeployedMode);
                    LEM_DEBUG (( DEBUG_INFO, "  Set DeployedMode %r \n",Status2));
                    break;
                    
                case LenovoResetPlatformtoSetupMode:
                    //FORCE_SETUP_KEY_2
                    Status2 = AmiInstallSecureBootDefaults(RESET_NV_KEYS);    // erase
                    LEM_DEBUG (( DEBUG_INFO, "  Force Setup %r \n",Status2));
                    
                    break;
                    
                case LenovoRestoreFactoryKeys:
                    //FORCE_DEFAULT_KEY_2
                    //Force System to User Mode
                    Status2 = AmiInstallSecureBootDefaults(RESET_NV_KEYS | SET_NV_DEFAULT_KEYS);    // erase+set
                    LEM_DEBUG (( DEBUG_INFO, "  Force User %r \n",Status2));
                    
                    break;
                    
                case LenovoExitDeployedMode:
                    //CLEAR_DEPLOYED_KEY
                    DeployedMode = 0;
                    Status2 = pRS->SetVariable(EFI_DEPLOYED_MODE_NAME, &gEfiGlobalVariableGuid, 
                                      EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &DeployedMode);
                    LEM_DEBUG (( DEBUG_INFO, "  Clear DeployedMode %r \n",Status2));
                        
                    break;
                    
                default:
                    break;
            }
            
            //Delete MailBox Variable
            Status = pRS->SetVariable( LenovoMailBoxSecureBootModeVarName,
                              &gLenovoGlobalSmiFlashSaveVarGuid, VARATTRIBUTES_NV_BS_RS, 0, NULL );
            LEM_DEBUG (( DEBUG_INFO, "  Delete LenovoMailBoxSecureBootModeVar %r \n",Status));
            
            if( (!EFI_ERROR(Status2)) && MailBoxSecureBootModeVar.Reset)
            {
                LEM_DEBUG (( DEBUG_INFO, "  MailBoxSetSecureBootMode EfiResetCold \n"));
                
                pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
                EFI_DEADLOOP();
            }
        }
    }
    
    return;
}

VOID
LenovoMailBoxSetSecureBootMode ()
{
    EFI_EVENT                   Event;
    VOID                        *pRegistration;
    
    RegisterProtocolCallback(
            &gAmiBdsConnectDriversProtocolGuid, LenovoMailBoxSetSecureBootModeFun,
            NULL, &Event, &pRegistration
        );
    
    return;
}
#endif
//Lenovo_eModule_Files_Override End
//----------------------------------------------------------------------------
/**
  Entry point of Secure Module DXE driver
  
  @param[in]   EFI_HANDLE           ImageHandle,
  @param[in]   EFI_SYSTEM_TABLE     *SystemTable
  
  @retval EFI_SUCCESS
**/
EFI_STATUS EFIAPI 
SecureBootDXE_Init (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS Status;
    UINTN      DataSize;
    UINT32     Attributes;
    UINT8      SetupMode;
    VOID      *pHobList;
    static EFI_GUID guidSecurity = SECURITY_FORM_SET_GUID;
    static EFI_GUID gHobListGuid  = HOB_LIST_GUID;
    static SECURE_BOOT_SETUP_VAR SecureBootSetup = {DEFAULT_SECURE_BOOT_ENABLE, DEFAULT_SECURE_BOOT_MODE, DEFAULT_PROVISION_SECURE_VARS, 0,0,0,0};
#if CUSTOMIZED_SECURE_BOOT_DEPLOYMENT && DEFAULT_SECURE_BOOT_DEPLOYED_MODE
    UINT8      DeployedMode;
#endif

    InitAmiLib(ImageHandle, SystemTable);

    DataSize = sizeof(SECURE_BOOT_SETUP_VAR);
    Status = pRS->GetVariable (AMI_SECURE_BOOT_SETUP_VAR, &guidSecurity,&Attributes,&DataSize,&SecureBootSetup);

    DEBUG((SecureBoot_DEBUG_LEVEL,"SecureBootSetup (%r) Attrib=%x,\nSecBoot-%d, SecMode-%d, DefaultProvision-%d\n",
           Status, Attributes, SecureBootSetup.SecureBootSupport, SecureBootSetup.SecureBootMode, SecureBootSetup.DefaultKeyProvision));

    pHobList = GetEfiConfigurationTable(SystemTable, &gHobListGuid);
    if (pHobList &&
        ( ((EFI_HOB_HANDOFF_INFO_TABLE*)pHobList)->BootMode==BOOT_IN_RECOVERY_MODE ||
          ((EFI_HOB_HANDOFF_INFO_TABLE*)pHobList)->BootMode==BOOT_ON_FLASH_UPDATE )
    )
        return EFI_UNLOAD_IMAGE;

    // Provisioning of secure boot defaults
    if(SecureBootSetup.DefaultKeyProvision == 1) {
        DataSize = 1;
        Status = pRS->GetVariable(EFI_SETUP_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &DataSize, &SetupMode);
        if(!EFI_ERROR(Status) && SetupMode == SETUP_MODE) {
            AmiInstallSecureBootDefaults(RESET_NV_KEYS); // erase all secure boot NV variables before installing selected defaults
            AmiInstallSecureBootDefaults(SET_NV_DEFAULT_KEYS);
            // The last Var to be installed - PK, SetupMode should've changed to User
            pRS->GetVariable(EFI_SETUP_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &DataSize, &SetupMode);
            if(SetupMode == USER_MODE) {
#if CUSTOMIZED_SECURE_BOOT_DEPLOYMENT && DEFAULT_SECURE_BOOT_DEPLOYED_MODE
                // Update DeployedmentModeNV variable with new Secure Boot mode: DeployedMode
                DeployedMode = 1;
                Status = pRS->SetVariable(EFI_DEPLOYED_MODE_NAME,&gEfiGlobalVariableGuid, 
                            EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS, 1, &DeployedMode);
                DEBUG((SecureBoot_DEBUG_LEVEL,"Force '%s' %r\n",EFI_DEPLOYED_MODE_NAME,  Status));
#endif
                // Issue reset only if User Mode with SecureBootSupport setup switch is enabled
                // System must operate in Secure Boot mode after reset
                if(SecureBootSetup.SecureBootSupport==SECURE_BOOT_ENABLE) {
                     pRS->ResetSystem(EfiResetCold, Status, 0, NULL);
                }
            }
        }
    }
    // Always install xxDefault variables
    AmiInstallSecureBootDefaults (SET_RT_DEFAULT_KEYS);
    
//Lenovo_eModule_Files_Override Start   
    #if CUSTOMIZED_SECURE_BOOT_DEPLOYMENT && DEFAULT_SECURE_BOOT_DEPLOYED_MODE
        ForceSetDeployedMode () ;
    #endif
//Lenovo_eModule_Files_Override end  
        
//Lenovo_eModule_Files_Override Start
#if defined SECURE_BOOT_MODULE_REVISION && SECURE_BOOT_MODULE_REVISION >= 20
    LenovoMailBoxSetSecureBootMode();
	return EFI_SUCCESS;
#endif
//Lenovo_eModule_Files_Override end

    //
    // This driver does not produce any protocol services, so always unload it.
    //
    return EFI_UNLOAD_IMAGE;
}
