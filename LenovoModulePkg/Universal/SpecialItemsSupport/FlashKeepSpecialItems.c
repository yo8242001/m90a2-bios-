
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
// $Header:\Universal\SpecialItemsSupport\FlashKeepSpecialItems.c
//
// $Revision: 1 $
//
// $Date: 2014/4/15 15:42:37 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SpecialItemsSupport\FlashKeepSpecialItems.c $
//
// 1. 2014/4/15 15:42:56	
// 
/**
    Name: FlashKeepSpecialItems.c
    Description: 
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <token.h>
#include <GenericVar.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Protocol/RomHoleReplacementProtocol.h>
#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg/Include/SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
#include "AmiModulePkg/SecureBoot/SecureBoot.h"
#endif
#endif
#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
#include <NetworkStackSetup.h>
#endif
#include <Library/LEMNvramLib.h>
#include <Protocol/SetupItemLinkageProtocol.h>

#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
#include <AmiModulePkg/Ofbd/Ofbd.h>
#endif
#include <GenericVar.h>
#include <OemExBootOrderCommon.h>
#include <Library/PrintLib.h>
#include <..\ExBootSequence\ExBootSequenceCommon.h>
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
#include <Include/SetupVariable.h>
ME_SETUP                gMeSetup; 
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
UINTN ExBootVarSize = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
UINTN ExExcludeBootItemVarSize = 0;
UINT32 Attribute=0;
UINT8 *ExExcludeBootItemVar = NULL;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
EX_BOOT_SEQUENCE_ITEM *BuckupExPrimaryBootSequenceVar = NULL;

#else
STORE_OEMEXBOOTORDER_STRUCT       OemExBootOrderVar[] = \
                                  {{ExPrimaryBootOrderVarName,0x00,NULL},\
                                  {ExErrorBootOrderVarName, 0x00,NULL},\
                                  {ExAutoMaticBootOrderVarName,0x00,NULL},\
                                  {ExManufactureBootOrderVarName,0x00,NULL},\
                             //need save default oemexboot order...
                                  {ExDefaultPrimayBootSeqVarName, 0x00,NULL},\
                                  {ExDefaultErrorBootSeqVarName, 0x00,NULL},\
                                  {ExDefaultAutoMaticBootSeqVarName,0x00,NULL},\
                                  {ExDefaultManufactureBootSeqVarName,0x00,NULL}\
                                  };
#endif

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define OFBD_TC_CFG_CLRCFG         BIT26
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#pragma pack(1)

typedef struct _FLASH_KEEP_SPECIAL_ITEM{
#if defined UpdateSerial_NUM_SUPPORT && UpdateSerial_NUM_SUPPORT == 1
  UINT8     Serial_Num_Style;
#endif
  UINT8     CustomPasswordMode;
  UINT8     MaxPasswordRetry;
  UINT8     PasswordChangeTime;
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
  UINT8     NOLSwitch;
#endif
  UINT8     OsOptimize;
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
  UINT8     LEMDeviceGuard;
//  UINT8     LEMCredentialGuard;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//  UINT8     TpmHWPresent;
#endif
#endif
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
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
  UINT8     SataInterfaceMode;
//  UINT8     SetStrongPassword;
  UINT8     TpmDeviceSelection;  
  UINT8     LowPowerS0Idle;  
  UINT8     TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<	
#if defined Computrace_Version && Computrace_Version == 2  
  UINT8     CptFlag;
#endif
  UINT8     PasswordEncryptionAlgorithm;
  UINT8     IsLnvAnyPasswordPresent;    //LNV_ANY_PASSWORD_PRESENT.Present
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
  UINT16    KeyboardSelection;
#endif
#endif
} FLASH_KEEP_SPECIAL_ITEM;

#pragma pack()

static FLASH_KEEP_SPECIAL_ITEM *FlashKeepSpecialItem = NULL;
//EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. >>
extern EFI_GUID  gPchSetupVariableGuid;
extern EFI_GUID  gAmiWrapperSetupVariableGuid;
//EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. <<
// TRUE:  Keep special items by LEM (BBR/ )
// FALSE: Not keep special items by LEM (PLDM enabled/ MFG Mode/ Will enter flash update mode/ )
BOOLEAN IsAfuWillUpdateNvram = FALSE;

BOOLEAN AfuUpNvramFlagRunOnce = FALSE;

static BOOLEAN sMFGDone = FALSE;

/**
  Delete all boot options, LENOVO doesn't want to keep any setup in
  manufacture mode, include all boot options. NVRAM use CopyBootOptions
  to keep all boot options. the routine delete all boot options kept by
  NVRAM CopyBootOptions.

  The routine run when end update, all flash have been programmed and
  special item have been restored at this point.

  Use global variable pRS.
**/
VOID
LnvDeleteBootOptions (
    VOID
){
    UINT16      BootOrder[50] ;
    UINTN       BootOrderSize = sizeof(BootOrder) ;
    EFI_STATUS  Status ;
    UINT32      Index ;

    Status = pRS->GetVariable ( L"BootOrder" , &gEfiGlobalVariableGuid ,
                    NULL , &BootOrderSize , BootOrder ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LFKSD] Get 'BootOrder' %r, return directly\n" ,
                Status )) ;
        return ;
    }

    for ( Index = 0 ; Index < BootOrderSize/sizeof(UINT16) ; Index++ )
    {
        CHAR16 BootVariableName[9];
        UnicodeSPrint ( BootVariableName , 9*sizeof(CHAR16) , L"Boot%04X" ,
                BootOrder[Index] ) ;

        Status = pRS->SetVariable ( BootVariableName , &gEfiGlobalVariableGuid ,
                        0 , 0 , NULL ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR , "Error: [LFKSD] Delete '%s' %r, need double check code\n" ,
                    BootVariableName , Status )) ;
        }
    }
}
 
