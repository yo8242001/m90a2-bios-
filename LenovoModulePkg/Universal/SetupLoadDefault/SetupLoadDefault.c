//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
// Module specific Includes
#include "Efi.h"
#include <DXE.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\Variable.h>
#include "Setup.h"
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
#include "NVRAM.h"
#include <GenericVar.h>
#include <Guid\OemExBootOrderGuid.h>
#include <OemExBootOrderCommon.h>
#include <Library\LEMPOSTFlagLib.h>
#include <SetupLoadDefaultElinks.h>
#include "AmiSetupVariable.h" //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#ifndef LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH
#define LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH 0x20
#endif
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#pragma pack(1)

typedef struct {
    CHAR16      *Name;
    EFI_GUID    Guid;
    UINTN       Offset;
    UINTN       Length;//<= sizeof(UINT64)
    UINT64      OriginalData;
}LOAD_DEFAULT_KEEP_SPECIAL_ITEM;

typedef struct _LEM_SPECIAL_ITEM_BEFORE_F9{
  UINT8     PasswordEncryptionAlgorithm;
  UINT8     OsOptimize;
//#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
  UINT8     LEMDeviceGuard;
//  UINT8     LEMCredentialGuard;
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
  UINT8     SecureBootSupport;
  UINT8     DefaultKeyProvision;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
  UINT8     Enable;
  UINT8     Ipv4Pxe;
  UINT8     Ipv6Pxe;
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
  UINT8     TpmDeviceSelection;
  UINT8     LowPowerS0Idle;
  UINT8     TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

  UINT8     PchPcieClockUsageOverride[PCH_MAX_PCIE_CLOCKS]; //EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value.
  
#if defined Computrace_Version && Computrace_Version == 2
  UINT8     ComputraceAction;
#endif
} LEM_SPECIAL_ITEM_BEFORE_F9;

#pragma pack()

typedef VOID (SETUP_LOAD_DEFAULT_LIST) (VOID);
extern SETUP_LOAD_DEFAULT_LIST BEFORE_SETUP_LOAD_DEFAULT_LIST EndOfBeforeSetupLoadDefaultList;
extern SETUP_LOAD_DEFAULT_LIST AFTER_SETUP_LOAD_DEFAULT_LIST EndOfAfterSetupLoadDefaultList;
SETUP_LOAD_DEFAULT_LIST* BeforeSetupLoadDefault[] = {BEFORE_SETUP_LOAD_DEFAULT_LIST NULL};
SETUP_LOAD_DEFAULT_LIST* AfterSetupLoadDefault[] = {AFTER_SETUP_LOAD_DEFAULT_LIST NULL};

//items in below table will be restore after CLR_CMOS load default
//project can add the items needed
LOAD_DEFAULT_KEEP_SPECIAL_ITEM SetupLoadDefaultSpecialItems[] = {
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, Serial_Num_Style), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, CustomPasswordMode), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, MaxPasswordRetry), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, PasswordChangeTime), sizeof(UINT8), 0},
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, NOLSwitch), sizeof(UINT8), 0},
#endif
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, OsOptimize), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LEMDeviceGuard), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LEMCredentialGuard), sizeof(UINT8), 0},
//        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, CsmSupport), sizeof(UINT8), 0},
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, TseEsaSwitch), sizeof(UINT8), 0},
#endif
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
//        {L"SecureBootSetup", SECURITY_FORM_SET_GUID, EFI_FIELD_OFFSET(SECURE_BOOT_SETUP_VAR, SecureBootSupport), sizeof(UINT8), 0},
//        {L"SecureBootSetup", SECURITY_FORM_SET_GUID, EFI_FIELD_OFFSET(SECURE_BOOT_SETUP_VAR, DefaultKeyProvision), sizeof(UINT8), 0},
#endif
        
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Enable), sizeof(UINT8), 0},
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Ipv4Pxe), sizeof(UINT8), 0},
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Ipv6Pxe), sizeof(UINT8), 0},
#endif
        
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AccessSecuritySettings), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AccessSMP), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AllowPPResetSVP), sizeof(UINT8), 0},
        
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, SetStrongPassword), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, SetMinimumPasswordLength), sizeof(UINT8), 0},
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, KeyboardSelection), sizeof(UINT16), 0},
#endif
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, SataInterfaceMode), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, RstPcieRemapEnabled[20]), sizeof(UINT8), 0}, 
        {L"AmiWrapperSetup", AMI_WRAPPER_SETUP_GUID, EFI_FIELD_OFFSET(AMI_WRAPPER_SETUP, TpmDeviceSelection), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LowPowerS0Idle), sizeof(UINT8), 0}, 
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, TpmHWPresent), sizeof(UINT8), 0},
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
        
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. >>
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[0]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[1]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[2]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[3]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[5]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[8]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[9]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[10]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[11]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[12]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[13]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[14]), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, PchPcieClockUsageOverride[15]), sizeof(UINT8), 0},
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. <<
        
