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
#include <Setup.h>
#include <GenericVar.h>
#include <SetupLoadDefault.h>

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg\Include\SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#include "AmiModulePkg\SecureBoot\SecureBoot.h"
#endif
#endif

#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
#include "AmiNetworkPkg\Include\Guid\NetworkStackSetup.h"
#endif

#include <Protocol\SetupItemLinkageProtocol.h>
#include "Build\SetupItemLinkageInc.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
LinkageAllocatePool(
  IN  UINTN                        Size,
  OUT VOID                         **Buffer
);

EFI_STATUS
LinkageFreePool(
  IN  VOID                         *Buffer
);

EFI_STATUS
SetupItemLinkageDxeSmmProtocolMainEntry(
  IN UINT8  WhichLinkage,
  IN UINT8  Value8
);

EFI_STATUS DeviceGuard_Linkage_Dxe_Smm_Hook(
  IN UINT8  Value8
);

EFI_STATUS CredentialGuard_Linkage_Dxe_Smm_Hook(
  IN UINT8  Value8
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    SyncSecureBootSetupValue
        
    @param SECURE_BOOT_SETUP_VAR     *SecureBootSetupData,
    @param UINT8 Setting
    
    @retval void
    
**/
void
SyncSecureBootSetupValue(
  IN OUT  SECURE_BOOT_SETUP_VAR     *SecureBootSetupData,
  IN UINT8 Setting
)
{
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    SecureBootSetupData->SecureBootSupport = Setting;
#endif
    
    return;
}

/**
    SyncNetworkStackVarValue
        
    @param NETWORK_STACK     *NetworkStackData,
    @param UINT8 Setting
    
    @retval void
    
**/
void
SyncNetworkStackVarValue(
  IN OUT  NETWORK_STACK     *NetworkStackData,
  IN UINT8 Setting
)
{
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    NetworkStackData->Enable = Setting;
    NetworkStackData->Ipv4Pxe = Setting;
    NetworkStackData->Ipv6Pxe = Setting;
#endif
    
    return;
}

/**
    SetupItemLinkageDxeSmmProtocolMainEntry
        
    @param UINT8  WhichLinkage,
    @param UINT8  Value8
    
    @retval void
    
**/
EFI_STATUS
SetupItemLinkageDxeSmmProtocolMainEntry(
  IN UINT8  WhichLinkage,
  IN UINT8  Value8
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    SETUP_DATA                  *SetupData = NULL;
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    UINT32                      SetupAttributes = 0;
    EFI_GUID                    SetupGuid = SETUP_GUID;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    SECURE_BOOT_SETUP_VAR       *SecureBootSetupData = NULL;
    UINTN                       SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    UINT32                      SecureBootAttributes = 0;
    EFI_GUID                    SecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    NETWORK_STACK               *NetworkStackData = NULL;
    UINTN                       NetworkStackVarSize = sizeof(NETWORK_STACK);
    UINT32                      NetworkStackAttributes = 0;
    EFI_GUID                    NetworkStackGuid = NETWORK_STACK_GUID;
#endif
    
    
    //AllocatePool
    Status = LinkageAllocatePool(SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = LinkageAllocatePool(SecureBootVarSize, &SecureBootSetupData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = LinkageAllocatePool(NetworkStackVarSize, &NetworkStackData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
    //Get
    Status = pRS->GetVariable (L"Setup", &SetupGuid, &SetupAttributes, &SetupVarSize, SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = pRS->GetVariable (L"SecureBootSetup", &SecureBootGuid, &SecureBootAttributes, &SecureBootVarSize, SecureBootSetupData);
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pRS->GetVariable (L"NetworkStackVar", &NetworkStackGuid, &NetworkStackAttributes, &NetworkStackVarSize, NetworkStackData);
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
    
    //Modify
    switch(WhichLinkage){
    case CSM_SUPPORT_LINKAGE:
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        SetupData->CsmSupport = Value8;
        if(SetupData->CsmSupport)//Enabled
        {
            SyncSecureBootSetupValue(SecureBootSetupData, 0);
            //SyncNetworkStackVarValue(NetworkStackData, 0);
        }
        else
        {
            SetupData->BootOptionFilter = 2;//UEFI
        }
#endif
        break;
    
    case SECURE_BOOT_LINKAGE:
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        SecureBootSetupData->SecureBootSupport = Value8;
        if (SecureBootSetupData->SecureBootSupport)//Enabled
        {
/* //Cancel the linkage between CSM & Secure Boot 
 *  Setup Layout 200428 modification.  EIP536527
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->CsmSupport = 0;//Disabled
            SetupData->BootOptionFilter = 2;//UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            //SyncNetworkStackVarValue(NetworkStackData, 1);
*/ 
        }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        break;
    
    case OS_OPTIMIZED_DEFAULTS_LINKAGE:
        SetupData->OsOptimize = Value8;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OS_OPTIMIZED_DEFAULTS_LINKAGE OsOptimize = %x \n",SetupData->OsOptimize));
        if (SetupData->OsOptimize)//Enabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->CsmSupport = 0;//Disabled
#endif
            SyncSecureBootSetupValue(SecureBootSetupData, 1);
            //SyncNetworkStackVarValue(NetworkStackData, 1); // Setup layout 200428 modification EIP536527
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->BootOptionFilter = 2;//UEFI
#endif
            //SetupData->STARTUP_OPTKEYDISP=0;//Option Keys Display //EIP536527
        }
        else
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->CsmSupport = 1;//Enabled
#endif
            SyncSecureBootSetupValue(SecureBootSetupData, 0);
            //SyncNetworkStackVarValue(NetworkStackData, 0);
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->BootOptionFilter = 0;  //Boot Mode = Auto
#endif
            SetupData->LNVBootPriority = 0; // Boot Priority = UEFI First
        }
        
        break;
        
    case DEVICE_GUARD_LINKAGE:
        SetupData->LEMDeviceGuard = Value8;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] DEVICE_GUARD_LINKAGE LEMDeviceGuard = %x \n",SetupData->LEMDeviceGuard));
        if(SetupData->LEMDeviceGuard) SetupData->Allow3rdPartyUEFICA = 0;//Allow Microsoft 3rd Party UEFI CA = Disabled
        break;
        
    case CREDENTIAL_GUARD_LINKAGE:
        SetupData->LEMCredentialGuard = Value8;
        break;
        
    default:
        break;
    }
    
    
    //Set
    Status = pRS->SetVariable (L"Setup", &SetupGuid, SetupAttributes, SetupVarSize, SetupData);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable Setup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = pRS->SetVariable (L"SecureBootSetup", &SecureBootGuid, SecureBootAttributes, SecureBootVarSize, SecureBootSetupData);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable SecureBootSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pRS->SetVariable (L"NetworkStackVar", &NetworkStackGuid, NetworkStackAttributes, NetworkStackVarSize, NetworkStackData);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable NetworkStackVar = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
Exit:
    //FreePool
    if(SetupData)
        LinkageFreePool(SetupData);
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if(SecureBootSetupData)
        LinkageFreePool(SecureBootSetupData);
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if(NetworkStackData)
        LinkageFreePool(NetworkStackData);
#endif
    
    
    //OEM HOOK
    switch(WhichLinkage){
    case DEVICE_GUARD_LINKAGE:
        if (Value8)//Enabled
        {
            SetupItemLinkageDxeSmmProtocolMainEntry(OS_OPTIMIZED_DEFAULTS_LINKAGE, Value8);
        }
        DeviceGuard_Linkage_Dxe_Smm_Hook(Value8);
        break;
        
    case CREDENTIAL_GUARD_LINKAGE:
        SetupItemLinkageDxeSmmProtocolMainEntry(DEVICE_GUARD_LINKAGE, Value8);
        CredentialGuard_Linkage_Dxe_Smm_Hook(Value8);
        break;
    }
    
    return EFI_SUCCESS;
}

/**
    CSMSupportLinkage
        "CSM Support" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CSMSupportLinkage(
  IN UINT8  Value8
){
    if(Value8 != 0 && Value8 != 1) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageDxeSmmProtocolMainEntry(CSM_SUPPORT_LINKAGE, Value8);
}

/**
    SecureBootLinkage
        "Secure Boot" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SecureBootLinkage(
  IN UINT8  Value8
)
{
    if(Value8 != 0 && Value8 != 1) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageDxeSmmProtocolMainEntry(SECURE_BOOT_LINKAGE, Value8);
}

/**
    OSOptimizedDefaultsLinkage
        "OS Optimized Defaults" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OSOptimizedDefaultsLinkage(
  IN UINT8  Value8
)
{
    if(Value8 != 0 && Value8 != 1) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageDxeSmmProtocolMainEntry(OS_OPTIMIZED_DEFAULTS_LINKAGE, Value8);
}

/**
    DeviceGuardLinkage
        "Device Guard" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DeviceGuardLinkage(
  IN UINT8  Value8
)
{
    if(Value8 != 0 && Value8 != 1) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageDxeSmmProtocolMainEntry(DEVICE_GUARD_LINKAGE, Value8);
}

/**
    CredentialGuardLinkage
        "Credential Guard" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CredentialGuardLinkage(
  IN UINT8  Value8
)
{
    if(Value8 != 0 && Value8 != 1) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageDxeSmmProtocolMainEntry(CREDENTIAL_GUARD_LINKAGE, Value8);
}

/**
    ComputraceActionLinkage
        Computrace "Current Setting" Linkage
        
    @param UINT8  Value8
        0-Disabled ;1-Enabled ;2-Permanently Disabled
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ComputraceActionLinkage(
  IN UINT8  Value8
)
{
    
    return EFI_UNSUPPORTED;
//    if(Value8 != 0 && Value8 != 1 && Value8 != 2) return EFI_INVALID_PARAMETER;
//    return SetupItemLinkageDxeSmmProtocolMainEntry(COMPUTRACE_ACTION_LINKAGE, Value8);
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
