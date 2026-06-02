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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Protocol\SmmBase.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\DevicePath.h>
#include <Library\BaseMemoryLib.h>
#include <AmiLib.h>
#include "NVRAM\NVRAM.h"
#include <Protocol\SmiFlash.h>
#include "OA2RomHoleData.h"
#include <PasswordOperPrivilege.h>
#include "WMISwSmi.h"
#include <Library\LEMNvramLib.h>
#include <Guid\OemExBootOrderGuid.h>
#include <usb\rt\usbdef.h>
#if RBM_SUPPORT_HDP
#include <LEMHddSecurity.h>
#endif
#include "LEMWakeUp.h"
#include "SetupLoadDefault.h"

#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
#include "NetworkStackSetup.h"
#endif

#include <Library\OEMEMLib.h> //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMComputraceProtocol.h>
#include <AMIVfr.h>

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg\Include\SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
#include "AmiModulePkg\SecureBoot\SecureBoot.h"
#endif
#endif
#include <BootOptions.h> //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
#include <FingerPrintVar.h>
#include <LemProductType.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library/ManufactureLib.h>
#define NEED_CHECK_SUPERVISOR
#include <Library/PasswordSmmLib.h>
#undef NEED_CHECK_SUPERVISOR
#include <Library/WmiPasswordLib.h>
#include <PwdLib.h>
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#include "..\ExBootSequence\ExBootSequenceCommon.h"
#include "..\ExBootSequence\ExBootSequenceGuid.h"
#include <Protocol/SmmSwDispatch2.h>//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. +
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
#include <Setup\MeSetup.h>
#include <AmiSetupVariable.h>
#include <SetupVariable.h>
#include <CpuSetupFeature.h>
#include <Include/SetupVariable.h>
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_STATUS  WmiSetBiosPassword();
extern EFI_STATUS  GetCheckSysPassword();
extern EFI_STATUS  CheckPAP();
extern EFI_STATUS  CheckPOP();
extern EFI_STATUS  CheckPAP_();
extern EFI_STATUS  CheckPapStatus();
extern void FreeWmiPasswordPools();
extern void WmiLoadDefaultKeepLEMSpecialItems(SETUP_DATA* CurrentSetupData,SETUP_DATA* DefaultSetupData); //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 

EFI_STATUS
CheckPAPPresentWhenMFGDoneSet(
);

BOOLEAN
CheckDeploymentMode();

extern AMITSESETUP AMITSESetupVar;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define MAX_VAR_NAME_LEN    40 //same as VARIABLE_NAME_LENGTH!!!
#define MAX_BOOT_DEVICE_NUM   40  //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
#ifndef RESET_DATETIME_SUPPORT
#define DEFAULT_YEAR 2020 //EIP577588**
#endif


BOOLEAN     LoadSetupFlag=FALSE;
BOOLEAN     LoadDefaultFlag=FALSE;
BOOLEAN     PopInSystem=FALSE;
BOOLEAN     PapInSystem=FALSE;
BOOLEAN     HdpInSystem=FALSE;
BOOLEAN     CustomPasswordMode=FALSE;

UINT8       OrgCustomPasswordMode = 0;
UINT8       OrgMaxPasswordRetry = 0;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
EFI_GUID    gPchSetupGuid               = PCH_SETUP_GUID;
EFI_GUID    gSaSetupGuid                = SA_SETUP_GUID;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
EFI_GUID    gSetupGuid = SETUP_GUID;
#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
EFI_GUID    NetworkStackGuid = NETWORK_STACK_GUID;
#endif
EFI_GUID    SecureBootGuid = SECURITY_FORM_SET_GUID;
EFI_GUID    gWmiDefaultNvDataGuid = WMI_DEFAULT_NV_DATA_GUID;
EFI_GUID    gWmiDefaultSetupDataGuid = WMI_DEFAULT_NV_DATA_GUID;
#if defined Computrace_Version && Computrace_Version == 2
EFI_GUID    CptGetStateGuid    = COMPUTRACE_GET_STATE_GUID;
EFI_GUID    ComputraceDataGuid = COMPUTRACE_DATA_GUID;
UINT32      CptGetStateAtt=0;
#endif

UINT8       BoardId = 0;

UINTN       *mWMIAddr = NULL;
//Lenovo Preload Language
WMI_PreloadLanguage         *ACPIWMIR = NULL;
ACPI_WMI_OperationRegion    *ACPIWMIO = NULL;

USB_SUPPORT_SETUP       gUsbSupportSetup;
SETUP_DATA              SetupData, SetupDefault;
RTC_WAKE_DATA           RtcWakeData;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
SA_SETUP                SaSetup;
CPU_SETUP               CpuSetup;
ME_SETUP                MeSetup;
PCH_SETUP               PchSetup;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
#if defined Computrace_Version && Computrace_Version == 2
COMPUTRACE_GET_STATE    CptGetState;
COMPUTRACE_DATA         ComputraceData;
#endif
//UINT32                  SetupAttr = 0,RtcWakeAttr = 0,UsbSupportAttr = 0,NetworkStackAttr = 0,SecureBootStackAttr = 0;
SECURE_BOOT_SETUP_VAR   SecureBootSetupData;
NETWORK_STACK           mNetworkStackData;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
ME_SETUP_STORAGE        MeSetupStorage;
UINT32                  SaSetupAttr        = 0;
UINT32                  MeSetupAttr        = 0;
UINT32                  PchSetupAttr       = 0;
UINT32                  CpuSetupAttr       = 0;
UINT32                  SetupAttr          = 0;
UINT32                  RtcWakeAttr        = 0;
UINT32                  UsbSupportAttr     = 0;
UINT32                  NetworkStackAttr   = 0;
UINT32                  MeSetupStorageAttr = 0;
UINT32                  SecureBootStackAttr = 0;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
AMI_WRAPPER_SETUP       AmiWrapperSetup;
EFI_GUID                AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
UINTN                   AmiWrapperSetupSize = sizeof(AMI_WRAPPER_SETUP);
UINT32                  AmiWrapperSetupAttr = 0;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
UINTN                   CpuSetupSize = sizeof(CPU_SETUP);
//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++

#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
TpmSwitchCommandVariableSturct TPMWMIVar = {FALSE,0,0,0,0};
BOOLEAN                     NeedSwitchTPMChipFlag = FALSE;
#endif
UINT8                   LEMDeviceGuardSupported = 0;
FINGER_PRINT_VAR        LEMFingerPrintVar;
DUST_FILTER_ALERT_SUPPORTED DustFilterAlertSupportVar;
LEM_PRODUCT_TYPE        LEMProductType;
#if defined(Computrace_SUPPORT) && Computrace_SUPPORT == 1
COMPUTRACE_STATE        CptVar;
#endif
ROM_HOLE_LOGO_STYLE     RomholeLogoStruc;
UINT8                   ManufactureModeFlag = 1;
DEFAULT_UEFI_CA_PRESENT UefiCaVar;

#if RBM_SUPPORT_HDP
//STORE_ASSERTID_STATUS   StoreAssertIDFlag;
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1   
EX_BOOT_SEQUENCE_ITEM *PrimaryBootSequence = NULL;
EX_BOOT_SEQUENCE_ITEM *BackupPrimaryBootSequence = NULL;
UINT8                 *ExExcludeBootItemVar = NULL;
UINT32                ExcludeBootItemAttr = 0;
UINTN                 ExExcludeBootItemSize = 0;
#else
BOOT_ORDER_ITEM     *PrimaryBootSequence = NULL;
BOOT_ORDER_ITEM     *ErrorBootSequence = NULL;
BOOT_ORDER_ITEM     *AutoBootSequence = NULL;
BOOT_ORDER_ITEM     *ManufacturingBootSequence = NULL;
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
EFI_LENOVO_ASSETID_PROTOCOL  *gAssetIdSmmProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol = NULL;
LEM_PASSWORD_SMM_READ_PROTOCOL	*gLemPasswordSmmRead = NULL;

GLOBAL_REMOVE_IF_UNREFERENCED UINTN     gInputPsw = AMI_PASSWORD_NONE ;
GLOBAL_REMOVE_IF_UNREFERENCED BOOLEAN   gInputSmp = FALSE ;
//static EFI_STATUS StatusLoadDefault = EFI_ABORTED;

extern BOOLEAN     PapInSystemOem;
extern BOOLEAN     PopInSystemOem;
BOOLEAN     WMI_RECURSION_INVOKE = TRUE;
LEM_POSTFLAG        *LnvPostFlag = NULL;

LNV_ANY_PASSWORD_PRESENT    LnvAnyPasswordPresent;

#include "Itemfunction.h"
#include <SysMgmtPsw.h>

//PlatformSetting
SETUP_ITEM_STRUCTURE pPlatformSettingItem[] = {
    &SetupData.CustomPasswordMode,  FALSE , (ITEM_CONTROL_FUNCTION)NULL,
};

typedef struct _BATTERY_INFORMATION_STRUCT BATTERY_INFORMATION_STRUCT;
struct _BATTERY_INFORMATION_STRUCT
{
    UINT8  BAT0BatMaker;
    UINT8  BAT0HwId;
    UINT8  BAT0MfgDate;
    UINT8  BAT1BatMaker;
    UINT8  BAT1HwId;
    UINT8  BAT1MfgDate;
};
BATTERY_INFORMATION_STRUCT  BatteryInfoStruct;

typedef struct _WMI_LOAD_DEFAULT_KEEP_SPECIAL_ITEM{
//#if defined UpdateSerial_NUM_SUPPORT && UpdateSerial_NUM_SUPPORT == 1
  UINT8     Serial_Num_Style;
//#endif
  UINT8     CustomPasswordMode;
  UINT8     MaxPasswordRetry;
  UINT8     PasswordChangeTime;
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
  UINT8     NOLSwitch;
#endif
  UINT8     OsOptimize;
//#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
  UINT8     LEMDeviceGuard;
//  UINT8     LEMCredentialGuard;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//  UINT8     TpmHWPresent;
#endif
//#endif
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
//  UINT8     CsmSupport;
#endif
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
  UINT8     TseEsaSwitch;
#endif
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
  UINT8     SecureBootSupport;
  UINT8     DefaultKeyProvision;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
  UINT8     Enable;
  UINT8     Ipv4Pxe;
  UINT8     Ipv6Pxe;
#endif
  UINT8     AccessSecuritySettings;
  UINT8     AccessSMP;
  UINT8     AllowPPResetSVP;
  
  UINT8     SetStrongPassword;
  UINT8     SetMinimumPasswordLength;

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>  
  UINT8     LowPowerS0Idle;
  UINT8     TpmDeviceSelection;
  UINT8     TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
  UINT8     Txt;		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
  UINT8     PasswordEncryptionAlgorithm;
  
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
  UINT16    KeyboardSelection;
#endif
#endif
#if defined Computrace_Version && Computrace_Version == 2
  UINT8     ComputraceAction;
#endif
} WMI_LOAD_DEFAULT_KEEP_SPECIAL_ITEM;

WMI_LOAD_DEFAULT_KEEP_SPECIAL_ITEM *WmiLoadDefaultKeepSpecialItem = NULL;

SETUP_ITEM_STRUCTURE pBatteryInformation[] = {
    &BatteryInfoStruct.BAT0BatMaker,    FALSE , (ITEM_CONTROL_FUNCTION)NULL,                  // 0
    &BatteryInfoStruct.BAT0HwId,        FALSE , (ITEM_CONTROL_FUNCTION)NULL,                  // 1
    &BatteryInfoStruct.BAT0MfgDate,     FALSE , (ITEM_CONTROL_FUNCTION)NULL,                  // 2
    &BatteryInfoStruct.BAT1BatMaker,    FALSE , (ITEM_CONTROL_FUNCTION)NULL,                  // 3
    &BatteryInfoStruct.BAT1HwId,        FALSE , (ITEM_CONTROL_FUNCTION)NULL,                  // 4
    &BatteryInfoStruct.BAT1MfgDate,     FALSE , (ITEM_CONTROL_FUNCTION)NULL                   // 5
};

//NEED OEM+ODM Porting!!!
//"OEM update according to different platform."
char* BatteryInfoString[] = {
    "NeedOemOdmPorting!!!",     //"BAT0 BatMaker"
    "NeedOemOdmPorting!!!",     //"BAT0 HwId"
    "NeedOemOdmPorting!!!",     //"BAT0 MfgDate"
    "NeedOemOdmPorting!!!",     //"BAT1 BatMaker"
    "NeedOemOdmPorting!!!",     //"BAT1 HwId"
    "NeedOemOdmPorting!!!"      //"BAT1 MfgDate"
};

CHAR8* LemBootSequenceTitle[] = {
    "Primary Boot Sequence,",
    "Error Boot Sequence,",
    "Automatic Boot Sequence,",
    "Manufacturing Boot Sequence,"
};
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
EFI_STATUS
InitializeMeSetupStorage (VOID)
{
    UINTN       VarSize = 0;
    EFI_STATUS  Status = EFI_SUCCESS;

    VarSize = sizeof(ME_SETUP_STORAGE);
    Status = pRS->GetVariable( L"MeSetupStorage", 
                               &gMeSetupVariableGuid, 
                               &MeSetupStorageAttr, 
                               &VarSize, 
                               &MeSetupStorage);
    return Status ;
}

EFI_STATUS
InitializePchSetupStorage (VOID)
{
    UINTN       PchSetupSize = 0;
    EFI_STATUS  Status = EFI_SUCCESS;
    
    PchSetupSize = sizeof(PCH_SETUP) ;
    Status = pRS->GetVariable( L"PchSetup", 
                               &gPchSetupGuid, 
                               &PchSetupAttr, 
                               &PchSetupSize, 
                               &PchSetup);
    return Status ;
}

EFI_STATUS
InitializeSaSetupStorage (VOID)
{
    UINTN       SaSetupVarSize = 0;
    EFI_STATUS  Status = EFI_SUCCESS;
    
    SaSetupVarSize = sizeof(SA_SETUP);
    Status = pRS->GetVariable( L"SaSetup", 
                               &gSaSetupGuid, 
                               &SaSetupAttr, 
                               &SaSetupVarSize, 
                               &SaSetup);
    return Status ;
}

EFI_STATUS
InitializeCpuSetup (VOID)
{
    UINTN       CpuSetupSize = 0;
    EFI_STATUS  Status = EFI_SUCCESS;
    
    CpuSetupSize = sizeof(CPU_SETUP);
    Status = pRS->GetVariable( L"CpuSetup",
                               &gCpuSetupVariableGuid, 
                               &CpuSetupAttr, 
                               &CpuSetupSize, 
                               &CpuSetup);
    return Status ;
}

EFI_STATUS
InitializeMeSetup(VOID)
{
    UINTN       VarSize = 0;
    EFI_STATUS  Status = EFI_SUCCESS;
    
    VarSize = sizeof(ME_SETUP);
    Status = pRS->GetVariable( L"MeSetup",
                               &gMeSetupVariableGuid, 
                               &MeSetupAttr, 
                               &VarSize, 
                               &MeSetup);
    return Status ;
} 
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++

//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
EFI_STATUS
InitializeAmiWrapperSetup(VOID)
{
    return pRS->GetVariable(   L"AmiWrapperSetup",
                               &AmiWrapperSetupGuid, 
                               &AmiWrapperSetupAttr, 
                               &AmiWrapperSetupSize, 
                               &AmiWrapperSetup);        
}
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++

/**
    Procedure:   WmiTPMSwitch
    Description: This function will switch tpm chip.
    
    @param 
    
    @retval EFI_STATUS
**/
EFI_STATUS  WmiTPMSwitch()
{   
    EFI_STATUS                  Status = EFI_SUCCESS;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    
    Status = CheckPAPPresentWhenMFGDoneSet();
    Status = ChangeGroupSets(SecurityGroup1) ? EFI_SUCCESS : EFI_NOT_READY ;
    if(EFI_ERROR(Status)){
        ACPIWMIO->ERR=0xff;
        ACPIWMIO->PAR0=WmiMFGDoneAndPasswordChkFailed;
        return EFI_NOT_READY;
    }
    
    if(SetupData.TpmHWPresent != 1 && SetupData.TpmHWPresent != 2 && SetupData.TpmHWPresent != 3){
        ACPIWMIO->ERR = 0xff; 
        ACPIWMIO->PAR0 = WmiNotSupported;
        return EFI_UNSUPPORTED;
    }
    
    switch (ACPIWMIO->TPTY)
    {
        case 1://dTPM1.2
            if(SetupData.TpmHWPresent == 1){
                Status = EFI_ABORTED;
                ACPIWMIO->ERR = 0xff; 
                ACPIWMIO->PAR0 = WmiTPMSettingMeet; 
                break;
            }
#if (EzFmpFwUpdOpt_SUPPORT)
            if(SetupData.TpmHWPresent == 2){//fTPM->dTPM1.2
                NeedSwitchTPMChipFlag = TRUE;
                TPMWMIVar.TCGSecurityDevice = 1;//dTPM1.2
                TPMWMIVar.SecurityChipStatus = 2;//Inactive(default setting)  
                TPMWMIVar.HwSwitchFlag = 1;
            }
            if(SetupData.TpmHWPresent == 3){//dTPM2.0->dTPM1.2
                if(SetupData.TpmSupport == 0){
                    ACPIWMIO->ERR = 0xff; 
                    ACPIWMIO->PAR0 = WmiAccessDenied;
                    Status = EFI_ACCESS_DENIED;
                    break;
                }
                SetupData.LenovoTpmDevice = 1;
                SetupData.LenovoTpmIntChkUpd = TRUE;
                NeedSwitchTPMChipFlag = TRUE;
                TPMWMIVar.TCGSecurityDevice = 1;//dTPM1.2
                TPMWMIVar.SecurityChipStatus = 2;//Inactive(default setting)
                TPMWMIVar.FwSwitchFlag = 1;
            }
#else
            if(SetupData.TpmHWPresent == 3){
                Status = EFI_UNSUPPORTED;
                ACPIWMIO->ERR = 0xff; 
                ACPIWMIO->PAR0 = WmiNotSupported; 
            }
            if(SetupData.TpmHWPresent == 2){
                NeedSwitchTPMChipFlag = TRUE;
                TPMWMIVar.TCGSecurityDevice = 1;//dTPM1.2
                TPMWMIVar.SecurityChipStatus = 2;//Inactive(default setting)  
            } 
#endif
            break;
        case 2://fTPM
            if(SetupData.TpmHWPresent == 2){
                Status = EFI_ABORTED;
                ACPIWMIO->ERR = 0xff; 
                ACPIWMIO->PAR0 = WmiTPMSettingMeet; 
                break;
            }
            NeedSwitchTPMChipFlag = TRUE;
            TPMWMIVar.TCGSecurityDevice = 2;//fTPM
            TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting)
            TPMWMIVar.HwSwitchFlag = 2;
            break;
        case 3://dTPM2.0
            if(SetupData.TpmHWPresent == 3){
                Status = EFI_ABORTED;
                ACPIWMIO->ERR = 0xff; 
                ACPIWMIO->PAR0 = WmiTPMSettingMeet; 
                break;
            }
#if (EzFmpFwUpdOpt_SUPPORT)
            if(SetupData.TpmHWPresent == 2){//fTPM->dTPM2.0
                NeedSwitchTPMChipFlag = TRUE;
                TPMWMIVar.TCGSecurityDevice = 3;//dTPM2.0
                TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting)
                TPMWMIVar.HwSwitchFlag = 1;
            }
            if(SetupData.TpmHWPresent == 1){//dTPM1.2->dTPM2.0
                if(SetupData.TpmSupport == 0){
                    ACPIWMIO->ERR = 0xff; 
                    ACPIWMIO->PAR0 = WmiAccessDenied;
                    Status = EFI_ACCESS_DENIED;
                    break;
                }
                SetupData.LenovoTpmDevice = 2;
                SetupData.LenovoTpmIntChkUpd = TRUE;
                NeedSwitchTPMChipFlag = TRUE;
                TPMWMIVar.TCGSecurityDevice = 3;//dTPM2.0
                TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting)
                TPMWMIVar.FwSwitchFlag = 2;
            }