/**
    Procedure:   FlashUpdate_IsAfuWillUpdateNvram
    Description: Update IsAfuWillUpdateNvram at BOOT_ON_FLASH_UPDATE
    
    @param[in] 
    
    @retval  
 
**/
void
FlashUpdate_IsAfuWillUpdateNvram()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  Command = 0;
    UINTN                   DataSize = 0;
    UINT32                  LEMBootMode = 0xFFFFFFFF;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] FlashUpdate_IsAfuWillUpdateNvram entry \n"));
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(EFI_ERROR(Status)) SmmPostFlagProtocol = NULL;
    
    if(SmmPostFlagProtocol)
    {
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMBootMode, sizeof(UINT32),&LEMBootMode);
        LEM_DEBUG (( DEBUG_INFO, "  LEMBootMode %x \n",LEMBootMode));
        
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMAfudosCommandFlag, sizeof(UINT32), &Command);
        LEM_DEBUG (( DEBUG_INFO, "  LEMAfudosCommandFlag %x \n",Command));
    }
    
#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
    if((Command & OFBD_TC_CFG_N) && !(Command & OFBD_TC_CFG_SETUPRESERVE)) IsAfuWillUpdateNvram = TRUE; //with n, without sp parameter
    
    //runtime
    if(LEMBootMode != BOOT_ON_FLASH_UPDATE){
        if(Command & OFBD_TC_CFG_CAPSULE) IsAfuWillUpdateNvram = FALSE; //with capsule parameter under runtime
    }
    //capsule mode afu /sp will be handle in LenovoModulePkg\Universal\LEMSecureFlash\KeepSetupData\KeepSetupData.c
    
#if defined ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT && ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT == 1
    if(!(Command & OFBD_TC_CFG_CLRCFG)) //when pldm present, if no clrcfg to cancle pldm then use pldm behavior
    {
        LEM_DEBUG (( DEBUG_INFO, "[LEM] when pldm present, if no clrcfg to cancle pldm then use pldm behavior \n"));
        IsAfuWillUpdateNvram = FALSE;
    }
    else LnvDeleteBootOptions (); // Delete all boot options
#endif  //#if defined ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT && ENABLE_BIOS_CONFIG_PRESERVE_SUPPORT == 1
    
#endif  //#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
    
    //when MFGDone not set
    //for Runtime/Capsule flash
    //    fisher: according to Factory demand ,keep setup items(default value) same as burn-in
    //for recovery mode: special item-s always keep
    if(sMFGDone == FALSE)
    {
        LEM_DEBUG (( DEBUG_INFO, "  MFGDone not set, LEM will not keep special items when Runtime or Capsule flash BIOS \n"));
        IsAfuWillUpdateNvram = FALSE;
        LnvDeleteBootOptions (); // Delete all boot options
    }
    
    //if BOOT_IN_RECOVERY_MODE ,
    if(LEMBootMode == BOOT_IN_RECOVERY_MODE)
    {
        LEM_DEBUG (( DEBUG_INFO, "  under CLR_CMOS, LEM force keep special items \n"));
        IsAfuWillUpdateNvram = TRUE;
    }
    
    LEM_DEBUG (( DEBUG_INFO, "  IsAfuWillUpdateNvram %x \n",IsAfuWillUpdateNvram));
    
    return;
}
 
