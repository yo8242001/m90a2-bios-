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
#ifndef _LNV_SWSMI_534D0040_H_
#define _LNV_SWSMI_534D0040_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <BiosSwSmiCommon.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>

EFI_STATUS
CheckForPresenceofPassword(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
);

EFI_STATUS
ChangeRequirementofPasswordforAFU(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
ChangeClearBiosPassword(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
ComputeHash(
	IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
);

EFI_STATUS
ChekckPSWRetryCount(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
IssueSecurityEraseCommand(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
);

/**
  Return the password hash length supported by the BIOS firmware to the invoker.
  The invoker is LENOVO utilities, include SR, FLASH2, MTP, and so on.

  @param[in, out] pOemSwSmiCpuState Point to the buffer where the context reside in.
                  such as EAX, EBX, ECX, and so on.

  @return Always return EFI_SUCESS temporarily.
**/
EFI_STATUS
PasswordHashLength (
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    ) ;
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