#else
             if(SetupData.TpmHWPresent == 1){
                 Status = EFI_UNSUPPORTED;
                 ACPIWMIO->ERR = 0xff; 
                 ACPIWMIO->PAR0 = WmiNotSupported; 
             }
             if(SetupData.TpmHWPresent == 2){
                 NeedSwitchTPMChipFlag = TRUE;
                 TPMWMIVar.TCGSecurityDevice = 3;//dTPM2.0
                 TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting) 
             } 
#endif
             break;
        default:
            ACPIWMIO->ERR = 0xff; 
            ACPIWMIO->PAR0 = WmiInvalidParameter;
            Status = EFI_INVALID_PARAMETER;
            break;
        
    }

    return Status;
#else
    return Status;
#endif
}
 
/**
    Procedure:   LoadBootOrderData
    Description: Get OemExBootOrder(x) vars, and analyze the vars to 
                 extract the boot sequence information for wmi usage.
    
    @param 
    
    @retval EFI_STATUS
**/
EFI_STATUS
LoadBootOrderData()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       size = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++    
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1    
    EX_BOOT_SEQUENCE_ITEM       Temp ;
    
    //Get the ExExclude variable 
    /*Status = pRS->GetVariable( ExExcludeBootOptionVarName, 
                            &gExBootManagerGuid, 
                            &ExcludeBootItemAttr, 
                            &ExExcludeBootItemSize,
                            ExExcludeBootItemVar );
    LEM_DEBUG((DEBUG_INFO, " Get BootOrder Status = %r \n" , Status));*/
    
    //Allocate pool for the variable to record the Exclude boot option 
    ExExcludeBootItemSize = MAX_BOOT_DEVICE_NUM *sizeof(STORE_EX_BOOT_ITEM) + 1;
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 
                                    ExExcludeBootItemSize , 
                                    &ExExcludeBootItemVar);
    LEM_DEBUG((DEBUG_INFO, " SmmAllocatePool = %r \n",Status ));
    MemSet(ExExcludeBootItemVar, ExExcludeBootItemSize, 0);
    
    // primary boot sequence
    size = sizeof(EX_BOOT_SEQUENCE_ITEM);
    Status = pRS->GetVariable(ExPrimaryBootSequenceVarName,
                    &gExBootManagerGuid,
                    NULL, 
                    &size,
                    &Temp);
    
    OemExBootOrderSize = size;
    LEM_DEBUG((DEBUG_INFO," [CHL] OemExBootOrderSize  = %x" , size ));
    if ( Status == EFI_BUFFER_TOO_SMALL )
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 
                                        size, 
                                        &PrimaryBootSequence);
        if(EFI_ERROR(Status)) 
            return Status;
        
        Status = pRS->GetVariable (ExPrimaryBootSequenceVarName,
                      &gExBootManagerGuid,
                      NULL,
                      &size,
                      PrimaryBootSequence);
        LEM_DEBUG((DEBUG_INFO," [CHL] GetVariable size = %x" , size ));
        if (EFI_ERROR(Status)) {
            if (PrimaryBootSequence!=NULL)
                pSmst->SmmFreePool(PrimaryBootSequence);
            return Status;
        }
    }
    
    // save the buffer pointers
    pOemExBootOrder = PrimaryBootSequence;

#else
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
    BOOT_ORDER_ITEM             Temp;
    
    size = sizeof(BOOT_ORDER_ITEM);
    // primary boot sequence
    Status = pRS->GetVariable(ExPrimaryBootOrderVarName,
                    &gExBootManagerGuid,
                    NULL, 
                    &size,
                    &Temp
                );
    
    OemExBootOrderSize[0] = size;
    if (EFI_ERROR(Status) && Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, size, &PrimaryBootSequence);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        Status = pRS->GetVariable (ExPrimaryBootOrderVarName,
                      &gExBootManagerGuid,
                      NULL,
                      &size,
                      PrimaryBootSequence
                 );
        if (EFI_ERROR(Status)) {
            if (PrimaryBootSequence!=NULL)
                pSmst->SmmFreePool(PrimaryBootSequence);
            return Status;
        }
    }// else if (EFI_ERROR(Status)) return Status;

    size = sizeof(BOOT_ORDER_ITEM);
    // error boot sequence
    Status = pRS->GetVariable(ExErrorBootOrderVarName,
                    &gExBootManagerGuid,
                    NULL, 
                    &size,
                    &Temp
                );

    OemExBootOrderSize[1] = size;
    if (EFI_ERROR(Status) && Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, size, &ErrorBootSequence);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        Status = pRS->GetVariable (ExErrorBootOrderVarName,
                      &gExBootManagerGuid,
                      NULL,
                      &size,
                      ErrorBootSequence
                 );
        if (EFI_ERROR(Status)) {
            if (ErrorBootSequence!=NULL) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
                pSmst->SmmFreePool(ErrorBootSequence);
            return Status;
        }
    }
    
    size = sizeof(BOOT_ORDER_ITEM);
    // auto boot sequence
    Status = pRS->GetVariable(ExAutoMaticBootOrderVarName,
                    &gExBootManagerGuid,
                    NULL, 
                    &size,
                    &Temp
                );
    OemExBootOrderSize[2] = size;
    if (EFI_ERROR(Status) && Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, size, &AutoBootSequence);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        Status = pRS->GetVariable (ExAutoMaticBootOrderVarName,
                      &gExBootManagerGuid,
                      NULL,
                      &size,
                      AutoBootSequence
                 );
        if (EFI_ERROR(Status)) {
            if (AutoBootSequence!=NULL) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
                pSmst->SmmFreePool(AutoBootSequence);
            return Status;
        }
    }
    
    size = sizeof(BOOT_ORDER_ITEM);
    // manufature boot sequence
    Status = pRS->GetVariable(ExManufactureBootOrderVarName,
                    &gExBootManagerGuid,
                    NULL, 
                    &size,
                    &Temp
                );

    OemExBootOrderSize[3] = size;
    if (EFI_ERROR(Status) && Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, size, &ManufacturingBootSequence);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        Status = pRS->GetVariable (ExManufactureBootOrderVarName,
                      &gExBootManagerGuid,
                      NULL,
                      &size,
                      ManufacturingBootSequence
                 );
        if (EFI_ERROR(Status)) {
            if (ManufacturingBootSequence!=NULL) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
                pSmst->SmmFreePool(ManufacturingBootSequence);
            return Status;
        }
    }

    // save the buffer pointers
    pOemExBootOrder[0] = PrimaryBootSequence;
    pOemExBootOrder[1] = ErrorBootSequence;
    pOemExBootOrder[2] = AutoBootSequence;
    pOemExBootOrder[3] = ManufacturingBootSequence;

#endif     //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    return  EFI_SUCCESS;
}

/**
    Procedure:   SaveBootOrderData
    Description: this routine save all boot order var appointed by BootOption.
    
    @param VOID    *BootSequence -- Buffer stores OemExBootOrderX variable.
    @param UINTN   BootSequenceSize -- Buffer size.
    @param UINT8   BootOption -- X( 0~3: Primary, Error, Auto, Manufacture )
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
SaveBootOrderData(
    VOID    *BootSequence,
    UINTN   BootSequenceSize,
    UINT8   BootOption
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(!BootSequence || !BootSequenceSize)
        return  EFI_INVALID_PARAMETER;
    
    switch(BootOption) {
        case 0x00:  // Primary Boot Sequence
            Status = pRS->SetVariable(ExPrimaryBootOrderVarName,
                        &gExBootManagerGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        BootSequenceSize,
                        BootSequence
                    );
            break;
        case 0x01:  // Error Boot Sequence
            Status = pRS->SetVariable(ExErrorBootOrderVarName,
                        &gExBootManagerGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        BootSequenceSize,
                        BootSequence
                    );
            break;
        case 0x02:  // Auto Boot Sequence
            Status = pRS->SetVariable(ExAutoMaticBootOrderVarName,
                        &gExBootManagerGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        BootSequenceSize,
                        BootSequence
                    );
            break;
        case 0x03:  // Manufacture Boot Sequence
            Status = pRS->SetVariable(ExManufactureBootOrderVarName,
                        &gExBootManagerGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        BootSequenceSize,
                        BootSequence
                    );
            break;
        default:
            return EFI_INVALID_PARAMETER;
    
    }
    
    return  Status; 
}
 //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
/*
EFI_STATUS
ChangeBootOrderActiveStatus(
    UINT16    ExcludeBootOrder,
    UINT8   Action
)
{
    EFI_STATUS   Status = EFI_SUCCESS ;
    //CHAR16        *VarName = L"BootXXXX";
    BOOT_OPTION   *pOption = NULL;
    UINTN         OptionSize = 0;
    UINT32        OptionAttr = 0;
    
    CHAR16 BootVarName[15];
    
    Swprintf(BootVarName,L"Boot%04X",ExcludeBootOrder);
    //SPrint(VarName, sizeof(CHAR16) * (Wcslen(VarName )+1), L"Boot%04X", ExcludeBootOrder);
    
    //pOption = (BOOT_OPTION *)VarGetNvramName(VarName, &gEfiGlobalVariableGuid, NULL, &OptionSize);
    Status = pRS->GetVariable( BootVarName, 
                            &gEfiGlobalVariableGuid, 
                            &OptionAttr, 
                            &OptionSize,
                            pOption );
    if (Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 
                                        OptionSize , 
                                        &pOption);
        LEM_DEBUG((DEBUG_INFO, " SmmAllocatePool = %r \n",Status ));
        MemSet(pOption, OptionSize, 0);
        Status = pRS->GetVariable( BootVarName, 
                                &gEfiGlobalVariableGuid, 
                                &OptionAttr, 
                                &OptionSize,
                                pOption );
    }

    LEM_DEBUG((DEBUG_INFO, " GetVaribale pOption Status = %r \n",Status ));
    
    
    if (Action == Include )
    {
        pOption->Attributes |= (LOAD_OPTION_ACTIVE);
    }
    else
        pOption->Attributes &= ~(LOAD_OPTION_ACTIVE);
    
    Status = pRS->SetVariable( BootVarName,
                        &gEfiGlobalVariableGuid,
                        OptionAttr, 
                        OptionSize,
                        pOption);
    LEM_DEBUG((DEBUG_INFO, "SetVariable pOption Status = %r , Bit = %x \n" , Status, pOption->Attributes));
    return Status; 
    
    Status = VarSetNvramName(VarName,
                    &gEfiGlobalVariableGuid,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                    pOption,
                    OptionSize);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Set BootXXXX Option %x Active %x \n",gBootData[i].Option, gBootData[i].Active));
    MemFreePointer((VOID **)&pOption);
}*/

VOID
DumpVariavle(EX_BOOT_SEQUENCE_ITEM *Buffer, UINTN Count)
{
    UINT8 i = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "\n \n[Lenovo Boot Sequence]  dumpvariable \n \n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "----------------------------------------\n"));
    LEM_DEBUG (( DEBUG_VERBOSE , "i   Type   Index   Pre    Post    Option \n"));
    for(i = 0; i < Count; i++)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  %x    %x    %02x  %02x  %02x   %04x \n",
                                        i,
                                              Buffer[i].ItemType,
                                                    Buffer[i].ItemLinked.Index,
                                                          Buffer[i].PreIndex,
                                                                Buffer[i].PostIndex,
                                                                       Buffer[i].OptionNum));
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "----------------------------------------\n"));
    
    return ; 
}
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++

/**
    Procedure:   AllocatePoolForExBootSequence
    Description: Init ExExcludeBootItemVar and BackupPrimaryBootSequence buffer
    
    @param 
    
    @retval EFI_STATUS
**/
EFI_STATUS
AllocatePoolForExBootSequence()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    //Allocate pool for the variable to record the Exclude boot option 
    ExExcludeBootItemSize = MAX_BOOT_DEVICE_NUM *sizeof(STORE_EX_BOOT_ITEM) + 1;
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 
                                    ExExcludeBootItemSize , 
                                    &ExExcludeBootItemVar);
    LEM_DEBUG((DEBUG_INFO, " SmmAllocatePool = %r \n",Status ));
    MemSet(ExExcludeBootItemVar, ExExcludeBootItemSize, 0);
    
    //Use the same size to aloocate pool for 
    //Primary Boot Sequence back up variable .
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 
                                    OemExBootOrderSize, 
                                    &BackupPrimaryBootSequence);
    if(EFI_ERROR(Status)) return Status;
    
    MemCpy((UINT8*)BackupPrimaryBootSequence,(UINT8*)PrimaryBootSequence, OemExBootOrderSize);
    
    return Status;
}

/**
    Procedure:   AdjustBootSequence
    Description: adjust vars according to 
                 the order given in WLS[] in asl.
    
    @param UINT8   *WmiBootOrder -- WLS[].
    @param UINTN   WmiBootOrderSize -- size of WLS[].
    @param BOOT_ORDER_ITEM *OemExBootOrder -- buffer stores current boot order var.
    @param UINTN   OemExBootOrderSize -- buffer size.
    @param UINT8   BootOption -- X( 0~3: Primary, Error, Auto, Manufacture )
    
    @retval EFI_STATUS
            
**/

