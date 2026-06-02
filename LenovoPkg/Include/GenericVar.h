//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Generic variables
**/

#ifndef __GENERIC_VAR_H__
#define __GENERIC_VAR_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "Token.h"
////////////////////////////////////////////////////////////////////////////////
/*//////////////////////////////////////////////////////////////////////////////
//	              Variable Attributes Definition.                            ///
*///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#define	VARATTRIBUTES_NV_BS_RS    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS
#define	VARATTRIBUTES_BS_RS       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS
#define VARATTRIBUTES_NV_BS       EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS

////////////////////////////////////////////////////////////////////////////////
/*//////////////////////////////////////////////////////////////////////////////
//	              Variable Name and Guid Definition.                         ///
*///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

#ifndef SIO_VAR_GUID
#define SIO_VAR_GUID \
    {0x560bf58a, 0x1e0d, 0x4d7e, 0x95, 0x3f, 0x29, 0x80, 0xa2, 0x61, 0xe0, 0x31}
#endif

//1.
//OEM Global GUID definition for Lenovo package use.
// {E102C8AA-0F10-4a0e-90A7-A6F816089BB7}
#define LENOVO_GLOBAL_VARIABLE_GUID \
	{ 0xe102c8aa, 0xf10, 0x4a0e, { 0x90, 0xa7, 0xa6, 0xf8, 0x16, 0x8, 0x9b, 0xb7 } }

extern  EFI_GUID    gLenovoGlobalVariableGuid;

//Variables with this GUID will be rollback on Smiflash
#define LENOVO_GLOBAL_SMI_FLASH_SAVE_VAR_GUID \
    { 0xcb394d2c, 0x44a4, 0x43ef, 0x9d, 0xbe, 0xc4, 0x41, 0x4, 0xe5, 0xaf, 0xbd }

extern  EFI_GUID    gLenovoGlobalSmiFlashSaveVarGuid;

//2.
//Manufacture Mode Variable Definition.
#define EFI_MANUFACTURE_MODE_VAR_GUID \
    {0xc3af0d99, 0x9701, 0x42f0, 0x81, 0xee, 0x1c, 0xa3, 0xae, 0xb5, 0x5a, 0x80}

#define ManufactureModeVarName  L"LEMManufactureMode"

extern EFI_GUID gEfiManufactureModeVarGuid;

//3.
//Public AMI TSE Setup Guid....
//#define	AMITSESETUP_GUID	\
//	{ 0xc811fa38, 0x42c8, 0x4579, 0xa9, 0xbb, 0x60, 0xe9, 0x4e, 0xdd, 0xfb, 0x34 }
#define AMITseSetupVarName  L"AMITSESetup"

extern EFI_GUID	gAmiTseSetupVarGuid;

//4.
//Public Random number variable definiton.
#define RandomNumberVarName L"LmRandomNumber"

//5.
//Public AMI_DEFAULTS_VAR_GUID definiton.
#define AMI_DEFAULTS_VAR_GUID \
    { 0x4599d26f, 0x1a11, 0x49b8, 0xb9, 0x1f, 0x85, 0x87, 0x45, 0xcf, 0xf8, 0x24}

//6. 
#define LEM_WARM_RESET_GUID\
    { 0xD1FCD7F6, 0xB028, 0x4822, 0x86, 0xEC, 0xF3, 0x87, 0xFF, 0x03, 0xDF, 0xB8}
//LEM_Customized_PostLogo_MOD >>
#define LNV_OEMLOGO_DATA_GUID \
    { 0x3579F257, 0x9C83, 0x4D32, 0x9C, 0x64, 0xA1, 0xFE, 0x52, 0x62, 0xD4, 0xB3}

#define LNV_OEMLOGO_SECURITY_GUID \
    { 0x1692A4C2, 0x9DCB, 0x4a83, 0x8C, 0xE5, 0x6B, 0x32, 0xB4, 0x0B, 0xFD, 0xCD}
//LEM_Customized_PostLogo_MOD <<
    
//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID >>++
#define LNV_DM_VAR_GUID \
	{ 0x27A0192B, 0xF890, 0x43E7, 0xAD, 0xBE, 0xE9, 0x37, 0x2A, 0x64, 0x5E, 0x6 } 
