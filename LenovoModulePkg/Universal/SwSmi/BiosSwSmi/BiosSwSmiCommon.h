//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
//
// $Header: $
//
//******************************************************************************
// Revision History
// ----------------
//
//
//******************************************************************************
#ifndef _LNV_BIOS_SWSMI_COMMON_H_
#define _LNV_BIOS_SWSMI_COMMON_H_

#ifdef __cplusplus
extern "C" {
#endif
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>


EFI_STATUS
CheckInputPassword(
    IN EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
);

EFI_STATUS
HandleInputPassword(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState,
    IN BOOLEAN                      Report0199Error,
    IN OUT UINT8                    *RetryCount,
    IN OUT UINT8                    *MaxRetryCount
);

BOOLEAN
PAPPresent();

BOOLEAN
MFGDoneSet();

EFI_STATUS
CheckPAPPresentWhenMFGDoneSet(
  IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
);

BOOLEAN CheckDeploymentMode();
/*
EFI_STATUS
lenovoSetupChangePrimaryBootSequence(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoSetupChangeErrorBootSequence(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoSetupChangeAutomaticBootSequence(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoSetupChangeVGAFrame(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

#if TCG_FUNCTION_SUPPORT
EFI_STATUS
lenovoSetupChangeTPMSupport(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
)
#endif

EFI_STATUS
lenovoSetupChangeKeyboardlessOperation(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
lenovoSetupChangeFloppyAOperation(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeValueofSetupItem_ConfigureSataAs(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeEndofPostFlag(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

#if (UpdateSerial_NUM_SUPPORT)
EFI_STATUS
ChangeDisplayStyleofSystemSerialNum(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);
#endif

EFI_STATUS
ChangeSetup_IntelManageability(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeSetup_LaunchCSMItem(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeSetup_SecureBootItem(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeSetup_FlashRollBackItem(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeSetup_OSDefaultItem(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ReadSetup_OSDefaultItem(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);
*/
#ifdef __cplusplus
}
#endif

#endif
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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
