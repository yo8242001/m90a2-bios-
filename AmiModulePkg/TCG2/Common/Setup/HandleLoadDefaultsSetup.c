//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093            **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
// $Header: /Alaska/SOURCE/Modules/TCG/TcgSetup/HandleLoadDefaultsSetup.c 1     11/22/11 6:41p Fredericko $
//
// $Revision: 1 $
//
// $Date: 11/22/11 6:41p $
//**********************************************************************
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: TPMPwd.c
//
// Description:
// Contains functions that handle TPM authentication
//
//<AMI_FHDR_END>
//*************************************************************************

#include "Token.h"
#include <Efi.h>
#include <Protocol/SimpleTextIn.h>
#include <Setup.h>
#include <Library/HiiLib.h>
#include "AmiTsePkg/Core/em/AMITSE/Inc/variable.h"
#include <Protocol/TcgPlatformSetupPolicy.h>
#if defined(TCG_AMI_MODULE_PKG_VERSION) && (TCG_AMI_MODULE_PKG_VERSION == 1)
#include "MdePkg/Include/Protocol/NvmExpressPassthru.h"
#endif
#include <Library/DebugLib.h>
#include <AmiTcg/TCGMisc.h>
#include <Guid/AmiTcgGuidIncludes.h>
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
#include <AmiLib.h>
#include <..\..\..\LenovoPkg\Include\GenericVar.h>
#endif
//LEM_TCG_MOD_End <<

#if EFI_SPECIFICATION_VERSION>0x20000 && !defined(GUID_VARIABLE_DEFINITION)
#include "Include/UefiHii.h"
#include "Protocol/HiiDatabase.h"
#include "Protocol/HiiString.h"
#else
#include "Protocol/HII.h"
#endif

extern EFI_BOOT_SERVICES    *gBS;
extern EFI_SYSTEM_TABLE     *gST;
extern EFI_RUNTIME_SERVICES *gRT;

EFI_GUID TcgSetupVariableGuid  = { 0xEC87D643, 0xEBA4, 0x4BB5, { 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9 } };

SETUP_DATA  SetupData;



/**
    This function is a hook called when TSE determines
    that it has to load the boot options in the boot
    order. This function is available as ELINK.

    @param VOID

    @retval VOID

**/
VOID TcgDefaultsEnterSetupHook(VOID)
{
    UINTN   VariableSize;

    DEBUG ((DEBUG_INFO, "TcgDefaultsEnterSetupHook Enter\n"));
  
    VariableSize = sizeof(SETUP_DATA);
    gRT->GetVariable(
                  L"Setup",
                  &TcgSetupVariableGuid,
                  NULL,
                  &VariableSize,
                  &SetupData
                  );
} 



//****************************************************************************************
//<AMI_PHDR_START>
//
// Procedure: TcgUpdateDefaultsHook
//
// Description: Updates TCG status on F3
//
// Input:       VOID
//
// Output:      BOOLEAN
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//****************************************************************************************
VOID TcgUpdateDefaultsHook(VOID )
{
    EFI_STATUS  Status;
    TCG_PLATFORM_SETUP_PROTOCOL     *ProtocolInstance;
    UINTN                           AlgoVal;
    AMITCGSETUPINFOFLAGS            Info = {0};
    UINTN                           infoSize = sizeof(AMITCGSETUPINFOFLAGS);
    UINT32                          infoVariableAttributes=0;
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    TPMDefaultSettingStruct         TPMDefaultSetting = {0,0};
    UINT8                           LEMTpmDisable = 0;
//    UINT8                           dTPM = 0,fTPM =1;
    UINTN                           VarSize;
   
    VarSize = sizeof(TPMDefaultSettingStruct);
    Status = gRT->GetVariable (
                    L"TpmDefaultSetting",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &VarSize,
                    &TPMDefaultSetting
                    );
#endif
//LEM_TCG_MOD_End <<
    Status = gRT->GetVariable( L"PCRBitmap", \
                               &gTcgInternalflagGuid, \
                               &infoVariableAttributes, \
                               &infoSize, \
                               &Info );
    if (EFI_ERROR (Status))
    {
        // Error for did not Get Variable
    }


    //for OEMS that might want to update some policy on loaddefaults
    //they need to update the policy on load defaults before this function is run
    Status = gBS->LocateProtocol (&gTcgPlatformSetupPolicyGuid,  NULL, (void **)&ProtocolInstance);
    if (EFI_ERROR (Status) || ProtocolInstance == NULL)
    {
        return;
    }

    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Tpm20Device    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.Tpm20Device );
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    if(TPMDefaultSetting.KillTPMFlag){
        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmSupport    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &LEMTpmDisable );
    }//If TPM has been killed,we need set TpmSupport default seeting to "0"
