//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoModulePkg\Universal\LenovoFastBoot\LenovoFastBootRuntime.c $
//
// 1. 2020/07/31
//   Lenovo FastBoot module with common patch code changes (EIP448972(WakeUpDisableFastBoot), EIP472746(AutoFastBoot)) EIP495746(LenovoFastBoot Item)
//
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Include/LEMFastBoot.h>
#include <Library/OEMEMLib.h>
#include <Protocol/UsbIo.h>
#include <Protocol/AmiUsbController.h>
#include <Protocol/AmiSmbios.h>
#include <Protocol/Variable.h>
#include <Protocol/FastBootProtocol2.h>
#include <Protocol/RomHoleReplacementProtocol.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <AmiCspLib.h>
#include <FastBoot2.h>
#include <OemExBootOrderCommon.h>
#include <OA2RomHoleData.h>

//----------------------------------------------------------------------
// Define(s)
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

EFI_STATUS
GetSysManuSetting (
  IN OUT SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LE_SLP20_ROMHOLE_DATA       RomHoleReplaceBuff ;
    UINTN                       RomHoleReplaceSize = sizeof(LE_SLP20_ROMHOLE_DATA);

    Status = pRS->GetVariable (L"RomHoleReplaceOA2Var",
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &RomHoleReplaceSize,
                                &RomHoleReplaceBuff );
    
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    MemCpy(SysManuSetting,
            &RomHoleReplaceBuff.SysManuSettingWord,
            sizeof(SYSTEM_MANUFACTURER_SETTING)
        );
    
    MemSet(&RomHoleReplaceBuff,sizeof(LE_SLP20_ROMHOLE_DATA),0);
    
    return Status;
}

BOOLEAN
IsMFGDone(
)
{
    EFI_STATUS              Status;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
  
    Status = GetSysManuSetting(&SysManuSetting);
    if(!EFI_ERROR(Status))
    {
        if(SysManuSetting.MFGDone) {
            return TRUE;
        }
    }
    return FALSE;
}

#if defined LENOVO_FASTBOOT_SUPPORT && LENOVO_FASTBOOT_SUPPORT == 1
EFI_STATUS
LEMChangeFastBoot()
{
    EFI_STATUS              Status;
    UINTN                   VarSize = 0;
    EFI_GUID                pSetupGuid = SETUP_GUID;
    SETUP_DATA              SetupData = {0};
    UINT32                  Attributes = 0;
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, &Attributes, &VarSize, &SetupData);
    if(!EFI_ERROR(Status)){
        if(SetupData.LNVFastBoot){ //If Lenovo Fast boot item enabled
            //EIP575587 [USI][Lenovo-AIO][M90a-2] BIOS Item "CSM" default set "Disable" and Hiden >>*
            #if defined CSM_SUPPORT && CSM_SUPPORT == 1
                        if (IsMFGDone() && !SetupData.CsmSupport && SetupData.OsOptimize){
            #else            
                        if (IsMFGDone() && SetupData.OsOptimize){
            #endif
             //EIP575587 [USI][Lenovo-AIO][M90a-2] BIOS Item "CSM" default set "Disable" and Hiden <<*
                SetupData.FastBoot = 1;
            }
            else{
                SetupData.FastBoot = 0;
            }
        }else{
            SetupData.FastBoot = 0;
        }
        Status = pRS->SetVariable(L"Setup", &pSetupGuid, Attributes, sizeof(SETUP_DATA), &SetupData);
    }
    
    return Status;
}
#endif 

#if defined LEM_WAK_FASTBOOT_DISABLE_SUPPORT && LEM_WAK_FASTBOOT_DISABLE_SUPPORT == 1
EFI_STATUS
LEMWakeupDisFastBoot()
{
    EFI_STATUS              Status;
    UINTN                   VarSize = 0;
    EFI_GUID                pSetupGuid = SETUP_GUID;
    SETUP_DATA              SetupData = {0};
    UINT32                  Attributes = 0;
    BOOLEAN                         WakeUpStatus = FALSE;
    UINT8                           WakeUpBootModeNow = 0xff;//0: Primary boot sequence
                                                          //1: Auto boot sequence      
                                                          //2: Error boot sequence
                                                          //3: Manufacture boot sequence  
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    EFI_GUID  gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    
    POST_FLAG_READ_MARCO(PostFlagProtocol,WakeUpMode, sizeof(BOOLEAN),&WakeUpStatus); 
    //POST_FLAG_READ_MARCO(PostFlagProtocol,CurrentBootSequence, sizeof(UINT8),&WakeUpBootModeNow); 

    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, &Attributes, &VarSize, &SetupData);
    if(!EFI_ERROR(Status)){
        if (WakeUpStatus){
            SetupData.FastBoot = 0;
        }
        
        Status = pRS->SetVariable(L"Setup", &pSetupGuid, Attributes, sizeof(SETUP_DATA), &SetupData);
    }
    
    return Status;
}
#endif //LEM_WAK_FASTBOOT_DISABLE_SUPPORT && LEM_WAK_FASTBOOT_DISABLE_SUPPORT == 1

/**
 * FastBoot runtime callback.
 *    
 * @param[in]   Event                The Event that is being processed.
 * @param[in]   Context            The Event Context.
 *
 */

VOID 
EFIAPI 
LEMFastBootCallback(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{

    DEBUG ((DEBUG_INFO,"[LVIF-FastBoot]:%a Enter\n", __FUNCTION__));
#if defined LENOVO_FASTBOOT_SUPPORT && LENOVO_FASTBOOT_SUPPORT == 1
    LEMChangeFastBoot();
#endif
    
#if defined LEM_WAK_FASTBOOT_DISABLE_SUPPORT && LEM_WAK_FASTBOOT_DISABLE_SUPPORT == 1
    LEMWakeupDisFastBoot();
#endif//LEM_WAK_FASTBOOT_DISABLE_SUPPORT
}

/**
 * LenovoFastBoot runtime callback entry point.
 *    
 * @param[in]   ImageHandle               The firmware allocated handle for the EFI image. 
 * @param[in]   SystemTable               A pointer to the EFI System Table.
 *
 * @retval EFI_SUCCESS                    The entry point is executed successfully.
 */

EFI_STATUS
EFIAPI
LenovoFastBootEntry (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS          Status;
    EFI_EVENT           Event;
    VOID                *Registration;
    static EFI_GUID     VariableArchProtocolGuid = EFI_VARIABLE_ARCH_PROTOCOL_GUID;
    VOID                *Protocol;
    
    InitAmiLib(ImageHandle, SystemTable);
    DEBUG ((DEBUG_INFO, "[LVIF-FastBoot]:%a Enter\n", __FUNCTION__));
    Status = gBS->LocateProtocol(&VariableArchProtocolGuid, NULL, &Protocol);
    
    if (EFI_ERROR(Status)) {
        RegisterProtocolCallback(&VariableArchProtocolGuid, LEMFastBootCallback, NULL, &Event, &Registration);
    } else {
        LEMFastBootCallback(NULL, NULL);
    }
    
    return EFI_SUCCESS;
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
