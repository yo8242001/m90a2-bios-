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
#include "AmiSetupVariable.h" //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 
#include <NetworkSetup.h> //575215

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
#include "Protocol\LEMPostFlagProtocol.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_RUNTIME_SERVICES     *pRS;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
SetupItemLinkageProtocolMainEntry(
  IN UINT8  WhichLinkage,
  IN UINT8  Value8
);

EFI_STATUS DeviceGuard_Linkage_Tse_Hook(
  IN UINT8  Value8
);

EFI_STATUS CredentialGuard_Linkage_Tse_Hook(
  IN UINT8  Value8
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#ifdef TSE_FOR_APTIO_4_50
extern BOOLEAN gBrowserCallbackEnabled;
#else
BOOLEAN gBrowserCallbackEnabled = FALSE;
#endif //#ifndef TSE_FOR_APTIO_4_50

SETUP_DATA                  *SetupDataBfF9 = NULL;  //SetupData Before F9

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
PCH_SETUP                   *PchSetupDataBfF9 = NULL; 
ME_SETUP                    *gMeSetupBfF9 = NULL; 
AMI_WRAPPER_SETUP           *gAmiWrapperSetupBfF9 = NULL;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

CPU_SETUP                   *gCpuSetupBfF9 = NULL; 		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +

#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
SECURE_BOOT_SETUP_VAR       *SecureBootSetupDataBfF9 = NULL;    //SecureBootSetupData Before F9
#endif

#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
NETWORK_STACK               *NetworkStackDataBfF9 = NULL;   //NetworkStackData Before F9
#endif

static EFI_GUID EfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    BeforeTSELoadSetupDefaults
        HOOK Before LoadSetupDefaults
        
    @param VOID *defaults,
    @param UINTN data 
    
    @retval VOID
    
**/
VOID
BeforeTSELoadSetupDefaults(
        VOID *defaults,
        UINTN data 
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    UINT32                      SetupAttributes = 0;
    EFI_GUID                    SetupGuid = SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    UINTN                       PchSetupVarSize = sizeof(PCH_SETUP);
    UINT32                      PchSetupAttributes = 0;
    EFI_GUID                    PchSetupGuid = PCH_SETUP_GUID;
    EFI_GUID                    MeSetupGuid = ME_SETUP_GUID;
    UINTN                       MeSetupSize = sizeof(ME_SETUP) ;
    UINT32                      MeSetupAttributes = 0;    
//    AMI_WRAPPER_SETUP           AmiWrapperSetup;
    EFI_GUID                    AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
    UINTN                       AmiWrapperSetupSize = sizeof(AMI_WRAPPER_SETUP);
//    UINT32                      AmiWrapperSetupAttr = 0;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    EFI_GUID                    CpuSetupGuid = CPU_SETUP_GUID;
    UINTN                       CpuSetupSize = sizeof(CPU_SETUP) ;
    UINT32                      CpuSetupAttributes = 0;    
    //EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++	
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    UINTN                       SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    UINT32                      SecureBootAttributes = 0;
    EFI_GUID                    SecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    UINTN                       NetworkStackVarSize = sizeof(NETWORK_STACK);
    UINT32                      NetworkStackAttributes = 0;
    EFI_GUID                    NetworkStackGuid = NETWORK_STACK_GUID;
#endif
    
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] BeforeTSELoadSetupDefaults org gBrowserCallbackEnabled = %x \n",tmpBrowserCallbackEnabled));
    
    gBrowserCallbackEnabled = TRUE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  BeforeTSELoadSetupDefaults \n"));
    
    //Get
    if(SetupDataBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupDataBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool Setup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupDataBfF9, &SetupGuid, L"Setup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData Setup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    if(PchSetupDataBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, PchSetupVarSize, &PchSetupDataBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool Setup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }

    Status = HiiLibGetBrowserData(&PchSetupVarSize, PchSetupDataBfF9, &PchSetupGuid, L"PchSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData PchSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    if(gMeSetupBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData,MeSetupSize, &gMeSetupBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool MeSetup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    
    Status = HiiLibGetBrowserData(&MeSetupSize, gMeSetupBfF9, &MeSetupGuid, L"MeSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData MeSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
 
    if(gAmiWrapperSetupBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, AmiWrapperSetupSize, &gAmiWrapperSetupBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool MeSetup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    
    Status = HiiLibGetBrowserData(&AmiWrapperSetupSize, gAmiWrapperSetupBfF9, &AmiWrapperSetupGuid, L"AmiWrapperSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData MeSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear.  <<
    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    if(gCpuSetupBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData,CpuSetupSize, &gCpuSetupBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool MeSetup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    
    Status = HiiLibGetBrowserData(&CpuSetupSize, gCpuSetupBfF9, &CpuSetupGuid, L"CpuSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData MeSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if(SecureBootSetupDataBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, SecureBootVarSize, &SecureBootSetupDataBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool SecureBootSetup = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    Status = HiiLibGetBrowserData(&SecureBootVarSize, SecureBootSetupDataBfF9, &SecureBootGuid, L"SecureBootSetup");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData SecureBootSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if(NetworkStackDataBfF9 == NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, NetworkStackVarSize, &NetworkStackDataBfF9);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool NetworkStackVar = %r \n",Status));
        if(EFI_ERROR(Status)) goto Exit;
    }
    Status = HiiLibGetBrowserData(&NetworkStackVarSize, NetworkStackDataBfF9, &NetworkStackGuid, L"NetworkStackVar");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData NetworkStackVar = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  OsOptimize = %x; LEMDeviceGuard = %x \n",
            SetupDataBfF9->OsOptimize,
            SetupDataBfF9->LEMDeviceGuard));

#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    LEM_DEBUG (( DEBUG_VERBOSE, "  CsmSupport = %x \n",
            SetupDataBfF9->CsmSupport));
#endif
    
Exit:
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    
    return;
}