//****** DO NOT WRITE BELOW THIS LINE *******
        {NULL, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 0, 0}   //End
};

LEM_SPECIAL_ITEM_BEFORE_F9 *LEMSpecialItemBeforeF9 = NULL;
LNV_ANY_PASSWORD_PRESENT LnvAnyPasswordPresent;

#if defined Computrace_Version && Computrace_Version == 2
    COMPUTRACE_GET_STATE    CptGetState;
    EFI_GUID                CptGetStateGuid    = COMPUTRACE_GET_STATE_GUID;
    UINT32                  CptGetStateAtt=0;
#endif
/**
    Store Setup Load Default Special Items

    @param CHAR16 *VariableName
    @param EFI_GUID *VendorGuid
    @param VOID *Data
    
    @retval VOID
    
**/
VOID
StoreLEMSetupLoadDefaultSpecialItems(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN VOID *Data
)
{
    UINTN           i = 0;
    UINT8           *Temp8 = (UINT8 *)Data;
    EFI_GUID        gSetupGuid = SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    EFI_GUID        MeSetupGuid = ME_SETUP_GUID;
    EFI_GUID        AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
    EFI_GUID        PchSetupGuid = PCH_SETUP_GUID; //EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. 
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    EFI_GUID        gSecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    EFI_GUID        gNetworkStackGuid = NETWORK_STACK_GUID;
#endif
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] StoreLEMSetupLoadDefaultSpecialItems entry \n")) ;
    
    for(i=0; SetupLoadDefaultSpecialItems[i].Name; i++){
        if((!MemCmp(VariableName, SetupLoadDefaultSpecialItems[i].Name, Wcslen(SetupLoadDefaultSpecialItems[i].Name))) &&
           (!MemCmp(VendorGuid, &SetupLoadDefaultSpecialItems[i].Guid, sizeof(EFI_GUID)))
          )
        {
            MemCpy(&SetupLoadDefaultSpecialItems[i].OriginalData, &Temp8[SetupLoadDefaultSpecialItems[i].Offset], SetupLoadDefaultSpecialItems[i].Length);
        }
    }
    
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    if(LEMSpecialItemBeforeF9 != NULL)
    {
    if( (!MemCmp(VariableName, L"Setup", Wcslen(L"Setup"))) &&
        (!MemCmp(VendorGuid, &gSetupGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->OsOptimize     = ((SETUP_DATA*)Temp8)->OsOptimize;
        LEMSpecialItemBeforeF9->LEMDeviceGuard = ((SETUP_DATA*)Temp8)->LEMDeviceGuard;
        LEMSpecialItemBeforeF9->LowPowerS0Idle = ((SETUP_DATA*)Temp8)->LowPowerS0Idle;   
        LEMSpecialItemBeforeF9->TpmHWPresent = ((SETUP_DATA*)Temp8)->TpmHWPresent;
        LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm = ((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm;
#if defined Computrace_Version && Computrace_Version == 2
        LEMSpecialItemBeforeF9->ComputraceAction = ((SETUP_DATA*)Temp8)->ComputraceAction;
#endif
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 OsOptimize = %x, LEMDeviceGuard = %x, PasswordEncryptionAlgorithm = %x \n, LowPowerS0Idle = %x \n",
                         LEMSpecialItemBeforeF9->OsOptimize,
                         LEMSpecialItemBeforeF9->LEMDeviceGuard,
                         LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm,
						 LEMSpecialItemBeforeF9->LowPowerS0Idle)) ;
    }
        if( (!MemCmp(VariableName, L"AmiWrapperSetup", Wcslen(L"AmiWrapperSetup"))) &&
            (!MemCmp(VendorGuid, &AmiWrapperSetupGuid, sizeof(EFI_GUID)))
       )
       {
          LEMSpecialItemBeforeF9->TpmDeviceSelection     = ((AMI_WRAPPER_SETUP*)Temp8)->TpmDeviceSelection;
        
          LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 TpmDeviceSelection = %x\n",
                       LEMSpecialItemBeforeF9->TpmDeviceSelection
                      )) ;
       }

//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. >>
        if((!MemCmp(VariableName, L"PchSetup", Wcslen(L"PchSetup"))) &&
              (!MemCmp(VendorGuid, &PchSetupGuid, sizeof(EFI_GUID)))
            )
            {
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[0]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[0];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[1]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[1];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[2]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[2];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[3]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[3];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[5]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[5];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[8]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[8];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[9]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[9];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[10]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[10];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[11]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[11];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[12]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[12];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[13]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[13];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[14]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[14];
                LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[15]   = ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[15];
            }
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. <<

#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if((!MemCmp(VariableName, L"SecureBootSetup", Wcslen(L"SecureBootSetup"))) &&
      (!MemCmp(VendorGuid, &gSecureBootGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->SecureBootSupport   = ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport;
        LEMSpecialItemBeforeF9->DefaultKeyProvision = ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 SecureBootSupport = %x, DefaultKeyProvision = %x \n",
                         LEMSpecialItemBeforeF9->SecureBootSupport,
                         LEMSpecialItemBeforeF9->DefaultKeyProvision)) ;
    }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1