//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID <<++
extern EFI_GUID gLEMWarmResetGuid;

//Public OA3 BackDoor Variable definition.
//guid = Lenovo Global Guid.
#define	OA3BackDoorVarName  L"OA3BackDoorVariable"


///////////////////////////////////////////
//Public the Port present var definiton
//Guid will use global guid
#define sPortPresentVarName  L"PortPresentVarName"

//Public the Port present var definiton
//Guid will use global guid
#define sPciePortPresentVarName  L"PciePortPresentVarName"
#define sPcieDeviceTotalNumVarName L"PcieDeviceTotalNumVarName"

#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
#define sVMDPresentVarName  L"VMDPresentVarName"
#define sVMDNVMeDeviceTotalNumVarName L"VMDNVMeDeviceTotalNumVarName"
#endif

//Public the product type var for setup use
//Guid will use global guild
#define LenovoProductTypeVarName   L"LenovoProductType"


//Public the setup checksum error flag var 
//Guid will use global guild
#define LemSetupCheckSumErrorFlagVarName   L"SetupDataChecksumError"
#define LemSetupCheckSum  L"LastCheckSum"

#define AFUPSWFLAG L"AFUPswFlag"

//Public the esc key pressed var, setup items will use this var
//Guid will use global guild
#define SetupPwdEscKeyPressedVarName   L"SetupPwdEscPressed"

//Public the logo rom hole updated successfully var.
#define LogoUpdateSuccessfullyVarName   L"UpdateLogoRomHoleSuccessfully"

//Public the Enter to Setup Var, Use Lenovo Global guid
#define LemEnterToSetupVarName   L"LemEnterToSetup"

//Public the Lenovo EDU support Var, Use Lenovo Global guid
#define LemEDUSupportVar   L"LEMEDUSUPPORT"

//Public the afudos command Var, Use Lenovo Global guid
#define LemAfudosCommandVarName   L"AfudosCommandFlag"

//Public the WarmResetFlag var ,will use lenovo global guid
#define LEMWarmResetFlagVarName  L"WarmResetFlag"
//Public the password retry count 0199 error,will use lenovo global guid
#define LEMPSW199ErrorVarName   L"SysPwdInvalidError"
#define LEMHadInputCorrectPassVarName     	L"LEMHadInputCorrectPass"
#define LEMPostF2HotKeyPressedVarName  		L"LEMPostF2HotKeyPressed"

//Public the hdp erase app var name , will use lenovo global guid
#define LEMHDPERASEAppEnableVarName     L"LEMHdpEraseAppEnable"
#define LEMHDPEraseAppDataVarName       L"LEMHdpEraseAppData"

//Public restore setup setting var name
#define LEMRestoreSetupSettingVarName   L"RestoreSetupDataFlag"

//Public EventLog feature Variable name
//#define LEMClearErrorLogingVarName  L"ClearEventLogingFlag"
//LEM_CZ_D20140522_EventLog_Add Start
#define LEMPassWordChangedVarName L"BIOSPWDChangedFlag" 
#define LEMSetUpdataChangedVarName  L"BIOSSetupDataChangedFlag" 
#define LEMLastSetupDataCheckSumVarName   L"LastSetupdataSum"
#define LEMHDPChangedFlagVarName L"HardDiskPwdChangedFlag" 
#define LEMBIOSUpdatedVarName    L"BIOSUpdateNVRAMFlag" 
//LEM_CZ_D20140522_EventLog_Add End

#define LEMBootModeVarName    L"LEMBootMode"

#define Last3rdPartyUEFICAVar  L"Last3rdPartyUEFICA"

#define LENOVO_DM_VARIABLE_GUID \
    { 0xe102c8aa, 0xf10, 0x4a0e, { 0x90, 0xa7, 0xa6, 0xf8, 0x16, 0x8, 0x9b, 0xb7 } }