/**
    Procedure:   FlashUpdate_IsAfuWillClearCFG
    Description: 
    
    @param[in] 
    
    @retval  BOOLEAN
 
**/
BOOLEAN
FlashUpdate_IsAfuWillClearCFG()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT32                  Command = 0;
    UINTN                   DataSize = 0;
    UINT32                  LEMBootMode = 0xFFFFFFFF;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    
    
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(EFI_ERROR(Status)) SmmPostFlagProtocol = NULL;
    
    if(SmmPostFlagProtocol) POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMBootMode, sizeof(UINT32), &LEMBootMode);
    
    if(SmmPostFlagProtocol) POST_FLAG_READ_MARCO(SmmPostFlagProtocol, LEMAfudosCommandFlag, sizeof(UINT32), &Command);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] FlashUpdate_IsAfuWillClearCFG AfudosCommandFlag %x \n",Command));
    if(Command)
    {
#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
        if(Command & OFBD_TC_CFG_CLRCFG) return TRUE;   //with clrcfg parameter
        if(!(Command & OFBD_TC_CFG_N)) return TRUE; //without n parameter
        if(LEMBootMode != BOOT_ON_FLASH_UPDATE){
            if(Command & OFBD_TC_CFG_CAPSULE) return TRUE;  //with capsule parameter under runtime
        }
#endif
    }
    
    //if BOOT_IN_RECOVERY_MODE
    if(LEMBootMode == BOOT_IN_RECOVERY_MODE) return TRUE;
    
    //PLDM do not cover LEM boot sequence for now, need LEM do it
    return FALSE;
}
 
/**
    Procedure:   PreserveSpecialItems
    Description: 
    
    @param[in] 
    
    @retval   
  
**/
VOID
PreserveSpecialItems()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              SetupData;
    EFI_GUID                gSetupGuid = SETUP_GUID;
    UINTN                   VariableSize = sizeof(SETUP_DATA);
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    PCH_SETUP               PchSetup;
//    EFI_GUID                gPchSetupGuid = PCH_SETUP_GUID; //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
    UINTN                   PchVariableSize = sizeof(PCH_SETUP);
    EFI_GUID                MeSetupGuid = ME_SETUP_GUID; 
    UINTN                   MeSetupSize = sizeof(ME_SETUP);
    AMI_WRAPPER_SETUP       AmiWrapperSetup;
//    EFI_GUID                gAmiWrapperSetupVariableGuid; //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
    UINTN                   AmiWrapperSize = sizeof(AMI_WRAPPER_SETUP);
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    SECURE_BOOT_SETUP_VAR   SecureBootVar;
    UINTN                   SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    EFI_GUID                SecureBootVarGuid = SECURITY_FORM_SET_GUID;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    NETWORK_STACK           NetworkStackData;
    UINTN                   NetworkStackSize = sizeof(NETWORK_STACK);
    EFI_GUID                NetworkStackGuid = NETWORK_STACK_GUID;
#endif
#if defined Computrace_Version && Computrace_Version == 2 
    COMPUTRACE_DATA         ComputraceData;
    UINTN                   ComputraceDataSize = sizeof(COMPUTRACE_DATA);
    EFI_GUID                ComputraceDataGuid=COMPUTRACE_DATA_GUID;