#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if((!MemCmp(VariableName, L"NetworkStackVar", Wcslen(L"NetworkStackVar"))) &&
       (!MemCmp(VendorGuid, &gNetworkStackGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->Enable  = ((NETWORK_STACK*)Temp8)->Enable;
        LEMSpecialItemBeforeF9->Ipv4Pxe = ((NETWORK_STACK*)Temp8)->Ipv4Pxe;
        LEMSpecialItemBeforeF9->Ipv6Pxe = ((NETWORK_STACK*)Temp8)->Ipv6Pxe;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 Enable = %x, Ipv4Pxe = %x, Ipv6Pxe = %x \n",
                         LEMSpecialItemBeforeF9->Enable,
                         LEMSpecialItemBeforeF9->Ipv4Pxe,
                         LEMSpecialItemBeforeF9->Ipv6Pxe)) ;
    }
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    } //LEMSpecialItemBeforeF9 != NULL
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
   
    return;
}

/**
    Restore Setup Load Default Special Items

    @param CHAR16 *VariableName
    @param EFI_GUID *VendorGuid
    @param VOID *Data
    
    @retval VOID
    
**/
VOID
RestoreLEMSetupLoadDefaultSpecialItems(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN VOID *Data
)
{
    UINTN           i = 0;
    UINT8           *Temp8 = (UINT8 *)Data;
    EFI_GUID        gSetupGuid = SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    EFI_GUID        MeSetupGuid = ME_SETUP_GUID;
    EFI_GUID        AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
    EFI_GUID        PchSetupGuid = PCH_SETUP_GUID; //EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. 
	
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    EFI_GUID        gSecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    EFI_GUID        gNetworkStackGuid = NETWORK_STACK_GUID;
#endif
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RestoreLEMSetupLoadDefaultSpecialItems entry \n")) ;
    
    for(i=0; SetupLoadDefaultSpecialItems[i].Name; i++){
        if((!MemCmp(VariableName, SetupLoadDefaultSpecialItems[i].Name, Wcslen(SetupLoadDefaultSpecialItems[i].Name))) &&
           (!MemCmp(VendorGuid, &SetupLoadDefaultSpecialItems[i].Guid, sizeof(EFI_GUID)))
          )
        {
            MemCpy(&Temp8[SetupLoadDefaultSpecialItems[i].Offset], &SetupLoadDefaultSpecialItems[i].OriginalData, SetupLoadDefaultSpecialItems[i].Length);
        }
    }
    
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
    
    
    //Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
    //Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
    //2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    if(LEMSpecialItemBeforeF9 != NULL){    
        if ((!MemCmp(VariableName,L"AmiWrapperSetup", Wcslen(L"AmiWrapperSetup"))) && 
           (!MemCmp(VendorGuid, &AmiWrapperSetupGuid,sizeof(EFI_GUID)))
        )
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore MeSetup \n")) ;
            ((AMI_WRAPPER_SETUP*)Temp8)->TpmDeviceSelection = LEMSpecialItemBeforeF9->TpmDeviceSelection;
        }

