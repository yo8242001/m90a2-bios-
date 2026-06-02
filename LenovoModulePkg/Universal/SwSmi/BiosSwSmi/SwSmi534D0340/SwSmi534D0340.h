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
//
// $Header: $
//
//******************************************************************************
// Revision History
// ----------------
//
//
//******************************************************************************
#ifndef _LNV_SWSMI_534D0340_H_
#define _LNV_SWSMI_534D0340_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <BiosSwSmiCommon.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>


EFI_STATUS
GetPositionofBiosVersion(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	);
//EFI_STATUS
//CheckForPresenceofPassword(
//	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
//);

/*
EFI_STATUS
ComputeHash(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeRequirementofPasswordforAFU(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

EFI_STATUS
ChangeClearBiosPassword(
    EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);

#if HddSecurity_SUPPORT
EFI_STATUS
ChangeClearHardDiskPassword(
	EFI_OEM_SWSMI_CPU_STATE  *pCpuSaveState
);
#endif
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