EFI_STATUS
WmiAdjustBootSequence(
    UINT8   BootOption
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
//EIP632787 [USI][Lenovo-AIO][M90a-2] M90a Gen 2 WMI issues >>*
    
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    UINT8               i=0,Index=0;
    UINTN               SeqCount = 0;    
    
    //BSTL_BOOT_DEVICE    *BootDeviceInBstl =  NULL;
    BSTL_BOOT_DEVICE    BootDeviceInBstl[MAX_BOOT_DEVICE_NUM] = {0};
    UINT16              Recover[MAX_BOOT_DEVICE_NUM] = {0};
    UINT8               DeviceCount = 0 , ExCount = 0;
    UINT8               Comparei = 0;
    UINT8               DeviceType = 0 ;
    UINT8               UefiCurrentFixIndex = 0, UefiPreCurrentFixIndex = 0;
    UINT8               ExcludeCurrentFixIndex = 4, ExcludePreCurrentFixIndex = 4;
    
    
    Status = AllocatePoolForExBootSequence();
    if(ExExcludeBootItemVar == NULL) 
        return EFI_ABORTED;
    if(BackupPrimaryBootSequence == NULL) 
        return EFI_ABORTED;
    
    SeqCount = OemExBootOrderSize/sizeof(EX_BOOT_SEQUENCE_ITEM) ;
    LEM_DEBUG((DEBUG_INFO, " SeqCount = %x \n",SeqCount ));
    
    //Record the boot device and UEFI device count and the total device count 
    LEM_DEBUG((DEBUG_INFO, " \n [CHL] BootDeviceInBstl[i].ItemType = \n"));
    for(i = 0 ; i < sizeof(ACPIWMIO->BSTL) ; i++)
    {
        if(ACPIWMIO->BSTL[i] == 0xfc || ACPIWMIO->BSTL[i] == 0xfd) 
            continue;
        if(ACPIWMIO->BSTL[i] == 0 || ACPIWMIO->BSTL[i] == 0xfb) 
            continue;
        if(ACPIWMIO->BSTL[i] == 0xfe)
            break;
        BootDeviceInBstl[i].ItemType = ACPIWMIO->BSTL[i] ;
        LEM_DEBUG((DEBUG_INFO, " %x " , BootDeviceInBstl[i].ItemType));
        DeviceCount ++ ;
    }
    
    //Three steps in the check steps for the condition that :
    //  1. If there are unique device type in BSTL
    //  
    //  3. If there are repetitive device found in BSTL
    
    //Make sure the device type get from WMI could match with that in pOemExBootOrder 
    for (i = 0; i < DeviceCount ; i++)
    {
        for (Index = 5; Index < SeqCount ; Index ++)
        {
            if (BootDeviceInBstl[i].ItemType == 
                    pOemExBootOrder[Index].ItemType + pOemExBootOrder[Index].ItemLinked.Index) 
                break ;
        }
        if(Index == SeqCount) 
        {
            LEM_DEBUG((DEBUG_INFO, "Extra device found in BSTL \n"));
            return EFI_INVALID_PARAMETER ;
        }
    }
    
    //Make sure there are no repetitive device in BSTL 
    for (i = 0; i < DeviceCount - 1; i++)
    {
        for (Comparei = i + 1; Comparei < DeviceCount ; Comparei ++)
        {
            if (BootDeviceInBstl[Comparei].ItemType ==  BootDeviceInBstl[i].ItemType)
            {
                LEM_DEBUG((DEBUG_INFO, "Repetitive device found in BSTL \n"));
                return EFI_INVALID_PARAMETER ;
            }
        }
    }
    

    //Record the boot option that need to be excluded 
    for(i = 0 ; i < SeqCount ; i++)
    {
        if (pOemExBootOrder[i].ItemType == EX_UEFI_SUBTITLE || 
              pOemExBootOrder[i].ItemType == EX_LEGACY_SUBTITLE ||  
                pOemExBootOrder[i].ItemType == EX_EXCLUDE_SUBTITLE || 
                  pOemExBootOrder[i].ItemType == EX_BLANK_SUBTITLE )
            continue ;
        if (pOemExBootOrder[i].ItemType == 0xff)
            break ;
        for (Index = 0 ; Index < DeviceCount ; Index++)
        {
            if (pOemExBootOrder[i].ItemType + pOemExBootOrder[i].ItemLinked.Index
                    == BootDeviceInBstl[Index].ItemType )
                break ;
        }
        if (Index == DeviceCount)
        {
            LEM_DEBUG((DEBUG_INFO, "\n Exclude UefiDevice[%x] Type = %x Index = %x  \n", 
                    i, pOemExBootOrder[i].ItemType , pOemExBootOrder[i].ItemLinked.Index));
            ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount].Type = pOemExBootOrder[i].ItemType ;
            ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount].Index = pOemExBootOrder[i].ItemLinked.Index ;
            ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount].BootOption = 0xffff ;
            Recover[ExCount++] = pOemExBootOrder[i].OptionNum ;
        }
    }
    
    if (ExCount != 0)
    {
        ExExcludeBootItemVar[0] = IsLEMManufacturingMode();
        //Mark the ExExcludeBootItemVar end 
        ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount].Type = 0xff;
        ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount].Index = 0xff ;
        ((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[ExCount++].BootOption = 0xffff ;
        ExExcludeBootItemSize = ExCount * sizeof(STORE_EX_BOOT_ITEM) + 1 ;
        LEM_DEBUG((DEBUG_INFO, "ExCount = %x \n" , ExCount));
    }
    else 
        ExExcludeBootItemSize = 0;
    
    DumpVariavle(BackupPrimaryBootSequence, SeqCount);
    
    for (i = 0; i < DeviceCount; i++)
    {
        for (Index = 0; Index < SeqCount; Index++)
        {
            if ( pOemExBootOrder[Index].Status != EX_UEFI_ITEM )
                continue ;
            DeviceType = pOemExBootOrder[Index].ItemType + 
                            pOemExBootOrder[Index].ItemLinked.Index ;
            if ( DeviceType == BootDeviceInBstl[i].ItemType)
            {
                UefiCurrentFixIndex = Index ;
                BackupPrimaryBootSequence[UefiPreCurrentFixIndex].PostIndex = UefiCurrentFixIndex ;
                BackupPrimaryBootSequence[UefiCurrentFixIndex].PreIndex = UefiPreCurrentFixIndex ;
                BackupPrimaryBootSequence[UefiCurrentFixIndex].Block = EX_UEFI_BLOCK ; 
                //InsertItem(ExBootSequenceItem,Index,Insert);
                LEM_DEBUG((DEBUG_INFO, 
                        "Set UEFI Process: [i = %x][Index = %x] UefiCurrentIndex = %x, UefiPreCurrentIndex = %x \n" , 
                            i, Index, UefiPreCurrentFixIndex , UefiPreCurrentFixIndex));
                UefiPreCurrentFixIndex = Index ; //Record the current Index for next circle
                
            }
        }
    }
    BackupPrimaryBootSequence[UefiCurrentFixIndex].PostIndex = 0x01 ;
    BackupPrimaryBootSequence[1].PreIndex = UefiCurrentFixIndex ;
    DumpVariavle(BackupPrimaryBootSequence, SeqCount);
    for (i = 0; i < (ExCount-1); i++)
    {
        for(Index = 0; Index < SeqCount; Index++)
        {
            if ( pOemExBootOrder[Index].Status != EX_UEFI_ITEM )
                continue ;
            if(Recover[i] == pOemExBootOrder[Index].OptionNum)
            {
                ExcludeCurrentFixIndex = Index ;
                BackupPrimaryBootSequence[ExcludePreCurrentFixIndex].PostIndex = ExcludeCurrentFixIndex ;
                BackupPrimaryBootSequence[ExcludeCurrentFixIndex].PreIndex = ExcludePreCurrentFixIndex ;
                BackupPrimaryBootSequence[ExcludeCurrentFixIndex].Block = EX_EXCLUDE_BLOCK ;
                LEM_DEBUG((DEBUG_INFO, 
                        "SetExcludeProcess [i = %x][Index = %x] CurrentIndex = %x, PreCurrentIndex = %x \n" , 
                            i, Index, ExcludeCurrentFixIndex , ExcludePreCurrentFixIndex));
                ExcludePreCurrentFixIndex = Index ; //Record the current Index for next circle
            }
        }
    }
    BackupPrimaryBootSequence[ExcludeCurrentFixIndex].PostIndex = 0x05 ;
    BackupPrimaryBootSequence[5].PreIndex = ExcludeCurrentFixIndex ;
    DumpVariavle(BackupPrimaryBootSequence, SeqCount);
    
//EIP632787 [USI][Lenovo-AIO][M90a-2] M90a Gen 2 WMI issues <<*    
#else
 //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++   
    BOOT_ORDER_ITEM             TempBootOrderItem ;
    UINT8                       i=0,j=0,k=0,index=0;
    UINT8                       OrgTotalDevNum=0;
    UINT8                       OrgBootSequTypeList[129] = {0};
    BOOLEAN                     ExcldDevStart = TRUE;
    
    
    LEM_DEBUG (( DEBUG_INFO , "[WMI] WmiAdjustBootSequence BootOption = %x \n",BootOption));
    
    //init
    MemSet(OrgBootSequTypeList, sizeof(OrgBootSequTypeList), 0);
    
    j=0;   
    for(i=0;i<OemExBootOrderSize[BootOption]/sizeof(BOOT_ORDER_ITEM);i++){
        if(!pOemExBootOrder[BootOption][i].Catalog) continue;  
        OrgBootSequTypeList[j++] = (UINT8)(pOemExBootOrder[BootOption][i].Type);
        OrgTotalDevNum++;        
    }
 //Check device exist or not
    for(i=0;i<sizeof(ACPIWMIO->BSTL);i++){
        if(ACPIWMIO->BSTL[i] == 0) continue;
        if(ACPIWMIO->BSTL[i] == 0xfe) continue;
        for(j=0;j<OrgTotalDevNum;j++){
           if (ACPIWMIO->BSTL[i] == OrgBootSequTypeList[j]) break;
           if(j == (OrgTotalDevNum -1)){
               return EFI_ABORTED;
           }
        }
    }
   //move device that not specified to exclude 
    for(j=0;j<OemExBootOrderSize[BootOption]/sizeof(BOOT_ORDER_ITEM);j++){
        ExcldDevStart = FALSE;
        for(i=0;i<sizeof(ACPIWMIO->BSTL);i++){
            if(ACPIWMIO->BSTL[i] == 0) continue;
            if(ACPIWMIO->BSTL[i] == 0xfe) ExcldDevStart = TRUE;
            if((UINT8)(pOemExBootOrder[BootOption][j].Type) == ACPIWMIO->BSTL[i] && ExcldDevStart != TRUE){
                pOemExBootOrder[BootOption][j].Enable = 1;
                pOemExBootOrder[BootOption][j].Hidden = 0; 
                break;
            }else{
                pOemExBootOrder[BootOption][j].Enable = 0;
                pOemExBootOrder[BootOption][j].Hidden = 1; 
            }
        }
    }
    
    //Alight
   // adjust boot order follow BSTL
    k = 0;
    for(i=0;i<sizeof(ACPIWMIO->BSTL);i++){
        if(ACPIWMIO->BSTL[i] == 0) continue;
        if(ACPIWMIO->BSTL[i] == 0xfe) break;
        
        for(j=0;j<OemExBootOrderSize[BootOption]/sizeof(BOOT_ORDER_ITEM);j++){
            if((UINT8)(pOemExBootOrder[BootOption][j].Type) == ACPIWMIO->BSTL[i]) {
 
                MemCpy((UINT8*)&TempBootOrderItem,
                       (UINT8*)&(pOemExBootOrder[BootOption][j]),
                       sizeof(BOOT_ORDER_ITEM));
                
                for (index = j ; index > k ; index--){
                       MemCpy((UINT8*)&(pOemExBootOrder[BootOption][index]),
                               (UINT8*)&(pOemExBootOrder[BootOption][index-1]),
                               sizeof(BOOT_ORDER_ITEM));
                }
                
                MemCpy((UINT8*)&(pOemExBootOrder[BootOption][k]),
                        (UINT8*)&TempBootOrderItem,
                        sizeof(BOOT_ORDER_ITEM));
                k++;
            }
        }
    }
#endif     //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    //copy TempBootOrderItem back to pOemExBootOrder

    return EFI_SUCCESS;
}
 
/**
    Procedure:   LoadSetupData
    Description: Load Setup Data
    
    @param 
    
    @retval EFI_STATUS
            
**/
EFI_STATUS  LoadSetupData()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       size = sizeof(SETUP_DATA);
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    
    
    // avoid load twice, since that will make tools run much more slowly.
    if(LoadSetupFlag) return Status = EFI_SUCCESS;
    
    Status = pRS->GetVariable (L"Setup",
                    &gSetupGuid,
                    &SetupAttr,
                    &size,
                    &SetupData
                ); 
    if (EFI_ERROR(Status)) return Status;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
    Status = InitializeMeSetupStorage();
    if (EFI_ERROR(Status)) return Status ;
    Status = InitializePchSetupStorage();
    if (EFI_ERROR(Status)) return Status ;
    Status = InitializeSaSetupStorage();
    if (EFI_ERROR(Status)) return Status ;
    Status = InitializeCpuSetup();
    if (EFI_ERROR(Status)) return Status ;
    Status = InitializeMeSetup();
    if (EFI_ERROR(Status)) return Status ;
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
    Status = InitializeAmiWrapperSetup();
    if (EFI_ERROR(Status)) return Status ;
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++
    OrgCustomPasswordMode = SetupData.CustomPasswordMode;
    OrgMaxPasswordRetry = SetupData.MaxPasswordRetry;
    
    size = sizeof(RTC_WAKE_DATA);
    Status = pRS->GetVariable (L"RtcWakeData",
                    &gSetupGuid,
                    &RtcWakeAttr,
                    &size,
                    &RtcWakeData
                );
    if(!EFI_ERROR(Status)){
        if ( RtcWakeData.RTCWAKEDATE.Year < DEFAULT_YEAR )RtcWakeData.RTCWAKEDATE.Year = DEFAULT_YEAR;
        if ( RtcWakeData.RTCWAKEDATE.Month < 1 )RtcWakeData.RTCWAKEDATE.Month  = DEFAULT_MONTH;
        if ( RtcWakeData.RTCWAKEDATE.Day < 1 )RtcWakeData.RTCWAKEDATE.Day  = DEFAULT_DAY;
    }
    
    size = sizeof(USB_SUPPORT_SETUP);
    Status = pRS->GetVariable (L"UsbSupport",
                    &gSetupGuid,
                    &UsbSupportAttr,
                    &size,
                    &gUsbSupportSetup
                );
    if (EFI_ERROR(Status)) return Status;
    
    size = sizeof(FINGER_PRINT_VAR);
    Status = pRS->GetVariable(L"FingerprintVar",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &size,
                    &LEMFingerPrintVar
                );
    if (EFI_ERROR(Status)){
        MemSet(&LEMFingerPrintVar, sizeof(FINGER_PRINT_VAR), 0);
    }
    
    size = sizeof(DUST_FILTER_ALERT_SUPPORTED);
    Status = pRS->GetVariable(DustFilterAlertSupportedVarName,
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &size,
                    &DustFilterAlertSupportVar
                );
    if (EFI_ERROR(Status)){
        MemSet(&DustFilterAlertSupportVar, sizeof(DUST_FILTER_ALERT_SUPPORTED), 0);
    }
    
    size = sizeof(DEFAULT_UEFI_CA_PRESENT);
    Status = pRS->GetVariable(DefaultUefiCaInDbVarName,
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &size,
                    &UefiCaVar
                );
    if (EFI_ERROR(Status)){
        MemSet(&UefiCaVar, sizeof(DEFAULT_UEFI_CA_PRESENT), 0);
    }
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LemProductType, sizeof(UINT8), &LEMProductType.ProductType);
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMDeviceGuardSupported, sizeof(UINT8), &LEMDeviceGuardSupported);
    }else{
        LEMProductType.ProductType = LNV_PRODUCT_COMMERCILA;
    }
    
#if RBM_SUPPORT_HDP
/*    size = sizeof (STORE_ASSERTID_STATUS);
    Status = pRS->GetVariable (L"STOREASSERTIDSTATUS",
                    &gSetupGuid,
                    NULL,
                    &size,
                    &StoreAssertIDFlag
                );
    if (EFI_ERROR(Status)) return Status;*/
#endif
    
    size = sizeof(NETWORK_STACK);
    Status = pRS->GetVariable (L"NetworkStackVar",
                    &NetworkStackGuid, 
                    &NetworkStackAttr, 
                    &size,     
                    &mNetworkStackData
                );
    if (EFI_ERROR(Status)) return Status;
    
    size = sizeof(SECURE_BOOT_SETUP_VAR);
    Status = pRS->GetVariable (L"SecureBootSetup",
                    &SecureBootGuid, 
                    &SecureBootStackAttr, 
                    &size,     
                    &SecureBootSetupData
                );
    if (EFI_ERROR(Status)) return Status;
    
#if defined(Computrace_SUPPORT) && Computrace_SUPPORT == 1
    size = sizeof(COMPUTRACE_STATE);
    Status = pRS->GetVariable(L"CptState",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &size,
                              &CptVar
                             );
    if (EFI_ERROR(Status)){
        MemSet(&CptVar, sizeof(COMPUTRACE_STATE), 0);
    }
#endif
    
#if defined Computrace_Version && Computrace_Version == 2
    size = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->GetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              &CptGetStateAtt,
                              &size, 
                              &CptGetState);
    LEM_ABT_DEBUG((DEBUG_ERROR, "WMI CptGetState %r\n", Status));
    if (EFI_ERROR(Status)){
        MemSet(&CptGetState, sizeof(COMPUTRACE_GET_STATE), 0);
        
    }
    size = sizeof(COMPUTRACE_DATA);
    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &size,
                                &ComputraceData);
    LEM_ABT_DEBUG((DEBUG_ERROR, "WMI ComputraceDataFlag %r\n", Status));
    if (EFI_ERROR(Status)){
        MemSet(&ComputraceData, sizeof(COMPUTRACE_DATA), 0);
    }
#endif    
    size = sizeof(ROM_HOLE_LOGO_STYLE);
    Status = pRS->GetVariable (L"RomholeLogoStyle",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &size,
                               &RomholeLogoStruc);
    if(EFI_ERROR(Status)){
        MemSet(&RomholeLogoStruc, sizeof(ROM_HOLE_LOGO_STYLE), 0);
    }
    
    size = sizeof(UINT8);
    Status = pRS->GetVariable(L"LEMManufactureMode",
                              &gEfiManufactureModeVarGuid,
                              NULL,
                              &size,
                              &ManufactureModeFlag
                              );
    if(EFI_ERROR(Status)) ManufactureModeFlag = 1;
    
    // load boot order vars
    Status = LoadBootOrderData();
    
    // set flag. it means the variables has been successfully loaded.
    LoadSetupFlag=TRUE;
    return EFI_SUCCESS;
}

/**
  Check if need read only those items, Only care Setup Item, not care Boot Sequence.
  @internal
  Use the ItemAclCtrl member of SETUP_ITEM_STRUCTURE to verify, Hide it if the member
  is TRUE.
  ACL items should affect only after judge password, modify the logic.
  @endinternal
  matrix
  SVP+PASS | SMP+PASS | POP+PASS | ACL
  ---------|----------|----------|-----
  P+P      | X        | X        | O
  P+N      | P+P      | X        | C
  P+N      | P+N      | X        | O
  P+N      | N        | X        | O
  N        | P+P      | X        | O
  N        | P+N      | X        | O
  N        | N        | X        | O

  @param[in]    Index   The index of the item wait for checking.

  @retval   TRUE    The item should be read only although the item is can be
                    visual through WMI.
  @retval   FALSE    The item not be set read only, the other flow decide it.
**/
BOOLEAN
ReadOnlyItem (
    IN UINT8   Index
)
{
    if ( Index >= 
            ( sizeof(pItemDataAddr) / sizeof(SETUP_ITEM_STRUCTURE) )
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "The item index is exceed the boundary, continue execute the following code\n" )) ;
        return FALSE ;
    }

    return !ChangeGroupSets ( pItemDataAddr[Index].ItemGroup ) ;
}

/**
    Procedure:   Lenovo_SetPreloadLanguage
    Description: Lenovo Set PreLoad Language 
    
    @param IN UINT64 SetLanguage 
    
    @retval EFI_STATUS
            
**/
EFI_STATUS Lenovo_SetPreloadLanguage(
	IN UINT64 SetLanguage
)
{
    EFI_STATUS                      Status;
    Lenovo_PRELOADElement           pPreloadeElement;
    pPreloadeElement.Lenovo_PreloadLanguage = SetLanguage;
    
    Status = pRS->SetVariable(L"Lenovo_PRELOADElement",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                sizeof(Lenovo_PRELOADElement),
                &pPreloadeElement
            );
    if(EFI_ERROR(Status)) {
        ACPIWMIR->Status=0xF1;
    }
    else
    {
        ACPIWMIR->Data =  pPreloadeElement.Lenovo_PreloadLanguage;
        ACPIWMIR->Status = 0x1;
    }
    
    return Status;
}
 
/**
    Procedure:   Lenovo_PreloadLanguage
    Description: Lenovo PreLoad Language 
    
    @param  
    
    @retval EFI_STATUS
            
**/
EFI_STATUS Lenovo_PreloadLanguage()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    Lenovo_PRELOADElement           pPreloadeElement;
    UINTN Size = sizeof(Lenovo_PRELOADElement);
    
    
    Status = pRS->GetVariable(L"Lenovo_PRELOADElement",
                &gLenovoGlobalVariableGuid,
                NULL,
                &Size,
                &pPreloadeElement
            );
    
    if(EFI_ERROR(Status)) {
        ACPIWMIR->Status=0xF0;
    }
    else
    {
        ACPIWMIR->Data = pPreloadeElement.Lenovo_PreloadLanguage;
        ACPIWMIR->Status=0x1;
    }
    
    return Status;
}
 
