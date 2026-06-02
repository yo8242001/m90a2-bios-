//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbSystemMemoryConfigLib.h
    This header file define North bridge System Memory Interface Override
    function and the necessary structures

*/
#ifndef  __NB_SYSTEM_MEMORY_CONFIG_LIB_H__   //To Avoid this header get compiled twice
#define  __NB_SYSTEM_MEMORY_CONFIG_LIB_H__

EFI_STATUS
NbMemoryConfigurationUpdate (
  IN OUT VOID       *pMiscConfig,
  IN OUT VOID       *pMemConfigNoCrc,
  IN OUT VOID       *FspmUpd
);

#endif // __NB_SYSTEM_MEMORY_CONFIG_LIB_H__

