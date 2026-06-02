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
#ifndef _LEM_COMPUTRACE_API_H_
#define _LEM_COMPUTRACE_API_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Protocol\LEMComputraceProtocol.h>

//memory
EFI_STATUS
ComputraceAllocatePool(
  IN  UINTN                        Size,
  OUT VOID                         **Buffer
);

EFI_STATUS
ComputraceFreePool(
  IN  VOID                         *Buffer
);

EFI_STATUS
CptPermanentlyRemovalDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);
EFI_STATUS
CptPermanentlyRemovalSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);
EFI_STATUS
CptPermanentlyRemovalDxeSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

EFI_STATUS IsCptPerDisInRom(
    IN LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT BOOLEAN *IsCptPerDisInRom
);

EFI_STATUS CptSmmSwUnRegisterDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);
EFI_STATUS CptSmmSwUnRegisterSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);
EFI_STATUS CptSmmSwUnRegisterDxeSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

UINT8 CptGetVariableIsPerDis(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

EFI_STATUS CptSetVariableToPerDis(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

EFI_STATUS
CptAutomaticDisablingDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);
EFI_STATUS
CptAutomaticDisablingSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

void
CptRegisterProtocolNotify(
    EFI_GUID pProtocol
);

UINT8
CptChkMtpCmpDisable(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

EFI_STATUS
CptSetMtpCmpDisable(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
);

EFI_STATUS
GetCptCurrentStatus(
    IN  LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT UINT8                  *CurrentStatus
);


#pragma pack (1)

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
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