/**
    Procedure:   WmiBiosSetting
    Description: the routine to capture the item value appointed by WITM.
    
    @param  
    
    @retval EFI_STATUS
            
**/
EFI_STATUS  WmiBiosSetting()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           Value,i=0,j=0,k=0;
    BOOLEAN         IncldDevStart = TRUE, ExcldDevStart = TRUE;
    UINT8           MfgFlag = 0;
    UINTN           VariableSize = sizeof(UINT8);
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++    
    UINTN           SeqCount =0 ;
    UINT8           Index = 0;
    UINT8           DebugIndex = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++    
    Port80Debug(0x00);
    ACPIWMIO->ERR = 0xff; 
    ACPIWMIO->PAR0 = WmiAccessDenied;
    Value = (UINT8)ACPIWMIO->PAR1;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiBiosSetting Entry****** \n"));
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++    
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    if(pOemExBootOrder == NULL) return EFI_ABORTED;
    if(Value >= (sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE))+sizeof(pOemExBootOrder)/sizeof(EX_BOOT_SEQUENCE_ITEM*))){
        return EFI_ABORTED;
    }
#else
    if(Value >= (sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE))+sizeof(pOemExBootOrder)/sizeof(BOOT_ORDER_ITEM*))){
        return EFI_ABORTED;
    }
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++   
    if ( RtcWakeData.RTCWAKEDATE.Year < DEFAULT_YEAR ) RtcWakeData.RTCWAKEDATE.Year = DEFAULT_YEAR;
    if ( RtcWakeData.RTCWAKEDATE.Month < 1 ) RtcWakeData.RTCWAKEDATE.Month = DEFAULT_MONTH;
    if ( RtcWakeData.RTCWAKEDATE.Day < 1 ) RtcWakeData.RTCWAKEDATE.Day = DEFAULT_DAY;
    
    ACPIWMIO->RTC0 = RtcWakeData.RTCWAKEDATE.Year - DEFAULT_YEAR;
    ACPIWMIO->RTC1 = RtcWakeData.RTCWAKEDATE.Month;
    ACPIWMIO->RTC2 = RtcWakeData.RTCWAKEDATE.Day;
    ACPIWMIO->RTC3 = RtcWakeData.RTCWAKETIME.Hour;
    ACPIWMIO->RTC4 = RtcWakeData.RTCWAKETIME.Minute;
    ACPIWMIO->RTC5 = RtcWakeData.RTCWAKETIME.Second;
    ACPIWMIO->RTC6 = RtcWakeData.RTCWAKETIME1.Hour;
    ACPIWMIO->RTC7 = RtcWakeData.RTCWAKETIME1.Minute;
    ACPIWMIO->RTC8 = RtcWakeData.RTCWAKETIME1.Second;
    ACPIWMIO->WITM = Value;
    
    if(Value<(sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE))))    // if it's not boot item
    {
        
        if(pItemDataAddr[Value].pItemControlFucntion!=NULL){
            if((UINT8)pItemDataAddr[Value].pItemControlFucntion()==InvisibleItem){
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
            
            if((UINT8)pItemDataAddr[Value].pItemControlFucntion()==ShowOnlyItem){
                ACPIWMIO->ERR=0; //
                ACPIWMIO->PAR0=WmiItemShowOnly;
                ACPIWMIO->WSEL=(UINT8)*pItemDataAddr[Value].pItemValue;
                return EFI_ABORTED;
            }
            
            if((UINT8)pItemDataAddr[Value].pItemControlFucntion()==HidedChangableItem){
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
            
        }
        
        ACPIWMIO->WSEL=(UINT8)*pItemDataAddr[Value].pItemValue;
    }
    else{
//EIP632787 [USI][Lenovo-AIO][M90a-2] M90a Gen 2 WMI issues >>*	
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
        //For the Legacy support use
        //0xfa  //Uefi begin            'Uefi Boot Options:'
        //0xfb  //Uefi end              ';'
        //0xfc  //Legacy begin          'Legacy Boot Options:'
        //0xfd  //Legacy end            ';'
        //0xfe  //excluded begin        '[Exclude Boot Options:'
        //0xff  //excluded end          ']'
        //Do not support Legacy for now , use the old
        
        //Priority boot order list 
        
        //UEFI boot option begin 
        if (pOemExBootOrder[Index].ItemType == EX_UEFI_SUBTITLE)
        {
            ACPIWMIO->BSTL[j++] = 0xfc; // Mark the beginning 
            while (pOemExBootOrder[Index].PostIndex != 0x01)
            {
                Index = pOemExBootOrder[Index].PostIndex ;
                for (k = 0; k < j; k++)
                {
                    if (ACPIWMIO->BSTL[k] == pOemExBootOrder[Index].ItemType + pOemExBootOrder[Index].ItemLinked.Index)
                        break ;
                }
                if (k == j)
                {
                    ACPIWMIO->BSTL[j++] = pOemExBootOrder[Index].ItemType + pOemExBootOrder[Index].ItemLinked.Index;
                    LEM_DEBUG((DEBUG_INFO,"[CHL] Record ItemType = %x", pOemExBootOrder[Index].ItemType));
                    LEM_DEBUG((DEBUG_INFO," Index = %x \n" , pOemExBootOrder[Index].ItemLinked.Index));
                    ACPIWMIO->BSTL[j++] = 0xfb;
                }
                
            }
            
            //Mark the end 
            if (Index != 0)
                ACPIWMIO->BSTL[j-1] = 0xfd;
            else
                ACPIWMIO->BSTL[j++] = 0xfd; // No device found in UEFI boot option
            
            LEM_DEBUG((DEBUG_INFO,"[CHL] ACPIWMIO->BSTL = \n"));
            for (DebugIndex = 0; DebugIndex < 50 ; DebugIndex ++)
            {
                LEM_DEBUG((DEBUG_INFO," %x " , ACPIWMIO->BSTL[DebugIndex]));
            }
        }
        else 
            return EFI_DEVICE_ERROR ;
        
        //Legacy boot option begin 
        /*if (pOemExBootOrder[3].ItemType == EX_LEGACY_SUBTITLE)
        {}*/
        
#if defined SHOW_BOOTORDER_LIST_EXCLUDE_PART && SHOW_BOOTORDER_LIST_EXCLUDE_PART == 1
        //Exclude boot option begin 
        Index = 4 ; //EX_EXCLUDE_SUBTITLE  index 
        if (pOemExBootOrder[Index].ItemType == EX_EXCLUDE_SUBTITLE)
        {
            ACPIWMIO->BSTL[j++] = 0xfe; // Mark the beginning 
            while (pOemExBootOrder[Index].PostIndex != 0x05)
            {
                Index = pOemExBootOrder[Index].PostIndex ;
                for (k = 0; k < j; k++)
                {
                    if (ACPIWMIO->BSTL[k] == pOemExBootOrder[Index].ItemType + pOemExBootOrder[Index].ItemLinked.Index)
                        break ;
                }
                if (k == j)
                {
                    ACPIWMIO->BSTL[j++] = pOemExBootOrder[Index].ItemType + pOemExBootOrder[Index].ItemLinked.Index;
                    LEM_DEBUG((DEBUG_INFO,"[CHL] ItemType = %x \n" , pOemExBootOrder[Index].ItemType));
                    LEM_DEBUG((DEBUG_INFO,"[CHL] Index = %x \n" , pOemExBootOrder[Index].ItemLinked.Index));
                    ACPIWMIO->BSTL[j++] = 0xfb;
                }
            }
            
            //Mark the end for Exclude boot option 
            if (Index != 4)
                ACPIWMIO->BSTL[j-1] = 0xff;
            else
                ACPIWMIO->BSTL[j++] = 0xff; // No device found in UEFI boot option
        }
#endif
//EIP632787 [USI][Lenovo-AIO][M90a-2] M90a Gen 2 WMI issues <<*        
#else
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
        //It is goint to get boot sequence setting
        Value-=sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE));
        if((LEMProductType.ProductType == LNV_PRODUCT_CONSUMER) && (Value==1 || Value==2)){
            ACPIWMIO->ERR=0xff; //
            ACPIWMIO->PAR0=WmiAccessDenied;
            return EFI_ABORTED;
        }
        //check if manufacturing boot sequence
        if(Value==3){
            //check if it it manufacturing mode
            //get smbios MFG flag
            Status = pRS->GetVariable(L"LEMManufactureMode",
                &gEfiManufactureModeVarGuid,
                NULL,
                &VariableSize,
                &MfgFlag
                );
            if((EFI_ERROR(Status)) || (!MfgFlag)) {
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
        }
        
        //0xfb  //singal device end     ':'
        //0xfc  //included begin        ','
        //0xfd  //included end          ';'
        //0xfe  //excluded begin        '[Excluded from boot order:'
        //0xff  //excluded end          ']'
        j = 0;
        
        for(i=0;i<OemExBootOrderSize[Value]/sizeof(BOOT_ORDER_ITEM);i++){
            if(!pOemExBootOrder[Value][i].Catalog) continue;
            //if(pOemExBootOrder[Value][i].Option == 0xffff) continue;
            if(pOemExBootOrder[Value][i].Hidden == 1 && pOemExBootOrder[Value][i].Enable == 0) continue;
            
            //included begin
            if(IncldDevStart) ACPIWMIO->BSTL[j++] = 0xfc;
            IncldDevStart = FALSE;
            
            ACPIWMIO->BSTL[j++] = (UINT8)(pOemExBootOrder[Value][i].Type);
            ACPIWMIO->BSTL[j++] = 0xfb;
        }
        if(IncldDevStart){//no included device present
            j = 0;
            ACPIWMIO->BSTL[j++] = 0xfd;
        }else{
            ACPIWMIO->BSTL[j-1] = 0xfd;
        }
        
        //Excluded from boot order
        for(i=0;i<OemExBootOrderSize[Value]/sizeof(BOOT_ORDER_ITEM);i++){
            if(!pOemExBootOrder[Value][i].Catalog) continue;
            //if(pOemExBootOrder[Value][i].Option == 0xffff) continue;
            if(pOemExBootOrder[Value][i].Hidden == 0 && pOemExBootOrder[Value][i].Enable == 1) continue;
            
            //Excluded begin
            if(ExcldDevStart) ACPIWMIO->BSTL[j++] = 0xfe;
            ExcldDevStart = FALSE;
            
            ACPIWMIO->BSTL[j++] = (UINT8)(pOemExBootOrder[Value][i].Type);
            ACPIWMIO->BSTL[j++] = 0xfb;
        }
        if(!ExcldDevStart) ACPIWMIO->BSTL[j-1] = 0xff;
#endif //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiBiosSetting End****** \n"));
    return EFI_SUCCESS;
}
 
/**
    Procedure:   WmiBatteryInformation
    Description: the routine to capture the Battery Information.
    
    @param  
    
    @retval EFI_STATUS
            
**/
EFI_STATUS  WmiBatteryInformation()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           Value = 0,i = 0,j = 0,TotalSize = 0;
    
    Port80Debug(0x00);
    ACPIWMIO->ERR = 0x00;   //no error
    ACPIWMIO->PAR0 = WmiSuccess;
    Value=(UINT8)ACPIWMIO->PAR1;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiBatteryInformation entry \n"));
    
#if defined RBM_SUPPORT_BATTERY_INFORMATION && RBM_SUPPORT_BATTERY_INFORMATION == 1
#else
    ACPIWMIO->ERR = 0xff; 
    ACPIWMIO->PAR0 = WmiNotSupported;
    
    return EFI_UNSUPPORTED;
#endif
    
    TotalSize = sizeof(pBatteryInformation)/(sizeof(SETUP_ITEM_STRUCTURE));
    
    if( Value >= TotalSize ){
        ACPIWMIO->ERR = 0xff;
        ACPIWMIO->PAR0 = WmiAccessDenied;
        
        return EFI_ABORTED;
    }
    
    ACPIWMIO->WITM = Value;
    
    //NEED OEM+ODM Porting!!! -Start
    //"OEM update according to different platform."
    //>>>>>
    //OEM+OEM update char* BatteryInfoString[]
    //BatteryInfoString[Value] = "Just Sample Modify the String !!!";    //Just Sample
    //<<<<<
    //NEED OEM+ODM Porting!!! -End
    
    for(i=0; i<Strlen(BatteryInfoString[Value]); i++)
        ACPIWMIO->BTST[i] = BatteryInfoString[Value][i];
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   FillWPASUseWmiSetBiosSettingArg2
    Description: Fill WPAS Use WmiSetBiosSetting Arg2
    
    @param  
    
    @retval EFI_STATUS
            
**/
/*void
FillWPASUseWmiSetBiosSettingArg2()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR8*                      Encoding[] = {"ASCII"};//,"SCANCODE"
    CHAR8*                      Keyboardtype[] = {"US","FR","GR"};
    UINT8                       Emptypswd[129] = {0}, Arg2pswd[129] = {0}, Arg2Encoding[10] = {0}, Arg2Keyboardtype[10] = {0};
    UINTN                       i = 0,j = 0,StrLength = 0,StrIndex = 1;
    
    StrLength = Strlen((CHAR8*)ACPIWMIO->BSST);
    
    //- "WakeOnLAN,Enable,pswd,ascii,us;"
    //- "WakeOnLAN,Enable,191f1120,scancode;"
    
    MemSet(Arg2pswd, sizeof(Arg2pswd), 0);
    MemSet(Emptypswd, sizeof(Emptypswd), 0);
    MemSet(Arg2Encoding, sizeof(Arg2Encoding), 0);
    MemSet(Arg2Keyboardtype, sizeof(Arg2Keyboardtype), 0);
    
    for(i = 0,j = 0;i < StrLength;i++,j++)
    {
        if(';' == ACPIWMIO->BSST[i]) break;
        if(',' == ACPIWMIO->BSST[i]){
            StrIndex = StrIndex + 1;
            j = (UINTN)(-1);
            continue;
        }
        
        if(StrIndex == 3){
            Arg2pswd[j] = ACPIWMIO->BSST[i];
        }
        if(StrIndex == 4){
            Arg2Encoding[j] = ACPIWMIO->BSST[i];
        }
        if(StrIndex == 5){
            Arg2Keyboardtype[j] = ACPIWMIO->BSST[i];
        }
    }
    
    Strupr(Arg2pswd);
    Strupr(Arg2Encoding);
    Strupr(Arg2Keyboardtype);
    
    if(!MemCmp(Encoding[0],Arg2Encoding,Strlen((CHAR8*)Encoding[0])))   //"ascii"
        ACPIWMIO->WENC = 0;
    //if(!MemCmp(Encoding[1],Arg2Encoding,Strlen((CHAR8*)Encoding[1])))   //"scancode"
    //    ACPIWMIO->WENC = 1;
    
    if(ACPIWMIO->WENC == 0)
    {
        if(!MemCmp(Keyboardtype[0],Arg2Keyboardtype,Strlen((CHAR8*)Keyboardtype[0])))   //"us"
            ACPIWMIO->WKBD = 0;
        if(!MemCmp(Keyboardtype[1],Arg2Keyboardtype,Strlen((CHAR8*)Keyboardtype[1])))   //"fr"
            ACPIWMIO->WKBD = 1;
        if(!MemCmp(Keyboardtype[2],Arg2Keyboardtype,Strlen((CHAR8*)Keyboardtype[2])))   //"gr"
            ACPIWMIO->WKBD = 2;
    }
    
    if(MemCmp(Arg2pswd,Emptypswd,sizeof(Emptypswd))){
        for(i=0;i<sizeof(ACPIWMIO->WPAS);i++)
            ACPIWMIO->WPAS[i] = Arg2pswd[i];
    }
    
    return;
}*/
 
/**
    Procedure:   CheckPAPPresentWhenMFGDoneSet
    Description: CheckPAPPresent when MFGDone Set
    
    @param  
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
CheckPAPPresentWhenMFGDoneSet(
)
{
    GetCheckSysPassword();
    
    if(CheckMfgDone()){
        if(PapInSystem) return EFI_SUCCESS;
        if(PopInSystem) return EFI_SUCCESS;
        
        return EFI_NOT_READY;
    }
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   CheckDeploymentMode
    Description: CheckPAPPresent when MFGDone Set
    
    @param  
    
    @retval BOOLEAN
            
**/
BOOLEAN
CheckDeploymentMode()
{

    EFI_STATUS Status = EFI_SUCCESS;
    UINTN VariableSize;
    BOOLEAN DeploymentBootMode = FALSE;
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"DeploymentMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &DeploymentBootMode);
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] GetVariable DeploymentBootMode %x \n",DeploymentBootMode));
    if(Status == EFI_SUCCESS && DeploymentBootMode) return TRUE;
    
    return FALSE;
}
 
/**
    Procedure:   ComputracePermanentlyRemoval
    Description: 
    
    @param  
    
    @retval VOID
            
**/
VOID
ComputracePermanentlyRemoval(
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] ComputracePermanentlyRemoval %r \n",Status));
        
//        Status = ComputraceProtocol->SetMtpCmpDisable(ComputraceProtocol);
//        LEM_DEBUG (( DEBUG_INFO, "[LEM] SetMtpCmpDisable %r \n",Status));
        
        Status = ComputraceProtocol->CptSmmSwUnRegister(ComputraceProtocol);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] CptSmmSwUnRegister %r \n",Status));
    }
    
    return;
}
 
/**
    Procedure:   WmiSetBiosSetting
    Description: the routine to set item value.
    
    @param  
    
    @retval  
            
**/
EFI_STATUS  WmiSetBiosSetting()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           Value = 0,i = 0,j = 0,k = 0;
    UINT8                           MfgFlag = 0;
    UINTN                           VariableSize = sizeof(UINT8);
    UINT8                           SpecialItem = 0;
    BOOLEAN                         ChangeSetupItem = FALSE;
    
    
    Port80Debug (0x01);
    ACPIWMIO->ERR = 0xff;
    ACPIWMIO->PAR0 = WmiInvalidParameter;
    
    Value = ACPIWMIO->WITM;
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiSetBiosSetting entry****** \n"));
    
    if ( ReadOnlyItem(Value) && !CheckDeploymentMode() ) return EFI_ABORTED ;
    
    // if to set a item not contained in pItemDataAddr and pOemExBootOrder, return invalid paras.
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    if(pOemExBootOrder == NULL) return EFI_ABORTED;
    if(Value>=(sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE))+sizeof(pOemExBootOrder)/sizeof(EX_BOOT_SEQUENCE_ITEM*)))
        return EFI_ABORTED;
