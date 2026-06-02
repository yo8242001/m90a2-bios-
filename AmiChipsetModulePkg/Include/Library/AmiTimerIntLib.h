//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiTimerIntLib.h
  This file contains chipset porting library timer interrupt functions 
  and data structure definitions.
  
*/

#ifndef __AMI_TIMER_INT_LIB_H__
#define __AMI_TIMER_INT_LIB_H__

#include <Uefi.h>
#include "Token.h"


#ifdef __cplusplus
extern "C" {
#endif

typedef VOID (SAVE_RESTORE_CALLBACK)( BOOLEAN Save );


VOID SaveRestoreRegisters(
    IN BOOLEAN Save
);

#ifdef __cplusplus
}
#endif
#endif