#define DustFilterAlertSupportedVarName      L"DustFilterAlertSupportedVar"             //DUST_FILTER_ALERT_SUPPORTED
//#define DustFilterAlertCurrentTimeVarName    L"DustFilterAlertCurrentTimeVar"
#define DustFilterAlertLastTimeVarName       L"DustFilterAlertLastTimeVar"              //EFI_TIME
#define DustFilterAlertTotalTimeVarName      L"DustFilterAlertTotalTimeVar"             //UINT64    //Seconds

extern  EFI_GUID    gLenovoDmVariableGuid;
extern  EFI_GUID    gLenovoSkipSAPAMLockGuid;

#define LEMPrintedSataDynamicSetup    L"LEMHddSecSetup"

////////////////////////////////////////////////////////////////////////////////
/*//////////////////////////////////////////////////////////////////////////////
//	              Variable Structure Definition.                             ///
*///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#pragma pack(1)

//Manufacture mode
typedef struct{
    UINT8   ManufactureMode;
}SMBIOS_MANUFACTURE_MODE;


//Random Number Variable Structure 
#define RANDOM_NUMBER_LEN  32        //8    //DO NOT MODIFY !!!

typedef struct {
    UINT8  LemRn[RANDOM_NUMBER_LEN];
} LEM_RANDOM_NUMBER;

//
//Public the Port present var definiton
//Guid will use globle guid
typedef struct {
    UINT8  Present[MAX_SATAPORT_NUMBER];
} PORT_PRESENT_VAR;

//
//Public the Port present var definiton
typedef struct {
    UINT8  Present;
    BOOLEAN M2Slot;
} PCIE_PORT;
//Guid will use globle guid
typedef struct {
    PCIE_PORT  Port[MAX_PCIE_SOLT_NUMBER];
    BOOLEAN AutoDetect;
} PCIE_PORT_PRESENT_VAR;

typedef struct {
    UINT8  Num;
} PCIE_DEVICE_TOTAL_NUM_VAR;

#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1) || (defined VmdVrocWrapper_SUPPORT && VmdVrocWrapper_SUPPORT == 1)
typedef struct {
    UINT8  Present[MAX_VMD_NUMBER];
} VMD_PRESENT_VAR;

typedef struct {
    UINT8  Present;
    UINT8  Num;
} VMD_NVME_DEVICE_TOTAL_NUM_VAR;
#endif

//Public the lenovo product type var defintion.
//GUID and Name as up definiton.
typedef struct {
    UINT8   ProductType;  ///0:TPG 1:IPG 2:IPG-YT
}LEM_PRODUCT_TYPE;


//Public the ESC key pressed Var sturcture definition.
//GUID and Name as up definiton.
typedef struct {
    UINT8   ESCKeyPressFlag;
} ESCKEYPRESS_FLAG;

///Public the Lenovo EDU support Var structure, Use Lenovo Global guid
///GUID and Name as up definiton.
typedef struct {
    UINT8   EduSupportFlag;
} LEM_EDU_SUPPORT;

typedef struct{
    UINT8   Supported;
}DUST_FILTER_ALERT_SUPPORTED;

//var 1
typedef struct
{
    UINT8 Value[16];
} EX_PRIMARY_BOOT_SEQUENCE;

typedef struct
{
    UINT8 Value[16];
} EX_ERROR_BOOT_SEQUENCE;

typedef struct
{
    UINT8 Value[16];
} EX_AUTOMATIC_BOOT_SEQUENCE;

typedef struct
{
    UINT8 Value[16];
} EX_MANUFACTURE_BOOT_SEQUENCE;

//
typedef struct
{
    UINT8 Value[16];
} EX_PRIMARY_BOOT_ORDER;

typedef struct
{
    UINT8 Value[16];
} EX_DISABLED_PRIMARY_BOOT_ORDER;       
        
// Item 2
typedef struct
{
    UINT8 Value[16];
} EX_ERROR_BOOT_ORDER;

typedef struct
{
    UINT8 Value[16];
} EX_DISABLED_ERROR_BOOT_ORDER;

// Item 3
typedef struct
{
    UINT8 Value[16];
} EX_AUTOMATIC_BOOT_ORDER;

typedef struct
{
    UINT8 Value[16];
} EX_DISABLED_AUTOMATIC_BOOT_ORDER;

        // Item 4
