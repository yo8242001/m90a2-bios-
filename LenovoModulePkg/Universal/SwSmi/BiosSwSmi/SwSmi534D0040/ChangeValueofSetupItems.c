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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0040\ChangeValueofSetupItems.c   2013/10/30 17:17:37    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/10/30 17:17:48  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0040\ChangeValueofSetupItems.c $
//
// 2. 2014/6/19 16:31:16    DerekLun
//  [Symptom] SRWIN will fail when change CSM, SecureBoot,OsOptimize default item.. 
//
// 1. 2013/10/30 17:17:51	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChangeValueofSetupItems.c
//
// Description: 
//		This file will be invoked by srdos and will change some setup item value.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library/LEMBSPLib.h>
#include <Library/LEMNvramLib.h> 
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
#include "NetworkStackSetup.h"
#endif

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg/Include/SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#include "AmiModulePkg/SecureBoot/SecureBoot.h"
#endif
#endif

#if defined ABOVE_4G_PCI_DECODE && ABOVE_4G_PCI_DECODE
#include "AmiModulePkg/Include/PciSetup.h"
#endif

#include <Protocol/UsbPolicy.h>
#include <Guid/GlobalVariable.h>
#include <SetupLoadDefault.h>
#include <Library/LEMCSPLib.h>
#include <Protocol/SetupItemLinkageProtocol.h>
#include <SwSmi534D0040.h>
#include <SwSmi534D0040Elinks.h>

#include <SetupVariable.h>  //EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code +

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  EFI_GUID    gSetupGuid = SETUP_GUID;
static  EFI_GUID    mSetupItemLinkageSmmProtocolGuid = SETUP_ITEM_LINKAGE_SMM_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    Procedure:   LEMChangeFloppyDriveAItemValueSwSmi
    Description: This function will change the "Floppy Drive A" item value.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeFloppyDriveAItemValueSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX, Attribute;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);

    if (ItemData != 0 && ItemData != 1 && ItemData != 2) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gEfiSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto _LenovoSetupTPMSupportExit;
/*
    ECX =   0 每 Set the value to ※Disabled§
            1 每 Set the value to ※Enabled§
 */
    
    Status = pRS->SetVariable (L"Setup", &gEfiSetupGuid, Attribute, VariableSize, &SetupData);

_LenovoSetupTPMSupportExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;

    return  Status;
}

/**
    Procedure:   LEMChangeKeyboardLessOperationItemValueSwSmi
    Description: This function will change the Keyboardless Operation item value.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeKeyboardLessOperationItemValueSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
#if (defined ErrorMessage_SUPPORT) && ErrorMessage_SUPPORT
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX, Attribute;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);

    if (ItemData != 0 && ItemData != 1 && ItemData != 2) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gEfiSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto _LenovoSetupTPMSupportExit;
/*
 *   ECX =   0 每 Set the value to ※Disabled§
 *           1 每 Set the value to ※Enabled§
 */
    SetupData.KbdError = (UINT8)ItemData;

    Status = pRS->SetVariable (L"Setup", &gEfiSetupGuid, Attribute, VariableSize, &SetupData);

_LenovoSetupTPMSupportExit:
#endif
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;

    return  Status;
}


/**
    Procedure:   ChangeEndOfPostFlagSwSmi
    Description: This function will cChange the value of flag ※End of Post§.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                      ECX   =   0 每 Clear this flag
                                1 每 Set this flag
    
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeEndOfPostFlagSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX, Attribute=0;
    UINTN       VariableSize;
    UINT8       mEndofPostSetFlag;

    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    //Check end-of-post Falg!    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"EndofPostSet",&gLenovoGlobalVariableGuid, &Attribute,&VariableSize,&mEndofPostSetFlag );
    if (EFI_ERROR(Status)) goto _ChangeEndofPostFlagExit;

    //Change end-of-post Falg!   
    mEndofPostSetFlag  = ItemData;
    Status = pRS->SetVariable (L"EndofPostSet",&gLenovoGlobalVariableGuid,Attribute,VariableSize,&mEndofPostSetFlag);

_ChangeEndofPostFlagExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;

    return  Status;
}

/**
    Procedure:   ChangeDisplayStyleofSystemSerialNum
    Description: This SMI is used to change the display style of the system serial number in BIOS setup and SMBIOS..

       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                       ECX   =   0 每 Legacy style: ※SSSSSSS§
                                 1 每 MT + SN: ※MMMMSSSSSSS§
                                 2 每 MTM + SN: ※MMMMMMMSSSSSSS§
                                 3 每 1S + MTM + SN: ※1SMMMMMMMSSSSSSS§

    
    @retval EFI_STATUS
    
**/
#if defined (UpdateSerial_NUM_SUPPORT) && UpdateSerial_NUM_SUPPORT
EFI_STATUS
ChangeDisplayStyleofSystemSerialNum(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX, Attribute=0;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);


    if (ItemData != 0 && ItemData != 1 && ItemData != 2 && ItemData != 3) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto _ChangeDisplayStyleofSystemSerialNumExit;

    SetupData.Serial_Num_Style = (UINT8)ItemData;

    Status = pRS->SetVariable (L"Setup",&gSetupGuid,Attribute,VariableSize,&SetupData);

_ChangeDisplayStyleofSystemSerialNumExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}
#endif


/**
    Procedure:   ChangeLaunchCSMSetupItemValue
    Description: This SMI is used to change the setting of BIOS setup ->Startup->CSM. 
                 After changing to disabled, BIOS will disable CSM module and switch to Class3 Pure UEFI mode.
       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                        ECX =   0 - Disable CSM
                                1 - Enable CSM
    
    @retval EAX - bit 3 = 1 if the variable can't be found.
                          The password buffer which was pointed by EDI should be destroyed (by fill with 0).
    
**/
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
EFI_STATUS
ChangeLaunchCSMSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX;
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    if(ItemData == 1){    //To Enabled
        if(!CheckDeploymentMode()) {
            Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
            if(EFI_ERROR(Status)) return Status;
        }
    }
    
    Status = pSmst->SmmLocateProtocol(&mSetupItemLinkageSmmProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    Status = gSetupItemLinkageProtocol->CSMSupportLinkage((UINT8)ItemData);
    if(EFI_ERROR(Status)) goto Exit;
    
Exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    return Status;
}
#endif


/**
    Procedure:   ChangeSecureBootSetupItemValue
    Description: his SMI is used to change the setting of BIOS setup ->Security->Secure boot->secure boot. 
                 After changing to disabled, BIOS will secure boot. 
                 But the setting won＊t affect the secure boot mode (setup mode or user mode).

       
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                       ECX =   0 每 Disable Secure Soot
                               1 每 Enable Secure Soot

    
    @retval EFI_STATUS
    
**/
#if ( (defined SecureBoot_SUPPORT) && SecureBoot_SUPPORT ==1)
EFI_STATUS
ChangeSecureBootSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX/*,Attribute*/;
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    if(ItemData == 0){    //To Disabled
        if(!CheckDeploymentMode()) {
            Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
            if(EFI_ERROR(Status)) return Status;
        }
    }
    
    Status = pSmst->SmmLocateProtocol(&mSetupItemLinkageSmmProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    Status = gSetupItemLinkageProtocol->SecureBootLinkage((UINT8)ItemData);
    if(EFI_ERROR(Status)) goto Exit;
    
Exit:
    if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    return Status;
}
#endif

#if ( defined (LEMSecureFlash_SUPPORT) && LEMSecureFlash_SUPPORT)
/**
    ChangeSecureFlashRollBackItemValue
    This SMI is used to change the setting of BIOS setup ->Security->BIOS Back Flash.
        After changing to disabled, BIOS will prevent downgrade.

    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    ECX = 0 - Disable BIOS Back flash
          1 - Enable BIOS Back flash
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeSecureFlashRollBackItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX, Attribute;

    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }

    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);

    if (EFI_ERROR(Status)) goto _ChangeSetup_FlashRollBackItemExit;

    switch((UINT8)ItemData)
    {
    case 0:
        SetupData.SecureRollBackPrevention = 1;
        break;
        
    case 1:
        SetupData.SecureRollBackPrevention = 0;
        break;
        
    default:
        Status = EFI_INVALID_PARAMETER;
        goto _ChangeSetup_FlashRollBackItemExit;
    }
    
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);

_ChangeSetup_FlashRollBackItemExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}
#endif

/**
    Change OSDefaultSetup Item Value
    
    srdos.exe /osdef w8x64
    srdos.exe /osdef others
    
    Sub-25: Change Item "OS Optimized Defaults"
    Description: Change the value of item "OS Optimized Defaults"
    Input:
    AH           =    00h
    BL           =    14h
    ECX          =    0 - Enabled
                      1 - Disabled
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    EAX – bit 3 = 1 if the variable can’t be found
    
**/
EFI_STATUS
ChangeOSDefaultSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          ItemData = pOemSwSmiCpuState->RegECX;
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    if(ItemData == 1){    //To Disabled
        LEM_DEBUG (( DEBUG_INFO, "[534dxxxx] Disable OsOptimize  \n"));
        
        Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
        if(EFI_ERROR(Status))
        {
            LEM_DEBUG (( DEBUG_INFO, "  MFGDone set, Please input correct password  \n"));
            return Status;
        }
    }
    
    Status = pSmst->SmmLocateProtocol(&mSetupItemLinkageSmmProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) goto Exit;
    Status = gSetupItemLinkageProtocol->OSOptimizedDefaultsLinkage(!((UINT8)ItemData));
    if(EFI_ERROR(Status)) goto Exit;
    
Exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}


/**
    Procedure:   ReadOSDefaultSetupItemValue
    Description: This smi will Get the Os optimized default item
    
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState

    @retval EFI_STATUS
            ECX =   0 每 Win8 x64 default
                    1 每 Other OS default
            EAX 每 bit 3 = 1 if the variable can＊t be found.
    
**/
EFI_STATUS
ReadOSDefaultSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      ItemData = pOemSwSmiCpuState->RegECX;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);

    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }

    Status = pRS->GetVariable (L"Setup",&gSetupGuid,NULL,&VariableSize,&SetupData );

    if (EFI_ERROR(Status)) goto _ReadSetup_OSDefaultItemExit;

    switch (SetupData.OsOptimize)
    {
        case 0:
            pOemSwSmiCpuState->RegECX = 1;
            break;

        case 1:
            pOemSwSmiCpuState->RegECX = 0;
            break;

        default:
            break;
    }   
_ReadSetup_OSDefaultItemExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}


/**
    Procedure:   GetSetupItem_RequirementofPasswordforAFU
    Description: Sub-128: Get Item value ※Require Admin. Pass. When Flashing§
    
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState

    @retval EFI_STATUS
            EAX 每 bit 3 = 1 if the item can＊t be found
                          ECX = 0 if the item is set to ※No§
                          ECX = 1 if the item is set to ※Yes§

    
**/
EFI_STATUS
ReadRequireAdminPassSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX;
    
    switch(ItemData) {
        case 0:
            VariableSize = sizeof(SETUP_DATA);
            Status = pRS->GetVariable (L"Setup", &gSetupGuid, NULL,&VariableSize, &SetupData);
#if defined (OEMPWDCK_WRAPPER_SUPPORT) && OEMPWDCK_WRAPPER_SUPPORT
            if (!EFI_ERROR(Status))  pOemSwSmiCpuState->RegECX = SetupData.Flashing_Check_PAP_Enable;
#else
            Status = EFI_UNSUPPORTED;
#endif
            
            //Status ERROR ,should be no NVRAM_FLAG_RUNTIME in Runtime Phase
            if(EFI_ERROR(Status))
                //pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
                pOemSwSmiCpuState->RegECX = 0;
            
            break;
        default:
            Status = EFI_UNSUPPORTED;
            pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
            break;
    }
    
    return EFI_SUCCESS;
}