#else
    if(Value>=(sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE))+sizeof(pOemExBootOrder)/sizeof(BOOT_ORDER_ITEM*)))
        return EFI_ABORTED;
#endif
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++   
    if( Value<(sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE)))){
        
        ChangeSetupItem = TRUE;
        //FillWPASUseWmiSetBiosSettingArg2();
        
        if(pItemDataAddr[Value].pItemControlFucntion!=NULL){
            if((UINT8)pItemDataAddr[Value].pItemControlFucntion()==InvisibleItem){
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
            
            if((UINT8)pItemDataAddr[Value].pItemControlFucntion()==ShowOnlyItem){
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiItemShowOnly;
                return EFI_ABORTED;
            }
        }
        
        //Sample
        //if(&SetupData.ReqPOPonRstQuestion == pItemDataAddr[Value].pItemValue){
        //    if(ACPIWMIO->WSEL == 0/**/){
        //        Status = CheckPAPPresentWhenMFGDoneSet();
        //        if(EFI_ERROR(Status)){
        //            ACPIWMIO->ERR=0xff;
        //            ACPIWMIO->PAR0=WmiMFGDoneAndPasswordChkFailed;
        //            return EFI_NOT_READY;
        //        }
        //    }
        //}
        
        
        //item is visible, go next step:
//-        *pItemDataAddr[Value].pItemValue=(UINT8)ACPIWMIO->WSEL;

        //NEED OEM+ODM Porting!!!
//Once set "Current Setting" to "Permanently Disabled" ,this item can't be changed anymore. When you change "Current Setting" item via WMI, we will return success directly if the value of item is "Permanently Disabled" currently.
//PS:As WinOS will trigger WmiSwSmi twice when we change setup item via WMI. And the item has been changed at first time. IF this item become show only or invisible after first time ,tool may crash at second time.
       // if(&SetupData.ComputraceAction == pItemDataAddr[Value].pItemValue)
#if defined Computrace_Version && Computrace_Version == 2
        if(&SetupData.ComputraceAction == pItemDataAddr[Value].pItemValue){
            LEM_DEBUG ((DEBUG_VERBOSE, " WMI ComputraceData.Flag: %r \n",ComputraceData.Flag));
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(ComputraceData.Flag == 1)
            {
                ACPIWMIO->ERR=0xff; 
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
         else{
            //Not "Permanently Disabled" -> "Permanently Disabled"
            if((ComputraceData.OptionState != 2) && //org value is not "Permanently Disabled"
               ((UINT8)ACPIWMIO->WSEL == 2)           //update to "Permanently Disabled"
              )
            {
                LEM_DEBUG (( DEBUG_INFO, "[wmi] computrace setup item current setting update to Permanently Disabled \n"));
                ComputracePermanentlyRemoval();
                SetupData.ComputraceAction = 2;
                CptGetState.GetOptionState = 2;//update to Enable
            }
            //if already "Permanently Disabled", can not modify any more
            if(ComputraceData.OptionState == 2){
           
                LEM_DEBUG (( DEBUG_INFO, "[wmi] setup item already set to Permanently Disabled, can not modify any more \n"));
                return EFI_SUCCESS;
            }
            
            if( SpecialItem == 1)//org value is Disabled
            {LEM_ABT_DEBUG ((DEBUG_VERBOSE, " WMI Computrace 3\n"));
                CptGetState.GetOptionState = 1;//update to Enable
                SetupData.ComputraceAction = 1;
                goto exit;
            }
            if(SpecialItem == 0){//org value is Enable
                LEM_ABT_DEBUG ((DEBUG_VERBOSE, " WMI Computrace 4\n"));
                CptGetState.GetOptionState = 0;//update to Disabled
                SetupData.ComputraceAction = 0;
                goto exit;
            }
           }
        
        }
#endif
        
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        //"OEM need to update them according to different platform."
        if(&SetupData.CsmSupport == pItemDataAddr[Value].pItemValue){
            LEM_DEBUG (( DEBUG_VERBOSE , "  update CsmSupport \n"));
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS || CheckDeploymentMode()){
                if(SpecialItem == 1)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "  to Enabled \n"));
                    SetupData.CsmSupport = 1;
                    SecureBootSetupData.SecureBootSupport = 0;
                }
                else if(SpecialItem == 0)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "  to Disabled \n"));
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2; //UEFI
                }
            }else{
                if(SpecialItem == 1)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "  to Enabled \n"));
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY;
                }
                else if(SpecialItem == 0)
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "  to Disabled \n"));
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2; //UEFI
                }
            }
            
            goto exit;
        }
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        
        //NEED OEM+ODM Porting!!!
        //"OEM need to update them according to different platform."
        if(&SetupData.OsOptimize == pItemDataAddr[Value].pItemValue){
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS  || CheckDeploymentMode()){
                if(SpecialItem == 1)
                {
                    SetupData.OsOptimize = SpecialItem;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 0;   //Disabled
                    SetupData.BootOptionFilter = 2; //UEFI
#endif
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
/*  //Cancel the linkage between OsOptimize & Network stack 
 *    according to Setup Layout Spec 200428  //EIP536527
                    mNetworkStackData.Enable = SpecialItem;
                    mNetworkStackData.Ipv4Pxe = SpecialItem;
                    mNetworkStackData.Ipv6Pxe = SpecialItem;
*/
                   // SetupData.STARTUP_OPTKEYDISP = 0;   //Option Keys Display //EIP536527
                }
                else if(SpecialItem == 0)
                {
                    SetupData.OsOptimize = SpecialItem;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 1;   //Enabled
                    SetupData.BootOptionFilter = 0; //Boot Mode = Auto
#endif
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
                    SetupData.LNVBootPriority = 1; //Boot Priority = Legacy First
                    //SetupData.STARTUP_OPTKEYDISP = 1;
                    //mNetworkStackData.Enable = SpecialItem;
                }
            }else{
                if(SpecialItem == 1)
                {
                    SetupData.OsOptimize = SpecialItem;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2;
#endif
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
                    mNetworkStackData.Enable = SpecialItem;
                    mNetworkStackData.Ipv4Pxe = SpecialItem;
                    mNetworkStackData.Ipv6Pxe = SpecialItem;
                    SetupData.STARTUP_OPTKEYDISP = 0;
                }
                else if(SpecialItem == 0)
                {
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY;
                }
            }
            
            goto exit;
        }
        
        //NEED OEM+ODM Porting!!!
        //"OEM need to update them according to different platform."
        if(&SetupData.LEMDeviceGuard == pItemDataAddr[Value].pItemValue){
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
                if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS || CheckDeploymentMode()){
//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. >>
                    if(gInputSmp) {
                        ACPIWMIO->ERR = 0xff;
                        ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                        return EFI_NOT_READY;
                    } else {
                        if(SpecialItem == 1)
                        {
                            //sample code Need oem porting you can refer function LEMDeviceGuardTseLinkage()
                            //SetupData.VT = 1;
                            //SetupData.EnableVtd = 1;
                            //SetupData.Txt = 0;
                            SetupData.LEMDeviceGuard = SpecialItem;
                            SetupData.OsOptimize = SpecialItem;
                        SetupData.Allow3rdPartyUEFICA = 0;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                            SetupData.CsmSupport = 0;
                            SetupData.BootOptionFilter = 2; //UEFI
#endif
                            SecureBootSetupData.SecureBootSupport = SpecialItem;
                            mNetworkStackData.Enable = SpecialItem;
                            mNetworkStackData.Ipv4Pxe = SpecialItem;
                            mNetworkStackData.Ipv6Pxe = SpecialItem;
                            SetupData.STARTUP_OPTKEYDISP = 0;
                            
                            if(SetupData.TpmHWPresent == 1){
                                if(SetupData.TpmEnable == 0) SetupData.TpmEnable = 2;
                            }else if(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3){
                                if(SetupData.TpmSupport == 0) SetupData.TpmSupport = 1;
                            }
//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. <<
                        }
                    }
            }else{
                if(SpecialItem == 1)
                {
                    //sample code Need oem porting you can refer function LEMDeviceGuardTseLinkage()
                    //SetupData.VT = 1;
                    //SetupData.EnableVtd = 1;
                    //SetupData.Txt = 0;
                    SetupData.LEMDeviceGuard = SpecialItem;
                    SetupData.OsOptimize = SpecialItem;
                    SetupData.Allow3rdPartyUEFICA = 0;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2;
#endif
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
                    mNetworkStackData.Enable = SpecialItem;
                    mNetworkStackData.Ipv4Pxe = SpecialItem;
                    mNetworkStackData.Ipv6Pxe = SpecialItem;
                    SetupData.STARTUP_OPTKEYDISP = 0;
                    
                    if(SetupData.TpmHWPresent == 1){
                        if(SetupData.TpmEnable == 0) SetupData.TpmEnable = 2;
                    }else if(SetupData.TpmHWPresent == 2 || SetupData.TpmHWPresent == 3){
                        if(SetupData.TpmSupport == 0) SetupData.TpmSupport = 1;
                    }
                }
                else if(SpecialItem == 0)
                {
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY;
                }
            }
            
            goto exit;
        }
        
        //NEED OEM+ODM Porting!!!
        //"OEM need to update them according to different platform."
        if(&SecureBootSetupData.SecureBootSupport == pItemDataAddr[Value].pItemValue){
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS || CheckDeploymentMode()){
//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. >>
              if(gInputSmp) {
                  ACPIWMIO->ERR = 0xff;
                  ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                  return EFI_NOT_READY;
              } else {
                if(SpecialItem == 1)
                {
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2; //*UEFI*/
#endif
                }
                else if(SpecialItem == 0)
                {
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
                }
              } 
//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. <<             
            }else{
                if(SpecialItem == 1)
                {
                    SecureBootSetupData.SecureBootSupport = SpecialItem;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    SetupData.CsmSupport = 0;
                    SetupData.BootOptionFilter = 2; //*UEFI*/
#endif
                }
                else if(SpecialItem == 0)
                {
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY;
                }   
            }
            
            goto exit;
        }

//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. >>
        if(&SetupData.TPM2PPRequestForClear == pItemDataAddr[Value].pItemValue){
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS || CheckDeploymentMode()){
              if(gInputSmp) {
                  ACPIWMIO->ERR = 0xff;
                  ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                  return EFI_NOT_READY;
              } else {
                    SetupData.TPM2PPRequestForClear = SpecialItem;
              }              
            }else{
                if(SpecialItem == 1)
                {
                    SetupData.TPM2PPRequestForClear = SpecialItem;
                }
                else if(SpecialItem == 0)
                {
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY;
                }   
            }
            
            goto exit;
        }

        if(&SetupData.SecureWipeEnable == pItemDataAddr[Value].pItemValue){
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
            if(CheckPAPPresentWhenMFGDoneSet() == EFI_SUCCESS || CheckDeploymentMode()){
              if(gInputSmp) {
                  ACPIWMIO->ERR = 0xff;
                  ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                  return EFI_NOT_READY;
              } else {
                    SetupData.SecureWipeEnable = SpecialItem;
              }              
            }else{
                    ACPIWMIO->ERR = 0xff;
                    ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                    return EFI_NOT_READY; 
            }            
            goto exit;
        }
//EIP588950 [USI][Lenovo-AIO][M90a-2] After setting password, "security setting" still be setting. <<
//EIP576804>>++        
        if(&PchSetup.SataInterfaceMode == pItemDataAddr[Value].pItemValue){{
            SpecialItem = (UINT8)ACPIWMIO->WSEL;
                    if(CheckDeploymentMode())
                    {
                        PchSetup.SataInterfaceMode = SpecialItem;
                    }
                    else {
                        if( !(gInputPsw || gInputSmp) && !ReadOnlyItem(Value) /*&& !CheckDeploymentMode()*/ ) {
                            ACPIWMIO->ERR = 0xff;
                            ACPIWMIO->PAR0 = WmiMFGDoneAndPasswordChkFailed;
                            return EFI_NOT_READY;
                        } 
                        else{
                            PchSetup.SataInterfaceMode = 1;
                        }
                    }
            }
            goto exit;
        }     
//EIP576804<<++
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
#if Project_Type == 0 //M90a2 support dTPM
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
        if(&AmiWrapperSetup.TpmDeviceSelection == pItemDataAddr[Value].pItemValue){
			if(AmiWrapperSetup.TpmDeviceSelection != (UINT8)ACPIWMIO->WSEL)
			{
				if(AmiWrapperSetup.TpmDeviceSelection == 0) // dTPM 2.0 -> fTPM
				{
					NeedSwitchTPMChipFlag = TRUE;
					TPMWMIVar.TCGSecurityDevice = 2;//fTPM
					TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting) 					
					TPMWMIVar.HwSwitchFlag = 2;
				}
				else // fTPM -> dTPM 2.0
				{
					NeedSwitchTPMChipFlag = TRUE;
					TPMWMIVar.TCGSecurityDevice = 3;//dTPM2.0
					TPMWMIVar.SecurityChipStatus = 1;//Enabled(default setting)
					TPMWMIVar.HwSwitchFlag = 1;
				}
			}			
            goto exit;
		}
#endif
//Note: We use "SetupData.TpmEnable" to control both dTPM and fTPM(SetupData.TpmSupport) enable/disable
		if(&SetupData.TpmEnable == pItemDataAddr[Value].pItemValue){
				SetupData.TpmSupport = (UINT8)ACPIWMIO->WSEL;
		}
#endif		
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++        
        if(ACPIWMIO->DTCG == 1){
 	        RtcWakeData.RTCWAKEDATE.Year  =  ACPIWMIO->RTC0 + DEFAULT_YEAR;
 	        RtcWakeData.RTCWAKEDATE.Month =  ACPIWMIO->RTC1;
 	        RtcWakeData.RTCWAKEDATE.Day   =  ACPIWMIO->RTC2;
        }
        if(ACPIWMIO->TMCG == 1){
 	        RtcWakeData.RTCWAKETIME.Hour =   ACPIWMIO->RTC3;
 	        RtcWakeData.RTCWAKETIME.Minute = ACPIWMIO->RTC4;
 	        RtcWakeData.RTCWAKETIME.Second = ACPIWMIO->RTC5;
        }
        if(ACPIWMIO->UMCG == 1){
 	        RtcWakeData.RTCWAKETIME1.Hour =   ACPIWMIO->RTC6;
 	        RtcWakeData.RTCWAKETIME1.Minute = ACPIWMIO->RTC7;
 	        RtcWakeData.RTCWAKETIME1.Second = ACPIWMIO->RTC8;
        }
    }else{
        ChangeSetupItem = FALSE;
        //It is goint to set boot sequence setting
        Value-=sizeof(pItemDataAddr)/(sizeof(SETUP_ITEM_STRUCTURE));
        //check if manufacturing boot sequence
        if(Value==3){
            //check if it it manufacturing mode
            //get smbios MFG flag
            Status = pRS->GetVariable(L"LEMManufactureMode",
                            &gEfiManufactureModeVarGuid,
                            NULL,
                            &VariableSize,
                            &MfgFlag
                            );
            if((EFI_ERROR(Status)) || (!MfgFlag)) {  
                ACPIWMIO->ERR=0xff; //
                ACPIWMIO->PAR0=WmiAccessDenied;
                return EFI_ABORTED;
            }
        }

        // Adjust boot sequence
        Status = WmiAdjustBootSequence( Value );
        if(EFI_ERROR(Status)){
             return EFI_ABORTED;
        }
    }
    
exit:
    if(ChangeSetupItem){
        *pItemDataAddr[Value].pItemValue = (UINT8)ACPIWMIO->WSEL;
    }
    
    LoadDefaultFlag = FALSE;
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiSetBiosSetting Success End****** \n"));
    return EFI_SUCCESS;
}
 
/**
    Procedure:   WmiDiscardBiosSetting
    Description: the routine to discard bios setting
    
    @param  
    
    @retval  EFI_STATUS
            
**/
EFI_STATUS  WmiDiscardBiosSetting()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    ACPIWMIO->ERR = 0x00; //no error
    ACPIWMIO->PAR0 = 0x00; //success
    
    LoadSetupFlag = FALSE;
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   WmiCheckPassword
    Description: Check if PAP is correct . Comment the POP part cause 
                 WMI do not support POP.
                 Invoked by WmiSaveBiosSettings SetPlatformSettings 
                 and LoadDefault action
    
    @param       NULL
    
    @retval      EFI_ABORTED  PAP check failed 
                 EFI_SUCCESS  PAP check successfully
            
**/
EFI_STATUS
WmiCheckPassword()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    Status = GetCheckSysPassword();
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] GetCheckSysPassword = %r \n",Status));
    if(EFI_ERROR(Status)){
//        LoadSetupFlag = FALSE;
        return EFI_ABORTED;
    }
    
    Status = CheckPAP_();
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] CheckPAP_ = %r \n",Status));
    if(EFI_ERROR(Status)){
        if(PapInSystem){
            Status = CheckPAP();
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] CheckPAP = %r \n",Status));
            if(EFI_ERROR(Status)){
                //        LoadSetupFlag = FALSE;
                return EFI_ABORTED;
            }
        }/*else{
            Status = CheckPOP();
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] CheckPOP = %r \n",Status));
            if(EFI_ERROR(Status)){
                //        LoadSetupFlag = FALSE;
                return EFI_ABORTED;
            }
        }*/
    }
    
    return EFI_SUCCESS;
}
//Linux_WMI End
 
