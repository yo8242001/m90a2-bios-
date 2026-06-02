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

//******************************************************************************
// $Header:\Universal\SwSmi\BiosSwSmi\534D0040\SwSmi534D0040.h   2013/8/16 9:51:04    DerekLun$
//
// $Revision: 1 $
//
// $Date: 2013/8/16 9:51:13 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0040\SwSmi534D0040.h$
//
// 1. 2013/8/16 9:51:22    DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SwSmi534D0040.h
//
// Description: 
//      Header file for Lenovo SW SMI 534D0040.
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LNV_SWSMI_534D0040_H_
#define _LNV_SWSMI_534D0040_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>
#include <BiosSwSmiCommon.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
ComputeandUpdateNvRamCheckSumInSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
);

#if (UpdateSerial_NUM_SUPPORT)
EFI_STATUS
ChangeDisplayStyleofSystemSerialNum(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);
#endif

EFI_STATUS
LEMSrdosF9LoadSetupDefault(
        EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoStoreSetupFunction(
        EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoReStoreSetupFunction(
        EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangePrimaryBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeErrorBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeAutoMaticBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeManufactureBootSequenceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
LEMChangeKeyboardLessOperationItemValueSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
LEMChangeFloppyDriveAItemValueSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeOSDefaultSetupItemValue(
        IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);
EFI_STATUS
ReadOSDefaultSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);
EFI_STATUS
ReadRequireAdminPassSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeSecureFlashRollBackItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeSecureBootSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeLaunchCSMSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeEndOfPostFlagSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
EnterSetup(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ReadRequireAdminPassSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
CheckHdpEraseFeatureSupport(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
SetBIOSSetupSettingWindowsGuard(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangePHRandomizationSetupItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeTCGSetupItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeClearTCGItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangePPForClearItemVaule(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeComputraceModeItem(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeAbove4gDecode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeEHCIHandOff(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeStorageOpromLaunchmode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeBootModeValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeBootPriorityValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
GetCustomPSWMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeCustomPSWMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeMaxPSWAttempts(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeChangePasswordTime(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState        
);

EFI_STATUS
ChangeBootAgentItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangePXEIPV4ItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangePXEIPV6ItemValue(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
LnvSetBIOSSetupSettingLanguage(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
LenovoSetSecureBootMode(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
EFI_STATUS
ChangeFirstBootDeviceSwSmi(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);
#endif

//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code >>++
EFI_STATUS
ChangeBlockSIDAuthenticationitem(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ChangeSecureCorePCLevel3item(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);
//EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code <<++

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------



/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