/**
    Procedure:   SetBIOSSetupSettingWindowsGuard
    Description: This SMI is used to enable/disable Device Guard and Credential Guard at the same time. This SMI can be 
                  executed before or after MFGDONE is set

    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    AH  =   00h
                    BL  =   AAh
                    ECX_X - BIT[0] = 0 Set to Disable
                                     1 Set to Enable
    @retval EFI_STATUS
            EAX - bit 3 = 1 if the variable can't be found.
            
**/
EFI_STATUS
SetBIOSSetupSettingWindowsGuard(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       Temp8 = (UINT8)(pOemSwSmiCpuState->RegECX & BIT00);
    SETUP_ITEM_LINKAGE_PROTOCOL     *gSetupItemLinkageProtocol = NULL;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize;
    UINT32                      Attribute;
    
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable ( L"Setup",
                        &gSetupGuid,
                        &Attribute,
                        &VariableSize,
                        &SetupData
                    );
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
    
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT
    if(Temp8 == 0){ //To Disabled
        if(!CheckDeploymentMode()) {
            Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
            if(EFI_ERROR(Status)) return Status;
        }
    }
    
    Status = pSmst->SmmLocateProtocol(&mSetupItemLinkageSmmProtocolGuid, NULL, &gSetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) return Status;
    
//#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//    if(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3){
//#endif
//        Status = gSetupItemLinkageProtocol->CredentialGuardLinkage(Temp8);
//#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//        return Status;
//    }
//#endif
    
//#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//    if(!(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3)){
//#endif
        Status = gSetupItemLinkageProtocol->DeviceGuardLinkage(Temp8);
//#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//        return Status;
//    }
//#endif
    
#else
    //variable can't be found
    pOemSwSmiCpuState->RegEAX |= BIT3;
    return EFI_NOT_FOUND;
#endif
    
    return Status;
}
    
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
/**
  Change TCG setup item.

  The routine is used to change the setting of BIOS setup [Security]->
  [TCG Feature Setup]->[Security Chip] item. it for TPM chip

  @param[in] pOemSwSmiCpuState Pointer to the location in which the CPU state
                               is stored. ECX is the key and list as below:
                               @li @b 0 Set the value to 'Disabled'(for TPM1.2)
                               @li @b 1 Set the value to 'Inactive'(for TPM1.2)
                               @li @b 2 Set the value to 'Active'(for TPM1.2)
                               @li @b 4 Set the value to 'Disabled'(for firmware TPM)
                               @li @b 6 Set the value to 'Enabled'(for firmware TPM)
                               @li @b 7 Set the value to 'Disabled'(for discrete TPM2.0)
                               @li @b 8 Set the value to 'Enabled'(for discrete TPM2.0)
                               @li @b -1 Get the status of TCG feature setup
  @param[out] pOemSwSmiCpuState Pointer to the location in which the returned
                                status will be saved. ECX is the key and list as below:
                                @li @b bit2 It indicate that current TPM is dTPM2.0 when set
                                @li @b bit1 It indicate that current TPM is dTPM1.2 when set
                                @li @b bit0 It indicate that current TPM is fTPM2.0 when set
                                only one of those three bit can be set at a time.
  @return EFI_STATUS GetVariable or subfunction will return it.
**/
EFI_STATUS
ChangeTCGSetupItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize;
    UINT8                       TPMChip,TPMStatus;
    BOOLEAN                     NeedSwitchTPMChipFlag = FALSE;
    TpmSwitchCommandVariableSturct TPMSMIVar = {FALSE,0,0,0,0};
    UINT8                       RemainCount = 0;

    pOemSwSmiCpuState->RegECX = 0;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        return Status;
    }
    
    if(ItemData == 0xffffffff){//Get the status of TCG feature setup
        
        if(SetupData.TpmHWPresent == 1){//dTPM1.2
            pOemSwSmiCpuState->RegECX |= BIT1;
        }
        if(SetupData.TpmHWPresent == 2){//fTPM2.0
            pOemSwSmiCpuState->RegECX |= BIT0;
        }
        if(SetupData.TpmHWPresent == 3){//dTPM2.0
            pOemSwSmiCpuState->RegECX |= BIT2;
        }
        return EFI_SUCCESS;
    }
    
    if(SetupData.TpmHWPresent != 1 && SetupData.TpmHWPresent != 2 && SetupData.TpmHWPresent != 3){
        pOemSwSmiCpuState->RegEAX |= BIT31;
        return EFI_UNSUPPORTED;
    }
    
    if(!CheckDeploymentMode()) {
        Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
        if(EFI_ERROR(Status)) return Status;
    }
    
    switch ((UINT8)ItemData)
    {
         case 0:
#if (EzFmpFwUpdOpt_SUPPORT)
             if(SetupData.TpmHWPresent == 3){//dTPM2.0->dTPM1.2
                 if(SetupData.TpmSupport == 0){
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     Status = EFI_ABORTED;
                     break;
                 }
                 SetupData.LenovoTpmDevice = 1;
                 SetupData.LenovoTpmIntChkUpd = TRUE;
                 NeedSwitchTPMChipFlag = TRUE;
                 VariableSize = sizeof(SETUP_DATA);
                 Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
                 if (EFI_ERROR(Status)) {
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     break;
                 }
                 TPMSMIVar.FwSwitchFlag = 1;
             }
             if(SetupData.TpmHWPresent == 2){//fTPM->dTPM1.2
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
             TPMChip = 1;//dTPM1.2
             TPMStatus = 0;//Disabled  
#else
             if(SetupData.TpmHWPresent == 3){
                 Status = EFI_UNSUPPORTED;
                 pOemSwSmiCpuState->RegEAX |= BIT31; 
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 >>
             if(SetupData.TpmHWPresent == 2) {
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 <<
             TPMChip = 1;//dTPM1.2
             TPMStatus = 0;//Disabled   
#endif
             break;
         case 1:
#if (EzFmpFwUpdOpt_SUPPORT)
             if(SetupData.TpmHWPresent == 3){//dTPM2.0->dTPM1.2
                 if(SetupData.TpmSupport == 0){
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     Status = EFI_ABORTED;
                     break;
                 }
                 SetupData.LenovoTpmDevice = 1;
                 SetupData.LenovoTpmIntChkUpd = TRUE;
                 NeedSwitchTPMChipFlag = TRUE;
                 VariableSize = sizeof(SETUP_DATA);
                 Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
                 if (EFI_ERROR(Status)) {
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     break;
                 }
                 TPMSMIVar.FwSwitchFlag = 1;
             }
             if(SetupData.TpmHWPresent == 2){//fTPM->dTPM1.2
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
             TPMChip = 1;//dTPM1.2
             TPMStatus = 2;//Inactive
#else
             if(SetupData.TpmHWPresent == 3){
                 Status = EFI_UNSUPPORTED;
                 pOemSwSmiCpuState->RegEAX |= BIT31; 
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 >>
             if(SetupData.TpmHWPresent == 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 <<
             TPMChip = 1;//dTPM1.2
             TPMStatus = 2;//Inactive  
#endif
             break;  
         case 2:
#if (EzFmpFwUpdOpt_SUPPORT)
             if(SetupData.TpmHWPresent == 3){//dTPM2.0->dTPM1.2
                 if(SetupData.TpmSupport == 0){
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     Status = EFI_ABORTED;
                     break;
                 }
                 SetupData.LenovoTpmDevice = 1;
                 SetupData.LenovoTpmIntChkUpd = TRUE;
                 NeedSwitchTPMChipFlag = TRUE;
                 VariableSize = sizeof(SETUP_DATA);
                 Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
                 if (EFI_ERROR(Status)) {
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     break;
                 }
                 TPMSMIVar.FwSwitchFlag = 1;
             }
             if(SetupData.TpmHWPresent == 2){//fTPM->dTPM1.2
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
             TPMChip = 1;//dTPM1.2
             TPMStatus = 1;//Active
#else
             if(SetupData.TpmHWPresent == 3){
                 Status = EFI_UNSUPPORTED;
                 pOemSwSmiCpuState->RegEAX |= BIT31; 
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 >>
             if(SetupData.TpmHWPresent == 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 <<
             TPMChip = 1;//dTPM1.2
             TPMStatus = 1;//Active  
#endif
             break;
         case 4:
             if(SetupData.TpmHWPresent != 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 2;
             }
             TPMChip = 2;//fTPM
             TPMStatus = 0;//Disabled   
             break;  
         case 6:
             if(SetupData.TpmHWPresent != 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 2;
             }
             TPMChip = 2;//fTPM
             TPMStatus = 1;//Enabled   
             break;  
         case 7:
#if (EzFmpFwUpdOpt_SUPPORT)
             if(SetupData.TpmHWPresent == 1){//dTPM1.2->dTPM2.0
                 if(SetupData.TpmSupport == 0){
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     Status = EFI_ABORTED;
                     break;
                 }
                 SetupData.LenovoTpmDevice = 2;
                 SetupData.LenovoTpmIntChkUpd = TRUE;
                 NeedSwitchTPMChipFlag = TRUE;
                 VariableSize = sizeof(SETUP_DATA);
                 Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
                 if (EFI_ERROR(Status)) {
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     break;
                 }
                 TPMSMIVar.FwSwitchFlag = 2;
             }
             if(SetupData.TpmHWPresent == 2){//fTPM->dTPM2.0
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
             TPMChip = 3;//dTPM2.0
             TPMStatus = 0;//Disabled 
#else
             if(SetupData.TpmHWPresent == 1){
                 Status = EFI_UNSUPPORTED;
                 pOemSwSmiCpuState->RegEAX = BIT31; 
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 >>
             if(SetupData.TpmHWPresent == 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 <<
             TPMChip = 3;//dTPM2.0
             TPMStatus = 0;//Disabled  
#endif
             break; 
         case 8:
#if (EzFmpFwUpdOpt_SUPPORT)
             if(SetupData.TpmHWPresent == 1){//dTPM1.2->dTPM2.0
                 if(SetupData.TpmSupport == 0){
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     Status = EFI_ABORTED;
                     break;
                 }
                 SetupData.LenovoTpmDevice = 2;
                 SetupData.LenovoTpmIntChkUpd = TRUE;
                 NeedSwitchTPMChipFlag = TRUE;
                 VariableSize = sizeof(SETUP_DATA);
                 Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
                 if (EFI_ERROR(Status)) {
                     pOemSwSmiCpuState->RegEAX |= BIT30;
                     break;
                 }
                 TPMSMIVar.FwSwitchFlag = 2;
             }
             if(SetupData.TpmHWPresent == 2){//fTPM->dTPM2.0
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
             TPMChip = 3;//dTPM2.0
             TPMStatus = 1;//Enabled 
#else
             if(SetupData.TpmHWPresent == 1){
                 Status = EFI_UNSUPPORTED;
                 pOemSwSmiCpuState->RegEAX = BIT31; 
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 >>
             if(SetupData.TpmHWPresent == 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMSMIVar.HwSwitchFlag = 1;
             }
//M930N_CN_20190221_IG_SwitchTPMSMI_EIP458552 <<
             TPMChip = 3;//dTPM2.0
             TPMStatus = 1;//Enabled  
#endif
             break;  
         default:
             Status = EFI_INVALID_PARAMETER;
             pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
             break;
    }  
    
    if(EFI_ERROR(Status)) return Status;
    
    if(!NeedSwitchTPMChipFlag)
    {
        if(SetupData.TpmHWPresent == 1) {
            if(SetupData.TpmEnable == TPMStatus) return EFI_SUCCESS;   
            SetupData.TpmEnable = TPMStatus;    
        }
        if(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3) {
            if(SetupData.TpmSupport == TPMStatus) return EFI_SUCCESS; 
            SetupData.TpmSupport = TPMStatus;       
        }
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
        if (EFI_ERROR(Status)) {
            pOemSwSmiCpuState->RegEAX |= BIT30;
        }
        return Status;
    } 
    
    VariableSize = sizeof(TpmSwitchCommandVariableSturct);
    TPMSMIVar.TriggerSMIFlag = TRUE;
    TPMSMIVar.TCGSecurityDevice = TPMChip;
    TPMSMIVar.SecurityChipStatus = TPMStatus;
    Status = pRS->SetVariable ( L"TPMSwitchCommandVariable", 
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                VariableSize,
                                &TPMSMIVar);
    if (EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX |= BIT30;
    }
        
    return Status;
}


/**
    Procedure:   ChangeClearTCGItemVaule
    Description: This SMI is used to Change the value of item "Clear TCG Security Feature",only for TPM1.2 Active and TPM2.0 Enable

    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - NO
                              1 - YES
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeClearTCGItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);

    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        return Status;
    }
    
    if(SetupData.TpmHWPresent != 1 && SetupData.TpmHWPresent != 2 && SetupData.TpmHWPresent != 3){
        pOemSwSmiCpuState->RegEAX |= BIT31;
        return EFI_UNSUPPORTED;
    }
    
    if(SetupData.TpmHWPresent == 1){//TPM1.2
        if(SetupData.TpmEnable == 0 || SetupData.TpmSupport == 0){//Disabled
            pOemSwSmiCpuState->RegEAX |= BIT31;
            return EFI_UNSUPPORTED;
        }
        
        if((UINT8)ItemData == 1){
            SetupData.TpmOperation = 5;//TCPA_PPIOP_CLEAR
            Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
            if (EFI_ERROR(Status)){
                pOemSwSmiCpuState->RegEAX |= BIT30;
                return Status;
            }
        }
    }
    
    if(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3){//TPM2.0
        if(SetupData.TpmSupport == 0){//Disabled
            pOemSwSmiCpuState->RegEAX |= BIT31;
            return EFI_UNSUPPORTED;
        }
        
        if((UINT8)ItemData == 1){
            SetupData.TpmOperation = 1;
            Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
            if (EFI_ERROR(Status)){
                pOemSwSmiCpuState->RegEAX |= BIT30;
                return Status;
            }
        }
    }
    
    return Status;
}


/**
    Procedure:   ChangePPForClearItemVaule
    Description: This SMI is used to Change the value of item "Physical Presence for Clear",only for TPM1.2

    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - Enabled
                              1 - Disabled
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangePPForClearItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;

    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);

    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        return Status;
    }
    
    if(SetupData.TpmHWPresent != 1){//TPM1.2
        pOemSwSmiCpuState->RegEAX |= BIT31;
        return EFI_UNSUPPORTED;
    }
    
    //ItemData = 0 - Enabled
    //         = 1 - Disabled
    if(SetupData.TPMPPRequestForClear == (UINT8)ItemData){
        
        SetupData.TPMPPRequestForClear = !(UINT8)ItemData;
        
        Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
        if (EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegEAX |= BIT30;
            return Status;
        }
    }
    return Status;
}

#endif 

#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)

/**
    Procedure:   ChangePHRandomizationSetupItemValue
    Description: This SMI is used to change the setting of BIOS setup ->Advanced->Trusted Computing->PH Randomization. 
                 After changing to disabled, dTPM FW can be downgrade from 2.0 to 1.2.

    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - 每 Disable PH Randomization
                              1 - 每 Enable PH Randomization
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangePHRandomizationSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;

    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
    if(EFI_ERROR(Status)) return Status;

    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);

    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
        return Status;
    }
    
    if(SetupData.TpmHWPresent != 2 && SetupData.TpmHWPresent != 3){
        pOemSwSmiCpuState->RegEAX |= BIT31;
        return EFI_UNSUPPORTED;
    }

    if(SetupData.PhRandomization != (UINT8)ItemData){
        SetupData.PhRandomization = (UINT8)ItemData;
        
        Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
        if (EFI_ERROR(Status)){
            pOemSwSmiCpuState->RegEAX |= BIT30;
            return Status;
        }
        
        Status = pRS->SetVariable ( L"TPMChangePHRandomization", 
                                    &gLenovoGlobalVariableGuid,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    sizeof(UINT8),
                                    &SetupData.PhRandomization);

        if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= BIT30;
    }
    
    return Status;
}
#endif 


/**
    Procedure:   ChangeAbove4gDecode
    Description: This SMI is used to Change the value of setup item "above 4G decode".
    
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - the item is set to Disabled
                              1 - the item is set to Enabled
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeAbove4gDecode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
#if defined ABOVE_4G_PCI_DECODE && ABOVE_4G_PCI_DECODE
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          Attribute;
    UINTN                           VariableSize = sizeof(PCI_COMMON_SETUP_DATA);
    PCI_COMMON_SETUP_DATA           PciCommon;
    UINT32                          ItemData = pOemSwSmiCpuState->RegECX;
    EFI_GUID                        gPciSetupGuid = PCI_FORM_SET_GUID;
    
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable(PCI_COMMON_VAR_NAME,
                        &gPciSetupGuid,
                        &Attribute,
                        &VariableSize,
                        &PciCommon);
    if(EFI_ERROR(Status)) goto Exit;
    
    switch (ItemData){
      case 0:
          PciCommon.Above4gDecode = 0;
          break;
        
      case 1:
          PciCommon.Above4gDecode = 1;
          break;
    }
    
    Status = pRS->SetVariable(PCI_COMMON_VAR_NAME,
                    &gPciSetupGuid,
                    Attribute,
                    VariableSize,
                    &PciCommon);
    if(EFI_ERROR(Status)) goto Exit;
#else
    goto Exit;
#endif
    
Exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}


/**
    Procedure:   ChangeEHCIHandOff
    Description: This SMI is used to Change the value of setup item "EHCI Hand-off".
    
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - The item is set to Disabled
                              1 - The item is set to Enabled
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeEHCIHandOff(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
#if defined USB_EHCI_HANDOFF_SUPPORT && USB_EHCI_HANDOFF_SUPPORT
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          Attribute;
    UINTN                           VariableSize = sizeof(USB_SUPPORT_SETUP);
    USB_SUPPORT_SETUP               gUsbSupportSetup;
    UINT32                          ItemData = pOemSwSmiCpuState->RegECX;
    EFI_GUID                        gEfiSetupGuid = SETUP_GUID;
    
    
    if(ItemData != 0 && ItemData != 1){
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable(L"UsbSupport",
                        &gEfiSetupGuid,
                        &Attribute,
                        &VariableSize,
                        &gUsbSupportSetup);
    if(EFI_ERROR(Status)) goto Exit;
    
    switch (ItemData){
      case 0:
          gUsbSupportSetup.UsbEhciHandoff = 0;
          break;
        
      case 1:
          gUsbSupportSetup.UsbEhciHandoff = 1;
          break;
    }
    
    Status = pRS->SetVariable(L"UsbSupport",
                    &gEfiSetupGuid,
                    Attribute,
                    VariableSize,
                    &gUsbSupportSetup);
    if(EFI_ERROR(Status)) goto Exit;
#else
    goto Exit;
#endif
    
Exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}


/**
    Procedure:   ChangeComputraceModeItem
    Description: 

   /cptmode [option]     Change Computrace Mode setting
                         [option]
                         enable  -- Enabled
                         disable -- Disabled
    
    Spec: Lenovo Desktop Computrace BIOS Implementation Guide v1.9.doc
    
    BIOS Setup Menu
        Table 1 BIOS State Matrix
            ----------------------------------------------------------------------------------------------------------------------
            | State/Computrace mode | Inactive                                               |                                    |
            |----------------------------------------------------------------------------------------------------------------------
            | Enabled               | System ready to be registered with Computrace software | System being tracked by Computrace |
            |---------------------------------------------------------------------------------------------------------------------
            | Disabled              | Registration not allowed                               | N/A                                |
            |---------------------------------------------------------------------------------------------------------------------
            | Permanently Disabled  | all setting be hidden                                  |                                    |
            -----------------------------------------------------------------------------------------------------------------------
            If Computrace is already activated, the Computrace menu is garyed out. So, a thief can't
            disable Computrace of the stolen PC.
            Once user selects "Permanently Disabled", the menu will be hidden. User can never
            change this setting again
            
        Table 2
            -----------------------------------------------------------------------------------------
            | Computrace state | WMI and tool                                                       |
            |----------------------------------------------------------------------------------------
            | Active           | Can't change Computrace mode [enable/disable/permanently disable]  |
            |----------------------------------------------------------------------------------------
            | Inactive         | Computrace mode [enable/disable/permanently disable] is changeable |
            |----------------------------------------------------------------------------------------
            
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeComputraceModeItem(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
//    SETUP_DATA  SetupData;
  //  UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX;
    UINT8       gComputraceStatus = 0;
    UINTN       CptVariableSize = 0;
    COMPUTRACE_DATA              ComputraceData;
    UINTN                        ComputraceDataSize = sizeof(COMPUTRACE_DATA);
    EFI_GUID                     ComputraceDataGuid=COMPUTRACE_DATA_GUID;
    COMPUTRACE_GET_STATE         CptGetState;
    UINTN                        CptGetStateSize = sizeof(COMPUTRACE_GET_STATE);
    EFI_GUID                     CptGetStateGuid = COMPUTRACE_GET_STATE_GUID;
    UINT32                       AbtSetupAtt = 0;
   
    SETUP_DATA                   gSetupData;
    UINTN                        VariableSize = 0;
    UINT32                       SetupAtt = 0;
    EFI_GUID                     gEfiSetupGuid = SETUP_GUID;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[534dxxxx] ChangeComputraceModeItem entry \n"));
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_INFO, "  CheckPAPPresentWhenMFGDoneSet %r \n",Status));
        return Status;
    }
   
    //Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &ComputraceDataSize,
                                &ComputraceData);
    LEM_DEBUG (( DEBUG_INFO, "SMI get ComputraceData %r\n",Status));
    if (EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_INFO, "  error getvariable Setup %r \n",Status));
        goto _ChangeSetup_PHRandomizationItemExit;
    }

    if(ComputraceData.OptionState == 2){
        LEM_DEBUG (( DEBUG_INFO, "  already Permanently Disabled, can not modify any more \n"));
        Status = EFI_UNSUPPORTED; 
        goto _ChangeSetup_PHRandomizationItemExit;
    }
    
    Status = pRS->GetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              &AbtSetupAtt,
                              &CptGetStateSize, 
                              &CptGetState);
    LEM_DEBUG (( DEBUG_INFO, "SMI get CptGetState %r\n",Status));
    if (EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_INFO, "  error get CptEnableFlag %r \n",Status));
        goto _ChangeSetup_PHRandomizationItemExit;
    }
    
    if (ComputraceData.Flag == 1){
        LEM_DEBUG (( DEBUG_INFO, "  current status ACTIVATED, can not modify any more \n"));
        Status = EFI_UNSUPPORTED;
        goto _ChangeSetup_PHRandomizationItemExit;
    }
       
    if(ItemData == 1){
        CptGetState.GetOptionState = 0;    
    }else{
        CptGetState.GetOptionState = 1;       
    }
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                              &gEfiSetupGuid,
                              &SetupAtt,
                              &VariableSize,
                              &gSetupData);
    if (!EFI_ERROR(Status)){
        
      gSetupData.ComputraceAction=CptGetState.GetOptionState;
      Status = pRS->SetVariable( L"Setup",
                              &gEfiSetupGuid,
                              SetupAtt,
                              VariableSize,
                              &gSetupData);
          LEM_DEBUG (( DEBUG_VERBOSE , "SR Sync SetupComputrace set SetupCpt : %r\n",Status)) ;
    }
    
    Status = pRS->SetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              AbtSetupAtt,
                              CptGetStateSize, 
                              &CptGetState);
    LEM_DEBUG (( DEBUG_INFO, "Wmi  setvariable CptGetState %r \n",Status));
    LEM_DEBUG (( DEBUG_INFO, "  setvariable Setup %r \n",Status));
    
    _ChangeSetup_PHRandomizationItemExit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}


/**
    Procedure:   ChangeStorageOpromLaunchmode
    Description: This SMI is used to Change the value of setup item MassStorageOpRom.
    
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX =   0 - The item is set to Disabled
                            1 - The item is set to UEFI Only
                            2 - The item is set to Legacy Only
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeStorageOpromLaunchmode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS                      Status = EFI_UNSUPPORTED;
#if defined CSM_SUPPORT && CSM_SUPPORT
    UINT32                          Attribute;
    UINTN                           VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA                      SetupData;
    UINT32                          ItemData = pOemSwSmiCpuState->RegECX;
    EFI_GUID                        gSetupGuid = SETUP_GUID;
    
    if(
#if OptionRomPolicy_SUPPORT
#else
       ItemData != 0 && 
#endif
       ItemData != 1 && ItemData != 2
    ){
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable(L"Setup",
                        &gSetupGuid,
                        &Attribute,
                        &VariableSize,
                        &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
    switch (ItemData){
#if OptionRomPolicy_SUPPORT
#else
      case 0:   /*ECX = 0, the item is set to Disabled*/
          SetupData.MassStorageOpRom = 0;   /*Do not launch*/
          break;
#endif
      
      case 1:   /*ECX = 1, the item is set to UEFI Only*/
          SetupData.MassStorageOpRom = 1;   /*UEFI*/
          break;
      
      case 2:   /*ECX = 2, the item is set to Legacy Only*/
          SetupData.MassStorageOpRom = 2;   /*Legacy*/
          break;
    }
    
    Status = pRS->SetVariable(L"Setup",
                    &gSetupGuid,
                    Attribute,
                    VariableSize,
                    &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
#else
    goto Exit;
#endif
    
Exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}

#if defined CSM_SUPPORT && CSM_SUPPORT == 1
/**
    Procedure:   ChangeBootModeValue
    Description: This SMI is used to change the setting of 
                 BIOS setup ->Startup->"Boot Mode"
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX =   0 - Auto
                            1 - UEFI only
                            2 - Legacy only
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeBootModeValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize = sizeof(SETUP_DATA);
    UINT32                      ItemData = pOemSwSmiCpuState->RegECX, Attribute = 0;
    
    
    if (ItemData != 0 && ItemData != 1 && ItemData != 2) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
	//Data from tool
    if(ItemData == 1) {
        ItemData = 2;
    }else if(ItemData == 2){
        ItemData = 1;
    }
    
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
    //Boot Mode couldn’t be changed
    if(SetupData.CsmSupport == 0){
        Status = EFI_ACCESS_DENIED;
        pOemSwSmiCpuState->RegEAX |= BIT30;
        return Status;
    }
    SetupData.BootOptionFilter = (UINT8)ItemData;
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
    
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1

/**
    Procedure:   ChangeBootPriorityValue
    Description: This SMI is used to change the setting of 
                 BIOS setup ->Startup->"Boot Priority"
    @param[in][out] EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX =   0 - UEFI First
                            1 - Legacy First
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeBootPriorityValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    //Boot Priority could not be changed
    if(SetupData.CsmSupport == 0 || SetupData.BootOptionFilter == 1 || SetupData.BootOptionFilter == 2){
        Status = EFI_ACCESS_DENIED;
        pOemSwSmiCpuState->RegEAX |= BIT30;
        return Status;
    }
#else
    Status = EFI_ACCESS_DENIED;
    pOemSwSmiCpuState->RegEAX |= BIT30;
    return Status;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    
    SetupData.LNVBootPriority = (UINT8)ItemData;
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
    
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}


/**
    Procedure:   UpdatePAPPOPRetryCount
    Description: 

    @param[in]UINT8 CustomPasswordMode
    @param[in]UINT64  MaximumRetryCount
                        
    @retval void
            
**/
void
UpdatePAPPOPRetryCount(
    IN UINT8 CustomPasswordMode,
    IN UINT64  MaximumRetryCount
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          PAPPOPInstalled = 0;
    LEM_PASSWORD_SMM_READ_PROTOCOL  *LenovoPswSmmReadProtocol = NULL;
    
    
    Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &LenovoPswSmmReadProtocol);
    if(!EFI_ERROR(Status)){
        
        PAPPOPInstalled = LenovoPswSmmReadProtocol->PAPPOPCheckInstalled();
        
        if(CustomPasswordMode){
            if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                if(LenovoPswSmmReadProtocol->PAPRetryCount < LenovoPswSmmReadProtocol->PAPMaximumRetryCount){
                    LenovoPswSmmReadProtocol->PAPMaximumRetryCount = MaximumRetryCount;
                    LenovoPswSmmReadProtocol->PAPRetryCount = 0;
                }
            }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
                if(LenovoPswSmmReadProtocol->POPRetryCount < LenovoPswSmmReadProtocol->POPMaximumRetryCount){
                    LenovoPswSmmReadProtocol->POPMaximumRetryCount = MaximumRetryCount;
                    LenovoPswSmmReadProtocol->POPRetryCount = 0;
                }
            }
        }else{
            if(LenovoPswSmmReadProtocol->PAPRetryCount < LenovoPswSmmReadProtocol->PAPMaximumRetryCount){
                LenovoPswSmmReadProtocol->PAPMaximumRetryCount = MaximumRetryCount;
                LenovoPswSmmReadProtocol->PAPRetryCount = 0;
            }
            
            if(LenovoPswSmmReadProtocol->POPRetryCount < LenovoPswSmmReadProtocol->POPMaximumRetryCount){
                LenovoPswSmmReadProtocol->POPMaximumRetryCount = MaximumRetryCount;
                LenovoPswSmmReadProtocol->POPRetryCount = 0;
            }
        }
    }
    
    return;
}


/**
    Procedure:   ChangeBootPriorityValue
    Description: This SMI is used to change the setting of 
                 BIOS setup ->Startup->"Boot Priority"
    

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - UEFI First
                              1 - Legacy First
                        
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeMaxPSWAttempts(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    UINT8       OrgMaxPasswordRetry = 0;
    UINT64      MaximumRetryCount = 3;
    
    
//    Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);        
//    if(EFI_ERROR(Status)){
//        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
//        return Status;
//    }
    if (ItemData != 0 && ItemData != 1 && ItemData != 2 && ItemData != 3) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
    if(SetupData.CustomPasswordMode == 0){
        Status = EFI_UNSUPPORTED; 
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    OrgMaxPasswordRetry = SetupData.MaxPasswordRetry;
    
    switch(ItemData){
         case 0:
                 SetupData.MaxPasswordRetry = 1 ;
                 MaximumRetryCount = 1;
                 break;
         case 1:
                 SetupData.MaxPasswordRetry = 3 ;
                 MaximumRetryCount = 3;
                 break;
         case 2:
                 SetupData.MaxPasswordRetry = 0 ;
                 MaximumRetryCount = 100;
                 break;
         case 3:
                 SetupData.MaxPasswordRetry = 2 ;
                 MaximumRetryCount = ~1;
                 break;  
         default:
               break;
    }
    
    //the same
    if(OrgMaxPasswordRetry == SetupData.MaxPasswordRetry) return EFI_SUCCESS;
    
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
    if(!EFI_ERROR(Status)){
        UpdatePAPPOPRetryCount(SetupData.CustomPasswordMode, MaximumRetryCount);
    }
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}


/**
    Procedure:   ChangeBootPriorityValue
    Description: This SMI is used to change the setting of 
                 BIOS setup ->Startup->"Boot Priority"
    

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - UEFI First
                              1 - Legacy First
                        
    @retval EFI_STATUS
            
**/
EFI_STATUS
GetCustomPSWMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      Attribute = 0;
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
   
    if(SetupData.CustomPasswordMode){        
        pOemSwSmiCpuState->RegECX = 0;//customMode
    }else{
        pOemSwSmiCpuState->RegECX = 1;//NormalMode
    }
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}

/**
    Change the status of PAP mode
    
    Sub-33: Change the value of Item "Custom Password Mode"
    Input:
    AH           =    00h
    BL           =    14h
    ECX          =    0 - custom mode
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    EAX – bit 3 = 1 if the variable can’t be found
    
**/
EFI_STATUS
ChangeCustomPSWMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    UINT64      MaximumRetryCount = 3;
    
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
//    if(ItemData == 0){    //To Enabled
//         Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);        
//         if(EFI_ERROR(Status)){
//             pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
//             return Status;
//         }
//     }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
    if(ItemData == !SetupData.CustomPasswordMode) return EFI_SUCCESS;
    
    switch(ItemData){
         case 0:
                 SetupData.CustomPasswordMode = 1 ;
                 SetupData.MaxPasswordRetry = 2;
                 SetupData.PasswordChangeTime = 1;
                 MaximumRetryCount = ~1;
                 break;
         case 1:
                 SetupData.CustomPasswordMode = 0;
                 SetupData.MaxPasswordRetry = 3;
                 SetupData.PasswordChangeTime = 0;
                 MaximumRetryCount = 3;
                 break;        
         default:
               break;
    }
    
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
    if(!EFI_ERROR(Status)){
        UpdatePAPPOPRetryCount(SetupData.CustomPasswordMode, MaximumRetryCount);
    }
    
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}

/**
    Procedure:   ChangeChangePasswordTime
    Description: This SMI is used to change item "Change Password Time" in custom password mode. 
    

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                    ECX   =   0 - After Reboot
                              1 - Immediately
                        
    @retval EFI_STATUS
            
**/
EFI_STATUS
ChangeChangePasswordTime(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       VariableSize = sizeof(SETUP_DATA);
    UINT32      ItemData = pOemSwSmiCpuState->RegECX,Attribute;
    
    if (ItemData != 0 && ItemData != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
    if(SetupData.CustomPasswordMode == 0){
        Status = EFI_UNSUPPORTED; 
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    switch(ItemData){
         case 0:
                 SetupData.PasswordChangeTime = 0 ;
                 break;
         case 1:
                 SetupData.PasswordChangeTime = 1 ;
                 break;
         default:
               break;
    }
    
    Status = pRS->SetVariable (L"Setup", &gSetupGuid,Attribute,VariableSize,&SetupData);
    
exit:
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    
    return Status;
}

/**
    Change Boot Agent Item Value
    
    srdos.exe /pxe enable
    srdos.exe /pxe disable
    
    Sub-22: Change Item "Boot Agent"
    Description: Change the value of item "Boot Agent"
    Input:
    AH           =    00h
    BL           =    16h
    ECX          =    0 - Disabled
                      1 - PXE
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangeBootAgentItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    UINT32          RegECX = pOemSwSmiCpuState->RegECX, Attribute;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    SETUP_DATA      SetupData;
    UINTN           VariableSize = sizeof(SETUP_DATA);
    
    
    Status = pRS->GetVariable(L"Setup", &gEfiSetupGuid, &Attribute, &VariableSize, &SetupData);
    if (EFI_ERROR(Status)) goto exit;
    
    if (RegECX != 0 && RegECX != 1)
    {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    
    //ECX          =    0 - Disabled
    //                  1 - PXE
    switch (RegECX)
    {
        case 0:
            SetupData.PxeOpRom = 1;
            break;
            
        case 1:
            SetupData.PxeOpRom = 2;
            break;
            
        default:
            break;
    }
    
    Status = pRS->SetVariable(L"Setup", &gEfiSetupGuid, Attribute, VariableSize, &SetupData);
#else
    goto exit;
#endif
    
exit:
     if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
     
     return Status;
}

/**
    Change PXE IPV4 Item Value
    
    srdos.exe /ipv4 enable
    srdos.exe /ipv4 disable
    
    Sub-25: Change Item "PXE IPV4 Network Stack"
    Description: Change the value of item "PXE IPV4 Network Stack"
    Input:
    AH           =    00h
    BL           =    19h
    ECX          =    0 - Enabled
                      1 - Disabled
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangePXEIPV4ItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1    
    UINT32          RegECX = pOemSwSmiCpuState->RegECX;
    NETWORK_STACK   NetworkStackData;
    UINTN           NetworkStackVarSize = sizeof(NETWORK_STACK);
    UINT32          NetworkStackAttributes = 0;
    EFI_GUID        NetworkStackGuid = NETWORK_STACK_GUID;
    
    
    Status = pRS->GetVariable(L"NetworkStackVar", &NetworkStackGuid, &NetworkStackAttributes, &NetworkStackVarSize, &NetworkStackData);
    if (EFI_ERROR(Status)) goto exit;
    
    if (RegECX != 0 && RegECX != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;     
    }
    
    //ECX          =    0 - Enabled
    //                  1 - Disabled
    switch (RegECX)
    {
        case 0:
            NetworkStackData.Ipv4Pxe = 1;
            break;
            
        case 1:
            NetworkStackData.Ipv4Pxe = 0;
            break;
            
        default:
            break;
    }
    
    Status = pRS->SetVariable(L"NetworkStackVar", &NetworkStackGuid, NetworkStackAttributes, NetworkStackVarSize, &NetworkStackData);
#else
    goto exit
#endif
    
exit:
     if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
     
     return Status;
}

/**
    Change PXE IPV6 Item Value
    
    srdos.exe /ipv6 enable
    srdos.exe /ipv6 disable
    
    Sub-26: Change Item "PXE IPV6 Network Stack"
    Description: Change the value of item "PXE IPV6 Network Stack"
    Input:
    AH           =    00h
    BL           =    1Ah
    ECX          =    0 - Enabled
                      1 - Disabled
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ChangePXEIPV6ItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1    
    UINT32          RegECX = pOemSwSmiCpuState->RegECX;
    NETWORK_STACK   NetworkStackData;
    UINTN           NetworkStackVarSize = sizeof(NETWORK_STACK);
    UINT32          NetworkStackAttributes = 0;
    EFI_GUID        NetworkStackGuid = NETWORK_STACK_GUID;
    
    
    Status = pRS->GetVariable(L"NetworkStackVar", &NetworkStackGuid, &NetworkStackAttributes, &NetworkStackVarSize, &NetworkStackData);
    if (EFI_ERROR(Status)) goto exit;
    
    if (RegECX != 0 && RegECX != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;     
    }
    
    //ECX          =    0 - Enabled
    //                  1 - Disabled
    switch (RegECX)
    {
        case 0:
            NetworkStackData.Ipv6Pxe = 1;
            break;
            
        case 1:
            NetworkStackData.Ipv6Pxe = 0;
            break;
            
        default:
            break;
    }
    
    Status = pRS->SetVariable(L"NetworkStackVar", &NetworkStackGuid, NetworkStackAttributes, NetworkStackVarSize, &NetworkStackData);
#else
    goto exit
#endif
    
exit:
     if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
     
     return Status;
}

/**
    Set BIOS Setup setting - "language"
    
    /lang  [option] Set BIOS language if product had supported!
          english - Set BIOS language to English
          french  - Set BIOS language to French
          chinese - Set BIOS language to Chinese
          russian - Set BIOS language to Russian
    
    Input:
        AH       =    00h
        BL       =    B2h
        ECX      =    0 - English
                      1 - French
                      2 - Chinese
                      3 - Russian
                      
    Output:
        EAX - bit31 = 1 if SMI unsupported
        EAX - bit30 = 1 if SMI failed
        EAX - bit3  = 1 if the variable cannot be found
        EAX - bit2  = 1 if the smi input argument is invalid
        EAX - bit1  = 1 if the password retry count exceed
        EAX - bit0  = 1 if the input password is not correct 
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
    variable:
        PlatformLangCodes  The language codes that the firmware supports
        PlatformLang       The language codes that the system is configured for
        
**/
EFI_STATUS
LnvSetBIOSSetupSettingLanguage(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT32          RegECX = pOemSwSmiCpuState->RegECX;
    UINTN           i = 0, j = 0, VarSize = 0;
    CHAR8           *LangCodes = NULL;
    CHAR8           *LangCodesPtr;
    UINT8           LangCounts = 1;
    UINTN           SupportLangIndex = 0, SupportLangTotalNum = 0;
#define LANGUAGESIZE 8
    CHAR8   SupportLang[][LANGUAGESIZE] = {
                                "en-US",        // English
                                "fr-FR",        // French
                                "es-ES",        // Spanish
                                "de-DE",        // German
                                "ru-RU",        // Russian
                                "ko-KR",        // Korean
                                "it-IT",        // Italian
                                "da-DK",        // Danish
                                "fi-FI",        // Finnish
                                "nl-NL",        // Dutch
                                "no-NO",        // Norweigan
                                "nb-NO",        // Norweigan
                                "nn-NO",        // Norweigan
                                "pt-PT",        // Portuguese
                                "pt-BR",        // Portuguese
                                "sv-SE",        // Swedish
                                "ja-JP",        // Japansese
                                "zh-chs",       // Chinese simplified
                                "zh-cht",       // Chinese traditional
                                "zh-Hans",      // Chinese simplified
                                "zh-Hant",      // Chinese traditional
                             };
    
    SupportLangTotalNum = sizeof(SupportLang)/LANGUAGESIZE;
    SupportLangIndex = SupportLangTotalNum; //init to Lang Total Number
    
    
    LEM_DEBUG (( DEBUG_INFO, "[534dxxxx] LnvSetBIOSSetupSettingLanguage entry SupportLangIndex %x SupportLangTotalNum %x \n",SupportLangIndex, SupportLangTotalNum));
    
    switch (RegECX)
    {
        case 0: //English
        case 1: //French
        case 2: //Chinese
        case 3: //Russian
            break;
            
        default:
            Status = EFI_INVALID_PARAMETER;
            goto exit;
    }
    
    VarSize = 0;
    Status = pRS->GetVariable(L"PlatformLangCodes", &gEfiGlobalVariableGuid, NULL, &VarSize, NULL);
    if(Status != EFI_BUFFER_TOO_SMALL)
    {
        Status = EFI_NOT_FOUND;
        goto exit;
    }
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VarSize, &LangCodes);
    if(EFI_ERROR(Status)) goto exit;
    Status = pRS->GetVariable(L"PlatformLangCodes", &gEfiGlobalVariableGuid, NULL, &VarSize, LangCodes);
    if(EFI_ERROR(Status)) goto exit;
    
    LangCodesPtr = LangCodes;
    
    for (i = 0; i < VarSize; i++) {
        if (LangCodes[i] == ';') {
            LangCounts++;
        }
    }
    
    for (i = 0; i < LangCounts; i++) {
        CHAR8   CodeString[20];
        CHAR8   *CodesStringPtr = CodeString;
        
        MemSet(CodesStringPtr,20, 0);
        
        while (*LangCodesPtr) {
            if (*LangCodesPtr != ';') {
                if (*LangCodesPtr != ' ') {
                    *CodesStringPtr++ = *LangCodesPtr++;
                }
                else {
                    LangCodesPtr++;
                }
            }
            else {
                LangCodesPtr++;
                break;
            }
        }
        
        for (j = 0; j < SupportLangTotalNum; j++) {
            if (!Strcmp(&SupportLang[j][0], CodeString)) {
                switch (RegECX)
                {
                    case 0: //English
                        if (!Strcmp(&SupportLang[j][0], "en-US")) SupportLangIndex = j;
                        break;
                        
                    case 1: //French
                        if (!Strcmp(&SupportLang[j][0], "fr-FR")) SupportLangIndex = j;
                        break;
                        
                    case 2: //Chinese
                        if (!Strcmp(&SupportLang[j][0], "zh-cht")) SupportLangIndex = j;
                        if (!Strcmp(&SupportLang[j][0], "zh-chs")) SupportLangIndex = j;
                        break;
                        
                    case 3: //Russian
                        if (!Strcmp(&SupportLang[j][0], "ru-RU")) SupportLangIndex = j;
                        break;
                }
            }
            
            //in the SupportLang list
            if(SupportLangIndex < SupportLangTotalNum) break;
        }
        
        //in the SupportLang list
        if(SupportLangIndex < SupportLangTotalNum) break;
    }
    
    //not in the SupportLang list
    if(SupportLangIndex >= SupportLangTotalNum)
    {
        Status = EFI_UNSUPPORTED;
        goto exit;
    }
    
    LEM_DEBUG (( DEBUG_INFO, "  SupportLangIndex %x \n",SupportLangIndex));
    
    VarSize = Strlen(&SupportLang[SupportLangIndex][0]);
    Status = pRS->SetVariable(L"PlatformLang", &gEfiGlobalVariableGuid,
            EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
            VarSize, &SupportLang[SupportLangIndex][0]);
    LEM_DEBUG (( DEBUG_INFO, "  SetVariable PlatformLang %r VarSize %x \n",Status, VarSize));
    
exit:
    if(Status == EFI_INVALID_PARAMETER) pOemSwSmiCpuState->RegEAX |= BIT2;    //EAX - bit2  = 1 if the smi input argument is invalid
    if(Status == EFI_NOT_FOUND) pOemSwSmiCpuState->RegEAX |= BIT3;  //EAX - bit3  = 1 if the variable cannot be found
     
    return Status;
}

/**
    Set Secure Boot Mode
    
    /sbm  [option] Set Secure Boot Mode if product had supported!
          deployed - Set Secure Boot Mode to Deployed Mode
          audit    - Set Secure Boot Mode to Audit Mode
          user     - Set Secure Boot Mode to User Mode
          setup    - Set Secure Boot Mode to Setup Mode
    
    Input:
        AH       =    00h
        BL       =    B3h
        ECX      =    0 - Deployed Mode
                      1 - Audit Mode
                      2 - User Mode
                      3 - Setup Mode
                      
    Output:
        EAX - bit31 = 1 if SMI unsupported
        EAX - bit30 = 1 if SMI failed
        EAX - bit4  = 1 if the operation is invalid. (If the secure boot mode can't switch to target mode directly, set EAX bit 4 to 1. 
                        For example, the Setup Mode can't switch to Deployed Mode directly, 
                                    or the Deployed Mode can't switch to the Audit Mode, 
                                    the Audit Mode can't switch to the Setup Mode directly)
        EAX - bit3  = 1 if the variable can't be found
        EAX - bit2  = 1 if the smi input argument is invalid
        EAX - bit1  = 1 if the password retry count exceed
        EAX - bit0  = 1 if the input password is not correct 
    
    Note: 1. If MFGDone is set, this SMI needs to check the SVP or PAP before executing the operation.
                                If the SVP or PAP is not installed or the input password is not correct, return fail. 
             If MFGDone is not set, no password is required.
    
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
    variable:
        AuditMode       Whether the system is operating in Audit Mode (1) or not (0). All other values are reserved
        DeployedMode    Whether the system is operating in Deployed Mode (1) or not (0). All other values are reserved
        SetupMode       Whether the system should require authentication on SetVariable() requests to Secure Boot policy variable(0) or not (1).
        
**/
EFI_STATUS
LenovoSetSecureBootMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#if defined SECURE_BOOT_MODULE_REVISION && SECURE_BOOT_MODULE_REVISION >= 20
    LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR      MailBoxSecureBootModeVar = {0};
    UINTN           Size = 0;
    UINT32          RegECX = pOemSwSmiCpuState->RegECX;
    UINT8           SetupMode = 0;
    UINT8           AuditMode = 0;
    UINT8           DeployedMode = 0;
    //Current Secure Boot Mode
    UINT8           CurrentSecureBootMode = LenovoMailBoxSecureBootUserMode;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[534dxxxx] LenovoSetSecureBootMode entry RegECX = %x \n",RegECX));
    
    MemSet((VOID *)(&MailBoxSecureBootModeVar), sizeof(LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR), 0);
    
    //Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
    //if(EFI_ERROR(Status))
    //{
        //LEM_DEBUG (( DEBUG_INFO, "  CheckPAPPresentWhenMFGDoneSet %r \n",Status));
        //return Status;
    //}//RestoreKeysSMI_v001
    MailBoxSecureBootModeVar.Signature = LENOVO_MAIL_BOX_SIGNATURE;//RestoreKeysSMI_v001
    MailBoxSecureBootModeVar.SecureBootModeAction = InvalidSecureBootModeAction;    //default RestoreKeysSMI_v001
    switch (RegECX)
    {
        case LenovoMailBoxSecureBootDeployedMode:
        case LenovoMailBoxSecureBootAuditMode:
        case LenovoMailBoxSecureBootUserMode:
        case LenovoMailBoxSecureBootSetupMode:
            break;
        case LenovoMailBoxSecureBootForceDefault://RestoreKeysSMI_v001
             MailBoxSecureBootModeVar.SecureBootModeAction = LenovoRestoreFactoryKeys;//RestoreKeysSMI_v001
             MailBoxSecureBootModeVar.Reset = 1;//RestoreKeysSMI_v001
            break; //RestoreKeysSMI_v001   
        default:
            Status = EFI_INVALID_PARAMETER;
            LEM_DEBUG (( DEBUG_INFO, "  Invalid Parameter \n"));
            goto exit;
    }
    
    Size = 1;
    Status = pRS->GetVariable(EFI_SETUP_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &Size, &SetupMode);
    LEM_DEBUG (( DEBUG_INFO, "  Get SetupMode %r \n",Status));
    if( EFI_ERROR(Status) ) return Status;
    
    Size = 1;
    Status = pRS->GetVariable(EFI_AUDIT_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &Size, &AuditMode);
    LEM_DEBUG (( DEBUG_INFO, "  Get AuditMode %r \n",Status));
    if( EFI_ERROR(Status) ) return Status;
    
    Size = 1;
    Status = pRS->GetVariable(EFI_DEPLOYED_MODE_NAME, &gEfiGlobalVariableGuid, NULL, &Size, &DeployedMode);
    LEM_DEBUG (( DEBUG_INFO, "  Get DeployedMode %r \n",Status));
    if( EFI_ERROR(Status) ) return Status;
    
    // UEFI Spec - Secure Boot Modes
    if(SetupMode)
        CurrentSecureBootMode = LenovoMailBoxSecureBootSetupMode;
    
    if(SetupMode && AuditMode)
        CurrentSecureBootMode = LenovoMailBoxSecureBootAuditMode;
    
    if(DeployedMode)
        CurrentSecureBootMode = LenovoMailBoxSecureBootDeployedMode;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentSecureBootMode is %a \n",
            ((CurrentSecureBootMode == LenovoMailBoxSecureBootSetupMode) ? "Setup Mode" :
            ((CurrentSecureBootMode == LenovoMailBoxSecureBootAuditMode) ? "Audit Mode" : 
           (((CurrentSecureBootMode == LenovoMailBoxSecureBootDeployedMode) ? "Deployed Mode" : "User Mode"))))
             ));
    
    //as same as current Secure Boot Mode
    if(CurrentSecureBootMode == (UINT8)RegECX)
        return EFI_SUCCESS;
    
    //MailBoxSecureBootModeVar.Signature = LENOVO_MAIL_BOX_SIGNATURE; RestoreKeysSMI_v001 delete
    //MailBoxSecureBootModeVar.SecureBootModeAction = InvalidSecureBootModeAction;    //default delete
    
    switch (CurrentSecureBootMode)
    {
        case LenovoMailBoxSecureBootDeployedMode:
            if(RegECX == LenovoMailBoxSecureBootSetupMode)  //Pkpub & SecureBoot change
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoResetPlatformtoSetupMode;
                MailBoxSecureBootModeVar.Reset = 1;
            }
            
            if(RegECX == LenovoMailBoxSecureBootUserMode)
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoExitDeployedMode;
            }
            
            break;
            
        case LenovoMailBoxSecureBootAuditMode:
            if(RegECX == LenovoMailBoxSecureBootDeployedMode)  //Pkpub & SecureBoot change
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoRestoreFactoryKeys;
                MailBoxSecureBootModeVar.Reset = 1;
            }
            
            break;
            
        case LenovoMailBoxSecureBootUserMode:
            if(RegECX == LenovoMailBoxSecureBootSetupMode)  //Pkpub & SecureBoot change
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoResetPlatformtoSetupMode;
                MailBoxSecureBootModeVar.Reset = 1;
            }
            
            if(RegECX == LenovoMailBoxSecureBootAuditMode)  //Pkpub & SecureBoot change
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoEnterAuditMode;
                MailBoxSecureBootModeVar.Reset = 1;
            }
            
            if(RegECX == LenovoMailBoxSecureBootDeployedMode)
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoEnterDeployedMode;
            }
            
            break;
            
        case LenovoMailBoxSecureBootSetupMode:
            if(RegECX == LenovoMailBoxSecureBootUserMode)  //Pkpub & SecureBoot change
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoRestoreFactoryKeys;
                MailBoxSecureBootModeVar.Reset = 1;
            }
            
            if(RegECX == LenovoMailBoxSecureBootAuditMode)
            {
                MailBoxSecureBootModeVar.SecureBootModeAction = LenovoEnterAuditMode;
            }
            
            break;
    }
    
    if(MailBoxSecureBootModeVar.SecureBootModeAction == InvalidSecureBootModeAction)
    {
        Status = EFI_ACCESS_DENIED;
        LEM_DEBUG (( DEBUG_INFO, "  Invalid operation \n"));
        goto exit;
    }
    
    Size = sizeof(LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR);
    Status = pRS->SetVariable (LenovoMailBoxSecureBootModeVarName,
                      &gLenovoGlobalSmiFlashSaveVarGuid, VARATTRIBUTES_NV_BS_RS, Size, &MailBoxSecureBootModeVar);
    LEM_DEBUG (( DEBUG_INFO, "  Set LenovoMailBoxSecureBootModeVar %r \n",Status));
    