//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. >>          
            if ((!MemCmp(VariableName,L"PchSetup", Wcslen(L"PchSetup"))) && 
               (!MemCmp(VendorGuid, &PchSetupGuid,sizeof(EFI_GUID)))
            )
            {
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[0] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[0];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[1] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[1];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[2] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[2];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[3] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[3];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[5] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[5];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[8] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[8];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[9] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[9];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[10] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[10];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[11] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[11];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[12] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[12];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[13] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[13];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[14] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[14];
                ((PCH_SETUP*)Temp8)->PchPcieClockUsageOverride[15] = LEMSpecialItemBeforeF9->PchPcieClockUsageOverride[15];
            } 
//EIP576561 [USI][Lenovo-AIO][M90a-2] FPT fresh Bios preset value is inconsistent with F9 Load Default Bios preset value. <<			  
		
    if((!MemCmp(VariableName, L"Setup", Wcslen(L"Setup"))) &&
       (!MemCmp(VendorGuid, &gSetupGuid, sizeof(EFI_GUID)))
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    Restore Setup \n")) ;
        
        if(LnvAnyPasswordPresent.Present)
        {
            ((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm = LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm;
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore PasswordEncryptionAlgorithm %x \n" ,((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm)) ;
        }
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        ((SETUP_DATA*)Temp8)->LowPowerS0Idle = LEMSpecialItemBeforeF9->LowPowerS0Idle;
        ((SETUP_DATA*)Temp8)->TpmHWPresent = LEMSpecialItemBeforeF9->TpmHWPresent;
 //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
         
#if defined Computrace_Version && Computrace_Version == 2
        if(LEMSpecialItemBeforeF9->ComputraceAction == 2){// keep Permanently disable status
        ((SETUP_DATA*)Temp8)->ComputraceAction =LEMSpecialItemBeforeF9->ComputraceAction;
      }
#endif   
        
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
        if(LEMSpecialItemBeforeF9->LEMDeviceGuard)//Enabled
        {
            ((SETUP_DATA*)Temp8)->OsOptimize = 1;
        }
        else//Disabled
        {
            
        }
        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->CsmSupport = 0;
            ((SETUP_DATA*)Temp8)->BootOptionFilter = 2;//Boot Mode = UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            //((SETUP_DATA*)Temp8)->STARTUP_OPTKEYDISP = 0;//Option Keys Display = Disabled
        }
        else//Disabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->CsmSupport = 1;
            ((SETUP_DATA*)Temp8)->BootOptionFilter = 0;  //Boot Mode = Auto
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->LNVBootPriority = 0; // Boot Priority = UEFI First
            //((SETUP_DATA*)Temp8)->STARTUP_OPTKEYDISP = 1;//Option Keys Display = Enabled
        }
#endif  //#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
        
        ((SETUP_DATA*)Temp8)->EnableDptf = 1;	//EIP594789 [USI][Lenovo-AIO][M90a-2] After F9 Key load default, BIOS Item "Intel DPTF Support" is disabled.
    }
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if((!MemCmp(VariableName, L"SecureBootSetup", Wcslen(L"SecureBootSetup"))) &&
      (!MemCmp(VendorGuid, &gSecureBootGuid, sizeof(EFI_GUID)))
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    Restore SecureBootSetup \n")) ;
        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport = 1;
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision = LEMSpecialItemBeforeF9->DefaultKeyProvision;
        }
        else//Disabled
        {
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport = 0;
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision = LEMSpecialItemBeforeF9->DefaultKeyProvision;
        }
    }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if((!MemCmp(VariableName, L"NetworkStackVar", Wcslen(L"NetworkStackVar"))) &&
       (!MemCmp(VendorGuid, &gNetworkStackGuid, sizeof(EFI_GUID)))
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    Restore NetworkStackVar \n")) ;
/*        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
            ((NETWORK_STACK*)Temp8)->Enable = 1;
            ((NETWORK_STACK*)Temp8)->Ipv4Pxe = 1;
            ((NETWORK_STACK*)Temp8)->Ipv6Pxe = 1;
        }
        else//Disabled
        {
            //F9 behavior: 
            //Keep as the current  setting when OS Optimized Defaults is disabeld.
            ((NETWORK_STACK*)Temp8)->Enable = LEMSpecialItemBeforeF9->Enable;
            ((NETWORK_STACK*)Temp8)->Ipv4Pxe = LEMSpecialItemBeforeF9->Ipv4Pxe;
            ((NETWORK_STACK*)Temp8)->Ipv6Pxe = LEMSpecialItemBeforeF9->Ipv6Pxe;
        }
*/
    }
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    } //LEMSpecialItemBeforeF9 != NULL
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
     
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
    
    return;
}