/**
    Procedure:   WmiLoadDefaultSetting
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
            
**/
EFI_STATUS  WmiLoadDefaultSetting()
{
    EFI_STATUS          Status;
    UINTN               VariableSize;
    UINTN               MeSetupSize = sizeof(ME_SETUP); //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 
//RemoteBios_LoadDefault_Can'tLoad_BootSeqence + S		
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
	CHAR16   *OemExBootOrderItemVar[] = {ExPrimaryBootOrderVarName, ExErrorBootOrderVarName,ExAutoMaticBootOrderVarName,ExManufactureBootOrderVarName};
	CHAR16   *DefaultOemExBootOrderItemVar[] = {ExDefaultPrimayBootSeqVarName, ExDefaultErrorBootSeqVarName,ExDefaultAutoMaticBootSeqVarName,ExDefaultManufactureBootSeqVarName};
	BOOT_ORDER_ITEM *DefaultBootOrderBuffer = NULL;  
	UINTN				j=0, DefaultExBootOrderSize=0;
#endif //OemExBootOrder_SUPPORT
//RemoteBios_LoadDefault_Can'tLoad_BootSeqence + E
    NVRAM_STORE_INFO    StdDefaultsStoreInfo;
    NVAR                *pSetupVar = NULL;
    CHAR16              pVariableName[MAX_VAR_NAME_LEN];
    UINT8               ii;
    EFI_GUID            *pVariableGuid = NULL;
    UINT8               *pTempBuffer = NULL, *pDefaultVariableData = NULL;
    UINTN               NameLength,TempVariableDataSize;
#if ( (defined SecureBoot_SUPPORT) && SecureBoot_SUPPORT ==1)
    EFI_GUID            SecureBootVarGuid = SECURITY_FORM_SET_GUID;
    UINTN               SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    SECURE_BOOT_SETUP_VAR   SecureBootSetupTemp = {0};
#endif
//-    SETUP_DATA          SetupData;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;              
#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1     
    UINTN               NetworkStackSizeTemp = sizeof(NETWORK_STACK);
    NETWORK_STACK       NetworkStackDataTemp = {0};
#endif  
    UINT32              Attributes = 0;
    EFI_GUID            AmiTseSetupguid = AMITSESETUP_GUID;
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    UINT8               TseEsaSwitchFlag = DEFAULT_SETUP_MODE_POLICY;
#endif
    static              UINT32 WmiLoadDefaultSettingPAR0 = WmiSuccess;
    static              EFI_STATUS WmiLoadDefaultSettingStatus = EFI_ABORTED;
    UINTN               ComputraceSize=0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiLoadDefaultSetting entry \n"));
    
    ACPIWMIO->ERR = 0xff; 
    ACPIWMIO->PAR0 = WmiAccessDenied;
    
    if(LoadDefaultFlag && WMI_RECURSION_INVOKE)
    {
        LoadDefaultFlag = FALSE;
        if(EFI_ERROR(WmiLoadDefaultSettingStatus)){
            ACPIWMIO->ERR = 0xff;
            ACPIWMIO->PAR0 = WmiLoadDefaultSettingPAR0;
        }
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiLoadDefaultSetting recursion entry \n"));
        FreeWmiPasswordPools();
        return WmiLoadDefaultSettingStatus;
    }
    LoadDefaultFlag = TRUE;
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(WMI_LOAD_DEFAULT_KEEP_SPECIAL_ITEM), &WmiLoadDefaultKeepSpecialItem);
    if(EFI_ERROR(Status)){
        ACPIWMIO->ERR = 0xff;
        ACPIWMIO->PAR0 = WmiAllocatePoolFailed;
        
        Status = EFI_ABORTED;
        goto Exit;
    }
    
    Status = WmiCheckPassword();
    if(EFI_ERROR(Status)){
        ACPIWMIO->ERR = 0xff;
        if(ACPIWMIO->PAR0 != WmiPasswordRetryCountExceeded) ACPIWMIO->PAR0 = WmiAdminPswChkFailed;
        
        Status = EFI_ABORTED;
        goto Exit;
    }
#if defined Computrace_Version && Computrace_Version == 2
    ComputraceSize = sizeof(COMPUTRACE_DATA);
    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &ComputraceSize,
                                &ComputraceData);
    LEM_ABT_DEBUG((DEBUG_ERROR, "WMI get ComputraceDataFlag %r,%x,%x\n", Status,ComputraceData.Flag,ComputraceData.OptionState));
    
    ComputraceSize = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->GetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              &CptGetStateAtt,
                              &ComputraceSize, 
                              &CptGetState);
    LEM_ABT_DEBUG((DEBUG_ERROR, "WMI get CptGetState %r, %x\n", Status,CptGetState.GetOptionState));
    
   if((ComputraceData.Flag != 1)&&(ComputraceData.OptionState != 2)){// not Active && not Permanently disable 
    CptGetState.GetOptionState = LEM_SETUP_DEFAULT_COMPUTRACE_SET;
    ComputraceSize = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->SetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              CptGetStateAtt,
                              ComputraceSize, 
                              &CptGetState);
    LEM_ABT_DEBUG ((DEBUG_VERBOSE, "WMI Set CptGetState : %r\n",Status));
  } 
    
#endif    
    

//RemoteBios_LoadDefault_Can'tLoad_BootSeqence + S
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
    
    for (j=0; j<OEM_EX_BOOT_ORDER_NUMBER; j++){
        DefaultExBootOrderSize = 0;
        Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[j],
                        &gExBootManagerGuid,
                        NULL,
                        &DefaultExBootOrderSize,
                        NULL
                      );
        if(Status == EFI_BUFFER_TOO_SMALL){
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DefaultExBootOrderSize, &DefaultBootOrderBuffer);
            if(!EFI_ERROR(Status)) {
                Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[j],
                                &gExBootManagerGuid,
                                NULL,
                                &DefaultExBootOrderSize,
                                DefaultBootOrderBuffer
                            );
                if(!EFI_ERROR(Status)){
                    Status = pRS->SetVariable(OemExBootOrderItemVar[j],
                                    &gExBootManagerGuid,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    DefaultExBootOrderSize,
                                    DefaultBootOrderBuffer
                                );
                }
            }
            pSmst->SmmFreePool(DefaultBootOrderBuffer);
        }
    }
#endif //OemExBootOrderModule_SUPPORT
//RemoteBios_LoadDefault_Can'tLoad_BootSeqence + E
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
                &gEfiSetupGuid,
                NULL,
                &VariableSize,
                &SetupData
            );
    if (EFI_ERROR(Status)){
        Status = EFI_ABORTED;
        goto Exit;
    }
    
    WmiLoadDefaultKeepSpecialItem->Serial_Num_Style = SetupData.Serial_Num_Style;
    WmiLoadDefaultKeepSpecialItem->CustomPasswordMode = SetupData.CustomPasswordMode;
    WmiLoadDefaultKeepSpecialItem->MaxPasswordRetry = SetupData.MaxPasswordRetry;
    WmiLoadDefaultKeepSpecialItem->PasswordChangeTime = SetupData.PasswordChangeTime;
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
    WmiLoadDefaultKeepSpecialItem->NOLSwitch = SetupData.NOLSwitch;
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    WmiLoadDefaultKeepSpecialItem->LowPowerS0Idle = SetupData.LowPowerS0Idle; 
    WmiLoadDefaultKeepSpecialItem->TpmHWPresent = SetupData.TpmHWPresent;
 //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    WmiLoadDefaultKeepSpecialItem->OsOptimize = SetupData.OsOptimize;
    WmiLoadDefaultKeepSpecialItem->LEMDeviceGuard = SetupData.LEMDeviceGuard;
//    WmiLoadDefaultKeepSpecialItem->LEMCredentialGuard = SetupData.LEMCredentialGuard;
    WmiLoadDefaultKeepSpecialItem->Txt = CpuSetup.Txt;		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
    
    //keep current power on TSE/ESA mode
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"TseEsaSwitch", &gEfiSetupGuid, NULL, &VariableSize, &TseEsaSwitchFlag);
#endif
    
    WmiLoadDefaultKeepSpecialItem->AccessSecuritySettings = SetupData.AccessSecuritySettings;
    WmiLoadDefaultKeepSpecialItem->AccessSMP = SetupData.AccessSMP;
    WmiLoadDefaultKeepSpecialItem->AllowPPResetSVP = SetupData.AllowPPResetSVP;
    
    WmiLoadDefaultKeepSpecialItem->SetStrongPassword = SetupData.SetStrongPassword;
    WmiLoadDefaultKeepSpecialItem->SetMinimumPasswordLength = SetupData.SetMinimumPasswordLength;
    
    WmiLoadDefaultKeepSpecialItem->PasswordEncryptionAlgorithm = SetupData.PasswordEncryptionAlgorithm;

#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
    WmiLoadDefaultKeepSpecialItem->KeyboardSelection = SetupData.KeyboardSelection;
#endif
#endif

#if defined Computrace_Version && Computrace_Version == 2
    WmiLoadDefaultKeepSpecialItem->ComputraceAction = SetupData.ComputraceAction;
#endif
    
  
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT ==1
    MemSet(&SecureBootSetupTemp, sizeof(SECURE_BOOT_SETUP_VAR), 0);//init
    Status = pRS->GetVariable (L"SecureBootSetup",
                    &SecureBootVarGuid, 
                    NULL, 
                    &SecureBootVarSize,
                    &SecureBootSetupTemp
                );
    if(!EFI_ERROR(Status)){
        WmiLoadDefaultKeepSpecialItem->SecureBootSupport = SecureBootSetupTemp.SecureBootSupport;
        WmiLoadDefaultKeepSpecialItem->DefaultKeyProvision = SecureBootSetupTemp.DefaultKeyProvision;
    }
#endif
    
#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
    Status = pRS->GetVariable (L"NetworkStackVar",
            &NetworkStackGuid, 
            NULL, 
            &NetworkStackSizeTemp,
            &NetworkStackDataTemp
        );
    if(!EFI_ERROR(Status)){
        WmiLoadDefaultKeepSpecialItem->Enable = NetworkStackDataTemp.Enable;
        WmiLoadDefaultKeepSpecialItem->Ipv4Pxe = NetworkStackDataTemp.Ipv4Pxe;
        WmiLoadDefaultKeepSpecialItem->Ipv6Pxe = NetworkStackDataTemp.Ipv6Pxe;
    }
#endif

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->GetVariable (L"MeSetup",&gMeSetupVariableGuid, NULL, &MeSetupSize, &MeSetup);
    if (EFI_ERROR(Status))
    {
            Status = EFI_ABORTED;
            goto Exit;
    }

    Status = pRS->GetVariable (L"AmiWrapperSetup",&AmiWrapperSetupGuid, NULL, &AmiWrapperSetupSize, &AmiWrapperSetup);
    if (EFI_ERROR(Status))
    {
            Status = EFI_ABORTED;
            goto Exit;
    }
    WmiLoadDefaultKeepSpecialItem->TpmDeviceSelection = AmiWrapperSetup.TpmDeviceSelection;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    Status = pRS->GetVariable (L"CpuSetup",&gCpuSetupVariableGuid, NULL, &CpuSetupSize, &CpuSetup);
    if (EFI_ERROR(Status))
    {
            Status = EFI_ABORTED;
            goto Exit;
    }
    WmiLoadDefaultKeepSpecialItem->Txt = CpuSetup.Txt;
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
    // replace current SetupData buffer.
    
    // set flag. it means load default success, 
    // so that SaveBiosSettings routine will not save SetupData twice.
    VariableSize = sizeof(NVRAM_STORE_INFO);
    Status = pRS->GetVariable(L"StdDefaultsStoreInfo",
                &gWmiDefaultNvDataGuid,
                NULL,
                &VariableSize,
                &StdDefaultsStoreInfo
            );
      
    if(EFI_ERROR(Status)){
        LoadDefaultFlag = FALSE;
        Status = EFI_ABORTED;
        goto Exit;
    }
    pSetupVar = NvGetFirstValid(&StdDefaultsStoreInfo);
    
    for(; pSetupVar; pSetupVar=NvGetNextValid(pSetupVar,&StdDefaultsStoreInfo)) {
        pVariableGuid = NvGetGuid(pSetupVar,&StdDefaultsStoreInfo);
        pTempBuffer = (UINT8*)NvGetName(pSetupVar);
        for(ii=0; ii<MAX_VAR_NAME_LEN; ii++)
            pVariableName[ii] = 0x0000; //clear buffer to 0
        for(ii=0; ii<MAX_VAR_NAME_LEN && *pTempBuffer; ii++, pTempBuffer++)
            pVariableName[ii] = (CHAR16)(*pTempBuffer);  
        
        //point to the real data in CurrentStoreInfo.
        NameLength = Wcslen(pVariableName) + 1;
        pDefaultVariableData = NULL;
        pDefaultVariableData = (UINT8*)NvGetData(pSetupVar,NameLength,&TempVariableDataSize,&StdDefaultsStoreInfo); 
        if(pDefaultVariableData == NULL )
            continue;
        
        //Configure SATA as
        //COMMENTS 3.Press F9 cannot load this item to default value.
        //NEED OEM+ODM Porting
        
        //RST PCIe Storage -> "RST Controlled/Not RST Controlled"
        //COMMENTS 3.Press F9 cannot load this item to default value.
        //NEED OEM+ODM Porting
        
        //Windows Modern Standby
        //COMMENTS 3. The current value of Windows Modern Standby should be not change when F9 load default.
        //NEED OEM+ODM Porting
        
        //TCG Security Device
        //COMMENTS 1. Press F9 cannot load this item to default value.
        //NEED OEM+ODM Porting
        
        
        //set load default value.
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        if (!Wcscmp(pVariableName,L"AmiWrapperSetup") && !MemCmp(pVariableGuid, &AmiWrapperSetupGuid,sizeof(EFI_GUID)))
        {
            ((AMI_WRAPPER_SETUP*)pDefaultVariableData)->TpmDeviceSelection = WmiLoadDefaultKeepSpecialItem->TpmDeviceSelection;
        }
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
        if (!Wcscmp(pVariableName,L"CpuSetup") && !MemCmp(pVariableGuid, &gCpuSetupVariableGuid,sizeof(EFI_GUID)))
        {
            ((CPU_SETUP*)pDefaultVariableData)->Txt = WmiLoadDefaultKeepSpecialItem->Txt;
        }
        //EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
        
        if(!Wcscmp(pVariableName, L"Setup") && !MemCmp(pVariableGuid, &gSetupGuid, sizeof(EFI_GUID))){
            
            ((SETUP_DATA*)pDefaultVariableData)->Serial_Num_Style = WmiLoadDefaultKeepSpecialItem->Serial_Num_Style;
            ((SETUP_DATA*)pDefaultVariableData)->CustomPasswordMode = WmiLoadDefaultKeepSpecialItem->CustomPasswordMode;
            ((SETUP_DATA*)pDefaultVariableData)->MaxPasswordRetry = WmiLoadDefaultKeepSpecialItem->MaxPasswordRetry;
            ((SETUP_DATA*)pDefaultVariableData)->PasswordChangeTime = WmiLoadDefaultKeepSpecialItem->PasswordChangeTime;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
            ((SETUP_DATA*)pDefaultVariableData)->LowPowerS0Idle = WmiLoadDefaultKeepSpecialItem->LowPowerS0Idle; 
            ((SETUP_DATA*)pDefaultVariableData)->TpmHWPresent = WmiLoadDefaultKeepSpecialItem->TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
            ((SETUP_DATA*)pDefaultVariableData)->NOLSwitch = WmiLoadDefaultKeepSpecialItem->NOLSwitch;
#endif
            ((SETUP_DATA*)pDefaultVariableData)->OsOptimize = WmiLoadDefaultKeepSpecialItem->OsOptimize;
            ((SETUP_DATA*)pDefaultVariableData)->LEMDeviceGuard = WmiLoadDefaultKeepSpecialItem->LEMDeviceGuard;
//            ((SETUP_DATA*)pDefaultVariableData)->LEMCredentialGuard = WmiLoadDefaultKeepSpecialItem->LEMCredentialGuard;
            
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
            ((SETUP_DATA*)pDefaultVariableData)->TseEsaSwitch = TseEsaSwitchFlag;
#endif
            ((SETUP_DATA*)pDefaultVariableData)->AccessSecuritySettings = WmiLoadDefaultKeepSpecialItem->AccessSecuritySettings;
            ((SETUP_DATA*)pDefaultVariableData)->AccessSMP = WmiLoadDefaultKeepSpecialItem->AccessSMP;
            ((SETUP_DATA*)pDefaultVariableData)->AllowPPResetSVP = WmiLoadDefaultKeepSpecialItem->AllowPPResetSVP;
            
            ((SETUP_DATA*)pDefaultVariableData)->SetStrongPassword = WmiLoadDefaultKeepSpecialItem->SetStrongPassword;
            ((SETUP_DATA*)pDefaultVariableData)->SetMinimumPasswordLength = WmiLoadDefaultKeepSpecialItem->SetMinimumPasswordLength;
            
            if(LnvAnyPasswordPresent.Present)
            {
                ((SETUP_DATA*)pDefaultVariableData)->PasswordEncryptionAlgorithm = WmiLoadDefaultKeepSpecialItem->PasswordEncryptionAlgorithm;
                LEM_DEBUG (( DEBUG_VERBOSE , "  restore PasswordEncryptionAlgorithm %x \n",((SETUP_DATA*)pDefaultVariableData)->PasswordEncryptionAlgorithm));
            }
            
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
            ((SETUP_DATA*)pDefaultVariableData)->KeyboardSelection = WmiLoadDefaultKeepSpecialItem->KeyboardSelection;
#endif
#endif
       
#if defined Computrace_Version && Computrace_Version == 2
            if((ComputraceData.Flag == 1)||(ComputraceData.OptionState == 2)){//  Active ||  Permanently disable
                ((SETUP_DATA*)pDefaultVariableData)->ComputraceAction= WmiLoadDefaultKeepSpecialItem->ComputraceAction;
       }
#endif
                    
//            MemCpy((UINT8*)&SetupData, (UINT8*)pDefaultVariableData, sizeof(SETUP_DATA));
            
//Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
//Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
//2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start
            
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
            if(WmiLoadDefaultKeepSpecialItem->LEMDeviceGuard)//Enabled
            {
                ((SETUP_DATA*)pDefaultVariableData)->OsOptimize = 1;
            }
            else//Disabled
            {
                
            }
#endif  //#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    
            if(WmiLoadDefaultKeepSpecialItem->OsOptimize)//Enabled
            {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                ((SETUP_DATA*)pDefaultVariableData)->CsmSupport = 0;
                ((SETUP_DATA*)pDefaultVariableData)->BootOptionFilter = 2;//Boot Mode = UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                //((SETUP_DATA*)pDefaultVariableData)->STARTUP_OPTKEYDISP = 0;//Option Keys Display = Disabled
            }
            else//Disabled
            {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                ((SETUP_DATA*)pDefaultVariableData)->CsmSupport = 1;
                ((SETUP_DATA*)pDefaultVariableData)->BootOptionFilter = 0;  //Boot Mode = Auto
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                ((SETUP_DATA*)pDefaultVariableData)->LNVBootPriority = 0; // Boot Priority = UEFI First
                //((SETUP_DATA*)pDefaultVariableData)->STARTUP_OPTKEYDISP = 1;//Option Keys Display = Enabled
            }
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
        }
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT ==1
        if (!Wcscmp(pVariableName,L"SecureBootSetup") && !MemCmp(pVariableGuid, &SecureBootVarGuid,sizeof(EFI_GUID))){
//Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
//Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
//2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start
            if(WmiLoadDefaultKeepSpecialItem->OsOptimize)//Enabled
            {
                ((SECURE_BOOT_SETUP_VAR*)pDefaultVariableData)->SecureBootSupport = 1;
                ((SECURE_BOOT_SETUP_VAR*)pDefaultVariableData)->DefaultKeyProvision = WmiLoadDefaultKeepSpecialItem->DefaultKeyProvision;
            }
            else
            {
                ((SECURE_BOOT_SETUP_VAR*)pDefaultVariableData)->SecureBootSupport = 0;
                ((SECURE_BOOT_SETUP_VAR*)pDefaultVariableData)->DefaultKeyProvision = WmiLoadDefaultKeepSpecialItem->DefaultKeyProvision;
            }
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
        }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT ==1
        
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        if (!Wcscmp(pVariableName,L"NetworkStackVar") && !MemCmp(pVariableGuid, &NetworkStackGuid,sizeof(EFI_GUID))){
//Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
//Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
//2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start
/*          
       if(WmiLoadDefaultKeepSpecialItem->OsOptimize)//Enabled
            {
                ((NETWORK_STACK*)pDefaultVariableData)->Enable = 1;
                ((NETWORK_STACK*)pDefaultVariableData)->Ipv4Pxe = 1;
                ((NETWORK_STACK*)pDefaultVariableData)->Ipv6Pxe = 1;
            }
            else
            {
                //F9 behavior: 
                //Keep as the current  setting when OS Optimized Defaults is disabeld.
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
                ((NETWORK_STACK*)pDefaultVariableData)->Enable = WmiLoadDefaultKeepSpecialItem->Enable;
                ((NETWORK_STACK*)pDefaultVariableData)->Ipv4Pxe = WmiLoadDefaultKeepSpecialItem->Ipv4Pxe;
                ((NETWORK_STACK*)pDefaultVariableData)->Ipv6Pxe = WmiLoadDefaultKeepSpecialItem->Ipv6Pxe;
#endif
            }
*/  
            
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
        }
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        
        if((MemCmp(pVariableName, L"AMITSESetup", Wcslen(L"AMITSESetup")*sizeof(CHAR16)) == 0)
                && (MemCmp(pVariableGuid, &AmiTseSetupguid, sizeof(EFI_GUID)) == 0)
                ) continue;
       
       {
           UINT8 *TempVariableData = NULL;
           Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, TempVariableDataSize, (VOID**)&TempVariableData);
           if(!EFI_ERROR(Status)){
               //Get Variable Attributes
               Status = pRS->GetVariable(pVariableName, pVariableGuid, &Attributes, &TempVariableDataSize, TempVariableData);
               if((Attributes & EFI_VARIABLE_RUNTIME_ACCESS) == 0) continue;
               
               if(EFI_ERROR(Status)){
                   NvGetAttributesFromNvar(pSetupVar,&StdDefaultsStoreInfo,&Attributes);
                   Attributes |= EFI_VARIABLE_NON_VOLATILE;
               }
               //Free Pool
               if(TempVariableData != NULL) {
                   pSmst->SmmFreePool(TempVariableData);
                   TempVariableData = NULL;
               }
           }
       }
       
       Status = pRS->SetVariable(pVariableName,
                                 pVariableGuid,
                                 Attributes,
                                 TempVariableDataSize,
                                 pDefaultVariableData
                                 );
       
       //-if(EFI_ERROR(Status)) {
       //-    LoadDefaultFlag = FALSE;
       //-    return  EFI_ABORTED;
       //-}
    }
    
    LoadSetupFlag = FALSE;
    LoadDefaultFlag = TRUE;
    Status = EFI_SUCCESS;