exit:
    if(Status == EFI_INVALID_PARAMETER) pOemSwSmiCpuState->RegEAX |= BIT2;    //EAX - bit2  = 1 if the smi input argument is invalid
    if(Status == EFI_ACCESS_DENIED)  pOemSwSmiCpuState->RegEAX |= BIT4;    //EAX - bit4  = 1 if the operation is invalid
#endif  // #if defined SECURE_BOOT_MODULE_REVISION && SECURE_BOOT_MODULE_REVISION >= 20
#endif  // #if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    
    return Status;
}
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
/**
    Procedure:   ChangeBlockSIDAuthenticationitem
    Description: This SMI is used to change item Block SID Authentication,The changes should 
    be always taken effort which is NOT the same as setup just one time .

    Input: 
        AH       = 00h
        BL        = 26h
        ECX     = Disable Block SID
                  Enable Block SID
        EDI      =     32-bit physical address of the hashed Supervisor password buffer 
        whose size is 32 bytes. If no password is set, this buffer should be filled with 0. 
        If only Power-On password is set, the Power-On password is equal to the Supervisor password.
        
    Output: 
        EAX bit 31 = 1 if SMI unsupported
        EAX bit 30 = 1 if SMI failed
        EAX bit 3 = 1 if the variable cannot be found.
        EAX bit 2 = 1 if the smi input argument is invalid
        EAX bit 1 = 1 if the password retry count exceed
        EAX bit 0 = 1 if the input password is not correct.
    Note: The item is only changeable in custom SVP mode.
  

            
**/
EFI_STATUS
ChangeBlockSIDAuthenticationitem(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              RegECX = pOemSwSmiCpuState->RegECX;
    SETUP_DATA          SetupDataBuffer;
    UINTN               SetupVariableSize = sizeof(SETUP_DATA);
    UINT32              SetupVariableAttributes;
    EFI_GUID            gSetupVariableGuid = SETUP_GUID;
    
    Status = pRS->GetVariable ( L"Setup",
                                &gSetupVariableGuid,
                                &SetupVariableAttributes,
                                &SetupVariableSize,
                                &SetupDataBuffer);
    if (EFI_ERROR(Status)) goto exit;
    
    if (RegECX != 0 && RegECX != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;     
    }
    
    //ECX          =    0 - Enabled
    //                  1 - Disabled
    switch (RegECX)
    {
        case 0:
            SetupDataBuffer.BlockSidSetup = 1;
            break;
            
        case 1:
            SetupDataBuffer.BlockSidSetup = 0;
            break;
            
        default:
            break;
    }
    Status = pRS->SetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  SetupVariableAttributes,
                  SetupVariableSize,
                  &SetupDataBuffer);
    
    exit:
         if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);

    return Status;
}


