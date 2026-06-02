//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPolicyUpdate.h

**/

#ifndef __SB_POLICY_UPDATE_H__ // To Avoid this header get compiled twice
#define __SB_POLICY_UPDATE_H__

#include <Efi.h>

#include <SbPeiInitElink.h>
#include <Ppi/SiPolicy.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 1)

#pragma pack(pop)

VOID OemPchPolicyUpdateCallBack (
	IN EFI_PEI_SERVICES        **PeiServices,
	IN SI_POLICY_PPI           *SiPolicy,
	IN UINT16                  BoardId
    );

typedef VOID (SB_OEM_PCH_POLICY_CALLBACK) (
    IN VOID				**Services,
    IN SI_POLICY_PPI    *SiPolicy,
    IN UINT16           BoardId
    );
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 