/**
    Get Special Item Data

    @param VOID
    
    @retval VOID
    
**/
VOID 
GetLEMSpecialItemDatas
(
        VOID
)
{
    EFI_STATUS                  Status;
    UINT32                      Attr;
    UINTN                       VariableNameSize = LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH, OldVariableNameSize;
    NVAR                        *pDefaultsBuffer = NULL;
    NVRAM_STORE_INFO            NvStore;
    CHAR16*                     VariableName = NULL;
    EFI_GUID                    VendorGuid;
    UINT32                      Attributes = 0;
    UINTN                       DataSize = 0;
    VOID*                       DataBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetLEMSpecialItemDatas start \n" )) ;
    
    //Update variable Defaults data, use for load default.
    DataSize = 0;
    Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
    if(!EFI_ERROR(Status)) return;
    
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, DataSize, &pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
        
        Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
    }
    
    NvStore.NvramAddress = (UINT8*)pDefaultsBuffer;
    NvStore.NvramSize = DataSize;
    NvInitInfoBuffer(
        &NvStore,
        0,
        NVRAM_STORE_FLAG_NON_VALATILE
        ,NULL
    );
    Status = pBS->AllocatePool(EfiBootServicesData, VariableNameSize, &VariableName);
    OldVariableNameSize = VariableNameSize;
    VariableName[0] = L'\0';
    
    do
    { 
        Status = NvGetNextVariableName2(
                     &VariableNameSize, 
                     VariableName, 
                     &VendorGuid,
                     1, 
                     &NvStore,
                     0,
                     FALSE
                 );
        if (EFI_NOT_FOUND == Status) break;
        
        else if (EFI_BUFFER_TOO_SMALL == Status)
        {
            CHAR16*     OldVariableName = VariableName;
            
            Status = pBS->AllocatePool(EfiBootServicesData, VariableNameSize, &VariableName);
            if(EFI_ERROR(Status)) break;
            MemCpy(VariableName, OldVariableName, OldVariableNameSize);
            pBS->FreePool(OldVariableName);
            OldVariableNameSize = VariableNameSize;
            continue;
        }
        else if(EFI_SUCCESS == Status)
        {
            DataSize = 0;
            Status = pRS->GetVariable(
                              VariableName,
                              &VendorGuid,
                              NULL,
                              &DataSize,
                              DataBuffer
                          );
            if (EFI_BUFFER_TOO_SMALL == Status)
            {
                Status = pBS->AllocatePool(EfiBootServicesData, DataSize, &DataBuffer);
                if(EFI_ERROR(Status))
                {
                    LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                    break;
                }
                
                Status = pRS->GetVariable(
                        VariableName,
                        &VendorGuid,
                        NULL,
                        &DataSize,
                        DataBuffer);
                LEM_DEBUG (( DEBUG_INFO , "[LEM] GetVariable %S %r \n",VariableName,Status )) ;
                if(!EFI_ERROR(Status)){
                    StoreLEMSetupLoadDefaultSpecialItems(VariableName, &VendorGuid, DataBuffer);
                }
                
                if(DataBuffer) pBS->FreePool(DataBuffer);
            }
            
            VariableNameSize = OldVariableNameSize;
            Status = EFI_SUCCESS;   //re-init
        }
        else break;
    }while (1);
    
    if(VariableName) pBS->FreePool(VariableName);
    if(pDefaultsBuffer) pBS->FreePool(pDefaultsBuffer);
}