/**
    LoadDefaultKeepLEMSpecialItems
        HOOK After LoadSetupDefaults
        
    @param VOID *defaults,
    @param UINTN data 
    
    @retval VOID
    
**/
VOID
LoadDefaultKeepLEMSpecialItems()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    UINTN                       BufferSize = 0;
    
    SETUP_DATA                  *SetupData = NULL;
    UINTN                       SetupVarSize = sizeof(SETUP_DATA);
    UINT32                      SetupAttributes = 0;
    EFI_GUID                    SetupGuid = SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    PCH_SETUP                  *PchSetupData = NULL;
    UINTN                       PchSetupVarSize = sizeof(PCH_SETUP);
    UINT32                      PchSetupAttributes = 0;
    EFI_GUID                    PchSetupGuid = PCH_SETUP_GUID;
    
    ME_SETUP                    *MeSetup = NULL; 
    UINTN                       MeSetupSize = sizeof(ME_SETUP) ;
    EFI_GUID                    MeSetupGuid = ME_SETUP_GUID;
    
    AMI_WRAPPER_SETUP           *AmiWrapperSetup = NULL;
    EFI_GUID                    AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
    UINTN                       AmiWrapperSetupSize = sizeof(AMI_WRAPPER_SETUP);
//    UINT32                      AmiWrapperSetupAttr = 0;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<   
    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    CPU_SETUP                   *CpuSetup = NULL; 
    UINTN                       CpuSetupSize = sizeof(CPU_SETUP) ;
    EFI_GUID                    CpuSetupGuid = CPU_SETUP_GUID;    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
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

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
#if defined LEM_NetworkSetup_Support && LEM_NetworkSetup_Support == 1
    POST_STATIC_SETUP           StaticSetup ;
    UINTN                       PostStaticSetupDataVariableSize = sizeof(POST_STATIC_SETUP);
    EFI_GUID                    PostStaticSetupGuid = POST_STATIC_SETUP_GUID ;