#endif
    AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;
    
    EFI_GUID                        mRomHoleReplacementSmmProtocolGuid = ROMHOLE_REPLACEMENT_SMM_PROTOCOL_GUID;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    LNV_ANY_PASSWORD_PRESENT        LnvAnyPasswordPresent;
    
    
    //init
    sMFGDone = FALSE;
    Status = pSmst->SmmLocateProtocol (&mRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status)){
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status)){
            if(SysManuSetting.MFGDone) sMFGDone = TRUE; //update
        }
    }
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PreserveSpecialItems \n"));
    
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(TRUE);
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    Status = pRS->GetVariable (
                        L"PchSetup",
                        &gPchSetupVariableGuid,	//EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
                        NULL,
                        &PchVariableSize,
                        &PchSetup
                        );
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (
                    L"Setup",
                    &gSetupGuid,
                    NULL,
                    &VariableSize,
                    &SetupData
                    );
    LEM_DEBUG (( DEBUG_INFO, "    GetVariable Setup %r \n",Status));
    if(EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->GetVariable(L"MeSetup",
	                  &MeSetupGuid, 
				      NULL, 
				      &MeSetupSize, 
				      &gMeSetup);
    LEM_DEBUG (( DEBUG_INFO, "    GetVariable MeSetup %r \n",Status));
    if(EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
    
    Status = pRS->GetVariable(L"AmiWrapperSetup",
                      &gAmiWrapperSetupVariableGuid, 
                      NULL, 
                      &AmiWrapperSize, 
                      &AmiWrapperSetup);
    LEM_DEBUG (( DEBUG_INFO, "    GetVariable AmiWrapperSetup %r \n",Status));
    if(EFI_ERROR(Status)) goto PreserveSpecialItems_Exit; 
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    Status = pRS->GetVariable (
                AMI_SECURE_BOOT_SETUP_VAR,
                &SecureBootVarGuid,
                NULL,
                &SecureBootVarSize,
                &SecureBootVar
                );
    LEM_DEBUG (( DEBUG_INFO, "    GetVariable SecureBootSetup %r \n",Status));
    if (EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pRS->GetVariable( L"NetworkStackVar",
                      &NetworkStackGuid,
                      NULL,
                      &NetworkStackSize,
                      &NetworkStackData
                  );
    LEM_DEBUG (( DEBUG_INFO, "    GetVariable NetworkStackVar %r \n",Status));
    if (EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
#endif
    
#if defined Computrace_Version && Computrace_Version == 2  
    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &ComputraceDataSize,
                                &ComputraceData);
    LEM_ABT_DEBUG (( DEBUG_INFO, "    ComputraceData.OptionState %r \n",Status));
    LEM_ABT_DEBUG (( DEBUG_INFO, "    ComputraceData.OptionState %X \n",ComputraceData.OptionState));
    if (EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
#endif
    
    
    //Get necessary Variable success
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(FLASH_KEEP_SPECIAL_ITEM), (void**)&FlashKeepSpecialItem);
    LEM_DEBUG (( DEBUG_INFO, "    AllocatePool FLASH_KEEP_SPECIAL_ITEM %r \n",Status));
    if(EFI_ERROR(Status)) goto PreserveSpecialItems_Exit;
    MemSet((VOID *)FlashKeepSpecialItem, sizeof(FLASH_KEEP_SPECIAL_ITEM), 0);   //init
    
#if defined Computrace_Version && Computrace_Version == 2  
    FlashKeepSpecialItem->CptFlag = ComputraceData.OptionState;
#endif
    FlashKeepSpecialItem->SataInterfaceMode = PchSetup.SataInterfaceMode; //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 
    FlashKeepSpecialItem->OsOptimize = SetupData.OsOptimize;
//LEM_D201800516_CZ_CusPSWMode Start
    FlashKeepSpecialItem->CustomPasswordMode = SetupData.CustomPasswordMode;
    FlashKeepSpecialItem->MaxPasswordRetry  = SetupData.MaxPasswordRetry;
    FlashKeepSpecialItem->PasswordChangeTime = SetupData.PasswordChangeTime;
//LEM_D201800516_CZ_CusPSWMode End		
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    FlashKeepSpecialItem->LEMDeviceGuard = SetupData.LEMDeviceGuard;
//    FlashKeepSpecialItem->LEMCredentialGuard = SetupData.LEMCredentialGuard;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//    FlashKeepSpecialItem->TpmHWPresent = SetupData.TpmHWPresent;
#endif  //#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
#endif
#if defined UpdateSerial_NUM_SUPPORT && UpdateSerial_NUM_SUPPORT == 1
    FlashKeepSpecialItem->Serial_Num_Style = SetupData.Serial_Num_Style;
#endif
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
    FlashKeepSpecialItem->NOLSwitch = SetupData.NOLSwitch;
#endif
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    FlashKeepSpecialItem->TseEsaSwitch = SetupData.TseEsaSwitch;
#endif
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
//    FlashKeepSpecialItem->CsmSupport = SetupData.CsmSupport;
#endif
    
    FlashKeepSpecialItem->PasswordEncryptionAlgorithm = SetupData.PasswordEncryptionAlgorithm;
    
    VariableSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    LnvAnyPasswordPresent.Present = 0;
    Status = pRS->GetVariable( LnvAnyPasswordPresentVarName,
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      &LnvAnyPasswordPresent );
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable %r LnvAnyPasswordPresent %x \n",Status, LnvAnyPasswordPresent.Present)) ;
    FlashKeepSpecialItem->IsLnvAnyPasswordPresent = LnvAnyPasswordPresent.Present;
    
//    FlashKeepSpecialItem->SetStrongPassword = SetupData.SetStrongPassword;
//    FlashKeepSpecialItem->SetMinimumPasswordLength = SetupData.SetMinimumPasswordLength;

#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
    FlashKeepSpecialItem->KeyboardSelection = SetupData.KeyboardSelection;
#endif
#endif

      
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    FlashKeepSpecialItem->SecureBootSupport = SecureBootVar.SecureBootSupport;
    FlashKeepSpecialItem->DefaultKeyProvision = SecureBootVar.DefaultKeyProvision;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    FlashKeepSpecialItem->Enable = NetworkStackData.Enable;
    FlashKeepSpecialItem->Ipv4Pxe = NetworkStackData.Ipv4Pxe;
    FlashKeepSpecialItem->Ipv6Pxe = NetworkStackData.Ipv6Pxe;
#endif

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    FlashKeepSpecialItem->TpmDeviceSelection = AmiWrapperSetup.TpmDeviceSelection; 
    FlashKeepSpecialItem->LowPowerS0Idle = SetupData.LowPowerS0Idle;     
    FlashKeepSpecialItem->TpmHWPresent = SetupData.TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PreserveSpecialItems done \n"));
    
PreserveSpecialItems_Exit:
    
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(FALSE);
    return;
}
 
/**
    Procedure:   RestoreSpecialItems
    Description: 
    
    @param[in] 
    
    @retval   
 
**/
VOID
RestoreSpecialItems()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
    EFI_GUID                gSetupGuid = SETUP_GUID;    
    SETUP_DATA              RestoreSetupdata;
    UINTN                   VariableSize = sizeof(SETUP_DATA);
    UINT32                  SetupAttr = 0;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    PCH_SETUP               PchSetup;
    UINT32                  PchAttr;
//    EFI_GUID                gPchSetupGuid = PCH_SETUP_GUID; //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
    UINTN                   PchVariableSize = sizeof(PCH_SETUP);
    EFI_GUID                MeSetupGuid = ME_SETUP_GUID;
    UINTN                   MeSetupSize = sizeof(ME_SETUP) ;
    ME_SETUP                RestoreMeSetup;
    UINT32                  MeSetupAttr = 0;
    AMI_WRAPPER_SETUP       RestoreAmiWrapperSetup;
//    EFI_GUID                gAmiWrapperSetupVariableGuid; //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
    UINTN                   AmiWrapperSize = sizeof(AMI_WRAPPER_SETUP);
    UINT32                  AmiWrapperSetupAttr = 0;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    SECURE_BOOT_SETUP_VAR   SecureBootVar;
    UINTN                   SecureBootVarSize = sizeof(SECURE_BOOT_SETUP_VAR);
    UINT32                  SecureBootAttr = 0;
    EFI_GUID                SecureBootVarGuid = SECURITY_FORM_SET_GUID;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    NETWORK_STACK           NetworkStackData;
    UINTN                   NetworkStackSize = sizeof(NETWORK_STACK);
    UINT32                  NetworkStackAttr = 0;
    EFI_GUID                NetworkStackGuid = NETWORK_STACK_GUID;
#endif
#if defined Computrace_Version && Computrace_Version == 2 
    COMPUTRACE_GET_STATE    CptGetState;
    UINTN                   CptGetStateSize = sizeof(COMPUTRACE_GET_STATE);
    EFI_GUID                CptGetStateGuid = COMPUTRACE_GET_STATE_GUID;
    UINT32                  CptGetStateAtt=0;
#endif
    SETUP_ITEM_LINKAGE_PROTOCOL    *SetupItemLinkageProtocol = NULL;
    EFI_GUID                mSetupItemLinkageSmmProtocolGuid = SETUP_ITEM_LINKAGE_SMM_PROTOCOL_GUID;
    AMI_NVRAM_CONTROL_PROTOCOL *NvramControl = NULL;
    
    
    Status = pSmst->SmmLocateProtocol (&mSetupItemLinkageSmmProtocolGuid, NULL, &SetupItemLinkageProtocol);
    if(EFI_ERROR(Status)) SetupItemLinkageProtocol = NULL;
    
    // for some variable which no runtime attribute.
    NvramControl = GetSmstConfigurationTable(&AmiNvramControlProtocolGuid);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RestoreSpecialItems \n"));
    
    IsAfuWillUpdateNvram = FALSE;   //init to FALSE
    FlashUpdate_IsAfuWillUpdateNvram();
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RestoreSpecialItems IsAfuWillUpdateNvram %x \n",IsAfuWillUpdateNvram));
    
    if(NvramControl != NULL)
        NvramControl->ShowBootTimeVariables(TRUE);
    
    if(FlashKeepSpecialItem == NULL) goto RestoreSpecialItems_Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->GetVariable (
                            L"PchSetup",
                            &gPchSetupVariableGuid, //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
                            &PchAttr,
                            &PchVariableSize,
                            &PchSetup
                            );
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    Status = pRS->GetVariable (
                    L"Setup",
                    &gSetupGuid,
                    &SetupAttr,
                    &VariableSize,
                    &RestoreSetupdata
                    );
    LEM_DEBUG (( DEBUG_INFO, "  GetVariable Setup %r \n",Status));
    if (EFI_ERROR(Status)) goto RestoreSpecialItems_Exit;

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->GetVariable(L"MeSetup", &MeSetupGuid, &MeSetupAttr, &MeSetupSize, &RestoreMeSetup);
    if (EFI_ERROR(Status)) goto RestoreSpecialItems_Exit; 
    
    Status = pRS->GetVariable(L"AmiWrapperSetup", &gAmiWrapperSetupVariableGuid, &AmiWrapperSetupAttr, &AmiWrapperSize, &RestoreAmiWrapperSetup);
    if (EFI_ERROR(Status)) goto RestoreSpecialItems_Exit;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. << 
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    Status = pRS->GetVariable (
                AMI_SECURE_BOOT_SETUP_VAR,
                &SecureBootVarGuid,
                &SecureBootAttr,
                &SecureBootVarSize,
                &SecureBootVar
                );
    LEM_DEBUG (( DEBUG_INFO, "  GetVariable SecureBootSetup %r \n",Status));
    if (EFI_ERROR(Status)) goto RestoreSpecialItems_Exit;
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pRS->GetVariable( L"NetworkStackVar",
                      &NetworkStackGuid,
                      &NetworkStackAttr,
                      &NetworkStackSize,
                      &NetworkStackData
                  );
    LEM_DEBUG (( DEBUG_INFO, "  GetVariable NetworkStackVar %r \n",Status));
    if (EFI_ERROR(Status)) goto RestoreSpecialItems_Exit;
#endif
    
    
    if ( !IsAfuWillUpdateNvram )
    {
        //force Restore
        LEM_DEBUG (( DEBUG_INFO, "[LEM] force Restore start \n"));
#if defined Computrace_Version && Computrace_Version == 2 
        if(FlashKeepSpecialItem->CptFlag==0){//keep computrace disable state
            CptGetState.GetOptionState= FlashKeepSpecialItem->CptFlag;
            Status = pRS->SetVariable(L"CptGetState", 
                                      &CptGetStateGuid, 
                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                      CptGetStateSize, 
                                      &CptGetState);
        }
#endif
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        //EIP509054: "System Mode" set to "Setup Mode"/"Audit Mode" would be load default to "Deployed Mode" when flash BIOS
        //it's BiosConfigPreserve module's duty to keep the item, LEM JUST add workaround
        SecureBootVar.DefaultKeyProvision = FlashKeepSpecialItem->DefaultKeyProvision;
        
        Status = pRS->SetVariable ( AMI_SECURE_BOOT_SETUP_VAR,
                          &SecureBootVarGuid,
                          SecureBootAttr,
                          SecureBootVarSize,
                          &SecureBootVar );
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        
        if(FlashKeepSpecialItem->IsLnvAnyPasswordPresent)
        {
            RestoreSetupdata.PasswordEncryptionAlgorithm = FlashKeepSpecialItem->PasswordEncryptionAlgorithm;
            LEM_DEBUG (( DEBUG_INFO, "  Lenovo Password Present, PasswordEncryptionAlgorithm = %x \n", RestoreSetupdata.PasswordEncryptionAlgorithm ));
        }
        
        Status = pRS->SetVariable (
                L"Setup",
                &gSetupGuid,
                SetupAttr,
                VariableSize,
                &RestoreSetupdata
            );
        LEM_DEBUG (( DEBUG_INFO, "  SetVariable Setup %r \n", Status));
        
        LEM_DEBUG (( DEBUG_INFO, "[LEM] force Restore end \n"));
        
        goto RestoreSpecialItems_Exit;
    }
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RestoreSpecialItems main start \n"));
    
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    RestoreSetupdata.TseEsaSwitch = FlashKeepSpecialItem->TseEsaSwitch;
#endif
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
//    RestoreSetupdata.CsmSupport = FlashKeepSpecialItem->CsmSupport;
#endif
    PchSetup.SataInterfaceMode = FlashKeepSpecialItem->SataInterfaceMode;//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 
    //LEM_D201800516_CZ_CusPSWMode Start	
    RestoreSetupdata.CustomPasswordMode = FlashKeepSpecialItem->CustomPasswordMode;
    RestoreSetupdata.MaxPasswordRetry = FlashKeepSpecialItem->MaxPasswordRetry;
    RestoreSetupdata.PasswordChangeTime = FlashKeepSpecialItem->PasswordChangeTime;
//LEM_D201800516_CZ_CusPSWMode End    
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
    RestoreSetupdata.NOLSwitch = FlashKeepSpecialItem->NOLSwitch;
#endif
#if defined UpdateSerial_NUM_SUPPORT && UpdateSerial_NUM_SUPPORT == 1
    RestoreSetupdata.Serial_Num_Style = FlashKeepSpecialItem->Serial_Num_Style;
#endif
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    RestoreSetupdata.LEMDeviceGuard = FlashKeepSpecialItem->LEMDeviceGuard;
//    RestoreSetupdata.LEMCredentialGuard = FlashKeepSpecialItem->LEMCredentialGuard;
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//    RestoreSetupdata.TpmHWPresent = FlashKeepSpecialItem.TpmHWPresent;
#endif
#endif
    RestoreSetupdata.OsOptimize = FlashKeepSpecialItem->OsOptimize;

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    RestoreAmiWrapperSetup.TpmDeviceSelection = FlashKeepSpecialItem->TpmDeviceSelection;
    RestoreSetupdata.LowPowerS0Idle = FlashKeepSpecialItem->LowPowerS0Idle;   
    RestoreSetupdata.TpmHWPresent = FlashKeepSpecialItem->TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

//    RestoreSetupdata.SetStrongPassword = FlashKeepSpecialItem->SetStrongPassword;
//    RestoreSetupdata.SetMinimumPasswordLength = FlashKeepSpecialItem->SetMinimumPasswordLength;
    
    if(FlashKeepSpecialItem->IsLnvAnyPasswordPresent)
    {
        RestoreSetupdata.PasswordEncryptionAlgorithm = FlashKeepSpecialItem->PasswordEncryptionAlgorithm;
        LEM_DEBUG (( DEBUG_INFO, "  Lenovo Password Present, PasswordEncryptionAlgorithm = %x \n", RestoreSetupdata.PasswordEncryptionAlgorithm ));
    }

#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
    RestoreSetupdata.KeyboardSelection = FlashKeepSpecialItem->KeyboardSelection;
#endif
#endif
    
    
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
    
    #if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    if(FlashKeepSpecialItem->LEMDeviceGuard)//Enabled
    {
        RestoreSetupdata.OsOptimize = 1;
    }
    else//Disabled
    {
        
    }
#endif  //#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    
    if(FlashKeepSpecialItem->OsOptimize)//Enabled
    {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        RestoreSetupdata.CsmSupport = 0;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        SecureBootVar.SecureBootSupport = 1;
        SecureBootVar.DefaultKeyProvision = FlashKeepSpecialItem->DefaultKeyProvision;
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        NetworkStackData.Enable = 1;
        NetworkStackData.Ipv4Pxe = 1;
        NetworkStackData.Ipv6Pxe = 1;
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        RestoreSetupdata.BootOptionFilter = 2;//Boot Mode = UEFI
#endif
        RestoreSetupdata.STARTUP_OPTKEYDISP = 0;//Option Keys Display = Disabled
    }
    else//Disabled
    {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        RestoreSetupdata.CsmSupport = 1;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        SecureBootVar.SecureBootSupport = 0;
        SecureBootVar.DefaultKeyProvision = FlashKeepSpecialItem->DefaultKeyProvision;
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
        
        //F9 behaviuor: 
        //Keep as the current  setting when OS Optimized Defaults is disabeld.
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
        NetworkStackData.Enable = FlashKeepSpecialItem->Enable;
        NetworkStackData.Ipv4Pxe = FlashKeepSpecialItem->Ipv4Pxe;
        NetworkStackData.Ipv6Pxe = FlashKeepSpecialItem->Ipv6Pxe;
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        RestoreSetupdata.BootOptionFilter = 0;  //Boot Mode = Auto
#endif
        RestoreSetupdata.LNVBootPriority = 0; // Boot Priority = UEFI First
        RestoreSetupdata.STARTUP_OPTKEYDISP = 1;//Option Keys Display = Enabled
    }
    
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
    
    //2. Please refer to the comments column for detail porting note for each item.
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->SetVariable (
                      L"PchSetup",
                      &gPchSetupVariableGuid, //EIP590314 [Lenovo][USI][M90a-2] After BBR, some BIOS items are be changed to default. 
                      PchAttr,
                      PchVariableSize,
                      &PchSetup
                      );
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<

    Status = pRS->SetVariable (
                      L"Setup",
                      &gSetupGuid,
                      SetupAttr,
                      VariableSize,
                      &RestoreSetupdata
                  );
				  
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    Status = pRS->SetVariable (
                      L"MeSetup",
                      &MeSetupGuid,
                      MeSetupAttr,
                      MeSetupSize,
                      &RestoreMeSetup
                      );
					 
    Status = pRS->SetVariable (
                      L"AmiWrapperSetup",
                      &gAmiWrapperSetupVariableGuid,
                      AmiWrapperSetupAttr,
                      AmiWrapperSize,
                      &RestoreAmiWrapperSetup
                      );
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
    Status = pRS->SetVariable (
                      AMI_SECURE_BOOT_SETUP_VAR,
                      &SecureBootVarGuid,
                      SecureBootAttr,
                      SecureBootVarSize,
                      &SecureBootVar
                  );
#endif
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    Status = pRS->SetVariable( L"NetworkStackVar",
                      &NetworkStackGuid,
                      NetworkStackAttr,
                      NetworkStackSize,
                      &NetworkStackData
                  );
#endif
    
#if defined Computrace_Version && Computrace_Version == 2 
if(FlashKeepSpecialItem->CptFlag==0){// keep computrace disable state
    CptGetState.GetOptionState= FlashKeepSpecialItem->CptFlag;
    Status = pRS->SetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                              CptGetStateSize, 
                              &CptGetState);
}  
#endif  
	
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RestoreSpecialItems done \n"));
    
RestoreSpecialItems_Exit:
    
    if(NvramControl!=NULL)
        NvramControl->ShowBootTimeVariables(FALSE);
    return;
}
 
