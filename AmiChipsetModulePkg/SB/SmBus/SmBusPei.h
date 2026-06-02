//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SmBusPei.h
    This file contains PEI SMBUS Driver functions and data structures definition

**/

#ifndef __SMBUS_PEI__H__
#define __SMBUS_PEI__H__
#ifdef __cplusplus
extern "C" {
#endif

#include <AmiPeiSmbusLib.h>

VOID
InitializePeiPrivate(
  IN SMBUS_INSTANCE               *Private,
  IN PCH_SMBUS_PREMEM_CONFIG      *SmbusPreMemConfig
);

EFI_STATUS
EFIAPI
SmbusArpBeforeMrc(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