Exit:
    if(WmiLoadDefaultKeepSpecialItem)
    {
        pSmst->SmmFreePool(WmiLoadDefaultKeepSpecialItem);
        WmiLoadDefaultKeepSpecialItem = NULL;
    }
    
    FreeWmiPasswordPools();
    WmiLoadDefaultSettingPAR0 = ACPIWMIO->PAR0;
    WmiLoadDefaultSettingStatus = Status;
    
    return Status;
}

/**
    Procedure:   WmiBiosPassword
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
            
VB script: Lenovo_BiosPasswordSettings help (please refer to Lenovo.mof file)
    [WmiDataId(1), read]  uint32  PasswordMode;
    0:  LEGACY mode
    Others: reserved
    [WmiDataId(2), read]  uint32  PasswordState;
        BIT0==1:    User password is installed
        BIT1==1:    Administrator password is installed
        BIT2==1:    Hard disk passwords are installed (refer to Port?HardDiskPasswordState for details)
    [WmiDataId(3), read]  uint32  MinLength;
        Minimal Password length     (always 1 byte)
    [WmiDataId(4), read]  uint32  MaxLength;
        Maximal Password length     (always 64 bytes)
    [WmiDataId(5), read]  uint32  SupportedEncodings;
        BIT0==1     support ASCII password input
        BIT1==1     support Scancode password input
    [WmiDataId(6), read]  uint32  SupportedKeyboard;
        BIT0==1     support US keyboard
        BIT1==1     support France Keyboard
        BIT2==1     support German Keyboard
    [WmiDataId(7), read]  uint32  Port0HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 0 
        BIT1==1     Master hard disk password is installed on SATA port 0 
    [WmiDataId(8), read]  uint32  Port1HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 1 
        BIT1==1     Master hard disk password is installed on SATA port 1 
    [WmiDataId(9), read]  uint32  Port2HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 2 
        BIT1==1     Master hard disk password is installed on SATA port 2 
    [WmiDataId(10), read]  uint32  Port3HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 3 
        BIT1==1     Master hard disk password is installed on SATA port 3 
    [WmiDataId(11), read]  uint32  Port4HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 4 
        BIT1==1     Master hard disk password is installed on SATA port 4 
    [WmiDataId(12), read]  uint32  Port5HardDiskPasswordState;
        BIT0==1     User hard disk password is installed on SATA port 5 
        BIT1==1     Master hard disk password is installed on SATA port 5 
**/

EFI_STATUS  WmiBiosPassword()
{
    Port80Debug (0x05);
    
    ACPIWMIO->ERR=0xff; 
    ACPIWMIO->PAR0=WmiAccessDenied;
    
    ACPIWMIO->WSPM=WMI_PMOD_LEGACY;
    ACPIWMIO->WSPS=0x0;
    ACPIWMIO->WSEN=WMI_ENCCAP_ASCII/* + WMI_ENCCAP_SCANCODE*/;
    ACPIWMIO->WSKB=WMI_CAPKBD_US+WMI_CAPKBD_FR+WMI_CAPKBD_GR;
    
    ACPIWMIO->WSMN=1;
    ACPIWMIO->WSMX=64;
    
    //init
    ACPIWMIO->HDUP = 0;
    ACPIWMIO->HDMP = 0;
    ACPIWMIO->NUPS = 0;
    ACPIWMIO->NMPS = 0;
    
    if(GetCheckSysPassword() != EFI_SUCCESS) return EFI_ABORTED;
    
    ACPIWMIO->WSPS = 0;
    if(PopInSystem) ACPIWMIO->WSPS |= bit0;
    if(PapInSystem) ACPIWMIO->WSPS |= bit1;
    if(HdpInSystem) ACPIWMIO->WSPS |= bit2;
    if( SysMgmtPswPresent() ) ACPIWMIO->WSPS |= bit3;
    return EFI_SUCCESS;
}
 
/**
    Procedure:   UpdatePAPPOPRetryCount
    Description:  
    
    @param  
    
    @retval   
            
**/
void
UpdatePAPPOPRetryCount(
    IN SETUP_DATA *mSetupData
)
{
    UINT64          MaximumRetryCount = MAX_PAP_POP_RETRY_COUNT;
    UINT32          PAPPOPInstalled = 0;
    
    
    if(gLemPasswordSmmRead != NULL){
        
        PAPPOPInstalled = gLemPasswordSmmRead->PAPPOPCheckInstalled();
        
        if(mSetupData->CustomPasswordMode != OrgCustomPasswordMode){
            
            if(mSetupData->CustomPasswordMode == 0){
                //Normal Mode
                gLemPasswordSmmRead->PAPMaximumRetryCount = MAX_PAP_POP_RETRY_COUNT;
                gLemPasswordSmmRead->PAPRetryCount = 0;
                gLemPasswordSmmRead->POPMaximumRetryCount = MAX_PAP_POP_RETRY_COUNT;
                gLemPasswordSmmRead->POPRetryCount = 0;
            }else{
                //Custom Mode
                MaximumRetryCount = ~1; //Unlimited
                
                switch(mSetupData->MaxPasswordRetry){
                    case 1:
                    case 3:
                        MaximumRetryCount = mSetupData->MaxPasswordRetry;
                        break;
                        
                    case 0:
                        MaximumRetryCount = 100;
                        break;
                        
                    case 2:
                        MaximumRetryCount = ~1;
                        break;
                        
                    default:
                        break;
                }
                
                if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                    if(gLemPasswordSmmRead->PAPRetryCount < gLemPasswordSmmRead->PAPMaximumRetryCount){
                        gLemPasswordSmmRead->PAPMaximumRetryCount = MaximumRetryCount;
                        gLemPasswordSmmRead->PAPRetryCount = 0;
                    }
                }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
                    if(gLemPasswordSmmRead->POPRetryCount < gLemPasswordSmmRead->POPMaximumRetryCount){
                        gLemPasswordSmmRead->POPMaximumRetryCount = MaximumRetryCount;
                        gLemPasswordSmmRead->POPRetryCount = 0;
                    }
                }
            }
        }else{
            if(mSetupData->CustomPasswordMode == 1){
                if(mSetupData->MaxPasswordRetry != OrgMaxPasswordRetry){
                    switch(mSetupData->MaxPasswordRetry){
                        case 1:
                        case 3:
                            MaximumRetryCount = mSetupData->MaxPasswordRetry;
                            break;
                            
                        case 0:
                            MaximumRetryCount = 100;
                            break;
                            
                        case 2:
                            MaximumRetryCount = ~1;
                            break;
                            
                        default:
                          break;
                    }
                    
                    if(PAPPOPInstalled & LEM_ADMINISTRATOR_PASSWORD){
                        if(gLemPasswordSmmRead->PAPRetryCount < gLemPasswordSmmRead->PAPMaximumRetryCount){
                            gLemPasswordSmmRead->PAPMaximumRetryCount = MaximumRetryCount;
                            gLemPasswordSmmRead->PAPRetryCount = 0;
                        }
                    }else if(PAPPOPInstalled & LEM_POWER_ON_PASSWORD){
                        if(gLemPasswordSmmRead->POPRetryCount < gLemPasswordSmmRead->POPMaximumRetryCount){
                            gLemPasswordSmmRead->POPMaximumRetryCount = MaximumRetryCount;
                            gLemPasswordSmmRead->POPRetryCount = 0;
                        }
                    }
                }
            }
        }
    }
    
    return;
}
 
/**
    Procedure:   WmiSaveBiosSetting
    Description:  This function will save bios setting.
    
    @param  
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS  WmiSaveBiosSetting()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    guidOemBootVar = OEM_BOOT_SEQUENCE_VARIABLE_GUID;
    UINTN       VariableSize;
    UINT8       i=0;
    EFI_GUID    guidSetupLoadDefault = SETUP_LOAD_DEFAULT_VAR_GUID;
    static BOOLEAN     WmiSaveBiosSettingFlag = FALSE;
    static EFI_STATUS  WmiSaveBiosSettingStatus = EFI_ABORTED;
    static UINT32      WmiSaveBiosSettingPAR0 = WmiSuccess;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiSaveBiosSetting Entry****** \n"));
    
    
    ACPIWMIO->ERR = 0xff;
    ACPIWMIO->PAR0 = WmiAccessDenied;
    
    if(WmiSaveBiosSettingFlag && WMI_RECURSION_INVOKE) {
        WmiSaveBiosSettingFlag=FALSE;
        if(EFI_ERROR(WmiSaveBiosSettingStatus)){
            ACPIWMIO->ERR = 0xff;
            ACPIWMIO->PAR0 = WmiSaveBiosSettingPAR0;
        }
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiSaveBiosSetting recursion entry \n"));
        FreeWmiPasswordPools();
        return WmiSaveBiosSettingStatus;
    }
    WmiSaveBiosSettingFlag=TRUE;
    
    Status = WmiCheckPassword();
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiCheckPassword = %r \n",Status));
    if( EFI_ERROR(Status)
            && !SysMgmtPswMatch(gLemPasswordSmmRead, ACPIWMIO) )
    {
        ACPIWMIO->ERR = 0xff;
        if(ACPIWMIO->PAR0 != WmiPasswordRetryCountExceeded) ACPIWMIO->PAR0 = WmiAdminPswChkFailed;
        
        Status = EFI_ABORTED;
        goto Exit;//return Status= EFI_ABORTED;
    }
    
//    if(LoadDefaultFlag){
//        goto Exit;//return Status;
//    }
#if defined Computrace_Version && Computrace_Version == 2
    VariableSize = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->SetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              CptGetStateAtt,
                              VariableSize, 
                              &CptGetState);
    if (EFI_ERROR(Status)){
        ACPIWMIO->ERR=0xff; 
        ACPIWMIO->PAR0=WmiAccessDenied;
        Status = EFI_ABORTED;
        goto Exit;//return Status= EFI_ABORTED;
    }
#endif
    
    VariableSize =sizeof(SETUP_DATA);
    Status = pRS->SetVariable (L"Setup",
                &gSetupGuid,
                SetupAttr,
                VariableSize,
                &SetupData
            ); 
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable Setup %r \n",Status));
    if (EFI_ERROR(Status)){
        ACPIWMIO->ERR=0xff; 
        ACPIWMIO->PAR0=WmiAccessDenied;
        Status = EFI_ABORTED;
        goto Exit;//return Status= EFI_ABORTED;
    }
    
    UpdatePAPPOPRetryCount(&SetupData);
    
    VariableSize = sizeof(RTC_WAKE_DATA);
    Status = pRS->SetVariable (L"RtcWakeData",
                &gSetupGuid,
                RtcWakeAttr, 
                VariableSize,
                &RtcWakeData
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable RtcWakeData %r \n",Status));
    
    VariableSize = sizeof(USB_SUPPORT_SETUP);
    Status = pRS->SetVariable(L"UsbSupport",
                &gSetupGuid,
                UsbSupportAttr,
                VariableSize,
                &gUsbSupportSetup
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable UsbSupport %r \n",Status));
    
    VariableSize = sizeof(NETWORK_STACK);
    Status = pRS->SetVariable(L"NetworkStackVar",
                &NetworkStackGuid,
                NetworkStackAttr,
                VariableSize,
                &mNetworkStackData
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable NetworkStackVar %r \n",Status));

     VariableSize = sizeof(SECURE_BOOT_SETUP_VAR);
     Status = pRS->SetVariable(L"SecureBootSetup",
                 &SecureBootGuid, 
                 SecureBootStackAttr,
                 VariableSize,    
                 &SecureBootSetupData
             );
     LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable SecureBootSetup %r \n",Status));
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>++
     VariableSize = sizeof(PCH_SETUP);
     Status = pRS->SetVariable( L"PchSetup", 
                                &gPchSetupGuid, 
                                PchSetupAttr, 
                                VariableSize, 
                                &PchSetup);

     VariableSize = sizeof(SA_SETUP);
     Status = pRS->SetVariable( L"SaSetup", 
                                &gSaSetupGuid, 
                                SaSetupAttr,
                                VariableSize,
                                &SaSetup);


     VariableSize = sizeof(CPU_SETUP);
     Status = pRS->SetVariable( L"CpuSetup", 
                                &gCpuSetupVariableGuid,
                                CpuSetupAttr,
                                VariableSize,
                                &CpuSetup);

     VariableSize = sizeof(ME_SETUP_STORAGE);    
     Status = pRS->SetVariable( L"MeSetupStorage", 
                                &gMeSetupVariableGuid, 
                                MeSetupStorageAttr,
                                VariableSize,
                                &MeSetupStorage);

     VariableSize = sizeof(ME_SETUP);
     Status = pRS->SetVariable( L"MeSetup", 
                                &gMeSetupVariableGuid, 
                                MeSetupAttr,
                                VariableSize,
                                &MeSetup);
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<++
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++     
     Status = pRS->SetVariable( L"AmiWrapperSetup", 
                                &AmiWrapperSetupGuid, 
                                AmiWrapperSetupAttr,
                                AmiWrapperSetupSize,
                                &AmiWrapperSetup);    
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1   
     
     if ( BackupPrimaryBootSequence != NULL )
     {
	     DumpVariavle(BackupPrimaryBootSequence,OemExBootOrderSize/sizeof(EX_BOOT_SEQUENCE_ITEM));
         Status = pRS->SetVariable( L"BackupExPrimaryBootSequence",
                             &gLenovoGlobalVariableGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                             OemExBootOrderSize,
                             BackupPrimaryBootSequence);
         LEM_DEBUG((DEBUG_INFO, "SetVariable BackupExExcludeBootItem Status = %r \n" , Status ));
     }
     if ( ExExcludeBootItemVar != NULL )
     {
         Status = pRS->SetVariable( ExExcludeBootOptionVarName,
                             &gExBootManagerGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                             ExExcludeBootItemSize,
                             ExExcludeBootItemVar);
         LEM_DEBUG((DEBUG_INFO, "SetVariable ExExcludeBootItem Status = %r \n" , Status ));
     }
     
     /*Status = pRS->GetVariable( ExExcludeBootOptionVarName, 
                             &gExBootManagerGuid, 
                             &ExcludeBootItemAttr, 
                             &ExExcludeBootItemSize,
                             ExExcludeBootItemVar );
     LEM_DEBUG((DEBUG_INFO, " GetVaribale BootOrder Status = %r \n",Status ));
     LEM_DEBUG((DEBUG_INFO, " GetVaribale Exclude = %x\n",((STORE_EX_BOOT_ITEM*)(ExExcludeBootItemVar + 1))[0].Type ));*/
     
#else
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
    // Set OemExBootOrderX
    for(i = 0; i < 4; ++i) {
        Status = SaveBootOrderData(
                    pOemExBootOrder[i],
                    OemExBootOrderSize[i],
                    i
                );
    }
#endif     //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
    //update setup data checksum