#endif
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
    
    LNV_ANY_PASSWORD_PRESENT    LnvAnyPswPresent;
    
    
    BOOLEAN     tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LoadDefaultKeepLEMSpecialItems \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "  LoadDefaultKeepLEMSpecialItems org gBrowserCallbackEnabled = %x \n",tmpBrowserCallbackEnabled));
    
    gBrowserCallbackEnabled = TRUE;
    
    if((SetupDataBfF9 == NULL) || (SecureBootSetupDataBfF9 == NULL) || (NetworkStackDataBfF9 == NULL) || (gMeSetupBfF9 == NULL) || (gAmiWrapperSetupBfF9 == NULL) || (PchSetupDataBfF9 == NULL)) goto Exit; //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. //EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value.
    
    //AllocatePool
    Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    Status = pBS->AllocatePool(EfiBootServicesData, PchSetupVarSize, &PchSetupData);
    if(EFI_ERROR(Status)) goto Exit;
    Status = pBS->AllocatePool(EfiBootServicesData, MeSetupSize, &MeSetup);
    if(EFI_ERROR(Status)) goto Exit;
    Status = pBS->AllocatePool(EfiBootServicesData, AmiWrapperSetupSize, &AmiWrapperSetup);
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    Status = pBS->AllocatePool(EfiBootServicesData, CpuSetupSize, &CpuSetup);
    if(EFI_ERROR(Status)) goto Exit;
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = pBS->AllocatePool(EfiBootServicesData, SecureBootVarSize, &SecureBootSetupData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pBS->AllocatePool(EfiBootServicesData, NetworkStackVarSize, &NetworkStackData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
    //Get
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupData, &SetupGuid, L"Setup" );
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    Status = HiiLibGetBrowserData(&PchSetupVarSize, PchSetupData, &PchSetupGuid, L"PchSetup" );
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&SetupVarSize, MeSetup, &MeSetupGuid, L"MeSetup" );
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&AmiWrapperSetupSize, AmiWrapperSetup, &AmiWrapperSetupGuid, L"AmiWrapperSetup" );
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    Status = HiiLibGetBrowserData(&CpuSetupSize, CpuSetup, &CpuSetupGuid, L"CpuSetup" );
    if(EFI_ERROR(Status)) goto Exit;
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++

    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = HiiLibGetBrowserData(&SecureBootVarSize, SecureBootSetupData, &SecureBootGuid, L"SecureBootSetup");
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = HiiLibGetBrowserData(&NetworkStackVarSize, NetworkStackData, &NetworkStackGuid, L"NetworkStackVar");
    if(EFI_ERROR(Status)) goto Exit;
#endif

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
#if defined LEM_NetworkSetup_Support && LEM_NetworkSetup_Support == 1
    Status = HiiLibGetBrowserData (&PostStaticSetupDataVariableSize , &StaticSetup , &PostStaticSetupGuid , L"PostStaticSetup");
    if(EFI_ERROR(Status)) goto Exit;
#endif
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
    
    //Modify
    SetupData->Serial_Num_Style = SetupDataBfF9->Serial_Num_Style;
//LEM_D201800516_CZ_CusPSWMode Start	
    SetupData->CustomPasswordMode = SetupDataBfF9->CustomPasswordMode;
    SetupData->MaxPasswordRetry = SetupDataBfF9->MaxPasswordRetry; 
    SetupData->PasswordChangeTime = SetupDataBfF9->PasswordChangeTime; 
//LEM_D201800516_CZ_CusPSWMode End	   
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
    SetupData->NOLSwitch = SetupDataBfF9->NOLSwitch;
#endif
    
    SetupData->OsOptimize = SetupDataBfF9->OsOptimize;
    SetupData->LEMDeviceGuard = SetupDataBfF9->LEMDeviceGuard;
//    SetupData->LEMCredentialGuard = SetupDataBfF9->LEMCredentialGuard;
    
    BufferSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    Status = HiiLibGetBrowserData(&BufferSize, &LnvAnyPswPresent, &gLenovoGlobalVariableGuid, LnvAnyPasswordPresentVarName);
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibGetBrowserData LnvAnyPswPresent = %r \n",Status));
    if(!EFI_ERROR(Status))
    {
//        LEM_DEBUG (( DEBUG_VERBOSE, "  SetupData PasswordEncryptionAlgorithm = %x \n",SetupDataBfF9->PasswordEncryptionAlgorithm));
//        LEM_DEBUG (( DEBUG_VERBOSE, "  LnvAnyPswPresent PasswordEncryptionAlgorithm = %x \n",LnvAnyPswPresent.PasswordEncryptionAlgorithm));
        
        if(LnvAnyPswPresent.Present)
        {
            SetupData->PasswordEncryptionAlgorithm = SetupDataBfF9->PasswordEncryptionAlgorithm;
            //SetupData.PasswordEncryptionAlgorithm = LnvAnyPswPresent.PasswordEncryptionAlgorithm;
            LEM_DEBUG (( DEBUG_VERBOSE, "  password present, restore PasswordEncryptionAlgorithm \n"));
        }
    }
    
   //keep current power on TSE/ESA mode
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    {
        UINTN                       TseEsaSwitchVarSize = sizeof(UINT8);
        UINT8                       TseEsaSwitch = DEFAULT_SETUP_MODE_POLICY;
        
        Status = pRS->GetVariable (L"TseEsaSwitch", &SetupGuid, NULL, &TseEsaSwitchVarSize, &TseEsaSwitch);
        if(!EFI_ERROR(Status)){
            SetupData->TseEsaSwitch = TseEsaSwitch;
        }
    }