typedef struct
{
    UINT8 Value[16];
} EX_MANUFACTURE_BOOT_ORDER;

typedef struct
{
    UINT8 Value[16];
} EX_DISABLED_MANUFACTURE_BOOT_ORDER;
        
#if (SmbiosMFG_SUPPORT) 
typedef struct{
    UINT8            MfgFlag;
} SMBIOS_MFG_TRIANGLE;
#endif

#define LemPcieNvmeDevVarName      L"LemPcieNvmeDevVar"
typedef struct {
    UINT8   Num;
}LEM_PCIE_NVME_DEV;

//#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
typedef struct {
    UINT8 DefaultTpmHWPresent;
    UINT8 KillTPMFlag;
}TPMDefaultSettingStruct;

typedef struct {
    BOOLEAN TriggerSMIFlag;
    UINT8 TCGSecurityDevice;
    UINT8 SecurityChipStatus;
    UINT8 HwSwitchFlag;//1-dTPM,2-fTPM
    UINT8 FwSwitchFlag;//1-dTPM1.2,2-dTPM2.0
}TpmSwitchCommandVariableSturct;
//#endif

#define AmiSetupFormSetVarName      L"AmiSetupFormSetVar"
typedef struct{
    UINT8   Show;
} AMI_SETUP_FORMSET_VAR;

#define LemSetupMFGDoneVarName      L"LemSetupMFGDoneVar"
typedef struct{
    UINT8   MFGDone;
} LEM_SETUP_MFGDONE;

#define DefaultUefiCaInDbVarName      L"DefaultUefiCaInDbVar"
typedef struct{
    UINT8   Present;
} DEFAULT_UEFI_CA_PRESENT;

typedef struct {
        UINT8   ELOG_HIDE_FLAG;
}SYS_EVT_LOG_STYLE;

typedef struct {
    UINT8   CurrentState;
    UINT8   PageHidden;
} COMPUTRACE_STATE;

//Absolute
//gAbtSetupGuid
#define ABT_SETUP_DATA_GUID \
        {0xc7f83eaa, 0xbde5, 0x49aa, { 0xaf, 0x79, 0x85, 0x3f, 0xc0, 0x54, 0xe9, 0xab } }

//ABT_SETUP_DATA.Option
#define ABT_SETUP_VAR_OPTION_DISABLED       0
#define ABT_SETUP_VAR_OPTION_ENABLED        1
#define ABT_SETUP_VAR_OPTION_PERM_DISABLED  2

// Variable Attributes NV+BS
typedef struct{
    UINT8 Option;
    UINT8 Activated;
    UINT8 LoadLegacy;
    UINT8 Reserved;
} ABT_SETUP_DATA;

#define COMPUTRACE_DATA_GUID \
        {0x876d743c, 0xbde3, 0x4d77, { 0xa2, 0x4f, 0x14, 0xa0, 0x60, 0x6e, 0x8f, 0xf8 } }
typedef struct{
      UINT8 Flag; //1: Active 0:not Active
      UINT8 OptionState; //0:Disable 1:Enable 2: Permanently Disable
      UINT8 Reserved2;
      UINT8 Reserved3;
  } COMPUTRACE_DATA;
  
#define COMPUTRACE_GET_STATE_GUID \
       {0x7fe37e82, 0x0b08, 0x451e, { 0xa2, 0xfe, 0xd8, 0x74, 0x86, 0xae, 0x27, 0x84 } }
typedef struct{
        UINT8 GetOptionState; 
        UINT8 Reserved;
  } COMPUTRACE_GET_STATE;
  

typedef struct {
        UINT8   CNRomholeLogoType;
}ROM_HOLE_LOGO_STYLE;
//LEM_Customized_PostLogo_MOD >>
typedef struct {
  CHAR16 LogoPath[200];
  UINT8 LogoCap;
  UINT8 LogoCtrl;
  BOOLEAN PCMgt;
} LNV_OEMLOGO_DATA;

typedef struct {
  UINT64 BiosHashKey;
  UINT8 AppConfirmKey[32];
} LNV_OEMLOGO_SECURITY;
//LEM_Customized_PostLogo_MOD <<