//    Status = mLenovoSmmTbl->UpdateBIOSetupChecksum();  
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)    
    if(NeedSwitchTPMChipFlag){
        VariableSize = sizeof(TpmSwitchCommandVariableSturct);
        TPMWMIVar.TriggerSMIFlag = TRUE;
        Status = pRS->SetVariable ( L"TPMSwitchCommandVariable", 
                                    &gLenovoGlobalVariableGuid,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    VariableSize,
                                    &TPMWMIVar);
        if (EFI_ERROR(Status)) {
            ACPIWMIO->ERR = 0xff; 
            ACPIWMIO->PAR0 = WmiAccessDenied;
            Status = EFI_ABORTED;
            goto Exit;
        }
    }
#endif
    
Exit:
    //SetupData have been modified in WmiSetBiosSetting() function
    //after SaveBiosSetting, success or error, both need re-load SetupData
    LoadSetupFlag = FALSE;
    //In case that set BIOS settings may use the OperPrivilege last time in 
    // save BIOS settings , clear the state of gInputPsw & gInputSmp
    gInputPsw = AMI_PASSWORD_NONE ;
    gInputSmp = FALSE ;
    //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    //MemFreePointer( (VOID **)&ExExcludeBootItemVar );
    pSmst->SmmFreePool(ExExcludeBootItemVar);
    pSmst->SmmFreePool(BackupPrimaryBootSequence);
#endif
    //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
    FreeWmiPasswordPools();
    WmiSaveBiosSettingPAR0 = ACPIWMIO->PAR0;
    WmiSaveBiosSettingStatus = Status;  //LEM_D20180523_BZ_WMI_CFGWIN_ERROR
    LEM_DEBUG (( DEBUG_VERBOSE , "******WmiSaveBiosSetting End****** \n"));
    return Status;
}
 
/**
    Procedure:   WmiOpcodeInterface
    Description: Wmi Opcode Interface
    
    @param  
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS
WmiOpcodeInterface()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       i = 0,j = 0,k = 0;
//    UINT8                       WmiPasswordType = 0xFF;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiOpcodeInterface entry \n"));
    
//    WmiPasswordType = ACPIWMIO->WPTY;
    
    switch(ACPIWMIO->OPTY){
        case OpcodePasswordType:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordType \n"));
            
            break;
            
        case OpcodePasswordCurrent01:
        case OpcodePasswordCurrent02:
        case OpcodePasswordCurrent03:
        case OpcodePasswordCurrent04:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordCurrent \n"));
            for(i=0;i<sizeof(ACPIWMIO->WPAS);i++){
                if(i!=0 && i%16 == 0) LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
                LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",ACPIWMIO->WPAS[i]));
            }
            
            break;

        case OpcodePasswordAdmin:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordAdmin \n"));
            for(i=0;i<sizeof(ACPIWMIO->WPAP);i++){
                if(i!=0 && i%16 == 0) LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
                LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",ACPIWMIO->WPAP[i]));
            }
            break;
            
        case OpcodePasswordNew01:
        case OpcodePasswordNew02:
        case OpcodePasswordNew03:
        case OpcodePasswordNew04:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordNew \n"));
            for(i=0;i<sizeof(ACPIWMIO->WPNW);i++){
                if(i!=0 && i%16 == 0) LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
                LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",ACPIWMIO->WPNW[i]));
            }
            break;
            
        case OpcodePasswordEncode:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordEncode \n"));
            
            LEM_DEBUG (( DEBUG_INFO , "[WMI] WENC = %x,WKBD = %x \n",ACPIWMIO->WENC,ACPIWMIO->WKBD));
            break;
            
        case OpcodePasswordSetUpdate:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordSetUpdate \n"));
            Status = WmiSetBiosPassword();
            break;
            
        case OpcodeTPM:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodeTPM \n"));
            Status = WmiTPMSwitch();
            break;
            
        case OpcodePasswordFree:
            LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OpcodePasswordFree \n"));
            MemSet( ACPIWMIO->WPAS, 129, 0 );
            MemSet( ACPIWMIO->WPAP, 129, 0 );
            break;
            
        default:
            break;
    }
    
    return Status;
}
 
/**
    Procedure:   WmiSetPlatformSetting
    Description: 
    
    @param  
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS  WmiSetPlatformSetting()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           Value = 0;
    UINTN                           VariableSize = 0;
    static BOOLEAN                  WmiSetPlatformSettingFlag = FALSE;
    static EFI_STATUS               WmiSetPlatformSettingStatus = EFI_ABORTED;
    static UINT32                   WmiSetPlatformSettingPAR0 = WmiSuccess;
    SETUP_DATA                      TempSetupData;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WmiSetPlatformSetting entry \n"));
    
    ACPIWMIO->ERR = 0xff;
    ACPIWMIO->PAR0 = WmiAccessDenied;
    
    if(WmiSetPlatformSettingFlag && WMI_RECURSION_INVOKE){
        WmiSetPlatformSettingFlag = FALSE;
        if(EFI_ERROR(WmiSetPlatformSettingStatus)){
            ACPIWMIO->ERR = 0xff;
            ACPIWMIO->PAR0 = WmiSetPlatformSettingPAR0;
        }
        
        return WmiSetPlatformSettingStatus;
    }
    WmiSetPlatformSettingFlag = TRUE;
    
    Value = ACPIWMIO->WITM;
    
    if(Value >= (sizeof(pPlatformSettingItem)/(sizeof(SETUP_ITEM_STRUCTURE)))){
        ACPIWMIO->PAR0 = WmiInvalidParameter;
        Status = EFI_ACCESS_DENIED;
        
        goto Exit;
    }
    
    Status = WmiCheckPassword();
    if(EFI_ERROR(Status)){
        ACPIWMIO->ERR = 0xff;
        if(ACPIWMIO->PAR0 != WmiPasswordRetryCountExceeded) ACPIWMIO->PAR0 = WmiInvalidParameter;   //WmiAdminPswChkFailed;
        
        goto Exit;
    }
    
    *pPlatformSettingItem[Value].pItemValue = (UINT8)ACPIWMIO->WSEL;
    
    if(&SetupData.CustomPasswordMode == pPlatformSettingItem[Value].pItemValue){
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable( L"Setup",
                                   &gSetupGuid,
                                   NULL,
                                   &VariableSize,
                                   &TempSetupData
                                  );
        if(!EFI_ERROR(Status) && (TempSetupData.CustomPasswordMode != *pPlatformSettingItem[Value].pItemValue)){
            if(*pPlatformSettingItem[Value].pItemValue == 0) {
                SetupData.MaxPasswordRetry = 3;
                SetupData.PasswordChangeTime = 0;
            }
            if(*pPlatformSettingItem[Value].pItemValue == 1) {
                SetupData.MaxPasswordRetry = 2;
                SetupData.PasswordChangeTime = 1;
            }
        }
    }
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->SetVariable( L"Setup",
                &gSetupGuid,
                SetupAttr,
                VariableSize,
                &SetupData
            );
    WmiSetPlatformSettingStatus = Status;
    if(EFI_ERROR(Status)){
        ACPIWMIO->PAR0 = WmiAccessDenied;
        
        goto Exit;
    }
    
Exit:
    WmiSetPlatformSettingStatus = Status;
    WmiSetPlatformSettingPAR0 = ACPIWMIO->PAR0;
    
    return Status;
}

/**
    Procedure:   WmiPlatformSetting
    Description: 
    
    @param  
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS  WmiPlatformSetting()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           Value = 0;
    
    
    ACPIWMIO->ERR = 0xff;
    ACPIWMIO->PAR0 = WmiAccessDenied;
    Value = (UINT8)ACPIWMIO->PAR1;
    
    if(Value >= (sizeof(pPlatformSettingItem)/(sizeof(SETUP_ITEM_STRUCTURE)))){
        return EFI_ABORTED;
    }
    
    ACPIWMIO->WITM = Value;
    ACPIWMIO->WSEL = (UINT8)*pPlatformSettingItem[Value].pItemValue;
    
    ACPIWMIO->ERR = 0x00; //no error
    ACPIWMIO->PAR0 = 0x00; //success
    return EFI_SUCCESS;
}
 
/**
    Procedure:    LenovoWMISwSmiHandler
    Description:  Main handler for Lenovo SwSmi function ,
                  including setting password and other functions .
    
    @param  EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval   EFI_SUCCESS   No error occurs
              EFI_ABORTED   No specified function corresponding
              EFI_NOT_READY gEfiLEMPostFlagSmmProtocolGuid not found
              EFI_STATUS    Corresponding return value after sub-functions run 
**/
EFI_STATUS 
LenovoWMISwSmiHandler(
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> *
//-    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
        IN  EFI_HANDLE       DispatchHandle,
        IN  CONST VOID       *DispatchContext OPTIONAL,
        IN  OUT VOID         *CommBuffer OPTIONAL,
        IN  OUT UINTN        *CommBufferSize OPTIONAL
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << *
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
//-    UINT32                  CpuEax; //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. -
    UINTN                   VariableSize;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE , " ******** LenovoWMISwSmiHandler Begin ******** \n"));
//-    CpuEax = pOemSwSmiCpuState->RegEAX; //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. -
    
    Status = pSmst->SmmLocateProtocol(&gAssetIDSmmProtocolGuid, NULL, &gAssetIdSmmProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] Locate AssetIDSmmProtocol %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    Status = pSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &gEfiLenovoPasswordEncodeSmmProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] Locate LenovoPasswordEncodeSmmProtocol %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    //In some platform the protocol locate error, we hope OEM/ODM help to debug it first.   
    Status = pSmst->SmmLocateProtocol(&gLemPasswordSmmStoreProtocolGuid, NULL, &gLemPasswordSmmRead);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] Locate LemPasswordSmmStoreProtocol %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    if(LnvPostFlag == NULL)
    {
        Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gEfiLEMPostFlagSmmProtocolGuid %r \n",Status));
        if(!EFI_ERROR(Status))
        {
            if(SmmPostFlagProtocol->Signature == 0x55AA)
            {
                Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(LEM_POSTFLAG), (VOID**)&LnvPostFlag);
                LEM_DEBUG (( DEBUG_VERBOSE , "  Allocate LnvPostFlag %r \n",Status));
                if(!EFI_ERROR(Status))
                {
                    Status = SmmPostFlagProtocol->ReadPostFlag(0, sizeof(LEM_POSTFLAG), LnvPostFlag);
                    LEM_DEBUG (( DEBUG_VERBOSE , "  Read LnvPostFlag status = %r \n",Status));
                }
            }
        }
    }
    if(LnvPostFlag == NULL)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  gEfiLEMPostFlagSmmProtocolGuid not found \n"));
        return EFI_NOT_READY;
    }
    
    VariableSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    Status = pRS->GetVariable ( LnvAnyPasswordPresentVarName,
                          &gLenovoGlobalVariableGuid,
                          NULL,
                          &VariableSize,
                          &LnvAnyPasswordPresent); 
    LEM_DEBUG (( DEBUG_VERBOSE , "  Lenovo Any Password Present %x \n",LnvAnyPasswordPresent.Present));
    
    //# 0 - not support
    //# 1 - support
    //# default(0xFF) - not define
    LEM_DEBUG (( DEBUG_VERBOSE , "  LnvKbdLayoutSupported %x \n",LnvPostFlag->LnvKbdLayoutSupported));
    if(LnvPostFlag->LnvKbdLayoutSupported == 1)
    {
        FrToUs[0][0] = '\0'; FrToUs[0][1] = '\0'; FrToUs[0][2] = '\0';
        
        GrToUs[0][0] = '\0'; GrToUs[0][1] = '\0'; GrToUs[0][2] = '\0';
    }
    
    VariableSize = 0;
    Status = pRS->GetVariable(L"WMIAcpiMemAddr",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                NULL);
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pRS->GetVariable(L"WMIAcpiMemAddr",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                &mWMIAddr);
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] GetVariable WMIAcpiMemAddr %r \n",Status));
        if(EFI_ERROR(Status)) goto WMISwSmiHandlerExit;
    }
    
    ACPIWMIO = (ACPI_WMI_OperationRegion *)mWMIAddr;
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> --
/*     
    if(CpuEax == WMILanguageSwSmiValue) 
    {
        ACPIWMIR=(WMI_PreloadLanguage*)mWMIAddr;
        if(ACPIWMIR->Cmd == 0xb0)
        {
            Status = Lenovo_PreloadLanguage();
            if(EFI_ERROR(Status)) goto WMISwSmiHandlerExit;
            
        }
        else if(ACPIWMIR->Cmd == 0xb1)
        {
            Lenovo_SetPreloadLanguage(ACPIWMIR->Data);
        }
        else
        {
            ACPIWMIR->Status =0xFF;
        }
        goto WMISwSmiHandlerExit;
    }
*/
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << --    
    Status = LoadSetupData();
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] LoadSetupData %r \n",Status));
    if (EFI_ERROR(Status)) goto WMISwSmiHandlerExit;
    
    CheckPapStatus();
    
    ACPIWMIO->BID = BoardId;
    
    if(1)
    {
        UINT8    BufferStatus1 = 2;
        UINT8    BufferStatus2 = 2;
        BufferStatus1 = IsZeroBuffer(&ACPIWMIO->WPAS[0], 129) ;
        BufferStatus2 = IsZeroBuffer(&ACPIWMIO->WPAP[0], 129) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] BufferStatusWPAS = %x \n", BufferStatus1)); //1 represent NULL 
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] BufferStatusWPAP = %x \n", BufferStatus2));
    }
    if ( (!IsZeroBuffer(&ACPIWMIO->WPAP[0], 129)) || (!IsZeroBuffer(&ACPIWMIO->WPAS[0], 129)) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] WPAP: Admin password buffer not NULL \n"));
        
        gInputPsw = CheckSuperviosrPsw ( gLemPasswordSmmRead , ACPIWMIO ) ;
        gInputSmp = CheckSysMgmtPsw ( gLemPasswordSmmRead , ACPIWMIO ) ;
    }
    ActivateWmiPasswordLib ( gInputPsw , gInputSmp ,
                                SetupData.AccessSecuritySettings ,
                                SetupData.AccessSMP ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] CMD %x , Function index PAR0 = %x \n",ACPIWMIO->CMD, ACPIWMIO->PAR0));
    if(ACPIWMIO->CMD==0x10){
        switch(ACPIWMIO->PAR0)
        {
            case 0x00:
                Status = WmiBiosSetting();
                break;
                
            case 0x01:
                Status = WmiSetBiosSetting();
                break;
                
            case 0x02:
                Status = WmiSaveBiosSetting();
                break;
                
            case 0x03:
                Status = WmiDiscardBiosSetting();
                break;
                
            case 0x04:
                Status = WmiLoadDefaultSetting();
                break;
                
            case 0x05:
                Status = WmiBiosPassword();
                break;
                
            case 0x06:
                Status = WmiSetBiosPassword();
                if(Status == EFI_SUCCESS){
                    ACPIWMIO->ERR = 0x00; //no error
                    ACPIWMIO->PAR0 = 0x00; //success
                }
                break;
                
            case 0x07:  //Battery Information
                Status = WmiBatteryInformation();
                break;
                
            case 0xA8:  //Lenovo_SetPlatformSetting
                Status = WmiSetPlatformSetting();
                break;
                
            case 0xAC:  //Lenovo_PlatformSetting
                Status = WmiPlatformSetting();  //Query
                break;
                
            case 0xcd:// opcode
                Status = WmiOpcodeInterface();
                break;
                
            default:
                Status = EFI_ABORTED;
        }
    }
    InactivateWmiPasswordLib () ;
    if(Status == EFI_SUCCESS)
    {
//-            pOemSwSmiCpuState->RegEAX = 0; //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. -
            ACPIWMIO->ERR = 0x00; //no error
            ACPIWMIO->PAR0 = 0x00; //success
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] LenovoWMISwSmiHandler return status = %r \n",Status));
    LEM_DEBUG (( DEBUG_VERBOSE , " ********LenovoWMISwSmiHandler End ******** \n"));
WMISwSmiHandlerExit:
    return Status;
}

/**
    Procedure:   InSmmFunction
    Description:  
    
    @param  IN EFI_HANDLE       ImageHandle,
    @param  IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> --
//    EFI_OEM_SWSMI_DISPATCH_CONTEXT   LenovoWMISwSmiContext[2] ={{WMILanguageSwSmiValue,OemSwSmiValueWidthDword,LenovoWMISwSmiHandler},\
//                                                                {WMISwSmiValue,OemSwSmiValueWidthByte,LenovoWMISwSmiHandler}};
//    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << --
    EFI_STATUS  Status;
    EFI_HANDLE  Handle;
//    UINT8       i; //EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105.  -
    SETUP_DATA  TempSetupData;
    UINTN       VarSize = sizeof(SETUP_DATA);
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> ++	
    EFI_SMM_SW_DISPATCH2_PROTOCOL    *pSwDispatch = NULL;
    EFI_SMM_SW_REGISTER_CONTEXT      SwContext;
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << ++	    
    
    mWMIAddr = NULL;
    ACPIWMIO = NULL;
    ACPIWMIR = NULL;
    
    MemSet(&RtcWakeData, sizeof(RTC_WAKE_DATA), 0);//init
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pRS->GetVariable (L"Setup",
                    &gSetupGuid,
                    NULL,
                    &VarSize,
                    &TempSetupData
                ); 
    if(!EFI_ERROR(Status)){
        if(TempSetupData.CustomPasswordMode) CustomPasswordMode = TRUE;
    }
    
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >> *	
    Status = pSmst->SmmLocateProtocol( \
                        &gEfiSmmSwDispatch2ProtocolGuid, NULL, &pSwDispatch);
    if (EFI_ERROR(Status)) { 
        return Status;
    }
    
    SwContext.SwSmiInputValue = WMISwSmiValue;
    
    Status = pSwDispatch->Register(
                        pSwDispatch,
                        LenovoWMISwSmiHandler,
                        &SwContext,
                        &Handle
                        );
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] OemSwSmiValue for WMI = %x, Status = %r\n",SwContext.SwSmiInputValue,Status));
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. << ++	
    
    return Status;
}

/**
    Procedure:   WMISwSmiEntryPoint
    Description: Main entry point for WMI component ,
                 install the function LenovoWMISwSmiHandler
    
    @param  IN EFI_HANDLE       ImageHandle,
    @param  IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval   EFI_STATUS
            
**/
EFI_STATUS WMISwSmiEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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