/**
    Procedure:   ChangeSecureCorePCLevel3item
    Description: This SMI is used to change item Secure Core PC Level3
    Input: 
        AH      = 00h
        BL      = 27h
        ECX     = Disable MS L3
                  Enable MS L3
        EDI     = 32-bit physical address of the hashed Supervisor password buffer whose size is 32 bytes. 
                  If no password is set, this buffer should be filled with 0. If only Power-On password 
                  is set, the Power-On password is equal to the Supervisor password.
    
    Output: 
        EAX bit 31 = 1 if SMI unsupported
        EAX bit 30 = 1 if SMI failed
        EAX bit 3 = 1 if the variable cannot be found.
        EAX bit 2 = 1 if the smi input argument is invalid
        EAX bit 1 = 1 if the password retry count exceed
        EAX bit 0 = 1 if the input password is not correct.
    Note: The item is only changeable in custom SVP mode.
      

            
**/
EFI_STATUS
ChangeSecureCorePCLevel3item(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              RegECX = pOemSwSmiCpuState->RegECX;
    SETUP_DATA          SetupDataBuffer;
    UINTN               SetupVariableSize = sizeof(SETUP_DATA);
    UINT32              SetupVariableAttributes;
    EFI_GUID            gSetupVariableGuid = SETUP_GUID;
    
    UINT32   attr;
    UINTN    VariableSize = sizeof(CPU_SETUP);
    CPU_SETUP CpuSetup;
    UINT8                   TxtStatus;
    UINT8                   NewTxtStatus;    

    Status = pRS->GetVariable ( L"Setup",
                                &gSetupVariableGuid,
                                &SetupVariableAttributes,
                                &SetupVariableSize,
                                &SetupDataBuffer);
    Status = pRS->GetVariable(L"CpuSetup",&gCpuSetupVariableGuid, &attr, &VariableSize, &CpuSetup);
    

    if (EFI_ERROR(Status)) goto exit;
    
    if (RegECX != 0 && RegECX != 1) {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;     
    }
    
    if (SetupDataBuffer.TpmHWPresent == 2)
    {
        Status = EFI_INVALID_PARAMETER;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;             
    }
    IoWrite8 (0x70,FIT_TYPE_A_CMOS_OFFSET);
    NewTxtStatus = TxtStatus = IoRead8 (0x71);
    
    //ECX          =    1 - Enabled
    //                  0 - Disabled
    switch (RegECX)
    {
        case 0:
            SetupDataBuffer.SecureCorePCLevelThr = 0;
            SetupDataBuffer.TxtRestFlag = 1;
            CpuSetup.Txt = 0;
            CpuSetup.DebugInterfaceEnable = 2;
            NewTxtStatus &= ~BIT4;
            break;
            
        case 1:
            SetupDataBuffer.SecureCorePCLevelThr = 1;
            SetupDataBuffer.TxtRestFlag = 1;
            CpuSetup.Txt = 1;
            CpuSetup.DebugInterfaceEnable = 0;
            NewTxtStatus |=  BIT4;
            break;
            
         default:
            break;
    }
    
    if (NewTxtStatus != TxtStatus) {
      IoWrite8 (0x70,FIT_TYPE_A_CMOS_OFFSET);
      IoWrite8 (0x71,NewTxtStatus);
    }
    
    Status = pRS->SetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  SetupVariableAttributes,
                  SetupVariableSize,
                  &SetupDataBuffer);
    Status = pRS->SetVariable (
            L"CpuSetup",
            &gCpuSetupVariableGuid,
            attr,
            VariableSize,
            &CpuSetup);
    
    
    exit:
         if (EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
         
    return Status;
}
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++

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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
