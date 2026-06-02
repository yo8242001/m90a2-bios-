//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
/** @file 
flashvar.h

The declarations of global variables in Flash library.

*/

#ifndef	_FLASH_VAR__H_
#define _FLASH_VAR__H_

#include "../biosinfo.h"

#if FLASH_INTERFACE_TYPE != 7
    extern ROMInfo *     gpFlashInfo;        ///< pointer to flash information structure
#else
    #include "RuntimeNvramHook/FakeNvramVar.h"
    extern AFRI_ROM_INFO *gpFlashInfo;       ///< pointer to flash information structure
#endif

extern UINT32  gRomSize;
extern UINT32  gFlashBlockSize;
extern BYTE    g_OnBoardROMProjectIDLength;
extern BOOLEAN g_OnBoardRomIsAptioV;
extern BOOLEAN  bIsGotBiosInfo;
extern UINT8 * gpSystemBios;

#endif	// _FLASH_VAR__H_
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
