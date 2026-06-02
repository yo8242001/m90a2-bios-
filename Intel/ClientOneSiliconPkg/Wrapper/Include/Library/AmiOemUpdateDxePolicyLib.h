//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef __AMI_OEM_UPDATE_DXE_POLICY_LIB_H__  // To Avoid this header get compiled twice
#define __AMI_OEM_UPDATE_DXE_POLICY_LIB_H__

#include <Protocol/CpuPolicyProtocol.h>
#include <Protocol/PchPolicy.h>
#include <Protocol/SaPolicy.h>

#ifdef __cplusplus
extern "C" {
#endif


//=== CPU ===//
EFI_STATUS
EFIAPI
AmiOemUpdateDxeCpuPolicy( 
    IN OUT  DXE_CPU_POLICY_PROTOCOL *DxeCpuPolicy,
    IN UINT16                       BoardId
);

//=== PCH ===//
EFI_STATUS
EFIAPI
AmiOemUpdateDxePchPolicy( 
    IN OUT  PCH_POLICY_PROTOCOL     *PchPolicy,
    IN UINT16                       BoardId
);


//=== SA ===//
EFI_STATUS
EFIAPI
AmiOemUpdateDxeSaPolicy( 
    IN OUT  SA_POLICY_PROTOCOL      *SaPolicy,
    IN UINT16                       BoardId
);
  
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 