#endif
    
    SetupData->AccessSecuritySettings = SetupDataBfF9->AccessSecuritySettings;
    SetupData->AccessSMP = SetupDataBfF9->AccessSMP;
    SetupData->AllowPPResetSVP = SetupDataBfF9->AllowPPResetSVP;
    
    SetupData->SetStrongPassword = SetupDataBfF9->SetStrongPassword;
    SetupData->SetMinimumPasswordLength = SetupDataBfF9->SetMinimumPasswordLength;
    
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
    SetupData->KeyboardSelection = SetupDataBfF9->KeyboardSelection;
#endif
#endif
    
//EIP575215 >>>
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
#if defined LEM_NetworkSetup_Support && LEM_NetworkSetup_Support == 1
    //SetupData->HttpsSupport = 0;
    StaticSetup.HttpsBoot = SetupData->HttpsBoot;
#endif
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
//EIP575215 <<<

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    //Configure SATA as
    //COMMENTS 3.Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    PchSetupData->SataInterfaceMode = PchSetupDataBfF9->SataInterfaceMode;	
    
    //RST PCIe Storage -> "RST Controlled/Not RST Controlled"
    //COMMENTS 3.Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    PchSetupData->RstPcieRemapEnabled[20] = PchSetupDataBfF9->RstPcieRemapEnabled[20];
    
    //Windows Modern Standby
    //COMMENTS 3. The current value of Windows Modern Standby should be not change when F9 load default.
    //NEED OEM+ODM Porting
    SetupData->LowPowerS0Idle = SetupDataBfF9->LowPowerS0Idle;
    SetupData->TpmHWPresent = SetupDataBfF9->TpmHWPresent;
    //TCG Security Device
    //COMMENTS 1. Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. >>
    PchSetupData->PchPcieClockUsageOverride[0] = PchSetupDataBfF9->PchPcieClockUsageOverride[0];
    PchSetupData->PchPcieClockUsageOverride[1] = PchSetupDataBfF9->PchPcieClockUsageOverride[1];
    PchSetupData->PchPcieClockUsageOverride[2] = PchSetupDataBfF9->PchPcieClockUsageOverride[2];
    PchSetupData->PchPcieClockUsageOverride[3] = PchSetupDataBfF9->PchPcieClockUsageOverride[3];
    PchSetupData->PchPcieClockUsageOverride[5] = PchSetupDataBfF9->PchPcieClockUsageOverride[5];
    PchSetupData->PchPcieClockUsageOverride[8] = PchSetupDataBfF9->PchPcieClockUsageOverride[8];
    PchSetupData->PchPcieClockUsageOverride[9] = PchSetupDataBfF9->PchPcieClockUsageOverride[9];
    PchSetupData->PchPcieClockUsageOverride[10] = PchSetupDataBfF9->PchPcieClockUsageOverride[10];
    PchSetupData->PchPcieClockUsageOverride[11] = PchSetupDataBfF9->PchPcieClockUsageOverride[11];
    PchSetupData->PchPcieClockUsageOverride[12] = PchSetupDataBfF9->PchPcieClockUsageOverride[12];
    PchSetupData->PchPcieClockUsageOverride[13] = PchSetupDataBfF9->PchPcieClockUsageOverride[13];
    PchSetupData->PchPcieClockUsageOverride[14] = PchSetupDataBfF9->PchPcieClockUsageOverride[14];
    PchSetupData->PchPcieClockUsageOverride[15] = PchSetupDataBfF9->PchPcieClockUsageOverride[15];
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. <<    
    
    AmiWrapperSetup->TpmDeviceSelection = gAmiWrapperSetupBfF9->TpmDeviceSelection;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    CpuSetup->Txt = gCpuSetupBfF9->Txt;		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
    
    SetupData->EnableDptf = 1;		//EIP594789 [USI][Lenovo-AIO][M90a-2] After F9 Key load default, BIOS Item "Intel DPTF Support" is disabled.
    
//Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
//Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
//2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start
    
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    if(SetupDataBfF9->LEMDeviceGuard)//Enabled
    {
        SetupData->OsOptimize = 1;
    }
    else//Disabled
    {
        
    }
#endif  //#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    
    if(SetupDataBfF9->OsOptimize)//Enabled
    {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        SetupData->CsmSupport = 0;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        SecureBootSetupData->SecureBootSupport = 1;
        SecureBootSetupData->DefaultKeyProvision = SecureBootSetupDataBfF9->DefaultKeyProvision;
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
//        NetworkStackData->Enable = 1;
//        NetworkStackData->Ipv4Pxe = 1;
//        NetworkStackData->Ipv6Pxe = 1;
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        SetupData->BootOptionFilter = 2;//Boot Mode = UEFI
#endif
        
        //SetupData->STARTUP_OPTKEYDISP = 0;//Option Keys Display = Disabled
        //Spec Update: Lenovo BIOS Setup Layout Multi-Language V3.3_20191012.xlsx 
    }
    else//Disabled
    {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        SetupData->CsmSupport = 1;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        SecureBootSetupData->SecureBootSupport = 0;
        SecureBootSetupData->DefaultKeyProvision = SecureBootSetupDataBfF9->DefaultKeyProvision;
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        
        //F9 behavior: 
        //Keep as the current  setting when OS Optimized Defaults is disabeld.
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
//        NetworkStackData->Enable = NetworkStackDataBfF9->Enable;
//        NetworkStackData->Ipv4Pxe = NetworkStackDataBfF9->Ipv4Pxe;
//        NetworkStackData->Ipv6Pxe = NetworkStackDataBfF9->Ipv6Pxe;
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        SetupData->BootOptionFilter = 0;  //Boot Mode = Auto
#endif
        SetupData->LNVBootPriority = 0; // Boot Priority = UEFI First
        //SetupData->STARTUP_OPTKEYDISP = 1;//Option Keys Display = Enabled
    }