#else
//LEM_TCG_MOD_End <<
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmSupport    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmSupport );
//LEM_TCG_MOD_Start >>
#endif
//LEM_TCG_MOD_End <<
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
#else
//LEM_TCG_MOD_End <<
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmEnable     - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmEnable );
//LEM_TCG_MOD_Start >>
#endif
//LEM_TCG_MOD_End <<
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmAuthenticate - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmAuthenticate );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmOperation    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmOperation );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmHrdW         - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmHardware );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmEnaDisable   - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmEnaDisable );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmActDeact     - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmActDeact );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmOwnedUnowned - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmOwnedUnowned  );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TcgSupportEnabled - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TcgSupportEnabled );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TcmSupportEnabled - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TcmSupportEnabled );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmError          - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmError );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SuppressTcg  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.DisallowTpm );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.InterfaceSel - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.InterfaceSel );

    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x01 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha1  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha256
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x02 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha256  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha384
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x04 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha384  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha512
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x08 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha512  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // SM3
    AlgoVal = (UINTN)( (ProtocolInstance->ConfigFlags.PcrBanks & 0x10) ? 1 : 0 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SM3  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );

    // Sha1Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x01) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha1Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha256Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x02) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha256Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha384Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x04) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha384Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha512Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x08) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha512Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // SM3Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x10) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SM3Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
	
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmHWPresent    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &TPMDefaultSetting.DefaultTpmHWPresent);
//    if(TPMDefaultSetting.DefaultTpmHWPresent == 1 || TPMDefaultSetting.DefaultTpmHWPresent == 3){
//        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmDeviceSelection    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &dTPM);
//    }
//    if(TPMDefaultSetting.DefaultTpmHWPresent == 2){
//        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmDeviceSelection    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &fTPM);
//    }
#endif
//LEM_TCG_MOD_End <<

}

// Help Support MfgMode or Default Mode since gRT->GetVariable(L"Setup") will be always default value.
// This will cause the BIOS Setup show wrong message.
VOID TcgSetupDataSync( VOID )
{
    EFI_STATUS  Status;
    TCG_PLATFORM_SETUP_PROTOCOL     *ProtocolInstance;
    UINTN                           AlgoVal;

    AMITCGSETUPINFOFLAGS            Info = {0};
    UINTN                           infoSize = sizeof(AMITCGSETUPINFOFLAGS);
    UINT32                          infoVariableAttributes=0;
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    TPMDefaultSettingStruct         TPMDefaultSetting = {0,0};
    UINT8                           LEMTpmDisable = 0;
//    UINT8                           dTPM = 0,fTPM =1;
    UINTN                           VarSize;
   
    VarSize = sizeof(TPMDefaultSettingStruct);
    Status = gRT->GetVariable (
                    L"TpmDefaultSetting",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &VarSize,
                    &TPMDefaultSetting
                    );
#endif
//LEM_TCG_MOD_End <<

    Status = gRT->GetVariable( L"PCRBitmap", \
                               &gTcgInternalflagGuid, \
                               &infoVariableAttributes, \
                               &infoSize, \
                               &Info );
    if (EFI_ERROR (Status))
    {
        // Error for did not Get Variable
    }


    //for OEMS that might want to update some policy on loaddefaults
    //they need to update the policy on load defaults before this function is run
    Status = gBS->LocateProtocol (&gTcgPlatformSetupPolicyGuid,  NULL, (void **)&ProtocolInstance);
    if (EFI_ERROR (Status) || ProtocolInstance == NULL)
    {
        return;
    }

    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Tpm20Device    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.Tpm20Device );
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    if(TPMDefaultSetting.KillTPMFlag){
        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmSupport    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &LEMTpmDisable );
    }//If TPM has been killed,we need set TpmSupport default seeting to "0"
#else
//LEM_TCG_MOD_End <<
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmSupport    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmSupport );
//LEM_TCG_MOD_Start >>
#endif
//LEM_TCG_MOD_End <<
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
#else
//LEM_TCG_MOD_End <<
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmEnable     - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmEnable );
//LEM_TCG_MOD_Start >>
#endif
//LEM_TCG_MOD_End <<

    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmAuthenticate - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmAuthenticate );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmOperation    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmOperation );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmHrdW         - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmHardware );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmEnaDisable   - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmEnaDisable );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmActDeact     - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmActDeact );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmOwnedUnowned - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmOwnedUnowned  );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TcgSupportEnabled - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TcgSupportEnabled );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TcmSupportEnabled - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TcmSupportEnabled );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmError          - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.TpmError );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SuppressTcg  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.DisallowTpm );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.InterfaceSel - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &ProtocolInstance->ConfigFlags.InterfaceSel );

    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x01 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha1  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha256
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x02 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha256  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha384
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x04 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha384  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha512
    AlgoVal = (UINTN)( ProtocolInstance->ConfigFlags.PcrBanks & 0x08 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha512  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // SM3
    AlgoVal = (UINTN)( (ProtocolInstance->ConfigFlags.PcrBanks & 0x10) ? 1 : 0 );
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SM3  - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );

    // Sha1Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x01) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha1Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha256Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x02) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha256Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha384Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x04) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha384Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // Sha512Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x08) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.Sha512Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
    // SM3Supported
    AlgoVal = (Info.SupportedPcrBitMap & 0x10) ? 1 : 0;
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.SM3Supported - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &AlgoVal );
//LEM_TCG_MOD_Start >>
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmHWPresent    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &TPMDefaultSetting.DefaultTpmHWPresent);
//    if(TPMDefaultSetting.DefaultTpmHWPresent == 1 || TPMDefaultSetting.DefaultTpmHWPresent == 3){
//        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmDeviceSelection    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &dTPM);
//    }
//    if(TPMDefaultSetting.DefaultTpmHWPresent == 2){
//        Status = VarSetValue(0, (UINT32)(((UINTN)&SetupData.TpmDeviceSelection    - (UINTN)&SetupData)), (UINTN)sizeof(UINT8), &fTPM);
//    }
#endif
//LEM_TCG_MOD_End <<
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093            **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
