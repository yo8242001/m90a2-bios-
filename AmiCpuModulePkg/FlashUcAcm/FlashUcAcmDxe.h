//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file UcEsrtUpdateDxe.h
    This file contains the Includes, Definitions, typedefs,
    Variable and External Declarations, Structure and
    function prototypes needed for the CpuSpSMI Component

**/

#ifndef _UCESRTUPDATEDXE_H_
#define _UCESRTUPDATEDXE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>
#include <CpuCspLib.h>
#include <Library/FlashUcAcmLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/HobLib.h>
#include <Protocol/EsrtManagement.h>
#include <Protocol/AmiReflashProtocol.h>
#include <Protocol/SmmCommunication.h>
#include <Protocol/MpService.h>
#include <Guid/SystemResourceTable.h>
#include <Guid/FmpCapsule.h>
#include <Register/Msr.h>
#include <Register/Microcode.h>
#include <Register/Cpuid.h>
#include <Library/AmiCspFlashLib.h>
#include <Library/FlashUcAcmLib.h>

/**
  This function searches microcode or ACM capsules

  @retval TRUE       microcode or ACM capsule was found
  @retval FALSE      microcode and ACM capsule was not found
**/
BOOLEAN
EFIAPI
GetCapsuleInMemory (
    VOID
);


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif  // _UCESRTUPDATEDXE_H_