/**
    SetVariable To StdDefaults

    @param VOID
    
    @retval VOID
    
**/
VOID 
SetVariableToStdDefaults
(
        VOID
)
{
    EFI_STATUS                  Status;
    UINT32                      Attr;
    UINTN                       VariableNameSize = LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH, OldVariableNameSize;
    NVAR                        *pDefaultsBuffer = NULL;
    NVRAM_STORE_INFO            NvStore;
    CHAR16*                     VariableName = NULL;
    EFI_GUID                    VendorGuid;
    UINT32                      Attributes = 0;
    UINTN                       DataSize = 0;
    VOID*                       DataBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetVariableToStdDefaults start \n" )) ;
    
    //Update variable Defaults data, use for load default.
    DataSize = 0;
    Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
    if(!EFI_ERROR(Status)) return;
    
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, DataSize, &pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
        
        Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
    }
    
    NvStore.NvramAddress = (UINT8*)pDefaultsBuffer;
    NvStore.NvramSize = DataSize;
    NvInitInfoBuffer(
        &NvStore,
        0,
        NVRAM_STORE_FLAG_NON_VALATILE
        ,NULL
    );
    Status = pBS->AllocatePool(EfiBootServicesData, VariableNameSize, &VariableName);
    OldVariableNameSize = VariableNameSize;
    VariableName[0] = L'\0';
    
    do
    { 
        Status = NvGetNextVariableName2(
                     &VariableNameSize, 
                     VariableName, 
                     &VendorGuid,
                     1, 
                     &NvStore,
                     0,
                     FALSE
                 );
        
        if (EFI_BUFFER_TOO_SMALL == Status)
        {
            CHAR16*     OldVariableName = VariableName;
            
            Status = pBS->AllocatePool(EfiBootServicesData, VariableNameSize, &VariableName);
            if(EFI_ERROR(Status))
            {
                LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                break;
            }
            MemCpy(VariableName, OldVariableName, OldVariableNameSize);
            pBS->FreePool(OldVariableName);
            OldVariableNameSize = VariableNameSize;
            continue;
        }
        
        else if(!MemCmp(VariableName, L"AMITSESetup", Wcslen(L"AMITSESetup")*sizeof(CHAR16))) continue;
        else if(EFI_SUCCESS == Status)
        {
            DataSize = 0;
            Status = NvGetVariable2(
                    VariableName,
                    &VendorGuid,
                    &Attributes,
                    &DataSize,
                    DataBuffer,
                    1,
                    &NvStore
                    );
            if (EFI_BUFFER_TOO_SMALL == Status)
            {
                Status = pBS->AllocatePool(EfiBootServicesData, DataSize, &DataBuffer);
                if(EFI_ERROR(Status))
                {
                    LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                    break;
                }
                Status = NvGetVariable2(
                        VariableName,
                        &VendorGuid,
                        &Attributes,
                        &DataSize,
                        DataBuffer,
                        1,
                        &NvStore
                        );
                if(!EFI_ERROR(Status))
                {
                    RestoreLEMSetupLoadDefaultSpecialItems(VariableName, &VendorGuid, DataBuffer);
                    pRS->SetVariable(
                            VariableName,
                            &VendorGuid,
                            Attributes,
                            DataSize,
                            DataBuffer);
                    LEM_DEBUG (( DEBUG_INFO , "[LEM] SetVariable %S %x %r \n",VariableName,Attributes,Status )) ;
                }
                if(DataBuffer) pBS->FreePool(DataBuffer);
            }
            
            VariableNameSize = OldVariableNameSize;
        }
        else break;
    }while (EFI_NOT_FOUND != Status);
    
    if(VariableName) pBS->FreePool(VariableName);
    if(pDefaultsBuffer) pBS->FreePool(pDefaultsBuffer);
}