#define LEMDevicePrintedVarName      L"LEMDevicePrintedVar"
typedef struct {
  UINT8 CpuFan1;
  UINT8 CpuFan2;
  UINT8 SystemFan1;
  UINT8 SystemFan2;
  UINT8 AuxFan1;
  UINT8 AuxFan2;
  UINT8 FrontFan1;
  UINT8 FrontFan2;
  UINT8 RearFan1;
  UINT8 RearFan2;
  UINT8 OddFan1;
  UINT8 OddFan2;
  UINT8 DimmFan1;
  UINT8 DimmFan2;
} LEM_DEVICE_PRINTED_VAR;

#define LEMPostFlagSetupDataVarName      L"LEMPostFlagSetupData"
#define LEMConfigureUsbBootMailBoxVarName   L"LEMConfigureUsbBootMailBoxVar"
#define LEMConfigureUsbBootVarName          L"LEMConfigureUsbBootVar"


//CLR_CMOS (DXE begin) will check the variable status
//BUT IDE/AHCI/NVMe Binding driver dispatched at BDS phase
//means need keep last power cycle VAR status, then CLR_CMOS can Get Var success 
#define LNV_ANYPSWPRESENT_VARATTRIBUTES    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS
#define LnvAnyPasswordPresentVarName      L"LnvAnyPasswordPresentVar"
typedef struct {
    UINT8  Present; //default 0
    UINT8  HddPasswordPresent;
} LNV_ANY_PASSWORD_PRESENT; //SVP/SMP/PAP/HDP be set

extern  EFI_GUID    gLenovoPasswordUpdateGuid;


// (Module name) Pap Pop

//DataType  : UINT8
//Value     : 1 
//            0 / variable not found
#define LnvWfuRequireSvpVarName      L"LnvWfuRequireSvpVar" //Windows Firmware Update Require SVP
#define LNV_WFU_REQUIRE_SVP_VAR_ATTRIBUTES    EFI_VARIABLE_BOOTSERVICE_ACCESS

// ----------------------------------------------------- //

//GUID : LENOVO_GLOBAL_SMI_FLASH_SAVE_VAR_GUID , gLenovoGlobalSmiFlashSaveVarGuid
#define LenovoMailBoxSecureBootModeVarName   L"LenovoMailBoxSecureBootModeVar"

#define LnvAfterFlashSetSecureBootModeVarName   L"LenovoAfterFlashSetSecureBootModeVar"

#define LENOVO_MAIL_BOX_SIGNATURE  ((('l') | ('m' << 8)) | ((('b') | ('v' << 8)) << 16))   //Lenovo MailBox Variable

#define InvalidSecureBootModeAction     0
#define LenovoRestoreFactoryKeys        1  //Restore Factory Keys            //FORCE_DEFAULT_KEY_2
#define LenovoResetPlatformtoSetupMode  2  //Reset Platform to Setup Mode    //FORCE_SETUP_KEY_2
#define LenovoExitDeployedMode          3  //Exit Deployed Mode              //CLEAR_DEPLOYED_KEY
#define LenovoEnterAuditMode            4  //Enter Audit Mode                //FORCE_AUDIT_KEY
#define LenovoEnterDeployedMode         5  //Enter Deployed Mode             //FORCE_DEPLOYED_KEY

typedef struct {
  UINT32    Signature;
  UINT8     SecureBootModeAction;
  UINT8     Reset;
} LENOVO_MAILBOX_SECURE_BOOT_MODE_VAR;

#define LenovoMailBoxSecureBootDeployedMode     0
#define LenovoMailBoxSecureBootAuditMode        1
#define LenovoMailBoxSecureBootUserMode         2
#define LenovoMailBoxSecureBootSetupMode        3
#define LenovoMailBoxSecureBootForceDefault     4//RestoreKeysSMI_v001
// ----------------------------------------------------- //

//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID >>++
typedef struct {
  UINT8 EDUFlag;
}LEM_DM_VAR;
//EIP576580 [USI][Lenovo-AIO][M90a2] Windows Modern Standby Item default not link Board ID <<++

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __GENERIC_VAR_H__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