/**
    Procedure:   RestoreBootSequenceVar
    Description: This function will restore lenovo boot sequence when /sp command.
    
    @param[in] 
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
RestoreBootSequenceVar(
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               Index = 0;
    UINT8               SetupDataChecksumErrorFlag = 0;
    UINTN               VariableSize = 0;
    
    
    if(FlashUpdate_IsAfuWillClearCFG()) return Status;
    
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    
    if(ExBootVarSize == 0) goto SetExclude; //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
    
    Status = pRS->SetVariable( \
                             L"BackupExPrimaryBootSequence",\
                             &gLenovoGlobalVariableGuid,\
                             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,\
                             ExBootVarSize,\
                             BuckupExPrimaryBootSequenceVar\
                             );
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
SetExclude:    
    if(ExExcludeBootItemVarSize == 0) return Status;
    
    Status = pRS->SetVariable( \
                             L"ExExcludeBootOption",\
                             &gExBootManagerGuid,\
                             Attribute,\
                             ExExcludeBootItemVarSize,\
                             ExExcludeBootItemVar\
                             );
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++							 
#else
    
    SetupDataChecksumErrorFlag = 0; //If run afudos ,no error occured.
    VariableSize = sizeof(UINT8); 
//    Status = pRS->SetVariable(LemSetupCheckSumErrorFlagVarName,
//                              &gLenovoGlobalVariableGuid,
//                              VARATTRIBUTES_NV_BS_RS,
//                              VariableSize,
//                              &SetupDataChecksumErrorFlag
//                              );
        
    for(Index =0; Index<sizeof(OemExBootOrderVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++)
    {
        if(OemExBootOrderVar[Index].VarSize ==0)    continue;
        
        Status = pRS->SetVariable( \
                     OemExBootOrderVar[Index].VarName,\
                     &gExBootManagerGuid,\
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,\
                     OemExBootOrderVar[Index].VarSize,\
                     OemExBootOrderVar[Index].VarAddr\
                     );    
    }
    
#endif
    return  Status;        
}
 
/**
    Procedure:   SaveBootSequenceVar
    Description: This function will save lenovo boot sequence when /sp command.
    
    @param[in] 
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
SaveBootSequenceVar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8  Index = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++     
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    Status = pRS->GetVariable( L"ExPrimaryBootSequence",
                               &gExBootManagerGuid,
                               NULL,
                               &ExBootVarSize,
                               NULL
                               );
    if(Status != EFI_BUFFER_TOO_SMALL){
        ExBootVarSize = 0; 
        goto GetExclude;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExBootVarSize, &BuckupExPrimaryBootSequenceVar);
	if(EFI_ERROR(Status)) goto GetExclude;
    Status = pRS->GetVariable( L"ExPrimaryBootSequence",
                               &gExBootManagerGuid,
                               NULL,
                               &ExBootVarSize,
                               BuckupExPrimaryBootSequenceVar
                               );
    if(EFI_ERROR(Status)) ExBootVarSize = 0;

GetExclude:    
    Status = pRS->GetVariable( L"ExExcludeBootOption",
                               &gExBootManagerGuid,
                               NULL,
                               &ExExcludeBootItemVarSize,
                               NULL
                               );
    if(Status != EFI_BUFFER_TOO_SMALL){
        ExExcludeBootItemVarSize = 0; 
        return  Status;
    }

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, ExExcludeBootItemVarSize, &ExExcludeBootItemVar);
    if(EFI_ERROR(Status)) return Status;
    Status = pRS->GetVariable( L"ExExcludeBootOption",
                               &gExBootManagerGuid,
                               &Attribute,
                               &ExExcludeBootItemVarSize,
                               ExExcludeBootItemVar
                               );
    if(EFI_ERROR(Status)) ExExcludeBootItemVarSize = 0;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++   
#else
    for(Index =0; Index<sizeof(OemExBootOrderVar)/sizeof(STORE_OEMEXBOOTORDER_STRUCT); Index++)
    {
        OemExBootOrderVar[Index].VarSize =0;
        
        Status = pRS->GetVariable(OemExBootOrderVar[Index].VarName,
                                  &gExBootManagerGuid,
                                  NULL,
                                  &OemExBootOrderVar[Index].VarSize,
                                  NULL
                                 );

        if(Status != EFI_BUFFER_TOO_SMALL) {OemExBootOrderVar[Index].VarSize =0; continue;}

        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, OemExBootOrderVar[Index].VarSize, (void**)&(OemExBootOrderVar[Index].VarAddr));
       
        Status = pRS->GetVariable( OemExBootOrderVar[Index].VarName,
                                   &gExBootManagerGuid,
                                   NULL,
                                   &OemExBootOrderVar[Index].VarSize,
                                   OemExBootOrderVar[Index].VarAddr
                                 );
        if(EFI_ERROR(Status)){
            OemExBootOrderVar[Index].VarSize =0;
            //MemFreePointer((VOID**) &(OemExBootOrderVar[Index].VarAddr));
        }
    }
#endif
    return  Status;
}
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