/**
    Boot Sequence Load Default

    @param VOID
    
    @retval VOID
    
**/
VOID 
LEMBootSequenceLoadDefault
(
        VOID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
    CHAR16                      *OemExBootOrderItemVar[] = {ExPrimaryBootOrderVarName, ExErrorBootOrderVarName,ExAutoMaticBootOrderVarName,ExManufactureBootOrderVarName};
    CHAR16                      *DefaultOemExBootOrderItemVar[] = {ExDefaultPrimayBootSeqVarName, ExDefaultErrorBootSeqVarName,ExDefaultAutoMaticBootSeqVarName,ExDefaultManufactureBootSeqVarName};
    BOOT_ORDER_ITEM             *DefaultBootOrderBuffer = NULL;
    UINTN                       i = 0, DefaultExBootOrderSize=0;
    
    
    for (i = 0; i < OEM_EX_BOOT_ORDER_NUMBER; i++){
        DefaultExBootOrderSize = 0;
        Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[i],
                        &gExBootManagerGuid,
                        NULL,
                        &DefaultExBootOrderSize,
                        NULL
                      );
        if(Status == EFI_BUFFER_TOO_SMALL){
            Status = pBS->AllocatePool(EfiBootServicesData, DefaultExBootOrderSize, &DefaultBootOrderBuffer);
            if(!EFI_ERROR(Status)) {
                Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[i],
                                &gExBootManagerGuid,
                                NULL,
                                &DefaultExBootOrderSize,
                                DefaultBootOrderBuffer
                            );
                if(!EFI_ERROR(Status)){
                    Status = pRS->SetVariable(OemExBootOrderItemVar[i],
                                    &gExBootManagerGuid,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    DefaultExBootOrderSize,
                                    DefaultBootOrderBuffer
                                );
                }
            }
            pBS->FreePool(DefaultBootOrderBuffer);
        }
    }
#endif //OemExBootOrderModule_SUPPORT
    
    return;
}