//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
    
    //Set
    Status = HiiLibSetBrowserData(SetupVarSize, SetupData, &SetupGuid, L"Setup");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData Setup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = HiiLibSetBrowserData(PchSetupVarSize, PchSetupData, &PchSetupGuid, L"PchSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData PchSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibSetBrowserData(MeSetupSize, MeSetup, &MeSetupGuid, L"MeSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData MeSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
    Status = HiiLibSetBrowserData(AmiWrapperSetupSize, AmiWrapperSetup, &AmiWrapperSetupGuid, L"AmiWrapperSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData AmiWrapperSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    Status = HiiLibSetBrowserData(CpuSetupSize, CpuSetup, &CpuSetupGuid, L"CpuSetup" );
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData CpuSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = HiiLibSetBrowserData(SecureBootVarSize, SecureBootSetupData, &SecureBootGuid, L"SecureBootSetup");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData SecureBootSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = HiiLibSetBrowserData(NetworkStackVarSize, NetworkStackData, &NetworkStackGuid, L"NetworkStackVar");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData NetworkStackVar = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
#if defined LEM_NetworkSetup_Support && LEM_NetworkSetup_Support == 1
    Status = HiiLibSetBrowserData (PostStaticSetupDataVariableSize, &StaticSetup, &PostStaticSetupGuid, L"PostStaticSetup");
    if(EFI_ERROR(Status)) goto Exit;
#endif
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
    
Exit:
    //FreePool
    if(SetupData)
        pBS->FreePool(SetupData);
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if(SecureBootSetupData)
        pBS->FreePool(SecureBootSetupData);
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if(NetworkStackData)
        pBS->FreePool(NetworkStackData);
#endif
    
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;
    return;
}

/**
    SyncSecureBootSetupValue
        
    @param SECURE_BOOT_SETUP_VAR     *SecureBootSetupData,
    @param UINT8 Setting
    
    @retval VOID
    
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
    
    @retval VOID
    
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
    SetupItemLinkageProtocolMainEntry
        
    @param UINT8  WhichLinkage,
    @param UINT8  Value8
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupItemLinkageProtocolMainEntry(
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
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetupItemLinkageProtocolMainEntry \n"));
    
    //AllocatePool
    Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = pBS->AllocatePool(EfiBootServicesData, SecureBootVarSize, &SecureBootSetupData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pBS->AllocatePool(EfiBootServicesData, NetworkStackVarSize, &NetworkStackData); 
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
    //Get
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupData, &SetupGuid, L"Setup" );
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = HiiLibGetBrowserData(&SecureBootVarSize, SecureBootSetupData, &SecureBootGuid, L"SecureBootSetup");
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = HiiLibGetBrowserData(&NetworkStackVarSize, NetworkStackData, &NetworkStackGuid, L"NetworkStackVar");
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
            SyncNetworkStackVarValue(NetworkStackData, 0);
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
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->CsmSupport = 0;//Disabled
            SetupData->BootOptionFilter = 2;//UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SyncNetworkStackVarValue(NetworkStackData, 1);
        }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        break;
    
    case OS_OPTIMIZED_DEFAULTS_LINKAGE:
        SetupData->OsOptimize = Value8;
        if (SetupData->OsOptimize)//Enabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->CsmSupport = 0;//Disabled
#endif
            SyncSecureBootSetupValue(SecureBootSetupData, 1);
            //SyncNetworkStackVarValue(NetworkStackData, 1);
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            SetupData->BootOptionFilter = 2;//UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            //SetupData->STARTUP_OPTKEYDISP=0;//Option Keys Display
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
            //SetupData->STARTUP_OPTKEYDISP = 1;//Option Keys Display
        }
        break;
        
    case DEVICE_GUARD_LINKAGE:
        SetupData->LEMDeviceGuard = Value8;
        LEM_DEBUG (( DEBUG_VERBOSE, "  DEVICE_GUARD_LINKAGE LEMDeviceGuard = %x \n",SetupData->LEMDeviceGuard));
        if(SetupData->LEMDeviceGuard) SetupData->Allow3rdPartyUEFICA = 0;
        break;
        
    case CREDENTIAL_GUARD_LINKAGE:
        SetupData->LEMCredentialGuard = Value8;
        break;
        
    case COMPUTRACE_ACTION_LINKAGE:
        SetupData->ComputraceAction = Value8;
        break;
        
    default:
        break;
    }
    
    //Set
    Status = HiiLibSetBrowserData(SetupVarSize, SetupData, &SetupGuid, L"Setup");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData Setup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    Status = HiiLibSetBrowserData(SecureBootVarSize, SecureBootSetupData, &SecureBootGuid, L"SecureBootSetup");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData SecureBootSetup = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = HiiLibSetBrowserData(NetworkStackVarSize, NetworkStackData, &NetworkStackGuid, L"NetworkStackVar");
    LEM_DEBUG (( DEBUG_VERBOSE, "  HiiLibSetBrowserData NetworkStackVar = %r \n",Status));
    if(EFI_ERROR(Status)) goto Exit;
#endif
    
Exit:
    //FreePool
    if(SetupData)
        pBS->FreePool(SetupData);
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if(SecureBootSetupData)
        pBS->FreePool(SecureBootSetupData);
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if(NetworkStackData)
        pBS->FreePool(NetworkStackData);
#endif
    
    
    //OEM HOOK
    switch(WhichLinkage){
    case DEVICE_GUARD_LINKAGE:
        if (Value8)//Enabled
        {
            SetupItemLinkageProtocolMainEntry(OS_OPTIMIZED_DEFAULTS_LINKAGE, Value8);
        }
        DeviceGuard_Linkage_Tse_Hook(Value8);
        break;
        
    case CREDENTIAL_GUARD_LINKAGE:
        SetupItemLinkageProtocolMainEntry(DEVICE_GUARD_LINKAGE, Value8);
        CredentialGuard_Linkage_Tse_Hook(Value8);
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
    return SetupItemLinkageProtocolMainEntry(CSM_SUPPORT_LINKAGE, Value8);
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
    return SetupItemLinkageProtocolMainEntry(SECURE_BOOT_LINKAGE, Value8);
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
    return SetupItemLinkageProtocolMainEntry(OS_OPTIMIZED_DEFAULTS_LINKAGE, Value8);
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
    return SetupItemLinkageProtocolMainEntry(DEVICE_GUARD_LINKAGE, Value8);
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
    return SetupItemLinkageProtocolMainEntry(CREDENTIAL_GUARD_LINKAGE, Value8);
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
    if(Value8 != 0 && Value8 != 1 && Value8 != 2) return EFI_INVALID_PARAMETER;
    return SetupItemLinkageProtocolMainEntry(COMPUTRACE_ACTION_LINKAGE, Value8);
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
