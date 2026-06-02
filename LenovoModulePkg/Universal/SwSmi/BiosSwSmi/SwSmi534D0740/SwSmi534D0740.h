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
#ifndef _LNV_SWSMI_534D0740_H_
#define _LNV_SWSMI_534D0740_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <BiosSwSmiCommon.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>


EFI_STATUS
GetRomHoleRandomNumber(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	);

EFI_STATUS
ClearMFGDoneSwSmiHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	);
EFI_STATUS
ResetOA3UpdateSwSmi(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
);

EFI_STATUS
GetEventLogDataFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

EFI_STATUS
ClearEventLogDataFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

//LEM_D20150203_SK_GetMotherboardHeadersStatus >>>
EFI_STATUS
GetMotherboardHeadersStatus(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);
//LEM_D20150203_SK_GetMotherboardHeadersStatus <<<

EFI_STATUS
ConfigureUsbBootFunction(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
);

//LVIF-Odometer ++>>
EFI_STATUS
OdometerSysMetricsResetFnc(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
);
//LVIF-Odometer ++<<
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. >>++
//LVIF_Files_Override_EC_RoT_Start
#if defined (LenovoSelfhealingEC_RoT_SUPPORT) && (LenovoSelfhealingEC_RoT_SUPPORT == 1)
EFI_STATUS
EcrotProtectingSetting(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
);
#endif
//LVIF_Files_Override_EC_RoT_End
//EIP578088 [Lenovo][USI][M90a-2] Support NIST BIOS Self-healing. <<++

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
