//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __AMI_UPDATE_DXE_POLICY_LIB_H__  // To Avoid this header get compiled twice
#define __AMI_UPDATE_DXE_POLICY_LIB_H__

#include <Library/BaseLib.h>
#include <Protocol/CpuPolicyProtocol.h>

#ifdef __cplusplus
extern "C" {
#endif


//=== CPU ===//
EFI_STATUS
EFIAPI
AmiUpdateDxeCpuPolicy (
    IN EFI_EVENT                Event,
    IN VOID                     *Context
);

//=== PCH ===//
EFI_STATUS
EFIAPI
AmiUpdateDxePchPolicy (
    IN EFI_EVENT                Event,
    IN VOID                     *Context
);

//=== SA ===//
EFI_STATUS
EFIAPI
AmiUpdateDxeSaPolicy (
    IN EFI_EVENT                Event,
    IN VOID                     *Context
);
  
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 