/**
    SetupLoadDefault Entry Point

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupLoadDefaultEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      LEMBootMode = 0;
    UINT8                       SetupDataChecksumErrorFlag = 0;
    UINTN                       VariableSize = 0;
    BOOLEAN                     sSetupLoadDefault = FALSE;
    UINTN                       i = 0;
    UINTN                       ComputraceSize=0;
        
    InitAmiLib(ImageHandle,SystemTable);
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetupLoadDefaultEntryPoint start \n" )) ;
    
    LEMBootMode = GetLEMBootMode();
    
    IoWrite8(0x72,CMOS_LOAD_DEFAULT_FLAG);
    if(IoRead8(0x73) == CMOS_LOAD_DEFAULT_FLAG){
        sSetupLoadDefault = TRUE;
        
        //Only IsRecovery set CMOS_LOAD_DEFAULT_FLAG
        VariableSize = sizeof(UINT8);
        Status = pRS->GetVariable( LemSetupCheckSumErrorFlagVarName,
                          &gLenovoGlobalVariableGuid,
                          NULL,
                          &VariableSize,
                          &SetupDataChecksumErrorFlag);
        if(!EFI_ERROR(Status)){
            Status = pRS->SetVariable(
                              LemSetupCheckSumErrorFlagVarName,
                              &gLenovoGlobalVariableGuid,
                              VARATTRIBUTES_NV_BS,
                              0,
                              NULL);
        }
    }
    
    LEM_DEBUG (( DEBUG_INFO , "[LEM] LEMBootMode %x, sSetupLoadDefault %x \n",LEMBootMode, sSetupLoadDefault )) ;
    if(LEMBootMode != BOOT_ON_FLASH_UPDATE && LEMBootMode != BOOT_IN_RECOVERY_MODE){
        
        if(sSetupLoadDefault){
            
            IoWrite8(0x72,CMOS_LOAD_DEFAULT_FLAG);
            IoWrite8(0x73, 0x00);
            
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_SPECIAL_ITEM_BEFORE_F9), &LEMSpecialItemBeforeF9);
            if(EFI_ERROR(Status))
            {
                LEM_DEBUG (( DEBUG_VERBOSE , "  Error !!! AllocatePool LEMSpecialItemBeforeF9 %r \n",Status)) ;
                return Status;
            }
            
            VariableSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
            LnvAnyPasswordPresent.Present = 0;
            Status = pRS->GetVariable( LnvAnyPasswordPresentVarName,
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &LnvAnyPasswordPresent );
            LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable %r LnvAnyPasswordPresent %x \n",Status, LnvAnyPasswordPresent.Present)) ;
            
            for (i = 0; BeforeSetupLoadDefault[i] != NULL; BeforeSetupLoadDefault[i++]()); 
            
#if LEM_DEBUG_ENABLE
            LEM_DEBUG (( DEBUG_VERBOSE , "  list SetupLoadDefaultSpecialItems table \n")) ;
            for(i=0; SetupLoadDefaultSpecialItems[i].Name; i++)
            {
                LEM_DEBUG (( DEBUG_INFO , "  SetupLoadDefaultSpecialItems[%d] %S \n",i, SetupLoadDefaultSpecialItems[i].Name )) ;
            }
#endif
            
            GetLEMSpecialItemDatas();
            
#if defined Computrace_Version && Computrace_Version == 2
            ComputraceSize = sizeof(COMPUTRACE_GET_STATE);
            Status = pRS->GetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              &CptGetStateAtt,
                              &ComputraceSize, 
                              &CptGetState);
            LEM_ABT_DEBUG((DEBUG_ERROR, "CLR_CMOS get CptGetState %r, %x\n", Status,CptGetState.GetOptionState));
    
            if(LEMSpecialItemBeforeF9->ComputraceAction == 0){// if computrace is disable, need loaddefault to enable 
              CptGetState.GetOptionState = LEM_SETUP_DEFAULT_COMPUTRACE_SET;
              Status = pRS->SetVariable(L"CptGetState", 
                                      &CptGetStateGuid, 
                                      CptGetStateAtt,
                                      ComputraceSize, 
                                      &CptGetState);
              LEM_ABT_DEBUG ((DEBUG_VERBOSE, "Set CptGetState : %r\n",Status));
           }  
#endif
   
#if LEM_DEBUG_ENABLE
            for(i=0; SetupLoadDefaultSpecialItems[i].Name; i++)
            {
                LEM_DEBUG (( DEBUG_INFO , "  SetupLoadDefaultSpecialItems[%d] %S, OriginalData = %x \n",i, SetupLoadDefaultSpecialItems[i].Name,SetupLoadDefaultSpecialItems[i].OriginalData )) ;
            }
#endif
            
            SetVariableToStdDefaults();
            LEMBootSequenceLoadDefault();
            
            for (i = 0; AfterSetupLoadDefault[i] != NULL; AfterSetupLoadDefault[i++]());
            
            pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
            EFI_DEADLOOP();
        }
    }
    
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
