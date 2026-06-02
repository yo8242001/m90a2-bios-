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
flashvar.c

This file provides the flash variables.

*/
#include <Efi.h>
#include <Protocol/AmiAfuProtocol.h>
#include "flashvar.h"

#if FLASH_INTERFACE_TYPE != 7
  ROMInfo *     gpFlashInfo = 0;        ///< pointer to flash information structure
#else
  AFRI_ROM_INFO *gpFlashInfo = 0;       ///< pointer to flash information structure
#endif
  
UINT32  gRomSize = 0;
UINT32  gFlashBlockSize = 0;
BYTE    g_OnBoardROMProjectIDLength = 0;
BOOLEAN g_OnBoardRomIsAptioV = FALSE;
BOOLEAN bIsGotBiosInfo = FALSE;
UINT8 * gpSystemBios = 0;       ///< pointer to a buffer stores a copy of system BIOS


EFI_STATUS FlashLibHookNull (
	UINT32			Operation,
	UINT32			Offset,
	UINT32			Size,
	VOID			*Data,
	CallBackFn_T	CallBack)
{
	return EFI_SUCCESS;
}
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
