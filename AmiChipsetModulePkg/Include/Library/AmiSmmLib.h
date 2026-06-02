//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCmosLib.h
  This file contains South Bridge(LPC) chipset porting library SMM 
  functions and data structure definitions for both PEI & DXE stages.
  
*/

#ifndef __AMI_SMM_LIB_H__
#define __AMI_SMM_LIB_H__

#include <PiDxe.h>
#include <PiSmm.h>
#include <Token.h>


#ifdef __cplusplus
extern "C" {
#endif

#if SMM_SUPPORT
EFI_STATUS SbSmmSaveRestoreStates (
    IN BOOLEAN                      Save
);
#endif

#ifdef __cplusplus
}
#endif
#endif

